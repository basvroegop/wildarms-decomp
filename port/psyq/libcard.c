// libcard.c -- the memory cards: the BIOS's card calls and the files on a card ("bu00:NAME", "bu10:NAME")
//
// A card has 1024 sectors of 128 bytes in 16 blocks. Block 0 is the directory: sector 0 says that the card is formatted,
// sectors 1 to 15 describe blocks 1 to 15, sectors 16 to 35 list worn-out sectors. A file takes whole blocks, linked by
// the directory. Reading and writing takes no time here: the event that says "done" comes before the call returns. The
// images themselves are port/sys/card.c's. Their files on the disk change when the game is through with something
// (Settle): the game writes a save to a file __tmp_file and then gives it its name.
#include <sys/types.h>
#include <sys/file.h>
#include <kernel.h>
#include <libapi.h>
#include "port.h"
#include "interrupt.h"

#define BLOCK_SECTORS       64
#define BLOCK_BYTES         ( BLOCK_SECTORS * CARD_SECTOR_BYTES )
#define DIR_SECTORS         16
#define DIR_ENTRIES         15
#define FORMAT_SECTORS      64
#define NO_BLOCK            0xFFFF

// what a block is used for (dirEntry_t.state)
#define BLOCK_FIRST         0x51
#define BLOCK_MIDDLE        0x52
#define BLOCK_LAST          0x53
#define BLOCK_FREE          0xA0            // + 1, 2, 3: the same three, of an erased file
#define ERASED              0x50            // from a block in use to the same one, erased

// A directory sector: the block of the same number
typedef struct {
    unsigned char   state;
    unsigned char   unused[3];
    unsigned long   size;                   // of the file in bytes, in its first block
    unsigned short  next;                   // the file's next block less one
    char            name[21];
    unsigned char   rest[96];
    unsigned char   sum;                    // the exclusive or of the other bytes
} __attribute__(( packed )) dirEntry_t;

typedef struct {
    dirEntry_t      head;                   // sector 0: "MC"
    dirEntry_t      entries[DIR_ENTRIES];
} directory_t;

_Static_assert( sizeof( dirEntry_t ) == CARD_SECTOR_BYTES, "a directory entry is one sector" );
_Static_assert( sizeof( directory_t ) == DIR_SECTORS * CARD_SECTOR_BYTES, "the directory is 16 sectors" );

/* ===== The directory ===== */

static int Sum( const void *sector )
{
    const unsigned char *p = sector;
    int                 i, sum = 0;

    for ( i = 0; i < CARD_SECTOR_BYTES - 1; i++ ) {
        sum ^= p[i];
    }
    return sum;
}

static int IsFormatted( const directory_t *dir )
{
    const char *magic = (const char *)&dir->head;

    // Not the checksum: cards made by some converters have a wrong one here, and the console takes them.
    return magic[0] == 'M' && magic[1] == 'C';
}

// Reads a card's directory; 0 without a card or on one that is not formatted.
static int ReadDirectory( int slot, directory_t *dir )
{
    int i;

    if ( Card_State( slot ) == CARD_ABSENT || !Card_Read( slot, 0, DIR_SECTORS, dir ) || !IsFormatted( dir ) ) {
        return 0;
    }
    for ( i = 0; i < DIR_ENTRIES; i++ ) {
        if ( Sum( &dir->entries[i] ) != dir->entries[i].sum ) {
            Log_Print( LOG_CARD, "card %d: directory entry %d is damaged, not used", slot + 1, i + 1 );
            dir->entries[i].state = 0xFF;           // not a file and not free
        }
    }
    return 1;
}

// Whether the game is busy with a file: __tmp_file is on the card.
static int IsBusy( const directory_t *dir )
{
    static const char   tmp[] = "__tmp_file";
    int                 i, k;

    for ( i = 0; i < DIR_ENTRIES; i++ ) {
        for ( k = 0; tmp[k] && dir->entries[i].name[k] == tmp[k]; k++ ) {
        }
        if ( dir->entries[i].state == BLOCK_FIRST && !tmp[k] ) {
            return 1;
        }
    }
    return 0;
}

// Something on the card has changed: does the file on the disk follow? Not while the game writes a new save. Erasing is
// how a save over an older one begins, so after that it takes half a second. Else at once. 0 when the disk refuses.
static int Settle( int slot, const directory_t *dir, int soon )
{
    if ( IsBusy( dir ) ) {
        return 1;
    }
    if ( soon ) {
        Card_SaveSoon( slot );
        return 1;
    }
    return Card_Save( slot );
}

