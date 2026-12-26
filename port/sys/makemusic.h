// makemusic.h -- what --make-music (makemusic.c) and the discs that it knows (wa2disc.c) want of one another
//
// What a disc has and which of its pieces is for which of this game's is one table for each disc, an otherDisc_t. How such a disc keeps its music and how that is
// made into sound is behind two functions of it. makemusic.c does the rest, whatever disc it is: another one is a file like wa2disc.c and a line in
// the list of makemusic.c.
#ifndef SYS_MAKEMUSIC_H
#define SYS_MAKEMUSIC_H

/* ===== The image of the other disc (otherimage.c) ===== */

int  OtherImage_Open( const char *path, char *why, int size );                      // 0, and why
int  OtherImage_Find( const char *name, int *sector, int *size );                   // "BTL/BATLSND.BIN"
int  OtherImage_Read( int sector, unsigned at, void *to, unsigned size );           // of what begins at that sector; 0 when it cannot be read
void *OtherImage_Load( const char *name, int *size, char *why, int whySize );       // a whole file, to be freed, or NULL and why

/* ===== A piece, and a disc ===== */

typedef struct {
    short       *samples;                       // left and right in turn, 44100 a second; to be freed
    int         frames;
    int         from, to;                       // what repeats; to is 0: nothing does
    int         apart;                          // the most that a sample behind the repeat differs from what would have come there without it
} madePiece_t;

typedef struct {
    const char  *name;                          // of its file, without ".wav"
    int         place, number;                  // where the disc has it, in that disc's own way
    const char  *tunes;                         // of this game, as in music.txt; NULL: for none, only --make-music-all writes it
    double      level;                          // how loud it is to be: as those are (loudness.h)
} otherPiece_t;

typedef struct {
    const char  *title;                         // of the game, and which disc of it
    const char  *boot;                          // the program the console starts, by which the disc is known
    const char  *mod;                           // the mod's folder
    int         (*open)( char *why, int size );                                                     // reads what all pieces need; 0, and why
    int         (*make)( const otherPiece_t *of, madePiece_t *to, char *why, int size );            // 0, and why
    const otherPiece_t  *pieces;
    int         count;
} otherDisc_t;

extern const otherDisc_t    wa2Disc;            // wa2disc.c

#endif
