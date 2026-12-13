#pragma once

#include "includes/includes.hpp"

namespace driver
{
#pragma pack( push, 1 )
    struct mouse_input
    {
        SHORT x;
        SHORT reserved_0;
        SHORT y;
        SHORT reserved_1;
        USHORT button_flags;
        ULONG extra_information;
        LONG ready;
    };

    struct shm_header
    {
        LONG written;
        LONG read;
        LONG reserved;
        BYTE reserved_data[ 52 ];
        mouse_input mouse_data[ 64 ];
    };
#pragma pack( pop )

    inline HANDLE sec { };

    inline shm_header* mem { };

    bool open( );

    bool move( LONG x, LONG y );

    bool close( );
}
