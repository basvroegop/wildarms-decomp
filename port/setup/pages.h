// pages.h -- what Setup's window shows and what follows from it, without anything of the window itself (window.c) or of a test (rehearse.c)
#ifndef SETUP_PAGES_H
#define SETUP_PAGES_H

typedef struct {
    const char  *download;                      // the folder with parts.txt and the archives
    const char  *beside;                        // where the player has Setup: on a Mac the folder of the app, not one within it
    const char  *disc, *game;                   // chosen already; or NULL
    int         copyDisc, overNewer, jobs, keep;
} wishes_t;

void        Pages_Start( const wishes_t *wishes );
// Draws the page that is due, in units (draw.h). 1: something goes on, so there may be something new to show even if the player does nothing: Pages_IsNew says when.
int         Pages_Draw( float w, float h );
int         Pages_IsNew( void );                // costs next to nothing, and a picture does not
void        Pages_Drop( const char *path );     // a file that was drawn into the window
void        Pages_Close( void );                // the player closes the window; asks first when something would be lost
int         Pages_IsOver( void );
void        Pages_End( void );                  // what still runs is stopped, and waited for
const char  *Pages_Title( void );               // for the window
const char  *Pages_Name( void );                // "home", "browse", "work", "done", "failed", "remove", "removed": for a test; "message" or "question" when one lies over it

#endif
