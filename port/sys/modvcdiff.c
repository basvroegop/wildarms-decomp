// modvcdiff.c -- mods as VCDIFF files, which xdelta3 writes (written from RFC 3284 and the description of what xdelta3 adds)
//
// Such a file says how to write the whole new image, window after window of some megabytes: these bytes, that byte so many times, so many bytes from
// there in the old image, or from what has been written already. The new image is as large as the disc, but it is never written: what
// comes out here is the list of pieces of layer.h. A copy from the same place of the old image is no piece at all, so of a patch that
// changes little there is little to keep. Only the packed parts are unpacked into memory, and copies out of what is new.
//
// What makers of patches use is xdelta3, by itself or in a program with a window around it. It adds to the RFC: a sum over every window of the new
// image, a line with the names of both files, and a second packing over the parts. That is LZMA in every build that has the library, and by
// default; so it is read here (unxz.c). Its two other packings, DJW and FGK, one has to ask for: they are refused, and so are tables of
// instructions of a patch's own, which no program is known to write.
//
// The sum is how to see whether this is the disc the patch was made from. To look at all of them would be to write all of the new image at every
// start, so only windows that change something are looked at, up to a limit: a patch for another disc fails at the first.
#include <stdlib.h>
#include <string.h>
#include "layer.h"

#define HEAD_PACKED         1                   // bits of the head
#define HEAD_TABLE          2
#define HEAD_NAMES          4
#define WINDOW_FROM_OLD     1                   // of a window
#define WINDOW_FROM_NEW     2
#define WINDOW_SUM          4
#define PACKED_DATA         1                   // of its parts
#define PACKED_CODES        2
#define PACKED_PLACES       4

#define KIND_LZMA           2
#define PLACE_MOST          0x7FFFFFFF
#define NAMES_MOST          0x10000
#define PART_MOST           0x4000000           // bytes of a window's instructions
#define LOOKED_AT           0x4000000           // bytes of the new image whose sums are looked at
#define MORE_THAN_OLD       0x10000000          // bytes that the new image may have more than the old one
#define SHORT_COPY          64                  // such a one out of what is new is kept as bytes

/* ===== The table of instructions that every program uses ===== */

enum { NOTHING, ADD, RUN, COPY };

typedef struct { unsigned char kind, size, mode; } half_t;

static void MakeTable( half_t table[256][2] )
{
    int at = 0, mode, size, other;

    memset( table, 0, 256 * sizeof( table[0] ) );
#define PUT( a, b, c, d, e, f )     ( table[at][0] = (half_t){ a, b, c }, table[at++][1] = (half_t){ d, e, f } )
    PUT( RUN, 0, 0, NOTHING, 0, 0 );
    for ( size = 0; size <= 17; size++ ) {
        PUT( ADD, size, 0, NOTHING, 0, 0 );
    }
    for ( mode = 0; mode <= 8; mode++ ) {
        PUT( COPY, 0, mode, NOTHING, 0, 0 );
        for ( size = 4; size <= 18; size++ ) {
            PUT( COPY, size, mode, NOTHING, 0, 0 );
        }
    }
    for ( mode = 0; mode <= 8; mode++ ) {
        for ( other = 1; other <= 4; other++ ) {
            for ( size = 4; size <= ( mode < 6 ? 6 : 4 ); size++ ) {
                PUT( ADD, other, 0, COPY, size, mode );
            }
        }
    }
    for ( mode = 0; mode <= 8; mode++ ) {
        PUT( COPY, 4, mode, ADD, 1, 0 );
    }
#undef PUT
}

/* ===== The parts of a window ===== */

typedef struct {
    const unsigned char *at, *end;
    int                 wrong;
} part_t;

static int PartByte( part_t *of )
{
    of->wrong |= of->at >= of->end;
    return of->wrong ? 0 : *of->at++;
}

// Seven bits to a byte, the high ones first. More than a place can be is wrong.
static unsigned PartNumber( part_t *of )
{
    unsigned number = 0, byte;

    do {
        byte = PartByte( of );
        of->wrong |= number > PLACE_MOST >> 7;
        number = number << 7 | ( byte & 0x7F );
    } while ( byte & 0x80 && !of->wrong );
    return of->wrong ? 0 : number;
}

static unsigned FileNumber( reader_t *of )
{
    unsigned number = 0, byte;

    do {
        byte = Reader_Byte( of );
        of->wrong |= number > PLACE_MOST >> 7;
        number = number << 7 | ( byte & 0x7F );
    } while ( byte & 0x80 && !of->wrong );
    return of->wrong ? 0 : number;
}

