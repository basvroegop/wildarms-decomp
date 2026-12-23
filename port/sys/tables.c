// tables.c -- the tables of the geometry and sound libraries that a formula gives, computed with the host's floating point
//
// Checked entry by entry against the ones in the game's program: no difference.
#include <math.h>
#include "tables.h"

void Table_Sine( short quarter[1025] )
{
    int i;

    for ( i = 0; i <= 1024; i++ ) {
        quarter[i] = rint( 4096 * sin( M_PI * i / 2048 ) );
    }
}

void Table_Roots( unsigned short root[192], unsigned short inverse[192] )
{
    int i;

    for ( i = 0; i < 192; i++ ) {
        root[i] = floor( 4096 * sqrt( ( i + 64 ) / 64.0 ) );
        inverse[i] = floor( 4096 / sqrt( ( i + 64 ) / 64.0 ) );
    }
}

void Table_Pitches( unsigned short pitch[192] )
{
    int i;

    for ( i = 0; i < 192; i++ ) {
        pitch[i] = floor( 4096 * pow( 2, i / 192.0 ) );
    }
}
