// filmtwins.c -- runs the original's unpacking of films beside the port's: --film-twins=FILE
//
// Takes every frame of a film from the disc and unpacks it twice: with the original DecDCTvlc of OPENING.EXE in the
// interpreter of mips.c, and with port/psyq/libpress.c. The codes for the picture decoder must be the same to the
// last. Also compares the tables that the original gives the decoder with the ones of libpress.c. No program of the
// disc runs.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "mips.h"
#include "../psyq/film.h"

#define FRAME_AT        0x80180000u         // memory that OPENING.EXE's file leaves free
#define ORIGINAL_AT     0x80190000u         // what the original unpacks to
#define NATIVE_AT       0x801C0000u         // and the port
#define MOST_BYTES      0x30000             // a frame's codes: the room OPENING.EXE has for them is smaller

// Where OPENING.EXE has the tables, to find in its DecDCTReset and DecDCTvlc: they have no names.
#define SCALES_BRIGHT   0x80165678u
#define SCALES_COLOUR   0x801656B8u
#define COSINES         0x801656FCu

#define ENTRIES         64

extern int psx_DecDCTvlc( unsigned long *bits, unsigned long *codes );
extern const unsigned char  pressScales[ENTRIES];
extern const short          pressCosines[ENTRIES];

static const char *filmPath;

static void *Place( unsigned addr, int size, int store )
{
    Port_Stop( "film twins: the original wants 0x%08X", addr );
}

int FilmTwins_Choose( const char *path )
{
    filmPath = path;
    return *path && Mips_Load( "opening" );
}

int FilmTwins_On( void )
{
    return filmPath != NULL;
}

static void CompareTables( void )
{
    int bright = !memcmp( (void *)SCALES_BRIGHT, pressScales, sizeof( pressScales ) );
    int colour = !memcmp( (void *)SCALES_COLOUR, pressScales, sizeof( pressScales ) );
    int cosines = !memcmp( (void *)COSINES, pressCosines, sizeof( pressCosines ) );

    Log_Always( "film twins: scales for brightness %s, for colour %s, cosines %s", bright ? "equal" : "DIFFER",
                colour ? "equal" : "DIFFER", cosines ? "equal" : "DIFFER" );
}

void FilmTwins_Run( void )
{
    static const mipsHooks_t    hooks = { Place, NULL };
    unsigned                    header[FILM_HEADER_BYTES / 4], args[2] = { FRAME_AT, ORIGINAL_AT };
    unsigned                    original = Play_SymbolIn( "opening", "DecDCTvlc" ), i;
    unsigned                    native = 0, started;
    int                         first, size, at, end, frames = 0, wrong = 0, most = 0;
    long long                   codes = 0;

    if ( !Disc_FindFile( filmPath, &at, &size ) || !original ) {
        Port_Stop( "film twins: there is no film %s", filmPath );
    }
    CompareTables();
    end = at + size / SECTOR_BYTES;
    for ( ; Film_ReadFrame( &at, end, header, (unsigned char *)FRAME_AT, &first ); frames++ ) {
        unsigned bytes = ( *(unsigned short *)FRAME_AT + 1 ) * 4;       // what the frame says it unpacks to

        if ( bytes > MOST_BYTES ) {
            Port_Stop( "film twins: a frame of %u bytes", bytes );
        }
        for ( i = 0; i < 2; i++ ) {
            memset( (void *)( i ? NATIVE_AT : ORIGINAL_AT ), 0xA5, MOST_BYTES );
        }
        Mips_Run( original, args, 2, &hooks );
        started = Clock_Microseconds();
        psx_DecDCTvlc( (unsigned long *)FRAME_AT, (unsigned long *)NATIVE_AT );
        native += Clock_Microseconds() - started;
        most = (int)bytes > most ? (int)bytes : most;
        codes += bytes / 2;
        // all of the room, so also that neither writes more than the other
        if ( memcmp( (void *)ORIGINAL_AT, (void *)NATIVE_AT, MOST_BYTES ) && ++wrong <= 10 ) {
            i = 0;
            while ( ( (unsigned short *)ORIGINAL_AT )[i] == ( (unsigned short *)NATIVE_AT )[i] ) {
                i++;
            }
            Log_Always( "film twins: frame %u: code %u of %u is 0x%04X, in the original 0x%04X", header[2], i, bytes / 2,
                        ( (unsigned short *)NATIVE_AT )[i], ( (unsigned short *)ORIGINAL_AT )[i] );
        }
    }
    Log_Always( "film twins: %s: %d frames, %lld codes, %d frames differ; at most %d bytes; %.3f ms a frame", filmPath,
                frames, codes, wrong, most, native / 1000.0 / ( frames ? frames : 1 ) );
    Port_Exit( wrong || !frames ? 4 : 0 );
}
