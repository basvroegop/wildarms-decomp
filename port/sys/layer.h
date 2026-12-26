// layer.h -- what mods put over the disc image, as a list of pieces (layer.c); and the readers of the mods' files
//
// All of this works with "places": bytes from the start of the raw image (2352 for each sector) or, for a patch on one file, from the start
// of that file.
#ifndef SYS_LAYER_H
#define SYS_LAYER_H

#include <limits.h>

#define RAW_BYTES           2352                // of a sector in the image
#define RAW_HEAD            24                  // of those before the data: sync, header, subheader
#define DATA_BYTES          2048

/* ===== Pieces ===== */

enum { FROM_DISC, FROM_STORE, FROM_BYTE };

typedef struct {
    unsigned        at, size;                   // so many bytes from there on
    unsigned        from;                       // where they are in the disc image or the store; or the byte itself, again and again
    unsigned short  kind, store;
} piece_t;

#define MOST_PIECES         2000000

typedef struct {
    piece_t     *list;                          // settled: in the order of their places, and none over another
    unsigned    count, room;
    int         isFull;                         // there were more than MOST_PIECES, or there is no memory for them
} pieces_t;

void Pieces_Add( pieces_t *to, unsigned at, unsigned size, int kind, int store, unsigned from );
void Pieces_Overlay( pieces_t *below, const pieces_t *above );          // the ones of "above" win
void Pieces_Settle( pieces_t *of );             // of two that share a place the later one in the list wins
unsigned Pieces_Find( const pieces_t *in, unsigned at );                // the first that does not end before that place
void Pieces_Free( pieces_t *of );

/* ===== Stores: the files of a mod, which stay open, and what was packed in them ===== */

typedef struct {
    int             fd;                         // -1: it is in memory
    char            *path;
    unsigned char   *bytes;
    unsigned        from, size;                 // the first byte in the file: it may be a part of a .zip
} store_t;

typedef struct {
    pieces_t        pieces;                     // where there is none, the disc is as it was
    store_t         *stores;
    int             storeCount;
} layer_t;

int  Layer_AddFile( layer_t *to, const char *path, unsigned from, unsigned size );       // the number of the store, or -1 and errno. size 0: the whole file
int  Layer_AddMemory( layer_t *to, unsigned char *bytes, unsigned size );       // the layer frees them
int  Layer_Read( const layer_t *of, unsigned at, void *to, unsigned size );     // through it; 0 when something cannot be read. From any thread
void Layer_OpenAgain( const layer_t *of );      // a card or a drive was away for a moment
void Layer_Free( layer_t *of );

int  Store_Read( const store_t *from, unsigned at, void *to, unsigned size );

/* ===== What a patch is made for: the whole disc, or one file on it ===== */

typedef struct {
    int             sector;                     // where the file begins; -1: the raw image
    unsigned        size;
} space_t;

int  Space_Read( const space_t *of, const layer_t *through, unsigned at, void *to, unsigned size );     // through: of places in the space, or NULL

/* ===== The readers ===== */

// Every byte of a mod's file may be anything. A reader never goes over its end, and remembers when it was asked to.
typedef struct {
    const store_t   *of;
    unsigned        at, end;
    int             wrong;                      // it ended too early, or cannot be read
    unsigned        bufferAt, bufferSize;
    unsigned char   buffer[0x4000];
} reader_t;

void Reader_Start( reader_t *of, const store_t *store );
int  Reader_Byte( reader_t *from );             // 0 after the end
unsigned Reader_Number( reader_t *from, int bytes, int isBig );         // 1 to 4 of them
int  Reader_Bytes( reader_t *from, void *to, unsigned size );
void Reader_Skip( reader_t *from, unsigned size );
unsigned Reader_Left( const reader_t *from );

typedef struct {
    space_t         space;                      // in: what it is for
    int             store;                      // in: the patch itself, a store of "layer"
    layer_t         layer;                      // out: what it changes, by places in the space
    unsigned        newSize;                    // out: of the space, or 0: as it was
    char            wrong[160];                 // out: why it cannot be used, or ""
    char            about[200];                 // out: what it says of itself, or ""
    int             knowsDisc;                  // out: it has something by which to see whether this is its disc, and it is
} patch_t;

int  Patch_Refuse( patch_t *of, const char *format, ... ) __attribute__(( format( printf, 2, 3 ) ));     // 0

int  Ppf_Read( patch_t *to );                   // 1, or 0 with "wrong". The pieces are not settled yet
int  Ips_Read( patch_t *to );
int  Vcdiff_Read( patch_t *to );
int  Vcdiff_Names( const store_t *of, char *from, int size );           // what the file was called that the patch was made from; 0: it does not say

/* ===== The xz packing within a VCDIFF file (unxz.c) ===== */

typedef struct unxz unxz_t;                     // one stream, which comes in parts

unxz_t *Unxz_Open( void );
int  Unxz_Part( unxz_t *of, const unsigned char *from, unsigned size, unsigned wanted );    // so many bytes more; 0: it is damaged, or too much
int  Unxz_Next( unxz_t *of, const unsigned char **at, const unsigned char *end );       // or by itself, piece for piece: the bytes it gave, 0 at the end, -1 damaged
void Unxz_Forget( unxz_t *of, unsigned keep );  // of what it has given only the last ones stay, "keep" or a few more: as many as the packer looks back
unsigned char *Unxz_Bytes( unxz_t *of, unsigned *size );                // all so far; the next part may move them
void Unxz_Close( unxz_t *of, int keep );        // keep: the bytes are the caller's

#define MOST_UNPACKED       0x0C000000          // bytes of one mod in memory: 192 MB

#endif
