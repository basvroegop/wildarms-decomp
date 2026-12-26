// rehearse.c -- Setup's pages without a window, by a script: for port/tests/setup.py, and to look at what they show
//
// One command a line; a place is in the units of draw.h, for a picture of 960 x 600 of them:
//     size W H                 how many dots the picture has
//     press WORD               up, down, left, right, pageup, pagedown, first, last, accept, back, extra, next, before
//     tap X Y                  a finger; drag X Y X Y        and one that moves
//     drop PATH                a file that is let go over the window
//     until PAGE SECONDS       waits until that page is there (Pages_Name)
//     wait SECONDS             and draws meanwhile
//     shot FILE                writes the picture, as PPM
//     say                      prints the page's name
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "draw.h"
#include "system.h"
#include "ui.h"
#include "window.h"

static unsigned     *pixels;
static int          dotsW = 1280, dotsH = 800;

static void Draw( void )
{
    float   unit = dotsW / 960.0f < dotsH / 600.0f ? dotsW / 960.0f : dotsH / 600.0f;
    int     i;

    pixels = realloc( pixels, (size_t)dotsW * dotsH * 4 );
    for ( i = 0; i < 2; i++ ) {
        Draw_Begin( pixels, dotsW, dotsH, unit );
        Pages_Draw( dotsW / unit, dotsH / unit );
    }
}

static int Shot( const char *path )
{
    unsigned char   *bytes = malloc( (size_t)dotsW * dotsH * 3 );
    char            head[40];
    file_t          *file = System_Open( path, 1, 0 );
    int             i, good;

    for ( i = 0; i < dotsW * dotsH; i++ ) {
        bytes[i * 3] = pixels[i] >> 16;
        bytes[i * 3 + 1] = pixels[i] >> 8;
        bytes[i * 3 + 2] = pixels[i];
    }
    sprintf( head, "P6\n%d %d\n255\n", dotsW, dotsH );
    good = file && System_Write( file, head, strlen( head ) ) && System_Write( file, bytes, dotsW * dotsH * 3 );
    if ( file ) {
        good &= System_Close( file );
    }
    free( bytes );
    return good;
}

static int Press( const char *word )
{
    static const char *const words[] = { "up", "down", "left", "right", "pageup", "pagedown", "first", "last", "accept", "back", "extra", "next", "before" };
    unsigned i;

    for ( i = 0; i < sizeof( words ) / sizeof( words[0] ); i++ ) {
        if ( !strcmp( word, words[i] ) ) {
            Ui_Press( i, DEVICE_PAD );
            return 1;
        }
    }
    return 0;
}

static int Until( const char *words )
{
    char    page[20] = "";
    int     seconds = 0;
    double  begun = System_Now();

    sscanf( words, "%19s %d", page, &seconds );
    while ( strcmp( page, Pages_Name() ) ) {
        if ( System_Now() - begun > seconds ) {
            printf( "it is not \"%s\" but \"%s\"\n", page, Pages_Name() );
            return 0;
        }
        System_Sleep( 50 );
        Draw();
    }
    return 1;
}

static int Do( const char *line )
{
    char        word[20] = "";
    const char  *rest = strchr( line, ' ' ) ? strchr( line, ' ' ) + 1 : "";
    float       x, y, x2, y2;
    int         i;

    sscanf( line, "%19s", word );
    if ( !*word || *word == '#' ) {
        return 1;
    }
    if ( !strcmp( word, "size" ) ) {
        return sscanf( rest, "%d %d", &dotsW, &dotsH ) == 2 && dotsW >= 100 && dotsH >= 100;
    }
    if ( !strcmp( word, "press" ) ) {
        return Press( rest );
    }
    if ( !strcmp( word, "tap" ) && sscanf( rest, "%f %f", &x, &y ) == 2 ) {
        Ui_Point( POINT_DOWN, x, y );
        Draw();
        Ui_Point( POINT_UP, x, y );
        return 1;
    }
    if ( !strcmp( word, "drag" ) && sscanf( rest, "%f %f %f %f", &x, &y, &x2, &y2 ) == 4 ) {
        Ui_Point( POINT_DOWN, x, y );
        for ( i = 1; i <= 10; i++ ) {
            Draw();
            Ui_Point( i < 10 ? POINT_MOVES : POINT_UP, x + ( x2 - x ) * i / 10, y + ( y2 - y ) * i / 10 );
        }
        return 1;
    }
    if ( !strcmp( word, "drop" ) ) {
        Pages_Drop( rest );
        return 1;
    }
    if ( !strcmp( word, "until" ) ) {
        return Until( rest );
    }
    if ( !strcmp( word, "wait" ) ) {
        for ( i = atoi( rest ) * 10; i > 0; i-- ) {
            System_Sleep( 100 );
            Draw();
        }
        return 1;
    }
    if ( !strcmp( word, "shot" ) ) {
        return Shot( rest );
    }
    if ( !strcmp( word, "say" ) ) {
        printf( "%s\n", Pages_Name() );
        return 1;
    }
    return 0;
}

int Rehearse_Run( const wishes_t *wishes, const char *files, const char *script )
{
    static char text[65536];
    file_t      *file = System_Open( script, 0, 0 );
    int         size = file ? System_Read( file, text, sizeof( text ) - 1 ) : 0;
    char        *line, *next;

    if ( file ) {
        System_Close( file );
    }
    if ( size < 1 || !Draw_Load( files ) ) {
        printf( "%s cannot be read\n", size < 1 ? script : "a font" );
        return 1;
    }
    Pages_Start( wishes );
    Draw();
    for ( line = text; *line && !Pages_IsOver(); line = next ) {
        next = line + strcspn( line, "\n" );
        next += *next ? ( *next = 0, 1 ) : 0;
        line[strcspn( line, "\r" )] = 0;
        if ( !Do( line ) ) {
            printf( "at \"%s\", on the page \"%s\"\n", line, Pages_Name() );
            Pages_End();
            return 1;
        }
        Draw();
    }
    printf( Pages_IsOver() ? "over\n" : "the script is at its end\n" );
    Pages_End();
    return 0;
}
