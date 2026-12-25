// quickwipe.c -- the way into a battle as a short fade, instead of the picture that breaks up (option "Battle transition")
//
// The game starts its wipe (Btl_StartWipe, src/main/fld_encounter.c), calls Btl_DrawWipe in every frame, and enters the battle
// when the wipe has gone dark, 48 frames later. With the option these calls come here (port/sys/before.S). The game's own wipe
// runs to its end in one go, without being seen. So nothing of the game has to know: the wipe is over as it always is, the
// random numbers it takes have been taken, and the battle that begins is the one that would have begun without the option.
// Both kinds of wipe, the tiles and the whirl of special battles, become the same fade.
//
// What follows in the original is the scene at the start of a battle: the camera sweeps in, the party walks to its places, the monsters
// grow (BTL_STATE_START to BTL_STATE_MONSTERS_APPEAR, src/main/btl_state.c). With the option it runs unseen, as fast as it
// can (port/sys/rush.c), while the last picture of the field stays on the screen. That one then fades over into the battle, where
// everybody is in their place.
//
// Not in the battles that a script of the map has begun: in those somebody may speak or walk first, so the scene is shown, and it
// comes out of the dark by itself. There the picture the wipe takes apart is drawn whole, a step darker every frame.
#include "common.h"
#include "main/main.h"
#include "../include/quickwipe.h"
#include "state.h"

#define FRAMES          8               // of the fade to black; the last one is black
#define SCREEN_LIST     3               // the entry of the list the wipe goes into
#define PICTURE_W       320
#define PICTURE_H       240

extern void __real_Btl_DrawWipe( u_long *ot, s32 buf );
extern void Rush_Begin( void );         // port/sys/rush.c

// A texture page holds 256 x 256 dots, so the picture, which lies from row SCREEN_H on, comes in four parts.
#define UPPER           ( 256 - SCREEN_H )
static const RECT parts[4] = {
    { 0, 0, 256, UPPER }, { 256, 0, PICTURE_W - 256, UPPER },
    { 0, UPPER, 256, PICTURE_H - UPPER }, { 256, UPPER, PICTURE_W - 256, PICTURE_H - UPPER }
};

static s32      frame;                  // of the fade, 0: there is none
static SPRT     sprites[4];
static DR_MODE  modes[4];
static TILE     black;
static DR_AREA  area;

static void DrawPicture( u_long *ot, s32 light )
{
    s32 i;

    for ( i = 0; i < 4; i++ ) {
        const RECT  *part = &parts[i];
        SPRT        *p = &sprites[i];
        s32         row = part->y + SCREEN_H;

        SetSprt( p );
        setRGB0( p, light, light, light );
        setXY0( p, part->x, part->y );
        setWH( p, part->w, part->h );
        setUV0( p, 0, row & 0xFF );
        addPrim( ot, p );
        SetDrawMode( &modes[i], 0, 0, GetTPage( 2, 0, part->x, row & 0x100 ), &noTexWindow );
        addPrim( ot, &modes[i] );
    }
}

s32 QuickWipe_StandsReady( void )
{
    return !( runFlags & RUNF_BATTLE ) || ( btlLoadState == -1 && btlCtx->state >= BTL_STATE_ENCOUNTER );
}

s32 QuickWipe_IsFading( void )
{
    return frame > 0 && frame < FRAMES;
}

// In place of Btl_DrawWipe, with its arguments. While the wipe runs the game shows the upper of its two pictures and draws into
// it; it has the lower one as the picture to take apart.
void QuickWipe_Draw( u_long *ot, s32 buf )
{
    RECT    whole;
    u_long  unseen[SCREEN_LIST + 1] = { 0 };     // the game keeps what the list pointed to, so it must not be chance

    if ( btlLoadState == -1 ) {         // the battle is there: it clears both pictures
        frame = 0;
        __real_Btl_DrawWipe( ot, buf );
        return;
    }
    if ( frame == 0 && !( runFlags & RUNF_SCRIPT ) ) {
        Rush_Begin();                   // the screen keeps the picture it shows
        frame = FRAMES - 2;             // an even number of frames sooner: the battle then uses the same of the two pictures in turn
    }
    setRECT( &whole, 0, 0, PICTURE_W, PICTURE_H );
    if ( frame == 0 && buf == 1 ) {     // the last picture of the field is the upper one. The wipe takes the one before it
        RECT picture = { 0, 0, PICTURE_W, SCREEN_H };

        MoveImage( &picture, 0, SCREEN_H );
    }
    if ( frame <= FRAMES ) {
        frame++;
    }
    ot += SCREEN_LIST;                  // what is added last is drawn first
    if ( frame < FRAMES ) {
        DrawPicture( ot, 128 - 128 * frame / FRAMES );
    } else if ( frame == FRAMES ) {
        while ( Btl_IsWipeRunning() ) {
            buf ^= 1;                   // as from frame to frame, beginning with what it was in the first one
            __real_Btl_DrawWipe( unseen, buf );
        }
    } else {                            // the battle is being entered: the wipe still draws, in the dark
        __real_Btl_DrawWipe( unseen, buf );
    }
    SetTile( &black );                  // black dots of the picture are holes in it
    setRGB0( &black, 0, 0, 0 );
    setXY0( &black, 0, 0 );
    setWH( &black, PICTURE_W, PICTURE_H );
    addPrim( ot, &black );
    SetDrawArea( &area, &whole );       // the game's is the other picture's in every second frame
    addPrim( ot, &area );
}

/* ===== Save states (state.h) ===== */

STATE_PART( 1, frame );
STATE_OUT( "primitives: made for each picture", sprites, modes, black, area );