typedef struct {
    patch_t         *to;
    reader_t        from;
    half_t          table[256][2];
    unxz_t          *streams[3];                // the packed data, codes and places
    int             unpackedStore;              // of the data: a store that is filled when all is read
    unsigned char   *copied;                    // bytes of short copies, and of what is repeated within itself
    unsigned        copiedSize, copiedRoom;
    int             copiedStore;

    unsigned        oldAt, oldSize;             // the piece of the old or the new image that this window copies from
    int             isOldNew;                   // it is of the new one
    unsigned        start, here;                // of the window, and the next place, in the new image
    unsigned        near[4], same[3 * 256], nearNext;
} vcdiff_t;

/* ===== Copies ===== */

static const char   tooMuch[] = "It changes too much: there is no room for all of it in memory.";
static const char   damaged[] = "The file is damaged, or not complete.";

static unsigned Address( vcdiff_t *v, part_t *places, int mode, unsigned here )
{
    unsigned address;

    if ( mode == 0 ) {
        address = PartNumber( places );
    } else if ( mode == 1 ) {
        address = here - PartNumber( places );
    } else if ( mode < 6 ) {
        address = v->near[mode - 2] + PartNumber( places );
    } else {
        address = v->same[( mode - 6 ) * 256 + PartByte( places )];
    }
    if ( address >= here ) {                    // also when the subtraction went below 0
        places->wrong = 1;
        return 0;
    }
    v->near[v->nearNext] = address;
    v->nearNext = ( v->nearNext + 1 ) % 4;
    v->same[address % ( 3 * 256 )] = address;
    return address;
}

// The layer as it can be read while it is made: the unpacked and the copied bytes may have moved.
static void ShowStores( vcdiff_t *v )
{
    layer_t *layer = &v->to->layer;

    if ( v->streams[0] ) {
        layer->stores[v->unpackedStore].bytes = Unxz_Bytes( v->streams[0], &layer->stores[v->unpackedStore].size );
    }
    layer->stores[v->copiedStore].bytes = v->copied;
    layer->stores[v->copiedStore].size = v->copiedSize;
}

static int ReadNew( vcdiff_t *v, unsigned at, void *to, unsigned size )
{
    ShowStores( v );
    return Space_Read( &v->to->space, &v->to->layer, at, to, size );
}

static unsigned char *RoomToCopy( vcdiff_t *v, unsigned size )
{
    if ( size > MOST_UNPACKED - v->copiedSize ) {
        return NULL;
    }
    if ( v->copiedSize + size > v->copiedRoom ) {
        unsigned        room = v->copiedSize + size + ( v->copiedSize + size ) / 2 + 0x1000;
        unsigned char   *more = realloc( v->copied, room );

        if ( !more ) {
            return NULL;
        }
        v->copied = more;
        v->copiedRoom = room;
    }
    v->copiedSize += size;
    return v->copied + v->copiedSize - size;
}

// The next "size" bytes as they are in memory.
static int Keep( vcdiff_t *v, unsigned at, unsigned size, unsigned repeat )
{
    unsigned char   *to = RoomToCopy( v, size );
    unsigned        i;

    if ( !to || !ReadNew( v, at, v->copied + v->copiedSize - size, size < repeat ? size : repeat ) ) {
        return Patch_Refuse( v->to, tooMuch );
    }
    for ( i = repeat; i < size; i++ ) {
        to[i] = to[i - repeat];
    }
    Pieces_Add( &v->to->layer.pieces, v->here, size, FROM_STORE, v->copiedStore, v->copiedSize - size );
    v->here += size;
    return 1;
}

// Out of what has been written of the new image. It may go on into what it writes itself: then it is repeated.
static int CopyNew( vcdiff_t *v, unsigned at, unsigned size )
{
    pieces_t    *pieces = &v->to->layer.pieces;
    unsigned    before = v->here - at, i, end = at + size;

    if ( size > before && before == 1 ) {
        unsigned char byte;

        if ( !ReadNew( v, at, &byte, 1 ) ) {
            return Patch_Refuse( v->to, damaged );
        }
        Pieces_Add( pieces, v->here, size, FROM_BYTE, 0, byte );
        v->here += size;
        return 1;
    }
    i = Pieces_Find( pieces, at );
    if ( size <= SHORT_COPY || size > before || Pieces_Find( pieces, end ) - i > size / SHORT_COPY ) {
        return Keep( v, at, size, before );
    }
    // What is there, once more: pieces, and between them the old image. Pieces_Add may move the list.
    while ( at < end ) {
        piece_t p = { .at = end };

        if ( i < pieces->count && pieces->list[i].at < end ) {
            p = pieces->list[i++];
        }
        if ( p.at > at ) {
            if ( at != v->here ) {
                Pieces_Add( pieces, v->here, p.at - at, FROM_DISC, 0, at );
            }
            v->here += p.at - at;
            at = p.at;
        }
        if ( at < end ) {
            unsigned skip = at - p.at, n = p.size - skip < end - at ? p.size - skip : end - at;

            Pieces_Add( pieces, v->here, n, p.kind, p.store, p.from + ( p.kind == FROM_BYTE ? 0 : skip ) );
            v->here += n;
            at += n;
        }
    }
    return 1;
}

