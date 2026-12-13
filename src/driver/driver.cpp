#include "driver.hpp"

#include "utilities/utilities.hpp"

namespace driver
{
    bool open( )
    {
        SYSTEMTIME time { };

        char day[ 16 ] { };
        char month[ 16 ] { };
        char name[ 64 ] { };

        GetSystemTime( &time );

        sprintf_s( day, "%u", time.wDay );
        sprintf_s( month, "%u", time.wMonth );

        const ULONG day_hash = utilities::crc32( day, std::strlen( day ) );
        const ULONG month_hash = utilities::crc32( month, std::strlen( month ) );

        const ULONG sum = day_hash + month_hash;
        const ULONG product = day_hash * month_hash;
        const ULONG head = day_hash * 2 + 100;
        const ULONG xor_hash = day_hash ^ month_hash;
        const ULONG tail = ( head ^ sum ^ xor_hash ) & 0x0FFFFFFF;

        sprintf_s( name, "Global\\{%08lx-%04lx-%04lx-%04lx-%04lx%04lx%04lx}", head, sum >> 16, sum & 0xFFFF, product & 0xFFFF, xor_hash & 0xFFFF, product & 0xFFFF, tail >> 16 );

        sec = OpenFileMappingA( FILE_MAP_READ | FILE_MAP_WRITE, FALSE, name );

        if ( !sec )
            return false;

        mem = static_cast< shm_header* >( MapViewOfFile( sec, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, sizeof( shm_header ) ) );

        if ( !mem )
            return false;
        
        return true;
    }

    bool move( LONG x, LONG y )
    {
        auto& mouse_data = mem->mouse_data[ mem->written % 64 ];

        if ( InterlockedCompareExchange( &mouse_data.ready, 2, 0 ) != 0 )
            return false;

        mouse_data.x = static_cast< SHORT >( x );
        mouse_data.reserved_0 = 0;
        mouse_data.y = static_cast< SHORT >( y );
        mouse_data.reserved_1 = 0;
        mouse_data.button_flags = 0;
        mouse_data.extra_information = 0;

        InterlockedExchange( &mouse_data.ready, 1 );
        InterlockedIncrement( &mem->written );

        return true;
    }

    bool close( )
    {
        if ( !UnmapViewOfFile( mem ) )
            return false;

        if ( !CloseHandle( sec ) )
            return false;

        return true;
    }
}
