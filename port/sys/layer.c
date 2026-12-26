// layer.c -- reading the disc image through what mods put over it
//
// A mod is a list of pieces: from this place on so many bytes come from there. "There" is the mod's own file, which stays open, a byte that is
// repeated, bytes that were packed in the mod's file, or another place of the disc image. What no piece covers comes from the image as ever.
// So the disc is never copied, neither in memory nor on the disk, and a read costs one search in a list and, at a piece, one read more.
//
// Nothing here changes once the list is made, so any thread can read. The numbers in a mod's file are looked at where the list is made
// (modppf.c, modips.c, modvcdiff.c, modfolder.c); here every piece lies within its store.
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "discimage.h"
#include "layer.h"

/* ===== Lists of pieces ===== */

void Pieces_Free( pieces_t *of )
{
    free( of->list );
    memset( of, 0, sizeof( *of ) );
}

static int IsNext( const piece_t *last, unsigned at, int kind, int store, unsigned from )
{
    return last->at + last->size == at && last->kind == kind && last->store == store
           && last->from + ( kind == FROM_BYTE ? 0 : last->size ) == from;
}

void Pieces_Add( pieces_t *to, unsigned at, unsigned size, int kind, int store, unsigned from )
{
    piece_t *piece;

    if ( !size || to->isFull ) {
        return;
    }
    if ( to->count && IsNext( &to->list[to->count - 1], at, kind, store, from ) ) {
        to->list[to->count - 1].size += size;
        return;
    }
    if ( to->count == to->room ) {
        unsigned    room = to->room ? to->room * 2 : 64;
        piece_t     *more = to->count < MOST_PIECES ? realloc( to->list, room * sizeof( *more ) ) : NULL;

        if ( !more ) {
            to->isFull = 1;
            return;
        }
        to->list = more;
        to->room = room;
    }
    piece = &to->list[to->count++];
    piece->at = at;
    piece->size = size;
    piece->from = from;
    piece->kind = kind;
    piece->store = store;
}

static void AddPart( pieces_t *to, const piece_t *of, unsigned skip, unsigned size )
{
    Pieces_Add( to, of->at + skip, size, of->kind, of->store, of->kind == FROM_BYTE ? of->from : of->from + skip );
}

static void Overlay( const piece_t *below, unsigned belowCount, const piece_t *above, unsigned aboveCount, pieces_t *to )
{
    unsigned i = 0, k, done = 0;                    // of below[i] so many bytes are done with

    for ( k = 0; k < aboveCount; k++ ) {
        const piece_t   *over = &above[k];
        unsigned        end = over->at + over->size;

        for ( ; i < belowCount && below[i].at + done < over->at; i++, done = 0 ) {
            const piece_t   *b = &below[i];
            unsigned        stop = b->at + b->size;

            if ( stop > over->at ) {
                AddPart( to, b, done, over->at - b->at - done );
                done = over->at - b->at;
                break;
            }
            AddPart( to, b, done, b->size - done );
        }
        for ( ; i < belowCount && below[i].at < end; i++, done = 0 ) {      // what lies under it is not seen
            if ( below[i].at + below[i].size > end ) {
                done = end - below[i].at;
                break;
            }
        }
        AddPart( to, over, 0, over->size );
    }
    for ( ; i < belowCount; i++, done = 0 ) {
        AddPart( to, &below[i], done, below[i].size - done );
    }
}

void Pieces_Overlay( pieces_t *below, const pieces_t *above )
{
    pieces_t both = {};

    Overlay( below->list, below->count, above->list, above->count, &both );
    both.isFull |= below->isFull | above->isFull;
    Pieces_Free( below );
    *below = both;
}

// Of the parts from "first" to "last", each in order: starts[n] is where one begins.
static pieces_t Joined( const piece_t *list, const unsigned *starts, unsigned first, unsigned last )
{
    pieces_t    whole = {}, one, two;
    unsigned    middle = ( first + last ) / 2;

    if ( last - first == 1 ) {
        whole.count = starts[last] - starts[first];
        whole.list = (piece_t *)&list[starts[first]];
        return whole;                               // "room" 0: it is not its own
    }
    one = Joined( list, starts, first, middle );
    two = Joined( list, starts, middle, last );
    Overlay( one.list, one.count, two.list, two.count, &whole );
    whole.isFull |= one.isFull | two.isFull;
    free( one.room ? one.list : NULL );
    free( two.room ? two.list : NULL );
    return whole;
}

