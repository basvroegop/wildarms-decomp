// screen.c -- what the display shows: pictures of video memory for the window, and PNG files for tests
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"

unsigned short          vram[VRAM_H][VRAM_W];   // what is in it stays when another program starts
int                     noDither;

static displayArea_t    area;
#define REPEAT              15                  // vertical blanks after which an unchanged picture is sent again

static int              shownSinceVBlank;       // whether the window has this vertical blank's picture
static const unsigned   *instead;               // Screen_ShowInstead: a picture of the port's own
static displayArea_t    insteadArea;            // its size

/* ===== Pictures ===== */

static unsigned Colour15( unsigned dot )
{
    unsigned r = dot & 31, g = dot >> 5 & 31, b = dot >> 10 & 31;

    return ( r << 3 | r >> 2 ) << 16 | ( g << 3 | g >> 2 ) << 8 | ( b << 3 | b >> 2 );
}

// One row of the display as 0xRRGGBB. With 24-bit colours three bytes in a row make a dot.
static void ReadRow( const displayArea_t *from, int row, unsigned *to )
{
    const unsigned short    *line = vram[( from->y + row ) & ( VRAM_H - 1 )];
    int                     i;

    if ( from == &insteadArea ) {
        memcpy( to, instead + row * from->w, from->w * sizeof( *to ) );
        return;
    }
    for ( i = 0; i < from->w; i++ ) {
        if ( !from->on ) {
            to[i] = 0;
        } else if ( from->rgb24 ) {
            const unsigned char *bytes = (const unsigned char *)line;
            int                 at = from->x * 2 + i * 3;
            const int           wrap = VRAM_W * 2 - 1;

            to[i] = bytes[at & wrap] << 16 | bytes[( at + 1 ) & wrap] << 8 | bytes[( at + 2 ) & wrap];
        } else {
            to[i] = Colour15( line[( from->x + i ) & ( VRAM_W - 1 )] );
        }
    }
}

// Hands the shown buffer to the window. A repetition, at a vertical blank for which the game has no new picture, is left out
// when nothing has changed in it: in the battles, which have 30 pictures a second, it would come together with the next
// picture and make that one wait. Now and then it is sent all the same, for a window that has been covered.
static void ShowInWindow( int repetition )
{
    static unsigned dots[2][PICTURE_MAX_W * PICTURE_MAX_H];
    static int      last, lastW, lastH, lastBlank;
    unsigned        *now = dots[!last];
    int             row;

    for ( row = 0; row < area.h; row++ ) {
        ReadRow( &area, row, &now[row * area.w] );
    }
    if ( repetition && Clock_HostVBlanks() - lastBlank < REPEAT && area.w == lastW && area.h == lastH
         && !memcmp( now, dots[last], area.w * area.h * sizeof( *now ) ) ) {
        return;
    }
    Window_Show( now, area.w, area.h );
    last = !last;
    lastW = area.w;
    lastH = area.h;
    lastBlank = Clock_HostVBlanks();
}

void Screen_SetDisplay( const displayArea_t *shown )
{
    area = *shown;
    area.w = area.w < 0 ? 0 : area.w > PICTURE_MAX_W ? PICTURE_MAX_W : area.w;
    area.h = area.h < 0 ? 0 : area.h > PICTURE_MAX_H ? PICTURE_MAX_H : area.h;
    // The buffer is complete now. The picture of the vertical blank would come a frame later.
    if ( windowOpen ) {
        ShowInWindow( 0 );
        shownSinceVBlank = 1;
    }
}

// a vertical blank passes: what was drawn or loaded into the shown buffer appears
void Screen_VBlank( void )
{
    if ( windowOpen && !shownSinceVBlank ) {
        ShowInWindow( 1 );
    }
    shownSinceVBlank = 0;
}

int Screen_ShowsFilm( void )
{
    return area.on && area.rgb24;
}

int Screen_Read( unsigned *dots, int *w, int *h )
{
    int row;

    for ( row = 0; row < area.h; row++ ) {
        ReadRow( &area, row, &dots[row * area.w] );
    }
    *w = area.w;
    *h = area.h;
    return area.w > 0 && area.h > 0;
}

void Screen_ShowInstead( const unsigned *dots, int w, int h )
{
    instead = dots;
    insteadArea.w = w;
    insteadArea.h = h;
    if ( windowOpen && dots ) {
        Window_Show( dots, w, h );
    } else if ( windowOpen ) {
        ShowInWindow( 0 );
    }
}

/* ===== PNG files ===== */

static unsigned Crc( unsigned crc, const unsigned char *data, unsigned size )
{
    static unsigned table[256];
    unsigned        i, bit;

    if ( !table[1] ) {
        for ( i = 0; i < 256; i++ ) {
            table[i] = i;
            for ( bit = 0; bit < 8; bit++ ) {
                table[i] = table[i] >> 1 ^ ( table[i] & 1 ? 0xEDB88320 : 0 );
            }
        }
    }
    for ( i = 0; i < size; i++ ) {
        crc = table[( crc ^ data[i] ) & 0xFF] ^ crc >> 8;
    }
    return crc;
}

