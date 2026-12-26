// othermusic_test.c -- makes pieces from the disc of another game with nothing of the port around it (port/tests/othermusic.py)
//
//     othermusic_test IMAGE make FOLDER < LIST            each to FOLDER/NAME.wav, and what is known of it
//     othermusic_test IMAGE hostile SEED COUNT AT:SIZE... < LIST
//
// A line of LIST is "NAME ; FILE ; WORD VALUE ; ...", with the words of a mod.txt (port/MODDING.md), and "level" in LUFS.
//
// "hostile" changes some bytes of the image in these places, makes every piece, and puts them back. Each time in a process of its own, which has to come to
// its end: a guard of the compiler stops it at the first byte that is read or written where nothing is, an alarm when it takes too long. That is for a
// program with FAKE_CHIP: a sound chip that only looks at what it is told and gives silence, else ten minutes of a broken tune would take a
// minute. spu.c itself takes any number in any register.
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include "../sys/makechip.h"
#include "../sys/othermusic.h"

#define MOST_CHANGES    12
#define MOST_PIECES     400
#define TOO_LONG        20                      // seconds

/* ===== The sound chip ===== */

#ifdef FAKE_CHIP
static int      registers[SPU_REGS];
static unsigned sounds;                         // voices

void Spu_Init( void )
{
}

static void Refuse( const char *why, int number )
{
    printf( "the sound chip is told nonsense: %s, 0x%X\n", why, number );
    fflush( stdout );
    abort();
}

void Spu_Set( int reg, int value )
{
    if ( reg < 0 || reg >= 2 * SPU_REGS || reg % 2 || value & ~0xFFFF ) {
        Refuse( "register", reg );
    }
    if ( reg < SPU_VOICE( SPU_VOICES ) && reg % 16 <= SPU_RIGHT && value > 0x3FFF ) {
        Refuse( "a volume", value );
    }
    registers[reg / 2] = value;
    if ( reg == SPU_KEY_ON || reg == SPU_KEY_ON + 2 ) {
        sounds |= value << ( reg - SPU_KEY_ON ) * 8;
    } else if ( reg == SPU_KEY_OFF || reg == SPU_KEY_OFF + 2 ) {
        sounds &= ~( value << ( reg - SPU_KEY_OFF ) * 8 );
    }
}

int Spu_Get( int reg )
{
    return sounds >> reg / 16 & 1 ? 0x7000 : 0;
}

void Spu_Write( int addr, const void *data, int size )
{
    static char memory[SPU_RAM_BYTES];

    if ( addr < 0 || size < 0 || addr + size > SPU_RAM_BYTES ) {
        Refuse( "a place in its memory", addr );
    }
    if ( data ) {
        memcpy( memory + addr, data, size );
    }
}

void Spu_Render( short *out, const short *stream, const int *instead, int count )
{
    int room = 0x10000 - registers[SPU_ECHO_START / 2];

    if ( registers[SPU_CONTROL / 2] & SPU_ECHO_ON && ( registers[SPU_ECHO_SHAPE / 2] > room || registers[SPU_ECHO_SHAPE / 2 + 1] > room ) ) {
        Refuse( "an echo that reaches back too far", room );
    }
    memset( out, 0, count * 4 );
}
#endif

// what spu.c says to the player and in the log
void Log_Print( logKind_t what, const char *format, ... )
{
}

void Port_Stop( const char *format, ... )
{
    printf( "the program is stopped: %s\n", format );
    fflush( stdout );
    abort();
}

void Port_Stub( const char *name, const char *why )
{
}

/* ===== The list ===== */

typedef struct {
    char            name[80], file[80];
    double          level;
    otherPiece_t    piece;
} line_t;

static line_t   lines[MOST_PIECES];
static int      count;

static void ReadList( void )
{
    char text[600];

    while ( count < MOST_PIECES && fgets( text, sizeof( text ), stdin ) ) {
        line_t          *of = &lines[count];
        otherPiece_t    *piece = &of->piece;
        char            *next;

        if ( sscanf( text, "%79[^;] ; %79[^ ;\n]", of->name, of->file ) != 2 ) {
            continue;
        }
        while ( *of->name && of->name[strlen( of->name ) - 1] == ' ' ) {
            of->name[strlen( of->name ) - 1] = 0;
        }
        *piece = (otherPiece_t){ .file = of->file, .echoKind = OTHER_ECHO_KIND, .echoDepth = OTHER_ECHO_DEPTH };
        of->level = -18;
        for ( next = strchr( strchr( text, ';' ) + 1, ';' ); next; next = strchr( next + 1, ';' ) ) {
            char    word[20] = "", a[20] = "", b[20] = "";

            sscanf( next, "; %19s %19[^ ;-]%*[ -]%19[^ ;\n]", word, a, b );
            if ( !strcmp( word, "set" ) ) {
                piece->kind = OTHER_SET;
                piece->bank = strtoul( a, NULL, 0 );
            } else if ( !strcmp( word, "bank" ) ) {
                piece->bank = strtoul( a, NULL, 0 );
            } else if ( !strcmp( word, "samples" ) ) {
                piece->samples = strtoul( a, NULL, 0 );
            } else if ( !strcmp( word, "tunes" ) || !strcmp( word, "sequence" ) ) {
                piece->kind = *word == 't' ? OTHER_PARTS : OTHER_SEQUENCE;
                piece->tunes = strtoul( a, NULL, 0 );
            } else if ( !strcmp( word, "tune" ) ) {
                piece->tune = atoi( a );
            } else if ( !strcmp( word, "sectors" ) ) {
                piece->kind = OTHER_XA;
                piece->firstSector = atoi( a );
                piece->lastSector = atoi( b );
            } else if ( !strcmp( word, "xa" ) ) {
                piece->xaFile = atoi( a );
                piece->xaChannel = atoi( b );
            } else if ( !strcmp( word, "echo" ) ) {
                piece->echoKind = atoi( a );
                piece->echoDepth = strtol( b, NULL, 0 );
            } else if ( !strcmp( word, "from" ) ) {
                piece->from = atof( a );
            } else if ( !strcmp( word, "to" ) ) {
                piece->to = atof( a );
            } else if ( !strcmp( word, "once" ) ) {
                piece->isOnce = 1;
            } else if ( !strcmp( word, "level" ) ) {
                of->level = strtod( strstr( next, "level" ) + 5, NULL );
            }
        }
        count++;
    }
}

