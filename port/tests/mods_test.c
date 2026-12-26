// mods_test.c -- throws damaged mods at the readers, many a second, without the game (port/tests/mods.py builds it with the compiler's guards)
//
//     mods_test DISC SEED COUNT TEMP PATCH...
//
// A "patch" with the name music.txt or mod.txt is of a mod in a folder. It is damaged in the folder that it is in, TEMP/music, with the other files there;
// and of what a mod.txt lets one choose something is chosen, any.
//
// Takes one of the patches, changes some of its bytes, cuts it off, puts parts of it elsewhere or makes its numbers huge, and has it read as the page of
// the menu would. What still can be used is joined with the one before and read through. It has to come to its end: a guard stops the program at
// the first byte that is read or written where nothing is, and the test at a run that takes too long.
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "../sys/port.h"
#include "../sys/disc.h"
#include "../sys/modfiles.h"
#include "../sys/modimage.h"
#include "../sys/modmade.h"
#include "../sys/mods.h"
#include "../sys/modwords.h"
#include "../sys/modules.h"
#include "../sys/music.h"

/* ===== What the readers want of the port ===== */

void Port_Stop( const char *format, ... )
{
    va_list args;

    va_start( args, format );
    vprintf( format, args );
    va_end( args );
    printf( "\n" );
    exit( 3 );
}

void Log_Print( logKind_t kind, const char *format, ... )
{
}

void Log_Always( const char *format, ... )
{
}

unsigned Port_Sum( unsigned before, const void *data, unsigned size )
{
    const unsigned char *at = data;

    while ( size-- ) {
        before = before * 31 + *at++;
    }
    return before;
}

void Achieve_Letters( char *to, int size, const char *text )
{
    int i;

    for ( i = 0; i < size - 1 && text[i]; i++ ) {
        to[i] = text[i] < ' ' ? ' ' : text[i];
    }
    to[i] = 0;
}

unsigned Clock_Microseconds( void )
{
    return 0;
}

int clockFast = 1;

void Module_PatchSector( int sector, unsigned char *data )
{
}

static const moduleRange_t ranges[] = { { 0x80021390, 0x80040000, RANGE_CODE }, { 0x80040000, 0x80050000, RANGE_FIXED }, { 0x800D2A20 } };

int Module_Place( int number, modulePlace_t *to )
{
    *to = (modulePlace_t){ "main", "\\EXE\\WILDARMS.EXE;1", 0x800, 0x80011420, 0x800D2A20, 1, ranges };
    return number == 0;
}

int Module_IsStart( int number, unsigned addr )
{
    return addr >= 0x80021390 && addr < 0x80040000 && addr % 64 == 0;
}

const char *Module_FunctionNear( int number, unsigned addr )
{
    return "one";
}

const char *Mods_Folder( void )
{
    return "";
}

// Nothing is made here (that is othermusic.py's), but whatever is asked for it has to be there.
made_t *Made_Piece( const modText_t *text, const modPiece_t *piece )
{
    const char *image = text->discs[piece->disc].image;

    return image && strlen( image ) + strlen( piece->file ) + strlen( piece->name ) > 100000 ? (made_t *)text : NULL;
}

made_t *Made_Measure( const char *path, unsigned sum )
{
    return strlen( path ) > 100000 ? (made_t *)path : NULL;
}

unsigned Made_Sum( const made_t *of )
{
    return 0;
}

int Made_Finish( musicPiece_t *of )
{
    return MADE_FAILED;
}

void Made_Want( made_t *of, int isUrgent )
{
}

void Made_WantNone( void )
{
}

void Made_Await( made_t *of )
{
}

int Made_HasNews( void )
{
    return 0;
}

void Sequence_FilesChanged( void )
{
}

void Stream_FilesChanged( void )
{
}

void Package_MakeFolders( const char *path )
{
}

/* ===== Damage ===== */

static unsigned state;

static unsigned Random( unsigned below )
{
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return below ? state % below : 0;
}

static unsigned char    *bytes;
static unsigned         size, room;

static void Damage( void )
{
    static const unsigned char  extremes[] = { 0, 1, 0x7F, 0x80, 0xFF, 0xFE };
    int                         count = 1 + Random( 6 );
    unsigned                    at, n, to;

    while ( count-- && size ) {
        at = Random( 3 ) ? Random( size < 200 ? size : 200 ) : Random( size );      // the heads are at the front
        n = 1 + Random( 8 );
        n = n < size - at ? n : size - at;
        switch ( Random( 6 ) ) {
        case 0:
            bytes[at] ^= 1 << Random( 8 );
            break;
        case 1:
            memset( bytes + at, extremes[Random( sizeof( extremes ) )], n );
            break;
        case 2:
            while ( n-- ) {
                bytes[at + n] = Random( 256 );
            }
            break;
        case 3:
            size = at;
            break;
        case 4:
            to = Random( size - n + 1 );
            memmove( bytes + to, bytes + at, n );
            break;
        case 5:                                                     // some bytes more, or less
            if ( Random( 2 ) && size + n < room ) {
                memmove( bytes + at + n, bytes + at, size - at );
                size += n;
            } else {
                memmove( bytes + at, bytes + at + n, size - at - n );
                size -= n;
            }
        }
    }
}

