// desktop.h -- what Setup's window wants of the system beside system.h: the player's folders, other programs, a box (desktop_unix.c, desktop_windows.c)
#ifndef SETUP_DESKTOP_H
#define SETUP_DESKTOP_H

#include "system.h"

/* ===== Places ===== */

typedef struct {
    char    name[100];                          // for the player: "Downloads", "Memory card SAMSUNG"
    char    path[PATH_MOST];
    int     search;                             // the disc image is looked for in it, and in the folders in it
} place_t;

int         Desktop_Places( place_t *to, int most );                        // how many there are; the first is the player's own folder
void        Desktop_GameFolder( char *to );                                 // where a game goes when the player does not say; to: PATH_MOST
void        Desktop_DataFolder( char *to );                                 // the player's saves, settings and mods, as the game has it; to: PATH_MOST
int         Desktop_Asks( const char *path );                               // the system asks the player before it lets a program look there
int         Desktop_IsFolder( const char *path );                           // or leads to one
int         Desktop_IsHidden( const char *folder, const char *name );       // a file or folder that the system does not show either

void        Desktop_ShowPaths( char *text );                                // the paths in a text for the player as this system writes them

/* ===== Other programs ===== */

int         Desktop_Play( const char *game );                               // starts the game, which goes on when Setup ends
void        Desktop_ShowFolder( const char *folder );                       // in the system's own window

// What brings the game to where programs are started. NULL: there is nothing to be done on this system.
const char  *Desktop_EntryName( void );                                     // for a button: "Add to Steam"
int         Desktop_MakeEntry( const char *game, char *said, int size );    // it may take some seconds; "said" is for the player, also when it has failed
// The entry for this very game, in the start menu or that of applications: "name" gets what it is, for the player. One that starts another copy is not it.
int         Desktop_FindEntry( const char *game, char *name, int size );
void        Desktop_RemoveEntry( const char *game );

/* ===== Without a window ===== */

int         Desktop_HasScreen( void );                                      // whether a window can be thought of at all
void        Desktop_Say( const char *text );                                // in a box of the system's, as good as it can
void        *Desktop_Library( const char *path );                           // NULL: it is not there, or cannot be used here
void        *Desktop_Function( void *library, const char *name );

#endif
