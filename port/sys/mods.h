// mods.h -- the mods: what the page of the menu, the disc layer and the save states want of them (mods.c)
#ifndef SYS_MODS_H
#define SYS_MODS_H

#include "layer.h"
#include "modtext.h"
#include "music.h"

/* ===== What is in a mod (modcontent.c, modcheck.c) ===== */

typedef struct {                                // a file that the disc has at another place now, or with another size
    int             file;                       // Disc_Original's number
    int             sector;                     // of those added behind the disc, from 0; -1: where it was
    unsigned        size;
} moved_t;

typedef struct { char *from, *to; } modWord_t;  // of the game's texts

typedef struct content_s {
    layer_t         layer;                      // of the raw image: only bytes that are really others, sectors' check bytes left out
    moved_t         *moved;
    int             movedCount;
    unsigned        added;                      // sectors behind the disc
    unsigned        changed;                    // bytes
    unsigned        sum;                        // the same for the same mod, wherever it lies and whatever it is called; 0: it changes nothing of the disc
    musicPiece_t    *music;                     // the pieces that it has a sound file for (modmusic.c)
    int             musicCount;
    unsigned        musicSum;
    modWord_t       *words;                     // that the game says others for (modwords.c)
    int             wordCount;
    int             isWhole;                    // it puts the files of the disc in other places: it works only alone
    int             users;
    char            kind[24];                   // "PPF 3"
    char            about[320];                 // what it says of itself, in the letters of the game's font
    char            wrong[160];                 // why it cannot be used, or ""
    char            note[160];                  // what the player should know of it all the same, or ""
    char            musicNote[260];             // the same of its music
} content_t;

typedef struct {
    layer_t         layer;                      // its files are those of the contents
    unsigned        sectors;                    // of the disc with what has been added
    unsigned char   *entries;                   // new ones for the directory
} joined_t;

// path, name: the file or folder. text: its mod.txt, or NULL; chosen: the value of each of its options. With everything looked at; never NULL
content_t *Content_Load( const char *path, const char *name, modText_t *text, const short *chosen );
void Content_LoadAtOnce( content_t *of, const char *path, modText_t *text, const short *chosen );       // its music and words anew, for another choice
int  Content_IsAtOnce( const modText_t *text, int option );             // whether nothing but music and words hangs on it
void Content_Drop( content_t *of );                                     // its last user frees it

enum { NO_MOD, MOD_FOR_DISC, MOD_FOR_FILE, MOD_FILE, MOD_FOLDER, MOD_UNREADABLE };
int  Content_KindOf( const char *path, const char *name );              // what a file or a folder is, as far as a short look tells
int  Content_ChangesDisc( const content_t *of );                        // 0: it only has music and words
int  Content_HasOthers( const content_t *of );                           // music or words
int  Content_ChangesProgram( const content_t *of );                     // the file that the console starts, which RetroAchievements knows the game by
int  Content_Overlaps( const content_t *one, const content_t *other );  // whether they want different bytes at one place, or one piece of music
int  Content_Join( content_t *const *all, int count, joined_t *to );    // in this order, the last one wins; 0: no memory. The contents have to stay
void Joined_Free( joined_t *of );
int  Content_Refuse( content_t *of, const char *format, ... ) __attribute__(( format( printf, 2, 3 ) ));    // 0; only the first reason counts

void Words_SetForce( content_t *const *mods, int count );                // modwords.c: the words of these, in their order
void Content_Check( content_t *of );                                    // modcheck.c: fills in isWhole, wrong and note

/* ===== The player's list ===== */

typedef struct {
    char            name[200];                  // the way to it from the folder
    int             isOn;                       // as the player wants it
    unsigned        stamp;                      // of its files, when its content was looked at
    content_t       *content;                   // NULL: nobody has looked yet
    modText_t       *text;                      // its mod.txt, or NULL
    short           chosen[MOST_OPTIONS];       // a value of each of its options
    char            *kept;                      // what the player has chosen of them, as mods.txt says it, or NULL
    char            title[60];                  // what mod.txt calls it, or ""
    int             toTake;                     // something else was chosen, and nobody has called Mods_TakeChoices yet
    int             isNew;                      // nobody has switched it on or off so far
    int             isTold;                     // a new one that could not be used, and the player knows
} mod_t;

int  Mods_ChooseFolder( const char *path );     // --mods
int  Mods_ChooseOne( const char *name );        // --mod: these are on in this run, in this order, and nothing is kept
void Mods_ChooseNone( void );                   // --no-mods
void Mods_Init( int playerFile );               // playerFile: the run may use the player's own folder
void Mods_Start( void );                        // the ones that are on, before anything has been read from the disc
int  Mods_Print( void );                        // --check-mods: what each one is; how many cannot be used (modmaker.c)

const char *Mods_Folder( void );                // "" when there is none for this run
int  Mods_AreGiven( void );                     // by the command line
void Mods_MakeFolder( void );
int  Mods_Scan( void );                         // looks what is in the folder now; how many
int  Mods_Count( void );                        // as at the last scan
mod_t *Mods_Get( int number );
void Mods_Look( int number );                   // fills in its content; may take a second
const char *Mods_SetOn( int number, int on );   // why not, or NULL
void Mods_Move( int number, int by );
void Mods_Choose( int number, int option, int value );      // of its mod.txt; it counts with the next line:
void Mods_TakeChoices( int number );            // music and words are others at once; what changes the disc may take a second here
void Mods_NameFor( const mod_t *of, char *to, int size );  // what the player reads: mod.txt's name, or that of the file
const char *Mods_Save( void );                  // why not, or NULL
int  Mods_AreOthers( void );                    // whether the ones that are on do something else to the disc than those in force
int  Mods_OverlapsWith( int number );           // another one that is on, or -1

/* ===== The ones in force ===== */

void Mods_NamesInForce( char *to, unsigned size );      // "" when there are none
unsigned Mods_Sum( void );                      // of what they do to the disc, in their order; 0: nothing. Music and words are no part of it: a state goes on without
void Mods_AskAnew( void );                      // the game begins anew with those that are on
void Mods_Frame( void );                        // of the game's, at a moment when a program may start: does so. May not return
void Mods_SayStop( char *text, unsigned size ); // adds to the text of a stop which mods were on
void Mods_Reset( void );                        // "All defaults": every one off

#endif