static int Copy( vcdiff_t *v, unsigned address, unsigned size )
{
    if ( address < v->oldSize ) {
        unsigned n = size < v->oldSize - address ? size : v->oldSize - address, at = v->oldAt + address;

        if ( v->isOldNew ) {
            if ( !CopyNew( v, at, n ) ) {
                return 0;
            }
        } else {
            if ( at != v->here ) {
                Pieces_Add( &v->to->layer.pieces, v->here, n, FROM_DISC, 0, at );
            }
            v->here += n;
        }
        address += n;
        size -= n;
    }
    return !size || CopyNew( v, v->start + address - v->oldSize, size );
}

/* ===== Windows ===== */

// One part of a window, unpacked if it was packed; "own" is to be freed. NULL: Patch_Refuse has been told.
static const unsigned char *ReadPart( vcdiff_t *v, int stream, int isPacked, unsigned size, unsigned *unpacked, unsigned char **own )
{
    static const unsigned char  nothing[1];
    part_t                      part;
    unsigned                    whole;

    *own = NULL;
    *unpacked = size;
    if ( !size ) {
        return nothing;
    }
    *own = size <= PART_MOST ? malloc( size ) : NULL;
    if ( !*own || !Reader_Bytes( &v->from, *own, size ) ) {
        Patch_Refuse( v->to, "%s", *own ? damaged : tooMuch );
        return NULL;
    }
    if ( !isPacked ) {
        return *own;
    }
    part.at = *own;
    part.end = *own + size;
    part.wrong = 0;
    *unpacked = PartNumber( &part );
    if ( !v->streams[stream] ) {
        v->streams[stream] = Unxz_Open();
    }
    if ( part.wrong || !v->streams[stream] || !Unxz_Part( v->streams[stream], part.at, part.end - part.at, *unpacked ) ) {
        Patch_Refuse( v->to, "%s", *unpacked > MOST_UNPACKED ? tooMuch : damaged );
        return NULL;
    }
    return Unxz_Bytes( v->streams[stream], &whole ) + whole - *unpacked;
}

static int DoCodes( vcdiff_t *v, unsigned size, int dataStore, unsigned dataAt, unsigned dataSize, part_t *codes, part_t *places )
{
    unsigned    end = v->start + size, dataEnd = dataAt + dataSize;
    int         i;

    memset( v->near, 0, sizeof( v->near ) );
    memset( v->same, 0, sizeof( v->same ) );
    v->nearNext = 0;
    while ( v->here < end && !codes->wrong && !places->wrong && !v->to->layer.pieces.isFull ) {
        const half_t *two = v->table[PartByte( codes )];

        for ( i = 0; i < 2; i++ ) {
            unsigned        n = two[i].size, address;
            unsigned char   byte;

            if ( two[i].kind == NOTHING ) {
                continue;
            }
            n = n ? n : PartNumber( codes );
            if ( codes->wrong || n > end - v->here || ( two[i].kind != COPY && ( two[i].kind == RUN ? 1 : n ) > dataEnd - dataAt ) ) {
                return Patch_Refuse( v->to, damaged );
            }
            if ( two[i].kind == ADD ) {
                Pieces_Add( &v->to->layer.pieces, v->here, n, FROM_STORE, dataStore, dataAt );
                dataAt += n;
                v->here += n;
            } else if ( two[i].kind == RUN ) {
                ShowStores( v );
                if ( !Store_Read( &v->to->layer.stores[dataStore], dataAt++, &byte, 1 ) ) {
                    return Patch_Refuse( v->to, damaged );
                }
                Pieces_Add( &v->to->layer.pieces, v->here, n, FROM_BYTE, 0, byte );
                v->here += n;
            } else {
                address = Address( v, places, two[i].mode, v->oldSize + v->here - v->start );
                if ( places->wrong ) {
                    break;
                }
                if ( n && !Copy( v, address, n ) ) {
                    return 0;
                }
            }
        }
    }
    if ( v->to->layer.pieces.isFull ) {
        return Patch_Refuse( v->to, tooMuch );
    }
    return v->here == end && !codes->wrong && !places->wrong ? 1 : Patch_Refuse( v->to, damaged );
}

