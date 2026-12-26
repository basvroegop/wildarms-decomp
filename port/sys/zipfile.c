// zipfile.c -- reads a .zip: its list, and the files in it one by one
//
// A mod may be one file, and that is a zip (modfiles.c). It is read where it is: nothing of it is ever written to the disk under a name that it gives. A
// file that is stored as it is can be read at its place; a packed one is unpacked (inflate.c) by whoever wants it, and that one says how much
// memory it may have.
//
// Zips come from strangers. The list at the end of the file is the only one that counts, and it is held against the file: every name, place and
// size. A zip is refused as a whole when a name leads out of it or is there twice, and when it needs something that is not here: a password,
// more than 2 GB, several parts, another packing than the usual one. What comes out of a file has to have the size and the sum in the list, so a file
// that says it is small cannot be large.
#include <errno.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "inflate.h"
#include "zipfile.h"

#define MOST_BYTES      0x7FFFFFFFLL            // of the zip
#define MOST_ENTRIES    10000
#define MOST_LIST       0x400000                // bytes
#define MOST_NAME       255

#define END_BYTES       22
#define END_COMMENT     65535
#define ENTRY_BYTES     46
#define HEAD_BYTES      30
#define HAS_PASSWORD    1                       // of an entry's flags
#define ALL_ONES        0xFFFFFFFFu             // the number is elsewhere: zip64

static unsigned Half( const unsigned char *at )
{
    return at[0] | at[1] << 8;
}

static unsigned Word( const unsigned char *at )
{
    return Half( at ) | Half( at + 2 ) << 16;
}

static zip_t *Refuse( zip_t *of, char *why, int size, const char *format, ... )
{
    va_list args;

    va_start( args, format );
    vsnprintf( why, size, format, args );
    va_end( args );
    Zip_Close( of );
    return NULL;
}

void Zip_Close( zip_t *of )
{
    if ( of ) {
        if ( of->file ) {
            fclose( of->file );
        }
        free( of->entries );
        free( of->names );
        free( of );
    }
}

static int ReadAt( const zip_t *in, unsigned at, void *to, unsigned size )
{
    return !fseek( in->file, (long)at, SEEK_SET ) && fread( to, 1, size, in->file ) == size;
}

// The list's own head is at the end, behind it only a comment.
static int FindEnd( const zip_t *in, unsigned char *to )
{
    unsigned        size = in->size < END_BYTES + END_COMMENT ? in->size : END_BYTES + END_COMMENT;
    unsigned char   *tail = malloc( size + 1 );
    int             at = -1;

    if ( tail && size >= END_BYTES && ReadAt( in, in->size - size, tail, size ) ) {
        for ( at = size - END_BYTES; at >= 0 && ( memcmp( tail + at, "PK\5\6", 4 ) || Half( tail + at + 20 ) > size - at - END_BYTES ); at-- ) {
        }
    }
    if ( at >= 0 ) {
        memcpy( to, tail + at, END_BYTES );
    }
    free( tail );
    return at >= 0;
}

static int CompareEntries( const void *a, const void *b )
{
    return strcasecmp( ( (const zipEntry_t *)a )->name, ( (const zipEntry_t *)b )->name );
}

// Whether a name stays in the zip, and is one that every system can have.
static int IsGoodName( const char *name )
{
    const char *part = name, *at;

    if ( !*name || strchr( name, ':' ) ) {
        return 0;
    }
    for ( at = name;; at++ ) {
        if ( (unsigned char)*at < ' ' && *at ) {
            return 0;
        }
        if ( *at == '/' || !*at ) {
            int length = at - part;

            if ( !length || ( length == 1 && *part == '.' ) || ( length == 2 && part[0] == '.' && part[1] == '.' ) ) {
                return 0;
            }
            part = at + 1;
        }
        if ( !*at ) {
            return 1;
        }
    }
}

// For a message: a name may be anything.
static const char *Plain( const char *name, char text[41] )
{
    int i;

    for ( i = 0; i < 40 && name[i]; i++ ) {
        text[i] = name[i] >= ' ' && name[i] < 127 ? name[i] : '?';
    }
    text[i] = 0;
    return text;
}

