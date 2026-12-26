// block.c -- for Windows, in place of port/wasm/outside/block.c, which says what the block is: 8 GB of addresses of which little is used
//
// All of them are asked for as a "placeholder", which can be cut into pieces; each piece is then replaced by memory, without a moment in which anybody else could
// take the place. Memory here has to be promised by the system (or its page file) before it is used. So the inside's own is only reserved at first, and promised
// piece by piece as malloc grows: else 500 MB would be asked for of which the game uses a tenth.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <pthread.h>
#include "outside.h"

#define HALF            0x100000000ull
#define PAGE            0x10000u                // of wasm, and the least that Windows can put somewhere
#define CONSOLE_SIZE    0x200000u
#define SCRATCHPAD      0x1F800000u
#define FILE_SIZE       ( SCRATCHPAD + 2 * PAGE )

uint8_t     *block;

static const struct {
    u32         address, size, inFile;
} parts[] = {
    { 0,            CONSOLE_SIZE,                       0 },                    // the console's memory,
    { 0x80000000,   CONSOLE_SIZE,                       0 },
    { 0x80200000,   CONSOLE_SIZE,                       0 },
    { 0x80400000,   CONSOLE_SIZE,                       0 },
    { 0x80600000,   CONSOLE_SIZE,                       0 },
    { CONSOLE_SIZE, SCRATCHPAD + PAGE - CONSOLE_SIZE,   CONSOLE_SIZE },         // ours, and the scratchpad behind it,
    { 0xBFC00000,   PAGE,                               SCRATCHPAD + PAGE }     // and where the console starts (BIOS_RESET)
};

typedef PVOID (WINAPI *alloc2_t)( HANDLE, PVOID, SIZE_T, ULONG, ULONG, void *, ULONG );
typedef PVOID (WINAPI *map3_t)( HANDLE, HANDLE, PVOID, ULONG64, SIZE_T, ULONG, ULONG, void *, ULONG );

// Of one of the parts. What is promised at one address is so at every other at which the same memory stands.
static int Promise( u32 address, u32 size )
{
    return VirtualAlloc( block + address, size, MEM_COMMIT, PAGE_READWRITE ) != NULL;
}

void Block_Make( void )
{
    HMODULE     base = GetModuleHandleA( "kernelbase.dll" );
    alloc2_t    alloc2 = (alloc2_t)(void *)GetProcAddress( base, "VirtualAlloc2" );
    map3_t      map3 = (map3_t)(void *)GetProcAddress( base, "MapViewOfFile3" );
    HANDLE      file = CreateFileMappingW( INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE | SEC_RESERVE, 0, FILE_SIZE, NULL );
    unsigned    i, half;

    block = alloc2 && map3 ? alloc2( GetCurrentProcess(), NULL, 2 * HALF, MEM_RESERVE | MEM_RESERVE_PLACEHOLDER, PAGE_NOACCESS, NULL, 0 ) : NULL;
    if ( !block ) {                                         // older than Windows 10 of 2018, or Wine: find a place, let go of it, and be quick
        map3 = NULL;
        block = VirtualAlloc( NULL, 2 * HALF, MEM_RESERVE, PAGE_NOACCESS );
        VirtualFree( block, 0, MEM_RELEASE );
    }
    if ( !block || !file ) {
        Crash_Stop( "no room for the console's memory: error %lu of Windows", GetLastError() );
    }
    for ( half = 0; half < 2; half++ ) {
        for ( i = 0; i < sizeof( parts ) / sizeof( *parts ); i++ ) {
            uint8_t *at = block + half * HALF + parts[i].address, *is;

            if ( map3 ) {
                VirtualFree( at, parts[i].size, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER );       // cut out of what is around it; it may be a piece already
                is = map3( file, GetCurrentProcess(), at, parts[i].inFile, parts[i].size, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, NULL, 0 );
            } else {
                is = MapViewOfFileEx( file, FILE_MAP_WRITE, 0, parts[i].inFile, parts[i].size, at );
            }
            if ( is != at ) {
                Crash_Stop( "no memory at 0x%08X: error %lu of Windows", parts[i].address, GetLastError() );
            }
        }
    }
    CloseHandle( file );
    env.memory.data = block;
    env.memory.data_end = block + HALF;
    env.memory.page_size = PAGE;
    env.memory.pages = wasm2c_game_min_env_memory;
    env.memory.max_pages = SCRATCHPAD / PAGE;               // malloc's memory ends before the scratchpad
    env.memory.size = HALF;                                 // for the copies of whole pieces, which ask: the processor answers for these too
    if ( !Promise( 0, CONSOLE_SIZE ) || !Promise( CONSOLE_SIZE, wasm2c_game_min_env_memory * PAGE - CONSOLE_SIZE ) || !Promise( SCRATCHPAD, PAGE ) || !Promise( 0xBFC00000, PAGE ) ) {
        Crash_Stop( "not enough memory is free: error %lu of Windows", GetLastError() );
    }
}

int Block_Has( const void *p, u32 *address )
{
    if ( (const uint8_t *)p < block || (const uint8_t *)p >= block + 2 * HALF ) {
        return 0;
    }
    *address = (const uint8_t *)p - block;
    return 1;
}

// for malloc, in pages
uint64_t wasm_rt_grow_memory( wasm_rt_memory_t *memory, uint64_t more )
{
    static pthread_mutex_t  lock = PTHREAD_MUTEX_INITIALIZER;
    uint64_t                before;

    pthread_mutex_lock( &lock );
    before = memory->pages;
    if ( more > memory->max_pages - before || ( more && !Promise( before * PAGE, more * PAGE ) ) ) {
        before = (u32)-1;
    } else {
        memory->pages += more;
    }
    pthread_mutex_unlock( &lock );
    return before;
}