static unsigned Adler( unsigned sum, const unsigned char *data, unsigned size )
{
    unsigned a = sum & 0xFFFF, b = sum >> 16;

    while ( size ) {
        unsigned n = size < 5552 ? size : 5552;                 // so many before the sums can grow over

        for ( size -= n; n; n-- ) {
            a += *data++;
            b += a;
        }
        a %= 65521;
        b %= 65521;
    }
    return b << 16 | a;
}

static int IsSumRight( vcdiff_t *v, unsigned size, unsigned wanted )
{
    unsigned char   *some = malloc( 0x10000 );
    unsigned        done, n, sum = 1;
    int             isRead = some != NULL;

    for ( done = 0; done < size && isRead; done += n ) {
        n = size - done < 0x10000 ? size - done : 0x10000;
        isRead = ReadNew( v, v->start + done, some, n );
        sum = isRead ? Adler( sum, some, n ) : sum;
    }
    free( some );
    return isRead && sum == wanted;
}

static int ReadWindow( vcdiff_t *v, unsigned *lookedAt )
{
    static const char   other[] = "It was made for another disc: another release of the game, or another region.";
    unsigned            limit = v->to->space.size, whole, size, data, sizes[3], dataAt, unpacked[3], sum = 0, piecesBefore = v->to->layer.pieces.count;
    int                 kind = Reader_Byte( &v->from ), packed, dataStore = v->to->store, done, i;
    unsigned char       *own[3] = { NULL };
    const unsigned char *at[3];
    part_t              codes, places;

    if ( kind & ~7 || ( kind & 3 ) == 3 ) {
        return Patch_Refuse( v->to, damaged );
    }
    v->oldSize = v->oldAt = 0;
    v->isOldNew = ( kind & WINDOW_FROM_NEW ) != 0;
    if ( kind & ( WINDOW_FROM_OLD | WINDOW_FROM_NEW ) ) {
        v->oldSize = FileNumber( &v->from );
        v->oldAt = FileNumber( &v->from );
        limit = v->isOldNew ? v->here : limit;
        if ( !v->from.wrong && ( v->oldAt > limit || v->oldSize > limit - v->oldAt ) ) {
            return Patch_Refuse( v->to, "%s", v->isOldNew ? damaged : v->to->space.sector < 0 ? other : "It was made for another file: that one was larger." );
        }
    }
    whole = FileNumber( &v->from );
    data = v->from.at;
    size = FileNumber( &v->from );
    packed = Reader_Byte( &v->from );
    for ( i = 0; i < 3; i++ ) {
        sizes[i] = FileNumber( &v->from );
    }
    if ( kind & WINDOW_SUM ) {
        sum = Reader_Number( &v->from, 4, 1 );
    }
    if ( v->from.wrong || packed & ~7 || size > PLACE_MOST - v->here || sizes[0] > whole || sizes[1] > whole || sizes[2] > whole
         || v->from.at - data + sizes[0] + sizes[1] + sizes[2] != whole || whole - ( v->from.at - data ) > Reader_Left( &v->from ) ) {
        return Patch_Refuse( v->to, damaged );
    }
    if ( size > v->to->space.size + MORE_THAN_OLD - v->here ) {
        return Patch_Refuse( v->to, "It makes something much larger than it was made from." );
    }
    v->start = v->here;
    dataAt = v->from.at;
    unpacked[0] = sizes[0];
    if ( packed & PACKED_DATA && sizes[0] ) {
        if ( !ReadPart( v, 0, 1, sizes[0], &unpacked[0], &own[0] ) ) {
            free( own[0] );
            return 0;
        }
        Unxz_Bytes( v->streams[0], &dataAt );
        dataAt -= unpacked[0];
        dataStore = v->unpackedStore;
    } else {
        Reader_Skip( &v->from, sizes[0] );                      // it stays in the file
    }
    at[1] = ReadPart( v, 1, packed & PACKED_CODES, sizes[1], &unpacked[1], &own[1] );
    at[2] = at[1] ? ReadPart( v, 2, packed & PACKED_PLACES, sizes[2], &unpacked[2], &own[2] ) : NULL;
    done = at[2] != NULL;
    if ( done ) {
        codes = (part_t){ at[1], at[1] + unpacked[1], 0 };
        places = (part_t){ at[2], at[2] + unpacked[2], 0 };
        done = DoCodes( v, size, dataStore, dataAt, unpacked[0], &codes, &places );
    }
    for ( i = 0; i < 3; i++ ) {
        free( own[i] );
    }
    if ( done && kind & WINDOW_SUM && v->to->layer.pieces.count > piecesBefore && *lookedAt < LOOKED_AT && size <= LOOKED_AT ) {
        *lookedAt += size;
        if ( !IsSumRight( v, size, sum ) ) {
            return Patch_Refuse( v->to, "%s", v->to->space.sector < 0 ? other : "It was made for another file than the one on this disc." );
        }
        v->to->knowsDisc = 1;
    }
    return done;
}