void Pieces_Settle( pieces_t *of )
{
    unsigned    i, parts = 0, *starts;
    pieces_t    whole;

    for ( i = 1; i < of->count; i++ ) {
        parts += of->list[i].at < of->list[i - 1].at + of->list[i - 1].size;
    }
    if ( !parts ) {
        return;
    }
    starts = malloc( ( parts + 2 ) * sizeof( *starts ) );
    if ( !starts ) {
        of->isFull = 1;
        return;
    }
    starts[0] = parts = 0;
    for ( i = 1; i < of->count; i++ ) {
        if ( of->list[i].at < of->list[i - 1].at + of->list[i - 1].size ) {
            starts[++parts] = i;
        }
    }
    starts[++parts] = of->count;
    whole = Joined( of->list, starts, 0, parts );
    whole.isFull |= of->isFull;
    free( starts );
    Pieces_Free( of );
    *of = whole;
}

unsigned Pieces_Find( const pieces_t *in, unsigned at )
{
    unsigned low = 0, high = in->count;

    while ( low < high ) {
        unsigned mid = ( low + high ) / 2;

        if ( in->list[mid].at + in->list[mid].size <= at ) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return low;
}

/* ===== Stores ===== */

static store_t *NewStore( layer_t *to )
{
    store_t *more = to->storeCount < 0xFFFF ? realloc( to->stores, ( to->storeCount + 1 ) * sizeof( *more ) ) : NULL;

    if ( !more ) {
        errno = ENOMEM;
        return NULL;
    }
    to->stores = more;
    memset( &more[to->storeCount], 0, sizeof( *more ) );
    more[to->storeCount].fd = -1;
    return &more[to->storeCount];
}

int Layer_AddFile( layer_t *to, const char *path, unsigned from, unsigned size )
{
    store_t     *store = NewStore( to );
    struct stat st;
    int         wrong;

    if ( !store ) {
        return -1;
    }
    store->fd = open( path, O_RDONLY | O_NONBLOCK | O_CLOEXEC );
    if ( store->fd < 0 ) {
        return -1;
    }
    if ( fstat( store->fd, &st ) || !S_ISREG( st.st_mode ) || st.st_size >= 0x7FFFFFFF || from + size > st.st_size || !( store->path = strdup( path ) ) ) {
        wrong = errno;
        close( store->fd );
        errno = wrong ? wrong : EFBIG;
        return -1;
    }
    store->from = from;
    store->size = size ? size : st.st_size - from;
    return to->storeCount++;
}

int Layer_AddMemory( layer_t *to, unsigned char *bytes, unsigned size )
{
    store_t *store = NewStore( to );

    if ( !store ) {
        return -1;
    }
    store->bytes = bytes;
    store->size = size;
    return to->storeCount++;
}

int Store_Read( const store_t *from, unsigned at, void *to, unsigned size )
{
    if ( at > from->size || size > from->size - at ) {
        errno = 0;
        return 0;
    }
    if ( from->fd < 0 ) {
        memcpy( to, from->bytes + at, size );
        return 1;
    }
    while ( size ) {
        ssize_t n = pread( from->fd, to, size, from->from + at );

        if ( n < 0 && errno == EINTR ) {
            continue;
        }
        if ( n <= 0 ) {
            errno = n ? errno : 0;
            return 0;
        }
        at += n;
        to = (char *)to + n;
        size -= n;
    }
    return 1;
}

// Under the same numbers, because another thread may be reading.
void Layer_OpenAgain( const layer_t *of )
{
    int i;

    for ( i = 0; i < of->storeCount; i++ ) {
        int fd = of->stores[i].fd < 0 ? -1 : open( of->stores[i].path, O_RDONLY | O_NONBLOCK | O_CLOEXEC );

        if ( fd >= 0 ) {
            dup3( fd, of->stores[i].fd, O_CLOEXEC );
            close( fd );
        }
    }
}

void Layer_Free( layer_t *of )
{
    int i;

    for ( i = 0; i < of->storeCount; i++ ) {
        if ( of->stores[i].fd >= 0 ) {
            close( of->stores[i].fd );
        }
        free( of->stores[i].path );
        free( of->stores[i].bytes );
    }
    free( of->stores );
    Pieces_Free( &of->pieces );
    memset( of, 0, sizeof( *of ) );
}

/* ===== Reading ===== */

// The bytes of a file on the disc as it was: from the data of its sectors. Behind the last whole one there may be anything.
static int ReadFilePart( int sector, unsigned at, unsigned char *to, unsigned size )
{
    while ( size ) {
        unsigned within = at % DATA_BYTES, n = size < DATA_BYTES - within ? size : DATA_BYTES - within;

        if ( !Disc_ReadImage( ( sector + at / DATA_BYTES ) * RAW_BYTES + RAW_HEAD + within, to, n ) ) {
            return 0;
        }
        at += n;
        to += n;
        size -= n;
    }
    return 1;
}

static int ReadOriginal( const space_t *of, unsigned at, void *to, unsigned size )
{
    return of->sector < 0 ? Disc_ReadImage( at, to, size ) : ReadFilePart( of->sector, at, to, size );
}

int Space_Read( const space_t *of, const layer_t *through, unsigned at, void *to, unsigned size )
{
    const pieces_t  *in = through ? &through->pieces : NULL;
    unsigned        i = in ? Pieces_Find( in, at ) : 0, end = at + size;

    if ( !( in && i < in->count && in->list[i].at <= at && in->list[i].at + in->list[i].size >= end ) && !ReadOriginal( of, at, to, size ) ) {
        return 0;
    }
    for ( ; in && i < in->count && in->list[i].at < end; i++ ) {
        const piece_t   *p = &in->list[i];
        unsigned        first = p->at > at ? p->at : at, last = p->at + p->size < end ? p->at + p->size : end;
        unsigned char   *place = (unsigned char *)to + ( first - at );

        if ( p->kind == FROM_BYTE ) {
            memset( place, p->from, last - first );
        } else if ( !( p->kind == FROM_DISC ? ReadOriginal( of, p->from + ( first - p->at ), place, last - first )
                                            : Store_Read( &through->stores[p->store], p->from + ( first - p->at ), place, last - first ) ) ) {
            return 0;
        }
    }
    return 1;
}

int Layer_Read( const layer_t *of, unsigned at, void *to, unsigned size )
{
    static const space_t image = { -1, 0 };

    return Space_Read( &image, of, at, to, size );
}

/* ===== Files that are not to be trusted ===== */

void Reader_Start( reader_t *of, const store_t *store )
{
    of->of = store;
    of->at = of->wrong = of->bufferAt = of->bufferSize = 0;
    of->end = store->size;
}

unsigned Reader_Left( const reader_t *from )
{
    return from->wrong ? 0 : from->end - from->at;
}

int Reader_Bytes( reader_t *from, void *to, unsigned size )
{
    if ( size > Reader_Left( from ) || !Store_Read( from->of, from->at, to, size ) ) {
        from->wrong = 1;
        return 0;
    }
    from->at += size;
    return 1;
}

void Reader_Skip( reader_t *from, unsigned size )
{
    from->wrong |= size > Reader_Left( from );
    from->at += from->wrong ? 0 : size;
}

int Reader_Byte( reader_t *from )
{
    if ( !Reader_Left( from ) ) {
        from->wrong = 1;
        return 0;
    }
    if ( from->at < from->bufferAt || from->at >= from->bufferAt + from->bufferSize ) {
        unsigned size = from->end - from->at;

        size = size < sizeof( from->buffer ) ? size : sizeof( from->buffer );
        from->bufferSize = 0;
        if ( !Store_Read( from->of, from->at, from->buffer, size ) ) {
            from->wrong = 1;
            return 0;
        }
        from->bufferAt = from->at;
        from->bufferSize = size;
    }
    return from->buffer[from->at++ - from->bufferAt];
}

unsigned Reader_Number( reader_t *from, int bytes, int isBig )
{
    unsigned number = 0;
    int      i;

    for ( i = 0; i < bytes; i++ ) {
        unsigned byte = Reader_Byte( from );

        number = isBig ? number << 8 | byte : number | byte << i * 8;
    }
    return number;
}

int Patch_Refuse( patch_t *of, const char *format, ... )
{
    va_list args;

    va_start( args, format );
    vsnprintf( of->wrong, sizeof( of->wrong ), format, args );
    va_end( args );
    return 0;
}
