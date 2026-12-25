// seen.c -- what the player has seen of each map, for the maps of minimap.c, and how that lasts from one day to the next. And the
// monsters whose HP the spell Analyze has told, for the bars of hpbars.c: they are kept the same way
//
// It belongs to a save, and the save stays as the game makes it. So it goes into a file of the port's own beside the memory card:
// card1.mcd.maps beside card1.mcd, with a part for each save. A part is found by a sum over the save's own data. That sum is the
// same wherever the save is copied to, and another one after every save, for the time played is in it. What follows from that:
//
// - A card that comes without the file, or a save that the file does not know, is loaded as ever, and the maps begin empty.
// - A save that is copied within the game takes its maps along, also to the other card. One copied by another program has them as long
//   as the file here knows it.
// - What belongs to no save on the card stays for a while: the card may have been swapped for an older one. The newest 15 are kept.
//
// The file is written just before the card (card.c): whatever ends the program in between, the save that counts has its maps. A file
// that is damaged, missing, or cannot be read or written harms nothing: a line in the log says so.
//
// The file: "WAMAPS1\n", then for each save its sum (8 bytes), the length of the rest and the rest, and at the end a sum over all of
// it (4 bytes). The rest is, for each map: its number, how many starts, columns and rows, the starts, and the tiles row by row as
// lengths of runs, unseen ones first. Numbers are written seven bits to a byte.
// The analyzed monsters come after the last map: where a map would have its number there is ANALYZED, then how many, and their numbers. A
// port from before them stops there, and has the maps.
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>
#include "port.h"
#include "seen.h"

#define MAPS            128
#define ANALYZED        MAPS                    // in the file, in place of the number of a map
#define KINDS           256                     // of monsters
#define SIDE_MOST       1024                    // tiles; the largest of the game's maps has 256

static seenMap_t        seen[MAPS];
static unsigned char    analyzed[KINDS / 8];    // a bit for each

void Seen_Forget( void )
{
    int i;

    memset( analyzed, 0, sizeof( analyzed ) );
    for ( i = 0; i < MAPS; i++ ) {
        free( seen[i].tiles );
        memset( &seen[i], 0, sizeof( seen[i] ) );
    }
}

seenMap_t *Seen_Map( int map, int cols, int rows )
{
    seenMap_t *to = &seen[map];

    if ( map < 0 || map >= MAPS || cols <= 0 || rows <= 0 || cols > SIDE_MOST || rows > SIDE_MOST ) {
        return NULL;
    }
    if ( !to->tiles || to->cols != cols || to->rows != rows ) {
        free( to->tiles );
        memset( to, 0, sizeof( *to ) );
        to->tiles = calloc( 1, ( cols * rows + 7 ) / 8 );
        to->cols = cols;
        to->rows = rows;
    }
    return to->tiles ? to : NULL;
}

int Seen_HasBeenOn( int map )
{
    return map >= 0 && map < MAPS && seen[map].tiles != NULL;
}

int Seen_HasSeen( int map, int col, int row )
{
    const seenMap_t *of = &seen[map];
    int             at = row * of->cols + col;

    return Seen_HasBeenOn( map ) && col >= 0 && col < of->cols && row >= 0 && row < of->rows && of->tiles[at >> 3] >> ( at & 7 ) & 1;
}

void Seen_NoteAnalyzed( int kind )
{
    if ( kind >= 0 && kind < KINDS ) {
        analyzed[kind >> 3] |= 1 << ( kind & 7 );
    }
}

int Seen_HasAnalyzed( int kind )
{
    return kind >= 0 && kind < KINDS && ( analyzed[kind >> 3] >> ( kind & 7 ) & 1 );
}

/* ===== As bytes ===== */

typedef struct {
    unsigned char   *data;
    unsigned        size, room;
} bytes_t;

static void PutBytes( bytes_t *to, const void *data, unsigned size )
{
    if ( to->size + size > to->room ) {
        unsigned char *more = realloc( to->data, ( to->size + size ) * 2 );

        if ( !more ) {
            Port_Stop( "no memory for the maps" );
        }
        to->data = more;
        to->room = ( to->size + size ) * 2;
    }
    memcpy( to->data + to->size, data, size );
    to->size += size;
}

