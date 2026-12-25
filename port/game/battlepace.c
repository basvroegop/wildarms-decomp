// battlepace.c -- whether a battle goes by itself at this moment, or the player has something to choose or to read. For the option "Battle
// Speed" (port/sys/battlespeed.c)
//
// Everything here only reads. What keeps the game's usual pace:
//
//     the menu of a battle, from the ring of commands to the target of the last one (RUNF_MENU)
//     a text of the map's script, and the name or the list a screen of its own asks for (RUNF_TEXTBOX, RUNF_SCREEN)
//     a message that tells something: who is ambushed, what a spell has done or not done, what the party has won
//
// The name of a skill is a message too, and the most frequent one. It goes with the battle: it says what can be seen the next moment, and
// spells and Force commands move under it already.
//
// Nothing else in a battle waits for the player. The game has no wheel for the ARMs and no other timing: a hit is a matter of
// random numbers.
#include "common.h"
#include "main/main.h"
#include "main/btl_local.h"
#include "main/btl_main.h"
#include "main/btl_unit.h"
#include "main/game_tables.h"
#include "../include/battlepace.h"

#define MESSAGES        72                  // btlMessages

// The kinds of messages that are a name (Btl_ShowMessage): of the party's skill, a monster's skill, a Force command and a Guardian.
static s32 IsName( s32 kind )
{
    return kind == 5 || kind == 6 || kind == 7 || kind == 10;
}

// The box does not keep which message it has, but its text has the message's own words in it.
static s32 TellsSomething( void )
{
    s32 id;

    for ( id = 0; id < MESSAGES; id++ ) {
        if ( !IsName( btlMessageKinds[id] ) && btlMessages[id][0] && strstr( btlMessageText, btlMessages[id] ) ) {
            return 1;
        }
    }
    return 0;
}

int BattlePace_Now( void )
{
    if ( !( runFlags & RUNF_BATTLE ) || ( runFlags & RUNF_WIPE ) ) {
        return PACE_NONE;
    }
    if ( runFlags & ( RUNF_MENU | RUNF_TEXTBOX | RUNF_SCREEN ) ) {
        return PACE_USUAL;
    }
    return btlMsgBox.state && ( ( btlMsgBox.flags & BOXF_HOLD ) || TellsSomething() ) ? PACE_USUAL : PACE_FASTER;
}
