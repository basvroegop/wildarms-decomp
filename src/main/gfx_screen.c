// gfx_screen.c -- the screen: the draw and display environments, the cull bounds, the GTE screen
// offset
// Starts at file offset 0x11D28 of WILDARMS.EXE, formerly 11D28.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

u8              D_800D2EFC;         /* .sbss common: this unit reaches it through $gp */

/* ===== Setting up the screen ===== */

/*
================
Gfx_SetClearColour

Sets the colour PutDrawEnv clears the screen to, in the draw environments of both frame buffers
================
*/
void Gfx_SetClearColour( u8 r, u8 g, u8 b )
{
    frameEnvs[0].draw.r0 = frameEnvs[1].draw.r0 = r;
    frameEnvs[0].draw.g0 = frameEnvs[1].draw.g0 = g;
    frameEnvs[0].draw.b0 = frameEnvs[1].draw.b0 = b;
}

/*
================
func_80022980

Sets D_800D2EFC, which nothing reads; the option page "Screen" (menu_optionpage) passes 1
================
*/
void func_80022980( s32 arg0 )
{
    D_800D2EFC = arg0;
}

/*
================
Gfx_InitScreen

Sets up the settings' defaults, the environments of both frame buffers (each is shown while the
other is drawn), the frame counters and the display mask, and clears both buffers
================
*/
void Gfx_InitScreen( void )
{
    RECT    rect;

    gameSettings.saverMinutes = 5;
    gameSettings.screenW = SCREEN_W;
    gameSettings.screenH = SCREEN_H;
    viewMotion.offsets = shakeOffsets;
    gameSettings.soundMode = SOUND_STEREO;
    gameSettings.battleView = MVS_MOTION;
    gameSettings.screenSaver = 0;
    gameSettings.saverSeconds = 0;
    gameSettings.cursorMemory = 0;
    gameSettings.cmdCursorFixed = 0;
    gameSettings.screenX = 0;
    gameSettings.screenY = 0;
    SetDefDrawEnv( &frameEnvs[0].draw, 0, 0, SCREEN_W, SCREEN_H );
    SetDefDrawEnv( &frameEnvs[1].draw, 0, gameSettings.screenH, gameSettings.screenW,
                   gameSettings.screenH );
    SetDefDispEnv( &frameEnvs[0].disp, 0, gameSettings.screenH, gameSettings.screenW,
                   gameSettings.screenH );
    SetDefDispEnv( &frameEnvs[1].disp, 0, 0, gameSettings.screenW, gameSettings.screenH );
    frameEnvs[0].draw.isbg = frameEnvs[1].draw.isbg = 1;
    frameEnvs[0].draw.dtd = frameEnvs[1].draw.dtd = 0;
    frameEnvs[0].disp.screen.y = frameEnvs[1].disp.screen.y = 0;
    frameEnvs[0].disp.screen.x = frameEnvs[1].disp.screen.x = 0;
    frameEnvs[0].disp.screen.w = frameEnvs[1].disp.screen.w = 256;
    frameEnvs[0].disp.screen.h = frameEnvs[1].disp.screen.h = gameSettings.screenH;
    Gfx_SetClearColour( 0, 0, 0 );
    vsyncMode = 0;
    frameStep = 0;
    frameTimer.vsyncs = frameTimer.frameVsyncs = 0;
    displayState.mask = 1;
    nextOtMask = 15;
    displayState.shownMask = 0;
    displayState.buffer = 0;
    setRECT( &rect, 0, 0, 1024, gameSettings.screenH * 2 );
    ClearImage( &rect, 0, 0, 0 );
    DrawSync( 0 );
}

/* ===== The cull bounds and the screen offset ===== */

/*
================
Fld_SetCullBounds

Sets the bounds around the screen centre: the screen's, and those of the two records
fldWindows[0] and [1]. Each sum is written with the constant next to left / top: GCC 2.7
folds ( P - K ) + Q into P + ( Q - K ), which gives retail's left + ( x - 32 )
================
*/
void Fld_SetCullBounds( void )
{
    s16     w;
    s16     h;
    s32     left;
    s32     top;

    w = viewW;
    h = viewH;
    left = -w / 2;
    top = -h / 2;
    cullLeft = left - 32;
    cullTop = top - 32;
    cullRight = w / 2 + 32;
    cullBottom = h / 2 + 64;
    cullWin0Left = left - 32 + fldWindows[0].x;
    cullWin0Top = top - 32 + fldWindows[0].y;
    cullWin0Right = left + 32 + fldWindows[0].x + fldWindows[0].w * 16;
    cullWin0Bottom = top + 64 + fldWindows[0].y + fldWindows[0].h * 16;
    cullWin1Left = left - 32 + fldWindows[1].x;
    cullWin1Top = top - 32 + fldWindows[1].y;
    cullWin1Right = left + 32 + fldWindows[1].x + fldWindows[1].w * 16;
    cullWin1Bottom = top + 64 + fldWindows[1].y + fldWindows[1].h * 16;
}