static void PutNumber( bytes_t *to, unsigned number )
{
    unsigned char byte;

    do {
        byte = ( number & 0x7F ) | ( number > 0x7F ) << 7;
        PutBytes( to, &byte, 1 );
        number >>= 7;
    } while ( number );
}

typedef struct {
    const unsigned char *at, *end;
    int                 wrong;                  // it ended too early, or a number was too large
} reader_t;

static unsigned TakeNumber( reader_t *from, unsigned most )
{
    unsigned number = 0, shift = 0, byte = 0x80;

    while ( byte & 0x80 ) {
        if ( from->at >= from->end || shift > 28 ) {
            from->wrong = 1;
            return 0;
        }
        byte = *from->at++;
        number |= ( byte & 0x7F ) << shift;
        shift += 7;
    }
    from->wrong |= number > most;
    return number > most ? 0 : number;
}

static int HasTile( const seenMap_t *map, int at )
{
    return map->tiles[at >> 3] >> ( at & 7 ) & 1;
}

static void Pack( bytes_t *to )
{
    int i, k, at, run, all;

    for ( i = 0; i < MAPS; i++ ) {
        const seenMap_t *map = &seen[i];

        if ( !map->tiles ) {
            continue;
        }
        PutNumber( to, i );
        PutNumber( to, map->startCount );
        PutNumber( to, map->cols );
        PutNumber( to, map->rows );
        for ( k = 0; k < map->startCount; k++ ) {
            PutNumber( to, map->starts[k].x );
            PutNumber( to, map->starts[k].z );
            PutNumber( to, map->starts[k].height );
        }
        all = map->cols * map->rows;
        for ( at = 0, k = 0; at < all; at += run, k = !k ) {
            for ( run = 0; at + run < all && HasTile( map, at + run ) == k; run++ ) {
            }
            PutNumber( to, run );
        }
    }
    for ( i = 0, all = 0; i < KINDS; i++ ) {
        all += Seen_HasAnalyzed( i );
    }
    if ( all ) {
        PutNumber( to, ANALYZED );
        PutNumber( to, all );
        for ( i = 0; i < KINDS; i++ ) {
            if ( Seen_HasAnalyzed( i ) ) {
                PutNumber( to, i );
            }
        }
    }
}

// What cannot be right ends it: what came before is kept.
static void Unpack( reader_t *from )
{
    Seen_Forget();
    while ( from->at < from->end && !from->wrong ) {
        unsigned    number = TakeNumber( from, ANALYZED ), starts, cols, rows, k, at, run, all;
        seenMap_t   *map;

        if ( number == ANALYZED ) {
            for ( k = TakeNumber( from, KINDS ); k > 0; k-- ) {
                number = TakeNumber( from, KINDS - 1 );
                if ( !from->wrong ) {
                    Seen_NoteAnalyzed( number );
                }
            }
            continue;
        }
        starts = TakeNumber( from, SEEN_STARTS );
        cols = TakeNumber( from, SIDE_MOST );
        rows = TakeNumber( from, SIDE_MOST );
        map = from->wrong ? NULL : Seen_Map( number, cols, rows );
        if ( !map ) {
            return;
        }
        for ( k = 0; k < starts; k++ ) {
            map->starts[k].x = TakeNumber( from, SIDE_MOST * 16 );
            map->starts[k].z = TakeNumber( from, SIDE_MOST * 16 );
            map->starts[k].height = TakeNumber( from, 3 );
        }
        map->startCount = from->wrong ? 0 : starts;
        all = cols * rows;
        for ( at = 0, k = 0; at < all && !from->wrong; k = !k ) {
            for ( run = TakeNumber( from, all - at ); run; run--, at++ ) {
                map->tiles[at >> 3] |= k << ( at & 7 );
            }
        }
    }
}

// In a save state (state.c). The caller frees it.
unsigned Seen_Keep( unsigned char **data )
{
    bytes_t now = {};

    Pack( &now );
    *data = now.data;
    return now.size;
}

void Seen_TakeUp( const unsigned char *data, unsigned size )
{
    reader_t from = { data, data + size, 0 };

    Unpack( &from );
}

/* ===== The file ===== */

