// lowerpage.h -- the pages of the second screen (lowermap.c, lowerbattle.c) and what they share (lower.c)
#ifndef LOWERPAGE_H
#define LOWERPAGE_H

#include "mapdraw.h"
#include "seen.h"
#include "../include/lower.h"

#define LOWER_BACK      0x101018                // where there is nothing

// The picture that a page draws on: w x h dots of the screen, by of them for one of the console's.
typedef struct {
    unsigned    *dots;                          // 0xRRGGBB
    int         w, h, by;
} lowerSheet_t;

typedef enum { STEP_MORE, STEP_DONE, STEP_GIVEN_UP } lowerStep_t;

// What a page shows is made in small steps, one in each frame of the game, so that none of them is long. Key tells whether there is something new:
// a number for all that it shows now. Stir is one for what the player does or has to see: the screen stays light as long as that changes. Begin takes
// up what Key has seen, and Step is called until it is done; it may give up when the game has gone on.
typedef struct {
    unsigned    (*Key)( const lowerSheet_t *to );
    unsigned    (*Stir)( void );                // after Key; NULL: the same as that
    void        (*Begin)( const lowerSheet_t *to );
    lowerStep_t (*Step)( const lowerSheet_t *to );
    unsigned    pause;                          // microseconds from one picture to the next, at least
} lowerPage_t;

extern const lowerPage_t lowerTitlePage, lowerFieldPage, lowerBattlePage;

// lower.c
unsigned Lower_Sum( unsigned sum, const void *of, int size );       // goes on with a key
#define LOWER_SUM       2166136261u             // and begins one
void Lower_Fill( const lowerSheet_t *to, int x, int y, int w, int h, unsigned colour );
void Lower_Edge( const lowerSheet_t *to, int x, int y, int w, int h, int line, unsigned colour );    // line dots wide, inside the rectangle
void Lower_Write( const lowerSheet_t *to, int x, int y, int letters, const char *text );
void Lower_WriteHp( const lowerSheet_t *to, int right, int y, int hp, int most );       // "123/456", its end at right
void Lower_Bar( const lowerSheet_t *to, int x, int y, int w, int h, float part );      // of somebody's HP, in the colours of those above
void Lower_States( const lowerSheet_t *to, int x, int y, int states, int most );         // the game's symbols for poison and the like

// lowermap.c
void LowerMap_EndFrame( void );                 // of the game: what it had for the map is not to be read any more
void LowerMap_Forget( void );
// lowerbattle.c
void LowerBattle_Forget( void );
int  LowerBattle_HasMenu( void );                // the menu of a battle is there, or a message
void LowerBattle_Take( void );                  // of the list that has just been drawn

#endif
