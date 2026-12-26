// startscreens.c -- which screen is there on which a button is free for the port's pages (port/sys/startline.c): the title, the choice of a
// save before the game, or the main menu. It only reads
#include "common.h"
#include "main/main.h"
#include "../include/startscreens.h"

// Both have one use on the title: they are in the secret sequence of 24 buttons that leads to the developers' mode
// (src/opening/title_main.c, Title_StepDebugCodes), but not its first one. So they are free as long as no sequence has been begun.
#define TITLE_STEP      ( *(s32 *)0x801768B0 )      // OPENING.EXE's runFlags, OPSTEP_*
#define TITLE_SEQUENCE  ( *(s32 *)0x801767F8 )      // its debugCodePos
#define TITLE_BRIGHT    ( *(s32 *)0x801769B8 )      // its titleBright: 128 when it is all there

int StartScreens_IsTitle( void )
{
    return TITLE_STEP == 0 && TITLE_BRIGHT == 128 && TITLE_SEQUENCE == 0;
}

// UT0.OVR's cardScreenState. It reads the cards at 0, loads at 4 and is done at 32.
#define SAVES_STATE     ( *(s16 *)0x801BFA02 )
#define SAVES_LOADING   4
#define SAVES_CHARACTER 5                           // a new game: who begins

// The screen for saves as the game starts, not the one of the main menu or of a place where one saves. It knows yes, no and the directions.
int StartScreens_IsSaves( void )
{
    return startState == 2 && runFlags & RUNF_SCREEN && screenStack[screenDepth] == MSCREEN_CARD_SAVE
           && saveScreenMode == SAVEMODE_START
           && SAVES_STATE > 0 && SAVES_STATE <= SAVES_CHARACTER && SAVES_STATE != SAVES_LOADING;
}

// The main menu, as long as the cursor goes over its icons. The game has no use for square there, unless the player has put something else on it
// with "Controller Config.": the menu's own four actions and the directions go first. The help line is where the port's line would be.
#define PAD_SQUARE      0x80                        // as the game has the buttons (libetc.h's PADRleft)

int StartScreens_IsMainMenu( void )
{
    static const u8 used[] = { 4, 5, 6, 12, 13, 14, 15 };
    s32             i;

    if ( !( runFlags & RUNF_MENU ) || runFlags & ( RUNF_SCREEN | RUNF_BATTLE | RUNF_NO_WINDOWS ) || mainMenuRing.state != 1 || menuHelp->shown > 0 ) {
        return 0;
    }
    for ( i = 0; i < sizeof( used ); i++ ) {
        if ( PAD_IN( PAD_SQUARE, used[i] ) ) {
            return 0;
        }
    }
    return 1;
}
