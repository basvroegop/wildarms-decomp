// othermusic.h -- a piece of music on the disc of another game: what a line "piece" of a mod.txt says of it (port/MODDING.md), and the call that makes it into sound
//
// What such a line says is all that is known here of a disc. There is no game's name in this code, no file of one and no place in one: only how Sony's later
// library writes down instruments and notes (othermusic.c, seqplay.c), and how a disc holds recorded sound (otherxa.c).
//
// OtherMusic_Make may run on a thread of its own while the game plays, but never twice at a time. It uses malloc, the disc's three functions and the second
// sound chip (makechip.c), and nothing of the game's. It never stops the program, and believes nothing that is on the disc or in the line.
#ifndef SYS_OTHERMUSIC_H
#define SYS_OTHERMUSIC_H

/* ===== The disc ===== */

// How it is read. An image has these (otherimage.c), and so may a folder with the few files that were unpacked from a packed one. "file" is a number that
// "find" gives, and means something to that disc only.
typedef struct otherDisc_s {
    int     (*find)( struct otherDisc_s *disc, const char *name, int *file, int *size );                    // "STG/STGMAP.BIN", large or small; 0: there is none
    int     (*read)( struct otherDisc_s *disc, int file, unsigned at, void *to, unsigned size );            // bytes of it; 0: they cannot be read
    int     (*readRaw)( struct otherDisc_s *disc, int file, int sector, void *to, int count );              // whole sectors of it, 2352 bytes each, from its first one on
    void    *data;                              // whatever these want
} otherDisc_t;

/* ===== The piece ===== */

enum {
    OTHER_SET,                                  // "set": a pack with a head, which begins at .bank
    OTHER_PARTS,                                // "bank", "samples", "tunes": the three without one
    OTHER_SEQUENCE,                             // "bank", "samples", "sequence": one tune that is not packed, at .tunes
    OTHER_XA                                    // "sectors", "xa": recorded
};

#define OTHER_ECHO_KIND     3                   // where the line and its disc say nothing
#define OTHER_ECHO_DEPTH    0x2000
#define OTHER_ECHO_KINDS    10

typedef struct {
    const char  *file;                          // on the disc
    int         kind;                           // OTHER_...
    unsigned    bank, samples, tunes;           // bytes from the start of the file
    int         tune;                           // 0 to 3
    int         echoKind, echoDepth;            // 0 to 9, and 0 to 0x7FFF
    int         firstSector, lastSector;        // of the file; the last one is in it
    int         xaFile, xaChannel;
    double      from, to;                       // OTHER_XA: seconds; to is 0: to the end
    int         isOnce;                         // it does not repeat, whatever it says itself
} otherPiece_t;

/* ===== The sound ===== */

#define OTHER_LOUDEST       400                 // percent, as in modmusic.c

typedef struct {
    short       *samples;                       // left and right in turn, 44100 a second; to be freed
    int         frames;
    int         from, to;                       // what repeats, in frames; to is 0: nothing does
    int         apart;                          // the most that a sample behind the repeat differs from what would have come there without it
    double      level;                          // how loud it is, in LUFS (loudness.h)
    int         loudness;                       // percent that make it as loud as was wanted: 1 to OTHER_LOUDEST
} otherSound_t;

// level: how loud it is to be, in LUFS: as the piece of this game is that it stands for. stop: it gives up soon after this is not 0 any more; NULL: never.
// 0: it could not be made, and why.
int OtherMusic_Make( otherDisc_t *disc, const otherPiece_t *piece, double level, const volatile int *stop, otherSound_t *to, char *why, int size );

/* ===== An image ===== */

// The .bin of a BIN/CUE, or an .iso, which has no raw sectors. The path may lead into a .zip (modfiles.h). NULL: it is none, and why.
otherDisc_t *OtherImage_Open( const char *path, char *why, int size );
void        OtherImage_Close( otherDisc_t *disc );
int         OtherImage_IsPacked( const otherDisc_t *disc );     // then a step back in it takes long
unsigned    OtherImage_Progress( const otherDisc_t *disc );     // how far a packed one has been read: percent

// The file that the console starts from the disc: "SCUS_944.84". 0: it says none.
int         OtherDisc_Boot( otherDisc_t *disc, char *to, int size );

#endif