#define MAGIC           "WAMAPS1\n"
#define MAGIC_SIZE      8
#define FILE_MOST       ( 8 << 20 )
#define PARTS_MOST      256
#define STRANGERS       15                      // parts of saves that are not on the card

typedef unsigned long long sum_t;

typedef struct {
    sum_t               save;
    unsigned            length;
    const unsigned char *data;
} part_t;

typedef struct {
    unsigned char       *data;                  // the parts point into it
    int                 count;                  // the oldest comes first
    part_t              parts[PARTS_MOST];
} mapsFile_t;

static unsigned Sum( const unsigned char *data, unsigned size )
{
    unsigned sum = 2166136261u;

    while ( size-- ) {
        sum = ( sum ^ *data++ ) * 16777619u;
    }
    return sum;
}

// data is a save as the game has it: the block on the card without the header. The part of it that is summed up is what the game puts back
// in place, without the player's drawings before it: those the game's own editors change.
#define SAVE_FROM       0x14AC                  // saveData_t in include/ut0/ut0.h: from the game's state to the buttons
#define SAVE_TO         0x1C78

static sum_t SumOfSave( const unsigned char *data )
{
    sum_t   sum = 14695981039346656037ull;
    int     i;

    for ( i = SAVE_FROM; i < SAVE_TO; i++ ) {
        sum = ( sum ^ data[i] ) * 1099511628211ull;
    }
    return sum;
}

// 0 when there are no maps to be had from it.
static int ReadFile( const char *path, mapsFile_t *file )
{
    int         fd = open( path, O_RDONLY | O_NONBLOCK | O_CLOEXEC );
    struct stat st;
    unsigned    size, have = 0, at = MAGIC_SIZE;

    file->count = 0;
    file->data = NULL;
    if ( fd < 0 || fstat( fd, &st ) ) {
        if ( errno != ENOENT ) {
            Log_Always( "maps: %s: %s", path, strerror( errno ) );
        }
        if ( fd >= 0 ) {
            close( fd );
        }
        return 0;
    }
    size = S_ISREG( st.st_mode ) && st.st_size <= FILE_MOST ? st.st_size : 0;
    file->data = malloc( size + 1 );
    while ( file->data && have < size ) {
        ssize_t n = read( fd, file->data + have, size - have );

        if ( n <= 0 && !( n < 0 && errno == EINTR ) ) {
            break;
        }
        have += n > 0 ? n : 0;
    }
    close( fd );
    if ( !file->data || have != size || size < MAGIC_SIZE + 4 || memcmp( file->data, MAGIC, MAGIC_SIZE )
         || memcmp( &(unsigned){ Sum( file->data, size - 4 ) }, file->data + size - 4, 4 ) ) {
        Log_Always( "maps: %s is damaged or no file of maps: they begin empty", path );
        return 0;
    }
    size -= 4;
    while ( file->count < PARTS_MOST && at + 12 <= size ) {
        part_t *part = &file->parts[file->count];

        memcpy( &part->save, file->data + at, 8 );
        memcpy( &part->length, file->data + at + 8, 4 );
        at += 12;
        if ( part->length > size - at ) {
            break;
        }
        part->data = file->data + at;
        at += part->length;
        file->count++;
    }
    return 1;
}

static const part_t *FindPart( const mapsFile_t *file, sum_t save )
{
    int i;

    for ( i = file->count - 1; i >= 0 && file->parts[i].save != save; i-- ) {
    }
    return i >= 0 ? &file->parts[i] : NULL;
}

// The place of the file for a card: beside the image itself, also when the card's name is a link to it.
static int OpenFolder( const char *card, char *target )
{
    int folder = File_OpenFolder( card, target );

    strncat( target, ".maps", PATH_MAX - 1 - strlen( target ) );
    return folder;
}

static void ReadFor( int slot, mapsFile_t *file )
{
    char        target[PATH_MAX];
    const char  *card = Card_Path( slot );

    file->count = 0;
    file->data = NULL;
    if ( card ) {
        close( OpenFolder( card, target ) );
        ReadFile( target, file );
    }
}

/* ===== A save is loaded, or written ===== */

static mapsFile_t   files[2];

