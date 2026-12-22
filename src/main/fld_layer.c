// fld_layer.c -- the field's frame around the layers: resuming the field after a menu or a battle,
// running OPENING.EXE, the resources and their buffers, the controllers and the mouse, the GTE
// view, the layers (rectangles, set-up, drawing the tiles, the grid and the windows), the view's
// motion, the quad lists of the animations and their drawing, the fades, the draw areas and the
// place name (invented names, R7; boundary evidence in reports/units.md)
// Starts at file offset 0x13CAC of WILDARMS.EXE, formerly 13CAC.c; the file name is invented (R7).

#define WON_MAP_AS_MEMBER    /* decision R: see btl_state.h */
#define SCRIPT_BLOCK_AS_EXT       /* decision R: see game_state.h */
#include "common.h"
#include "main/main.h"

#include <libapi.h>
#include <abs.h>
#include <memory.h>
#include <inline_c.h>

// BUG: this unit was compiled against a larger scriptBlock that holds wonMap at +0x190
// (decision R): Fld_Resume forms the word's address once in a register for the test and the
// store, which GCC 2.7 does only for a member of an object that is not small data
extern scriptBlockExt_t scriptBlock;     // RULE-EXCEPTION: R2, decision R

// .sdata
// a named array, not a literal: Menu_EnterOverlayScreen's directory name "UT0" is the
// first .sdata object; as a literal of the function it would follow the definitions below
char    ut0FileName[] = "UT0";
void    **syBuffer = (void **)0x80164000;
u8      *vabBodyBuffer = (u8 *)0x8016F000;
void    **pcBuffer = (void **)0x8013F000;
u8      *newGameBuffer = (u8 *)0x80144E00;
u8      *vabHeadBuffer = (u8 *)0x80145000;
u8      *seqBuffer = (u8 *)0x8014BC00;
u8      *mapDataBuffer = (u8 *)0x8014F000;
void    **mapImagesBuffer = (void **)0x80164000;
u8      *mapSoundsBuffer = (u8 *)0x801A8000;
u8      *mapCellsBuffer = (u8 *)0x801A7FFC;
void    **chBuffer = (void **)0x801C8000;
u8      *utBuffer = (u8 *)0x801A8000;
s32     resetHeld[2] = { 0, 0 };

// .sbss
static u8  ropePending[2];  // per quad list, its ropeLines line is pending (Fld_RunAnim,
                            // Fld_AddQuadLists)
static s32 ropeDepth[2];    // its depth

// .sbss commons: defined here, so this unit reaches them through $gp
s16 scrollBounds[4];
s16 currentRect;
void *lastResource;
s32 mapImagesEnd;
s32 lastMapResource;
s32 lastMapResourceEntry;
s32 padActions;
s32 padActionsCopy;
u8  fldLayerCount;
u8  bgB;
u8  layerTileSize;
u8  bgG;
u8  bgR;
u8  placeNameRise;
s16 partySize;
RECT grappleRope;

/* ===== Resuming the field, another program and the resources ===== */

/*
================
Fld_ReloadMap

With reloadMap set: unpacks resource -7 (Sys_LzExpand), sets up the layers again
(Fld_LoadLayers) and, when there is one, the currentArea entry (Fld_SaveAreaTiles,
Fld_CopyAreaTiles); then Fld_StartMapScript( 0 )
================
*/
void Fld_ReloadMap( void )
{
    void    *src;
    s32     n;

    if ( reloadMap ) {
        src = Sys_GetDevBuffer( -7 );
        Sys_LzExpand( src, Sys_GetResource( -7 ), 0 );
        Fld_LoadLayers();
        n = Fld_GetArea();
        if ( n >= 0 ) {
            Fld_SaveAreaTiles( n );
            Fld_CopyAreaTiles( n );
        }
        Fld_StartMapScript( 0 );
    }
}

/*
================
Sys_LoadUtBin

On RUNF_SCREEN: loads resource -3 again, from the CD (UT0.BIN, UT1.BIN or UT2.BIN, 0x7000
bytes for which 0, else 0x2000) or by copying it from resource -3, -13 or -14
================
*/
void Sys_LoadUtBin( s32 flag, s32 which )
{
    if ( flag == RUNF_SCREEN ) {
        if ( sysFlags & SYSF_FILES ) {
            do {
                do {
                    Cd_Seek( &sysFileIds[which + SYS_UT0] );
                } while ( Cd_Wait( 0 ) < 0 );
                Cd_Read( &sysFileIds[which + SYS_UT0], Sys_GetResource( -3 ),
                               which ? 0x2000 : 0x7000 );
            } while ( Cd_Wait( 1 ) < 0 );
            return;
        }
        switch ( which ) {
        case 0:
            memcpy( Sys_GetResource( -3 ), Sys_GetDevBuffer( -3 ), 0x7000 );
            break;
        case 1:
            memcpy( Sys_GetResource( -3 ), Sys_GetDevBuffer( -13 ), 0x2000 );
            break;
        case 2:
            memcpy( Sys_GetResource( -3 ), Sys_GetDevBuffer( -14 ), 0x2000 );
            break;
        }
    }
}

/*
================
Fld_Resume

On RUNF_BATTLE: sets up the field again after a menu or a battle. The mouse goes back to its
place and the VSync mode to 0; with RUNF_DEFEATED only the layers come back. Otherwise
the map is read again (Fld_SeekMap/Fld_ReadMap after a battle, Fld_SeekMapImages/Fld_ReadMapImages
else, each until both reads succeed), the field is restarted and every party member with no
frames left gets 1. On RUNF_SCREEN: only Fld_ReloadMap
================
*/
void Fld_Resume( s32 flag )
{
    // a RECT as in Sys_LoadPcImages and Fld_ClearLeaderImage, which this function calls to restore
    // the field
    RECT    rect;   // R36: declared, unused; EU (cdk) keeps the same 8 bytes (make eucheck: source)
    // RULE-EXCEPTION: R30: the result of the CD polls and the party index; retail keeps both in
    // $a1, and with a local of its own the poll result goes to $v0
    s32     i;

    switch ( flag ) {
    case RUNF_BATTLE:
        padBlock.flags |= MOUSEF_OFF;
        SetMouse( 1, 312, 24 );
        vsyncMode = 0;
        if ( runFlags & RUNF_DEFEATED ) {
            scriptBlock.wonMap = 0;
            Sys_LoadPcImages();
            Fld_ClearLeaderImage();
            Game_Restart();
            return;
        }
        if ( scriptBlock.wonMap != 0 ) {
            scriptBlock.wonMap = 0;
            do {
                Fld_SeekMap();
                while ( ( i = Cd_Poll() ) > 0 ) {
                }
                if ( i != 0 ) {
                    continue;
                }
                Fld_ReadMap();
                while ( ( i = Cd_SectorsLeft() ) > 0 ) {
                }
            } while ( i != 0 );
            Snd_PlayMusic( 0x18000 );
            Fld_MoveMap();
            Fld_LoadMapData();
            Snd_CloseMapVabs();
            Fld_LoadMapImages( 0 );
            Fld_ResetMapProgram();
        } else {
            do {
                Fld_SeekMapImages();
                while ( ( i = Cd_Poll() ) > 0 ) {
                }
                if ( i != 0 ) {
                    continue;
                }
                Fld_ReadMapImages();
                while ( ( i = Cd_SectorsLeft() ) > 0 ) {
                }
            } while ( i != 0 );
            Snd_PlayMusic( 0x4000 );
            Snd_PlayMusic( 0x18000 );
            Fld_LoadMapImages( 1 );
        }
        Sys_LoadPcImages();
        Fld_RequestReload();
        Fld_ReloadMap();
        Snd_PlayMusic( 0x20000 );
        Snd_ClearReverb();
        Sys_LoadChBin();
        Fld_ResetLeaderImage();
        Fld_PickLeaderAnim( &gameState, 0, 0 );
        Fld_InitLayerPrims();
        if ( fldLayers[1].flags & LAYERF_WINDOWS ) {
            Fld_RedrawWindows( &fldLayers[1] );
        }
        Snd_PlayMusic( fldMusic );
        for ( i = 0; i < partySize; i++ ) {
            if ( gameState.chars[gameState.party.ids[i]].hp <= 0 ) {
                gameState.chars[gameState.party.ids[i]].hp = 1;
            }
        }
        Fld_ReadTileAhead( &gameState, 0, 1 );
        Fld_ResetSteps();
        Fld_ShuffleDirPads();
        scriptResult = 1;
        break;
    case RUNF_SCREEN:
        Fld_ReloadMap();
        break;
    }
}

/*
================
Sys_SeekStream

Seeks to the stream file (streamFileIds) when files are read by id; no caller is known
================
*/
void Sys_SeekStream( void )
{
    if ( sysFlags & SYSF_FILES ) {
        Cd_Seek( streamFileIds );
    }
}

INCLUDE_ASM("asm/main/nonmatchings/fld_layer", Sys_ExecOpening);
#ifdef NON_MATCHING
// NON_MATCHING: everything but the frame. Retail has 0xA8 bytes of locals (0xC0 frame), this
// source 0x40 (the EXEC): 97..104 bytes of stack that nothing reads or writes, like the other
// unused stack areas (AGENTS.md, "Uitgestelde besluiten"); make eucheck: source, but no array of
// one type of the function (struct EXEC, 0x3C) fills it, so decision Q does not apply. The copy
// is memcpy's: retail tests the destination's alignment at run time, which a struct assignment
// does not.
/*
================
Sys_ExecOpening

Shuts the game down and runs another executable from the file exeFileIds for good: its header
(0x800 bytes) to 0x801F8000, then the body to 0x80140000, OPENING.EXE's address; each read is
retried until it succeeds. Never returns
================
*/
void Sys_ExecOpening( void )
{
    struct EXEC exec;

    Sys_ClearVram();
    VSync( 0 );
    Snd_PlayMusic( 0x20000 );
    Snd_CloseVabs();
    Sys_ClearVSyncCallback();
    StopRCnt( RCntCNT1 );
    ResetGraph( 3 );
    for ( ;; ) {
        Cd_Seek( exeFileIds );
        if ( Cd_Wait( 0 ) < 0 ) {
            continue;
        }
        Cd_Read( exeFileIds, (u_long *)0x801F8000, 0x800 );
        if ( Cd_Wait( 1 ) < 0 ) {
            continue;
        }
        memcpy( &exec, &( (struct XF_HDR *)0x801F8000 )->exec, sizeof( exec ) );
        do {
            do {
                Cd_SeekAt( exeFileIds, 0x800 );
            } while ( Cd_Wait( 0 ) < 0 );
            Cd_Read( exeFileIds, (u_long *)0x80140000, 0x38800 );
        } while ( Cd_Wait( 1 ) < 0 );
        Sys_Quit( 0, attractMode );
        EnterCriticalSection();
        Exec( &exec, 0, NULL );
        ExitCriticalSection();
        Sys_Init( 0, attractMode );
    }
}
#endif

/*
================
Menu_EnterOverlayScreen

Loads 0x10800 bytes to ut0Buffer (UT0.OVR from the CD, or the PCsim file
fileExts[0] in directory "UT0"), then runs Menu_EnterScreen on them
================
*/
void Menu_EnterOverlayScreen( s32 arg0, s32 arg1, s32 arg2 )
{
    if ( sysFlags & SYSF_FILES ) {
        do {
            do {
                Cd_Seek( &sysFileIds[SYS_UT0_OVR] );
            } while ( Cd_Wait( 0 ) < 0 );
            Cd_Read( &sysFileIds[SYS_UT0_OVR], ut0Buffer, 0x10800 );
        } while ( Cd_Wait( 1 ) < 0 );
    } else {
        Cd_ReadHost( ut0FileName, fileExts[0], ut0Buffer, 0x10800 );
    }
    Menu_EnterScreen( arg0, arg1, arg2 );
}

/*
================
Sys_GetResource

Returns the buffer of resource id: the fixed buffers for -16..-1, and the entries of the
loaded tables for 0..899 (100..199 from chBuffer, 200..299 and 500..599 from mapImagesBuffer,
300..303 through fldMap.images->anims, 400..499 from its entry mapImagesEnd on, 600..899
from pcBuffer); NULL for anything else
================
*/
void *Sys_GetResource( s32 id )
{
    s32 n;

    switch ( id ) {
    case -1:
        lastResource = syBuffer;
        break;
    case -15:
        lastResource = newGameBuffer;
        break;
    case -2:
        lastResource = pcBuffer;
        break;
    case -3:
        lastResource = utBuffer;
        break;
    case -4:
        lastResource = mapDataBuffer;
        break;
    case -5:
        lastResource = mapImagesBuffer;
        break;
    case -6:
        lastResource = chBuffer;
        break;
    case -7:
        lastResource = mapCellsBuffer;
        break;
    case -8:
        lastResource = vabHeadBuffer;
        break;
    case -10:
        lastResource = vabBodyBuffer;
        break;
    case -9:
        lastResource = mapSoundOffsets;
        break;
    case -16:
        lastResource = mapSoundData;
        break;
    case -11:
        lastResource = mapSoundsBuffer;
        break;
    case -12:
        lastResource = seqBuffer;
        break;
    default:
        if ( id >= 900 ) {
            lastResource = NULL;
        } else if ( id >= 600 ) {
            lastResource = pcBuffer[id - 600];
        } else if ( id >= 500 ) {
            lastResource = mapImagesBuffer[id - 500];
        } else if ( id >= 400 ) {
            lastMapResourceEntry = mapImagesEnd + ( id - 400 );
            lastResource = mapImagesBuffer[lastMapResourceEntry];
            lastMapResource = id - 400;
        } else if ( id >= 300 ) {
            n = fldMap.images->anims[id - 300];
            if ( n != 0 ) {
                lastResource = mapImagesBuffer[mapImagesEnd + n];
            } else {
                lastResource = NULL;
            }
        } else if ( id >= 200 ) {
            lastResource = mapImagesBuffer[id - 200];
        } else if ( id >= 100 ) {
            lastResource = chBuffer[id - 100];
            // R36: with worldMode set it loads and stores the same entry again, as retail
            if ( worldMode ) {
                lastResource = chBuffer[id - 100];
            }
        } else {
            lastResource = syBuffer[id];
        }
        break;
    }
    return lastResource;
}

/*
================
Sys_GetDevBuffer

The fixed buffer of id -15..-1 (most of them above the 2 MB of a retail console); -7 is
resource 201 of Sys_GetResource
================
*/
void *Sys_GetDevBuffer( s32 id )
{
    void *buf;

    // BUG: buf is returned uninitialised for -12, -9 and any other id, as retail
    switch ( id ) {
    case -1:
        buf = (void *)0x80500000;
        break;
    case -15:
        buf = (void *)0x80510E00;
        break;
    case -2:
        buf = (void *)0x8050B000;
        break;
    case -3:
        buf = (void *)0x80512000;
        break;
    case -13:
        buf = (void *)0x8051A000;
        break;
    case -14:
        buf = (void *)0x8051C000;
        break;
    case -4:
        buf = (void *)0x80520000;
        break;
    case -5:
        buf = (void *)0x80535000;
        break;
    case -6:
        buf = (void *)0x80580000;
        break;
    case -7:
        buf = Sys_GetResource( 201 );
        break;
    case -8:
        buf = (void *)0x80680000;
        break;
    case -10:
        buf = (void *)0x80690000;
        break;
    case -11:
        buf = (void *)0x80770000;
        break;
    }
    return buf;
}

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

/* ===== The view ===== */

