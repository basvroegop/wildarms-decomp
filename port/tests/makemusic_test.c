// makemusic_test.c -- throws damaged discs at what --make-music reads them with (port/tests/makemusic.py builds it with the compiler's guards)
//
//     makemusic_test IMAGE SEED COUNT AT:SIZE...
//
// Changes some bytes of the image in these places, has every piece made, and puts them back. Each time in a process of its own, which has to come to its
// end: a guard stops it at the first byte that is read or written where nothing is, an alarm when it takes too long. The sound chip only looks at
// what it is told and gives silence, else ten minutes of a broken tune would take a minute; spu.c itself takes any number in any register.
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include "../sys/port.h"
#include "../sys/makemusic.h"

#define MOST_CHANGES    12
#define TOO_LONG        20                      // seconds

/* ===== The sound chip ===== */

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

/* ===== The discs ===== */

static unsigned dice;

static unsigned Dice( unsigned below )
{
    dice = dice * 1103515245 + 12345;
    return ( dice >> 8 ) % below;
}

static int MakeAll( const char *path )          // how many of its pieces could be made
{
    char    why[300];
    int     i, made = 0;

    if ( !OtherImage_Open( path, why, sizeof( why ) ) || !OtherImage_Find( wa2Disc.boot, &i, &made ) || !wa2Disc.open( why, sizeof( why ) ) ) {
        return 0;
    }
    made = 0;
    for ( i = 0; i < 3; i++ ) {
        madePiece_t piece;

        if ( wa2Disc.make( &wa2Disc.pieces[i], &piece, why, sizeof( why ) ) ) {
            if ( piece.frames <= 0 || piece.from < 0 || piece.to > piece.frames || ( piece.to && piece.to <= piece.from ) ) {
                printf( "a piece of %d samples repeats from %d to %d\n", piece.frames, piece.from, piece.to );
                fflush( stdout );
                abort();
            }
            free( piece.samples );
            made++;
        }
    }
    return made;
}

int main( int argc, char **argv )
{
    int count = argc > 4 ? atoi( argv[3] ) : 0, run, i, all = 0, some = 0, none = 0;

    if ( !count ) {
        return 2;
    }
    dice = atoi( argv[2] );
    for ( run = 0; run < count; run++ ) {
        int     places[MOST_CHANGES], changes = 1 + Dice( MOST_CHANGES ), status;
        char    before[MOST_CHANGES], byte;
        FILE    *image = fopen( argv[1], "r+b" );

        for ( i = 0; i < changes; i++ ) {
            int at, size;

            sscanf( argv[4 + Dice( argc - 4 )], "%d:%d", &at, &size );
            places[i] = at + Dice( size );
            byte = Dice( 3 ) ? Dice( 256 ) : Dice( 2 ) ? 0xFF : 0;
            fseek( image, places[i], SEEK_SET );
            fread( &before[i], 1, 1, image );
            fseek( image, places[i], SEEK_SET );
            fwrite( &byte, 1, 1, image );
        }
        fclose( image );
        fflush( stdout );
        if ( !fork() ) {
            alarm( TOO_LONG );
            _exit( MakeAll( argv[1] ) );
        }
        wait( &status );
        image = fopen( argv[1], "r+b" );
        for ( i = changes - 1; i >= 0; i-- ) {
            fseek( image, places[i], SEEK_SET );
            fwrite( &before[i], 1, 1, image );
        }
        fclose( image );
        if ( !WIFEXITED( status ) || WEXITSTATUS( status ) > 3 ) {
            printf( "run %d, %d changes: status 0x%X\n", run, changes, status );
            return 1;
        }
        all += WEXITSTATUS( status ) == 3;
        none += WEXITSTATUS( status ) == 0;
        some += WEXITSTATUS( status ) % 3 != 0;
    }
    printf( "%d damaged discs: %d gave all pieces, %d some, %d none\n", count, all, some, none );
    return MakeAll( argv[1] ) != 3;
}
