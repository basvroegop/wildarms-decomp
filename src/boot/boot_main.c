// boot_main.c -- the boot program: the two logos, the positions of the game's files, and the start
// of the next program
// SYSTEM.CNF starts this program. It shows "Sony Computer Entertainment America Presents" and
// Media.Vision's logo while it looks up the CD position of every file of the game for WILDARMS.EXE
// (the table at 0x80011020), writes the setting bytes at 0x80011018, and then starts OPENING.EXE,
// or WILDARMS.EXE with START held, through LoadExec.
// Main's sys_init (the system start-up and shut-down) is linked right after it. This file's .sdata
// has the layout of sys_main's. The small functions at its start stand in for main's functions;
// those that the units it shares with main call carry main's names (reports/units.md, section 9).
// Starts at file offset 0x8F70 of SCUS_946.08, formerly 8F70.c; the file name is invented (R7).

#include "common.h"
#include <libapi.h>
#include <strings.h>
#include <memory.h>
#include "boot/boot_main.h"

// .sdata, in the order and with the values of sys_main's .sdata in main. The strings are named
// arrays: the .data (still assembly) points at them. Only lzRing, bootSettings, noTexWindow and
// cdDevice have users in this program; D_80034794 has none in main either
u8              *lzRing = (u8 *)0x80010000;
bootSettings_t   *bootSettings = (bootSettings_t *)0x80011018;
RECT            noTexWindow = { 0, 0, 0, 0 };
s32             D_80034794 = 0;
textSpacing_t   textSpacing = { 8, 10 };
s32             textColour = 1;
s32             dimTextColour = 6;
char            emptyString[] = "";
char            *emptyText = emptyString;
char            binExt[] = ".BIN";
char            adrExt[] = ".ADR";
char            ovrExt[] = ".OVR";
char            cdDevice[] = "cdrom:";

u8                  sysFlags;     /* .sbss commons: this unit reaches them through $gp */
u8                  demoMode;
s32                 D_80034860;
bootFile_t       *nextBootFile;
s32                 bootFilesDone;
s32                 *nextFileLoc;
s32                 presentsBright;
s32                 logoFade;
s32                 logoHalfHeight;
s32                 presentsTime;
s32                 bootFrames;
u32                 padHeldLast;
s32                 curveSpeed;
s32                 logoTime;
u32                 padPressed;
u32                 padHeld;

/* ===== The stand-ins for main's functions ===== */

/*
================
Fld_GetArea

Stands in for main's Fld_GetArea: none
================
*/
s32 Fld_GetArea( void )
{
    return -1;
}

/*
================
Fld_RequestReload

Stands in for main's Fld_RequestReload
================
*/
void Fld_RequestReload( void )
{
}

/*
================
Fld_ReloadMap

Stands in for main's Fld_ReloadMap
================
*/
void Fld_ReloadMap( void )
{
}

/*
================
Sys_InitPads

Stands in for main's Sys_InitPads
================
*/
void Sys_InitPads( void )
{
}

/*
================
Sys_StopPads

Stands in for main's Sys_StopPads
================
*/
void Sys_StopPads( void )
{
}

/*
================
Sys_GetResource

Stands in for main's Sys_GetResource: no buffer
================
*/
void *Sys_GetResource( s32 id )
{
    return NULL;
}

/* ===== The screen ===== */

/*
================
Gfx_InitDisplay

Sets up the environments of the two buffers (both the whole screen: 640x480, interlaced) and clears
VRAM
================
*/
void Gfx_InitDisplay( void )
{
    SetDefDrawEnv( &frameEnvs[0].draw, 0, 0, BOOT_SCREEN_W, BOOT_SCREEN_H );
    SetDefDrawEnv( &frameEnvs[1].draw, 0, 0, BOOT_SCREEN_W, BOOT_SCREEN_H );
    SetDefDispEnv( &frameEnvs[0].disp, 0, 0, BOOT_SCREEN_W, BOOT_SCREEN_H );
    SetDefDispEnv( &frameEnvs[1].disp, 0, 0, BOOT_SCREEN_W, BOOT_SCREEN_H );
    frameEnvs[0].draw.dtd = frameEnvs[1].draw.dtd = 1;
    frameEnvs[0].draw.dfe = frameEnvs[1].draw.dfe = 0;
    frameEnvs[0].draw.isbg = frameEnvs[1].draw.isbg = 1;
    frameEnvs[0].disp.isinter = frameEnvs[1].disp.isinter = 1;
    Sys_ClearVram();
}

