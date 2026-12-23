// sys_pad.c -- the controllers and the mouse: the game's action bits of the frame, the buttons
// pressed and released, the reset buttons, the mouse cursor
// Starts at file offset 0x148E4 of WILDARMS.EXE; split from fld_layer.c (formerly 13CAC.c) in lane
// 135. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#include "common.h"
#include "main/main.h"

#include <libapi.h>

// .sdata
s32     resetHeld[2] = { 0, 0 };

// .sbss commons: defined here, so this unit reaches them through $gp
s32 padActions;
s32 padActionsCopy;

/* ===== The controllers and the mouse ===== */

/*
================
Sys_InitPads

Starts the controllers, through libetc or the BIOS by attractMode; the BIOS fills the two
buffers of padBlock, which the mouse is read from too
================
*/
void Sys_InitPads( void )
{
    if ( attractMode ) {
        PadInit( 0 );
    } else {
        InitPAD( (char *)padBlock.bufs[0], 0x22, (char *)padBlock.bufs[1], 0x22 );
        InitMouse( (char *)padBlock.bufs[0], (char *)padBlock.bufs[1] );
        StartPAD();
        ChangeClearPAD( 0 );
    }
}

/*
================
Sys_StopPads

Stops the controllers, through libetc or the BIOS by attractMode
================
*/
void Sys_StopPads( void )
{
    if ( attractMode ) {
        PadStop();
    } else {
        StopPAD();
    }
}

/*
================
Sys_InitMouse

Sets the mouse up (unless libetc reads the controllers): sensitivity 2, at 0x138, 0x18 in the
settings' screen; then clears the buttons, takes the held ones, hides the cursor and sets the
cursor's draw modes up
================
*/
void Sys_InitMouse( void )
{
    s32 i;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); one RECT, the type of the texture
    // window noTexWindow this function passes to SetDrawMode. R36: declared, unused
    RECT rect;

    if ( !attractMode ) {
        SenseMouse( 2, 2 );
        SetMouse( 1, 0x138, 0x18 );
        RangeMouse( 0, gameSettings.screenW, 12, gameSettings.screenH );
    }
    VSync( 0 );
    padHookHeld = 0;
    padHookResult = 0;
    padPressed = 0;
    padReleased = 0;
    padHeldLast = padHeld = PadRead( 1 );
    padBlock.flags = MOUSEF_OFF;
    padBlock.unk_18 = 0;
    for ( i = 0; i < 2; i++ ) {
        SetDrawMode( &mouseCursor[i].mode, 0, 0, GetTPage( 0, 1, 0x380, 0x100 ), &noTexWindow );
    }
    resetHeld[0] = 0;
}

/*
================
Sys_ReleasedButtons

The bits of b that are clear in a: the buttons released, with a held now and b last frame
================
*/
s32 Sys_ReleasedButtons( s32 a, s32 b )
{
    return ~a & b;
}

/*
================
Sys_PressedButtons

The buttons pressed in cur and not in prev; while RUNF_KEY_REPEAT is set, the repeatActions
entries held in both repeat: after 12 frames, then every frame (by the frame step). Entry 0 and
1 do not repeat while one of entries 4-11 shares their mask 1 or 2
================
*/
s32 Sys_PressedButtons( s32 cur, s32 prev )
{
    s32 pressed;
    s32 delay;
    s32 rate;
    s32 shared;
    s32 i;
    s32 j;
    s32 mask;

    pressed = ( prev ^ cur ) & cur;
    if ( !( runFlags & RUNF_KEY_REPEAT ) ) {
        return pressed;
    }
    delay = 12 / frameStep;
    rate = 1 / frameStep;
    for ( i = 0; i < 6; i++ ) {
        shared = 0;
        if ( repeatActions[i] == 0 ) {
            for ( j = 4; j < 12; j++ ) {
                if ( padActionMasks[j][0] == 1 || padActionMasks[j][1] == 1 ) {
                    shared = 1;
                    break;
                }
            }
        }
        if ( repeatActions[i] == 1 ) {
            for ( j = 4; j < 12; j++ ) {
                if ( padActionMasks[j][0] == 2 || padActionMasks[j][1] == 2 ) {
                    shared = 1;
                    break;
                }
            }
        }
        if ( shared ) {
            continue;
        }
        mask = padActionMasks[repeatActions[i]][0];
        if ( ( ( cur & mask ) || ( cur & padActionMasks[repeatActions[i]][1] ) )
             && !( pressed & mask ) && !( pressed & padActionMasks[repeatActions[i]][1] ) ) {
            if ( repeatCounts[i] >= delay ) {
                pressed |= mask;
                repeatCounts[i] = delay - rate;
            } else {
                repeatCounts[i]++;
            }
        } else {
            repeatCounts[i] = 0;
        }
    }
    return pressed;
}

