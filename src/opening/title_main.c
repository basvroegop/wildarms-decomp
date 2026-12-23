// title_main.c -- the opening program: the title, and the start of the game
// SCUS_946.08 starts this program. It plays the opening movie from the CD (movie_play.c) and shows
// the title with its images from OP0.BIN. START loads the program file WILDARMS.EXE to 0x80011420
// and runs it through Exec; a button combination leaves through LoadExec of MAINMENU, or through
// the BIOS reset (Sys_Reset). WILDARMS.EXE comes back here for the ending movie.
// This file's .sdata has the layout of sys_main's. The small functions at its start stand in for
// main's functions; those that the units it shares with main call carry main's names
// (reports/units.md, section 9).
// Starts at file offset 0x3B9C of OPENING.EXE, formerly 3B9C.c; the file name is invented (R7).

#include "common.h"
#include <libapi.h>
#include <stdlib.h>
#include <memory.h>
#include "opening/title_main.h"
#include "opening/movie_play.h"

// .sdata, in the order and with the values of sys_main's .sdata in main, then this program's own.
// The strings are named arrays: the .data (still assembly) points at them. D_801767C8 has no user,
// in main either
u8              *lzRing = (u8 *)0x80010000;
bootSettings_t   *bootSettings = (bootSettings_t *)0x80011018;
RECT            noTexWindow = { 0, 0, 0, 0 };
s32             D_801767C8 = 0;
textSpacing_t   textSpacing = { 8, 10 };
s32             textColour = 1;
s32             dimTextColour = 6;
char            emptyString[] = "";
char            *emptyText = emptyString;
char            binExt[] = ".BIN";
char            adrExt[] = ".ADR";
char            ovrExt[] = ".OVR";
s32             debugCodePos[1] = { 0 };
s32             debugCodeResults[1] = { 1 };
char            op0FileName[] = "OP0";

u8                  sysFlags;     /* .sbss commons: this unit reaches them through $gp */
s32                 runFlags;     // here OPSTEP_*, not main's RUNF_* flags
u8                  sndFlags;
u8                  cdAudio;
volatile u32        frameStep;     // volatile: two loads in one argument list (Menu_RunMainMenu)
u8                  *attractSetting;
u8                  *debugSetting;
u8                  *demoSetting;
u8                  *endingSetting;
u8                  *titleImage;
u8                  *promptImage;
u8                  *demoImage;
u8                  *glowImage;
u8                  *glowClutAnim;
s32                 titleBright;
s32                 D_801769BC;
s16                 fadeVol;
u32                 padHeldLast;
u32                 padPressed;
s32                 promptTilesLit;
s32                 promptGlow;
u32                 padHeld;
s32                 D_80176A24;
u8                  *vabBody;
u8                  *vabHead;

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

/*
================
Fld_RedrawLayers

Stands in for main's Fld_RedrawLayers
================
*/
void Fld_RedrawLayers( s32 arg0 )
{
}

/*
================
Menu_LoadText

Stands in for main's Menu_LoadText: prints nothing
================
*/
s32 Menu_LoadText( u8 *str, s32 x, s32 y, s32 max, s32 stop, s32 flags )
{
    return 0;
}

/* ===== The screen and the volume ===== */

/*
================
Snd_SetFadeVol

Sets the master volume, and keeps it for the fade after a movie
================
*/
void Snd_SetFadeVol( s16 vol )
{
    fadeVol = vol;
    SsSetMVol( vol, vol );
}

/*
================
Gfx_InitDisplay

Sets up the environments of the two buffers (both the whole screen: 512x480, interlaced) and clears
VRAM
================
*/
void Gfx_InitDisplay( void )
{
    SetDefDrawEnv( &frameEnvs[0].draw, 0, 0, TITLE_SCREEN_W, TITLE_SCREEN_H );
    SetDefDrawEnv( &frameEnvs[1].draw, 0, 0, TITLE_SCREEN_W, TITLE_SCREEN_H );
    SetDefDispEnv( &frameEnvs[0].disp, 0, 0, TITLE_SCREEN_W, TITLE_SCREEN_H );
    SetDefDispEnv( &frameEnvs[1].disp, 0, 0, TITLE_SCREEN_W, TITLE_SCREEN_H );
    frameEnvs[0].draw.dtd = frameEnvs[1].draw.dtd = 1;
    frameEnvs[0].draw.dfe = frameEnvs[1].draw.dfe = 0;
    frameEnvs[0].draw.isbg = frameEnvs[1].draw.isbg = 1;
    frameEnvs[0].disp.isinter = frameEnvs[1].disp.isinter = 1;
    Sys_ClearVram();
}