/*
================
Gfx_CopyEnvs

Copies the environments of buffer buf, for main to put
================
*/
void Gfx_CopyEnvs( DISPENV *disp, DRAWENV *draw, s32 buf )
{
    memcpy( disp, &frameEnvs[buf].disp, sizeof( DISPENV ) );
    memcpy( draw, &frameEnvs[buf].draw, sizeof( DRAWENV ) );
}

/*
================
Gfx_LoadFont

Loads the font and its CLUT into VRAM at 960,256 and sets up the printer's texture page there
================
*/
void Gfx_LoadFont( void )
{
    RECT    rect;

    setRECT( &rect, 960, 256, 64, 256 );
    Sys_LzLoadImage( &rect, fontImage + IMAGE_CLUT_SIZE );
    setRECT( &rect, 960, 256, 16, 16 );
    LoadImage( &rect, (u_long *)fontImage );
    Sys_SetFontPage( 960, 256 );
}

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_80011420);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_8001142C);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", bootDirs);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_80011448);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_80011474);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", bootExts);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_80011490);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_80011498);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800114AC);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", bootFiles);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800114B8);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_8001168C);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116B4);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116B8);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116BC);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116C0);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116C4);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116C8);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116CC);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116D0);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116D4);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116D8);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116DC);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116E0);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116E4);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116E8);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116EC);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116F0);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116F4);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116F8);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800116FC);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_80011700);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_80011704);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_80011708);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_8001170C);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_80011710);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_80011714);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_80011718);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_8001172C);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_8001173C);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", fontImage);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_80011940);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800137A0);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", presentsImage);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800139A4);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_80014EDC);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", logoImage);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_800150E0);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_80017808);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", curveImage);

INCLUDE_RODATA("asm/boot/nonmatchings/boot_main", D_80017A0C);

/* ===== The logos ===== */

/*
================
Boot_LoadLogos

Loads the three images of the logos and their CLUTs into VRAM; fade and height are the brightness of
the publisher's line and the half height of the logo to start from
================
*/
void Boot_LoadLogos( s32 fade, s32 height )
{
    RECT    rect;

    D_80034860 = 0;
    setRECT( &rect, 640, 0, 128, 96 );
    Sys_LzLoadImage( &rect, presentsImage + IMAGE_CLUT_SIZE );
    setRECT( &rect, 0, 480, 256, 1 );
    LoadImage( &rect, (u_long *)presentsImage );
    setRECT( &rect, 768, 0, 64, 256 );
    Sys_LzLoadImage( &rect, logoImage + IMAGE_CLUT_SIZE );
    setRECT( &rect, 0, 481, 256, 1 );
    LoadImage( &rect, (u_long *)logoImage );
    setRECT( &rect, 832, 0, 64, 256 );
    Sys_LzLoadImage( &rect, curveImage + IMAGE_CLUT_SIZE );
    setRECT( &rect, 0, 482, 256, 1 );
    LoadImage( &rect, (u_long *)curveImage );
    presentsBright = fade;
    logoHalfHeight = height;
}

/*
================
Boot_Reset

Sets the logos' times and the draw area of the curve, and starts the file list at OPENING.EXE and
the position table at its start
================
*/
void Boot_Reset( void )
{
    presentsTime = 210;
    logoTime = 180;
    logoAreas[1].y = 284;
    bootFrames = 0;
    presentsBright = 0;
    logoFade = 0;
    logoHalfHeight = 0;
    curveSpeed = 0;
    logoAreas[1].h = 0;
    nextBootFile = bootFiles;
    bootFilesDone = 0;
    nextProgram[0] = '\0';
    nextFileLoc = (s32 *)fileLocs;
}

/*
================
Boot_CountFrame

Counts a frame; nothing calls it
================
*/
void Boot_CountFrame( void )
{
    bootFrames++;
}

/* ===== The boot program ===== */

