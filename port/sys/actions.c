// actions.c -- which button does what: the player's own choice for the game's six actions, and what that means on the port's own pages
//
// The game keeps the buttons of "Controller Config." in the save, so with an older one the older buttons came back. What the player has changed on
// that screen (port/game/controller.c) is kept here instead, in settings.txt, and it is in force in every save and every state from then on. As
// long as nothing has been changed there the save's own are in force, as in the original.
//
// The port's pages know four of the actions: cross is "Accept" there, circle "Cancel", square "Tools" and triangle "Menu". They go on asking for
// BUTTON_CROSS, and Actions_Roles gives them that when the player's button for "Accept" is pressed. The pictures on them come from Actions_Number.
// L1 and R1 turn pages there. When one of them is an action's, L2 and R2 do that, or else a button on the right that is free.
//
// What always opens the settings menu, both sticks pressed and F1, is no action and cannot be given away.
#include <string.h>
#include "port.h"
#include "../include/controller.h"
#include "../include/state.h"

int     ownActions;                                 // the setting: 1 when the player has chosen
int     actionButtons[ACTIONS][2] = { { NUMBER_TRIANGLE }, { NUMBER_SQUARE }, { NUMBER_CROSS }, { NUMBER_CIRCLE }, { NUMBER_START }, { NUMBER_CROSS } };

/* ===== The choice ===== */

int Actions_AreSound( const actionButtons_t of )
{
    unsigned    seen = 0;
    int         i, j;

    for ( i = 0; i < ACTIONS; i++ ) {
        if ( !of[i][0] && !of[i][1] ) {
            return 0;
        }
        if ( i == ACTION_DASH ) {                   // it shares with the others
            seen = 0;
        }
        for ( j = 0; j < 2; j++ ) {
            if ( of[i][j] && ( !NUMBER_IS_GAMES( of[i][j] ) || seen & 1u << of[i][j] ) ) {
                return 0;
            }
            seen |= of[i][j] ? 1u << of[i][j] : 0;
        }
    }
    return 1;
}

// By an edited settings.txt the choice may be none that one can play with. Then it does not count.
int Actions_Chosen( actionButtons_t to )
{
    static int isTold;
    STATE_OUT( "of the settings, once", isTold );

    memcpy( to, actionButtons, sizeof( actionButtons ) );
    if ( !ownActions || Actions_AreSound( to ) ) {
        return ownActions;
    }
    if ( !isTold ) {
        isTold = 1;
        Log_Always( "settings: an action has no button, or two have the same one: the buttons are the save's" );
    }
    return 0;
}

void Actions_Choose( const actionButtons_t chosen )
{
    memcpy( actionButtons, chosen, sizeof( actionButtons ) );
    ownActions = 1;
}

/* ===== What it means on the port's pages ===== */

// Those in force: also where the game itself does not run.
void Actions_Now( actionButtons_t to )
{
    int i;

    if ( Actions_Chosen( to ) || ( Program_IsPlayed() && Controller_Read( to ) && Actions_AreSound( to ) ) ) {
        return;
    }
    for ( i = 0; i < ACTIONS * 2; i++ ) {
        to[i / 2][i % 2] = Settings_Default( &actionButtons[i / 2][i % 2] );
    }
}

#define PAGE_ACTIONS    4                           // that the pages know

static const struct { unsigned button; int symbol; } pageActions[PAGE_ACTIONS] = {
    [ACTION_MENU] = { BUTTON_TRIANGLE, SYMBOL_TRIANGLE }, [ACTION_TOOLS] = { BUTTON_SQUARE, SYMBOL_SQUARE },
    [ACTION_ACCEPT] = { BUTTON_CROSS, SYMBOL_CROSS }, [ACTION_CANCEL] = { BUTTON_CIRCLE, SYMBOL_CIRCLE }
};

// The number of the button that has the part of this one on the port's pages, 0: none is left for it.
int Actions_Number( int symbol )
{
    static const int    others[2][6] = {
        { NUMBER_L1, NUMBER_L2, NUMBER_SQUARE, NUMBER_TRIANGLE, NUMBER_CIRCLE, NUMBER_CROSS },
        { NUMBER_R1, NUMBER_R2, NUMBER_CIRCLE, NUMBER_CROSS, NUMBER_SQUARE, NUMBER_TRIANGLE }
    };
    actionButtons_t     now;
    unsigned            used = 0;
    int                 i, found = 0;

    Actions_Now( now );
    for ( i = 0; i < PAGE_ACTIONS; i++ ) {
        if ( pageActions[i].symbol == symbol ) {
            return now[i][0] ? now[i][0] : now[i][1];
        }
        used |= 1u << now[i][0] | 1u << now[i][1];
    }
    if ( symbol != SYMBOL_L1 && symbol != SYMBOL_R1 ) {
        i = symbol == SYMBOL_START ? NUMBER_START : symbol + 1;
        return used & 1u << i ? 0 : i;
    }
    for ( i = 0; i < 6 && !( symbol == SYMBOL_R1 && found ); i++ ) {        // L1 first, so that both do not take the same one
        if ( !( used & 1u << others[0][i] ) ) {
            found = others[0][i];
            break;
        }
    }
    if ( symbol == SYMBOL_L1 ) {
        return found;
    }
    used |= 1u << found;
    for ( i = 0; i < 6; i++ ) {
        if ( !( used & 1u << others[1][i] ) ) {
            return others[1][i];
        }
    }
    return 0;
}

static const struct { unsigned button; int symbol; } pageOthers[] = {
    { BUTTON_L1, SYMBOL_L1 }, { BUTTON_R1, SYMBOL_R1 }, { BUTTON_START, SYMBOL_START }, { BUTTON_SELECT, SYMBOL_SELECT }
};

#define ALL_ROLES       ( BUTTON_CROSS | BUTTON_CIRCLE | BUTTON_SQUARE | BUTTON_TRIANGLE | BUTTON_L1 | BUTTON_R1 | BUTTON_START | BUTTON_SELECT )

unsigned Actions_Roles( unsigned held )
{
    actionButtons_t now;
    unsigned        roles = held & ~ALL_ROLES;
    int             i;

    Actions_Now( now );
    for ( i = 0; i < PAGE_ACTIONS; i++ ) {
        roles |= held & ( Input_ButtonOf( now[i][0] ) | Input_ButtonOf( now[i][1] ) ) ? pageActions[i].button : 0;
    }
    for ( i = 0; i < 4; i++ ) {
        roles |= held & Input_ButtonOf( Actions_Number( pageOthers[i].symbol ) ) ? pageOthers[i].button : 0;
    }
    return roles;
}

// The other way round: all buttons that have one of these parts.
unsigned Actions_Buttons( unsigned roles )
{
    actionButtons_t now;
    unsigned        buttons = roles & ~ALL_ROLES;
    int             i;

    Actions_Now( now );
    for ( i = 0; i < PAGE_ACTIONS; i++ ) {
        buttons |= roles & pageActions[i].button ? Input_ButtonOf( now[i][0] ) | Input_ButtonOf( now[i][1] ) : 0;
    }
    for ( i = 0; i < 4; i++ ) {
        buttons |= roles & pageOthers[i].button ? Input_ButtonOf( Actions_Number( pageOthers[i].symbol ) ) : 0;
    }
    return buttons;
}

/* ===== Save states (state.h) ===== */

STATE_OUT( "settings", ownActions, actionButtons );
