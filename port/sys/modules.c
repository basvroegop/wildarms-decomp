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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "modules.h"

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
    const moduleRange_t *ranges;    // what in it is no data that the port reads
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

// Again when the disc has other files (mods.c).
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
    patches = realloc( patches, count * sizeof( *patches ) );
    patchCount = 0;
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

/* ===== For mods (modcheck.c) ===== */

int Module_Place( int number, modulePlace_t *to )
{
    const module_t *m = &portModules[number];

    if ( !m->name ) {
        return 0;
    }
    to->name = m->name;
    to->file = m->file;
    to->offset = m->offset;
    to->base = m->base;
    to->isProgram = m->entry != 0;
    to->ranges = m->ranges;
    for ( to->end = 0; m->ranges[to->end].kind; to->end++ ) {
    }
    to->end = m->ranges[to->end].from;
    return 1;
}

static const char *FunctionOf( const module_t *m, unsigned addr, int isStart )
{
    const function_t    *f = m->functions;
    int                 low = 0, high = 0;

    while ( f[high].addr ) {
        high++;
    }
    while ( low < high ) {
        int mid = ( low + high ) / 2;

        if ( f[mid].addr <= addr ) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return low && ( !isStart || f[low - 1].addr == addr ) ? f[low - 1].name : NULL;
}

const char *Module_FunctionNear( int number, unsigned addr )
{
    return FunctionOf( &portModules[number], addr, 0 );
}

int Module_IsStart( int number, unsigned addr )
{
    const module_t *m;

    if ( FunctionOf( &portModules[number], addr, 1 ) ) {
        return 1;
    }
    for ( m = portModules; m->name && strcmp( m->name, "main" ); m++ ) {
    }
    return m->name && !portModules[number].entry && FunctionOf( m, addr, 1 );
}

/* ===== For the maps (port/game/services.c) ===== */

int Module_IsMapFunction( int map, unsigned address, const char *name )
{
    char            program[16];
    const module_t  *m;
    const char      *found;

    snprintf( program, sizeof( program ), "cdstg%03d", map );
    for ( m = portModules; m->name && strcmp( m->name, program ); m++ ) {
    }
    found = m->name ? FunctionOf( m, address, 1 ) : NULL;
    return found && !strcmp( found, name );
}

/* ===== For save states ===== */

typedef struct {
    const module_t      *module;
    const function_t    *function;
} place_t;

static place_t  *byNative;                          // all with a native function, in the order of that. Several programs may share one: then the first
static int      nativeCount;

static int CompareNative( const void *a, const void *b )
{
    const place_t   *pa = a, *pb = b;

    if ( pa->function->native != pb->function->native ) {
        return pa->function->native < pb->function->native ? -1 : 1;
    }
    if ( pa->module != pb->module ) {
        return pa->module < pb->module ? -1 : 1;
    }
    return pa->function < pb->function ? -1 : pa->function > pb->function;
}

// the first of those with this native function, so that every build says the same of a jump; NULL: none has it
static const place_t *PlaceOf( unsigned native )
{
    int low = 0, high = nativeCount;

    while ( low < high ) {
        int mid = ( low + high ) / 2;

        if ( byNative[mid].function->native < native ) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return low < nativeCount && byNative[low].function->native == native ? &byNative[low] : NULL;
}

static void SortNative( void )
{
    const module_t      *m;
    const function_t    *f;

    byNative = malloc( patchCount * sizeof( *byNative ) );
    for ( m = portModules; m->name; m++ ) {
        for ( f = m->functions; f->addr; f++ ) {
            if ( f->native ) {
                byNative[nativeCount].module = m;
                byNative[nativeCount++].function = f;
            }
        }
    }
    qsort( byNative, nativeCount, sizeof( *byNative ), CompareNative );
}

unsigned Module_TakeJumps( unsigned char *memory, jump_t *to )
{
    unsigned at, count = 0;

    if ( !byNative ) {
        SortNative();
    }
    for ( at = 0; at < RAM_SIZE - JUMP_SIZE; at += 4 ) {
        unsigned char   *jump = memory + at;
        const place_t   *found;
        unsigned        native;

        if ( jump[0] != 0xB8 || jump[5] != 0xFF || jump[6] != 0xE0 ) {
            continue;
        }
        memcpy( &native, &jump[1], 4 );
        found = PlaceOf( native );
        if ( !found ) {
            continue;
        }
        if ( to ) {
            to[count].at = RAM_BASE + at;
            to[count].function = found->function->addr;
            memset( to[count].module, 0, sizeof( to->module ) );
            memcpy( to[count].module, found->module->name, strnlen( found->module->name, sizeof( to->module ) ) );
            memset( &jump[1], 0, 4 );
        }
        count++;
    }
    return count;
}

int Module_GiveJumps( unsigned char *memory, const jump_t *from, unsigned count )
{
    const module_t      *m = NULL;
    const function_t    *f = NULL;

    for ( ; count; count--, from++ ) {
        if ( from->at - RAM_BASE > RAM_SIZE - JUMP_SIZE ) {
            return 0;
        }
        if ( !m || strncmp( m->name, from->module, sizeof( from->module ) ) ) {
            for ( m = portModules; m->name && strncmp( m->name, from->module, sizeof( from->module ) ); m++ ) {
            }
            f = m->functions;                       // of the list's end: NULL
        }
        if ( !f ) {
            return 0;
        }
        if ( !f->addr || f->addr > from->function ) {
            f = m->functions;                       // they mostly come in their order
        }
        while ( f->addr && f->addr != from->function ) {
            f++;
        }
        if ( !f->addr ) {
            return 0;
        }
        if ( memory ) {
            Module_WriteJump( memory + ( from->at - RAM_BASE ), f->native );    // one that only the program of the state had: as from the disc
        }
    }
    return 1;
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