/*
================
Gfx_ResetView

Resets the view: no turn, translation (0, 0, 0x200), scale 1.0; then, unless RUNF_BATTLE
is set, takes flightView[0]/[1] while worldMode bit 7 is set, and flags every fldLayers
record (bits 0-1)
================
*/
void Gfx_ResetView( view_t *view )
{
    fldLayer_t      *rec;
    s32             i;

    rec = fldLayers;
    view->trans.vz = 0x200;
    view->scale.vx = 0x1000;
    view->scale.vy = 0x1000;
    view->scale.vz = 0x1000;
    view->rot.vx = view->rot.vy = view->rot.vz = 0;
    view->trans.vx = view->trans.vy = 0;
    if ( runFlags & RUNF_BATTLE ) {
        return;
    }
    if ( worldMode & WORLDF_FLYING ) {
        view->rot.vx = flightView[0] / 2;
        view->trans.vz = flightView[1] / 2 + 184;
    }
    for ( i = 0; i < fldLayerCount; i++, rec++ ) {
        rec->flags |= LAYERF_DIRTY;
        rec->grid->dirty = 1;
    }
}

/*
================
Gfx_TurnView

Turns the view: adds to its rotation
================
*/
void Gfx_TurnView( view_t *view, s32 x, s32 y, s32 z )
{
    view->rot.vx += x;
    view->rot.vy += y;
    view->rot.vz += z;
}

/*
================
Gfx_ResetViewTurn

Resets the view's rotation (see Gfx_IsViewMoved)
================
*/
void Gfx_ResetViewTurn( view_t *view )
{
    view->rot.vx = view->rot.vy = view->rot.vz = 0;
}

/*
================
Gfx_MoveView

Moves the view: adds to its translation
================
*/
void Gfx_MoveView( view_t *view, s32 x, s32 y, s32 z )
{
    view->trans.vx += x;
    view->trans.vy += y;
    view->trans.vz += z;
}

/*
================
Gfx_ResetViewMove

Resets the view's translation (see Gfx_IsViewMoved)
================
*/
void Gfx_ResetViewMove( view_t *view )
{
    view->trans.vx = view->trans.vy = 0;
    view->trans.vz = 0x200;
}

/*
================
Gfx_IsViewMoved

Returns 1 when the view is turned or moved from its reset state (Gfx_ResetViewTurn,
Gfx_ResetViewMove)
================
*/
s32 Gfx_IsViewMoved( view_t *view )
{
    s32 ret = 0;

    if ( ( view->rot.vx | view->rot.vy | view->rot.vz | view->trans.vx | view->trans.vy )
         || view->trans.vz != 0x200 ) {
        ret = 1;
    }
    return ret;
}

/* ===== The layers: colours, rectangles and set-up ===== */

/*
================
Fld_ShowLayers

Low nibble of flags: sets bit 30 of the fldLayers records, else clears it; high nibble: the
same for RUNF_FIELD_HELD of runFlags
================
*/
void Fld_ShowLayers( s32 flags )
{
    fldLayer_t      *rec;
    s32             i;
    s32             lo;
    s32             hi;

    lo = flags & 0xF;
    hi = flags & 0xF0;
    rec = fldLayers;
    for ( i = 0; i < fldLayerCount; i++, rec++ ) {
        if ( lo ) {
            rec->flags |= LAYERF_SHOWN;
        } else {
            rec->flags &= ~LAYERF_SHOWN;
        }
    }
    if ( hi ) {
        runFlags |= RUNF_FIELD_HELD;
    } else {
        runFlags &= ~RUNF_FIELD_HELD;
    }
}

/*
================
Fld_SetBgColour

Sets the colour Gfx_SetClearColour is given and keeps it; r < 0 sets the kept colour again
================
*/
void Fld_SetBgColour( s32 r, s32 g, s32 b )
{
    if ( r < 0 ) {
        Gfx_SetClearColour( bgR, bgG, bgB );
    } else {
        Gfx_SetClearColour( bgR = r, bgG = g, bgB = b );
    }
}

/*
================
Fld_ResetWindows

Puts the two fldWindows windows back at their screen places: x 8 and 212, y 16
================
*/
void Fld_ResetWindows( void )
{
    fldWindow_t   *rec;
    s32             i;

    for ( i = 0; i < 2; i++ ) {
        rec = &fldWindows[i];
        if ( i != 0 ) {
            rec->x = 212;
        } else {
            rec->x = 8;
        }
        rec->y = 16;
    }
}

/*
================
Fld_RedrawLayers

Ors flags into every fldLayers record whose bit 31 is set and sets the word its grid points
at; a record with bit 16 or 17 set also gets Fld_RedrawWindows
================
*/
void Fld_RedrawLayers( s32 flags )
{
    fldLayer_t      *rec;
    s32             i;

    rec = fldLayers;
    for ( i = 0; i < fldLayerCount; i++, rec++ ) {
        if ( rec->flags & LAYERF_ACTIVE ) {
            rec->flags |= flags;
            rec->grid->dirty = 1;
            if ( rec->flags & LAYERF_WINDOWS ) {
                Fld_RedrawWindows( rec );
            }
        }
    }
}

/*
================
Fld_FindRect

Returns 1 + the index of the first of the 64 fldMap.rects rectangles that holds (x, z) in
its first or (setup bits 4-7) second tile rectangle, or 0; bounds, if not NULL, gets the first
rectangle of the last one tested, in 16ths of a tile. The second rectangle has the first's size
at tile (partX, partZ)
================
*/
s32 Fld_FindRect( s32 x, s32 z, s16 *bounds )
{
    s32             found;
    s32             i;
    s32             tx0;
    s32             tz0;
    s32             tx1;
    s32             tz1;
    s32             x0;
    s32             z0;
    s32             x1;
    s32             z1;
    s32             tx2;
    s32             tz2;
    s32             x2;
    s32             z2;
    s32             x3;
    s32             z3;

    found = 0;
    for ( i = 0; i < 64 && !found; i++ ) {
        tx0 = Fld_GetRect( i )->x0;
        tz0 = Fld_GetRect( i )->z0;
        tx1 = Fld_GetRect( i )->x1;
        tz1 = Fld_GetRect( i )->z1;
        x0 = tx0 * 16;
        z0 = tz0 * 16;
        if ( tx1 & 0xF000 ) {
            x1 = ( ( tx1 & 0xFFF ) + tx0 ) * 16;
        } else {
            x1 = tx1 * 16;
        }
        if ( tz1 & 0xF000 ) {
            z1 = ( ( tz1 & 0xFFF ) + tz0 ) * 16;
        } else {
            z1 = tz1 * 16;
        }
        if ( x >= x0 && x < x1 && z >= z0 && z < z1 ) {
            found = i + 1;
        } else if ( Fld_GetRect( i )->setup & 0xF0 ) {
            tx2 = Fld_GetRect( i )->partX;
            tz2 = Fld_GetRect( i )->partZ;
            x2 = tx2 * 16;
            z2 = tz2 * 16;
            if ( tx1 & 0xF000 ) {
                x3 = ( ( tx1 & 0xFFF ) + tx2 ) * 16;
            } else {
                x3 = ( tx1 - tx0 + tx2 ) * 16;
            }
            if ( tz1 & 0xF000 ) {
                z3 = ( ( tz1 & 0xFFF ) + tz2 ) * 16;
            } else {
                z3 = ( tz1 - tz0 + tz2 ) * 16;
            }
            if ( x >= x2 && x < x3 && z >= z2 && z < z3 ) {
                found = i + 1;
            }
        }
    }
    if ( bounds != NULL ) {
        bounds[0] = x0;
        bounds[1] = z0;
        bounds[2] = x1;
        bounds[3] = z1;
    }
    return found;
}

/*
================
Fld_EnterRect

Finds the fldMap.rects rectangle at (x, z) (Fld_FindRect) and keeps its bounds in
scrollBounds, widened to at least viewW x viewH; sets up its setup nibbles
(Fld_CallMapProgram, nextOtMask) and returns its index (-1 for none, which still reads record -1)
================
*/
s32 Fld_EnterRect( s32 x, s32 z )
{
    s32 found;
    s32 i;

    found = Fld_FindRect( x, z, scrollBounds );
    if ( found ) {
        if ( scrollBounds[2] < scrollBounds[0] + viewW ) {
            scrollBounds[2] = scrollBounds[0] + viewW;
        }
        if ( scrollBounds[3] < scrollBounds[1] + viewH ) {
            scrollBounds[3] = scrollBounds[1] + viewH;
        }
    }
    i = found - 1;
    Fld_CallMapProgram( ( Fld_GetRect( i )->setup >> 8 ) & 0xF );
    nextOtMask = Fld_GetRect( i )->setup >> 12;
    if ( nextOtMask == 0 ) {
        nextOtMask = 15;
    }
    return i;
}

/*
================
Fld_SetupLayer

Sets up layer record rec from rectangle i of fldMap.rects: the layer's nibble of setup
(none: only the 0x30000 flags stay), the offset of the second part for layer 1, the colour
(Fld_SetBgColour) and the colour fade of rectangle currentRect
================
*/
void Fld_SetupLayer( fldLayer_t *rec, s32 layer, s32 i )
{
    mapRect_t   *cur;
    u16             c;

    if ( ( Fld_GetRect( i )->setup >> ( layer * 4 ) ) & 0xF ) {
        rec->flags = LAYERF_DRAWN | LAYERF_DIRTY_ALL;
        rec->otPair = ( ( Fld_GetRect( i )->setup >> ( layer * 4 ) ) & 0xF ) - 1;
        rec->grid->dirty = 1;
    } else {
        rec->otPair = 1;
        rec->flags &= LAYERF_WINDOWS;
        rec->grid->dirty = 1;
        if ( rec->flags & LAYERF_WINDOWS ) {
            rec->flags |= LAYERF_DRAWN;
        } else {
            rec->flags &= ~LAYERF_DRAWN;
        }
    }
    if ( layer ) {
        rec->srcX = ( Fld_GetRect( i )->partX - Fld_GetRect( i )->x0 ) * 16;
        rec->srcY = ( Fld_GetRect( i )->partZ - Fld_GetRect( i )->z0 ) * 16;
    } else {
        rec->srcX = 0;
        rec->srcY = 0;
    }
    c = Fld_GetRect( i )->bgColour;
    Fld_SetBgColour( ( c >> 7 ) & 0xF8, ( c >> 2 ) & 0xF8, ( c & 0x1F ) << 3 );
    mapTint.on = 0;
    mapTint.frames = 0;
    mapTint.step = 0;
    cur = Fld_GetRect( currentRect );
    mapTint.r = mapTint.rTo = cur->tintR;
    mapTint.g = mapTint.gTo = cur->tintG;
    mapTint.b = mapTint.bTo = cur->tintB;
    if ( !worldMode ) {
        Fld_RefreshEncounters();
        Fld_FindEncounters();
    }
}

/*
================
Fld_PlaceLayer

Places layer record rec over the view's place (gameState.leader) from rectangle currentRect:
its scroll shift parallax (the other layers scroll by it against the rectangle's bounds
scrollBounds) and the start tiles wrapX/wrapY of its parts
================
*/
void Fld_PlaceLayer( fldLayer_t *rec )
{
    s32 shift;
    s32 dx;
    s32 dy;
    u8  n;
    s16 tx;
    s16 tz;

    rec->parallax = Fld_GetRect( currentRect )->parallax;
    rec->unk_50 = Fld_GetRect( currentRect )->unk_F;
    rec->driftX = Fld_GetRect( currentRect )->driftX;
    rec->driftY = Fld_GetRect( currentRect )->driftY;
    if ( worldMode ) {
        if ( worldMode & WORLDF_FLYING ) {
            rec->scrollX = ( gameState.leader->body.x - viewW / 2 ) & FLD_WORLD_MASK;
            rec->scrollY = ( gameState.leader->body.z - viewH / 2 - 80 ) & FLD_WORLD_MASK;
        } else {
            rec->scrollX = ( gameState.leader->body.x - viewW / 2 ) & FLD_WORLD_MASK;
            rec->scrollY = ( gameState.leader->body.z - viewH / 2 - 16 ) & FLD_WORLD_MASK;
        }
    } else {
        rec->scrollX = gameState.leader->body.x - viewW / 2;
        rec->scrollY = gameState.leader->body.z - viewH / 2 - 16;
        if ( rec != gameState.player->layer ) {
            shift = rec->parallax >= 0 ? rec->parallax : -rec->parallax;
            if ( rec->parallax >= 0 ) {
                dx = rec->scrollX < scrollBounds[0]
                     ? 0 : ( rec->scrollX - scrollBounds[0] ) << shift;
                dy = rec->scrollY < scrollBounds[1]
                     ? 0 : ( rec->scrollY - scrollBounds[1] ) << shift;
            } else {
                dx = rec->scrollX < scrollBounds[0]
                     ? 0 : ( rec->scrollX - scrollBounds[0] ) >> shift;
                dy = rec->scrollY < scrollBounds[1]
                     ? 0 : ( rec->scrollY - scrollBounds[1] ) >> shift;
            }
            rec->scrollX = scrollBounds[0] + dx;
            rec->scrollY = scrollBounds[1] + dy;
        }
    }
    n = Fld_GetRect( currentRect )->wrapX;
    if ( n ) {
        tx = n + ( scrollBounds[0] + rec->srcX ) / 16;
    } else {
        tx = 0;
    }
    rec->wrapX = tx;
    n = Fld_GetRect( currentRect )->wrapY;
    tz = 0;
    if ( n ) {
        tz = n + ( scrollBounds[1] + rec->srcY ) / 16;
    }
    rec->wrapY = tz;
    rec->accX = 0;
    rec->accY = 0;
}

/*
================
Fld_InitLayerPrims

Sets up both layers of fldLayers: their grid points (layerGrids) and screen points
(layerPoints), the start offsets and counts of their primitive pools, and the textured quads of
the three pools per frame buffer (the second semi-transparent)
================
*/
void Fld_InitLayerPrims( void )
{
    s32 i;
    fldLayer_t *rec;
    POLY_FT4 *prim;
    u8 *flag;
    s32 buf;
    s32 j;

    for ( i = 0, rec = fldLayers; i < 2; i++, rec++ ) {
        rec->flags |= LAYERF_DIRTY_ALL;
        rec->grid = &layerGrids[i];
        rec->gridXY = layerPoints[i];
        rec->grid->dirty = 1;
        layerTileStarts[i][0] = layerTileStarts[i][1] = 0;
        layerGlowStarts[i][0] = layerGlowStarts[i][1] = 0;
        layerUpperStarts[i][0] = layerUpperStarts[i][1] = 0;
        layerTileCounts[i][0] = layerTileCounts[i][1] = 0;
        for ( buf = 0; buf < 2; buf++ ) {
            prim = layerTilePrims[buf][i];
            flag = layerTileFlags[buf][i];
            for ( j = 0; j < 315; j++, prim++, flag++ ) {
                SetPolyFT4( prim );
                SetSemiTrans( prim, 0 );
                SetShadeTex( prim, 0 );
                *flag = 0;
            }
        }
        layerGlowCounts[i][0] = layerGlowCounts[i][1] = 0;
        for ( buf = 0; buf < 2; buf++ ) {
            prim = layerGlowPrims[buf][i];
            flag = layerGlowFlags[buf][i];
            for ( j = 0; j < 315; j++, prim++, flag++ ) {
                SetPolyFT4( prim );
                SetSemiTrans( prim, 1 );
                SetShadeTex( prim, 0 );
                *flag = 0;
            }
        }
        layerUpperCounts[i][0] = layerUpperCounts[i][1] = 0;
        for ( buf = 0; buf < 2; buf++ ) {
            prim = layerUpperPrims[buf][i];
            flag = layerUpperFlags[buf][i];
            for ( j = 0; j < 196; j++, prim++, flag++ ) {
                SetPolyFT4( prim );
                SetSemiTrans( prim, 0 );
                SetShadeTex( prim, 0 );
                *flag = 0;
            }
        }
    }
}