static unsigned char *Put32( unsigned char *to, unsigned value )
{
    to[0] = value >> 24;
    to[1] = value >> 16;
    to[2] = value >> 8;
    to[3] = value;
    return to + 4;
}

static void WriteChunk( FILE *file, const char *type, const unsigned char *data, unsigned size )
{
    unsigned char   head[8], tail[4];

    Put32( head, size );
    memcpy( head + 4, type, 4 );
    Put32( tail, ~Crc( Crc( ~0u, head + 4, 4 ), data, size ) );
    fwrite( head, 1, 8, file );
    fwrite( data, 1, size, file );
    fwrite( tail, 1, 4, file );
}

// Colours of 24 bits, not compressed: each row is a stored block of the zlib stream.
static void WritePng( const char *path, const displayArea_t *from )
{
    unsigned        rowBytes = 1 + from->w * 3, a = 1, b = 0;
    unsigned char   *data = malloc( 2 + from->h * ( 5 + rowBytes ) + 4 ), *at = data;
    unsigned        *dots = malloc( from->w * sizeof( *dots ) );
    unsigned char   header[13];
    FILE            *file = fopen( path, "wb" );
    int             row, i;

    if ( !file || !data || !dots ) {
        Port_Stop( "cannot write the picture %s", path );
    }
    *at++ = 0x78;
    *at++ = 0x01;
    for ( row = 0; row < from->h; row++ ) {
        const unsigned char *start;

        *at++ = row == from->h - 1;             // the last block
        *at++ = rowBytes;
        *at++ = rowBytes >> 8;
        *at++ = ~rowBytes;
        *at++ = ~rowBytes >> 8;
        start = at;
        *at++ = 0;                              // the row is not filtered
        ReadRow( from, row, dots );
        for ( i = 0; i < from->w; i++ ) {
            *at++ = dots[i] >> 16;
            *at++ = dots[i] >> 8;
            *at++ = dots[i];
        }
        for ( ; start < at; start++ ) {
            a = ( a + *start ) % 65521;
            b = ( b + a ) % 65521;
        }
    }
    at = Put32( at, b << 16 | a );
    memcpy( &header[8], "\x08\x02\x00\x00\x00", 5 );        // 8 bits a colour, no alpha
    Put32( &header[0], from->w );
    Put32( &header[4], from->h );
    fwrite( "\x89PNG\r\n\x1A\n", 1, 8, file );
    WriteChunk( file, "IHDR", header, sizeof( header ) );
    WriteChunk( file, "IDAT", data, at - data );
    WriteChunk( file, "IEND", data, 0 );
    if ( fclose( file ) ) {
        Port_Stop( "cannot write the picture %s", path );
    }
    free( data );
    free( dots );
    Log_Always( "picture %s: %d x %d", path, from->w, from->h );
}

/* ===== Pictures and memory at a frame, for tests ===== */

#define MAX_SHOTS           64

static struct {
    int     frame;
    shot_t  what;
    char    path[256];
} shots[MAX_SHOTS];
static int  shotCount;

int Screen_ParseShots( const char *list, shot_t what )
{
    while ( *list ) {
        char    *end;
        int     frame = strtol( list, &end, 10 );
        size_t  length;

        if ( end == list || *end != ':' || shotCount == MAX_SHOTS ) {
            return 0;
        }
        list = end + 1;
        length = strcspn( list, "," );
        if ( length == 0 || length >= sizeof( shots[0].path ) ) {
            return 0;
        }
        shots[shotCount].frame = frame;
        shots[shotCount].what = what;
        memcpy( shots[shotCount++].path, list, length );
        list += length;
        list += *list == ',';
    }
    return 1;
}

// the console's 2 MB as they are
static void WriteMemory( const char *path )
{
    FILE *file = fopen( path, "wb" );

    if ( !file || fwrite( (void *)RAM_BASE, 1, RAM_SIZE, file ) != RAM_SIZE || fclose( file ) ) {
        Port_Stop( "cannot write the memory to %s", path );
    }
    Log_Always( "memory %s", path );
}

void Screen_WriteShot( const char *path, shot_t what )
{
    static const displayArea_t  allMemory = { 0, 0, VRAM_W, VRAM_H, 0, 1 };

    if ( what == SHOT_RAM ) {
        WriteMemory( path );
    } else {
        WritePng( path, what == SHOT_VRAM ? &allMemory : instead ? &insteadArea : &area );
    }
}

void Screen_TakeShots( void )
{
    int i;

    for ( i = 0; i < shotCount; i++ ) {
        if ( shots[i].frame == frameCount ) {
            Screen_WriteShot( shots[i].path, shots[i].what );
        }
    }
}