zip_t *Zip_Open( const char *path, char *why, int size )
{
    zip_t           *of = calloc( 1, sizeof( *of ) );
    unsigned char   end[END_BYTES], *list = NULL;
    unsigned        listAt, listSize, at;
    int             all, i, fault = 0;
    long long       bytes;
    char            *name, plain[41];

    if ( !of || !( of->file = fopen( path, "rb" ) ) ) {
        return Refuse( of, why, size, "It cannot be opened: %s", strerror( errno ) );
    }
    fseeko( of->file, 0, SEEK_END );
    bytes = ftello( of->file );
    if ( bytes > MOST_BYTES ) {
        return Refuse( of, why, size, "This zip has more than 2 GB, and that is too much." );
    }
    of->size = bytes;
    if ( bytes < END_BYTES || !FindEnd( of, end ) ) {
        return Refuse( of, why, size, "This is no whole zip: its end is missing." );
    }
    all = Half( end + 10 );
    listSize = Word( end + 12 );
    listAt = Word( end + 16 );
    if ( all == 0xFFFF || listSize == ALL_ONES || listAt == ALL_ONES ) {
        return Refuse( of, why, size, "This zip is of the kind for very large ones (zip64), which cannot be read here." );
    }
    if ( Half( end + 4 ) || Half( end + 6 ) || Half( end + 8 ) != (unsigned)all ) {
        return Refuse( of, why, size, "This zip is in several parts. Make one file of it." );
    }
    if ( all > MOST_ENTRIES || listSize > MOST_LIST ) {
        return Refuse( of, why, size, "This zip has more than %d files, and that is too much.", MOST_ENTRIES );
    }
    if ( listAt > of->size || listSize > of->size - listAt ) {
        return Refuse( of, why, size, "This zip is damaged: its list is not where it should be." );
    }
    list = malloc( listSize + 1 );
    of->entries = calloc( all + 1, sizeof( *of->entries ) );
    of->names = name = malloc( listSize + all + 1 );
    if ( !list || !of->entries || !name || !ReadAt( of, listAt, list, listSize ) ) {
        free( list );
        return Refuse( of, why, size, "This zip cannot be read." );
    }
    for ( at = i = 0; i < all && !fault; i++ ) {
        const unsigned char *head = list + at;
        zipEntry_t          *to = &of->entries[of->count];
        unsigned            length, k;

        if ( listSize - at < ENTRY_BYTES || memcmp( head, "PK\1\2", 4 ) || ( length = Half( head + 28 ) ) > listSize - at - ENTRY_BYTES
             || Half( head + 30 ) + Half( head + 32 ) > listSize - at - ENTRY_BYTES - length ) {
            free( list );
            return Refuse( of, why, size, "This zip is damaged: its list ends too early." );
        }
        at += ENTRY_BYTES + length + Half( head + 30 ) + Half( head + 32 );
        for ( k = 0; k < length; k++ ) {
            name[k] = head[ENTRY_BYTES + k] == '\\' ? '/' : head[ENTRY_BYTES + k];
        }
        name[length] = 0;
        to->name = !strncmp( name, "./", 2 ) ? name + 2 : name;
        if ( strlen( name ) != length || length > MOST_NAME ) {
            fault = 1;
            break;
        }
        if ( length && name[length - 1] == '/' ) {              // a folder: the files in it say that it is there
            name[length - 1] = 0;
            fault = *to->name && !IsGoodName( to->name );
            continue;
        }
        if ( !IsGoodName( to->name ) ) {
            fault = 1;
            break;
        }
        to->method = Half( head + 10 );
        to->sum = Word( head + 16 );
        to->packed = Word( head + 20 );
        to->size = Word( head + 24 );
        to->head = Word( head + 42 );
        if ( to->packed == ALL_ONES || to->size == ALL_ONES || to->head == ALL_ONES ) {
            free( list );
            return Refuse( of, why, size, "This zip is of the kind for very large ones (zip64), which cannot be read here." );
        }
        if ( Half( head + 8 ) & HAS_PASSWORD ) {
            free( list );
            return Refuse( of, why, size, "This zip has a password. Pack it without one." );
        }
        if ( to->method && to->method != 8 ) {
            free( list );
            return Refuse( of, why, size, "%s is packed in a way that cannot be read here. Pack it as an ordinary zip.", Plain( to->name, plain ) );
        }
        if ( to->head > of->size || to->packed > of->size - to->head || ( !to->method && to->packed != to->size ) ) {
            free( list );
            return Refuse( of, why, size, "This zip is damaged: %s is not where it should be.", Plain( to->name, plain ) );
        }
        of->count++;
        name += length + 1;
    }
    free( list );
    if ( fault ) {
        return Refuse( of, why, size, "This zip has a file with a name that no file may have: %s", Plain( of->entries[of->count].name, plain ) );
    }
    if ( of->count ) {
        qsort( of->entries, of->count, sizeof( *of->entries ), CompareEntries );
    }
    for ( i = 1; i < of->count; i++ ) {
        if ( !CompareEntries( &of->entries[i - 1], &of->entries[i] ) ) {
            return Refuse( of, why, size, "This zip has two files of the same name: %s", Plain( of->entries[i].name, plain ) );
        }
    }
    return of;
}