/*
================
Fld_LoadLayers

Sets up the fldLayers records (one while worldMode is set, else two) on the view fldView
and resources -7, 202 and 203
================
*/
void Fld_LoadLayers( void )
{
    fldLayer_t      *rec;
    u16             *res7;
    u16             *res202;
    void            *res203;
    s32             i;

    res7 = Sys_GetResource( -7 );
    res202 = Sys_GetResource( 202 );
    res203 = Sys_GetResource( 203 );
    fldLayerCount = worldMode ? 1 : 2;
    rec = fldLayers;
    for ( i = 0; i < fldLayerCount; i++, rec++ ) {
        rec->view = &fldView;
        Gfx_ResetView( &fldView );
        rec->tileCount = res202[0];
        rec->cells = res7 + 2;
        rec->tiles = (fldTile_t *)( res202 + 2 );
        rec->attrs = res203;
        rec->cols = res7[0];
        rec->rows = res7[1];
    }
}

/*
================
Fld_InitLayers

Resets the view's motion and shake and sets up the map's layers: each of the fldLayerCount records
of fldLayers is cleared and filled for the rectangle the party leader stands in, with the two
windows of fldWindows (their outlines and fills) and the quads of its layerBorders record; the
records past fldLayerCount are cleared
================
*/
void Fld_InitLayers( void )
{
    fldLayer_t      *rec;
    fldWindow_t   *win;
    lineF5_t        *line;
    POLY_F4         *poly;
    s32             i;
    s32             j;
    s32             k;

    rec = fldLayers;
    viewMotion.shakeX.half.step = viewMotion.shakeX.half.start = 0;
    viewMotion.shakeY.half.step = viewMotion.shakeY.half.start = 0;
    viewMotion.move.vx = viewMotion.move.vy = viewMotion.move.vz = 0;
    viewMotion.turn.vx = viewMotion.turn.vy = viewMotion.turn.vz = 0;
    areaGlow = 0;
    nextArea = currentArea = -1;
    currentRect = Fld_EnterRect( gameState.leader->body.x, gameState.leader->body.z );
    Fld_InitLayerPrims();
    for ( i = 0; i < fldLayerCount; i++, rec++ ) {
        rec->flags = 0;
        Fld_SetupLayer( rec, i, currentRect );
        Fld_PlaceLayer( rec );
        for ( j = 0; j < 2; j++ ) {
            win = &fldWindows[j];
            if ( j != 0 ) {
                win->tileX = 0x19;
            } else {
                win->tileX = 0x2E;
            }
            if ( j != 0 ) {
                win->tileZ = 0x2B;
            } else {
                win->tileZ = 0x17;
            }
            win->w = 6;
            win->h = 4;
            for ( k = 0; k < 2; k++ ) {
                line = &fldWindowLines[j][k];
                setLineF5( line );
                setRGB0( line, 0x80, 0x80, 0x80 );
            }
            for ( k = 0; k < 2; k++ ) {
                poly = &fldWindowBoxes[j][k];
                SetPolyF4( poly );
                SetSemiTrans( poly, 0 );
                SetShadeTex( poly, 0 );
                setRGB0( poly, 0x40, 0x40, 0x40 );
            }
        }
        rec->border = &layerBorders[i];
        rec->border->unk_2 = 5;
        rec->border->count = 4;
        for ( j = 0; j < 4; j++ ) {
            for ( k = 0; k < 2; k++ ) {
                poly = &rec->border->bars[j].poly[k];
                SetPolyF4( poly );
                SetSemiTrans( poly, 0 );
                SetShadeTex( poly, 0 );
            }
        }
    }
    // BUG: rec is not advanced here, so this clears one record (R36)
    for ( ; i < 2; i++ ) {
        rec->flags = 0;
    }
    Fld_PlaceWindows();
}

/*
================
Fld_SetLayerBorder

Lays the four bars of rec's frame (its layerBorders record) around the rectangle -x..x, -y..y:
the top and bottom ones 32 thick, the left and right ones 4 wide
================
*/
void Fld_SetLayerBorder( fldLayer_t *rec, s32 x, s32 y )
{
    SVECTOR *v;

    v = rec->border->bars[0].corners;
    v[0].vx = -x - 32;
    v[1].vx = x + 32;
    v[2].vx = -x - 32;
    v[3].vx = x + 32;
    v[0].vy = -y - 32;
    v[1].vy = -y - 32;
    v[2].vy = -y + 1;
    v[3].vy = -y + 1;
    v = rec->border->bars[1].corners;
    v[0].vy = y - 1;
    v[1].vy = y - 1;
    v[0].vx = -x - 32;
    v[1].vx = x + 32;
    v[2].vx = -x - 32;
    v[3].vx = x + 32;
    v[2].vy = y + 32;
    v[3].vy = y + 32;
    v = rec->border->bars[2].corners;
    v[0].vx = -x - 32;
    v[1].vx = -x + 1;
    v[2].vx = -x - 32;
    v[3].vx = -x + 1;
    v[0].vy = -y - 4;
    v[1].vy = -y - 4;
    v[2].vy = y + 4;
    v[3].vy = y + 4;
    v = rec->border->bars[3].corners;
    v[0].vx = x - 1;
    v[1].vx = x + 32;
    v[2].vx = x - 1;
    v[3].vx = x + 32;
    v[0].vy = -y - 4;
    v[1].vy = -y - 4;
    v[2].vy = y + 4;
    v[3].vy = y + 4;
}

/* ===== Drawing the layer tiles ===== */

/* Sets the far texture edge a and b of a tile: the near one plus the tile size, or 255 where
   that wraps to 0 (invented name, R7) */
#define setTileEdge( a, b, near )                                                               \
    {                                                                                           \
        s32 u;                                                                                  \
        u8  end;                                                                                \
                                                                                                \
        u = ( near );                                                                           \
        end = ( u & 0xFF ) ? u : 0xFF;                                                          \
        ( a ) = ( b ) = end;                                                                    \
    }

/* Copies four screen points of a layer grid into quad p (invented name, R7). Retail moves each
   point as one word (lw/sw). */
// RULE-EXCEPTION: R4, decision K: a word copy of each DVECTOR point. Measured in
// Fld_DrawWorldLayer: halfword assignments (x0 = a->vx, y0 = a->vy, ...) give 0xA04 bytes and a
// DVECTOR assignment 0x96C (lwl/lwr), retail 0x898; a union cannot stand in, as the destination
// is libgpu's POLY_FT4 (R6)
#define setTileXY4( p, a, b, c, d )                                                             \
    ( *(u_long *)&( p )->x0 = *(u_long *)( a ), *(u_long *)&( p )->x1 = *(u_long *)( b ),      \
      *(u_long *)&( p )->x2 = *(u_long *)( c ), *(u_long *)&( p )->x3 = *(u_long *)( d ) )

