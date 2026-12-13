#include "utilities.hpp"

namespace utilities
{
    ULONG crc32( const char* data, size_t size )
    {
        ULONG crc = 0xffffffff;

        for ( size_t idx = 0; idx < size; ++idx )
        {
            crc ^= static_cast< BYTE >( data[ idx ] );

            for ( int bit = 0; bit < 8; ++bit )
            {
                if ( crc & 1 )
                    crc = ( crc >> 1 ) ^ 0xedb88320;
                else
                    crc >>= 1;
            }
        }

        return ~crc;
    }
}