/*
================
Sys_PadHook

0 for any buttons pressed (an empty hook; Sys_ReadPads keeps its result in padHookResult)
================
*/
s32 Sys_PadHook( u32 pressed )
{
    return 0;
}

/*
================
Sys_ReadPads

Reads the controllers once a frame: the memory card overlay's reader (Card_PollEvents) on its
screens MSCREEN_CARD_FILES and MSCREEN_CARD_SAVE, else PadRead, or the two ports' buffers (a pad, or
a mouse whose buttons count as the padActionMasks actions 18, 19); then the pressed and held buttons
(Sys_PressedButtons, Sys_ReleasedButtons), and the game's action bits padActions by the masks of
padActionMasks. Holding the reset buttons sets padActions to -1
================
*/
// R36: no return; falls off the end as retail does, with padActions in $v0 from the last store
// (implicit int): main tests the value for -1, the reset
s32 Sys_ReadPads( void )
{
    s32 done;
    s32 i;

    // RULE-EXCEPTION: R30, retail keeps the game mode in the port index's register (a mode local
    // of its own moves 21 words)
    i = screenStack[screenDepth];
    padActions = 0;
    if ( ( runFlags & RUNF_SCREEN ) && ( i == 1 || i == 9 ) ) {
        done = Card_PollEvents();
    } else {
        done = 0;
    }
    if ( done == 0 ) {
        if ( attractMode != 0 ) {
            padHeld = PadRead( 1 );
        } else {
            padHeld = 0;
            for ( i = 0; i < 2; i++ ) {
                if ( padBlock.bufs[i][0] != 0 ) {
                    continue;
                }
                if ( padBlock.bufs[i][1] == 0x41 ) {
                    padHeld |= ~( padBlock.bufs[i][2] << 8 | 0xFFFF0000
                                  | padBlock.bufs[i][3] );
                }
                if ( padBlock.bufs[i][1] == 0x12 ) {
                    if ( PAD_IN( padBlock.mouse.buttons, 16 ) ) {
                        padHeld |= padActionMasks[18][0];
                    }
                    if ( PAD_IN( padBlock.mouse.buttons, 17 ) ) {
                        padHeld |= padActionMasks[19][0];
                    }
                }
            }
        }
    }
    padPressed = Sys_PressedButtons( padHeld, padHeldLast );
    padReleased = Sys_ReleasedButtons( padHeld, padHeldLast );
    padHeldLast = padHeld;
    padHookResult = Sys_PadHook( padPressed );
    if ( padHookResult != 0 ) {
        padHookHeld = padHookResult;
    }
    padHookHeld &= padHeld;
    if ( ( autoBattleFlags & 4 ) && padPressed != 0 ) {
        autoBattleFlags &= ~6;
    }
    if ( PAD_IN( padPressed, 12 ) ) {
        padActions |= 0x4000;
    }
    if ( PAD_IN( padPressed, 14 ) ) {
        padActions |= 0x8000;
    }
    if ( PAD_IN( padPressed, 15 ) ) {
        padActions |= 0x10000;
    }
    if ( PAD_IN( padPressed, 13 ) ) {
        padActions |= 0x20000;
    }
    if ( PAD_IN( padPressed, 4 ) ) {
        padActions |= 0x40000;
    }
    if ( PAD_IN( padPressed, 6 ) ) {
        padActions |= 0x80000;
    }
    if ( PAD_IN( padPressed, 7 ) ) {
        padActions |= 0x100000;
    }
    if ( PAD_IN( padPressed, 5 ) ) {
        padActions |= 0x200000;
    }
    if ( PAD_IN( padPressed, 3 ) ) {
        padActions |= 0x1000000;
    }
    if ( PAD_IN( padPressed, 1 ) ) {
        padActions |= 0x2000000;
    }
    if ( PAD_IN( padPressed, 2 ) ) {
        padActions |= 0x400000;
    }
    if ( PAD_IN( padPressed, 0 ) ) {
        padActions |= 0x800000;
    }
    if ( PAD_IN( padPressed, 8 ) ) {
        padActions |= 0x4000000;
    }
    if ( PAD_IN( padPressed, 11 ) ) {
        padActions |= 0x8000000;
    }
    if ( PAD_IN( padHeld, 12 ) ) {
        padActions |= 0x1;
    }
    if ( PAD_IN( padHeld, 14 ) ) {
        padActions |= 0x2;
    }
    if ( PAD_IN( padHeld, 15 ) ) {
        padActions |= 0x4;
    }
    if ( PAD_IN( padHeld, 13 ) ) {
        padActions |= 0x8;
    }
    if ( PAD_IN( padHeld, 4 ) ) {
        padActions |= 0x10;
    }
    if ( PAD_IN( padHeld, 6 ) ) {
        padActions |= 0x20;
    }
    if ( PAD_IN( padHeld, 7 ) ) {
        padActions |= 0x40;
    }
    if ( PAD_IN( padHeld, 5 ) ) {
        padActions |= 0x80;
    }
    if ( PAD_IN( padHeld, 3 ) ) {
        padActions |= 0x400;
    }
    if ( PAD_IN( padHeld, 1 ) ) {
        padActions |= 0x800;
    }
    if ( PAD_IN( padHeld, 2 ) ) {
        padActions |= 0x100;
    }
    if ( PAD_IN( padHeld, 0 ) ) {
        padActions |= 0x200;
    }
    if ( PAD_IN( padHeld, 8 ) ) {
        padActions |= 0x1000;
    }
    if ( PAD_IN( padHeld, 11 ) ) {
        padActions |= 0x2000;
    }
    if ( PAD_IN( padPressed, 9 ) ) {
        padActions |= 0x20000000;
    }
    if ( PAD_IN( padHeld, 9 ) ) {
        padActions |= 0x10000000;
    }
    if ( demoMode & DEMOF_DISC ) {
        if ( ( padHeld & 0x900 ) == 0x900 ) {
            i = screenStack[screenDepth];
            if ( i != 1 && i != 9 ) {
                padActions = -1;
            }
        }
    } else {
        if ( !( padPressed & 0x800 ) && ( padHeld & 0x90F ) == 0x90F ) {
            resetHeld[0]++;
        } else {
            resetHeld[0] = 0;
        }
        if ( resetHeld[0] >= 30 ) {
            i = screenStack[screenDepth];
            if ( i == 1 || i == 9 ) {
                resetHeld[0] = 0;
            } else {
                padActions = -1;
            }
        }
    }
    padActionsCopy = padActions;
#ifdef PORT
    // PORT: retail falls off the end with padActions in $v0, and main reads that
    return padActions;
#endif
}