// The game has put a save back in place; its data.
void Seen_Load( const unsigned char *data )
{
    const part_t    *part = NULL;
    sum_t           save = SumOfSave( data );
    int             slot;

    Seen_Forget();
    for ( slot = 0; slot < 2; slot++ ) {
        ReadFor( slot, &files[slot] );
        if ( !part ) {
            part = FindPart( &files[slot], save );
        }
    }
    if ( part ) {
        reader_t from = { part->data, part->data + part->length, 0 };

        Unpack( &from );
        Log_Print( LOG_SYS, "maps: %u bytes for this save%s", part->length, from.wrong ? ", damaged" : "" );
    }
    free( files[0].data );
    free( files[1].data );
}

#define BLOCKS          16                      // of a card; the first one is the directory
#define BLOCK_BYTES     0x2000
#define HEADER_BYTES    0x200                   // of a save, before its data
#define ENTRY_BYTES     0x80                    // of the directory
#define FIRST_BLOCK     0x51                    // the state of a file's first block
#define SAVE_NAME       "BASCUS-94608WILDARM"

// Card slot is about to go to the disk with this content: writes the file of maps when a save on it needs that.
void Seen_BeforeCard( int slot, const unsigned char *image )
{
    static const part_t *kept[PARTS_MOST + BLOCKS];
    static part_t       added[BLOCKS];
    sum_t               saves[BLOCKS];
    char                target[PATH_MAX];
    bytes_t             now = {}, whole = {};
    int                 saveCount = 0, addedCount = 0, keptCount = 0, strangers = 0, dropped = 0, i, k, folder;

    folder = OpenFolder( Card_Path( slot ), target );
    if ( folder >= 0 ) {
        flock( folder, LOCK_EX );
    }
    ReadFile( target, &files[slot] );
    ReadFor( !slot, &files[!slot] );
    for ( i = 1; i < BLOCKS; i++ ) {
        const unsigned char *entry = image + i * ENTRY_BYTES, *data = image + i * BLOCK_BYTES + HEADER_BYTES;
        const part_t        *part;

        if ( entry[0] != FIRST_BLOCK || strncmp( (const char *)entry + 10, SAVE_NAME, strlen( SAVE_NAME ) ) ) {
            continue;
        }
        saves[saveCount] = SumOfSave( data );
        if ( FindPart( &files[slot], saves[saveCount++] ) ) {
            continue;
        }
        part = FindPart( &files[!slot], saves[saveCount - 1] );         // copied from the other card
        if ( part ) {
            added[addedCount++] = *part;
        } else if ( Program_IsPlayed() && MapView_IsSaveOfNow( data ) ) {
            if ( !now.data ) {
                Pack( &now );
            }
            if ( now.size ) {
                added[addedCount++] = (part_t){ saves[saveCount - 1], now.size, now.data };
            }
        }
    }
    if ( addedCount ) {
        for ( i = files[slot].count - 1; i >= 0; i-- ) {                // the newest first, so that those stay
            for ( k = 0; k < saveCount && saves[k] != files[slot].parts[i].save; k++ ) {
            }
            if ( k < saveCount || strangers++ < STRANGERS ) {
                kept[keptCount++] = &files[slot].parts[i];
            } else {
                dropped++;
            }
        }
        PutBytes( &whole, MAGIC, MAGIC_SIZE );
        for ( i = keptCount - 1 + addedCount; i >= 0; i-- ) {
            const part_t *part = i >= addedCount ? kept[i - addedCount] : &added[addedCount - 1 - i];

            PutBytes( &whole, &part->save, 8 );
            PutBytes( &whole, &part->length, 4 );
            PutBytes( &whole, part->data, part->length );
        }
        PutBytes( &whole, &(unsigned){ Sum( whole.data, whole.size ) }, 4 );
        if ( File_Replace( target, folder, whole.data, whole.size ) ) {
            Log_Print( LOG_SYS, "maps: %s, %u bytes for %d saves, %d of them new, %d dropped", target, whole.size, keptCount + addedCount,
                       addedCount, dropped );
        } else {
            Log_Always( "maps: %s cannot be written: %s", target, strerror( errno ) );
        }
    }
    free( now.data );
    free( whole.data );
    free( files[0].data );
    free( files[1].data );
    if ( folder >= 0 ) {
        close( folder );                                                // and with it the lock
    }
}