// MATCH-PENDING (R17): byte-exact, but only with two locals nothing reads (rect, tile): retail's
// frame has 8 unused bytes below disp and 0x20 between poly and mode; without them the frame is
// 0x20 short. No sister declares them (opening's main has the same 8 unused bytes, also unread),
// and EU's main is other source (make eucheck: eu-only), so neither B2 nor B3 applies
// (AGENTS.md, "Ongebruikte stackgebieden zonder zuster").
/*
================
main

Writes the setting bytes. Then it shows the publisher's line and Media.Vision's logo, which opens
from a line and then gets its curve. While neither moves, it looks up the CD position of a file of
the list each frame. Once the list is done and the logo has faded out, it starts OPENING.EXE, or
WILDARMS.EXE with START held, through LoadExec. START with L1+L2+R1+R2+SELECT resets the console
instead
================
*/
void main( void )
{
    RECT            rect;           // R17: never used; retail has 8 unused bytes here
    DISPENV         disp;
    DRAWENV         draw;
    SPRT            sprt[6][2];
    POLY_FT4        poly[2][2];
    TILE            tile[2];        // R17: never used; retail has 0x20 unused bytes here
    DR_MODE         mode[2][2];
    DR_AREA         area[2][2];
    u_long          *ot;
    s32             buf;
    s32             exec;
    s32             i;
    SPRT            *s;
    POLY_FT4        *p;
    DR_AREA         *da;
    DR_MODE         *dm;

    exec = 0;
    buf = 0;
    bootSettings->sysFlags = SYSF_FILES | SYSF_CD | SYSF_CARD_SCREEN | 0x8;
    bootSettings->map = 2;
    bootSettings->sndFlags = SNDF_SE | SNDF_BGM;
    bootSettings->attract = 0;
    bootSettings->cdAudio = 1;
    bootSettings->debug = 0;
    bootSettings->ending = 0;
    bootSettings->demo = 0;
    sysFlags = bootSettings->sysFlags;
    demoMode = bootSettings->demo;
    Sys_Init( 1, 0 );
    ResetGraph( 0 );
    Gfx_InitDisplay();
    Gfx_LoadFont();
    Boot_LoadLogos( 0, 0 );
    Boot_Reset();
    for ( ;; ) {
        padHeld = PadRead( 1 );
        padPressed = ( padHeldLast ^ padHeld ) & padHeld;
        padHeldLast = padHeld;
        if ( ( padPressed & PADstart )
             && ( padHeld & ( PADselect | PADL1 | PADL2 | PADR1 | PADR2 ) )
                == ( PADselect | PADL1 | PADL2 | PADR1 | PADR2 ) ) {
            break;
        }
        buf ^= 1;
        ot = frameOts[buf];
        ClearOTagR( ot, 512 );

        if ( presentsTime != 0 ) {
            presentsTime--;
            STEP_UP( presentsBright, 128, 1 );
        } else if ( presentsBright > 0 ) {
            STEP_DOWN( presentsBright, 0, 1 );
        } else if ( logoAreas[1].y < 125 ) {
            if ( logoTime != 0 ) {
                logoTime--;
            } else if ( nextBootFile->dir < 0 ) {
                STEP_UP( logoFade, 128, 1 );
            }
        }

        if ( presentsBright != 0 ) {
            for ( i = 0; i < 4; i++ ) {
                s = &sprt[i][buf];
                SetSprt( s );
                SetSemiTrans( s, 1 );
                SetShadeTex( s, 0 );
                setRGB0( s, presentsBright, presentsBright, presentsBright );
                s->clut = GetClut( 0, 480 );
            }
            s = &sprt[0][buf];
            setUV0( s, 0, 0 );
            setWH( s, 256, 32 );
            setXY0( s, 44, 190 );
            addPrim( ot, s );
            s = &sprt[1][buf];
            setUV0( s, 0, 32 );
            setWH( s, 168, 32 );
            setXY0( s, 300, 190 );
            addPrim( ot, s );
            s = &sprt[2][buf];
            setUV0( s, 0, 64 );
            setWH( s, 128, 32 );
            setXY0( s, 468, 190 );
            addPrim( ot, s );
            s = &sprt[3][buf];
            setUV0( s, 128, 64 );
            setWH( s, 128, 32 );
            setXY0( s, 256, 238 );
            addPrim( ot, s );
            da = &area[0][buf];
            SetDrawArea( da, &logoAreas[0] );
            addPrim( ot, da );
            dm = &mode[0][buf];
            SetDrawMode( dm, 0, 0, GetTPage( 1, 1, 640, 0 ), &noTexWindow );
            addPrim( ot, dm );
        }

        if ( presentsTime == 0 && presentsBright < 64 ) {
            if ( logoHalfHeight < 64 ) {
                logoHalfHeight++;
            }
            if ( presentsBright == 0 && logoAreas[1].y >= 125 ) {
                curveSpeed++;
                logoAreas[1].y -= curveSpeed >> 3;
                logoAreas[1].h += curveSpeed >> 3;
            }
            for ( i = 0; i < 2; i++ ) {
                s = &sprt[4 + i][buf];
                SetSprt( s );
                SetSemiTrans( s, 0 );
                SetShadeTex( s, 0 );
                setRGB0( s, 128 - presentsBright - logoFade, 128 - presentsBright - logoFade,
                         128 - presentsBright - logoFade );
                s->clut = GetClut( 0, 482 );
                setUV0( s, 0, i * 128 );
                setWH( s, 256, 128 );
                setXY0( s, 64 + i * 256, 156 - i * 32 );
                addPrim( ot, s );
            }
            da = &area[1][buf];
            SetDrawArea( da, &logoAreas[1] );
            addPrim( ot, da );
            dm = &mode[1][buf];
            SetDrawMode( dm, 0, 0, GetTPage( 0, 1, 832, 0 ), &noTexWindow );
            addPrim( ot, dm );
            for ( i = 0; i < 2; i++ ) {
                p = &poly[i][buf];
                SetPolyFT4( p );
                SetSemiTrans( p, 0 );
                SetShadeTex( p, 0 );
                setRGB0( p, 128 - presentsBright - logoFade, 128 - presentsBright - logoFade,
                         128 - presentsBright - logoFade );
                p->tpage = GetTPage( 0, 1, 768, 0 );
                p->clut = GetClut( 0, 481 );
                setUV4( p, 0, i * 128, 255, i * 128, 0, 127 + i * 128, 255, 127 + i * 128 );
                setXY4( p, 64 + i * 256, 220 - logoHalfHeight, 320 + i * 256, 220 - logoHalfHeight,
                        64 + i * 256, 220 + logoHalfHeight, 320 + i * 256, 220 + logoHalfHeight );
                addPrim( ot, p );
            }
        }

        if ( ( presentsTime != 0 && presentsBright == 128 ) || logoAreas[1].y < 125 ) {
            for ( ;; ) {
                if ( nextBootFile->dir != 0
                     && ( nextBootFile->dir < 0 || !demoMode || nextBootFile->onDemo != 0 ) ) {
                    break;
                }
                *nextFileLoc = 0;
                nextBootFile++;
                nextFileLoc++;
            }
            if ( nextBootFile->dir > 0 ) {
                Cd_MakePath( nextProgram, bootDirs[nextBootFile->dir], nextBootFile->name,
                               bootExts[nextBootFile->ext] );
                if ( !Cd_FindFile( nextProgram, (CdlLOC *)nextFileLoc ) ) {
                    *nextFileLoc = 0;
                }
                bootFilesDone++;
                nextBootFile++;
                nextFileLoc++;
            } else {
                *nextFileLoc = -1;
                nextProgram[0] = '\0';
            }
        }

        if ( logoFade == 128 ) {
            exec = 1;
            break;
        }
        DrawSync( 0 );
        VSync( 0 );
        Gfx_CopyEnvs( &disp, &draw, buf );
        PutDispEnv( &disp );
        PutDrawEnv( &draw );
        SetDispMask( 1 );
        DrawOTag( ot + 511 );
    }
    ResetGraph( 3 );
    Sys_Quit( 1, 0 );
    if ( exec ) {
        if ( padHeld & PADstart ) {
            nextBootFile = &bootFiles[EXE_WILDARMS];
        } else {
            nextBootFile = &bootFiles[EXE_OPENING];
        }
        memcpy( nextProgram, cdDevice, sizeof( cdDevice ) );
        Cd_MakePath( nextProgram + 6, bootDirs[nextBootFile->dir], nextBootFile->name,
                       bootExts[nextBootFile->ext] );
        _96_init();
        EnterCriticalSection();
        LoadExec( nextProgram, 0x801FFFF0, 0 );
    } else {
        Sys_Reset();
    }
}