/* ===== Making them ===== */

static void WriteWav( const char *path, const otherSound_t *of )
{
    unsigned    bytes = of->frames * 4;
    unsigned    header[11] = {
        0x46464952, 36 + bytes, 0x45564157, 0x20746D66, 16, 1 | 2 << 16, SOUND_RATE, SOUND_RATE * 4, 4 | 16 << 16, 0x61746164, bytes
    };
    FILE        *file = fopen( path, "wb" );

    if ( !file || fwrite( header, sizeof( header ), 1, file ) != 1 || fwrite( of->samples, 1, bytes, file ) != bytes || fclose( file ) ) {
        printf( "%s cannot be written\n", path );
        exit( 1 );
    }
}

static int MakeAll( const char *path, const char *folder )          // how many could be made; -1: no disc
{
    char        why[300], boot[40] = "", to[4096];
    int         i, made = 0;
    otherDisc_t *disc = OtherImage_Open( path, why, sizeof( why ) );

    if ( !disc ) {
        if ( folder ) {
            printf( "%s\n", why );
        }
        return -1;
    }
    OtherDisc_Boot( disc, boot, sizeof( boot ) );
    if ( folder ) {
        printf( "boot %s\n", boot );
    }
    for ( i = 0; i < count; i++ ) {
        otherSound_t sound;

        if ( !OtherMusic_Make( disc, &lines[i].piece, lines[i].level, NULL, &sound, why, sizeof( why ) ) ) {
            if ( folder ) {
                printf( "%s: %s\n", lines[i].name, why );
            }
            continue;
        }
        if ( sound.frames <= 0 || sound.from < 0 || sound.to > sound.frames || ( sound.to && sound.to <= sound.from ) || sound.loudness < 1
             || sound.loudness > OTHER_LOUDEST ) {
            printf( "a piece of %d samples repeats from %d to %d, loudness %d\n", sound.frames, sound.from, sound.to, sound.loudness );
            fflush( stdout );
            abort();
        }
        if ( folder ) {
            snprintf( to, sizeof( to ), "%s/%s.wav", folder, lines[i].name );
            WriteWav( to, &sound );
            printf( "%s: frames %d from %d to %d apart %d level %.2f loudness %d\n", lines[i].name, sound.frames, sound.from, sound.to, sound.apart, sound.level,
                    sound.loudness );
            fflush( stdout );
        }
        free( sound.samples );
        made++;
    }
    OtherImage_Close( disc );
    return made;
}

/* ===== Damaged discs ===== */

static unsigned dice;

static unsigned Dice( unsigned below )
{
    dice = dice * 1103515245 + 12345;
    return ( dice >> 8 ) % below;
}

static int Hostile( const char *path, int runs, int places, char **list )
{
    int run, i, all = 0, some = 0, none = 0;

    for ( run = 0; run < runs; run++ ) {
        int     changed[MOST_CHANGES], changes = 1 + Dice( MOST_CHANGES ), status;
        char    before[MOST_CHANGES], byte;
        FILE    *image = fopen( path, "r+b" );

        for ( i = 0; i < changes; i++ ) {
            int at, size;

            sscanf( list[Dice( places )], "%d:%d", &at, &size );
            changed[i] = at + Dice( size );
            byte = Dice( 3 ) ? Dice( 256 ) : Dice( 2 ) ? 0xFF : 0;
            fseek( image, changed[i], SEEK_SET );
            if ( fread( &before[i], 1, 1, image ) != 1 ) {
                return 2;
            }
            fseek( image, changed[i], SEEK_SET );
            fwrite( &byte, 1, 1, image );
        }
        fclose( image );
        fflush( stdout );
        if ( !fork() ) {
            int made;

            alarm( TOO_LONG );
            made = MakeAll( path, NULL );
            _exit( made < 0 ? 0 : made );
        }
        wait( &status );
        image = fopen( path, "r+b" );
        for ( i = changes - 1; i >= 0; i-- ) {
            fseek( image, changed[i], SEEK_SET );
            fwrite( &before[i], 1, 1, image );
        }
        fclose( image );
        if ( !WIFEXITED( status ) || WEXITSTATUS( status ) > count ) {
            printf( "run %d, %d changes: status 0x%X\n", run, changes, status );
            return 1;
        }
        all += WEXITSTATUS( status ) == count;
        none += WEXITSTATUS( status ) == 0;
        some += WEXITSTATUS( status ) % count != 0;
    }
    printf( "%d damaged discs: %d gave all pieces, %d some, %d none\n", runs, all, some, none );
    return MakeAll( path, NULL ) != count;
}

int main( int argc, char **argv )
{
    ReadList();
    if ( argc == 4 && !strcmp( argv[2], "make" ) ) {
        return MakeAll( argv[1], argv[3] ) != count;
    }
    if ( argc > 5 && !strcmp( argv[2], "hostile" ) && count ) {
        dice = atoi( argv[3] );
        return Hostile( argv[1], atoi( argv[4] ), argc - 5, argv + 5 );
    }
    return 2;
}