/*
================
Gfx_CopyEnvs

Copies the environments of buffer buf, for main to put, and centres the geometry on ofs
================
*/
void Gfx_CopyEnvs( DISPENV *disp, DRAWENV *draw, s32 buf, DVECTOR *ofs )
{
    memcpy( disp, &frameEnvs[buf].disp, sizeof( DISPENV ) );
    memcpy( draw, &frameEnvs[buf].draw, sizeof( DRAWENV ) );
    SetGeomOffset( ofs->vx, ofs->vy );
    SetGeomScreen( 512 );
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

/* ===== The title ===== */

/*
================
Movie_Start

Starts movie id (MOVIE_*)
================
*/
void Movie_Start( s32 id )
{
    runFlags = OPSTEP_MOVIE;
    Movie_Open( &streamLocs[id], movieEnds[id], id );
}

/*
================
Title_ToneClut

Tones n colours of clut by step towards a sepia of their grey, into tonedClut, and returns that
================
*/
u16 *Title_ToneClut( u16 *clut, s32 n, s32 step )
{
    u16     *dst;
    s32     i;
    s32     r;
    s32     g;
    s32     b;
    s32     grey;
    s32     tg;
    s32     tb;

    dst = tonedClut;
    for ( i = 0; i < n; i++ ) {
        r = *clut & 0x1F;
        g = ( *clut >> 5 ) & 0x1F;
        b = ( *clut >> 10 ) & 0x1F;
        grey = ( r + g + b ) / 3;
        tg = grey * 3 / 4;
        tb = grey / 2;
        if ( r > grey ) {
            r -= step;
            if ( r < grey ) {
                r = grey;
            }
        }
        if ( r < grey ) {
            r += step;
            if ( r > grey ) {
                r = grey;
            }
        }
        if ( g > tg ) {
            g -= step;
            if ( g < tg ) {
                g = tg;
            }
        }
        if ( g < tg ) {
            g += step;
            if ( g > tg ) {
                g = tg;
            }
        }
        if ( b > tb ) {
            b -= step;
            if ( b < tb ) {
                b = tb;
            }
        }
        if ( b < tb ) {
            b += step;
            if ( b > tb ) {
                b = tb;
            }
        }
        *dst++ = r | ( g << 5 ) | ( b << 10 ) | ( *clut++ & 0x8000 );
    }
    return tonedClut;
}

/*
================
Title_ToneImages

Tones the CLUTs of the title, the prompt and the badge by step and loads them; nothing calls it
================
*/
void Title_ToneImages( s32 step )
{
    RECT    rect;
    u16     *clut;

    clut = Title_ToneClut( (u16 *)titleImage, 256, step );
    setRECT( &rect, 0, 483, 256, 1 );
    LoadImage( &rect, (u_long *)clut );
    DrawSync( 0 );
    clut = Title_ToneClut( (u16 *)promptImage, 256, step );
    setRECT( &rect, 0, 482, 256, 1 );
    LoadImage( &rect, (u_long *)clut );
    DrawSync( 0 );
    clut = Title_ToneClut( (u16 *)demoImage, 256, step );
    setRECT( &rect, 0, 481, 256, 1 );
    LoadImage( &rect, (u_long *)clut );
    DrawSync( 0 );
}

/*
================
Title_Open

Loads the four images of the title and their CLUTs into VRAM, starts its music, and clears the
prompt; bright and arg1 are titleBright's and D_801769BC's start
================
*/
void Title_Open( s32 bright, s32 arg1 )
{
    RECT    rect;
    s32     i;
    s32     j;

    runFlags = OPSTEP_TITLE;
    setRECT( &rect, 640, 0, 256, 480 );
    Sys_LzLoadImage( &rect, titleImage + IMAGE_CLUT_SIZE );
    setRECT( &rect, 0, 483, 256, 1 );
    LoadImage( &rect, (u_long *)titleImage );
    setRECT( &rect, 896, 0, 64, 16 );
    Sys_LzLoadImage( &rect, promptImage + IMAGE_CLUT_SIZE );
    setRECT( &rect, 0, 482, 256, 1 );
    LoadImage( &rect, (u_long *)promptImage );
    setRECT( &rect, 896, 16, 16, 48 );
    Sys_LzLoadImage( &rect, demoImage + IMAGE_CLUT_SIZE );
    setRECT( &rect, 0, 481, 256, 1 );
    LoadImage( &rect, (u_long *)demoImage );
    setRECT( &rect, 960, 0, 64, 64 );
    Sys_LzLoadImage( &rect, glowImage + IMAGE_CLUT_SIZE );
    setRECT( &rect, 0, 480, 256, 1 );
    LoadImage( &rect, (u_long *)glowImage );
    titleBright = bright;
    D_801769BC = arg1;
    Snd_PlayMusic( SND_XA | 1 );
    Snd_SetFadeVol( SND_VOL_MAX );
    D_80176A24 = 1;
    promptTilesLit = 0;
    promptGlow = 0;
    for ( i = 0; i < 4; i++ ) {
        for ( j = 31; j >= 0; j-- ) {
            promptTiles[i][j] = 0;
        }
    }
}

/*
================
Title_ResetView

Resets the badge's view: no rotation, 512 in front of the camera, twice its size, at the lower
right of the screen
================
*/
void Title_ResetView( SVECTOR *rot, VECTOR *trans, VECTOR *scale, DVECTOR *ofs )
{
    rot->vz = 0;
    rot->vy = 0;
    rot->vx = 0;
    trans->vz = 512;
    trans->vx = 0;
    trans->vy = 0;
    scale->vz = ONE * 2;
    scale->vy = ONE * 2;
    scale->vx = ONE * 2;
    ofs->vx = 416;
    ofs->vy = 368;
}

/*
================
Title_StepDebugCodes

Steps the button sequences with the buttons pressed this frame, not in the demo version; returns
the result of the one they complete, 0 for none
================
*/
s32 Title_StepDebugCodes( u32 pressed )
{
    s32     i;
    s32     ret;

    ret = 0;
    if ( *demoSetting == 0 && pressed != 0 ) {
        for ( i = 0; i < 1; i++ ) {
            if ( pressed & debugCodes[i][debugCodePos[i]] ) {
                debugCodePos[i]++;
                if ( debugCodes[i][debugCodePos[i]] == -1 ) {
                    debugCodePos[i] = 0;
                    ret = debugCodeResults[i];
                    break;
                }
            } else {
                debugCodePos[i] = 0;
            }
        }
    }
    return ret;
}

/*
================
Title_OpenVab

Opens the VAB of OP0 and transfers it to the sound memory
================
*/
void Title_OpenVab( void )
{
    vabIds[0] = SsVabOpenHead( vabHead, -1 );
    vabIds[0] = SsVabTransBody( vabBody, vabIds[0] );
    SsVabTransCompleted( SS_WAIT_COMPLETED );
    vabCount = 1;
}

/*
================
Title_CloseVab

Closes the VAB that Title_OpenVab opened
================
*/
void Title_CloseVab( void )
{
    SsVabClose( vabIds[0] );
}

/*
================
Title_FadeOut

Fades the title down by 2; returns its brightness
================
*/
s32 Title_FadeOut( void )
{
    if ( titleBright > 0 ) {
        titleBright -= 2;
        if ( titleBright < 0 ) {
            titleBright = 0;
        }
    }
    return titleBright;
}

INCLUDE_RODATA("asm/opening/nonmatchings/title_main", fontImage);

INCLUDE_RODATA("asm/opening/nonmatchings/title_main", D_80142064);

#ifdef NON_MATCHING
// NON_MATCHING: same calls and control flow, two instructions longer; with branch targets masked
// 26 instructions differ, in two places (lane 146; the 1451 of make why are shifted offsets). Open:
// - Group B (AGENTS.md, "Ongebruikte stackgebieden"): retail's frame has three areas nothing
//   reads: 8 bytes below disp (as in boot's main), 0x50 bytes after title (a fifth pair of
//   quads?) and 0x38 bytes below badge. The draft holds them with three unused locals, so even
//   byte-exact it is MATCH-PENDING (R17).
// - runFlags must be unsigned: retail switches on runFlags & 0x7F with equality tests only
//   (1, 0, 2, 3) and compares runFlags < 100 with sltiu. Both come out so only from an unsigned
//   object; main's sys_main.h declares it s32, and with u32 there main's byte gate fails. The
//   casts at the switch and the comparison give retail's code; a u32 declaration for opening alone
//   would be a second view of one global (R2: the user's decision).
// - The first block (16 instructions): retail keeps bootSettings in $v1 and stores semi in the
//   load delay behind it. sched1 moves semi = 0 (a pseudo that crosses calls and has no user in
//   the block, so free to move) down into the load delay of sysFlags, wherever it stands in the
//   first block; in retail that delay holds a nop, so retail's set could not pass the calls: its
//   pseudo crossed no call, or it had a user in the block. With the set behind the load,
//   local-alloc gives bootSettings $v1 by itself. No source form found.
// - The tile search (10 instructions): k and the hoisted &promptTiles swap registers (retail
//   $s3 and $s1). global-alloc: k 11 references over 72 instructions (0.4583), the address 16
//   over 142 (0.4507; its life counts double, a constant). The address needs two references
//   more. `l = r >> 4; i = l % 32;` gave retail's $a1/$a2 there (lane 146).
//   Exact for the whole search: `while ( promptTiles[j][i] ) { ...; break; }` in place of the
//   `if` (one loop level deeper: 18 references), a loop that never loops: not source.
//   Not exact: the store of 8 in both arms, the tests in the for heads, do/while and goto forms
//   of either loop, n < 32 as the outer test, no first test, k counting down, the order of the
//   declarations and of the stores, rand's result through n.
// The images and sounds in OP0.BIN, which main loads to OP0_BUFFER
static u8 *const op0Data[] = {
    (u8 *)0x80080000, (u8 *)0x800AED74, (u8 *)0x800AF36C, (u8 *)0x800AFCDC,
    (u8 *)0x800B0328, (u8 *)0x800B0740, (u8 *)0x800B1360,
};

/*
================
main

Plays the opening movie, or the one that bootSettings ask for, then shows the title (the stone,
"PUSH START BUTTON", which appears tile by tile, and in the demo version its badge) until START.
START loads the program file WILDARMS.EXE to 0x80011420 and runs it through Exec. When the title's
music ends without START, the opening movie plays again, or WILDARMS.EXE runs with attract set.
START with L1+L2+R1+R2+SELECT (START+SELECT with DEMOF_DISC) leaves through LoadExec of MAINMENU,
or through the BIOS reset. The button sequence debugCodes toggles a debug mode, in which the pad
moves the badge's view
================
*/
void main( void )
{
    RECT            rect;           // R17: never used; retail has 8 unused bytes here
    DISPENV         disp;
    DRAWENV         draw;
    struct EXEC     exec;
    POLY_FT4        title[2 * 2][2];
    POLY_FT4        unused[2];      // R17: never used; retail has 0x50 unused bytes here
    POLY_FT4        prompt[4 * 32 + 1][2];
    POLY_FT4        glow[2];
    u8              unused2[0x38];  // R17: never used; retail has 0x38 unused bytes here
    POLY_FT4        badge[1][2];
    SVECTOR         v0;
    SVECTOR         v1;
    SVECTOR         v2;
    SVECTOR         v3;
    DVECTOR         ofs;
    SVECTOR         rot;
    VECTOR          trans;
    VECTOR          scale;
    MATRIX          m;
    long            p;
    long            flag;
    s32             buf;
    s32             count;
    s32             mask;
    u_long          *ot;
    s32             semi;
    void            *prim;
    POLY_FT4        *pp;
    s32             code;
    s32             ret;
    s32             j;
    s32             i;
    s32             k;
    s32             l;
    s32             n;
    s32             r;

    semi = 0;
    sysFlags = bootSettings->sysFlags;
    sndFlags = bootSettings->sndFlags;
    cdAudio = bootSettings->cdAudio;
    attractSetting = &bootSettings->attract;
    debugSetting = &bootSettings->debug;
    endingSetting = &bootSettings->ending;
    demoSetting = &bootSettings->demo;
    Sys_Init( 1, 0 );
    ResetGraph( 0 );
    Cd_InitFiles();
    if ( sysFlags & SYSF_FILES ) {
        do {
            do {
                Cd_Seek( &sysFileIds[SYS_OP0] );
            } while ( Cd_Wait( 0 ) < 0 );
            Cd_Read( &sysFileIds[SYS_OP0], (u_long *)OP0_BUFFER, 0x40000 );
        } while ( Cd_Wait( 1 ) < 0 );
    } else {
        Cd_ReadHost( op0FileName, fileExts[2], (void *)OP0_BUFFER, 0x40000 );
    }
    titleImage = op0Data[0];
    promptImage = op0Data[1];
    demoImage = op0Data[2];
    glowImage = op0Data[3];
    glowClutAnim = op0Data[4];
    vabHead = op0Data[5];
    vabBody = op0Data[6];
    Title_OpenVab();
    Snd_SetupSfxTables( 1, 1 );
    Gfx_InitDisplay();
    Gfx_LoadFont();
    padPressed = 0;
    padHeldLast = 0;
    padHeld = 0;
    Title_ResetView( &rot, &trans, &scale, &ofs );
    buf = 0;
    count = 0;
    if ( *endingSetting ) {
        *endingSetting = 0;
        if ( *demoSetting ) {
            Movie_Start( MOVIE_DEMO );
        } else {
            Movie_Start( MOVIE_ENDING );
        }
    } else if ( *attractSetting == 0 && !( *demoSetting & DEMOF_DISC )
                && *(u_long *)streamLocs != 0 ) {
        Movie_Start( MOVIE_OPENING );
    } else {
        Title_Open( 0, 255 );
    }
    Gfx_ClearClutAnims();
    Gfx_StartClutAnim( glowClutAnim, 0, 480, 16, 1 );
    for ( ;; ) {
        padHeld = PadRead( 1 );
        padPressed = ( padHeldLast ^ padHeld ) & padHeld;
        padHeldLast = padHeld;
        if ( *demoSetting & DEMOF_DISC ) {
            if ( ( padHeld & ( PADstart | PADselect ) ) == ( PADstart | PADselect ) ) {
                break;
            }
        } else if ( ( padPressed & PADstart )
                    && ( padHeld & ( PADselect | PADL1 | PADL2 | PADR1 | PADR2 ) )
                       == ( PADselect | PADL1 | PADL2 | PADR1 | PADR2 ) ) {
            break;
        }
        buf ^= 1;
        code = Title_StepDebugCodes( padPressed );
        if ( code ) {
            padPressed = 0;
            if ( code & 0x1 ) {
                *debugSetting ^= 1;
            } else if ( code & 0x2 ) {
                *demoSetting ^= 1;
                Sys_ClearVram();
                Movie_Close();
                Title_Open( 0, 255 );
            }
        }
        if ( *debugSetting & 0x1 ) {
            if ( padHeld & PADLleft ) {
                ofs.vx -= 2;
            }
            if ( padHeld & PADLright ) {
                ofs.vx += 2;
            }
            if ( padHeld & PADLup ) {
                ofs.vy -= 2;
            }
            if ( padHeld & PADLdown ) {
                ofs.vy += 2;
            }
            if ( padHeld & PADRleft ) {
                rot.vy -= 32;
            }
            if ( padHeld & PADRright ) {
                rot.vy += 32;
            }
            if ( padHeld & PADRup ) {
                rot.vx -= 32;
            }
            if ( padHeld & PADRdown ) {
                rot.vx += 32;
            }
            if ( padHeld & PADL1 ) {
                rot.vz -= 32;
            }
            if ( padHeld & PADR1 ) {
                rot.vz += 32;
            }
            if ( padHeld & PADL2 ) {
                scale.vx -= 256;
                scale.vy -= 256;
            }
            if ( padHeld & PADR2 ) {
                scale.vx += 256;
                scale.vy += 256;
            }
            if ( padPressed & PADselect ) {
                semi ^= 1;
            }
            if ( ( padPressed & PADstart ) && ( padHeld & PADselect ) ) {
                Title_ResetView( &rot, &trans, &scale, &ofs );
            }
        }
        RotMatrix( &rot, &m );
        ScaleMatrix( &m, &scale );
        TransMatrix( &m, &trans );
        SetRotMatrix( &m );
        SetTransMatrix( &m );
        Gfx_ClearVramQueue();

        if ( runFlags & OPSTEP_MOVIE ) {
            mask = 1;
            switch ( (u32)runFlags & 0x7F ) {
            case 0:
                Movie_DecodeNext();
                runFlags++;
            case 1:
                if ( Movie_StepFrame() || ( padPressed & PADstart ) ) {
                    Snd_SetFadeVol( fadeVol );
                    Sys_ClearVram();
                    runFlags++;
                }
                break;
            case 2:
                fadeVol -= 20;
                if ( fadeVol <= 0 ) {
                    fadeVol = 0;
                    runFlags++;
                }
                Snd_SetFadeVol( fadeVol );
                break;
            case 3:
                if ( *demoSetting & DEMOF_DISC ) {
                    goto quit;
                }
                padPressed = 0;
                Movie_Close();
                Title_Open( 0, 255 );
                break;
            }
        }
        if ( !( runFlags & OPSTEP_MOVIE ) ) {
            mask = 1;
            ot = frameOts[buf];
            ClearOTagR( ot, 512 );
            prim = printPrims[buf];
            if ( Snd_StepXaTracks() >= 7 ) {
                if ( *demoSetting & DEMOF_DISC ) {
                    Snd_PlayMusic( SND_XA | 1 );
                } else {
                    if ( *(u_long *)streamLocs == 0 ) {
                        *attractSetting = 0;
                    }
                    runFlags = OPSTEP_FADE;
                }
            } else if ( ( padPressed & PADstart ) && !( padHeld & PADselect ) ) {
                if ( runFlags == OPSTEP_TITLE ) {
                    if ( promptTilesLit < 128 ) {
                        count = 0;
                        promptTilesLit = 128;
                        promptGlow = 96;
                        for ( j = 0; j < 4; j++ ) {
                            for ( i = 31; i >= 0; i-- ) {
                                promptTiles[j][i] = 128;
                            }
                        }
                    } else {
                        padPressed = 0;
                        runFlags = OPSTEP_LOAD;
                        *attractSetting = 0;
                        Snd_PlayMusic( SND_STOP );
                        Snd_Play( 0 );
                    }
                }
            } else if ( ( padPressed & PADselect ) && *debugSetting && !*demoSetting ) {
                if ( *demoSetting & DEMOF_DISC ) {
                    Title_Open( 0, 255 );
                } else {
                    if ( *(u_long *)streamLocs == 0 ) {
                        *attractSetting = 0;
                    } else {
                        *attractSetting = 1;
                    }
                    runFlags = OPSTEP_LEAVE;
                    Snd_PlayMusic( SND_STOP );
                }
            }
            switch ( runFlags ) {
            case OPSTEP_TITLE:
                if ( titleBright < 128 ) {
                    titleBright += 4;
                    if ( titleBright > 128 ) {
                        titleBright = 128;
                    }
                }
                if ( D_801769BC > 0 ) {
                    D_801769BC -= 4;
                    if ( D_801769BC < 0 ) {
                        D_801769BC = 0;
                    }
                }
                break;
            case OPSTEP_FADE:
                if ( Title_FadeOut() == 0 ) {
                    runFlags += OPSTEP_LEAVE - OPSTEP_FADE;
                }
                break;
            case OPSTEP_LEAVE:
                Snd_PlayMusic( SND_STOP );
                if ( *attractSetting == 0 && *demoSetting == 0 ) {
                    runFlags = OPSTEP_LOAD;
                    *attractSetting = 1;
                } else {
                    ResetGraph( 0 );
                    Sys_ClearVram();
                    mask = 0;
                    if ( ( *debugSetting & 0x1 )
                         && ( padHeld & ( PADL1 | PADR1 ) ) == ( PADL1 | PADR1 ) ) {
                        Movie_Start( MOVIE_ENDING );
                    } else {
                        Movie_Start( MOVIE_OPENING );
                    }
                    *attractSetting = 0;
                }
                break;
            case OPSTEP_LOAD:
                runFlags++;
                break;
            case OPSTEP_SEEK:
                if ( Cd_Seek( &exeFileIds[EXE_WILDARMS] ) ) {
                    runFlags++;
                }
                break;
            case 4:
                ret = Cd_Poll();
                if ( ret < 0 ) {
                    runFlags = OPSTEP_SEEK;
                } else if ( ret == 0 ) {
                    Cd_Read( &exeFileIds[EXE_WILDARMS], (u_long *)0x80011420, 0x800 );
                    runFlags++;
                }
                Title_FadeOut();
                break;
            case 5:
                ret = Cd_SectorsLeft();
                if ( ret < 0 ) {
                    runFlags = OPSTEP_SEEK;
                } else if ( ret == 0 ) {
                    memcpy( &exec, (void *)0x80011430, sizeof( struct EXEC ) );
                    exec.s_addr = 0x801FFFF0;
                    exec.s_size = 0;
                    runFlags++;
                }
                Title_FadeOut();
                break;
            case OPSTEP_SEEK_BODY:
                if ( Cd_SeekAt( &exeFileIds[EXE_WILDARMS], 0x800 ) ) {
                    runFlags++;
                }
                break;
            case 7:
                ret = Cd_Poll();
                if ( ret < 0 ) {
                    runFlags = OPSTEP_SEEK_BODY;
                } else if ( ret == 0 ) {
                    Cd_Read( &exeFileIds[EXE_WILDARMS], (u_long *)0x80011420, 0xCB000 );
                    runFlags++;
                }
                Title_FadeOut();
                break;
            case 8:
                ret = Cd_SectorsLeft();
                if ( ret < 0 ) {
                    runFlags = OPSTEP_SEEK_BODY;
                } else if ( ret == 0 ) {
                    runFlags++;
                }
                Title_FadeOut();
                break;
            case 9:
                if ( Title_FadeOut() == 0 ) {
                    Title_CloseVab();
                    ResetGraph( 3 );
                    Sys_Quit( 1, 0 );
                    EnterCriticalSection();
                    Exec( &exec, 0, 0 );
                    ExitCriticalSection();
                    Sys_Init( 1, 0 );
                    runFlags = OPSTEP_SEEK;
                }
                break;
            }
            if ( !( runFlags & OPSTEP_MOVIE ) && (u32)runFlags < 100 ) {
                if ( *debugSetting & 0x1 ) {
                    Sys_Print( 216, 336, ot, prim, "DEBUG MODE %d", 0 );
                }
                if ( runFlags == OPSTEP_TITLE ) {
                    if ( titleBright >= 128 && promptTilesLit < 128 ) {
                        for ( k = 0; k < 2; k++ ) {
                            r = rand();
                            j = r % 4;
                            l = r >> 4;
                            i = l % 32;
                            if ( promptTiles[j][i] ) {
                                for ( l = 0; l < 4; l++ ) {
                                    for ( n = 0; n < 32; n++ ) {
                                        if ( !promptTiles[j][i] ) {
                                            break;
                                        }
                                        i = ( i + 1 ) % 32;
                                    }
                                    if ( !promptTiles[j][i] ) {
                                        break;
                                    }
                                    j = ( j + 1 ) % 4;
                                }
                            }
                            promptTiles[j][i] = 8;
                            promptTilesLit++;
                            if ( promptTilesLit >= 128 ) {
                                promptGlow = 0;
                            }
                        }
                        count = 0;
                    }
                    for ( j = 0; j < 4; j++ ) {
                        for ( i = 0; i < 32; i++ ) {
                            if ( count & 0x20 ) {
                                break;
                            }
                            if ( promptTiles[j][i] ) {
                                if ( promptTiles[j][i] < 128 ) {
                                    promptTiles[j][i] += 2;
                                }
                                pp = &prompt[j * 32 + i][buf];
                                SetPolyFT4( pp );
                                SetSemiTrans( pp, 1 );
                                SetShadeTex( pp, 0 );
                                setRGB0( pp, promptTiles[j][i], promptTiles[j][i],
                                         promptTiles[j][i] );
                                pp->tpage = GetTPage( 0, 1, 896, 0 );
                                pp->clut = GetClut( 0, 482 );
                                setUV4( pp, i * 7, j * 4, ( i + 1 ) * 7, j * 4,
                                        i * 7, ( j + 1 ) * 4, ( i + 1 ) * 7, ( j + 1 ) * 4 );
                                setXY4( pp, 144 + i * 7, 392 + j * 4,
                                        144 + ( i + 1 ) * 7, 392 + j * 4,
                                        144 + i * 7, 392 + ( j + 1 ) * 4,
                                        144 + ( i + 1 ) * 7, 392 + ( j + 1 ) * 4 );
                                addPrim( ot, pp );
                            }
                        }
                    }
                    if ( promptTilesLit >= 128 && !( count & 0x20 ) ) {
                        if ( promptGlow < 96 ) {
                            promptGlow++;
                            count = 0;
                        }
                        pp = &prompt[4 * 32][buf];
                        SetPolyFT4( pp );
                        SetSemiTrans( pp, 1 );
                        SetShadeTex( pp, 0 );
                        setRGB0( pp, promptGlow, promptGlow, promptGlow );
                        pp->tpage = GetTPage( 0, 2, 896, 0 );
                        pp->clut = GetClut( 0, 482 );
                        setUV4( pp, 0, 0, 224, 0, 0, 16, 224, 16 );
                        setXY4( pp, 146, 394, 370, 394, 146, 410, 370, 410 );
                        addPrim( ot, pp );
                    }
                }
                if ( *demoSetting & DEMOF_DEMO ) {
                    for ( i = 0; i < 1; i++ ) {
                        for ( j = 0; j < 1; j++ ) {
                            pp = &badge[i + j][buf];
                            SetPolyFT4( pp );
                            SetSemiTrans( pp, semi );
                            SetShadeTex( pp, 0 );
                            setRGB0( pp, titleBright, titleBright, titleBright );
                            pp->tpage = GetTPage( 0, 1, 896, 16 );
                            pp->clut = GetClut( 0, 481 );
                            setUV4( pp, j * 63, 16 + i * 47, ( j + 1 ) * 63, 16 + i * 47,
                                    j * 63, 16 + ( i + 1 ) * 47,
                                    ( j + 1 ) * 63, 16 + ( i + 1 ) * 47 );
                            v0.vx = j * 63 - 31;
                            v0.vy = i * 47 - 23;
                            v1.vx = j * 63 + 32;
                            v1.vy = i * 47 - 23;
                            v2.vx = j * 63 - 31;
                            v2.vy = i * 47 + 24;
                            v3.vx = j * 63 + 32;
                            v3.vy = i * 47 + 24;
                            v0.vz = v1.vz = v2.vz = v3.vz = 0;
                            RotTransPers4( &v0, &v1, &v2, &v3, (long *)&pp->x0, (long *)&pp->x1,
                                           (long *)&pp->x2, (long *)&pp->x3, &p, &flag );
                            addPrim( ot, pp );
                        }
                    }
                }
                for ( i = 0; i < 2; i++ ) {
                    for ( j = 0; j < 2; j++ ) {
                        pp = &title[i * 2 + j][buf];
                        SetPolyFT4( pp );
                        SetSemiTrans( pp, 0 );
                        SetShadeTex( pp, 0 );
                        setRGB0( pp, titleBright, titleBright, titleBright );
                        pp->tpage = GetTPage( 1, 1, 640 + j * 128, i * 256 );
                        pp->clut = GetClut( 0, 483 );
                        if ( i == 0 ) {
                            setUV4( pp, 0, 0, 255, 0, 0, 255, 255, 255 );
                            setXY4( pp, j * 256, 0, j * 256 + 256, 0,
                                    j * 256, 256, j * 256 + 256, 256 );
                        } else {
                            setUV4( pp, 0, 0, 255, 0, 0, 224, 255, 224 );
                            setXY4( pp, j * 256, 256, j * 256 + 256, 256,
                                    j * 256, 480, j * 256 + 256, 480 );
                        }
                        addPrim( ot, pp );
                    }
                }
                pp = &glow[buf];
                SetPolyFT4( pp );
                SetSemiTrans( pp, 0 );
                SetShadeTex( pp, 0 );
                setRGB0( pp, titleBright, titleBright, titleBright );
                pp->tpage = GetTPage( 0, 1, 960, 0 );
                pp->clut = GetClut( 0, 480 );
                setUV4( pp, 0, 0, 224, 0, 0, 56, 224, 56 );
                setXY4( pp, 144, 216, 368, 216, 144, 272, 368, 272 );
                addPrim( ot, pp );
                Gfx_StepClutAnims();
                Gfx_RunVramQueue();
                frameStep = 1;
                DrawSync( 0 );
            }
        }
        VSync( 0 );
        count++;
        if ( runFlags & OPSTEP_MOVIE ) {
            Movie_SetDispEnv( &disp, &draw );
            PutDispEnv( &disp );
        } else {
            Gfx_CopyEnvs( &disp, &draw, buf, &ofs );
            PutDispEnv( &disp );
            PutDrawEnv( &draw );
        }
        SetDispMask( mask );
        if ( !( runFlags & OPSTEP_MOVIE ) ) {
            DrawOTag( ot + 511 );
        }
    }
quit:
    if ( *demoSetting & DEMOF_DISC ) {
        ResetGraph( 3 );
        Sys_Quit( 1, 0 );
        _96_init();
        LoadExec( "cdrom:\\MAINMENU.;1", 0x801FFFF0, 0 );
    } else {
        ResetGraph( 0 );
        Sys_Quit( 1, 0 );
        Sys_Reset();
    }
}

#else
INCLUDE_ASM("asm/opening/nonmatchings/title_main", main);
#endif
