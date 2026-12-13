#include "includes/includes.hpp"

#include "driver/driver.hpp"

int main( )
{
    if ( !driver::open( ) )
    {
        printf( "[ - ] failed to open driver\n" );
        return 1;
    }

    printf( "[ + ] driver opened\n" );

    while ( !( GetAsyncKeyState( VK_END ) & 0x8000 ) )
    {
        if ( GetAsyncKeyState( 'Y' ) & 0x8000 )
            driver::move( 1, 1 );

        Sleep( 1 );
    }

    printf( "[ ~ ] closing driver\n" );

    if ( !driver::close( ) )
    {
        printf( "[ - ] failed to close\n" );
        return 1;
    }

    printf( "[ + ] closed\n" );

    return 0;
}