/*
================
Gfx_SetScreenOffset

Sets the GTE screen offset to the screen's centre moved by the settings' offset, and the projection
distance. On the field the screen's shake (viewMotion) moves it too; a battle and screen 13 have
their own distance and are not shaken
================
*/
void Gfx_SetScreenOffset( void )
{
    s32     x;
    s32     y;
    s32     h;

    if ( ( runFlags & RUNF_BATTLE )
         || ( ( runFlags & RUNF_SCREEN ) && screenStack[screenDepth] == 13 ) ) {
        SetGeomOffset( gameSettings.screenX + SCREEN_CENTRE_X,
                       gameSettings.screenY + SCREEN_CENTRE_Y );
        h = 512;
    } else {
        x = shakeOffsets[viewMotion.shakeX.half.step] + SCREEN_CENTRE_X;
        y = shakeOffsets[viewMotion.shakeY.half.step] + SCREEN_CENTRE_Y;
        SetGeomOffset( gameSettings.screenX + x, gameSettings.screenY + y );
        h = projDist;
    }
    SetGeomScreen( h );
}

/* ===== The environments of a frame ===== */

#ifdef NON_MATCHING
// NON_MATCHING: EU exact under cdk (make why: US-only residue), US 31 words: sched1 order only.
// - bottom before top: its HImode truncation loads screenH with lhu, shared with the multiply
//   (retail and EU); top first gives lh and a phantom 8-byte slot (the old 0x20 frame)
// - the sign test as & 0x80000000: 2.7.2 gives retail's srl 15/beq, cdk EU's sll 16/bgez; < 0
//   gives sll/bgez in both, ( u16 )x >= 0x8000 and >> 15 cost EU words
// - left (lane 95): retail loads screenH, screenW, screenX before the multiply and the prologue,
//   and computes w and bottom before the screenY load and the x store; ours loads screenX and
//   stores x right after the multiply. Same with: the 164 statement orders that keep x the first
//   store (the 33 EU-exact ones all at 31), declaration order, setRECT, a RECT * local, a local
//   for screenH, the y local dropped. Permuter (default, control, decl, temps, types, 10 min
//   each): only noise states (casts, dead branches)
/*
================
Gfx_UpdateDrawArea

Sets the draw area drawAreas[0] to the settings' screen in frame buffer frame (below its 8-line
top border), clipped to the frame buffer, then the GTE screen offset
================
*/
void Gfx_UpdateDrawArea( s32 frame )
{
    s16 top;
    s16 bottom;
    s16 y;

    bottom = gameSettings.screenH - 8;
    top = gameSettings.screenH * frame + 8;
    y = gameSettings.screenY + top;
    drawAreas[0].x = gameSettings.screenX;
    drawAreas[0].w = gameSettings.screenW - gameSettings.screenX;
    drawAreas[0].h = bottom - gameSettings.screenY;
    drawAreas[0].y = y;
    if ( gameSettings.screenX & 0x80000000 ) {
        drawAreas[0].x = 0;
        drawAreas[0].w = gameSettings.screenW + gameSettings.screenX;
    }
    if ( y < top ) {
        drawAreas[0].y = top;
        drawAreas[0].h = bottom - ( top - y );
    }
    Gfx_SetScreenOffset();
}
#else
INCLUDE_ASM("asm/main/nonmatchings/gfx_screen", Gfx_UpdateDrawArea);
#endif

/*
================
Gfx_PutEnvs

Puts the display and draw environments of frame buffer frame. While RUNF_WIPE is set (the wipe into
a battle) buffer 0 is drawn over without a clear and shown as well. Applies the display mask when it
has changed. ot is not read
================
*/
void Gfx_PutEnvs( u_long *ot, s32 frame )
{
    if ( runFlags & RUNF_WIPE ) {
        frameEnvs[0].draw.isbg = 0;
        frameEnvs[1].draw.isbg = 0;
        PutDispEnv( &frameEnvs[1].disp );
        PutDrawEnv( &frameEnvs[0].draw );
    } else {
        frameEnvs[0].draw.dtd = frameEnvs[1].draw.dtd = ( runFlags & RUNF_BATTLE ) != 0;
        frameEnvs[0].draw.isbg = frameEnvs[1].draw.isbg = !( runFlags & RUNF_DEBUG_VIEW );
        PutDispEnv( &frameEnvs[frame].disp );
        PutDrawEnv( &frameEnvs[frame].draw );
    }
    if ( displayState.mask != displayState.shownMask ) {
        displayState.shownMask = displayState.mask;
        SetDispMask( displayState.mask );
    }
}