// Where the damaged one goes, and what the mod is then called.
static const char *Place( const char *temp, const char *name, char *path, char *mod )
{
    if ( strcmp( name, "music.txt" ) && strcmp( name, "mod.txt" ) ) {
        snprintf( path, 4096, "%s/%s", temp, name );
        strcpy( mod, path );
        return name;
    }
    snprintf( path, 4096, "%s/music/%s", temp, name );
    snprintf( mod, 4096, "%s/music", temp );
    return "music";
}

// What a mod with music is good for: a second of a piece of it.
static void Listen( content_t *of )
{
    static int  sum[2 * 441];
    int         i;

    if ( of->musicCount ) {
        Music_SetForce( &of, 1 );
        Music_Start( MUSIC_TUNE, of->music[Random( of->musicCount )].name, Random( 3 ) ? 0 : Random( 10000000 ) );
        Music_SetGain( MUSIC_TUNE, 1, 1, 0 );
        for ( i = 0; i < 100; i++ ) {
            Music_Render( MUSIC_TUNE, sum, 441 );
        }
        Music_SetForce( NULL, 0 );
    }
}

// Its mod.txt, if it has one, with any choice.
static modText_t *ReadText( const char *mod, short *chosen )
{
    char        root[PATH_MAX], path[PATH_MAX];
    modText_t   *text;
    int         i, k, to;

    ModPath_Root( mod, root );
    if ( ModPath_In( root, MOD_TEXT, path ) != PATH_FILE || !( text = ModText_Read( path ) ) ) {
        return NULL;
    }
    for ( i = 0; i < text->optionCount; i++ ) {
        to = text->options[i].count;
        for ( k = 0; k < to; k++ ) {
            size += strlen( text->options[i].values[k] );           // each text has to be there and to end
        }
        chosen[i] = to ? Random( to ) : 0;
    }
    for ( i = 0; i < text->faultCount; i++ ) {
        size += strlen( text->faults[i].text );
    }
    return text;
}

static int Five( int code, int digit )
{
    return 5;
}

// Its words, in a text of the kind that the game has.
static void Say( content_t *of )
{
    static wordsText_t to;

    Words_SetForce( &of, 1 );
    Words_Change( (const unsigned char *)"\005\060:\r@This is what a Heal Berry is for, and\r another Heal\r Berry's friend.\020\r@No.", 32, 3, Five, NULL, &to );
    Words_SetForce( &of, 0 );
}

int main( int argc, char **argv )
{
    int         count, i, good = 0, left = 0;
    content_t   *before = NULL;

    if ( argc < 6 ) {
        return 2;
    }
    Disc_Open( argv[1] );
    state = atoi( argv[2] ) * 2654435761u | 1;
    count = atoi( argv[3] );
    room = 0x200000;
    bytes = malloc( room );
    for ( i = 0; i < count; i++ ) {
        const char  *from = argv[5 + Random( argc - 5 )], *name = strrchr( from, '/' ) + 1;
        char        path[4096], mod[4096];
        FILE        *file = fopen( from, "rb" );
        content_t   *of, *both[2];
        modText_t   *text;
        short       chosen[MOST_OPTIONS] = { 0 };

        alarm( 30 );                                                // one that never ends is a fault too
        size = fread( bytes, 1, room, file );
        fclose( file );
        Damage();
        name = Place( argv[4], name, path, mod );
        file = fopen( path, "wb" );
        fwrite( bytes, 1, size, file );
        fclose( file );
        Content_KindOf( mod, name );
        text = ReadText( mod, chosen );
        of = Content_Load( mod, name, text, chosen );
        if ( text && text->optionCount ) {                          // another choice, as on the page
            chosen[Random( text->optionCount )] = 0;
            Content_LoadAtOnce( of, mod, text, chosen );
            ModText_MissingDisc( text );
        }
        if ( *of->wrong ) {
            left++;
            ModText_Free( text );
            Content_Drop( of );
            continue;
        }
        good++;
        Listen( of );
        Say( of );
        ModText_Free( text );
        both[0] = before ? before : of;
        both[1] = of;
        {
            joined_t        joined;
            discList_t      list;
            unsigned char   raw[RAW_BYTES];
            unsigned        k;

            Content_Overlaps( both[0], both[1] );
            if ( Content_Join( both, before ? 2 : 1, &joined ) ) {
                Disc_List( &joined.layer, joined.sectors, &list );
                for ( k = 0; k < 40; k++ ) {
                    unsigned n = joined.layer.pieces.count, at = n ? joined.layer.pieces.list[Random( n )].at : 0;

                    Layer_Read( &joined.layer, at - ( at > 100 ? 100 : at ), raw, sizeof( raw ) );
                }
                Joined_Free( &joined );
            }
        }
        if ( before ) {
            Content_Drop( before );
        }
        before = of;
    }
    Content_Drop( before );
    free( bytes );
    printf( "%d: %d refused, %d still of use\n", count, left, good );
    return 0;
}
