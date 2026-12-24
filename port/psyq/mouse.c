// mouse.c -- the SDK's mouse functions, read from the controller buffers
//
// The port gives the game no mouse yet (libapi.c fills a digital controller in), so this only keeps the place.
#include <sys/types.h>
#include "port.h"
#include "state.h"

typedef struct {
    u_long  x, y;
    long    buttons;
} mouseRead_t;

static unsigned char    *buffers[2];
static long             placeX[2], placeY[2];           // in dots times the sensitivity
static long             minX, maxX, minY, maxY;
static long             senseX = 1, senseY = 1;

void InitMouse( char *buf0, char *buf1 )
{
    int i;

    Log_Print( LOG_PAD, "InitMouse( %p, %p )", buf0, buf1 );
    buffers[0] = (unsigned char *)buf0;
    buffers[1] = (unsigned char *)buf1;
    for ( i = 0; i < 2; i++ ) {
        placeX[i] = placeY[i] = 0;
    }
}

void RangeMouse( long xmin, long xmax, long ymin, long ymax )
{
    minX = xmin;
    maxX = xmax;
    minY = ymin;
    maxY = ymax;
}

void SenseMouse( long sx, long sy )
{
    senseX = (short)sx ? (short)sx : 1;
    senseY = (short)sy ? (short)sy : 1;
}

void SetMouse( long port, long x, long y )
{
    placeX[port & 1] = x * senseX;
    placeY[port & 1] = y * senseY;
}

static long Clamp( long value, long low, long high )
{
    return value < low ? low : value > high ? high : value;
}

void MouseRead( long port, mouseRead_t *data )
{
    const unsigned char *b = buffers[port & 1];
    int                 i = port & 1;

    if ( b && b[0] == 0 && b[1] == 0x12 ) {
        placeX[i] = Clamp( placeX[i] + (signed char)b[4], minX * senseX, maxX * senseX );
        placeY[i] = Clamp( placeY[i] + (signed char)b[5], minY * senseY, maxY * senseY );
        data->buttons = ~b[3] & 0xC;
    } else {
        data->buttons = 0;
    }
    data->x = placeX[i] / senseX;
    data->y = placeY[i] / senseY;
}

/* ===== Save states (state.h) ===== */

STATE_PART( 1, placeX, placeY, minX, maxX, minY, maxY, senseX, senseY );
STATE_CONSOLE( 1, buffers );
