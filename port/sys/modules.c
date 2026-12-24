// modules.c -- from the MIPS functions on the disc to the native ones
//
// The game's data lives at the console's addresses, function pointers included. Those pointers, main's calls into the
// overlays and Exec all go to the address of a MIPS function. The compiled MIPS code is dead weight here, so when a
// sector is read, a jump to the native function is written over the start of each MIPS function in it:
//
//     mov eax, native; jmp eax       (7 bytes, valid at any address)
//
// The jump travels with the file, so a program or overlay that is loaded or copied anywhere is ready to call, and
// loading another overlay over it replaces its functions. build/port/modules.s holds the list, made from the symbol
// tables of the matching build by port/tools/modtool.c.
#include <stdlib.h>
#include <string.h>
#include "port.h"

typedef struct {
    unsigned    addr;               // on the console; 0 ends the list
    unsigned    native;             // 0: there is none
    const char  *name;
} function_t;

typedef struct {
    const char          *name;      // 0 ends the list
    const char          *file;      // on the disc
    unsigned            offset;     // where the module starts in the file
    unsigned            base;       // the address of that place
    const function_t    *functions; // in the order of their addresses
    unsigned            entry;      // of a program of its own; 0: an overlay
    unsigned            clearFrom, clearTo;     // the variables its start-up code clears
} module_t;

extern const module_t portModules[];

#define JUMP_SIZE       7

typedef struct {
    unsigned    pos;                // on the disc: sector * SECTOR_BYTES + offset
    unsigned    native;
} patch_t;

static patch_t  *patches;
static int      patchCount;

static int ComparePatches( const void *a, const void *b )
{
    unsigned pa = ( (const patch_t *)a )->pos, pb = ( (const patch_t *)b )->pos;

    return pa < pb ? -1 : pa > pb;
}

void Module_Init( void )
{
    const module_t      *m;
    const function_t    *f;
    int                 count = 0, missing = 0;

    for ( m = portModules; m->name; m++ ) {
        for ( f = m->functions; f->addr; f++ ) {
            count++;
        }
    }
    patches = malloc( count * sizeof( *patches ) );
    for ( m = portModules; m->name; m++ ) {
        int sector, size;

        if ( !Disc_FindFile( m->file, &sector, &size ) ) {
            Port_Stop( "%s is not on the disc", m->file );
        }
        for ( f = m->functions; f->addr; f++ ) {
            patches[patchCount].pos = sector * SECTOR_BYTES + m->offset + ( f->addr - m->base );
            patches[patchCount].native = f->native;
            patchCount++;
            missing += !f->native;
        }
    }
    qsort( patches, patchCount, sizeof( *patches ), ComparePatches );
    Log_Print( LOG_SYS, "%d functions in the %d programs and overlays, %d without a native version",
               count, (int)( m - portModules ), missing );
}

// the bytes of the jump; without a native function an instruction that stops the program (crash.c names the function)
void Module_WriteJump( unsigned char *jump, unsigned native )
{
    static const unsigned char  undefined[JUMP_SIZE] = { 0x0F, 0x0B, 0x0F, 0x0B, 0x0F, 0x0B, 0x90 };

    memcpy( jump, undefined, JUMP_SIZE );
    if ( native ) {
        jump[0] = 0xB8;
        memcpy( &jump[1], &native, 4 );
        jump[5] = 0xFF;
        jump[6] = 0xE0;
    }
}

void Module_PatchSector( int sector, unsigned char *data )
{
    unsigned    start = sector * SECTOR_BYTES;
    int         low = 0, high = patchCount;

    // the first jump that ends in this sector: one may start at the end of the sector before
    while ( low < high ) {
        int mid = ( low + high ) / 2;

        if ( patches[mid].pos + JUMP_SIZE <= start ) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    for ( ; low < patchCount && patches[low].pos < start + SECTOR_BYTES; low++ ) {
        unsigned char   jump[JUMP_SIZE];
        unsigned        i;

        Module_WriteJump( jump, patches[low].native );
        for ( i = 0; i < JUMP_SIZE; i++ ) {
            if ( patches[low].pos + i - start < SECTOR_BYTES ) {
                data[patches[low].pos + i - start] = jump[i];
            }
        }
    }
}

int Module_IsNative( unsigned addr )
{
    const unsigned char *code = (const unsigned char *)addr;

    return Mem_IsRam( code, JUMP_SIZE ) && code[0] == 0xB8 && code[5] == 0xFF && code[6] == 0xE0;
}

const char *Module_FunctionAt( unsigned addr )
{
    const module_t      *m;
    const function_t    *f;
    const char          *found = NULL;

    if ( !Mem_IsRam( (void *)addr, 1 ) ) {
        return NULL;
    }
    // several overlays can have a function there; prefer one without a native version, for that is what stops
    for ( m = portModules; m->name; m++ ) {
        for ( f = m->functions; f->addr; f++ ) {
            if ( f->addr == addr && ( !found || !f->native ) ) {
                found = f->name;
            }
        }
    }
    return found;
}

const char *Module_ProgramAt( unsigned entry, unsigned *clearFrom, unsigned *clearTo )
{
    const module_t *m;

    for ( m = portModules; m->name; m++ ) {
        if ( m->entry && m->entry == entry ) {
            *clearFrom = m->clearFrom;
            *clearTo = m->clearTo;
            return m->name;
        }
    }
    return NULL;
}

int Module_MapAt( unsigned entry )
{
    static unsigned     last;
    static int          map = -1;
    const module_t      *m;
    const function_t    *f;
    unsigned            native;

    if ( !Module_IsNative( entry ) ) {
        return -1;
    }
    memcpy( &native, (const unsigned char *)entry + 1, 4 );
    if ( native == last ) {
        return map;
    }
    last = native;
    map = -1;
    for ( m = portModules; m->name; m++ ) {
        for ( f = m->functions; f->addr; f++ ) {
            if ( f->addr == entry && f->native == native && !strncmp( m->name, "cdstg", 5 ) ) {
                map = atoi( m->name + 5 );
            }
        }
    }
    return map;
}