const zipEntry_t *Zip_Find( const zip_t *in, const char *name )
{
    zipEntry_t wanted = { .name = (char *)name };

    return in->count ? bsearch( &wanted, in->entries, in->count, sizeof( wanted ), CompareEntries ) : NULL;
}

int Zip_DataAt( const zip_t *in, const zipEntry_t *of, unsigned *at )
{
    unsigned char   head[HEAD_BYTES];
    unsigned        more;

    if ( of->head > in->size || in->size - of->head < HEAD_BYTES || !ReadAt( in, of->head, head, sizeof( head ) ) || memcmp( head, "PK\3\4", 4 ) ) {
        return 0;
    }
    more = HEAD_BYTES + Half( head + 26 ) + Half( head + 28 );
    if ( more > in->size - of->head || of->packed > in->size - of->head - more ) {
        return 0;
    }
    *at = of->head + more;
    return 1;
}

/* ===== One file ===== */

struct zipStream_s {
    const zip_t         *in;
    const zipEntry_t    *of;
    inflate_t           *packing;               // NULL: it is stored as it is
    unsigned            at, left;               // of the packed bytes
    unsigned            done, sum;              // of those that came out
    int                 isWrong;
};

static int Fetch( void *from, unsigned char *to, int size )
{
    zipStream_t *s = from;
    int         n = s->left < (unsigned)size ? (int)s->left : size;

    if ( n <= 0 || !ReadAt( s->in, s->at, to, n ) ) {
        return 0;
    }
    s->at += n;
    s->left -= n;
    return n;
}

static unsigned Sum( unsigned sum, const unsigned char *from, int size )
{
    static const unsigned   half[16] = { 0, 0x1DB71064, 0x3B6E20C8, 0x26D930AC, 0x76DC4190, 0x6B6B51F4, 0x4DB26158, 0x5005713C,
                                         0xEDB88320, 0xF00F9344, 0xD6D6A3E8, 0xCB61B38C, 0x9B64C2B0, 0x86D3D2D4, 0xA00AE278, 0xBDBDF21C };

    while ( size-- > 0 ) {
        sum ^= *from++;
        sum = sum >> 4 ^ half[sum & 15];
        sum = sum >> 4 ^ half[sum & 15];
    }
    return sum;
}

zipStream_t *Zip_Begin( const zip_t *in, const zipEntry_t *of )
{
    zipStream_t *s = calloc( 1, sizeof( *s ) );

    if ( !s ) {
        return NULL;
    }
    s->in = in;
    s->of = of;
    s->left = of->packed;
    s->sum = ALL_ONES;
    if ( !Zip_DataAt( in, of, &s->at ) || ( of->method && !( s->packing = Inflate_Open( Fetch, s ) ) ) ) {
        Zip_End( s );
        return NULL;
    }
    return s;
}

int Zip_More( zipStream_t *s, unsigned char *to, int size )
{
    int             want = s->of->size - s->done < (unsigned)size ? (int)( s->of->size - s->done ) : size, got;
    unsigned char   one;

    if ( s->isWrong ) {
        return -1;
    }
    got = !want ? 0 : s->packing ? Inflate_Read( s->packing, to, want ) : Fetch( s, to, want );
    if ( got == want && got > 0 ) {
        s->sum = Sum( s->sum, to, got );
        s->done += got;
    }
    // the last ones: nothing may come behind them
    s->isWrong = got != want || ( want && s->done == s->of->size && ( ~s->sum != s->of->sum || ( s->packing && Inflate_Read( s->packing, &one, 1 ) ) ) );
    return s->isWrong ? -1 : got;
}

void Zip_End( zipStream_t *s )
{
    if ( s ) {
        if ( s->packing ) {
            Inflate_Close( s->packing );
        }
        free( s );
    }
}
