// lower.h -- what a second screen tells of the game (port/game/lower.c reads it, port/sys/lower.c draws it). Plain numbers only: port/sys/
// does not see the game's headers.
#ifndef PORT_LOWER_H
#define PORT_LOWER_H

#include "enemies.h"

#define LOWER_NAME     24
#define LOWER_MONSTERS ( FIGHTERS_MOST - PARTY_MOST )

typedef enum {
    LOWER_FIELD,                               // the party is on a map: it walks about, talks, or a scene runs
    LOWER_MENU,                                // a menu, a shop or another of the game's screens lies over it
    LOWER_BATTLE
} lowerScene_t;

typedef struct {
    char    name[LOWER_NAME];
    int     who;                                // 0 Rudy, 1 Jack, 2 Cecilia; in a battle the number of the figure as well
    int     look;                               // of the save screen's faces
    int     hp, maxHp, mp, maxMp;
    int     states;                             // the nine of the game's small symbols, from bit 8 down; the last only in a battle
    int     force, forceLevel;                  // 0 to 100, and 0 to 4; only in a battle
    int     isChoosing;                         // the menu of a battle asks for this one's command
    int     isPointedAt;
    int     place;                              // in the list that the cursor goes through, while one of them is to be chosen; else -1
} lowerMember_t;

typedef struct {
    char    name[LOWER_NAME];
    int     figure;                             // its number for Enemies_Read
    int     isPointedAt;
    int     place;                              // the same
} lowerMonster_t;

lowerScene_t Lower_Scene( void );
int  Lower_ReadParty( lowerMember_t to[PARTY_MOST] );         // in the party's order, in a battle as they stand from left to right; how many
int  Lower_ReadMonsters( lowerMonster_t to[LOWER_MONSTERS] );        // those that are left, as they stand from left to right while the player chooses; how many
// The rectangle around the ring of commands and the windows that open from it, as they are when they have opened, in the console's dots from the corner
// of its picture; 0 when none is there. The windows of the monsters, the party and whoever chooses are not among them: the second screen has its own.
// help: the line that explains, x1 = 0 when there is none.
int  Lower_ReadMenu( cover_t *around, cover_t *help );
int  Lower_IsMenus( const unsigned long *word );       // whether a primitive of the game's list belongs to those
int  Lower_IsBattles( const unsigned long *word );     // the same with the three others and the party's names and HP

/* ===== A finger in the menu of a battle (port/game/lowermenu.c) ===== */

typedef enum {
    ASKS_NOTHING,
    ASKS_ICON,                                  // of the ring
    ASKS_LINE,                                  // of a window; it may have none to choose, only something to read
    ASKS_MONSTER,                               // a target
    ASKS_MEMBER
} lowerAsks_t;

typedef struct {
    lowerAsks_t what;
    int         which;                          // another number for each ring, window and member whose turn it is: a finger that has begun with one means no other
    int         canGoBack;
    int         chosen;                         // the line the cursor is on, or the place of the target
    int         isAll;                          // the targets are chosen together
} lowerAsked_t;

typedef enum {
    DEED_POINT,                                 // the icon, as when its direction is held; for this frame of the game
    DEED_EXPLAIN,                               // the same, and the button for its help
    DEED_CHOOSE,                                // the cursor goes to that line
    DEED_CONFIRM,                               // ring: that icon. Else what the cursor is on
    DEED_TAKE,                                  // choose, and confirm in the next frame
    DEED_SCROLL,                                // so many rows down
    DEED_BACK
} lowerDeed_t;

void LowerMenu_Read( lowerAsked_t *to );
int  LowerMenu_At( int x, int y );                                      // the icon or the line there, in the console's dots from the corner of its picture; -1: none
void LowerMenu_Do( lowerDeed_t deed, int number, int which );           // in the game's next frame, if it still asks which

// port/sys/lower.c, for port/psyq/
extern int  lowerTakes;                         // 1: a battle's menu is on the second screen alone, for now
void Lower_TakeList( void );                    // the game's list has just been drawn, and it is still known what belongs to which window
int  Lower_WantsList( void );                   // whether that is to be known of the next one

#endif
