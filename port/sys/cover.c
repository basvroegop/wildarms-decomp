// cover.c -- which code of the game has run: --cover=PLACES:HITS
//
// PLACES is a file of addresses in this program, one in hexadecimal a line (port/tools/cover.py makes it from the line
// table). A breakpoint is written over each; the first time the program comes there the byte is put back, so a run
// costs no more than one signal a place. At the end HITS gets the addresses that were reached.
#define _GNU_SOURCE
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <ucontext.h>
#include "port.h"

#define BREAKPOINT      0xCC
#define TRAP_BREAKPOINT 3                       // the processor's number for it

typedef struct {
    unsigned        addr;
    unsigned char   byte;                       // what was there
    unsigned char   hit;
} place_t;

static place_t  *places;
static int      placeCount;
static char     hitsPath[256];

static int ComparePlaces( const void *a, const void *b )
{
    unsigned pa = ( (const place_t *)a )->addr, pb = ( (const place_t *)b )->addr;

    return pa < pb ? -1 : pa > pb;
}

int Cover_Start( const char *argument )
{
    const char  *colon = strchr( argument, ':' );
    char        path[256];
    FILE        *file;
    unsigned    addr, low, high;
    int         i, room = 0;

    if ( !colon || colon - argument >= sizeof( path ) || strlen( colon + 1 ) >= sizeof( hitsPath ) ) {
        return 0;
    }
    sprintf( path, "%.*s", (int)( colon - argument ), argument );
    strcpy( hitsPath, colon + 1 );
    file = fopen( path, "r" );
    if ( !file ) {
        return 0;
    }
    while ( fscanf( file, "%x", &addr ) == 1 ) {
        if ( placeCount == room ) {
            room = room * 2 + 4096;
            places = realloc( places, room * sizeof( *places ) );
        }
        places[placeCount].hit = 0;
        places[placeCount++].addr = addr;
    }
    fclose( file );
    if ( !placeCount ) {
        return 0;
    }
    qsort( places, placeCount, sizeof( *places ), ComparePlaces );
    low = places[0].addr & ~4095;
    high = ( places[placeCount - 1].addr | 4095 ) + 1;
    if ( mprotect( (void *)low, high - low, PROT_READ | PROT_WRITE | PROT_EXEC ) ) {
        return 0;
    }
    for ( i = 0; i < placeCount; i++ ) {
        places[i].byte = *(unsigned char *)places[i].addr;
    }
    for ( i = 0; i < placeCount; i++ ) {        // apart, for an address can be in the list twice
        *(unsigned char *)places[i].addr = BREAKPOINT;
    }
    return 1;
}

int Cover_OnSignal( int number, void *context )
{
    greg_t  *regs = ( (ucontext_t *)context )->uc_mcontext.gregs;
    place_t key = { .addr = regs[REG_EIP] - 1 }, *place;

    if ( number != SIGTRAP || regs[REG_TRAPNO] != TRAP_BREAKPOINT || !placeCount ) {
        return 0;
    }
    place = bsearch( &key, places, placeCount, sizeof( *places ), ComparePlaces );
    if ( !place ) {
        return 0;
    }
    place->hit = 1;
    *(unsigned char *)place->addr = place->byte;
    regs[REG_EIP]--;
    return 1;
}

void Cover_Write( void )
{
    FILE    *file;
    int     i;

    if ( !placeCount || !( file = fopen( hitsPath, "w" ) ) ) {
        return;
    }
    for ( i = 0; i < placeCount; i++ ) {
        if ( places[i].hit ) {
            fprintf( file, "%x\n", places[i].addr );
        }
    }
    fclose( file );
}