// Writes the whole directory in one go, so that no file is ever half there.
static int WriteDirectory( int slot, directory_t *dir )
{
    int i;

    for ( i = 0; i < DIR_ENTRIES; i++ ) {
        if ( dir->entries[i].state == 0xFF ) {
            Card_Read( slot, 1 + i, 1, &dir->entries[i] );      // as it was
        } else {
            dir->entries[i].sum = Sum( &dir->entries[i] );
        }
    }
    dir->head.sum = Sum( &dir->head );
    if ( !Card_Write( slot, 0, DIR_SECTORS, dir ) ) {
        return 0;
    }
    Card_ClearNew( slot );
    return 1;
}

static void FormatCard( int slot )
{
    static unsigned char    sectors[FORMAT_SECTORS][CARD_SECTOR_BYTES] __attribute__(( aligned( 4 ) ));
    int                     i, k;

    for ( i = 0; i < FORMAT_SECTORS; i++ ) {
        for ( k = 0; k < CARD_SECTOR_BYTES; k++ ) {
            sectors[i][k] = 0;
        }
        if ( i == 0 || i == FORMAT_SECTORS - 1 ) {      // the last one is where a new card is tried out
            sectors[i][0] = 'M';
            sectors[i][1] = 'C';
        } else if ( i < DIR_SECTORS ) {
            sectors[i][0] = BLOCK_FREE;
            sectors[i][8] = sectors[i][9] = 0xFF;
        } else if ( i < 36 ) {                          // the list of worn-out sectors: none
            sectors[i][0] = sectors[i][1] = sectors[i][2] = sectors[i][3] = 0xFF;
            sectors[i][8] = sectors[i][9] = 0xFF;
        }
        sectors[i][CARD_SECTOR_BYTES - 1] = Sum( sectors[i] );
    }
    if ( Card_KeepOld( slot ) && Card_Write( slot, 0, FORMAT_SECTORS, sectors ) && Card_Save( slot ) ) {
        Card_ClearNew( slot );
    }
}

/* ===== Names ===== */

static int SameName( const char *a, const char *b )
{
    int i;

    for ( i = 0; i < 20 && a[i] == b[i]; i++ ) {
        if ( !a[i] ) {
            return 1;
        }
    }
    return i == 20;
}

// "bu00:NAME" or "bu10:NAME": the slot, and the name; -1 for another device
static int SplitPath( const char *path, const char **name )
{
    if ( path[0] != 'b' || path[1] != 'u' || ( path[2] != '0' && path[2] != '1' ) || path[3] != '0' || path[4] != ':' ) {
        return -1;
    }
    *name = path + 5;
    return path[2] - '0';
}

static int FindFile( const directory_t *dir, const char *name, int state )
{
    int i;

    for ( i = 0; i < DIR_ENTRIES; i++ ) {
        if ( dir->entries[i].state == state && SameName( dir->entries[i].name, name ) ) {
            return i;
        }
    }
    return -1;
}

// The blocks of the file that starts at entry first, in order: how many, or 0 when the chain is broken.
static int FileBlocks( const directory_t *dir, int first, int blocks[DIR_ENTRIES] )
{
    int erased = dir->entries[first].state >= BLOCK_FREE ? ERASED : 0;
    int want = ( dir->entries[first].size + BLOCK_BYTES - 1 ) / BLOCK_BYTES;
    int count = 0, at = first;

    while ( at < DIR_ENTRIES && count < want ) {
        int state = dir->entries[at].state - erased;

        if ( state != ( count == 0 ? BLOCK_FIRST : BLOCK_MIDDLE ) && !( count > 0 && state == BLOCK_LAST ) ) {
            return 0;
        }
        blocks[count++] = at;
        if ( dir->entries[at].next == NO_BLOCK ) {
            return count == want ? count : 0;
        }
        at = dir->entries[at].next;
    }
    return 0;
}

/* ===== The BIOS's calls on a whole card ===== */

void InitCARD( long val )
{
    Log_Print( LOG_CARD, "InitCARD( %ld )", val );
}

long StartCARD( void )
{
    return 1;
}

