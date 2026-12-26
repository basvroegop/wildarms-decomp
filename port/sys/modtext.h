// modtext.h -- mod.txt: what a mod is called, what the player can choose of it, and what belongs to which choice (modtext.c). The format: port/MODDING.md
#ifndef SYS_MODTEXT_H
#define SYS_MODTEXT_H

#include "othermusic.h"

#define MOD_TEXT            "mod.txt"
#define MOST_OPTIONS        64
#define MOST_VALUES         32
#define ROW_LETTERS         34                  // of the names of an option and its value together: they share a row of the page
#define TITLE_LETTERS       34
#define HELP_LETTERS        76
#define ABOUT_LETTERS       300
#define MOST_WORD           200                 // letters of a word, or of a few in a row

// All texts lie in the bytes of the file, which stay as long as this does.
typedef struct {                                // what stands behind the ";" of a sound
    double          from, to;                   // seconds; less than 0: nothing is said
    int             isOnce;
    int             loudness;                   // percent; -1: nothing is said
    int             isAuto;                     // of what makes it as loud as the piece that it stands for
} soundWish_t;

typedef struct {
    const char      *name, *boot, *title;       // boot: the file that it starts, "SCUS_944.84"
    int             echoKind, echoDepth;
    int             line;
    char            *image;                     // where the player has it, or NULL (Content_LoadAtOnce)
} modDisc_t;

typedef struct {
    const char      *name;
    int             disc;                       // -1: a sound file of the mod
    const char      *file;
    otherPiece_t    of;                         // of a disc
    int             hasEcho;                    // of its own
    soundWish_t     wish;
    int             line;
    int             isWrong;                    // what it says is not enough
} modPiece_t;

typedef struct {
    const char      *heading;                   // above it, or NULL
    const char      *name, *help;               // help: "" when there is none
    const char      *tunes;                     // "for", or NULL
    const char      *values[MOST_VALUES];
    int             count, standard;
    int             isSwitch;
    int             line;
} modOption_t;

typedef enum { MOD_USE, MOD_MUSIC, MOD_WORD } modLineKind_t;

typedef struct modLine_s {                      // something that is in the mod
    modLineKind_t   kind;
    int             option, value;              // it counts when that one is chosen; option -1: always
    const char      *tunes;                     // MOD_MUSIC: for which; NULL: those of its option
    const char      *what;                      // the file or folder, the name of a piece, or a word of the game's texts
    const char      *with;                      // MOD_WORD: what the game says in its place
    soundWish_t     wish;
    int             line;
} modLine_t;

typedef struct {
    int             line;                       // 0: of the whole
    int             isFatal;                    // the mod cannot be used
    char            text[140];
} modFault_t;

typedef struct modText_s {
    char            *bytes;
    const char      *name, *author, *version;   // "" when it does not say
    char            about[ABOUT_LETTERS + 1];
    modDisc_t       *discs;
    modPiece_t      *pieces;
    modOption_t     *options;
    modLine_t       *lines;
    modFault_t      *faults;                    // by their lines
    int             discCount, pieceCount, optionCount, lineCount, faultCount;
} modText_t;

modText_t *ModText_Read( const char *path );    // NULL: there is no such file, or no memory
void ModText_Free( modText_t *of );
void ModText_Fault( modText_t *of, int line, int isFatal, const char *format, ... ) __attribute__(( format( printf, 4, 5 ) ));      // once for each line
const modFault_t *ModText_FirstFault( const modText_t *of, int isFatal );       // or NULL

const char *ModText_MissingDisc( const modText_t *of );   // the title of a disc that the player does not have there, or NULL. of: may be NULL
int  ModText_Piece( const modText_t *of, const char *name );                    // its number, or -1
int  ModText_FindValue( const modOption_t *of, const char *name );
// Whether a line names this file, or a folder that it is in. Both from mod.txt's folder; within: the folder that is being looked at ("" for all), itself not counted
int  ModText_NamesFile( const modText_t *of, const char *way, const char *within );
int  ModText_ReadWish( char *text, soundWish_t *to );                           // one of those behind a ";"; 0: it is none

// Taking lines apart, also those of music.txt
char *Text_Trim( char *text );
char *Text_CutOff( char *text );                // at the first ";" that is not between quotes: what is behind it, or NULL
char *Text_Unquote( char *text );

#endif
