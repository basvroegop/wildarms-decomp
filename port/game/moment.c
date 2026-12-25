// moment.c -- what a save state (port/sys/state.c) has to know of the game: whether this is a moment to keep, a few places in its
// memory, and what a player wants to read beside a state
#include "common.h"
#include "main/main.h"
#include "../include/moment.h"
#include "../include/mapview.h"

// The screens of UT0.OVR use the memory cards, and the cards are not in a state: what such a screen knows of them would be old.
static int IsAtCards( void )
{
    s32 i;

    if ( !( runFlags & RUNF_SCREEN ) ) {
        return 0;
    }
    for ( i = 1; i <= screenDepth; i++ ) {
        switch ( screenStack[i] ) {
        case MSCREEN_CARD_FILES:
        case MSCREEN_ICON_EDITOR:
        case MSCREEN_WINDOW_EDITOR:
        case MSCREEN_CARD_SAVE:
            return 1;
        }
    }
    return 0;
}

const char *Moment_Objection( void )
{
    return startState != 0 ? "no game has begun" : IsAtCards() ? "a memory card is in use" : NULL;
}

void Moment_Places( momentPlaces_t *to )
{
    to->buffer = (unsigned)&displayState.buffer;
    to->vsyncMode = (unsigned)&vsyncMode;
    to->jump = (unsigned)mainJmpBuf;
    to->jumpSize = sizeof( jmp_buf );
    to->roots[0] = (unsigned)( rootOts[0] + 9 );
    to->roots[1] = (unsigned)( rootOts[1] + 9 );
}

int Moment_MessageRoom( void )
{
    if ( !( runFlags & RUNF_BATTLE ) ) {
        return ROOM_ON_FIELD;
    }
    return btlLoadState == -1 && btlCtx->state == BTL_STATE_INPUT ? ROOM_NONE : ROOM_IN_BATTLE;
}

void Moment_Read( moment_t *to )
{
    s32 i;

    strncpy( to->place, MapView_PlaceName( gameState.map ), sizeof( to->place ) - 1 );
    to->seconds = gameState.playTime / 60;
    to->gella = gameState.gella;
    to->inBattle = ( runFlags & RUNF_BATTLE ) != 0;
    for ( i = 0; i < 3; i++ ) {
        to->levels[i] = i < partySize ? gameState.chars[gameState.party.ids[i]].level + 1 : 0;
    }
}

// Where something of the game is in a copy of the console's memory.
#define IN( memory, of )    ( (const __typeof__( of ) *)( ( memory ) + ( (unsigned)&( of ) - 0x80000000 ) ) )

void Moment_ReadParty( const unsigned char *memory, momentMember_t to[3] )
{
    const gameState_t   *state = IN( memory, gameState );
    s32                 size = *IN( memory, partySize ), i, j, id;

    memset( to, 0, 3 * sizeof( *to ) );
    for ( i = 0; i < 3 && i < size; i++ ) {
        id = state->party.ids[i];
        if ( id < 0 || id > CHAR_CECILIA ) {
            continue;
        }
        to[i].look = id == CHAR_CECILIA && IN( memory, scriptBlock )->vars[19].n == 0 ? 3 : id;         // as Game_GetCharLook
        to[i].level = state->chars[id].level + 1;
        for ( j = 0; j < sizeof( to[i].name ) - 1; j++ ) {
            char c = ( *IN( memory, charNames[id] ) )[j];

            if ( c < ' ' ) {
                break;
            }
            to[i].name[j] = c;
        }
    }
}