long StopCARD( void )
{
    return 1;
}

void _bu_init( void )
{
    Card_Init( FormatCard );
}

void _96_init( void )
{
}

// The next write may go to a card that was just put in; this one always lets it.
void _new_card( void )
{
}

static int ChannelSlot( long chan )
{
    return chan >> 4 & 1;
}

// Is there a card, and is it still the same one?
long _card_info( long chan )
{
    static int  last[2] = { -1, -1 };
    int         slot = ChannelSlot( chan );
    int         state = Card_State( slot );

    if ( state != last[slot] ) {
        Log_Print( LOG_CARD, "_card_info( 0x%lX ): %s", chan,
                   state == CARD_ABSENT ? "no card" : state == CARD_IS_NEW ? "a new card" : "the same card" );
        last[slot] = state;
    }
    Event_Deliver( SwCARD, state == CARD_ABSENT ? EvSpTIMOUT : state == CARD_IS_NEW ? EvSpNEW : EvSpIOE );
    return 1;
}

// Reads the directory: a card that is not formatted reports itself as new.
long _card_load( long chan )
{
    directory_t dir;
    int         slot = ChannelSlot( chan );
    int         state = Card_State( slot );
    int         good = ReadDirectory( slot, &dir );

    Log_Print( LOG_CARD, "_card_load( 0x%lX ): %s", chan,
               state == CARD_ABSENT ? "no card" : good ? "formatted" : "not formatted" );
    Event_Deliver( SwCARD, state == CARD_ABSENT ? EvSpTIMOUT : good ? EvSpIOE : EvSpNEW );
    return 1;
}

// Writes one sector. Without a buffer the console writes what is at address 0, to try the card out; that only ends the
// card's being new here.
long _card_write( long chan, long sector, unsigned char *buf )
{
    int slot = ChannelSlot( chan );
    int there = Card_State( slot ) != CARD_ABSENT;
    int done = there && ( !buf || ( Card_Write( slot, sector, 1, buf ) && Card_Save( slot ) ) );

    Log_Print( LOG_CARD, "_card_write( 0x%lX, %ld, %p ): %s", chan, sector, buf, done ? "done" : "failed" );
    if ( done ) {
        Card_ClearNew( slot );
    }
    Event_Deliver( HwCARD, done ? EvSpIOE : there ? EvSpERROR : EvSpTIMOUT );
    return 1;
}

/* ===== Files ===== */

// "sim:" and other devices of the development system: not there
#define MAX_FILES           16
#define FIRST_FILE          2               // 0 and 1 are the console

static struct {
    int     used, slot, first, flags;
    long    at, size;
} files[MAX_FILES];

// Another game is taken up: what the running one had open is closed. The cards stay as they are.
void CardFiles_Forget( void )
{
    int i;

    for ( i = 0; i < MAX_FILES; i++ ) {
        files[i].used = 0;
    }
}

static int Answer( const char *call, const char *path, int result )
{
    Log_Print( LOG_CARD, "%s( \"%s\" ) = %d", call, path, result );
    return result;
}

long format( char *path )
{
    const char  *name;
    int         slot = SplitPath( path, &name );

    if ( slot < 0 || Card_State( slot ) == CARD_ABSENT ) {
        return Answer( "format", path, 0 );
    }
    FormatCard( slot );
    return Answer( "format", path, Card_State( slot ) == CARD_PRESENT );
}

// Takes the first free blocks for a new file: its entry, or -1.
static int Create( int slot, directory_t *dir, const char *name, int blocks )
{
    int taken[DIR_ENTRIES], count = 0, i, k;

    if ( blocks < 1 || !*name || FindFile( dir, name, BLOCK_FIRST ) >= 0 ) {
        return -1;
    }
    for ( i = 0; i < DIR_ENTRIES && count < blocks; i++ ) {
        if ( ( dir->entries[i].state & 0xF0 ) == BLOCK_FREE ) {
            taken[count++] = i;
        }
    }
    if ( count < blocks ) {
        return -1;
    }
    for ( i = 0; i < count; i++ ) {
        dirEntry_t *entry = &dir->entries[taken[i]];

        for ( k = 0; k < CARD_SECTOR_BYTES; k++ ) {
            ( (unsigned char *)entry )[k] = 0;
        }
        entry->state = i == 0 ? BLOCK_FIRST : i == count - 1 ? BLOCK_LAST : BLOCK_MIDDLE;
        entry->next = i == count - 1 ? NO_BLOCK : taken[i + 1];
    }
    dir->entries[taken[0]].size = blocks * BLOCK_BYTES;
    for ( i = 0; i < 20 && name[i]; i++ ) {
        dir->entries[taken[0]].name[i] = name[i];
    }
    return WriteDirectory( slot, dir ) && Settle( slot, dir, 0 ) ? taken[0] : -1;
}

