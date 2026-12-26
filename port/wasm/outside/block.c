// block.c -- the memory of the 64-bit program: one block of 8 GB of addresses, of which little is used
//
// Inside, an address has 32 bits, as on the console, and every access adds the place of the block to it. So the console's memory is at 0x80000000 of the block,
// the scratchpad at 0x1F800000, and our own variables (port/wasm.mk) begin at 2 MB. As on the console its memory is at 0 as well: a read through NULL
// gives what the console gives, and a write goes where it went there. And behind its 2 MB the same 2 MB follow three times more, up to 0x80800000: an animation
// that goes on when its file has made room for another (Btl_StepQuadAnim, after a Guardian) reads there.
//
// An access may add up to 4 GB more to an address (a[i - 1] of a table, with the table's address in the instruction): in 32 bits that comes round to the front again, but the
// machine calculates with 64. So the block stands there twice, its second half with the same memory as the first.
//
// All else in the 8 GB is closed: an access there is a fault of the processor (crash.c), and nothing has to be looked at before one.
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include "outside.h"

#define HALF            0x100000000ull
#define PAGE            0x10000u                // of wasm
#define OWN_MOST        0x20000000u             // our variables and all that malloc gives: --max-memory in port/wasm.mk

uint8_t     *block;

// what lies where, and at which place in the file that is behind it
static const struct {
    u32         address, size, inFile;
} parts[] = {
    { 0,            0x200000,               0 },                    // the console's memory,
    { 0x80000000,   0x200000,               0 },
    { 0x80200000,   0x200000,               0 },
    { 0x80400000,   0x200000,               0 },
    { 0x80600000,   0x200000,               0 },
    { 0x200000,     OWN_MOST - 0x200000,    0x200000 },             // ours,
    { 0x1F800000,   PAGE,                   OWN_MOST },             // the scratchpad (within ours: see Block_Make),
    { 0xBFC00000,   PAGE,                   OWN_MOST + PAGE }       // and where the console starts (BIOS_RESET)
};

#define PARTS           ( sizeof( parts ) / sizeof( *parts ) )
#ifndef MAP_NORESERVE
#define MAP_NORESERVE   0
#endif
#define SCRATCHPAD      0x1F800000u

// Memory without a name that can stand at more than one address.
static int OpenMemory( void )
{
#ifdef ON_LINUX
    return memfd_create( "wildarms", MFD_CLOEXEC );
#else
    char        name[PATH_MAX];
    const char  *folder = getenv( "TMPDIR" );
    int         file;

    snprintf( name, sizeof( name ), "/wildarms-%d", (int)getpid() );        // a Mac takes 31 characters
    shm_unlink( name );                                 // of a program with the same number that ended between these two lines
    file = shm_open( name, O_RDWR | O_CREAT | O_EXCL, 0600 );
    if ( file >= 0 ) {
        shm_unlink( name );
        return file;
    }
    snprintf( name, sizeof( name ), "%s/wildarms-XXXXXX", folder ? folder : "/tmp" );       // an ordinary file will do as well
    file = mkstemp( name );
    if ( file >= 0 ) {
        unlink( name );
        fcntl( file, F_SETFD, FD_CLOEXEC );
    }
    return file;
#endif
}

void Block_Make( void )
{
    int         file = OpenMemory();
    unsigned    i, half;

    block = mmap( NULL, 2 * HALF, PROT_NONE, MAP_PRIVATE | MAP_ANON | MAP_NORESERVE, -1, 0 );
    if ( block == MAP_FAILED || file < 0 || ftruncate( file, OWN_MOST + 2 * PAGE ) ) {
        Crash_Stop( "no room for the console's memory: %s", strerror( errno ) );
    }
    for ( half = 0; half < 2; half++ ) {
        for ( i = 0; i < PARTS; i++ ) {
            if ( mmap( block + half * HALF + parts[i].address, parts[i].size, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED, file, parts[i].inFile ) == MAP_FAILED ) {
                Crash_Stop( "no memory at 0x%08X: %s", parts[i].address, strerror( errno ) );
            }
        }
    }
    close( file );
    env.memory.data = block;
    env.memory.data_end = block + HALF;
    env.memory.page_size = PAGE;
    env.memory.pages = wasm2c_game_min_env_memory;
    env.memory.max_pages = SCRATCHPAD / PAGE;           // malloc's memory ends before the scratchpad
    env.memory.size = HALF;                             // for the copies of whole pieces, which ask: the processor answers for these too
}

int Block_Has( const void *p, u32 *address )
{
    if ( (const uint8_t *)p < block || (const uint8_t *)p >= block + 2 * HALF ) {
        return 0;
    }
    *address = (const uint8_t *)p - block;
    return 1;
}

// for malloc, in pages; all of it is there already
uint64_t wasm_rt_grow_memory( wasm_rt_memory_t *memory, uint64_t more )
{
    static pthread_mutex_t  lock = PTHREAD_MUTEX_INITIALIZER;
    uint64_t                before;

    pthread_mutex_lock( &lock );
    before = memory->pages;
    if ( more > memory->max_pages - before ) {
        before = (u32)-1;
    } else {
        memory->pages += more;
    }
    pthread_mutex_unlock( &lock );
    return before;
}
