// record.c -- films of the game for showing it: --record=FILE, and "record" in the scripts of the scripted player
//
// Only with --fast, whose time goes on by whole vertical blanks: so a film has every picture there is, 60000 / 1001 a second, and a slow machine only
// takes longer over it. FILE gets them one after the other, each a PPM picture of the same size (ffmpeg -f image2pipe -c:v ppm). That is
// 300 MB a second at 16:9, so let FILE be a pipe. FILE.wav gets the sound, as long as the pictures.
//
// A picture is what the window would have at the end of a vertical blank's time (Screen_ReadShown), with the port's own pages, signs and bars
// and with the pictures between of "60 fps". One dot of the console's becomes 4 x 4, so nothing is blurred at 1 x, 2 x and 4 x; at 3 x it is 3 x 3.
//
// With a second screen (--second=1240x1080 --second-screen) its pictures go into FILE.lower, in the same way and as many of them. Each is complete, which a
// player's need not be: that screen is made in steps by the real clock (lower.c), and a film knows none.
//
// Fast forward: only every second, third or fourth blank of the game's is a real one, and the sound is for the real ones. The hidden start
// of a battle (rush.c) takes no time, in the film as for the player.
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "../include/state.h"

#define LINES       240                             // of a television, twice as many when the console shows more than 256
#define PARTS       12                              // of a vertical blank, as in sound.c

static FILE         *film, *lower;
static unsigned     *shown;
static unsigned char *film24, *lower24;             // one picture as it goes into the file
static int          filmW, filmH, factor, parts, pictures, lowerW, lowerH;

int Record_Start( const char *path )
{
    char sound[512];

    Record_Stop();
    film = clockFast ? fopen( path, "wb" ) : NULL;
    snprintf( sound, sizeof( sound ), "%s.wav", path );
    if ( !film || !Sound_OpenWav( sound ) ) {
        return 0;
    }
    parts = pictures = filmW = lowerW = 0;
    if ( Lower_IsOn() ) {
        snprintf( sound, sizeof( sound ), "%s.lower", path );
        lower = fopen( sound, "wb" );
        return lower != NULL;
    }
    return 1;
}

void Record_Stop( void )
{
    if ( !film ) {
        return;
    }
    Log_Always( "record: %d pictures of %d x %d, %u samples", pictures, filmW, filmH, Sound_WavBytes() / 4 );
    if ( fclose( film ) || ( lower && fclose( lower ) ) ) {
        Port_Stop( "cannot write the film: %s", strerror( errno ) );
    }
    film = lower = NULL;
    Sound_CloseWav();
}

int Record_IsOn( void )
{
    return film != NULL;
}

// A film does not show who touches the second screen: whoever edits it can put a mark there (port/media/make.py).
void Record_Finger( int isDown, int x, int y )
{
    if ( lower ) {
        Log_Always( "record: finger %s at %d %d in picture %d", isDown ? "down" : "up", x, y, pictures );
    }
}

int Record_HasLower( void )
{
    return lower != NULL;
}

// The first picture says how large all are: as wide as the shape in force, so that a page of the console's 320 dots has black beside it.
static void Begin( void )
{
    factor = fineBy == 3 ? 3 : 4;
    filmW = ( PICTURES_W + 2 * wideBy ) * factor;
    filmH = LINES * factor;
    shown = realloc( shown, PICTURE_DOTS * sizeof( *shown ) );
    film24 = realloc( film24, filmW * filmH * 3 );
    if ( !shown || !film24 ) {
        Port_Stop( "no memory for the film" );
    }
}

static void WritePicture( FILE *file, const unsigned char *dots, int w, int h )
{
    fprintf( file, "P6\n%d %d\n255\n", w, h );
    if ( fwrite( dots, 3, w * h, file ) != (size_t)( w * h ) ) {
        Port_Stop( "cannot write the film: %s", strerror( errno ) );
    }
}

static void WriteLower( void )
{
    int             w, h, i;
    const unsigned  *dots = Lower_Last( &w, &h );

    if ( !lowerW ) {
        Lower_GetSize( &lowerW, &lowerH );
        lower24 = realloc( lower24, lowerW * lowerH * 3 );
        if ( !lower24 ) {
            Port_Stop( "no memory for the film" );
        }
    }
    memset( lower24, 0, lowerW * lowerH * 3 );
    for ( i = 0; dots && w == lowerW && h == lowerH && i < w * h; i++ ) {
        lower24[i * 3] = dots[i] >> 16;
        lower24[i * 3 + 1] = dots[i] >> 8;
        lower24[i * 3 + 2] = dots[i];
    }
    WritePicture( lower, lower24, lowerW, lowerH );
}

static void Write( void )
{
    int w, h, more, by, width, height, left, top, x, y;

    if ( !filmW ) {
        Begin();
    }
    memset( film24, 0, filmW * filmH * 3 );
    if ( Screen_ReadShown( shown, &w, &h, &more, &by ) ) {
        width = PICTURES_W * factor * w / ( w - more );     // what is as wide as a television's picture without more
        height = h > 256 ? h * factor / 2 : h * factor;
        left = ( filmW - width ) / 2;
        top = ( filmH - height ) / 2;
        for ( y = 0; y < filmH; y++ ) {
            const unsigned  *line = &shown[( y - top ) * h * by / height * w * by];
            unsigned char   *to = &film24[y * filmW * 3];

            for ( x = 0; y >= top && y < top + height && x < filmW; x++, to += 3 ) {
                if ( x >= left && x < left + width ) {
                    unsigned dot = line[( x - left ) * w * by / width];

                    to[0] = dot >> 16;
                    to[1] = dot >> 8;
                    to[2] = dot;
                }
            }
        }
    }
    WritePicture( film, film24, filmW, filmH );
    if ( lower ) {
        WriteLower();
    }
    pictures++;
}

// The time of a vertical blank is over, and the next picture has not come yet.
void Record_VBlank( void )
{
    if ( !film ) {
        return;
    }
    parts += PARTS / Clock_Speed();
    if ( parts >= PARTS ) {
        parts -= PARTS;
        Port_Apart( Write );
    }
}

STATE_OUT( "a film goes on whatever is taken up", film, lower, shown, film24, lower24, filmW, filmH, factor, parts, pictures, lowerW, lowerH );