long open( char *path, unsigned long flags )
{
    directory_t dir;
    const char  *name;
    int         slot = SplitPath( path, &name );
    int         first, i;

    if ( slot < 0 || !ReadDirectory( slot, &dir ) ) {
        return Answer( "open", path, -1 );
    }
    first = flags & O_CREAT ? Create( slot, &dir, name, flags >> 16 ) : FindFile( &dir, name, BLOCK_FIRST );
    for ( i = FIRST_FILE; first >= 0 && i < MAX_FILES; i++ ) {
        if ( !files[i].used ) {
            files[i].used = 1;
            files[i].slot = slot;
            files[i].first = first;
            files[i].flags = flags;
            files[i].at = 0;
            files[i].size = dir.entries[first].size;
            return Answer( "open", path, i );
        }
    }
    return Answer( "open", path, -1 );
}

static int IsOpen( long fd )
{
    return fd >= FIRST_FILE && fd < MAX_FILES && files[fd].used;
}

long close( long fd )
{
    if ( !IsOpen( fd ) ) {
        return -1;
    }
    files[fd].used = 0;
    return fd;
}

long lseek( long fd, long offset, long from )
{
    if ( !IsOpen( fd ) ) {
        return -1;
    }
    offset += from == SEEK_CUR ? files[fd].at : from == SEEK_END ? files[fd].size : 0;
    if ( offset < 0 || offset > files[fd].size || offset % CARD_SECTOR_BYTES ) {
        return -1;
    }
    files[fd].at = offset;
    return offset;
}

// Reads or writes whole sectors. A file opened with O_NOWAIT answers 0 and tells the end with an event; the place in the
// file is the caller's to set then.
static long Transfer( long fd, unsigned char *buf, long n, int writing )
{
    directory_t dir;
    int         blocks[DIR_ENTRIES];
    int         slot, count, done = 1;
    long        at, left;

    if ( !IsOpen( fd ) || n < 0 || n % CARD_SECTOR_BYTES || files[fd].at + n > files[fd].size
         || !( files[fd].flags & ( writing ? O_WRONLY : O_RDONLY ) ) ) {
        Log_Print( LOG_CARD, "%s( %ld, %p, 0x%lX ) refused", writing ? "write" : "read", fd, buf, n );
        return -1;
    }
    slot = files[fd].slot;
    count = ReadDirectory( slot, &dir ) ? FileBlocks( &dir, files[fd].first, blocks ) : 0;
    for ( at = files[fd].at, left = n; done && left > 0; ) {
        int block = at / BLOCK_BYTES;
        int sector = at % BLOCK_BYTES / CARD_SECTOR_BYTES;
        int sectors = left / CARD_SECTOR_BYTES;

        if ( sectors > BLOCK_SECTORS - sector ) {
            sectors = BLOCK_SECTORS - sector;
        }
        if ( block >= count ) {
            done = 0;                               // taken out, or another card
            break;
        }
        sector += ( blocks[block] + 1 ) * BLOCK_SECTORS;
        done = writing ? Card_Write( slot, sector, sectors, buf ) : Card_Read( slot, sector, sectors, buf );
        at += sectors * CARD_SECTOR_BYTES;
        buf += sectors * CARD_SECTOR_BYTES;
        left -= sectors * CARD_SECTOR_BYTES;
    }
    if ( writing && done ) {
        done = Settle( slot, &dir, 0 );
    }
    Log_Print( LOG_CARD, "%s( %ld, 0x%lX ) at 0x%lX: %s", writing ? "write" : "read", fd, n, files[fd].at,
               done ? "done" : "failed" );
    if ( files[fd].flags & O_NOWAIT ) {
        Event_Deliver( SwCARD, done ? EvSpIOE : Card_State( slot ) == CARD_ABSENT ? EvSpTIMOUT : EvSpERROR );
        return 0;
    }
    files[fd].at = done ? at : files[fd].at;
    return done ? n : -1;
}