#ifdef NON_MATCHING
/*
================
Fld_DrawLayer

Draws layer n's tile rows (n 0, 1: the scroll view of that layer, cols 20 or 21 by rows 14 or
15; with rec flags 0x30000 window n >= 2 of fldWindows) from the grid points rec->gridXY into
the pools after what they hold: the base tiles into layerTilePrims, the upper tiles by kind into
quadLists's depth-sorted quads (0x2000) or layerUpperPrims (0x4000 and 0x6000 flagged 0x80). The
other layers wrap their tiles at wrapX x wrapY back to the rectangle's start. Ends with the
new counts (layerTileCounts, layerUpperCounts)

NON_MATCHING (header lane 16): same instructions, stack layout and arms as retail; 16 words
left, all register choice (below). Forms the bytes force, each worth a second look:
- the declaration order: reload gives the spilled locals their stack homes in declaration order
  (half 0x18 ... pts 0x98, as retail)
- half = n; n = n != 0: retail computes the layer into n's own stack slot and keeps n in the
  next one (both spilled), as only a reused parameter gives (R30)
- col and row also count the wraps before the loops (they share the loop counters' homes, R30)
- "wrapY && y >= wrapY" in the wrap loop: the only test found that gives retail's unrotated
  loop with the wrapY test at the bottom
- the wrap of y inside the row product (an embedded assignment): retail loads rec->cols
  before the y test and multiplies in both arms, fold distributing over a ?: operand; EU has
  the same. The wrap of x is a statement before the map read: EU's code has no copy of the
  index per arm (make eucheck: 166 words off with x embedded as well, 17 with the statement)
- setTileEdge with its own u and end per edge (a helper: one pseudo per use is what puts the
  0x2000 quad in $v1 and that arm's u and end in $a0, $a1, as retail)
- setTileXY4's word copies (the deferred DVECTOR-as-word row)
- the stores through ft4 and top themselves, the spelling Fld_DrawLayerGlow needs (same bytes here)

Left (lane main-49): 16 words, the same residue in US (2.7.2) and EU (cdk), so a spelling.
cell = &map[ofs + x]; id = *cell; (as Fld_DrawLayerGlow reads its cell) is what adds the map base
first, as retail (a plain map[ofs + x] adds the index first: 17 words in both)
- the column registers rotate: x, col, flip in $t8, $t7, $t6 (retail $t6, $t8, $t7); global
  allocation order (lane main-13 found x one weighted use short with the embedded wrap)
- lane near-55 (make why): retail wants x > flip (2891) > col and x < p1 (3056); x has 17 weighted
  refs over 289 (2352). Counting x0's wraps with x gives 3097 (above p1-p3) and spills col (670
  words); refs inside the column loop weigh 3, in the row loop 2, so x needs +4 or +5
- lane 70: the cell read written in both arms of the wrap test (a tail per branch) gives x 20
  refs over 293 (2730) and col retail's $t8, but EU goes to 166 words off; x = x0 in the for-init
  changes nothing. x would need 22 refs at that length (or flip 16)
- lane 88: cdk counts the same refs and lengths as 2.7.2 (x 17/289, flip 18/249, col 19/296), and
  JP's build (0x80028C38) has the same $t6/$t7/$t8, so the allocation order x > flip > col is
  in the source. Every x instruction of retail is already here, so the missing weight must be
  RTL that flow counts and a later pass removes (col's 2 extra refs are the col < cols guard that
  combine folds). Proof that the weight is the lever: x = x0 duplicated into both arms of y's ?:
  (comma, a probe only) gives x 22/299 = 2943 and retail's three registers in US. Ruled out
  (no hidden refs, or code changes): the wrap as ?: (x = c ? startX : x; x = c ? (x = startX) :
  x), a static inline wrap helper (a copy each, +3 words), x = x0 before the row loop or in the
  col for-init, x = x0 before ofs, "else x = x" (deleted before flow). The wrap embedded in the
  index (x 20/293) duplicates ofs and map as well; cdk then gives ofs $fp and does not cross-jump
  (EU 166). Permuter decl and temps, 25 min each: no state below the base. Open: a duplicated
  x tail that both compilers cross-jump, or an x use in a loop guard
================
*/
void Fld_DrawLayer( fldLayer_t *rec, s32 buf, u32 n )
{
    u32                 half;
    s32                 z;
    s32                 wrapX;
    s32                 wrapY;
    s32                 ofs;
    s32                 startX;
    s32                 startY;
    u32                 cols;
    u32                 rows;
    u16                 *map;
    u16                 *cell;
    fldTile_t           *tiles;
    POLY_FT4            *ft4;
    quadPair_t  *entry;
    s32                 *depth;
    s32                 *count;
    u8                  *ft4Flag;
    DVECTOR             *pts;
    fldWindow_t       *win;
    fldTile_t           *tile;
    DVECTOR             *p0;
    DVECTOR             *p1;
    DVECTOR             *p2;
    DVECTOR             *p3;
    POLY_FT4            *top;
    POLY_FT4            *prim;
    u8                  *topFlag;
    u32                 row;
    u32                 col;
    u32                 x0;
    u32                 x;
    u32                 y;
    u32                 id;
    u32                 flip;
    u16                 upper;
    s32                 size;
    u8                  r;
    u8                  g;
    u8                  b;

    half = n;
    n = n != 0;
    count = &layerQuadCounts[n][buf];
    entry = &quadLists[n].quads[*count];
    depth = &quadLists[n].depths[*count];
    r = mapTint.r;
    g = mapTint.g;
    b = mapTint.b;
    ft4 = &layerTilePrims[buf][0][layerTileStarts[n][buf] + layerTileCounts[n][buf]];
    ft4Flag = &layerTileFlags[buf][0][layerTileStarts[n][buf] + layerTileCounts[n][buf]];
    top = &layerUpperPrims[buf][0][layerUpperStarts[n][buf] + layerUpperCounts[n][buf]];
    topFlag = &layerUpperFlags[buf][0][layerUpperStarts[n][buf] + layerUpperCounts[n][buf]];
    map = rec->cells;
    tiles = rec->tiles;
    pts = rec->gridXY;
    wrapX = rec != gameState.player->layer ? rec->wrapX : 0;
    wrapY = rec != gameState.player->layer ? rec->wrapY : 0;
    startX = ( scrollBounds[0] + rec->srcX ) / 16;
    startY = ( scrollBounds[1] + rec->srcY ) / 16;
    if ( rec->flags & LAYERF_WINDOWS ) {
        z = half << 11;
        half = half >= 2;
        win = &fldWindows[half];
        x0 = win->tileX;
        y = win->tileZ;
        cols = win->w;
        rows = win->h;
        size = 16;
    } else {
        z = 0;
        half = 0;
        x0 = rec->tileX;
        y = rec->tileY;
        cols = rec->fineX ? FLD_VIEW_COLS + 1 : FLD_VIEW_COLS;
        rows = rec->fineY ? FLD_VIEW_ROWS + 1 : FLD_VIEW_ROWS;
        size = Gfx_IsViewMoved( rec->view ) ? 15 : 16;
    }
    if ( wrapX ) {
        for ( col = 0; x0 >= wrapX; col++ ) {
            x0 -= wrapX;
        }
        if ( col ) {
            x0 += startX;
        }
    }
    if ( wrapY ) {
        for ( row = 0; wrapY && y >= wrapY; row++ ) {
            y -= wrapY;
        }
        if ( row ) {
            y += startY;
        }
    }
    for ( row = 0; row < rows; row++, y++ ) {
        p0 = &pts[row * FLD_GRID_COLS] + half * 11;
        p1 = p0 + 1;
        p2 = p0 + FLD_GRID_COLS;
        p3 = p0 + FLD_GRID_COLS + 1;
        ofs = ( wrapY && y >= wrapY ? ( y = startY ) : y ) * rec->cols;
        x = x0;
        for ( col = 0; col < cols; col++, x++, p0++, p1++, p2++, p3++ ) {
            if ( wrapX && x >= wrapX ) {
                x = startX;
            }
            cell = &map[ofs + x];
            id = *cell;
            tile = &tiles[id & 0xFFF];
            flip = ( id & 0x1000 ) >> 12;
            upper = tile->upper;
            if ( ( id & 0xFFF ) && !( upper & 0x1000 ) ) {
                ft4->tpage = tile->tpage;
                ft4->clut = tile->clut;
                ft4->u0 = ft4->u2 = tile->u;
                setTileEdge( ft4->u1, ft4->u3, tile->u + size );
                ft4->v0 = ft4->v1 = tile->v;
                setTileEdge( ft4->v2, ft4->v3, tile->v + size );
                ft4->code = 0x2C | ( ( upper & 0x8000 ) >> 14 );
                ft4->r0 = r;
                ft4->g0 = g;
                ft4->b0 = b;
                setTileXY4( ft4, p0, p1, p2, p3 );
                ft4++;
                *ft4Flag++ = flip;
            }
            if ( upper & 0xFFF ) {
                tile = &tiles[upper & 0xFFF];
                if ( ( upper & 0x6000 ) == 0x2000 ) {
                    prim = &entry->poly[buf];
                    setcode( prim, 0x2C );
                    prim->tpage = tile->tpage;
                    prim->clut = tile->clut;
                    prim->u0 = prim->u2 = tile->u;
                    setTileEdge( prim->u1, prim->u3, tile->u + size );
                    prim->v0 = prim->v1 = tile->v;
                    setTileEdge( prim->v2, prim->v3, tile->v + size );
                    prim->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    prim->r0 = r;
                    prim->g0 = g;
                    prim->b0 = b;
                    setTileXY4( prim, p0, p1, p2, p3 );
                    *depth = 0x1C0 - prim->y2 + z;
                    if ( flip ) {
                        *depth += 0x200;
                    }
                    depth++;
                    entry++;
                    ( *count )++;
                } else if ( ( upper & 0x6000 ) == 0x4000 ) {
                    top->tpage = tile->tpage;
                    top->clut = tile->clut;
                    top->u0 = top->u2 = tile->u;
                    setTileEdge( top->u1, top->u3, tile->u + size );
                    top->v0 = top->v1 = tile->v;
                    setTileEdge( top->v2, top->v3, tile->v + size );
                    top->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    top->r0 = r;
                    top->g0 = g;
                    top->b0 = b;
                    setTileXY4( top, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip | 0x80;
                } else if ( ( upper & 0x6000 ) == 0x6000 ) {
                    top->tpage = tile->tpage;
                    top->clut = tile->clut;
                    top->u0 = top->u2 = tile->u;
                    setTileEdge( top->u1, top->u3, tile->u + size );
                    top->v0 = top->v1 = tile->v;
                    setTileEdge( top->v2, top->v3, tile->v + size );
                    top->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    top->r0 = r;
                    top->g0 = g;
                    top->b0 = b;
                    setTileXY4( top, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip | 0x80;
                } else {
                    top->tpage = tile->tpage;
                    top->clut = tile->clut;
                    top->u0 = top->u2 = tile->u;
                    setTileEdge( top->u1, top->u3, tile->u + size );
                    top->v0 = top->v1 = tile->v;
                    setTileEdge( top->v2, top->v3, tile->v + size );
                    top->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    top->r0 = r;
                    top->g0 = g;
                    top->b0 = b;
                    setTileXY4( top, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip;
                }
            }
        }
    }
    layerTileCounts[n][buf] = ft4 - &layerTilePrims[buf][0][layerTileStarts[n][buf]];
    layerUpperCounts[n][buf] = top - &layerUpperPrims[buf][0][layerUpperStarts[n][buf]];
}
#else
INCLUDE_ASM("asm/main/nonmatchings/fld_layer", Fld_DrawLayer);
#endif

/*
================
Fld_DrawLayerGlow

The layer drawing of Fld_DrawLayer with the glow of an area (areaGlow): draws layer n's tile
rows (n 0: the scroll view, cols 20 or 21 by rows 14 or 15; n 1, 2: fldWindows window n - 1)
from the grid points rec->gridXY into the pools after what they hold: the base tiles into
layerTilePrims, the upper tiles into quadLists's quads (kind 0x2000, with their depth) or
layerUpperPrims, and where the area areaToX.. (areaCols x areaRows) differs from its source
(the map at areaLeft.., or the halfwords in lzRing) a glowing copy of the source tile into
layerGlowPrims. Ends with the new counts (layerTileCounts, layerUpperCounts, layerGlowCounts)

Forms the bytes force (lane main-49):
- the stores go through the pool pointers themselves (ft4->, top->, semi->), not a prim copy:
  after the hit test's join a copy is no induction variable, and retail reduces every field
  store to one register per pool, 0x20 past it (as Fld_DrawLayer does without a join)
- the source cell as ( srcY + ( y - areaY ) ) * rec->cols + ( srcX + ( x - areaX ) )
- dim before lit (local register choice for the layerGlowPrims index)
- half = n; n = n != 0, the reused parameter of Fld_DrawLayer (R30), and its setTileXY4 and
  setTileEdge; lzRing is the shared buffer pointer, read as halfwords as fld_script does
================
*/
void Fld_DrawLayerGlow( fldLayer_t *rec, s32 buf, u32 n )
{
    u32                 half;
    u32                 col;
    u32                 row;
    s32                 z;
    u16                 *cell;
    u16                 *map;
    fldTile_t           *tiles;
    POLY_FT4            *ft4;
    POLY_FT4            *semi;
    quadPair_t  *entry;
    s32                 *depth;
    s32                 *count;
    u8                  *ft4Flag;
    u32                 cols;
    u32                 rows;
    u8                  r;
    u8                  g;
    u8                  b;
    fldWindow_t       *win;
    s32                 from0;
    s32                 from1;
    s32                 glow;
    s32                 areaX;
    s32                 areaY;
    s32                 srcX;
    s32                 srcY;
    s32                 areaW;
    s32                 areaH;
    fldTile_t           *tile;
    DVECTOR             *pts;
    DVECTOR             *p0;
    DVECTOR             *p1;
    DVECTOR             *p2;
    DVECTOR             *p3;
    POLY_FT4            *top;
    POLY_FT4            *prim;
    u8                  *semiFlag;
    u8                  *topFlag;
    u32                 x;
    u32                 y;
    u32                 id;
    u32                 alt;
    u32                 probe;
    u32                 flip;
    u32                 upper;
    s32                 size;
    u8                  hit;
    u8                  dim;
    u8                  lit;

    half = n;
    n = n != 0;
    count = &layerQuadCounts[n][buf];
    entry = &quadLists[n].quads[*count];
    depth = &quadLists[n].depths[*count];
    glow = areaGlow;
    ft4 = &layerTilePrims[buf][0][layerTileStarts[n][buf] + layerTileCounts[n][buf]];
    ft4Flag = &layerTileFlags[buf][0][layerTileStarts[n][buf] + layerTileCounts[n][buf]];
    top = &layerUpperPrims[buf][0][layerUpperStarts[n][buf] + layerUpperCounts[n][buf]];
    topFlag = &layerUpperFlags[buf][0][layerUpperStarts[n][buf] + layerUpperCounts[n][buf]];
    semi = &layerGlowPrims[buf][0][layerGlowStarts[n][buf] + layerGlowCounts[n][buf]];
    semiFlag = &layerGlowFlags[buf][0][layerGlowStarts[n][buf] + layerGlowCounts[n][buf]];
    dim = 0x80 - glow;
    lit = glow;
    r = mapTint.r;
    g = mapTint.g;
    b = mapTint.b;
    map = rec->cells;
    tiles = rec->tiles;
    pts = rec->gridXY;
    from0 = currentArea;
    from1 = nextArea;
    areaX = areaToX;
    areaY = areaToZ;
    srcX = areaLeft;
    srcY = areaTop;
    areaW = areaCols;
    areaH = areaRows;
    if ( rec->flags & LAYERF_WINDOW0 ) {
        z = half << 10;
        half = half >= 2;
        win = &fldWindows[half];
        cols = win->w;
        rows = win->h;
        size = 16;
    } else {
        z = 0;
        half = 0;
        cols = rec->fineX ? FLD_VIEW_COLS + 1 : FLD_VIEW_COLS;
        rows = rec->fineY ? FLD_VIEW_ROWS + 1 : FLD_VIEW_ROWS;
        size = Gfx_IsViewMoved( rec->view ) ? 15 : 16;
    }
    if ( rec->flags & LAYERF_WINDOW0 ) {
        y = win->tileZ;
    } else {
        y = rec->tileY;
    }
    for ( row = 0; row < rows; row++, y++ ) {
        p0 = &pts[row * FLD_GRID_COLS] + half * 11;
        p1 = p0 + 1;
        p2 = p0 + FLD_GRID_COLS;
        p3 = p0 + FLD_GRID_COLS + 1;
        if ( rec->flags & LAYERF_WINDOW0 ) {
            x = win->tileX;
        } else {
            x = rec->tileX;
        }
        cell = &map[y * rec->cols + x];
        for ( col = 0; col < cols; col++, x++, p0++, p1++, p2++, p3++, cell++ ) {
            hit = 0;
            id = *cell;
            tile = &tiles[id & 0xFFF];
            flip = ( id & 0x1000 ) >> 12;
            upper = tile->upper;
            if ( glow != 0 && y >= areaY && y < areaY + areaH && x >= areaX && x < areaX + areaW ) {
                if ( from1 >= 0 && from0 >= 0 ) {
                    alt = map[( srcY + ( y - areaY ) ) * rec->cols + ( srcX + ( x - areaX ) )];
                    probe = alt;
                } else {
                    alt = ( (u16 *)lzRing )[( y - areaY ) * areaW + ( x - areaX )];
                    probe = id;
                    if ( from1 < 0 ) {
            probe = alt;
            dim = glow;
            lit = 0x80 - glow;
                    }
                }
                if ( id != alt && ( ( probe & 0x8000 ) || ( id & 0x8000 ) ) ) {
                    hit = 1;
                }
            }
            if ( ( id & 0xFFF ) && !( upper & 0x1000 ) ) {
                if ( hit ) {
                    ft4->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                } else {
                    ft4->tpage = tile->tpage;
                }
                ft4->clut = tile->clut;
                ft4->u0 = ft4->u2 = tile->u;
                setTileEdge( ft4->u1, ft4->u3, tile->u + size );
                ft4->v0 = ft4->v1 = tile->v;
                setTileEdge( ft4->v2, ft4->v3, tile->v + size );
                ft4->code = 0x2C | ( ( upper & 0x8000 ) >> 14 );
                ft4->r0 = hit ? dim : r;
                ft4->g0 = hit ? dim : g;
                ft4->b0 = hit ? dim : b;
                setTileXY4( ft4, p0, p1, p2, p3 );
                ft4++;
                *ft4Flag++ = flip;
            }
            if ( upper & 0xFFF ) {
                tile = &tiles[upper & 0xFFF];
                if ( ( upper & 0x6000 ) == 0x2000 ) {
                    prim = &entry->poly[buf];
                    setcode( prim, 0x2C );
                    if ( hit ) {
            prim->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                    } else {
            prim->tpage = tile->tpage;
                    }
                    prim->clut = tile->clut;
                    prim->u0 = prim->u2 = tile->u;
                    setTileEdge( prim->u1, prim->u3, tile->u + size );
                    prim->v0 = prim->v1 = tile->v;
                    setTileEdge( prim->v2, prim->v3, tile->v + size );
                    prim->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    prim->r0 = hit ? dim : r;
                    prim->g0 = hit ? dim : g;
                    prim->b0 = hit ? dim : b;
                    setTileXY4( prim, p0, p1, p2, p3 );
                    *depth = 0x1C0 - prim->y2 + z;
                    if ( flip ) {
            *depth += 0x200;
                    }
                    depth++;
                    entry++;
                    ( *count )++;
                } else if ( ( upper & 0x6000 ) == 0x4000 ) {
                    if ( hit ) {
            top->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                    } else {
            top->tpage = tile->tpage;
                    }
                    top->clut = tile->clut;
                    top->u0 = top->u2 = tile->u;
                    setTileEdge( top->u1, top->u3, tile->u + size );
                    top->v0 = top->v1 = tile->v;
                    setTileEdge( top->v2, top->v3, tile->v + size );
                    top->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    top->r0 = hit ? dim : r;
                    top->g0 = hit ? dim : g;
                    top->b0 = hit ? dim : b;
                    setTileXY4( top, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip | 0x80;
                } else if ( ( upper & 0x6000 ) == 0x6000 ) {
                    if ( hit ) {
            top->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                    } else {
            top->tpage = tile->tpage;
                    }
                    top->clut = tile->clut;
                    top->u0 = top->u2 = tile->u;
                    setTileEdge( top->u1, top->u3, tile->u + size );
                    top->v0 = top->v1 = tile->v;
                    setTileEdge( top->v2, top->v3, tile->v + size );
                    top->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    top->r0 = hit ? dim : r;
                    top->g0 = hit ? dim : g;
                    top->b0 = hit ? dim : b;
                    setTileXY4( top, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip | 0x80;
                } else {
                    if ( hit ) {
            top->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                    } else {
            top->tpage = tile->tpage;
                    }
                    top->clut = tile->clut;
                    top->u0 = top->u2 = tile->u;
                    setTileEdge( top->u1, top->u3, tile->u + size );
                    top->v0 = top->v1 = tile->v;
                    setTileEdge( top->v2, top->v3, tile->v + size );
                    top->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    top->r0 = hit ? dim : r;
                    top->g0 = hit ? dim : g;
                    top->b0 = hit ? dim : b;
                    setTileXY4( top, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip;
                }
            }
            if ( hit ) {
                tile = &tiles[alt & 0xFFF];
                semi->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                semi->clut = tile->clut;
                flip = ( alt & 0x1000 ) >> 12;
                semi->u0 = semi->u2 = tile->u;
                setTileEdge( semi->u1, semi->u3, tile->u + size );
                semi->v0 = semi->v1 = tile->v;
                setTileEdge( semi->v2, semi->v3, tile->v + size );
                semi->r0 = semi->g0 = semi->b0 = lit;
                setTileXY4( semi, p0, p1, p2, p3 );
                semi++;
                *semiFlag++ = flip;
                if ( tile->upper & 0xFFF ) {
                    tile = &tiles[tile->upper & 0xFFF];
                    semi->tpage = ( tile->tpage & ~0x60 ) | 0x20;
                    semi->clut = tile->clut;
                    semi->u0 = semi->u2 = tile->u;
                    setTileEdge( semi->u1, semi->u3, tile->u + size );
                    semi->v0 = semi->v1 = tile->v;
                    setTileEdge( semi->v2, semi->v3, tile->v + size );
                    semi->r0 = semi->g0 = semi->b0 = lit;
                    setTileXY4( semi, p0, p1, p2, p3 );
                    semi++;
                    *semiFlag++ = flip;
                }
            }
        }
    }
    layerTileCounts[n][buf] = ft4 - &layerTilePrims[buf][0][layerTileStarts[n][buf]];
    layerUpperCounts[n][buf] = top - &layerUpperPrims[buf][0][layerUpperStarts[n][buf]];
    layerGlowCounts[n][buf] = semi - &layerGlowPrims[buf][0][layerGlowStarts[n][buf]];
}

/*
================
Fld_DrawWorldLayer

The layer drawing of Fld_DrawLayer for the world map (worldMode): drawCols columns by
gridRows rows of the grid, with 15-texel tiles, the map wrapping every 256 tiles, and with
worldMode bit 7 only the cells the mask fldMap.flightMask lets through. No tile is flipped:
flip stays 0, kept in a variable as in its sibling

flip must be a u32 set once per cell: as u8 or s32 GCC folds the 0 into some of its uses. The
locals are declared in the order of retail's stack homes for the spilled ones (y, ofs, masked,
map, tiles, count, pts at sp+0x10..0x40)
================
*/
void Fld_DrawWorldLayer( fldLayer_t *rec, s32 buf, s32 layer )
{
    u32                 y;
    s32                 ofs;
    s32                 masked;
    u16                 *map;
    fldTile_t           *tiles;
    fldTile_t           *tile;
    s32                 *count;
    DVECTOR             *pts;
    DVECTOR             *p0;
    DVECTOR             *p1;
    DVECTOR             *p2;
    DVECTOR             *p3;
    POLY_FT4            *ft4;
    POLY_FT4            *top;
    POLY_FT4            *prim;
    u8                  *ft4Flag;
    u8                  *topFlag;
    quadPair_t  *entry;
    s32                 *depth;
    u8                  *mask;
    u32                 row;
    u32                 col;
    u32                 x;
    u32                 id;
    u16                 upper;
    u32                 flip;
    u8                  r;
    u8                  g;
    u8                  b;

    count = &layerQuadCounts[layer][buf];
    entry = &quadLists[layer].quads[*count];
    depth = &quadLists[layer].depths[*count];
    ft4 = &layerTilePrims[buf][0][layerTileStarts[layer][buf]];
    ft4Flag = &layerTileFlags[buf][0][layerTileStarts[layer][buf]];
    top = &layerUpperPrims[buf][0][layerUpperStarts[layer][buf]];
    topFlag = &layerUpperFlags[buf][0][layerUpperStarts[layer][buf]];
    mask = fldMap.flightMask;
    r = mapTint.r;
    g = mapTint.g;
    b = mapTint.b;
    y = rec->tileY;
    masked = worldMode & WORLDF_FLYING;
    map = rec->cells;
    tiles = rec->tiles;
    pts = rec->gridXY;
    for ( row = 0; row < gridRows; row++, y++ ) {
        x = rec->tileX;
        p0 = &pts[row * gridCols];
        p1 = p0 + 1;
        p2 = p0 + gridCols;
        p3 = p2 + 1;
        ofs = ( y & 0xFF ) * rec->cols;
        for ( col = 0; col < drawCols; col++, x++, p0++, p1++, p2++, p3++ ) {
            if ( masked && !*mask++ ) {
                continue;
            }
            id = map[ofs + ( x & 0xFF )] & 0xFFF;
            tile = &tiles[id];
            upper = tile->upper;
            flip = 0;
            if ( id && !( upper & 0x1000 ) ) {
                prim = ft4;
                prim->tpage = tile->tpage;
                prim->clut = tile->clut;
                prim->u0 = prim->u2 = tile->u;
                prim->u1 = prim->u3 = tile->u + 15;
                prim->v0 = prim->v1 = tile->v;
                prim->v2 = prim->v3 = tile->v + 15;
                prim->code = 0x2C | ( ( upper & 0x8000 ) >> 14 );
                prim->r0 = r;
                prim->g0 = g;
                prim->b0 = b;
                setTileXY4( prim, p0, p1, p2, p3 );
                ft4++;
                *ft4Flag++ = flip;
            }
            if ( upper & 0xFFF ) {
                tile = &tiles[tile->upper & 0xFFF];
                if ( ( upper & 0x6000 ) == 0x2000 ) {
                    prim = &entry->poly[buf];
                    setcode( prim, 0x2C );
                    prim->tpage = tile->tpage;
                    prim->clut = tile->clut;
                    prim->u0 = prim->u2 = tile->u;
                    prim->u1 = prim->u3 = tile->u + 15;
                    prim->v0 = prim->v1 = tile->v;
                    prim->v2 = prim->v3 = tile->v + 15;
                    prim->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    prim->r0 = r;
                    prim->g0 = g;
                    prim->b0 = b;
                    setTileXY4( prim, p0, p1, p2, p3 );
                    *depth = 0x1C0 - prim->y2;
                    if ( flip ) {
                        *depth += 0x200;
                    }
                    depth++;
                    entry++;
                    ( *count )++;
                } else if ( ( upper & 0x6000 ) == 0x4000 ) {
                    prim = top;
                    prim->tpage = tile->tpage;
                    prim->clut = tile->clut;
                    prim->u0 = prim->u2 = tile->u;
                    prim->u1 = prim->u3 = tile->u + 15;
                    prim->v0 = prim->v1 = tile->v;
                    prim->v2 = prim->v3 = tile->v + 15;
                    prim->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    prim->r0 = r;
                    prim->g0 = g;
                    prim->b0 = b;
                    setTileXY4( prim, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip | 0x80;
                } else if ( ( upper & 0x6000 ) == 0x6000 ) {
                    prim = top;
                    prim->tpage = tile->tpage;
                    prim->clut = tile->clut;
                    prim->u0 = prim->u2 = tile->u;
                    prim->u1 = prim->u3 = tile->u + 15;
                    prim->v0 = prim->v1 = tile->v;
                    prim->v2 = prim->v3 = tile->v + 15;
                    prim->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    prim->r0 = r;
                    prim->g0 = g;
                    prim->b0 = b;
                    setTileXY4( prim, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip | 0x80;
                } else {
                    prim = top;
                    prim->tpage = tile->tpage;
                    prim->clut = tile->clut;
                    prim->u0 = prim->u2 = tile->u;
                    prim->u1 = prim->u3 = tile->u + 15;
                    prim->v0 = prim->v1 = tile->v;
                    prim->v2 = prim->v3 = tile->v + 15;
                    prim->code = 0x2C | ( ( tile->upper & 0x8000 ) >> 14 );
                    prim->r0 = r;
                    prim->g0 = g;
                    prim->b0 = b;
                    setTileXY4( prim, p0, p1, p2, p3 );
                    top++;
                    *topFlag++ = flip;
                }
            }
        }
    }
    layerTileCounts[layer][buf] = ft4 - &layerTilePrims[buf][0][layerTileStarts[layer][buf]];
    layerUpperCounts[layer][buf] = top - &layerUpperPrims[buf][0][layerUpperStarts[layer][buf]];
}

/* ===== The layer grid, the windows and the layers' frame ===== */

/* Copies the screen point d into the x and y of grid vertex v (invented name, R7). Retail moves
   it as one word (lw/sw), reading d from its stack slot */
// RULE-EXCEPTION: R4, decision K: a DVECTOR copied as one word into an SVECTOR's vx, vy.
// Measured in Fld_ProjectLayer (retail 0x39C bytes): halfword assignments (v->vx = d.vx, v->vy =
// d.vy) give 0x3C0 bytes, a DVECTOR assignment 0x3B4 (lwl/lwr); with d a union of DVECTOR and
// u_long (and the vertices a union of SVECTOR and u_long) GCC keeps d in a register and builds
// it with and/or (0x3E8 bytes, sweep of 2026-11-27)
#define setVertexXY( v, d )     ( *(u_long *)&( v )->vx = *(u_long *)&( d ) )

/*
================
Fld_ProjectLayer

Projects the layer grid of a fldLayers record (gridCols columns by gridRows rows, 16 apart,
centred on viewW x viewH and moved by fineX/fineY) into the screen points at gridXY,
once after its grid word was set. With worldMode bit 7 the rows follow a sine wave
================
*/
void Fld_ProjectLayer( fldLayer_t *rec, s32 index )
{
    DVECTOR pos;
    SVECTOR *v;
    DVECTOR *sxy;
    u32     i;
    u32     j;
    s32     w;
    u32     h;
    s16     x0;

    if ( !rec->grid->dirty ) {
        return;
    }
    rec->grid->dirty = 0;
    sxy = rec->gridXY;
    v = rec->grid->pts;
    if ( worldMode ) {
        if ( worldMode & WORLDF_FLYING ) {
            w = gridCols;
            h = gridRows + 1;
            x0 = -viewW / 2 - rec->fineX;
            pos.vx = x0;
            for ( i = 0; i < h; i++ ) {
                pos.vy = -rsin( 0x400 - ( ( i * 16 - rec->fineY ) * ( 0x400 / viewRows ) >> 4 ) )
                         * viewH / 4096 + viewH / 2 - 24;
                pos.vx = x0;
                for ( j = 0; j < w; j++, v++, sxy++ ) {
                    setVertexXY( v, pos );
                    gte_ldv0( v );
                    gte_rtps();
                    pos.vx += 16;
                    gte_stsxy( sxy );
                }
            }
        } else {
            w = gridCols;
            h = gridRows + 1;
            pos.vy = -viewH / 2 - rec->fineY;
            x0 = -viewW / 2 - rec->fineX;
            pos.vx = x0;
            for ( i = 0; i < h; i++ ) {
                pos.vx = x0;
                for ( j = 0; j < w; j++, v++, sxy++ ) {
                    setVertexXY( v, pos );
                    gte_ldv0( v );
                    gte_rtps();
                    pos.vx += 16;
                    gte_stsxy( sxy );
                }
                pos.vy += 16;
            }
        }
    } else if ( !( rec->flags & LAYERF_WINDOWS ) ) {
        w = gridCols;
        h = gridRows;
        pos.vy = -viewH / 2 - rec->fineY;
        x0 = -viewW / 2 - rec->fineX;
        pos.vx = x0;
        for ( i = 0; i < h; i++ ) {
            pos.vx = x0;
            for ( j = 0; j < w; j++, v++, sxy++ ) {
                setVertexXY( v, pos );
                gte_ldv0( v );
                gte_rtps();
                pos.vx += 16;
                gte_stsxy( sxy );
            }
            pos.vy += 16;
        }
    }
}

/*
================
Fld_RedrawWindows
================
*/
void Fld_RedrawWindows( fldLayer_t *rec )
{
    rec->flags |= LAYERF_WINDOW_DIRTY;
}

/*
================
Fld_PlaceWindowGrid

Places the grid points of layer rec (frame buffer buf) under the fldWindows windows its flags
0x10000 and 0x20000 show, and draws them (Fld_DrawLayer); flags 0xC0000000 then say whether any was.
Does nothing while the geometry offset is held (RUNF_SCREEN with screenStack 13)
================
*/
void Fld_PlaceWindowGrid( fldLayer_t *rec, s32 buf )
{
    fldWindow_t *win;
    DVECTOR *pt;
    u32 w;
    u32 h;
    u32 row;
    u32 col;
    s32 x;
    s32 y;
    s32 n;

    layerQuadCounts[1][buf] = 0;
    layerTileCounts[1][buf] = 0;
    layerUpperCounts[1][buf] = 0;
    layerGlowCounts[1][buf] = 0;
    n = 0;
    if ( ( runFlags & RUNF_SCREEN ) && screenStack[screenDepth] == 13 ) {
        return;
    }
    if ( rec->flags & LAYERF_WINDOW0 ) {
        win = &fldWindows[0];
        w = win->w + 1;
        h = win->h + 1;
        y = gameSettings.screenY + win->y;
        for ( row = 0; row < h; y += 16, row++ ) {
            pt = &rec->gridXY[row * 22];
            x = gameSettings.screenX + win->x;
            for ( col = 0; col < w; col++, pt++ ) {
                pt->vx = x;
                x += 16;
                pt->vy = y;
            }
        }
        Fld_DrawLayer( rec, buf, 1 );
        n++;
        Fld_SetCullBounds();
    }
    if ( rec->flags & LAYERF_WINDOW1 ) {
        win = &fldWindows[1];
        w = win->w + 1;
        h = win->h + 1;
        y = gameSettings.screenY + win->y;
        for ( row = 0; row < h; y += 16, row++ ) {
            pt = &rec->gridXY[row * 22] + 11;
            x = gameSettings.screenX + win->x;
            for ( col = 0; col < w; col++, pt++ ) {
                pt->vx = x;
                x += 16;
                pt->vy = y;
            }
        }
        Fld_DrawLayer( rec, buf, 2 );
        n++;
        Fld_SetCullBounds();
    }
    if ( n != 0 ) {
        rec->flags |= LAYERF_DRAWN;
    } else {
        rec->flags &= ~LAYERF_DRAWN;
    }
}

/*
================
Fld_PlaceWindows

Places the outline and the box of both fldWindows windows (sizes in 16-pixel units), moved by
the screen offset of the settings, in both frame buffers
================
*/
void Fld_PlaceWindows( void )
{
    fldWindow_t   *win;
    lineF5_t        *line;
    POLY_F4         *box;
    s32             buf;
    s32             i;

    for ( buf = 0; buf < 2; buf++ ) {
        for ( i = 0; i < 2; i++ ) {
            win = &fldWindows[i];
            line = &fldWindowLines[i][buf];
            box = &fldWindowBoxes[i][buf];
            line->x0 = line->x3 = line->x4 = win->x + gameSettings.screenX;
            line->x1 = line->x2 = win->x + gameSettings.screenX + win->w * 16;
            line->y0 = line->y1 = line->y4 = win->y + gameSettings.screenY;
            line->y2 = line->y3 = win->y + gameSettings.screenY + win->h * 16;
            box->x0 = box->x2 = win->x + gameSettings.screenX;
            box->x1 = box->x3 = win->x + gameSettings.screenX + win->w * 16;
            box->y0 = box->y1 = win->y + gameSettings.screenY;
            box->y2 = box->y3 = win->y + gameSettings.screenY + win->h * 16;
        }
    }
}

/*
================
Fld_UpdateLayers

On the scratchpad stack: fades each layer of fldLayers in or out (bright, by LAYERF_FADE_OUT),
places its scroll (tileX..fineY) and, when the view has moved (Gfx_IsViewMoved, LAYERF_MOVED) or
a redraw is due for this frame buffer, draws it (Fld_DrawWorldLayer, Fld_DrawLayerGlow or
Fld_DrawLayer) and keeps its counts; then the fldWindows windows of layer 1 (Fld_PlaceWindowGrid).
Returns arg0
================
*/
s32 Fld_UpdateLayers( s32 arg0 )
{
    fldLayer_t *rec;
    s32 buf;
    s32 i;
    s32 x;
    s32 y;

    if ( !( runFlags & RUNF_BATTLE ) ) {
        savedSp = SetSp( 0x1F8003C0 );
        buf = displayState.buffer;
        if ( areaGlow != 0 ) {
            Fld_UpdateArea();
        }
        for ( rec = fldLayers, i = 0; i < fldLayerCount; i++, rec++ ) {
            if ( rec->flags & LAYERF_FADE_OUT ) {
                if ( rec->bright == 0 ) {
                    goto off;
                }
                rec->bright -= 8;
            } else if ( rec->bright < 0x80 ) {
                rec->bright += 8;
            }
            if ( rec->bright != 0 && ( rec->flags & LAYERF_DRAWN ) == LAYERF_DRAWN ) {
                x = rec->scrollX;
                if ( x < 0 ) {
                    x = rec->cols * 16 + x % ( rec->cols * 16 );
                }
                y = rec->scrollY;
                if ( y < 0 ) {
                    y = rec->rows * 16 + y % ( rec->rows * 16 );
                }
                rec->tileX = ( x + rec->srcX ) >> 4;
                rec->tileY = ( y + rec->srcY ) >> 4;
                rec->fineX = ( rec->srcX + x ) & 0xF;
                rec->fineY = ( rec->srcY + y ) & 0xF;
                if ( Gfx_IsViewMoved( rec->view ) ) {
                    if ( !( rec->flags & LAYERF_MOVED ) ) {
                        rec->flags |= LAYERF_DIRTY;
                    }
                    layerTileSize = 15;
                    rec->flags |= LAYERF_MOVED;
                } else {
                    if ( rec->flags & LAYERF_MOVED ) {
                        rec->flags |= LAYERF_DIRTY;
                    }
                    layerTileSize = 16;
                    rec->flags &= ~LAYERF_MOVED;
                }
                if ( rec->flags & ( LAYERF_DIRTY_BUF << buf ) ) {
                    Gfx_SetView( rec->view );
                    rec->flags |= 0x10 << buf;
                    Fld_ProjectLayer( rec, i );
                    if ( !( rec->flags & LAYERF_WINDOWS ) ) {
                        layerQuadCounts[i][buf] = 0;
                        layerTileCounts[i][buf] = 0;
                        layerUpperCounts[i][buf] = 0;
                        layerGlowCounts[i][buf] = 0;
                        if ( worldMode ) {
                            Fld_DrawWorldLayer( rec, buf, i );
                        } else if ( areaGlow ) {
                            Fld_DrawLayerGlow( rec, buf, i );
                        } else {
                            Fld_DrawLayer( rec, buf, i );
                        }
                        layerTileStarts[i + 1][buf] = layerTileCounts[i][buf];
                        layerUpperStarts[i + 1][buf] = layerUpperCounts[i][buf];
                        layerGlowStarts[i + 1][buf] = layerGlowCounts[i][buf];
                    }
                }
                rec->flags &= ~( LAYERF_DIRTY_BUF << buf );
            } else {
            off:
                layerQuadCounts[i][buf] = 0;
            }
            quadLists[i].count = layerQuadCounts[i][buf];
        }
        if ( fldLayers[1].flags & LAYERF_WINDOW_DIRTY ) {
            Fld_PlaceWindowGrid( &fldLayers[1], buf );
            fldLayers[1].flags &= ~( LAYERF_WINDOW_DIRTY_BUF << buf );
        }
        if ( fldLayers[1].flags & LAYERF_WINDOWS ) {
            quadLists[1].count = layerQuadCounts[1][buf];
        }
        SetSp( savedSp );
    }
    return arg0;
}

/*
================
Fld_AddWindow

Adds the outline of window i to ots[2] and its box, in the background colour of the first draw
environment, to ot (to ots[2] without one), for frame buffer buf
================
*/
void Fld_AddWindow( u_long *ot, u_long *ots, s32 buf, s32 i )
{
    lineF5_t    *line;
    POLY_F4     *box;

    line = &fldWindowLines[i][buf];
    addPrim( &ots[2], line );
    box = &fldWindowBoxes[i][buf];
    setRGB0( box, frameEnvs[0].draw.r0, frameEnvs[0].draw.g0, frameEnvs[0].draw.b0 );
    if ( ot != NULL ) {
        addPrim( ot, box );
    } else {
        addPrim( &ots[2], box );
    }
}

/*
================
Fld_AddLayers

Adds the layers of fldLayers that are lit and drawn (flags 0xC0000000) to the OT pair of their
rectangle, ot[otPair * 2] and the one after it (a primitive whose flag byte, less bit 0x80, is
set goes to the second): the textured quads of layerTilePrims last to first at entry 0x1F9, the
semi-transparent ones of layerGlowPrims at entry 1, and those of layerUpperPrims at 0x1F8 (flag
0x80) or 2. The window outlines (Fld_AddWindow) go first: the one screenEntry names, and a windowed
layer's own while windowsOn is set; without windowsOn, or with screenEntry, a windowed layer
is not drawn
================
*/
void Fld_AddLayers( u_long **ot, s32 buf )
{
    s32             i;
    fldLayer_t      *rec;
    u_long          *ots;
    u_long          *ot0;
    u_long          *ot1;
    POLY_FT4        *prim;
    u8              *flag;
    s32             j;
    s32             n;

    ots = ot[4];
    if ( screenEntry != 0 ) {
        Fld_AddWindow( NULL, ots, buf, screenEntry - 1 );
    }
    for ( rec = fldLayers, i = 0; i < fldLayerCount; i++, rec++ ) {
        if ( rec->bright == 0 || ( rec->flags & LAYERF_DRAWN ) != LAYERF_DRAWN ) {
            continue;
        }
        ot0 = ot[rec->otPair * 2];
        ot1 = ot[rec->otPair * 2 + 1];
        if ( rec->flags & LAYERF_WINDOWS ) {
            if ( windowsOn == 0 || screenEntry != 0 ) {
                continue;
            }
            if ( rec->flags & LAYERF_WINDOW0 ) {
                Fld_AddWindow( &ot0[0x1FA], ots, buf, 0 );
            }
            if ( rec->flags & LAYERF_WINDOW1 ) {
                Fld_AddWindow( &ot0[0x1FA], ots, buf, 1 );
            }
        }
        prim = &layerTilePrims[buf][0][layerTileStarts[i][buf]] + layerTileCounts[i][buf] - 1;
        flag = &layerTileFlags[buf][0][layerTileStarts[i][buf]] + layerTileCounts[i][buf] - 1;
        n = layerTileCounts[i][buf];
        for ( j = 0; j < n; j++, prim--, flag-- ) {
            if ( *flag ) {
                addPrim( &ot1[0x1F9], prim );
            } else {
                addPrim( &ot0[0x1F9], prim );
            }
        }
        n = layerGlowCounts[i][buf];
        prim = &layerGlowPrims[buf][0][layerGlowStarts[i][buf]];
        flag = &layerGlowFlags[buf][0][layerGlowStarts[i][buf]];
        for ( j = 0; j < n; j++, prim++, flag++ ) {
            if ( *flag ) {
                addPrim( &ot1[1], prim );
            } else {
                addPrim( &ot0[1], prim );
            }
        }
        n = layerUpperCounts[i][buf];
        prim = &layerUpperPrims[buf][0][layerUpperStarts[i][buf]];
        flag = &layerUpperFlags[buf][0][layerUpperStarts[i][buf]];
        for ( j = 0; j < n; j++, prim++, flag++ ) {
            if ( *flag & 0x80 ) {
                if ( *flag & 0x7F ) {
                    addPrim( &ot1[0x1F8], prim );
                } else {
                    addPrim( &ot0[0x1F8], prim );
                }
            } else {
                if ( *flag & 0x7F ) {
                    addPrim( &ot1[2], prim );
                } else {
                    addPrim( &ot0[2], prim );
                }
            }
        }
    }
}

/* ===== The view's motion ===== */

#ifdef NON_MATCHING
// NON_MATCHING: same calls and CFG. Retail forms &viewMotion.shakeX first and derives the move
// and turn pointers from it (- 0x1C, - 0xC), reads x through it, and has an 8-byte larger frame
// (a dead pseudo); s16 and s32 x/y, direct members and pointer locals tried.
// Lane 100: an fldShake_t *shake = &viewMotion.shakeX set first, with x = shake->half.step and
// shake->half.step = shake->half.step == 0 ? shake->half.start : shake->half.step - 1, gives
// retail's prologue and frame (48) and leaves 34 words: the countdown results land in v1, not v0,
// and shake gets a1 (global-alloc gives the x copy a0 first). EU has no such pointer (it bases
// everything on &viewMotion), so the pointer is US-only and not taken. The permuter (1200 s,
// best 345 of 1115) only got closer with a do { } while ( 0 ) around the second countdown.
/*
================
Fld_StepViewMotion

Steps the screen shake and moves and turns the view by viewMotion, unless RUNF_MENU on,
29 or 30 set; each change redraws (Fld_RedrawLayers)
================
*/
void Fld_StepViewMotion( void )
{
    VECTOR          *move;
    SVECTOR         *turn;
    view_t   *view;
    s32             x;
    s32             y;

    view = &fldView;
    move = &viewMotion.move;
    turn = &viewMotion.turn;
    x = viewMotion.shakeX.half.step;
    y = viewMotion.shakeY.half.step;
    if ( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    viewMotion.shakeX.half.step = x ? x - 1 : viewMotion.shakeX.half.start;
    viewMotion.shakeY.half.step = viewMotion.shakeY.half.step ? viewMotion.shakeY.half.step - 1
                                                                : viewMotion.shakeY.half.start;
    if ( ( viewMotion.shakeX.word == 0 && x != viewMotion.shakeX.half.step )
         || ( viewMotion.shakeY.word == 0 && y != viewMotion.shakeY.half.step ) ) {
        Fld_RedrawLayers( 60 );
    }
    if ( move->vx || move->vy || move->vz ) {
        Gfx_MoveView( view, move->vx, move->vy, move->vz );
        Fld_RedrawLayers( 60 );
    }
    if ( turn->vx || turn->vy || turn->vz ) {
        Gfx_TurnView( view, turn->vx, turn->vy, turn->vz );
        Fld_RedrawLayers( 60 );
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/fld_layer", Fld_StepViewMotion);
#endif

/* ===== The quad lists and the animations ===== */

/*
================
Fld_InitQuadLists

Sets up the quads of both quadLists records (marked used, empty) and the four rope lines
ropeLines, and clears the layer counts layerQuadCounts
================
*/
void Fld_InitQuadLists( void )
{
    quadPair_t  *entry;
    LINE_F2             *line;
    s32                 i;
    s32                 j;
    s32                 k;

    for ( i = 0; i < 2; i++ ) {
        layerQuadCounts[i][0] = layerQuadCounts[i][1] = 0;
        quadLists[i].used = 1;
        quadLists[i].count = 0;
        for ( j = 0; j < 256; j++ ) {
            entry = &quadLists[i].quads[j];
            for ( k = 0; k < 2; k++ ) {
                SetPolyFT4( &entry->poly[k] );
            }
        }
    }
    for ( i = 0; i < 2; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            line = &ropeLines[i][j];
            setLineF2( line );
            SetShadeTex( line, 0 );
            SetSemiTrans( line, 0 );
            line->r0 = line->g0 = line->b0 = 128;
        }
    }
}

/*
================
Fld_ResetLayerCounts

Clears the layer counts layerQuadCounts (as Fld_InitQuadLists does)
================
*/
void Fld_ResetLayerCounts( void )
{
    s32 i;

    for ( i = 0; i < 2; i++ ) {
        layerQuadCounts[i][0] = layerQuadCounts[i][1] = 0;
    }
}

/*
================
Fld_ResetAnim

Restarts anim rec: frame -1 (the next step shows frame 0) and no hold
================
*/
void Fld_ResetAnim( fldAnim_t *rec )
{
    rec->frame = -1;
    rec->hold = 0;
}

/*
================
Fld_InitAnim

Sets rec up from resource id: the four sections (none while arg2 < 0), flags with bit 0 cleared,
arg3 and 0x2000 set
================
*/
void Fld_InitAnim( fldAnim_t *rec, s32 id, s32 arg2, s32 arg3, s32 flags, s32 arg5 )
{
    animRes_t *res;

    res = Sys_GetResource( id );
    Fld_ResetAnim( rec );
    rec->resId = id;
    rec->entry = arg2;
    rec->flags = ( flags & ~1 ) | arg3 | 0x2000;
    rec->loops = arg5;
    if ( res != NULL && arg2 >= 0 ) {
        rec->entries = (fldAnimEntry_t *)&res->data[res->offsets[0]];
        rec->frames = (fldAnimFrame_t *)&res->data[res->offsets[1]];
        rec->parts = (fldAnimPart_t *)&res->data[res->offsets[2]];
        rec->cells = (fldAnimCell_t *)&res->data[res->offsets[3]];
    }
}

/*
================
Fld_ClearQuadLists

Empties both quad lists for the next frame, unless RUNF_BATTLE holds the frame
================
*/
void Fld_ClearQuadLists( void )
{
    s32 i;

    if ( !( runFlags & RUNF_BATTLE ) ) {
        for ( i = 0; i < 2; i++ ) {
            quadLists[i].count = 0;
        }
    }
}

/*
================
Fld_PlaceQuad

Places a POLY_FT4 whose corners are xy[0..3] around (x, y): through the GTE at depth z when z or
project is set (each corner becomes the translation, the point itself is fixed), else in screen
space around the screen centre and the shake. Returns the OT position: 0x1C0 minus the lower of
two edge heights
================
*/
s32 Fld_PlaceQuad( POLY_FT4 *p, DVECTOR *xy, s32 x, s32 y, s32 z, s32 dy, s32 project,
                   view_t *view )
{
    SVECTOR v;
    VECTOR  trans;
    DVECTOR top[2];
    MATRIX  m;
    s16     h;
    s32     y0;
    s32     y2;
    s32     cy;

    if ( project || z ) {
        v.vx = x;
        v.vy = y;
        v.vz = z >> 3;
        gte_ldv0( &v );
        trans.vz = view->trans.vz + z - viewZoom;
        trans.vx = xy[0].vx;
        trans.vy = xy[0].vy + dy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &p->x0 );
        trans.vx = xy[1].vx;
        trans.vy = xy[1].vy + dy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &p->x1 );
        trans.vx = xy[2].vx;
        trans.vy = xy[2].vy + dy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &p->x2 );
        trans.vx = xy[3].vx;
        trans.vy = xy[3].vy + dy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &p->x3 );
        trans.vy = xy[0].vy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &top[0] );
        trans.vy = xy[2].vy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &top[1] );
        h = top[0].vy;
        if ( top[0].vy < top[1].vy ) {
            h = top[1].vy;
        }
        return 0x1C0 - h;
    }
    // the screen centre as a short: retail adds the settings' offset and 160 before x
    v.vx = shakeOffsets[viewMotion.shakeX.half.step]
           + ( x + (s16)( gameSettings.screenX + SCREEN_CENTRE_X ) );
    v.vy = shakeOffsets[viewMotion.shakeY.half.step]
           + ( y + dy + (s16)( gameSettings.screenY + SCREEN_CENTRE_Y ) );
    p->x0 = xy[0].vx + v.vx;
    p->y0 = xy[0].vy + v.vy;
    p->x1 = xy[1].vx + v.vx;
    p->y1 = xy[1].vy + v.vy;
    p->x2 = xy[2].vx + v.vx;
    p->y2 = xy[2].vy + v.vy;
    p->x3 = xy[3].vx + v.vx;
    p->y3 = xy[3].vy + v.vy;
    y0 = xy[0].vy + y + ( cy = gameSettings.screenY + SCREEN_CENTRE_Y );
    y2 = xy[2].vy + y + cy;
    if ( y0 < y2 ) {
        y0 = y2;
    }
    return 0x1C0 - y0;
}

/*
================
Fld_PlaceLine

Fld_PlaceQuad for a LINE_F2 from xy[0] to xy[2]
================
*/
s32 Fld_PlaceLine( LINE_F2 *p, DVECTOR *xy, s32 x, s32 y, s32 z, s32 dy, s32 project,
                   view_t *view )
{
    SVECTOR v;
    VECTOR  trans;
    DVECTOR top[2];
    MATRIX  m;
    s16     h;
    s32     y0;
    s32     y2;
    s32     cy;

    if ( project || z ) {
        v.vx = x;
        v.vy = y;
        v.vz = z >> 3;
        gte_ldv0( &v );
        trans.vz = view->trans.vz + z - viewZoom;
        trans.vx = xy[0].vx;
        trans.vy = xy[0].vy + dy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &p->x0 );
        trans.vx = xy[2].vx;
        trans.vy = xy[2].vy + dy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &p->x1 );
        trans.vy = xy[0].vy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &top[0] );
        trans.vy = xy[2].vy;
        TransMatrix( &m, &trans );
        gte_SetTransMatrix( &m );
        gte_rtps();
        gte_stsxy( &top[1] );
        h = top[0].vy;
        if ( top[0].vy < top[1].vy ) {
            h = top[1].vy;
        }
        return 0x1C0 - h;
    }
    // the screen centre as a short, as in Fld_PlaceQuad
    v.vx = shakeOffsets[viewMotion.shakeX.half.step]
           + ( x + (s16)( gameSettings.screenX + SCREEN_CENTRE_X ) );
    v.vy = shakeOffsets[viewMotion.shakeY.half.step]
           + ( y + dy + (s16)( gameSettings.screenY + SCREEN_CENTRE_Y ) );
    p->x0 = xy[0].vx + v.vx;
    p->y0 = xy[0].vy + v.vy;
    p->x1 = xy[2].vx + v.vx;
    p->y1 = xy[2].vy + v.vy;
    y0 = xy[0].vy + y + ( cy = gameSettings.screenY + SCREEN_CENTRE_Y );
    y2 = xy[2].vy + y + cy;
    if ( y0 < y2 ) {
        y0 = y2;
    }
    return 0x1C0 - y0;
}

/*
================
Fld_QueueItemIcon

Queues the 12 by 12 icon of item anim->entry (its itemNames palette) as the next quad of
quadLists[n / 2], placed by Fld_PlaceQuad at the anim's pos; its depth goes 0x200 further for odd
n
================
*/
void Fld_QueueItemIcon( fldAnim_t *anim, s32 n, s32 dy, s32 project, view_t *view )
{
    quadList_t *list;
    POLY_FT4 *p;
    s32 *z;
    u16 i;
    s32 odd;
    s16 x;
    s16 y;
    s16 u;
    s16 v;

    if ( anim->flags & 0x2000 ) {
        list = &quadLists[n / 2];
        odd = n % 2;
        i = list->count;
        x = anim->pos.vx;
        y = anim->pos.vy;
        p = &list->quads[i].poly[displayState.buffer];
        z = &list->depths[i];
        setcode( p, 0x2C );
        setRGB0( p, mapTint.r, mapTint.g, mapTint.b );
        p->tpage = GetTPage( 0, 0, 0x340, 0x100 );
        p->clut = GetClut( itemNames[anim->entry]->palette * 16, 0x1F3 );
        u = anim->entry % 20 * 12;
        p->u0 = p->u2 = u;
        p->u1 = p->u3 = u + 12;
        v = anim->entry / 20 * 12;
        p->v0 = p->v1 = v;
        p->v2 = p->v3 = v + 12;
        *z = Fld_PlaceQuad( p, iconCorners, x, y, 0, dy, project, view );
        if ( odd ) {
            *z += 0x200;
        }
        list->count++;
    }
}

/*
================
Fld_RunAnim

Steps anim (its frame of its entry while the hold runs out; loops counts the rounds) and queues its
cell's quads in quadLists[depth / 2] (odd depth: 0x200 deeper); resource 900 is an item icon
(Fld_QueueItemIcon). With fixedDepth 0 or more, the quads have that depth. Up to three passes: the
anim, then copies at the fldWindows windows 1 and 2 (flags 0x4000, 0x8000). Flag 2 with a moving
view goes through the GTE; flag 4 cuts the cell into 1-pixel strips (rows or columns by |wave|) that
wave with rsin (or stripOffsets); flag 0x20 places the rope line ropeLines from grappleRope instead.
Returns 1 when loops runs out (or the hold is 0x8000)
================
*/
s32 Fld_RunAnim( fldAnim_t *anim, s32 y, s32 fixedDepth, view_t *view )
{
    s32                 amp;
    s32                 count;
    s32                 n;
    s32                 pass;
    s32                 half;
    s32                 orig;
    fldAnimFrame_t      *rec;
    fldAnimPart_t       *part;
    fldAnimCell_t       *cell;
    fldAnimCell_t       *cell0;
    quadList_t       *list;
    quadPair_t  *entry;
    s16                 project;
    s16                 f2;
    s16                 f1;
    s16                 f8;
    s16                 f20;
    s16                 dir;
    s16                 f100;
    s16                 f200;
    s16                 f400;
    s16                 f800;
    view_t       *cur;
    fldWindow_t       *w;
    s16                 x;
    s16                 yy;
    s16                 z;
    u16                 flags;
    fldAnimEntry_t *e;
    s32                 *depth;
    s32                 i;
    s32                 j;
    s32                 sx;
    s32                 sy;
    s32                 a;
    POLY_FT4            *poly;
    DVECTOR             *c0;
    DVECTOR             *c1;
    DVECTOR             *c2;
    DVECTOR             *c3;
    DVECTOR             xy[4];
    // R36: declared, unused; EU (cdk) keeps the same 0x10 (make eucheck: source)
    VECTOR              vec;
    SVECTOR             sv[4];

    if ( view != NULL ) {
        cur = view;
    } else {
        cur = &fldView;
    }
    project = 0;
    if ( Gfx_IsViewMoved( cur )
         || ( viewMotion.shakeX.half.start | viewMotion.shakeY.half.start ) != 0
         || fixedDepth != -1 || viewZoom != 0 ) {
        project = 1;
    }
    n = anim->depth;
    orig = n;
    if ( anim->resId == 900 ) {
        Fld_QueueItemIcon( anim, n, y, project, cur );
        return 0;
    }
    e = &anim->entries[anim->entry];
    if ( anim->hold == 0 ) {
        if ( ++anim->frame >= e->count ) {
            anim->frame = 0;
            if ( anim->loops != 0 && --anim->loops == 0 ) {
                return 1;
            }
        }
        rec = &anim->frames[e->first + anim->frame];
        if ( rec->part != 0xFFFF ) {
            part = &anim->parts[rec->part];
            cell = &anim->cells[part->cell];
        }
        anim->hold = rec->hold;
    } else {
        rec = &anim->frames[e->first + anim->frame];
        if ( rec->part != 0xFFFF ) {
            part = &anim->parts[rec->part];
            cell = &anim->cells[part->cell];
        }
    }
    x = anim->pos.vx;
    yy = anim->pos.vy;
    z = anim->pos.vz;
    flags = anim->flags;
    f2 = flags & 2;
    f1 = flags & 1;
    f8 = flags & 8;
    f20 = flags & 0x20;
    f100 = flags & 0x100;
    f200 = flags & 0x200;
    f400 = flags & 0x400;
    f800 = flags & 0x800;
    for ( pass = 0; pass < 3; pass++ ) {
        if ( pass == 1 ) {
            if ( !( anim->flags & 0x4000 ) ) {
                continue;
            }
        } else if ( pass == 2 ) {
            if ( !( anim->flags & 0x8000 ) ) {
                continue;
            }
        }
        if ( pass != 0 ) {
            cell = cell0;
            n = 2;
            w = &fldWindows[pass - 1];
            x = w->actorX;
            yy = w->actorY;
            z = anim->pos.vz;
            if ( orig & 1 ) {
                n = 3;
            }
            project = 0;
        } else {
            cell0 = cell;
            if ( !( anim->flags & 0x2000 ) ) {
                continue;
            }
        }
        half = n / 2;
        n %= 2;
        list = &quadLists[half];
        entry = &list->quads[list->count];
        depth = &list->depths[list->count];
        if ( view != NULL ) {
            sx = cur->scale.vx;
            if ( f1 ) {
                sx = -sx;
            }
            sy = cur->scale.vy;
        } else {
            sx = 0x1000;
            if ( f1 ) {
                sx = -0x1000;
            }
            sy = 0x1000;
        }
        if ( rec->part == 0xFFFF ) {
            count = 0;
        } else if ( ( flags & 4 ) ) {
            dir = abs( anim->wave );
            if ( anim->wave >= 0 ) {
                count = cell->h;
            } else {
                count = cell->w;
            }
            amp = anim->waveMax <= anim->waveLevel / 3 ? anim->waveMax : anim->waveLevel / 3;
            if ( anim == &gameState.player->anim && gameState.player->invisible == 2 ) {
                count = 0;
            }
        } else {
            count = part->firstCell;
        }
        for ( i = 0; i < count; i++, entry++, depth++ ) {
            poly = &entry->poly[displayState.buffer];
            if ( ( cell->flags & 2 ) || ( flags & 0x10 ) ) {
                setcode( poly, 0x2E );
            } else {
                setcode( poly, 0x2C );
            }
            if ( f800 ) {
                poly->r0 = poly->g0 = poly->b0 = 0x50;
            } else if ( f8 ) {
                setRGB0( poly, anim->r, anim->g, anim->b );
            } else {
                setRGB0( poly, mapTint.r, mapTint.g, mapTint.b );
            }
            if ( anim->resId >= 104 && anim->resId <= 106 ) {
                if ( ( flags & 0x10 ) ) {
                    poly->tpage = GetTPage( 1, 1, 0x140, 0x100 );
                } else {
                    poly->tpage = GetTPage( 1, 0, 0x140, 0x100 );
                }
                poly->clut = GetClut( 0, 0x1EB );
                poly->u0 = poly->u2 = 0;
                poly->u1 = poly->u3 = cell->w;
                poly->v0 = poly->v1 = 0;
                poly->v2 = poly->v3 = cell->h;
            } else {
                if ( ( flags & 0x10 ) ) {
                    poly->tpage = ( cell->tpage & ~0x60 ) | 0x20;
                } else {
                    poly->tpage = cell->tpage;
                }
                poly->clut = cell->clut;
                poly->u0 = poly->u2 = cell->u;
                poly->u1 = poly->u3 = cell->u + cell->w;
                poly->v0 = poly->v1 = cell->v;
                poly->v2 = poly->v3 = cell->v + cell->h;
            }
            c0 = &cell->corners[0];
            c1 = &cell->corners[1];
            c2 = &cell->corners[2];
            c3 = &cell->corners[3];
            if ( f2 && project ) {
                Gfx_SetViewOwnScale( cur );
                sv[0].vx = x + ( ( cell->corners[0].vx * sx ) >> 12 );
                sv[1].vx = x + ( ( cell->corners[1].vx * sx ) >> 12 );
                sv[2].vx = x + ( ( cell->corners[2].vx * sx ) >> 12 );
                sv[0].vy = yy + ( ( cell->corners[0].vy * sy ) >> 12 );
                sv[1].vy = yy + ( ( cell->corners[1].vy * sy ) >> 12 );
                sv[2].vy = yy + ( ( cell->corners[2].vy * sy ) >> 12 );
                sv[0].vz = sv[1].vz = sv[2].vz = y;
                gte_ldv3( &sv[0], &sv[1], &sv[2] );
                gte_rtpt();
                sv[3].vx = x + ( ( cell->corners[3].vx * sx ) >> 12 );
                sv[3].vy = yy + ( ( cell->corners[3].vy * sy ) >> 12 );
                sv[3].vz = y;
                gte_stsxy3_ft4( poly );
                gte_ldv0( &sv[3] );
                gte_rtps();
                *depth = n ? 0x3F7 : 0x1F7;
                if ( pass ) {
                    *depth += pass << 11;
                }
                gte_stsxy( &poly->x3 );
            } else {
                if ( ( flags & 4 ) ) {
                    switch ( dir ) {
                    case 0:
                        poly->v2 = poly->v3 = poly->v0 + i;
                        poly->v0 = poly->v1 = poly->v0 + i;
                        xy[0].vy = xy[1].vy = ( ( c0->vy + i ) * sy ) >> 12;
                        xy[2].vy = xy[3].vy = ( ( c0->vy + ( i + 1 ) ) * sy ) >> 12;
                        a = rsin( ( ( frameTimer.vsyncs * 4 + i * 4 ) & 0xFFF ) << 5 )
                            * ( amp & 0xFF ) / 4096;
                        xy[0].vx = ( ( c0->vx + a + anim->waveLevel / 4 ) * sx ) >> 12;
                        xy[1].vx = ( ( c1->vx + a - anim->waveLevel / 4 ) * sx ) >> 12;
                        xy[2].vx = ( ( c2->vx + a + anim->waveLevel / 4 ) * sx ) >> 12;
                        xy[3].vx = ( ( c3->vx + a - anim->waveLevel / 4 ) * sx ) >> 12;
                        break;
                    case 1:
                        poly->v2 = poly->v3 = poly->v0 + i;
                        poly->v0 = poly->v1 = poly->v0 + i;
                        xy[0].vy = xy[1].vy = ( ( c0->vy + i ) * sy ) >> 12;
                        xy[2].vy = xy[3].vy = ( ( c0->vy + ( i + 1 ) ) * sy ) >> 12;
                        if ( i & 1 ) {
                            a = rsin( ( ( frameTimer.vsyncs * 4 + i * 4 ) & 0xFFF ) << 5 )
                                * ( amp & 0xFF ) / 4096;
                        } else {
                            a = -rsin( ( ( frameTimer.vsyncs * 4 + i * 4 ) & 0xFFF ) << 5 )
                                * ( amp & 0xFF ) / 4096;
                        }
                        xy[0].vx = ( ( c0->vx + a + anim->waveLevel / 4 ) * sx ) >> 12;
                        xy[1].vx = ( ( c1->vx + a - anim->waveLevel / 4 ) * sx ) >> 12;
                        xy[2].vx = ( ( c2->vx + a + anim->waveLevel / 4 ) * sx ) >> 12;
                        xy[3].vx = ( ( c3->vx + a - anim->waveLevel / 4 ) * sx ) >> 12;
                        break;
                    case 2:
                        amp = anim->waveLevel / 3;
                        poly->u1 = poly->u3 = poly->u0 + i;
                        poly->u0 = poly->u2 = poly->u0 + i;
                        xy[0].vx = xy[2].vx = ( ( c0->vx + i ) * sx ) >> 12;
                        xy[1].vx = xy[3].vx = ( ( c0->vx + ( i + 1 ) ) * sx ) >> 12;
                        a = rsin( ( ( frameTimer.vsyncs * 4 + i * 4 ) & 0xFFF ) << 5 )
                            * ( amp & 0xFF ) / 4096;
                        xy[0].vy = ( ( c0->vy + a + anim->waveLevel / 4 ) * sy ) >> 12;
                        xy[1].vy = ( ( c1->vy + a + anim->waveLevel / 4 ) * sy ) >> 12;
                        xy[2].vy = ( ( c2->vy + a - anim->waveLevel / 4 ) * sy ) >> 12;
                        xy[3].vy = ( ( c3->vy + a - anim->waveLevel / 4 ) * sy ) >> 12;
                        break;
                    case 3:
                        poly->u1 = poly->u3 = poly->u0 + i;
                        poly->u0 = poly->u2 = poly->u0 + i;
                        xy[0].vx = xy[2].vx = ( ( c0->vx + i ) * sx ) >> 12;
                        xy[1].vx = xy[3].vx = ( ( c0->vx + ( i + 1 ) ) * sx ) >> 12;
                        a = stripOffsets[i] * 2;
                        if ( a < -0x400 ) {
                            a = -0x400;
                        }
                        amp = stripOffsets[i] / 3;
                        if ( amp < -0x400 ) {
                            amp = -0x400;
                        }
                        xy[0].vy = ( ( c0->vy + a ) * sy ) >> 12;
                        xy[1].vy = ( ( c1->vy + a ) * sy ) >> 12;
                        xy[2].vy = ( ( c2->vy + amp ) * sy ) >> 12;
                        xy[3].vy = ( ( c3->vy + amp ) * sy ) >> 12;
                        break;
                    }
                    *depth = Fld_PlaceQuad( poly, xy, x, yy, z, y, project, cur );
                    if ( n ) {
                        *depth += 0x200;
                    }
                    if ( pass ) {
                        *depth += pass << 11;
                    }
                } else if ( f20 ) {
                    setLineF2( &ropeLines[half][displayState.buffer] );
                    xy[0].vx = ( grappleRope.x * sx ) >> 12;
                    xy[2].vx = ( grappleRope.w * sx ) >> 12;
                    xy[0].vy = ( grappleRope.y * sy ) >> 12;
                    xy[2].vy = ( grappleRope.h * sy ) >> 12;
                    ropeDepth[half] = Fld_PlaceLine( &ropeLines[half][displayState.buffer], xy, x,
                                                      yy, z, y, project, cur );
                    if ( n ) {
                        ropeDepth[half] += 0x200;
                    }
                    ropePending[half]++;
                    break;
                } else {
                    xy[0].vx = ( c0->vx * sx ) >> 12;
                    xy[1].vx = ( c1->vx * sx ) >> 12;
                    xy[2].vx = ( c2->vx * sx ) >> 12;
                    xy[3].vx = ( c3->vx * sx ) >> 12;
                    xy[0].vy = ( c0->vy * sy ) >> 12;
                    xy[1].vy = ( c1->vy * sy ) >> 12;
                    xy[2].vy = ( c2->vy * sy ) >> 12;
                    xy[3].vy = ( c3->vy * sy ) >> 12;
                    *depth = Fld_PlaceQuad( poly, xy, x, yy, z, y, project, cur );
                    if ( f2 || f100 ) {
                        *depth = n ? 0x3F7 : 0x1F7;
                    } else if ( n ) {
                        *depth += 0x200;
                    }
                    if ( pass ) {
                        *depth += pass << 11;
                    }
                }
                if ( i > 0 ) {
                    if ( *depth < depth[-1] ) {
                        for ( j = 1; j <= i; j++ ) {
                            depth[-j] = *depth;
                        }
                    } else {
                        *depth = depth[-1];
                    }
                }
            }
            if ( fixedDepth >= 0 ) {
                *depth = fixedDepth;
            }
            if ( f200 ) {
                *depth = -2;
            }
            if ( f400 ) {
                *depth = -3 - n;
            }
            if ( f100 ) {
                *depth -= 1;
            }
            list->count++;
            if ( !( flags & 4 ) ) {
                cell++;
            }
        }
    }
    if ( anim->hold == 0x8000 && anim->loops != 0 && --anim->loops == 0 ) {
        return 1;
    }
    if ( anim->hold != 0 && anim->hold != 0x8000 ) {
        anim->hold--;
    }
    return 0;
}

/*
================
Fld_AddQuadLists

Links the frame's quads of both quadLists records into main()'s OTs (ot[2 * i], ot[2 * i + 1]
by the depth's 0x200 bit; -2 to ot[4][3], -4 and -3 to ot[4][8..9]); depths with 0x800 or 0x1000
clip to fldWindows window 1 or 2 through a DR_AREA, and the record's draw area comes first. A
pending ropeLines line goes in at ropeDepth's depth
================
*/
void Fld_AddQuadLists( u_long **ot, s32 buf )
{
    s32                 i;
    quadPair_t  *entry;
    s32                 *depth;
    u_long              *top;
    quadList_t       *rec;
    DR_AREA             *area;
    POLY_FT4            *poly;
    u_long              *ot0;
    u_long              *ot1;
    fldWindow_t       *w;
    RECT                rect;
    s32                 j;
    s32                 z;
    s32                 win;

    if ( runFlags & RUNF_BATTLE ) {
        return;
    }
    area = quadAreas[buf];
    for ( i = 0, rec = quadLists; i < 2; i++, rec++ ) {
        entry = rec->quads;
        depth = rec->depths;
        top = ot[4];
        ot0 = ot[i * 2];
        ot1 = ot[i * 2 + 1];
        if ( ( fldLayers[i].flags & LAYERF_WINDOWS ) && windowsOn == 0 ) {
            continue;
        }
        if ( viewClip.state == VIEWCLIP_OFF ) {
            rect.x = gameSettings.screenX;
            rect.y = gameSettings.screenY + displayState.buffer * gameSettings.screenH;
            rect.w = gameSettings.screenW;
            rect.h = gameSettings.screenH;
            Gfx_ClipToScreen( &rect );
            SetDrawArea( area, &rect );
            addPrim( &ot0[2], area );
            area++;
            SetDrawArea( area, &rect );
            addPrim( &ot1[2], area );
            area++;
        }
        if ( ropePending[i] != 0 ) {
            if ( ropeDepth[i] >= 0x200 ) {
                ropeDepth[i] -= 0x200;
                if ( ropeDepth[i] >= 0 && ropeDepth[i] < 0x200 ) {
                    addPrim( &ot1[ropeDepth[i]], &ropeLines[i][buf] );
                }
            } else if ( ropeDepth[i] >= 0 ) {
                addPrim( &ot0[ropeDepth[i]], &ropeLines[i][buf] );
            }
            ropePending[i] = 0;
        }
        for ( j = 0; j < rec->count; j++, entry++, depth++ ) {
            if ( *depth == -1 ) {
                continue;
            }
            z = *depth;
            poly = &entry->poly[buf];
            if ( z >= 0x1000 ) {
                z -= 0x1000;
                win = 2;
            } else {
                win = 0;
                if ( z >= 0x800 ) {
                    z -= 0x800;
                    win = 1;
                }
            }
            if ( win != 0 ) {
                w = &fldWindows[win - 1];
                rect.x = w->x + gameSettings.screenX + 1;
                rect.y = gameSettings.screenY + ( w->y + buf * gameSettings.screenH ) + 1;
                rect.w = w->w * 16 - 1;
                rect.h = w->h * 16 - 1;
                Gfx_ClipToScreen( &rect );
                SetDrawArea( area, &rect );
            }
            if ( z >= 0x200 ) {
                z -= 0x200;
                if ( z >= 0 && z < 0x200 ) {
                    addPrim( &ot1[z], poly );
                    if ( win != 0 ) {
                        addPrim( &ot1[z], area );
                        area++;
                    }
                }
            } else if ( z >= 0 ) {
                addPrim( &ot0[z], poly );
                if ( win != 0 ) {
                    addPrim( &ot0[z], area );
                    area++;
                }
            } else if ( z == -2 ) {
                addPrim( &top[3], poly );
            } else if ( z == -4 || z == -3 ) {
                addPrim( &top[12 + z], poly );
            }
        }
    }
}

/* ===== The fades ===== */

/*
================
Gfx_InitFade

Sets up the fade's two tiles over the screen rect of the settings
================
*/
void Gfx_InitFade( void )
{
    TILE    *tile;
    s32     i;

    screenFade.mode = 0;
    for ( i = 0; i < 2; i++ ) {
        tile = &screenFade.tiles[i];
        SetTile( tile );
        setSemiTrans( tile, 1 );
        tile->x0 = gameSettings.screenX;
        tile->y0 = gameSettings.screenY;
        tile->w = gameSettings.screenW;
        tile->h = gameSettings.screenH;
    }
}

/*
================
Gfx_StartFade

Starts one of the two preset fades: 0 takes the colour from 0 to 255, 1 from 255 to 0
================
*/
void Gfx_StartFade( s32 mode )
{
    switch ( mode ) {
    case 0:
        screenFade.mode = 1;
        screenFade.abr = 2;
        screenFade.r = screenFade.g = screenFade.b = 0;
        screenFade.rTo = screenFade.gTo = screenFade.bTo = 255;
        break;
    case 1:
        screenFade.mode = 2;
        screenFade.abr = 2;
        screenFade.speed = 4;
        screenFade.r = screenFade.g = screenFade.b = 255;
        screenFade.rTo = screenFade.gTo = screenFade.bTo = 0;
        break;
    }
    screenFade.speed = 4;
}

/*
================
Gfx_SetFade

Starts a fade from the colour (arg0, arg1, arg2) to (arg3, arg4, arg5); the sign of arg7 picks
the kind (see Gfx_StartFade), its size goes to speed
================
*/
void Gfx_SetFade( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                  s32 arg7 )
{
    if ( arg7 != 0 ) {
        screenFade.mode = ( arg7 > 0 ) ? 0x101 : 0x201;
    } else {
        screenFade.mode = 0;
    }
    screenFade.abr = arg6;
    screenFade.speed = abs( arg7 );
    screenFade.r = arg0;
    screenFade.g = arg1;
    screenFade.b = arg2;
    screenFade.rTo = arg3;
    screenFade.gTo = arg4;
    screenFade.bTo = arg5;
}

/*
================
Gfx_IsFading

1 while the screen fade still moves its colour (mode set, below the + 0x80 of a held fade)
================
*/
s32 Gfx_IsFading( void )
{
    s32 ret = 0;

    if ( screenFade.mode != 0 ) {
        ret = ( screenFade.mode & 0xFF ) < 0x80;
    }
    return ret;
}

/*
================
Gfx_RunFades

Steps the fades one frame and draws the screen fade into ot: screenFade moves its colour to its
target (1 up, 2 down, 0x101, 0x201 either way; then 1 and 0x101 hold, the others end), the
colour fade mapTint (holding frames frames, then the colours of the current rectangle) and
viewClip
================
*/
void Gfx_RunFades( u_long *ot, s32 buf )
{
    TILE *tile;

    if ( screenFade.mode != 0 && !( runFlags & RUNF_FIELD_HELD ) ) {
        switch ( screenFade.mode ) {
        case 1:
            STEP_UP( screenFade.r, screenFade.rTo, screenFade.speed * frameStep );
            STEP_UP( screenFade.g, screenFade.gTo, screenFade.speed * frameStep );
            STEP_UP( screenFade.b, screenFade.bTo, screenFade.speed * frameStep );
            if ( screenFade.r == screenFade.rTo && screenFade.g == screenFade.gTo
                 && screenFade.b == screenFade.bTo ) {
                screenFade.mode += 0x80;
            }
            break;
        case 2:
            STEP_DOWN( screenFade.r, screenFade.rTo, screenFade.speed * frameStep );
            STEP_DOWN( screenFade.g, screenFade.gTo, screenFade.speed * frameStep );
            STEP_DOWN( screenFade.b, screenFade.bTo, screenFade.speed * frameStep );
            if ( screenFade.r == screenFade.rTo && screenFade.g == screenFade.gTo
                 && screenFade.b == screenFade.bTo ) {
                screenFade.mode = 0;
            }
            break;
        case 0x101:
        case 0x201:
            STEP_DOWN( screenFade.r, screenFade.rTo, screenFade.speed * frameStep );
            STEP_UP( screenFade.r, screenFade.rTo, screenFade.speed * frameStep );
            STEP_DOWN( screenFade.g, screenFade.gTo, screenFade.speed * frameStep );
            STEP_UP( screenFade.g, screenFade.gTo, screenFade.speed * frameStep );
            STEP_DOWN( screenFade.b, screenFade.bTo, screenFade.speed * frameStep );
            STEP_UP( screenFade.b, screenFade.bTo, screenFade.speed * frameStep );
            if ( screenFade.r == screenFade.rTo && screenFade.g == screenFade.gTo
                 && screenFade.b == screenFade.bTo ) {
                if ( screenFade.mode == 0x201 ) {
                    screenFade.mode = 0;
                } else {
                    screenFade.mode += 0x80;
                }
            }
            break;
        }
        tile = &screenFade.tiles[buf];
        setRGB0( tile, screenFade.r, screenFade.g, screenFade.b );
        AddPrim( ot, tile );
        SetDrawMode( &screenFade.modes[buf], 0, 0, GetTPage( 0, screenFade.abr, 0, 0 ),
                     &noTexWindow );
        AddPrim( ot, &screenFade.modes[buf] );
    }
    if ( runFlags & ( RUNF_BATTLE | RUNF_MENU ) ) {
        return;
    }
    if ( mapTint.on == 1 ) {
        STEP_DOWN( mapTint.r, mapTint.rTo, mapTint.step );
        STEP_UP( mapTint.r, mapTint.rTo, mapTint.step );
        STEP_DOWN( mapTint.g, mapTint.gTo, mapTint.step );
        STEP_UP( mapTint.g, mapTint.gTo, mapTint.step );
        STEP_DOWN( mapTint.b, mapTint.bTo, mapTint.step );
        STEP_UP( mapTint.b, mapTint.bTo, mapTint.step );
        if ( mapTint.frames > 0 ) {
            if ( --mapTint.frames == 0 ) {
                mapTint.rTo = Fld_GetRect( currentRect )->tintR;
                mapTint.gTo = Fld_GetRect( currentRect )->tintG;
                mapTint.bTo = Fld_GetRect( currentRect )->tintB;
            }
        } else if ( mapTint.r == mapTint.rTo && mapTint.g == mapTint.gTo
                    && mapTint.b == mapTint.bTo ) {
            mapTint.on = 0;
        }
        Fld_RedrawLayers( 3 );
    }
    switch ( viewClip.state ) {
    case VIEWCLIP_STEP:
    case VIEWCLIP_STEP_OFF:
        STEP_DOWN( viewClip.w, viewClip.wTo, viewClip.step );
        STEP_UP( viewClip.w, viewClip.wTo, viewClip.step );
        STEP_DOWN( viewClip.h, viewClip.hTo, viewClip.step );
        STEP_UP( viewClip.h, viewClip.hTo, viewClip.step );
        if ( viewClip.w == viewClip.wTo && viewClip.h == viewClip.hTo ) {
            viewClip.state = ( viewClip.state == VIEWCLIP_STEP ) ? VIEWCLIP_HELD : VIEWCLIP_OFF;
        }
        break;
    case VIEWCLIP_HELD:
        break;
    }
}

/* ===== The draw areas ===== */

/*
================
Gfx_ClipToScreen

Clips rect r to the screen drawAreas[0]
================
*/
void Gfx_ClipToScreen( RECT *r )
{
    if ( r->x < drawAreas[0].x ) {
        r->w -= drawAreas[0].x - r->x;
        r->x = drawAreas[0].x;
    }
    if ( r->x + r->w > drawAreas[0].x + drawAreas[0].w ) {
        r->w -= ( r->x + r->w ) - ( drawAreas[0].x + drawAreas[0].w );
    }
    if ( r->y < drawAreas[0].y ) {
        r->h -= drawAreas[0].y - r->y;
        r->y = drawAreas[0].y;
    }
    if ( r->y + r->h > drawAreas[0].y + drawAreas[0].h ) {
        r->h -= ( r->y + r->h ) - ( drawAreas[0].y + drawAreas[0].h );
    }
}

/*
================
Gfx_AddDrawArea

Adds the draw area of frame buffer i to the ordering table entry ot: while viewClip is set
(and RUNF_BATTLE clear), the window drawAreas[1] of its size, centred on the view's
offset in the settings' screen place and clipped to the screen; else the screen
================
*/
void Gfx_AddDrawArea( u_long *ot, s32 i )
{
    RECT    *screen;
    RECT    *win;
    s16     sh;
    s16     sw;
    s16     x;
    s16     w;
    s16     h;
    s16     y;

    screen = drawAreas;
    sh = gameSettings.screenH - 8;
    sw = gameSettings.screenW;
    x = gameSettings.screenX;
    y = gameSettings.screenY + 8 + gameSettings.screenH * i;
    win = &screen[1];
    w = viewClip.w;
    h = viewClip.h;
    if ( viewClip.state != VIEWCLIP_OFF && !( runFlags & RUNF_BATTLE ) ) {
        setRECT( win, x + ( gameState.player->anim.pos.vx + sw / 2 ) - w / 2,
                 y + ( gameState.player->anim.pos.vy - 16 + sh / 2 ) - h / 2, w, h );
        Gfx_ClipToScreen( win );
        SetDrawArea( &drawAreaPrims[i], win );
    } else {
        SetDrawArea( &drawAreaPrims[i], screen );
    }
    addPrim( ot, &drawAreaPrims[i] );
}

/*
================
Gfx_AddScreenArea

Adds draw area i (the screen, drawAreas[0]) to the ordering table entry ot
================
*/
void Gfx_AddScreenArea( u_long *ot, s32 i )
{
    DR_AREA *area;

    area = &screenAreaPrims[i];
    SetDrawArea( area, &drawAreas[0] );
    addPrim( ot, area );
}

/* ===== The place name ===== */

/*
================
Fld_DrawPlaceName

Shows the place name of the actor placeActor - 1 the leader stands in (placeNames by its
definition's altAnim; fld_script sets placeActor) under the player: drawn once into VRAM by
Menu_DrawText, then a sprite rising with placeNameRise, into ot. Off while flightView[2] is set
or in a battle or on a menu screen
================
*/
void Fld_DrawPlaceName( u_long *ot, s32 buf )
{
    fldPlayer_t *pl;
    SPRT *sprt;
    DR_MODE *mode;

    if ( flightView[2] != 0 || ( runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) ) {
        placeActor = 0;
        return;
    }
    if ( gameState.player->escape == 0 && placeActor != 0 ) {
        if ( placeActor > 0 ) {
            placeNameW = Menu_DrawText(
                (u8 *)placeNames[Fld_GetActor( placeActor - 1 )->def->altAnim], 320, 500, 15, 0,
                textColour | 0x300 );
            placeActor = -placeActor;
        }
        if ( placeNameRise != 0 && placeNameRise < 56 ) {
            placeNameRise++;
        }
        sprt = &placeNameSprts[buf];
        pl = gameState.player;
        SetSprt( sprt );
        SetShadeTex( sprt, 1 );
        SetSemiTrans( sprt, 0 );
        sprt->u0 = 0;
        sprt->v0 = 0xF4;
        sprt->h = 12;
        sprt->w = placeNameW;
        sprt->x0 = gameSettings.screenX + ( pl->anim.pos.vx + viewW / 2 - placeNameW / 2 );
        sprt->y0 = gameSettings.screenY + ( pl->anim.pos.vy + viewH / 2 + 12 )
                   - placeNameRise / 2;
        sprt->clut = GetClut( 0x3C0, 0x10F );
        addPrim( ot, sprt );
        mode = &placeNameModes[buf];
        SetDrawMode( mode, 0, 0, GetTPage( 0, 1, 0x140, 0x100 ), &noTexWindow );
        addPrim( ot, mode );
    }
}