/*
================
Sys_GetPadActions

The action bits of the frame, padActions (-1: reset)
================
*/
s32 Sys_GetPadActions( void )
{
    return padActions;
}

/*
================
Sys_GetPadActionsCopy

padActionsCopy, the copy of padActions Sys_ReadPads keeps
================
*/
s32 Sys_GetPadActionsCopy( void )
{
    return padActionsCopy;
}

/*
================
Gfx_AddMouseCursor

Adds the mouse cursor of frame buffer i to ot, while a mouse is read or placed
(MOUSEF_READ, MOUSEF_PLACE) and MOUSEF_OFF is clear, outside a script unless RUNF_SCREEN or
RUNF_BATTLE is set
================
*/
void Gfx_AddMouseCursor( u_long *ot, s32 i )
{
    mouseCursor_t   *cur;

    cur = &mouseCursor[i];
    if ( !( padBlock.flags & ( MOUSEF_READ | MOUSEF_PLACE ) ) || ( padBlock.flags & MOUSEF_OFF ) ) {
        return;
    }
    if ( runFlags & RUNF_SCRIPT ) {
        if ( !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) ) {
            return;
        }
    }
    SetSprt( &cur->sprt );
    SetSemiTrans( &cur->sprt, 0 );
    SetShadeTex( &cur->sprt, 1 );
    cur->sprt.clut = GetClut( 0x3D0, 0x101 );
    // the low half of the mouse position: retail adds 0xFFFB, not -5
    setXY0( &cur->sprt, (u16)padBlock.mouse.x - 5 + gameSettings.screenX,
            padBlock.mouse.y + gameSettings.screenY );
    setWH( &cur->sprt, 16, 16 );
    setUV0( &cur->sprt, 0x28, 0x18 );
    AddPrim( ot, &cur->sprt );
    AddPrim( ot, &cur->mode );
    AddPrim( ot, &cur->unk_19C );
}
