// sys_res.c -- resuming the field after a menu or a battle, running OPENING.EXE, and the resources
// with their fixed buffers (Sys_GetResource)
// Starts at file offset 0x13CAC of WILDARMS.EXE, formerly the start of 13CAC.c: split from
// fld_layer.c in lane 135. Its own start is a unit boundary; the cut behind it is a group boundary,
// see reports/units.md, section 11; the file name is invented (R7).

#define WON_MAP_AS_MEMBER    /* decision R: see btl_state.h */
#define SCRIPT_BLOCK_AS_EXT       /* decision R: see game_state.h */
#include "common.h"
#include "main/main.h"

#include <libapi.h>
#include <memory.h>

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

// .sbss commons: defined here, so this unit reaches them through $gp
void *lastResource;
s32 mapImagesEnd;
s32 lastMapResource;
s32 lastMapResourceEntry;
s16 partySize;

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

INCLUDE_ASM("asm/main/nonmatchings/sys_res", Sys_ExecOpening);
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
