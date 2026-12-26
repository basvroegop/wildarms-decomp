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
int  Lower_IsTaken( const unsigned long *word );       // whether it is not to be above (lowerTakes)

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
    int         isAll;                          // the targets are chosen together
} lowerAsked_t;

typedef enum {
    DEED_POINT,                                 // the icon, as when its direction is held; for this frame of the game
    DEED_EXPLAIN,                               // the same, and the button for its help
    DEED_CHOOSE,                                // the cursor goes to that line
    DEED_CONFIRM,                               // ring: that icon. Else what the cursor is on
    DEED_TAKE,                                  // choose, and confirm in the next frame; only choose, when that would be a command at once (isLast) and the cursor
                                                // has not been put there before
    DEED_BACK
} lowerDeed_t;

void LowerMenu_Read( lowerAsked_t *to );
int  LowerMenu_At( int x, int y );                                      // the icon there, in the console's dots from the corner of its picture; -1: none
void LowerMenu_Do( lowerDeed_t deed, int number, int which );           // in the game's next frame, if it still asks which

/* ===== What a window of it has to choose from (port/game/lowerlist.c) ===== */

typedef enum { LIST_NONE, LIST_ITEMS, LIST_SKILLS, LIST_FORCES, LIST_EQUIP, LIST_GEAR, LIST_PLANS, LIST_ORDER } lowerListKind_t;

// One of the game's small pictures: a piece of a sheet of 16 colours. page: where that begins in video memory, across. w 0: none
typedef struct {
    short       page, u, v, w, h;
    short       coloursX, coloursY;
} lowerSprite_t;

#define LOWER_PARTS     3
#define LOWER_HELP      48

typedef struct {
    int             isThere;                    // else the place is empty, and the cursor goes over it all the same
    int             isGrey;                     // the game would refuse it
    int             isLast;                     // with it the command is given, and nothing is asked any more
    lowerSprite_t   label, icon;
    int             look;                       // a face; -1: none
    char            name[LOWER_NAME];
    struct {
        lowerSprite_t   label;
        char            text[12];
    } parts[LOWER_PARTS];                       // beside the name: how many, what it costs
} lowerOption_t;

typedef struct {
    lowerListKind_t kind;
    int             which;                      // another number for each window and each member it is about
    int             count, cols;                // the places, and how many beside each other
    int             used;                       // until the last one that is not empty
    int             chosen, held;               // where the cursor is, and what has been chosen before in the same window; -1: nothing
    int             top;                        // the first that the game's own window shows
    int             isLast;                     // of the one with the cursor
    lowerMember_t   who;                        // whose turn it is, or whom it is about
    char            title[LOWER_HELP];          // instead of that, when it is about all of them
    char            help[LOWER_HELP];           // of the one with the cursor
} lowerList_t;

#define LOWER_NOTES     10

// Beside the list: what the slot has now and the values with it and with the one under the cursor; or the new order so far.
typedef struct {
    int             count;
    struct {
        lowerSprite_t   label;
        char            text[LOWER_NAME], next[8];      // next: with the one under the cursor, when that is another value
        int             isBetter, look;
    } notes[LOWER_NOTES];
} lowerNotes_t;

lowerListKind_t LowerList_Kind( void );
void LowerList_Read( lowerList_t *to );
void LowerList_ReadOption( int number, lowerOption_t *to );
void LowerList_ReadNotes( lowerNotes_t *to );
int  LowerList_IsLast( int number );

// port/sys/lower.c, for port/psyq/ and port/game/
enum { TAKES_BATTLE = 1, TAKES_MENU = 2 };       // the menu of a battle, with the party's names and HP; the main menu
extern int  lowerTakes;                         // which of them are on the second screen alone, for now
void Lower_TakeList( void );                    // the game's list has just been drawn, and it is still known what belongs to which window
int  Lower_WantsList( void );                   // whether that is to be known of the next one

#endif