long read( long fd, void *buf, long n )
{
    return Transfer( fd, buf, n, 0 );
}

long write( long fd, void *buf, long n )
{
    return Transfer( fd, buf, n, 1 );
}

// Erases a file, or takes that back: its blocks keep everything but their state until another file needs them.
static int SetErased( char *path, int from, int by )
{
    directory_t dir;
    const char  *name;
    int         blocks[DIR_ENTRIES];
    int         slot = SplitPath( path, &name );
    int         first, count, i;

    if ( slot < 0 || !ReadDirectory( slot, &dir ) || ( by < 0 && FindFile( &dir, name, BLOCK_FIRST ) >= 0 ) ) {
        return 0;
    }
    first = FindFile( &dir, name, from );
    count = first < 0 ? 0 : FileBlocks( &dir, first, blocks );
    if ( first >= 0 && !count && by > 0 ) {
        blocks[count++] = first;                    // a broken chain: at least the file goes
    }
    for ( i = 0; i < count; i++ ) {
        dir.entries[blocks[i]].state += by;
    }
    return count && WriteDirectory( slot, &dir ) && Settle( slot, &dir, 1 );
}

long erase( char *path )
{
    return Answer( "erase", path, SetErased( path, BLOCK_FIRST, ERASED ) );
}

long undelete( char *path )
{
    return Answer( "undelete", path, SetErased( path, BLOCK_FIRST + ERASED, -ERASED ) );
}

long rename( char *from, char *to )
{
    directory_t dir;
    const char  *oldName, *newName;
    int         slot = SplitPath( from, &oldName );
    int         first, i, done = 0;

    if ( slot >= 0 && SplitPath( to, &newName ) == slot && *newName && ReadDirectory( slot, &dir ) ) {
        first = FindFile( &dir, oldName, BLOCK_FIRST );
        if ( first >= 0 && FindFile( &dir, newName, BLOCK_FIRST ) < 0 ) {
            for ( i = 0; i < 21; i++ ) {
                dir.entries[first].name[i] = 0;
            }
            for ( i = 0; i < 20 && newName[i]; i++ ) {
                dir.entries[first].name[i] = newName[i];
            }
            done = WriteDirectory( slot, &dir ) && Settle( slot, &dir, 0 );
        }
    }
    Log_Print( LOG_CARD, "rename( \"%s\", \"%s\" ) = %d", from, to, done );
    return done;
}

/* ===== Listing ===== */

static struct {
    int     slot, next;
    char    pattern[21];
} listing;

// '?' stands for any character, '*' for the rest of the name.
static int Matches( const char *pattern, const char *name )
{
    int i;

    for ( i = 0; i < 20; i++ ) {
        if ( pattern[i] == '*' ) {
            return 1;
        }
        if ( pattern[i] != name[i] && !( pattern[i] == '?' && name[i] ) ) {
            return 0;
        }
        if ( !name[i] ) {
            return 1;
        }
    }
    return 1;
}

struct DIRENTRY *nextfile( struct DIRENTRY *entry )
{
    directory_t dir;
    int         i;

    if ( !ReadDirectory( listing.slot, &dir ) ) {
        return 0;
    }
    while ( listing.next < DIR_ENTRIES ) {
        const dirEntry_t *file = &dir.entries[listing.next++];

        if ( file->state == BLOCK_FIRST && Matches( listing.pattern, file->name ) ) {
            for ( i = 0; i < 20; i++ ) {
                entry->name[i] = file->name[i];
            }
            entry->attr = file->state & 0xF0;
            entry->size = file->size;
            entry->head = listing.next;             // its first block
            return entry;
        }
    }
    return 0;
}

struct DIRENTRY *firstfile( char *path, struct DIRENTRY *entry )
{
    const char  *name;
    int         slot = SplitPath( path, &name );
    int         i;

    if ( slot < 0 ) {
        return 0;
    }
    listing.slot = slot;
    listing.next = 0;
    for ( i = 0; i < 20 && name[i]; i++ ) {
        listing.pattern[i] = name[i];
    }
    listing.pattern[i] = 0;
    entry = nextfile( entry );
    Log_Print( LOG_CARD, "firstfile( \"%s\" ): %.20s", path, entry ? entry->name : "none" );
    return entry;
}