/* ===== The file ===== */

static const char *ReadNames( reader_t *from, char *names, unsigned most )
{
    unsigned size = FileNumber( from ), n = size < most - 1 ? size : most - 1;

    if ( size > NAMES_MOST || !Reader_Bytes( from, names, n ) ) {
        from->wrong = 1;
        n = 0;
    }
    names[n] = 0;
    Reader_Skip( from, size - n );
    return names;
}

// NULL, or why it cannot be read. names: what it says of its files, "" when nothing.
static const char *ReadHead( reader_t *from, char *names, unsigned most )
{
    unsigned char   mark[4];
    int             kind, packing = 0;

    *names = 0;
    if ( !Reader_Bytes( from, mark, 4 ) || mark[0] != 0xD6 || mark[1] != 0xC3 || mark[2] != 0xC4 || mark[3] ) {
        return "This is no xdelta file, or of a version that is not known here.";
    }
    kind = Reader_Byte( from );
    if ( kind & ~7 || kind & HEAD_TABLE ) {
        return "It uses a table of its own, which this port cannot read.";
    }
    packing = kind & HEAD_PACKED ? Reader_Byte( from ) : KIND_LZMA;
    if ( packing != KIND_LZMA ) {
        return "It is packed in a way that is not known here. Its maker can write it with xdelta3 -S none.";
    }
    if ( kind & HEAD_NAMES ) {
        ReadNames( from, names, most );
    }
    return from->wrong ? damaged : NULL;
}

int Vcdiff_Names( const store_t *of, char *to, int size )
{
    reader_t    from;
    char        names[600], *part = names;
    int         i;

    Reader_Start( &from, of );
    if ( ReadHead( &from, names, sizeof( names ) ) ) {
        return 0;
    }
    for ( i = 0; i < 2 && part; i++ ) {                         // the new file, how that was packed, the old one, and how that was
        part = strchr( part, '/' );
        part = part ? part + 1 : NULL;
    }
    if ( !part || !*part ) {
        return 0;
    }
    part[strcspn( part, "/" )] = 0;
    strncpy( to, part, size - 1 );
    to[size - 1] = 0;
    return *to != 0;
}

int Vcdiff_Read( patch_t *to )
{
    vcdiff_t    *v = calloc( 1, sizeof( *v ) );
    char        names[200];
    const char  *wrong;
    unsigned    lookedAt = 0;
    int         done;

    if ( !v ) {
        return Patch_Refuse( to, tooMuch );
    }
    v->to = to;
    v->unpackedStore = Layer_AddMemory( &to->layer, NULL, 0 );
    v->copiedStore = Layer_AddMemory( &to->layer, NULL, 0 );
    Reader_Start( &v->from, &to->layer.stores[to->store] );
    wrong = v->unpackedStore < 0 || v->copiedStore < 0 ? tooMuch : ReadHead( &v->from, names, sizeof( names ) );
    done = wrong ? Patch_Refuse( to, "%s", wrong ) : 1;
    MakeTable( v->table );
    while ( done && Reader_Left( &v->from ) ) {
        done = ReadWindow( v, &lookedAt );
    }
    if ( done && v->from.wrong ) {
        done = Patch_Refuse( to, damaged );
    }
    if ( done && !v->here ) {
        done = Patch_Refuse( to, "There is nothing in it." );
    }
    if ( v->copiedStore >= 0 ) {
        ShowStores( v );                                        // from now on they are the layer's
        Unxz_Close( v->streams[0], 1 );
    }
    Unxz_Close( v->streams[1], 0 );
    Unxz_Close( v->streams[2], 0 );
    to->newSize = v->here == to->space.size ? 0 : v->here;
    free( v );
    return done;
}
