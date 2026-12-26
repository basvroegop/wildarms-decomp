// makemusic.h -- what makes music of another game's disc (makemusic.c) and the discs that it knows (wa2disc.c) want of one another
//
// What a disc has, and what a player may choose of it for which of this game's pieces, is one table for each disc, an otherDisc_t. How such a disc keeps its
// music and how that is made into sound is behind functions of it. makemusic.c does the rest, whatever disc it is: another one is a file like
// wa2disc.c and a line in the list of makemusic.c.
//
// Whoever puts the image of such a disc in the folder of the mods has a mod with the options of that table (mods.c). A piece is made when it is first wanted,
// while the game runs: so the functions of a disc are called on a thread of their own. Never two at a time, but beside everything else:
// they may use OtherImage_, malloc and the chip (below), and nothing of the game's or the port's that is not theirs. They may not stop the program,
// and nothing on the disc is to be believed: it may be damaged, or another one that is called the same.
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
    const char  *name;                          // of its file with --make-music, without ".wav"; and by which the options name it
    int         place, number;                  // where the disc has it, in that disc's own way
    const char  *tunes;                         // --make-music: of this game, as in music.txt; NULL: for none, only --make-music-all writes it
    double      level;                          // --make-music: how loud it is to be: as those are (loudness.h)
} otherPiece_t;

/* ===== What the player may choose: the options of the mod ===== */

typedef struct {
    const char  *tunes;                         // of this game, as in music.txt: "tune-DCE85F3C, disc-M00-1"
    const char  *piece;                         // the name of an otherPiece_t
    double      level;                          // how loud the ones of this game are, in LUFS (loudness.h): the piece is made as loud
} otherPlay_t;

typedef struct {
    const char          *name;                  // "Boss battle 2". With the option's name together at most 34 letters
    const char          *piece;                 // plays for the option's tunes; NULL: this game's own stay
    const otherPlay_t   *more;                  // others that come with it, up to one without tunes; NULL: none
} otherValue_t;

typedef struct {
    const char          *heading;               // of a group of options, above this one; NULL: it goes on. At most 36 letters
    const char          *name;                  // "Boss battles". It is kept by this name: a new one is a new option
    const char          *help;                  // up to 76 letters; two lines
    const char          *tunes;                 // which of this game's the choice is about; the first one's file is what the player hears
    double              level;
    const otherValue_t  *values;
    int                 count;                  // up to 32
    int                 standard;               // the one that it has at first
} otherOption_t;

typedef struct {
    const char  *title;                         // of the game, and which disc of it
    const char  *boot;                          // the program the console starts, by which the disc is known
    const char  *mod;                           // what the mod is called, and the folder of --make-music
    const char  *about;                         // a line or two about it, for the page
    int         edition;                        // another number when a piece comes out otherwise than before: what is kept is made anew then
    int         (*open)( char *why, int size );                                                     // reads what all pieces need; 0, and why
    int         (*make)( const otherPiece_t *of, madePiece_t *to, char *why, int size );            // 0, and why
    void        (*close)( void );                                                                   // frees what "open" has read; NULL: nothing to free
    const otherPiece_t  *pieces;
    int         count;
    const otherOption_t *options;
    int         optionCount;                    // up to 64
} otherDisc_t;

extern const otherDisc_t    wa2Disc;            // wa2disc.c

/* ===== The chip ===== */

// A second one (makechip.c), as the game may be playing on the first: whoever includes this file has the functions of the chip (port.h) from this one.
#include "port.h"
#define Spu_Init            MakeChip_Init
#define Spu_Set             MakeChip_Set
#define Spu_Get             MakeChip_Get
#define Spu_Write           MakeChip_Write
#define Spu_Leave           MakeChip_Leave
#define Spu_Render          MakeChip_Render

void Spu_Init( void );
void Spu_Set( int reg, int value );
int  Spu_Get( int reg );
void Spu_Write( int addr, const void *data, int size );
void Spu_Leave( unsigned voices );
void Spu_Render( short *out, const short *stream, const int *instead, int count );

#endif
