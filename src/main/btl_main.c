// btl_main.c -- the battle's frame: its files (Btl_GetFile, the reads of Btl_LoadFile, the images),
// the set-up of a battle (context, field, camera, light, party, groups, records), entering,
// running, drawing and leaving it, the message and status boxes, the numbers, chances and moves;
// besides, main's debug meter and keys, the player's mode characters and the handwritten GTE
// drawers of the models' blocks (invented names, R7; boundary evidence in reports/units.md section
// 5)
// Starts at file offset 0x55710 of WILDARMS.EXE, formerly 55710.c; the file name is invented (R7).

#define LAYER_GLOW_COUNTS_AS_POINTER  /* decision I: see fld_layer.h */
#define FUNC_800647A0_UNPROTOTYPED  /* decision A: see Fld_DrawModeChars */
#include "common.h"
#include <libapi.h>
#include <rand.h>
#include <memory.h>
#include <strings.h>
#include "main/main.h"

// BUG: the original compiled this unit against a pointer declaration of fld_layer's layer counts
// layerGlowCounts (decision I): only the unreachable Btl_InitLayerPrims reads it, as a pointer.
// RULE-EXCEPTION: R2, retail loads it as an s32 * and stores through it; no declaration shared
// with fld_layer gives those bytes (an array of pointers, struct or union: 13 words differ)
extern s32              *layerGlowCounts;  // RULE-EXCEPTION: R2, decision I (see above)

// .sbss
s32 fieldClutAnim;
s32 readState;
s32 imageStep;
u8 partyNumCount;
u8 otherNumCount;

// .sbss commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2)
u8 D_800D2CAA;
u32 btlButtons;
s32 actingObjId;
s32 D_800D2CF4;
s32 D_800D2CF8;
s32 D_800D2D2C;
s32 D_800D2D40;
s32 D_800D2D54;
s32 D_800D2D5C;
s32 btlFrameMode;
s32 D_800D2D7C;
s32 effectHostOverlay;
btlObj_t *btlObjs;
btlLineSet_t *btlLineSets;
btlModel_t *btlModels;
btlAnimObj_t *btlAnimObjs;
btlEffect_t *btlEffects;
btlLine_t *btlLines;
actionFiles_t *actionFiles;
btlCtx_t *btlCtx;
s32 btlHoldFrames;
DR_MODE *btlNextDrMode;
s32 camShotKind;
s32 debugEncounter;
s16 partySize;
s16 btlEncounter;
s16 effectOverlay;
s16 summonPlace;
s16 effectBin;
s32 btlLinesUsed;
s16 btlBackdropId;
s16 D_800D2EE0;
s16 meterHolds[2];
btlFile_t *btlFile;
s16 meterPeaks[2];
s32 btlLoadState;
u8 *btlWorkFree;     // type open (see btl_main.h)
s16 btlEffectsLeft;

/* ===== The debug meter and keys ===== */

INCLUDE_ASM("asm/main/nonmatchings/btl_main", Sys_InitMeter);
#ifdef NON_MATCHING
/*
================
Sys_InitMeter

Sets up the bars of the debug meter (two buffers of meterPrims) from meterBars, and starts
root counter 1.

NON_MATCHING, MATCH-PENDING by review (lane 98): this spelling is byte-exact in US, and in EU under
cdk but for SetRCnt's target (EU's later libapi.h gives addiu -1 for ori 0xFFFF: the SDK, not this
source). It needs the colour and the bottom row read through address arithmetic, which a reader
would not type; the real spelling is open.
- The colour: retail keeps &meterBars[0].color in $fp (EU rematerialises it per use) and reads r0
  through its own giv, g0 and b0 as $fp + j * 10 + 2 / 4. Only an address taken as a value gives
  that (an ARRAY_REF folds the symbol into each load: 71 words off).
- The bottom row: with the colour alone, loop's force_movables hoists b0's X + 4 (the last user of
  X = sym + 4), so b0 gets its own giv and X no register (44 words off). Another X-relative use
  after b0 closes it: last through its address (*&...last, or ( &...first )[1], or a pointer to
  it as the permuter found). The same form for first alone gives US but not EU (56 words off).
- Not it: a row pointer, src++, setRGB0, setXY4, ( meterBars + j )->, a table pointer, an rgb
  pointer (also *rgb++), any mix of index and address forms without the bottom row.
Lead: the record's declared type (rows and colour as arrays reached through a pointer?)
================
*/
void Sys_InitMeter( void )
{
    POLY_F4 *bar;
    s32 i;
    s32 j;

    for ( i = 0; i < 2; i++ ) {
        bar = meterPrims[i];
        for ( j = 0; j < 8; j++, bar++ ) {
            SetPolyF4( bar );
            SetSemiTrans( bar, 0 );
            SetShadeTex( bar, 1 );
            bar->r0 = *meterBars[j].color;
            bar->g0 = *( meterBars[j].color + 1 );
            bar->b0 = *( meterBars[j].color + 2 );
            bar->x0 = 24;
            bar->y0 = meterBars[j].first;
            bar->x1 = 24;
            bar->y1 = meterBars[j].first;
            bar->x2 = 24;
            bar->y2 = *&meterBars[j].last;
            bar->x3 = 24;
            bar->y3 = *&meterBars[j].last;
        }
    }
    SetRCnt( RCntCNT1, 0xFFFF, RCntMdNOINTR );
    StartRCnt( RCntCNT1 );
}
#endif

/*
================
Sys_HoldMeterPeak

Keeps the peak of (value + 24) / div in meterPeaks[i] for 60 calls (meterHolds[i] counts down)
================
*/
void Sys_HoldMeterPeak( s32 value, s32 i, s32 div )
{
    s32 level;

    level = ( value + 24 ) / div;
    if ( meterPeaks[i] < level || meterHolds[i] == 0 ) {
        meterPeaks[i] = level;
        meterHolds[i] = 60;
    } else if ( --meterHolds[i] > 60 ) {
        meterHolds[i] = 60;
    }
}

/*
================
Sys_DrawMeter

Draws the debug meter into buffer buf: the horizontal-sync counts of frameTimer as bars (the
first two with a held peak), the frame step frameStep as a number
================
*/
void Sys_DrawMeter( u_long *ot, s32 buf )
{
    POLY_F4 *bar;
    RECT rect;
    DR_AREA *area;
    u32 div;
    u32 mode;

    if ( sysFlags & SYSF_METER ) {
        div = 1;
        if ( ( mode = vsyncMode ) != 0 ) {
            div = mode;
        }

        bar = &meterPrims[buf][0];
        bar->x1 = bar->x3 = ( frameTimer.workLine + 24 ) / div;
        AddPrim( ot, bar++ );
        Sys_HoldMeterPeak( frameTimer.workLine, 0, div );
        bar->x0 = bar->x2 = meterPeaks[0] - 1;
        bar->x1 = bar->x3 = meterPeaks[0];
        AddPrim( ot, bar );

        bar = &meterPrims[buf][2];
        bar->x1 = bar->x3 = ( frameTimer.drawLine + 24 ) / div;
        AddPrim( ot, bar++ );
        Sys_HoldMeterPeak( frameTimer.drawLine, 1, div );
        bar->x0 = bar->x2 = meterPeaks[1] - 1;
        bar->x1 = bar->x3 = meterPeaks[1];
        AddPrim( ot, bar );

        bar = &meterPrims[buf][6];
        bar->x1 = bar->x3 = ( frameTimer.vsyncLine + 24 ) / div;
        AddPrim( ot, bar );

        area = Sys_Print( 8, 220, ot, meterTextPrims[buf], "%d", frameStep );
        rect.x = 0;
        rect.y = buf * gameSettings.screenH;
        rect.w = gameSettings.screenW;
        rect.h = gameSettings.screenH;
        SetDrawArea( area, &rect );
        AddPrim( ot, area );
    }
}

// .sdata (after Sys_DrawMeter, whose literal "%d" comes first) and .data
s32 viewTurnSteps = 0;
// copied whole into the context by Btl_InitCtx (still asm; named objects or the initializers
// of its locals, open): a colour and a GPU code, in the order of the CVECTOR fields
CVECTOR btlTmdColorInit = { 0xFF, 0xFF, 0xFF, 0x00 };
CVECTOR btlColorGT3Init = { 0xFF, 0xFF, 0xFF, 0x34 };
CVECTOR btlColorG3Init = { 0xFF, 0xFF, 0xFF, 0x30 };
SVECTOR btlTurnInit = { 0 };
// the colour Btl_InitLight copies whole into ctx->light.backHome
CVECTOR btlLightColor = { 0x40, 0x40, 0x40, 0x00 };
// the file tables of the six kinds of Btl_GetFile, at fixed addresses
u_long **fieldFiles = (u_long **)0x80183000;
u_long **partyFiles = (u_long **)0x801A3000;
u_long **encounterFiles = (u_long **)0x801D0000;
u_long **monsterFiles = (u_long **)0x801D0800;
u_long **effectFiles = (u_long **)0x8017C000;
u_long **guardianFiles = (u_long **)0x801A5000;

// the eight time bars of the debug meter (Sys_InitMeter sets them up, Sys_DrawMeter draws them)
meterBar_t meterBars[8] = {
    { 0xE0, 0xE1, 0x00, 0xFF, 0x00 },
    { 0xDF, 0xE3, 0x00, 0xFF, 0x00 },
    { 0xE1, 0xE2, 0xFF, 0x00, 0x00 },
    { 0xDF, 0xE3, 0xFF, 0x00, 0x00 },
    { 0xE1, 0xE2, 0xC0, 0xC0, 0xC0 },
    { 0xDF, 0xE3, 0xC0, 0xC0, 0xC0 },
    { 0xE0, 0xE2, 0x00, 0x00, 0xFF },
    { 0x00, 0x00, 0x00, 0x00, 0xFF },
};
// copied whole into the context by Btl_InitCtx and Btl_InitLight
VECTOR btlCentreInit = { 0, 0, 0, 0 };
MATRIX btlShadowInit = { { { 0x1000, 0, 0 }, { 0, 0x1000, 0 }, { 0, 0, 0x1000 } }, { 0, 0, 0 } };
MATRIX btlColorMatrixInit = { { { 0, 0, 0x800 }, { 0, 0, 0x800 }, { 0, 0, 0x800 } }, { 0, 0, 0 } };
// per battle field (btlBackdropId): the backdrop's colour, and the width of the CLUT that
// Btl_StartFieldClutAnim cycles
btlFieldDef_t fieldDefs[67] = {
    { 0x70, 0x68, 0x30, 0x00 }, { 0x80, 0x80, 0x38, 0x00 }, { 0xC0, 0x98, 0x50, 0x00 },
    { 0xC0, 0xC0, 0xD0, 0x00 }, { 0x90, 0x60, 0x40, 0x00 }, { 0x20, 0x28, 0x08, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x20, 0x20, 0x48, 0x00 }, { 0x08, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0xB0, 0xC0, 0xF8, 0x00 }, { 0xB0, 0xC0, 0xF8, 0x00 },
    { 0x08, 0x08, 0x00, 0x00 }, { 0x08, 0x08, 0x00, 0x00 }, { 0x08, 0x00, 0x00, 0x00 },
    { 0x08, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x10 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x10 }, { 0x00, 0x08, 0x10, 0x00 }, { 0x00, 0x08, 0x08, 0x00 },
    { 0x08, 0x00, 0x00, 0x00 }, { 0x08, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x18, 0x00 },
    { 0x0A, 0x28, 0x6E, 0x00 }, { 0x08, 0x08, 0x00, 0x00 }, { 0x08, 0x08, 0x00, 0x00 },
    { 0x00, 0x08, 0x00, 0x00 }, { 0xB0, 0xB0, 0xB0, 0x00 }, { 0x00, 0x08, 0x08, 0x00 },
    { 0x08, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x08, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x32, 0x0A, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x18, 0x10, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x0A, 0x55, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
};
// values of btlEncounter and a flag, -1 ends (Btl_Reset)
eventEncounter_t eventEncounters[23] = {
    { 0x43, 0 }, { 0xD1, 0 }, { 0xD5, 0 }, { 0xE7, 0 }, { 0xE8, 0 }, { 0xE9, 0 },
    { 0xEA, 0 }, { 0xEB, 0 }, { 0xEC, 0 }, { 0xED, 0 }, { 0xEE, 0 }, { 0xF2, 0 },
    { 0xF6, 0 }, { 0xF7, 1 }, { 0xF8, 0 }, { 0xF9, 0 }, { 0xFA, 0 }, { 0xFB, 0 },
    { 0x37, 1 }, { 0xD6, 1 }, { 0xD7, 1 }, { 0xDE, 1 }, { -1, 0 },
};
// file names by index (Btl_LoadFile)
char *effectFileNames[13] = {
    "B07", "B14", "B08", "B13", "B03", "B06", "B02", "B04", "B05", "B11", "B09", "B10", "B12"
};
char *guardianFileNames[21] = {
    "BGD00", "BGD01", "BGD02", "BGD03", "BGD04", "BGD05", "BGD06",
    "BGD07", "BGD08", "BGD09", "BGD10", "BGD11", "BGD12", "BGD13",
    "BGD14", "BGD15", "BGD16", "BGD17", "BGD18", "BGD19", "BGD20"
};
// copied whole by Btl_LoadImages (encounterImageArea by btl_uppereffect too)
btlImageArea_t fieldImageArea0 = { 0x1C0, 0x100, 0x0, 0x1ED, 0x2A, 0x2B };
btlImageArea_t fieldImageArea1 = { 0x240, 0x100, 0x0, 0x1EF, 0x2E, 0x2F };
btlImageArea_t fieldImageArea2 = { 0x2C0, 0x0, 0x0, 0x1E6, 0x36, 0x37 };
btlImageArea_t partyImageArea = { 0x340, 0x0, 0x0, 0x1E8, 0x2E, 0x3A };
btlImageArea_t encounterImageArea = { 0x140, 0x0, 0x0, 0x1E0, 0x1, 0x2 };
btlImageArea_t overlayImageArea = { 0x140, 0x100, 0x0, 0x1EB, 0x0, 0x2 };

/*
================
Sys_ResetMeter

Resets root counter 1 after the frame (main, after Sys_DrawMeter): the meter's bars count
from here (invented name, R7)
================
*/
void Sys_ResetMeter( void )
{
    EnterCriticalSection();
    ResetRCnt( RCntCNT1 );
    ExitCriticalSection();
}

/*
================
Sys_DebugKeys

The debug view keys, with debug flag 0x1 of debugFlags: key 0x1000 turns the free view
(RUNF_DEBUG_VIEW) on, else off. While it is on, 0x1000000 ends it; with
SYSF_DEBUG, 0x8000000 starts an encounter (Fld_SetEncounter) where Fld_GetEncounterKind allows one
(and swallows pad), 0x2000000 steps the leader's layer. 0x4000000 with 0x500 toggles
SYSF_DEBUG_KEY.
On the field, with SYSF_DEBUG and with 0x2000 held, the keys turn and move the view
fldView (viewTurnSteps counts a step of 8 frames); then Fld_RedrawLayers rebuilds it
================
*/
u32 Sys_DebugKeys( u32 pad )
{
    view_t   *view;
    s32             moved;

    moved = 0;
    if ( debugFlags & 0x1 ) {
        if ( !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) ) {
            if ( pad & 0x1000 ) {
                runFlags |= RUNF_DEBUG_VIEW;
            } else {
                runFlags &= ~RUNF_DEBUG_VIEW;
            }
        }
        if ( runFlags < 0 ) {
            if ( pad & 0x1000000 ) {
                runFlags &= ~RUNF_DEBUG_VIEW;
            } else if ( sysFlags & SYSF_DEBUG ) {
                if ( pad & 0x8000000 ) {
                    if ( Fld_GetEncounterKind() ) {
                        Fld_SetEncounter( -1, -1, 0, 0, 0 );
                        pad = 0;
                        runFlags &= ~RUNF_DEBUG_VIEW;
                    }
                } else if ( pad & 0x2000000 ) {
                    gameState.leader->body.layer = ( gameState.leader->body.layer + 1 ) & 3;
                    gameState.player->anim.depth = gameState.leader->body.layer;
                    runFlags &= ~RUNF_DEBUG_VIEW;
                    gameState.player->layer = &fldLayers[gameState.leader->body.layer / 2];
                }
            }
        }
        if ( pad & 0x4000000 ) {
            if ( ( pad & 0x500 ) == 0x500 ) {
                sysFlags ^= SYSF_DEBUG_KEY;
                runFlags &= ~RUNF_DEBUG_VIEW;
            }
        }
        view = &fldView;
        if ( !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) && ( sysFlags & SYSF_DEBUG )
             && ( pad & 0x2000 ) ) {
            if ( pad & 0x4000000 ) {
                Gfx_ResetView( view );
                moved = -1;
            }
            if ( ( pad & 0x1 ) && view->rot.vx > -1024 ) {
                Gfx_TurnView( view, -32, 0, 0 );
                moved = -1;
            }
            if ( ( pad & 0x2 ) && view->rot.vx < 0 ) {
                Gfx_TurnView( view, 32, 0, 0 );
                moved = -1;
            }
            if ( viewTurnSteps == 0 ) {
                if ( pad & 0x4 ) {
                    viewTurnSteps = 8;
                }
                if ( pad & 0x8 ) {
                    viewTurnSteps = -8;
                }
            }
            if ( pad & 0x100 ) {
                Gfx_MoveView( view, 0, 0, -8 );
                moved = -1;
            }
            if ( pad & 0x200 ) {
                Gfx_MoveView( view, 0, 0, 8 );
                moved = -1;
            }
        }
        if ( viewTurnSteps > 0 ) {
            Gfx_TurnView( view, 0, 0, 64 );
            moved = -1;
            viewTurnSteps--;
        }
        if ( viewTurnSteps < 0 ) {
            Gfx_TurnView( view, 0, 0, -64 );
            moved = -1;
            viewTurnSteps++;
        }
        if ( moved ) {
            Fld_RedrawLayers( 0x30 );
        }
    }
    return pad;
}

/*
================
func_80066BB4

Empty; main passes it ot[4] + 1 and the buffer
================
*/
void func_80066BB4( u_long *ot, s32 buf )
{
}

/* ===== The player's mode characters ===== */

/*
================
Fld_DrawModeChars

Steps and prints the player record's eight one-character records into ot[4] of main()'s OTs:
one waiting (wait > 0) counts down while the mode mode.state is 3 and stops otherwise;
one running rises (rise by riseSpeed, which counts down to a restart, Fld_InitModeChar) and sways
(sway by swaySpeed, which turns at 0 with a new random speed of 8..23)
================
*/
void Fld_DrawModeChars( u_long **ot, s32 buf )
{
    fldPlayerMode_t     *mode;
    fldPlayerChar_t     *e;
    fldPlayer_t         *pl;
    void                *prim;
    s32                 i;

    prim = modeCharPrims[buf];
    mode = &gameState.player->mode;
    e = mode->chars;
    for ( i = 0; i < 8; i++, e++ ) {
        if ( e->wait > 0 ) {
            if ( mode->state == 3 ) {
                e->wait--;
            } else {
                e->wait = -1;
            }
        } else if ( e->wait == 0 ) {
            e->rise += e->riseSpeed;
            if ( --e->riseSpeed == 0 ) {
                if ( mode->state == 3 ) {
                    Fld_InitModeChar( e, 7 );
                } else {
                    e->wait = -1;
                }
            }
            if ( e->wait == 0 ) {
                e->sway += e->swaySpeed;
                if ( e->swaySpeed > 0 ) {
                    if ( --e->swaySpeed == 0 ) {
                        e->swaySpeed = -( ( rand() & 0xF ) + 8 );
                    }
                } else {
                    if ( ++e->swaySpeed == 0 ) {
                        e->swaySpeed = ( rand() & 0xF ) + 8;
                    }
                }
                // the record's offset from the screen centre as a short (AGENTS.md, lane 89): US
                // and EU (cdk) are exact with both casts; without them fold splits y's - 120 into
                // the sum (US 2 words, EU 1), and an s16 or s32 local computes x and y before the
                // pointer loads (US 17 or more)
                pl = gameState.player;
                // RULE-EXCEPTION: R25, decision A: the call has no prototype in scope (sys_print.h,
                // FUNC_800647A0_UNPROTOTYPED): retail passes both sums unnarrowed into its u16 and
                // s16 parameters; the prototype adds andi 0xFFFF and sll/sra 16 (US and EU)
                prim = Sys_Print(
                    pl->anim.pos.vx + (s16)( ( e->sway >> 5 ) + 160 ) + gameSettings.screenX,
                    pl->anim.pos.vy - (s16)( ( e->rise >> 5 ) - 120 ) - 32 + gameSettings.screenY,
                    ot[4] + 1, prim, e->text );
            }
        }
    }
}


/* ===== The model block drawers (handwritten GTE, ORIGINAL-ASM) ===== */

INCLUDE_ASM("asm/main/nonmatchings/btl_main", Btl_DrawBlockGT3);

INCLUDE_ASM("asm/main/nonmatchings/btl_main", Btl_DrawBlockGT3Lit);

INCLUDE_ASM("asm/main/nonmatchings/btl_main", func_80067074);

INCLUDE_ASM("asm/main/nonmatchings/btl_main", Btl_DrawFieldBlock);

INCLUDE_ASM("asm/main/nonmatchings/btl_main", Btl_DrawShadowBlock);

INCLUDE_ASM("asm/main/nonmatchings/btl_main", Btl_DrawBlockG3);

INCLUDE_ASM("asm/main/nonmatchings/btl_main", Btl_CastShadow);

/* ===== The battle's files ===== */

/*
================
Btl_GetFile

The loaded file id of kind 1..6
================
*/
u_long *Btl_GetFile( s32 kind, s32 id )
{
    switch ( kind ) {
    case 1:
        return fieldFiles[id];
    case 2:
        return partyFiles[id];
    case 3:
        return encounterFiles[id];
    case 4:
        return monsterFiles[id];
    case 5:
        return effectFiles[id];
    case 6:
        return guardianFiles[id];
    }
    // R36: no return for another kind; falls off the end as retail does, which leaves the range
    // test's 0 in $v0
}

/* ===== Start-up ===== */

/*
================
Btl_Init

Start-up of the battle system (invented name, R7; main's start-up): points the battle context at
0x80164000, puts the characters 0..2 in gameState.formation, clears the Force records and the
counts rounds and escapes, and sets up the two boxes (Btl_AddBoxes)
================
*/
void Btl_Init( void )
{
    s32 i;

    btlCtx = (btlCtx_t *)0x80164000;
    for ( i = 2; i >= 0; i-- ) {
        gameState.formation[i] = i;
    }
    Game_InitForces();
    gameState.escapes = 0;
    gameState.rounds = 0;
    Btl_AddBoxes();
    btlEncounter = -1;
    btlBackdropId = 0xFE;
    debugEncounter = 0;
    func_800995D0();
}

/*
================
Btl_InitLayerPrims

Marks ctx's layer dirty, clears the word layerGlowCounts points at, and makes the 625 POLY_FT4s of
each of the two buffers at layerGlowPrims opaque, shaded textured quads in its brightness

BUG: layerGlowCounts is fld_layer's layer counts; this unit saw it declared as a pointer, so the
store goes to whatever a count addresses. Unreachable: its only caller, Btl_InitLayer, is referenced
nowhere (no jal, data word or address pair in main, UT0.OVR or any CDEF, CDGD or CDSTG entry)
================
*/
void Btl_InitLayerPrims( btlCtx_t *ctx )
{
    POLY_FT4        *prim;
    s32             buf;
    s32             i;

    ctx->layer.flags |= LAYERF_DIRTY;
    *layerGlowCounts = 0;
    for ( buf = 0; buf < 2; buf++ ) {
        prim = layerGlowPrims[buf][0];
        for ( i = 0; i < 625; i++, prim++ ) {
            SetPolyFT4( prim );
            SetSemiTrans( prim, 0 );
            SetShadeTex( prim, 1 );
            prim->r0 = prim->g0 = prim->b0 = ctx->layer.bright;
        }
    }
}

/*
================
Btl_InitLayer

Sets up a map layer in the battle (invented name, R7), as the field's Fld_LoadLayers does: its view
layerView (scale 0x1120 in x and y), the tile set and the map from the files 0x3E and 0x3F of
Btl_GetFile's kind 0, the first of layerGrids, drawn and all dirty, then Btl_InitLayerPrims
================
*/
void Btl_InitLayer( btlCtx_t *ctx )
{
    u_long          *file0;
    u_long          *file1;
    u16             *hdr0;          // each file starts with two halfwords
    u16             *hdr1;

    file0 = Btl_GetFile( 0, 0x3E );
    file1 = Btl_GetFile( 0, 0x3F );
    ctx->layer.view = &ctx->layerView;
    Btl_ResetView( &ctx->layerView );
    ctx->layer.view->scale.vx = ctx->layer.view->scale.vy = 0x1120;
    hdr0 = (u16 *)file0;
    hdr1 = (u16 *)file1;
    ctx->layer.tileCount = hdr0[0];
    ctx->layer.cells = hdr1 + 2;
    ctx->layer.tiles = (fldTile_t *)( hdr0 + 2 );
    ctx->layer.cols = hdr1[0];
    ctx->layer.rows = hdr1[1];
    ctx->layer.grid = layerGrids;
    ctx->layer.flags = LAYERF_DRAWN | LAYERF_DIRTY_ALL;
    ctx->layer.grid->dirty = 1;
    ctx->layer.srcX = 0;
    ctx->layer.srcY = 0;
    ctx->layer.bright = 0xFF;
    Btl_InitLayerPrims( ctx );
}

/* ===== Setting up a battle ===== */

/*
================
Btl_ResetScreen

Sets ctx's screen centre (offsetX, offsetY) from the settings' screen offset about the screen's
centre, and its projection distance
================
*/
void Btl_ResetScreen( btlCtx_t *ctx )
{
    ctx->offsetX = gameSettings.screenX + SCREEN_CENTRE_X;
    ctx->offsetY = gameSettings.screenY + SCREEN_CENTRE_Y;
    ctx->projDist = BTL_PROJ_DIST;
}

// the battle overlay's work area at a fixed address: 32 effect records, 12 unit objects, then
// btlWorkFree's area (invented name)
#define BTL_WORK_AREA       0x8016B578
// the size of one party model's animation buffer, three of them from quadAreas (invented name)
#define BTL_ANIM_BUF_SIZE   0x1800

/*
================
Btl_InitCtx

Clears all of ctx and sets up a battle: the colours, vector, turn and matrix from .data, the
screen offsets (Btl_ResetScreen), and carves the pools: per buffer the POLY_FT3s, sprites and
DR_MODEs in layerTilePrims and the POLY_F3s and lines in layerUpperPrims; the objects, models and
parts in the second record of the field's quadLists (marked in use and empty, as Fld_InitQuadLists
does); the part data and vertices in layerGlowPrims; the effects and unit objects in the overlay's
work area; the party's animation buffers, and the party group ctx->groups.group[GROUP_PARTY]
================
*/
void Btl_InitCtx( btlCtx_t *ctx )
{
    s32             i;
    u8              *pool;

    memset( ctx, 0, sizeof( *ctx ) );
    ctx->tmdColor = btlTmdColorInit;
    ctx->colorGT3 = btlColorGT3Init;
    ctx->colorG3 = btlColorG3Init;
    ctx->centre = btlCentreInit;
    ctx->turn = btlTurnInit;
    ctx->shadowMatrix = btlShadowInit;
    Btl_ResetScreen( ctx );
    for ( i = 0; i < 2; i++ ) {
        pool = (u8 *)layerTilePrims[i];
        btlModelFT3s[i] = (POLY_FT3 *)pool;
        pool += 512 * sizeof( POLY_FT3 );
        btlNumPrims[i] = (POLY_FT4 *)pool;
        pool += 50 * sizeof( POLY_FT4 );
        btlDrModes[i] = (DR_MODE *)pool;
    }
    for ( i = 0; i < 2; i++ ) {
        pool = (u8 *)layerUpperPrims[i];
        btlModelF3s[i] = (POLY_F3 *)pool;
        pool += 512 * sizeof( POLY_F3 );
        btlLinePrims[i] = (LINE_G2 *)pool;
    }
    quadLists[1].used = 1;
    quadLists[1].count = 0;
    pool = (u8 *)quadLists[1].quads;
    btlAnimObjs = (btlAnimObj_t *)pool;
    pool += 72 * sizeof( btlAnimObj_t );
    btlModels = (btlModel_t *)pool;
    pool += 72 * sizeof( btlModel_t );
    btlLineSets = (btlLineSet_t *)pool;
    pool = (u8 *)layerGlowPrims;
    btlLines = (btlLine_t *)pool;
    pool += 256 * sizeof( btlLine_t );
    ctx->shadowVerts = (SVECTOR *)pool;
    pool = (u8 *)BTL_WORK_AREA;
    btlEffects = (btlEffect_t *)pool;
    pool += 32 * sizeof( btlEffect_t );
    btlObjs = (btlObj_t *)pool;
    ctx->effects = btlEffects;
    pool += 12 * sizeof( btlObj_t );
    for ( i = 0; i < 3; i++ ) {
        ctx->animBufs[i] = (u8 *)quadAreas + i * BTL_ANIM_BUF_SIZE;
    }
    btlWorkFree = pool;
    ctx->party = &ctx->groups.group[GROUP_PARTY];
    btlEffectsLeft = 0;
}

/*
================
Btl_InitField

Sets up the field model of the battle: file 0 of kind 1 in ctx->fieldTex, its textures at
0x1C0, 0x100 with CLUT row 0x1ED, the view fieldView, the grey colour 0x80 (red for field 10)
and the colour of fieldDefs[btlBackdropId]. The 8 bytes at sp+0x18 that nothing touches are a
declared local (decision B3); RECT is a guess, as in Btl_InitAnimObjs
================
*/
s32 Btl_InitField( btlCtx_t *ctx )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x8 (make eucheck: mixed)
    RECT            rect;
    btlMesh_t *tex;
    u_long          *file;

    file = Btl_GetFile( 1, 0 );
    tex = &ctx->fieldTex;
    ctx->fieldTex.data = (u8 *)file;
    ctx->fieldTex.recs = (u8 *)file + file[1];
    ctx->fieldTex.verts = tex->data + ( (u_long *)tex->data )[2];
    Btl_SetFieldTexture( tex, 0x1C0, 0x100, 0, 0x1ED, 0 );
    ctx->fieldFlags = 1;
    Btl_ResetView( &ctx->fieldView );
    ctx->fieldColorHome.r = ctx->fieldColorHome.g = ctx->fieldColorHome.b = 0x80;
    ctx->fieldColor = ctx->fieldColorHome;
    ctx->backdropColor.r = fieldDefs[btlBackdropId].r;
    ctx->backdropColor.g = fieldDefs[btlBackdropId].g;
    ctx->backdropColor.b = fieldDefs[btlBackdropId].b;
    Btl_ClearBattleStates( ctx, 0 );
    if ( btlBackdropId == 10 ) {
        ctx->fieldColorHome.r = 0x80;
        ctx->fieldColorHome.g = 0x20;
        ctx->fieldColorHome.b = 0x20;
        ctx->fieldColor = ctx->fieldColorHome;
    }
    Btl_MarkGroundFaces( tex );
    return 0;
}

/*
================
Btl_StartFieldClutAnim

Starts the CLUT animation of the battle field btlBackdropId (gfx_vram's Gfx_StartClutAnim: its
colour lists in file 0x29 of kind 1, the CLUT at row 0x1ED, fieldDefs' width) when it has one; the
record in fieldClutAnim, -1 none (invented name, R7)
================
*/
void Btl_StartFieldClutAnim( void )
{
    if ( fieldDefs[btlBackdropId].clutW != 0 ) {
        fieldClutAnim = Gfx_StartClutAnim( (u8 *)Btl_GetFile( 1, 0x29 ), 0, 0x1ED,
                                    fieldDefs[btlBackdropId].clutW, 1 );
    } else {
        fieldClutAnim = -1;
    }
}

/*
================
Btl_StopFieldClutAnim

Frees the field's CLUT animation fieldClutAnim (Btl_StartFieldClutAnim), if it has one, and runs
the VRAM queue (invented name, R7)
================
*/
void Btl_StopFieldClutAnim( void )
{
    if ( fieldClutAnim >= 0 ) {
        Gfx_StopClutAnim( fieldClutAnim );
    }
    Gfx_RunVramQueue();
}

/*
================
Btl_InitAnimObjs

Loads file 1 of kind 1 into each of the 72 records of btlAnimObjs and sets up their pointers
into it, flags and scale 0x1000 (ctx is not read). The 8 bytes at sp+0x10 that nothing touches
are a declared local (decision B3); RECT is a guess: the unit's file loaders (Btl_LoadImages) use
one, and nothing in the bytes tells the type
================
*/
s32 Btl_InitAnimObjs( btlCtx_t *ctx )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x8 (make eucheck: source)
    RECT            rect;
    btlAnimObj_t *obj;
    btlQuadAnim_t *mdl;
    s32             i;

    for ( i = 0; i < 72; i++ ) {
        obj = &btlAnimObjs[i];
        mdl = &obj->anim;
        mdl->file = Btl_GetFile( 1, 1 );
        mdl->entries = (fldAnimEntry_t *)( (u8 *)mdl->file + ( mdl->file[0] + 16 ) );
        mdl->frames = (fldAnimFrame_t *)( (u8 *)mdl->file + ( mdl->file[1] + 16 ) );
        mdl->parts = (fldAnimPart_t *)( (u8 *)mdl->file + ( mdl->file[2] + 16 ) );
        mdl->cells = (fldAnimCell_t *)( (u8 *)mdl->file + ( mdl->file[3] + 16 ) );
        mdl->entrySet = -1;
        mdl->shown = 1;
        mdl->entry = 0;
        mdl->paused = 0;
        mdl->loops = 0;
        obj->anim.scale.vz = 0x1000;
        obj->anim.scale.vy = 0x1000;
        obj->anim.scale.vx = 0x1000;
    }
    return 0;
}

/*
================
Btl_ResetCamera

Resets ctx's two moves cam.moves[0] and cam.moves[1] to start from their places
cam.home[0] (-800, -2048, -860) and cam.home[1] (0, -50, 0), with their handlers
cam.handler[0], cam.handler[1] at 0 and cam.lastHandler[0], cam.lastHandler[1] at -1; clears
the flags cam.flags and the turn cam.angles
================
*/
s32 Btl_ResetCamera( btlCtx_t *ctx )
{
    ctx->cam.home[CAM_EYE].vx = -800;
    ctx->cam.home[CAM_EYE].vy = -2048;
    ctx->cam.flags = 0;
    ctx->cam.home[CAM_EYE].vz = -860;
    ctx->cam.angles.vx = 0;
    ctx->cam.angles.vy = 0;
    ctx->cam.angles.vz = 0;
    Btl_ClearMove( &ctx->cam.moves[CAM_EYE] );
    Btl_SetMovePos( &ctx->cam.moves[CAM_EYE], &ctx->cam.home[CAM_EYE] );
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.lastHandler[CAM_EYE] = -1;
    ctx->cam.follow[CAM_EYE] = 0;
    ctx->cam.home[CAM_AT].vx = 0;
    ctx->cam.home[CAM_AT].vy = -50;
    ctx->cam.home[CAM_AT].vz = 0;
    Btl_ClearMove( &ctx->cam.moves[CAM_AT] );
    Btl_SetMovePos( &ctx->cam.moves[CAM_AT], &ctx->cam.home[CAM_AT] );
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
    ctx->cam.lastHandler[CAM_AT] = -1;
    ctx->cam.follow[CAM_AT] = 0;
    return 0;
}

/*
================
Btl_InitLight

Sets up the field's light: the point ctx->light.home (and the move light.move at it), the
colour matrix light.colorHome and the colour light.backHome, by the field btlBackdropId (2, 5, 8, 9
and 10 have their own), then the light's handler state

Btl_SetMovePos returns an int (implicit, see there) that this ignores; which of the three btl_model
callees before the handler stores returned one is a guess (decision T)
================
*/
s32 Btl_InitLight( btlCtx_t *ctx )
{
    ctx->light.flags = 0;
    ctx->light.home.vx = 0;
    ctx->light.home.vy = -800;
    ctx->light.home.vz = 0;
    ctx->light.colorHome = btlColorMatrixInit;
    ctx->light.backHome = btlLightColor;
    switch ( btlBackdropId ) {
    case 2:
        ctx->light.colorHome.m[0][2] = 0x800;
        ctx->light.colorHome.m[1][2] = 0x800;
        ctx->light.colorHome.m[2][2] = 0x800;
        ctx->light.backHome.r = 0x30;
        ctx->light.backHome.g = 0x30;
        ctx->light.backHome.b = 0x30;
        break;
    case 5:
        ctx->light.colorHome.m[0][2] = 0x555;
        ctx->light.colorHome.m[1][2] = 0x555;
        ctx->light.colorHome.m[2][2] = 0x555;
        ctx->light.backHome.r = 0x30;
        ctx->light.backHome.g = 0x30;
        ctx->light.backHome.b = 0x30;
        break;
    case 8:
        ctx->light.home.vx = 0;
        ctx->light.home.vy = 1600;
        ctx->light.home.vz = 0;
        ctx->light.colorHome.m[0][2] = 0x1000;
        ctx->light.colorHome.m[1][2] = 0x555;
        ctx->light.colorHome.m[2][2] = 0x555;
        ctx->light.backHome.r = 0x30;
        ctx->light.backHome.g = 0x30;
        ctx->light.backHome.b = 0x30;
        break;
    case 9:
        ctx->light.home.vx = 0;
        ctx->light.home.vy = 1600;
        ctx->light.home.vz = 0;
        ctx->light.colorHome.m[0][2] = 0x800;
        ctx->light.colorHome.m[1][2] = 0x800;
        ctx->light.colorHome.m[2][2] = 0x800;
        ctx->light.backHome.r = 0x40;
        ctx->light.backHome.g = 0x40;
        ctx->light.backHome.b = 0x40;
        break;
    case 10:
        ctx->light.home.vx = -464;
        ctx->light.home.vy = -656;
        ctx->light.home.vz = 432;
        ctx->light.colorHome.m[0][2] = 0x1000;
        ctx->light.colorHome.m[1][2] = 0x400;
        ctx->light.colorHome.m[2][2] = 0x400;
        ctx->light.backHome.r = 0x10;
        ctx->light.backHome.g = 0x10;
        ctx->light.backHome.b = 0x10;
        break;
    }
    ctx->light.angles.vx = 0;
    ctx->light.angles.vy = 0;
    ctx->light.angles.vz = 0;
    Btl_ClearMove( &ctx->light.move );
    Btl_SetMovePos( &ctx->light.move, &ctx->light.home );
    Btl_ResetLightColor( ctx );
    ctx->light.handler = LIGHTH_STOP;
    ctx->light.lastHandler = -1;
    ctx->light.unk_13C = 0;
    return 0;
}

/*
================
Btl_ClearEffects

Frees ctx's 32 effect records (step 0; invented name, R7)
================
*/
void Btl_ClearEffects( btlCtx_t *ctx )
{
    s32 i;

    for ( i = 0; i < 32; i++ ) {
        ctx->effects[i].step = 0;
    }
}

/*
================
Btl_BuildPartyList

Rebuilds the party list partyList from gameState.formation: the characters there that are in the
party, in the order of formation, then -1
================
*/
void Btl_BuildPartyList( void )
{
    s32 n;
    s32 i;
    s32 j;

    n = 0;
    for ( i = 0; i < 3; i++ ) {
        for ( j = 0; j < partySize; j++ ) {
            if ( gameState.formation[i] == gameState.party.ids[j] ) {
                partyList.ids[n++] = gameState.formation[i];
            }
        }
    }
    for ( ; n < 3; n++ ) {
        partyList.ids[n] = -1;
    }
}

// Retail keeps the address of Btl_RunPartyHandler in $s5 from the prologue (loop-invariant, frame
// 0x30); with the address in the store GCC loads it in the loop (frame 0x28). Byte-exact only
// with the local step, as Btl_Enter with its handler (decision S: EU (cdk) is exact with it
// too). Tried: the store at the top of the body, an up-counting clear loop
/*
================
Btl_InitParty

Sets up the party group ctx->groups.group[GROUP_PARTY]: partySize members, then per member i its
unit for character i of gameState (stats, states, gauges; step handler Btl_RunPartyHandler,
offsets (0, -50, 0) and (0, -70, -15))
================
*/
s32 Btl_InitParty( btlCtx_t *ctx )
{
    btlGroup_t          *group;
    btlUnit_t           *unit;
    s32                 i;
    s32                 j;
    // decision S: the handler's address in a local, set at the top; US and EU (cdk) exact only so
    s32                 (*step)( s32 idx, btlCtx_t *ctx, btlUnit_t *unit );

    step = Btl_RunPartyHandler;
    group = &ctx->groups.group[GROUP_PARTY];
    group->index = GROUP_PARTY;
    group->menuChoice = 0;
    group->name = 0;
    group->count = partySize;
    Btl_BuildPartyList();
    Btl_CopyPartyList();
    group->unk_77C = 0;
    for ( i = 0; i < 3; i++ ) {
        unit = &group->unit[i];
        unit->chr = &gameState.chars[i];
        unit->slot = i;
        unit->group = GROUP_PARTY;
        unit->def = NULL;
        unit->level = unit->chr->level;
        Btl_LoadHp( unit );
        Btl_LoadMp( unit );
        Btl_ClearStates( unit, 0 );
        Btl_SetupStats( unit, 0 );
        Btl_SetupElements( unit, 0 );
        Btl_UpdateGauge( unit, GAUGE_LOAD );
        Btl_ResetAbilities( unit, 0 );
        unit->radius = 50;
        unit->height = 50;
        unit->stealItem = 0;
        unit->stealChance = 0;
        unit->dropItem = 0;
        unit->dropChance = 0;
        unit->stolenGella = 0;
        unit->sizeKind = 2;
        unit->hits = 0;
        unit->hitAmount = 0;
        for ( j = 7; j >= 0; j-- ) {
            unit->effects[j] = NULL;
        }
        unit->home.vx = 0;
        unit->home.vy = 0;
        unit->home.vz = 0;
        unit->offset.vx = 0;
        unit->offset.vy = -50;
        unit->offset.vz = 0;
        unit->camOffset.vx = 0;
        unit->camOffset.vy = -70;
        unit->camOffset.vz = -15;
        memset( &unit->fileIds, 0, 4 );
        unit->beatenAnim = 16;
        unit->handler = 0;
        unit->stepFn = step;
        unit->objId = i;
        Btl_ClearMove( &unit->move );
        unit->scale = 0x1000;
    }
    return 0;
}

/*
================
func_80068394

Empty; no caller
================
*/
void func_80068394( void )
{
}

// One pointer to the groups (ctx + 0x50) reaches the count, the list, the groups and unk_2594,
// spilled to the stack, as retail. Btl_RunMonsterHandler's address is loaded in the loop into $a2,
// a reload register: a pseudo with no register, rematerialised, as for a local set at the top
/*
================
Btl_InitGroups

Sets up the groups of the battle file btlFile as ctx->groups.group[0..]: their list
ctx->groups.ids, then per group its record's units, each pointing at the record (def), with
its stats, states and gauges (99), its start from its slot (y at most 0), its offsets from the
record, step handler Btl_RunMonsterHandler and model id 3
================
*/
s32 Btl_InitGroups( btlCtx_t *ctx )
{
    btlGroups_t             *list;
    btlFileGroup_t   *rec;
    btlFileSlot_t    *slot;
    btlGroup_t              *group;
    btlUnit_t               *unit;
    s32                     g;
    s32                     i;
    s32                     j;
    s32                     n;
    // decision S: the handler's address in a local, set at the top; US and EU (cdk) exact only so
    s32                     (*step)( s32 idx, btlCtx_t *ctx, btlUnit_t *unit );

    step = Btl_RunMonsterHandler;
    list = &ctx->groups;
    list->count = btlFile->groupCount;
    for ( i = 0; i < list->count; i++ ) {
        list->ids[i] = i;
    }
    list->unk_2594 = 0;
    for ( g = 0; g < btlFile->groupCount; g++ ) {
        rec = &btlFile->groups[g];
        group = &list->group[g];
        group->index = g;
        group->menuChoice = 0;
        group->name = rec->monster.name;
        group->count = rec->monster.count;
        for ( i = 0; i < group->count; i++ ) {
            group->ids[i] = i;
        }
        group->unk_77C = 0;
        for ( n = 0; n < rec->monster.count; n++ ) {
            unit = &group->unit[n];
            unit->slot = n;
            unit->group = g;
            unit->chr = NULL;
            unit->def = &rec->monster;
            unit->level = rec->monster.level;
            slot = &rec->slots[n];
            Btl_LoadHp( unit );
            Btl_LoadMp( unit );
            Btl_ClearStates( unit, 0 );
            Btl_SetupStats( unit, 0 );
            Btl_SetupElements( unit, 0 );
            Btl_UpdateGauge( unit, GAUGE_RESET );
            Btl_ResetAbilities( unit, 0 );
            unit->stealItem = rec->monster.stealItem;
            unit->stealChance = rec->monster.stealChance;
            unit->dropItem = rec->monster.dropItem;
            unit->dropChance = rec->monster.dropChance;
            unit->radius = rec->monster.radius * 10;
            unit->height = rec->monster.height * 10;
            unit->sizeKind = rec->monster.sizeKind;
            unit->hits = 0;
            unit->hitAmount = 0;
            for ( j = 7; j >= 0; j-- ) {
                unit->effects[j] = NULL;
            }
            if ( slot->y > 0 ) {
                slot->y = 0;
            }
            unit->home.vx = slot->x;
            unit->home.vy = slot->y;
            unit->home.vz = slot->z;
            unit->offset.vx = rec->monster.offsetX;
            unit->offset.vy = rec->monster.offsetY;
            unit->offset.vz = rec->monster.offsetZ;
            unit->camOffset.vx = rec->monster.camOffsetX;
            unit->camOffset.vy = rec->monster.camOffsetY;
            unit->camOffset.vz = rec->monster.camOffsetZ;
            unit->beatenAnim = rec->monster.beatenAnim;
            unit->fileIds = slot->files.word;
            unit->handler = 0;
            unit->stepFn = step;
            Btl_ClearMove( &unit->move );
            unit->objId = 3;
            unit->scale = rec->monster.scale;
        }
    }
    return 0;
}

/*
================
Btl_LoadCameraHome

Sets ctx's two camera points cam.home[0] and cam.home[1] from the battle file
================
*/
void Btl_LoadCameraHome( btlCtx_t *ctx )
{
    ctx->cam.home[CAM_EYE].vx = btlFile->eyeX;
    ctx->cam.home[CAM_EYE].vy = btlFile->eyeY;
    ctx->cam.home[CAM_EYE].vz = btlFile->eyeZ;
    ctx->cam.home[CAM_AT].vx = btlFile->atX;
    ctx->cam.home[CAM_AT].vy = btlFile->atY;
    ctx->cam.home[CAM_AT].vz = btlFile->atZ;
}

/*
================
Btl_ResetRecords

Resets the battle's records: the flag (pad) of the 1200 vertices at ctx->shadowVerts, the views of
the 12 btlObjs records, the 72 btlAnimObjs and btlModels records and the 16 parts, and the
part records in use (btlLinesUsed); then sets up both buffers' primitives: 512 POLY_FT3 and
POLY_F3, 256 LINE_G2, the two screen-sized POLY_G4 of btlBackdrops and 50 POLY_FT4, all opaque
================
*/
s32 Btl_ResetRecords( btlCtx_t *ctx )
{
    btlObj_t            *obj;
    btlAnimObj_t        *rec;
    btlModel_t          *model;
    btlLineSet_t        *part;
    POLY_FT3            *ft3;
    POLY_F3             *f3;
    LINE_G2             *line;
    POLY_G4             *g4;
    POLY_FT4            *ft4;
    s32                 i;
    s32                 j;

    for ( i = 0; i < 1200; i++ ) {
        ctx->shadowVerts[i].pad = 0;
    }
    for ( j = 0; j < 12; j++ ) {
        obj = &btlObjs[j];
        obj->flags = 0;
        Btl_ResetView( &obj->view );
    }
    for ( j = 0; j < 72; j++ ) {
        rec = &btlAnimObjs[j];
        rec->flags = 0;
        Btl_ResetView( &rec->view );
    }
    for ( j = 0; j < 72; j++ ) {
        model = &btlModels[j];
        model->used = 0;
        Btl_ResetView( &model->view );
    }
    btlLinesUsed = 0;
    for ( j = 0; j < 16; j++ ) {
        part = &btlLineSets[j];
        part->used = 0;
        Btl_ResetView( &part->view );
    }
    for ( j = 0; j < 2; j++ ) {
        ft3 = btlModelFT3s[j];
        for ( i = 0; i < 512; i++, ft3++ ) {
            SetPolyFT3( ft3 );
            SetSemiTrans( ft3, 0 );
            SetShadeTex( ft3, 0 );
        }
        f3 = btlModelF3s[j];
        for ( i = 0; i < 512; i++, f3++ ) {
            SetPolyF3( f3 );
            SetSemiTrans( f3, 0 );
        }
        line = btlLinePrims[j];
        for ( i = 0; i < 256; i++, line++ ) {
            SetLineG2( line );
            SetSemiTrans( line, 0 );
        }
        g4 = btlBackdrops[j];
        for ( i = 0; i < 2; i++, g4++ ) {
            SetPolyG4( g4 );
            SetSemiTrans( g4, 0 );
            setXY4( g4, 0, 0, 320, 0, 0, 240, 320, 240 );
        }
        ft4 = btlNumPrims[j];
        for ( i = 0; i < 50; i++, ft4++ ) {
            SetPolyFT4( ft4 );
            SetSemiTrans( ft4, 0 );
            SetShadeTex( ft4, 0 );
        }
    }
    return 0;
}

/*
================
Btl_Reset

Resets parts of the battle by the bits of what: 0x1 the state flags and counters (with system
flag 0x2 flags 0x9, and 0x10 or 0x30 for a btlEncounter listed in eventEncounters; else
Btl_RollSurprise) and every unit's flags; 0x2 the units and the party order; 0x4 the handlers 2,
3 and 10; 0x8 orderPos and handler 11
================
*/
void Btl_Reset( btlCtx_t *ctx, s32 what )
{
    btlGroup_t          *group;
    btlUnit_t           *unit;
    s32                 id;     // the unit's index in its group's unit, in both loops
    s32                 i;
    s32                 j;

    if ( what & 0x1 ) {
        ctx->flags = 0;
        ctx->rounds = 0;
        monstersBeaten = 0;
        if ( runFlags & RUNF_SCRIPT ) {
            ctx->unk_A = 0;
            ctx->flags |= 0x9;
            for ( i = 0; eventEncounters[i].id >= 0; i++ ) {
                if ( btlEncounter == eventEncounters[i].id ) {
                    ctx->flags |= 0x10;
                    if ( eventEncounters[i].gella ) {
                        ctx->flags |= 0x20;
                    }
                    break;
                }
            }
        } else {
            ctx->unk_A = 0;
            Btl_RollSurprise( ctx );
        }
        ctx->dropCount = 0;
        ctx->extraGella = 0;
        ctx->gella = 0;
        ctx->exp = 0;
        for ( i = 0; i < partySize; i++ ) {
            id = partyList.ids[i];
            unit = &ctx->party->unit[id];
            unit->flags = 0;
        }
        for ( i = 0; i < ctx->groups.count; i++ ) {
            group = &ctx->groups.group[ctx->groups.ids[i]];
            for ( j = 0; j < group->count; j++ ) {
                id = group->ids[j];
                unit = &group->unit[id];
                unit->flags = 0;
            }
        }
    }
    if ( what & 0x2 ) {
        Btl_RefreshUnits( 1 );
        Btl_RankPartyBySpeed();
    }
    if ( what & 0x4 ) {
        Btl_ForEachUnit( ctx, UNITS_CLEAR_CMDS );
        Btl_ForEachUnit( ctx, UNITS_CANCEL_FORCE );
        Btl_ForEachUnit( ctx, UNITS_CLEAR_FLAGS );
    }
    if ( what & 0x8 ) {
        ctx->orderPos = 0;
        Btl_StepAllStates();
        Btl_ForEachUnit( ctx, UNITS_ANIM_FLAG );
    }
}

/*
================
Btl_CountRounds

Books the battle's counts (BTL_STATE_END; invented name, R7): caps gameState.escapes at 9999 and
ctx->rounds at 999, and adds ctx->rounds to gameState.rounds, capped at 9999
================
*/
void Btl_CountRounds( btlCtx_t *ctx )
{
    if ( gameState.escapes >= 10000 ) {
        gameState.escapes = 9999;
    }
    if ( ctx->rounds >= 1000 ) {
        ctx->rounds = 999;
    }
    gameState.rounds += ctx->rounds;
    if ( gameState.rounds >= 10000 ) {
        gameState.rounds = 9999;
    }
}

/* ===== Entering, running and leaving a battle ===== */

/*
================
Btl_Start

Starts a battle: sets up btlCtx (Btl_InitCtx), sets system flag 0x40000000, counts the
battles in gameState.battles (up to 0xFFFF), takes the field btlBackdropId from Btl_GetBackdrop,
runs Snd_PlayMusic on btlMusic and resets the context's moves and parts
================
*/
void Btl_Start( s32 arg0 )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    Btl_InitCtx( ctx );
    runFlags |= RUNF_BATTLE;
    Fld_ShowLayers( 0 );
    btlLoadState = 0;
    if ( gameState.battles < 0xFFFF ) {
        gameState.battles++;
    }
    btlBackdropId = Btl_GetBackdrop();
    D_800D2EE0 = 0;
    Snd_PlayMusic( btlMusic );
    Btl_ResetCamera( ctx );
    Btl_InitLight( ctx );
    Btl_ClearEffects( ctx );
    // RULE-EXCEPTION: R25, as in btl_state's Btl_StateInput: func_800995D8 is an empty void (void)
    // in btl_auto, but retail passes (ctx, 0); its prototype is open, so the call has none
    func_800995D8( ctx, 0 );
    D_800D2CAA = 0;
}

/*
================
Btl_Enter

Enters the battle (invented name, R7): once the read of Btl_LoadFile is done (btlLoadState -1),
sets up the battle: the files
(Btl_LoadImages kind 1), the field, the parts and models, the state handler Btl_RunState at state
0, mode 2 of Btl_SetVSyncMode, the controllers' flag 0x80, the two boxes, and clears the
battle's counters (D_800D2D40 to 0x40)

Byte-exact only with the local handler, which makes GCC load Btl_RunState's address into $s2
at the entry as retail does; with the address in the store it is loaded at the store. Decision
S: EU (cdk) is exact with it too. Tried: a loop around the wait (no change)
================
*/
void Btl_Enter( void )
{
    btlCtx_t *ctx;
    // decision S: the handler's address in a local, set at the top; US and EU (cdk) exact only so
    s32 (*handler)( s32 state, btlCtx_t *ctx );

    ctx = btlCtx;
    handler = Btl_RunState;
    if ( btlLoadState != -1 ) {
        Btl_LoadFile( 1, 0 );
        if ( btlLoadState != -1 ) {
            return;
        }
    }
    Btl_LoadImages( 1 );
    Btl_InitField( ctx );
    Btl_StartFieldClutAnim();
    Btl_InitAnimObjs( ctx );
    Btl_InitParty( ctx );
    Btl_ResetRecords( ctx );
    ctx->step = 0;
    ctx->state = 0;
    ctx->stateFn = handler;
    Btl_SetVSyncMode( 2 );
    ctx->pressed = 0;
    ctx->buttons = 0;
    padBlock.flags |= MOUSEF_OFF;
    Btl_OpenBoxes( ctx );
    Gfx_StartFade( 1 );
    D_800D2CF4 = 0;
    btlFrameMode = BTLMODE_RUN;
    D_800D2D2C = 0;
    D_800D2CF8 = 0;
    D_800D2D7C = 0;
    actingObjId = 0;
    D_800D2D5C = 0;
    D_800D2D40 = 0x40;
    D_800D2D54 = 0;
}

/*
================
Btl_RestoreFieldQuads

Sets up the quads of fld_anim's second quadLists record as POLY_FT4s, both buffers
================
*/
void Btl_RestoreFieldQuads( void )
{
    s32 i;
    s32 j;

    for ( i = 0; i < 256; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            SetPolyFT4( &quadLists[1].quads[i].poly[j] );
        }
    }
}

/*
================
Btl_Leave

Leaves the battle (Btl_Frame, step bit 0x8000 or the debug keys): the field's CLUT animation,
the boxes, the field's quads (Btl_RestoreFieldQuads), no encounter or field, the controllers'
flag 0x80 and system flag 0x40000000 off, the field's layers back (invented name, R7)
================
*/
void Btl_Leave( void )
{
    Btl_StopFieldClutAnim();
    Btl_CloseBoxes();
    Btl_RestoreFieldQuads();
    btlEncounter = -1;
    btlBackdropId = 0xFE;
    DrawSync( 0 );
    padBlock.flags &= ~MOUSEF_OFF;
    runFlags &= ~RUNF_BATTLE;
    Fld_ShowLayers( 1 );
    Fld_Resume( RUNF_BATTLE );
}

/*
================
Btl_Frame

The battle's frame with the buttons pad (kept in btlButtons and ctx->buttons, the new presses
in pressed): waits for the read of Btl_Enter first; in BTLMODE_CAMERA (btlFrameMode; left with
button 0x08000000) the buttons move the camera; in BTLMODE_RUN runs the state handler, the
effects and the camera and light handlers, in BTLMODE_HOLD counts btlHoldFrames down. Returns pad
================
*/
s32 Btl_Frame( u32 pad )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    btlButtons = pad;
    if ( !( runFlags & RUNF_BATTLE ) ) {
        return pad;
    }
    if ( btlLoadState != -1 ) {
        Btl_Enter();
        // R36: no value, as retail: $v0 is what Btl_Enter left
        return;
    }
    ctx->pressed = ~ctx->buttons & pad;
    ctx->buttons = pad;
    if ( btlFrameMode & BTLMODE_CAMERA ) {
        if ( pad & 0x08000000 ) {
            pad &= ~0x08000000;
            btlFrameMode &= ~BTLMODE_CAMERA;
        }
        Btl_PadCamera( pad, ctx );
    }
    switch ( btlFrameMode ) {
    case BTLMODE_RUN:
        if ( ( debugFlags & 0x1 ) && ( pad & 0x08000000 ) ) {
            btlFrameMode = BTLMODE_CAMERA;
        }
        ctx->stateFn( ctx->state, ctx );
        Btl_ListEffects();
        Btl_RunUpperEffects( ctx );
        Btl_RunEffects( ctx );
        Btl_StepFieldColor( ctx );
        Btl_StepLightColor( ctx );
        Btl_RunCamEye( ctx, &ctx->cam );
        Btl_RunCamAt( ctx, &ctx->cam );
        Btl_ShakeCamera( ctx );
        Btl_RunLight( ctx, &ctx->light );
        Btl_AnimateObjs( ctx );
        break;
    case BTLMODE_HOLD:
        if ( --btlHoldFrames == 0 ) {
            btlFrameMode = BTLMODE_RUN;
        }
        break;
    }
    if ( !( runFlags & RUNF_MENU ) ) {
        if ( ( ctx->step & 0x8000 )
             || ( ( sysFlags & SYSF_DEBUG ) && ( pad & 0x04000A00 ) == 0x04000A00 ) ) {
            Btl_Leave();
        }
    }
    return pad;
}

/*
================
Btl_Draw

With system flag 0x40000000 and the battle read done, draws the battle into the OTs ot[] of
buffer buf: the moves of the camera and the light are scaled down by 256 for the frame, the GTE
set up for the camera (Btl_SetCamera), then the field, the parts, the models, the effects, the
numbers and the panels, and the moves scaled back up
================
*/
void Btl_Draw( u_long **ot, s32 buf )
{
    btlCtx_t *ctx;
    SVECTOR         rot;
    SVECTOR         v;
    VECTOR          out;

    ctx = btlCtx;
    if ( ( runFlags & RUNF_BATTLE ) && btlLoadState == -1 ) {
        btlNextDrMode = btlDrModes[buf];
        Btl_DivMovePos( &ctx->cam.moves[CAM_EYE], 0x100 );
        Btl_DivMovePos( &ctx->cam.moves[CAM_AT], 0x100 );
        Btl_DivMovePos( &ctx->light.move, 0x100 );
        Btl_SetCamera( ctx, &v, &out, &rot );
        Btl_DrawObjs( ot, buf, &v, &out );
        Btl_DrawLineSets( ot, buf, &v, &out );
        Btl_DrawModels( ot, buf, &v, &out );
        if ( ctx->fieldFlags ) {
            Btl_DrawField( ot, buf, &v, &out );
        }
        Btl_DrawAnimObjs( ot, buf, &v, &out );
        Btl_RunStateEffects( ot, buf );
        Btl_DrawBoxes( ctx, ot, buf );
        Btl_DrawNums( ctx, ot, buf );
        Btl_MulMovePos( &ctx->cam.moves[CAM_EYE], 0x100 );
        Btl_MulMovePos( &ctx->cam.moves[CAM_AT], 0x100 );
        Btl_MulMovePos( &ctx->light.move, 0x100 );
        Btl_UpdateObjTints( ctx );
    }
}

/*
================
Btl_ListEffects

Lists the effect records in use in btlEffectList, -1 after the last
================
*/
void Btl_ListEffects( void )
{
    btlEffect_t *effect;
    s32 n;
    s32 i;

    for ( i = 0; i < 32; i++ ) {
        btlEffectList[i] = -1;
    }
    effect = btlEffects;
    n = 0;
    for ( i = 0; i < 32; i++, effect++ ) {
        if ( effect->step != 0 ) {
            btlEffectList[n++] = i;
        }
    }
}

/* ===== Reading the files ===== */

/*
================
Btl_StepRead

Steps the read of file id[i] (binFileIds) into buf: mode 0 polls, mode 1 advances the state
readState. Returns 1 once the file is in (state 99)
================
*/
s32 Btl_StepRead( s32 mode, s32 i, s32 offset, u_long *buf, s32 size )
{
    s32 done;
    s32 ret;

    done = 0;
    switch ( mode ) {
    case 0:
        switch ( readState ) {
        case 1:
            if ( Cd_Wait( 0 ) < 0 ) {
                readState = 5;
            } else {
                readState = 3;
            }
            break;
        case 2:
            readState = 4;
            break;
        }
        break;
    case 1:
        switch ( readState ) {
        case 0:
            readState = 1;
            Cd_SeekAt( &binFileIds[i], offset );
            break;
        case 1:
            ret = Cd_Poll();
            if ( ret < 0 ) {
                readState--;
            } else if ( ret == 0 ) {
                Cd_Read( &binFileIds[i], buf, size );
                readState++;
            }
            break;
        case 2:
            ret = Cd_SectorsLeft();
            if ( ret < 0 ) {
                readState = 0;
            } else if ( ret == 0 ) {
                readState = 99;
            }
            break;
        case 3:
            Cd_Read( &binFileIds[i], buf, size );
            readState++;
            // fall through
        case 4:
            if ( Cd_Wait( 1 ) < 0 ) {
                do {
                    do {
                        Cd_SeekAt( &binFileIds[i], offset );
                    } while ( Cd_Wait( 0 ) < 0 );
                    Cd_Read( &binFileIds[i], buf, size );
                } while ( Cd_Wait( 1 ) < 0 );
            } else {
                readState = 99;
            }
            break;
        case 5:
            do {
                do {
                    Cd_SeekAt( &binFileIds[i], offset );
                } while ( Cd_Wait( 0 ) < 0 );
                Cd_Read( &binFileIds[i], buf, size );
            } while ( Cd_Wait( 1 ) < 0 );
            break;
        case 99:
            done = 1;
            break;
        }
        break;
    }
    return done;
}

/*
================
Btl_LoadFile

Loads one of the battle's files, by kind: 1 the field (btlBackdropId) to 0x80183000, 2 and 5 the
monsters to 0x801A3000 (file 2 with scriptBlock's variable 19 set, else 1), 3 and 4 the two
parts of btlEncounter's file to 0x801D0000 and 0x801D0800, 6 the summon place summonPlace, 7 file
effectBin + 5 to 0x8017C000. With SYSF_FILES the file is read from the disc a step
per call (Btl_StepRead; kind 1 by its own state btlLoadState), and kind 10 * k first polls the
read in progress; without it kind 10 * k copies the file from the development kit's memory at
0x80200000.. or reads it by name (Cd_ReadHost). cont 0 starts a new read. Returns 1 once
the file is in; Btl_CueSkillSound runs when a kind 6 or 7 read has just finished
================
*/
s32 Btl_LoadFile( s32 kind, s32 cont )
{
    char    path[2][100];
    s32     done;
    s32     state;
    s32     ret;
    s32     n;          // RULE-EXCEPTION: R30, the file number of kinds 2 and 5 and the offset
                        // of the others: retail builds the file number in $a2, the offset's
                        // register, and copies it to $a1 for the call (a local of its own
                        // goes straight to $a1)
    s32     size;

    done = 0;
    if ( cont == 0 ) {
        readState = 0;
    }
    state = readState;
    switch ( kind ) {
    case 1:
        readState = 0;
        n = btlBackdropId * 0x3A000;
        if ( sysFlags & SYSF_FILES ) {
            switch ( btlLoadState ) {
            case 0:
                Cd_SeekAt( binFileIds, n );
                btlLoadState++;
                break;
            case 1:
                ret = Cd_Poll();
                if ( ret < 0 ) {
                    btlLoadState--;
                } else if ( ret == 0 ) {
                    Cd_Read( binFileIds, (u_long *)0x80183000, 0x3A000 );
                    btlLoadState++;
                }
                break;
            case 2:
                ret = Cd_SectorsLeft();
                if ( ret < 0 ) {
                    btlLoadState = 0;
                } else if ( ret == 0 ) {
                    done = 1;
                    btlLoadState = -1;
                }
                break;
            }
        } else {
            memcpy( (void *)0x80183000, (void *)0x80200000, 0x3A000 );
            btlLoadState = -1;
        }
        break;
    case 20:
    case 50:
        if ( sysFlags & SYSF_FILES ) {
            done = Btl_StepRead( 0, 0, 0, NULL, 0 );
        } else {
            if ( kind == 50 ) {
                memcpy( (void *)0x801A3000, (void *)0x80280000, 0x2D000 );
            } else {
                memcpy( (void *)0x801A3000, (void *)0x80280000, 0x35800 );
            }
            break;
        }
        // fall through
    case 2:
    case 5:
        if ( kind == 5 || kind == 50 ) {
            size = 0x2D000;
        } else {
            size = 0x35800;
        }
        n = BIN_CDPL00;
        if ( scriptBlock.vars[19].n != 0 ) {
            n = BIN_CDPL01;
        }
        if ( sysFlags & SYSF_FILES ) {
            done = Btl_StepRead( 1, n, 0, (u_long *)0x801A3000, size );
        }
        break;
    case 30:
        if ( sysFlags & SYSF_FILES ) {
            Btl_StepRead( 0, 0, 0, NULL, 0 );
        } else {
            memcpy( (void *)0x801D0000, (void *)0x80300000, 0x20000 );
            break;
        }
        // fall through
    case 3:
        n = btlEncounter * 0x47800;
        if ( sysFlags & SYSF_FILES ) {
            done = Btl_StepRead( 1, BIN_CDEN, n, (u_long *)0x801D0000, 0x20000 );
        }
        break;
    case 40:
        if ( sysFlags & SYSF_FILES ) {
            Btl_StepRead( 0, 0, 0, NULL, 0 );
        } else {
            memcpy( (void *)0x801D0800, (void *)0x80380000, 0x27800 );
            break;
        }
        // fall through
    case 4:
        n = btlEncounter * 0x47800 + 0x20000;
        if ( sysFlags & SYSF_FILES ) {
            done = Btl_StepRead( 1, BIN_CDEN, n, (u_long *)0x801D0800, 0x27800 );
        }
        break;
    case 60:
        if ( sysFlags & SYSF_FILES ) {
            Btl_StepRead( 0, 0, 0, NULL, 0 );
        } else {
            strcpy( path[0], guardianFileNames[summonPlace] );
            strcpy( path[1], "BATL\\BIN\\" );
            strcat( path[1], guardianFileNames[summonPlace] + 1 );
            Cd_ReadHost( path[0], fileExts[0], (void *)0x801A3000, 0x2000 );
            Cd_ReadHost( path[1], fileExts[2], (void *)0x801A5000, 0x2B000 );
        }
        // fall through
    case 6:
        n = summonPlace * 0x2D000;
        if ( sysFlags & SYSF_FILES ) {
            done = Btl_StepRead( 1, BIN_CDGD, n, (u_long *)0x801A3000, 0x2D000 );
            if ( readState == 99 && state != readState ) {
                Btl_CueSkillSound();
            }
        } else if ( kind == 60 ) {
            Btl_CueSkillSound();
        }
        break;
    case 70:
        if ( sysFlags & SYSF_FILES ) {
            Btl_StepRead( 0, 0, 0, NULL, 0 );
        } else {
            Cd_ReadHost( effectFileNames[effectHostOverlay], fileExts[0], (void *)0x8017C000,
                         0x7000 );
        }
        // fall through
    case 7:
        n = effectOverlay * 0x7000;
        if ( sysFlags & SYSF_FILES ) {
            done = Btl_StepRead( 1, effectBin + BIN_CDEF, n, (u_long *)0x8017C000, 0x7000 );
            if ( readState == 99 && state != readState ) {
                Btl_CueSkillSound();
            }
        } else if ( kind == 70 ) {
            Btl_CueSkillSound();
        }
        break;
    }
    return done;
}

/*
================
Btl_LoadImages

Loads one part of the battle's images to VRAM, by kind (invented name, R7): each btlImageArea_t
names an image place (x, y), a CLUT row (clutX, clutY) and the file ids of both of one kind of
Btl_GetFile. Kind 1: the areas fieldImageArea0 (2 steps), fieldImageArea1 (4) and
fieldImageArea2 (2) of kind 1, and keeps partyImageArea in imageAreas[0]; kind 2: three steps of
kind 2 from there and encounterImageArea into imageAreas[1] (imageStep 99 when called again out
of turn); kind 3: the six slots of the battle file (btlFile->imageKinds) of kind 3 from there, by
their widths; kind 4: overlayImageArea of kind 6; kind 7: overlayImageArea with the entry
actionFiles's ids of kind 5. Returns 1 once kinds 2..4 and 7 are done
================
*/
s32 Btl_LoadImages( s32 kind )
{
    btlImageArea_t area0;
    btlImageArea_t area1;
    btlImageArea_t area2;
    btlImageArea_t area;
    RECT             rect;
    btlImageArea_t *pa;
    s32              i;
    s32              done;

    done = 0;
    switch ( kind ) {
    case 1:
        imageStep = 0;
        area0 = fieldImageArea0;
        pa = &area0;
        for ( i = 0; i < 2; i++ ) {
            setRECT( &rect, pa->clutX, pa->clutY, 0x100, 1 );
            DrawSync( 0 );
            LoadImage( &rect, Btl_GetFile( 1, pa->clutFile ) );
            setRECT( &rect, pa->x, pa->y, 0x40, 0x100 );
            Sys_LzLoadImage( &rect, (u8 *)Btl_GetFile( 1, pa->imageFile ) );
            pa->clutY++;
            pa->x += 0x40;
            pa->clutFile += 2;
            pa->imageFile += 2;
        }
        area1 = fieldImageArea1;
        pa = &area1;
        for ( i = 0; i < 4; i++ ) {
            setRECT( &rect, pa->clutX, pa->clutY, 0x100, 1 );
            DrawSync( 0 );
            LoadImage( &rect, Btl_GetFile( 1, pa->clutFile ) );
            setRECT( &rect, pa->x, pa->y, 0x40, 0x100 );
            Sys_LzLoadImage( &rect, (u8 *)Btl_GetFile( 1, pa->imageFile ) );
            pa->clutY++;
            pa->x += 0x40;
            pa->clutFile += 2;
            pa->imageFile += 2;
        }
        area2 = fieldImageArea2;
        pa = &area2;
        for ( i = 0; i < 2; i++ ) {
            setRECT( &rect, pa->clutX, pa->clutY, 0x100, 1 );
            DrawSync( 0 );
            LoadImage( &rect, Btl_GetFile( 1, pa->clutFile ) );
            setRECT( &rect, pa->x, pa->y, 0x40, 0x100 );
            Sys_LzLoadImage( &rect, (u8 *)Btl_GetFile( 1, pa->imageFile ) );
            pa->clutY++;
            pa->x += 0x40;
            pa->clutFile += 2;
            pa->imageFile += 2;
        }
        imageAreas[0] = partyImageArea;
        return done;
    case 2:
        pa = &imageAreas[0];
        switch ( imageStep ) {
        case 0:
            for ( i = 0; i < 3; i++ ) {
                setRECT( &rect, pa->clutX, pa->clutY, 0x100, 1 );
                DrawSync( 0 );
                LoadImage( &rect, Btl_GetFile( 2, pa->clutFile ) );
                setRECT( &rect, pa->x, pa->y, 0x40, 0x100 );
                Sys_LzLoadImage( &rect, (u8 *)Btl_GetFile( 2, pa->imageFile ) );
                pa->x += 0x40;
                pa->imageFile += 1;
                pa->clutY++;
                pa->clutFile += 4;
            }
            imageStep++;
            // fall through
        case 1:
            imageStep = 0;
            imageAreas[1] = encounterImageArea;
            done = 1;
            break;
        default:
            imageAreas[1] = encounterImageArea;
            imageStep = 99;
            done = 1;
            break;
        }
        break;
    case 3:
        pa = &imageAreas[1];
        if ( imageStep == 0 ) {
            for ( i = 0; i < 6; i++ ) {
                switch ( btlFile->imageKinds[i] ) {
                case 1:
                    setRECT( &rect, pa->clutX, pa->clutY, 0x100, 1 );
                    DrawSync( 0 );
                    LoadImage( &rect, Btl_GetFile( 3, pa->clutFile ) );
                    setRECT( &rect, pa->x, pa->y, 0x40, 0x100 );
                    Sys_LzLoadImage( &rect, (u8 *)Btl_GetFile( 3, pa->imageFile ) );
                    pa->x += 0x40;
                    pa->clutY++;
                    pa->imageFile += 2;
                    break;
                case 2:
                    setRECT( &rect, pa->clutX, pa->clutY, 0x100, 1 );
                    DrawSync( 0 );
                    LoadImage( &rect, Btl_GetFile( 3, pa->clutFile ) );
                    setRECT( &rect, pa->x, pa->y, 0x80, 0x100 );
                    Sys_LzLoadImage( &rect, (u8 *)Btl_GetFile( 3, pa->imageFile ) );
                    pa->x += 0x80;
                    pa->clutY += 2;
                    pa->imageFile += 2;
                    break;
                }
                pa->clutFile += 2;
            }
            imageStep++;
        }
        imageStep = 0;
        done = 1;
        break;
    case 4:
        area = overlayImageArea;
        imageStep = 0;
        setRECT( &rect, area.clutX, area.clutY, 0x100, 1 );
        DrawSync( 0 );
        LoadImage( &rect, Btl_GetFile( 6, area.clutFile ) );
        setRECT( &rect, area.x, area.y, 0x80, 0x100 );
        Sys_LzLoadImage( &rect, (u8 *)Btl_GetFile( 6, area.imageFile ) );
        area.clutY += 2;
        area.x += 0x80;
        area.imageFile += 2;
        area.clutFile += 2;
        done = 1;
        break;
    case 7:
        area = overlayImageArea;
        done = 1;
        imageStep = 0;
        setRECT( &rect, area.clutX, area.clutY, 0x100, 1 );
        DrawSync( 0 );
        LoadImage( &rect, Btl_GetFile( 5, actionFiles->ids[1] ) );
        setRECT( &rect, area.x, area.y, 0x40, 0x100 );
        Sys_LzLoadImage( &rect, (u8 *)Btl_GetFile( 5, actionFiles->ids[2] ) );
        area.clutY += 1;
        area.x += 0x40;
        area.imageFile += 1;
        area.clutFile += 1;
        break;
    }
    return done;
}

/* ===== The message and status boxes ===== */

/*
================
Btl_AddBoxes

Sets up the panels of btlMsgBox (at 24, 24, 272 x 32, flags 10) and btlStatusBox (at 0, 200,
320 x 32, flags 11)
================
*/
void Btl_AddBoxes( void )
{
    btlBox_t *box;

    box = &btlMsgBox;
    box->rect.x = 24;
    box->rect.y = 24;
    box->rect.w = 272;
    box->rect.h = 32;
    Menu_AddPanel( &box->panel, 0, &box->rect, PANELF_NO_SHADOW | PANELF_INSTANT );
    box = &btlStatusBox;
    box->rect.x = 0;
    box->rect.y = 200;
    box->rect.w = 320;
    box->rect.h = 32;
    Menu_AddPanel( &box->panel, 0, &box->rect,
                   PANELF_NO_BODY | PANELF_NO_SHADOW | PANELF_INSTANT );
}

/*
================
Btl_OpenBoxes

Opens the panels of btlMsgBox and btlStatusBox again and clears their state and timer; after
each, frees ctx's eleven number records
================
*/
void Btl_OpenBoxes( btlCtx_t *ctx )
{
    btlBox_t *box;
    s32 i;

    box = &btlMsgBox;
    Menu_OpenPanel( &box->panel, &box->rect, PANELF_NO_SHADOW | PANELF_INSTANT );
    box->state = 0;
    box->timer = 0;
    for ( i = 0; i < 11; i++ ) {
        ctx->nums[i].state = 0;
    }
    box = &btlStatusBox;
    Menu_OpenPanel( &box->panel, &box->rect, PANELF_NO_BODY | PANELF_NO_SHADOW | PANELF_INSTANT );
    box->state = 0;
    box->timer = 0;
    for ( i = 0; i < 11; i++ ) {
        ctx->nums[i].state = 0;
    }
}

/*
================
Btl_CloseBoxes

Closes the panels of btlMsgBox and btlStatusBox (Menu_ClosePanel)
================
*/
void Btl_CloseBoxes( void )
{
    Menu_ClosePanel( &btlMsgBox.panel );
    Menu_ClosePanel( &btlStatusBox.panel );
}

/*
================
Btl_DrawBoxes

Draws the two battle panels into ot[4] of main()'s OTs: btlMsgBox (while timer counts down;
flag 0x2 holds it at 127) with its text centred by width textW (or 248 from x 8) and, with
flag 0x4, the icon of item icon beside it, closed by flag 0x1 when ctx->pressed has 0x80;
then btlStatusBox over a grey semi-transparent backdrop (buffer buf's second btlBackdrops)
================
*/
void Btl_DrawBoxes( btlCtx_t *ctx, u_long **ot, s32 buf )
{
    btlBox_t  *box;
    POLY_G4             *prim;
    u_long              *o;
    s32                 tx;             // the text's x
    s32                 w;
    s32                 x;
    s32                 y;
    s32                 n;

    box = &btlMsgBox;
    if ( box->state ) {
        if ( box->flags & BOXF_HOLD ) {
            box->timer = 127;
        }
        if ( box->timer ) {
            o = ot[4];
            Menu_SetDrawTarget( o, &box->panel );
            w = box->textW;
            if ( w < 0 ) {
                tx = 8;
                w = 248;
            } else {
                tx = ( 256 - w ) / 2 + 8;
            }
            Menu_DrawSprt( tx, 10, w, 12, 0, 244, 0x3C0, 0x10F );
            Menu_SetTPage( 0x100, 0x1F4 );
            if ( box->flags & BOXF_ICON ) {
                n = box->icon;
                Menu_DrawSprt( tx - 6, 10, 12, 12, n % 20 * 12, n / 20 * 12,
                               itemNames[n]->palette * 16, 0x1F3 );
                Menu_SetTPage( 0x340, 0x100 );
            }
            Menu_DrawPanel( &box->panel, o, buf, 0 );
            if ( --box->timer == 0 ) {
                box->state = 0;
            }
        } else {
            box->state = 0;
        }
        if ( box->state != 1 && ( box->flags & BOXF_SKIP ) && ( ctx->pressed & 0x80 ) ) {
            box->timer = 0;
            box->state = 0;
        }
        if ( box->state == 1 ) {
            box->state++;
        }
    }
    box = &btlStatusBox;
    if ( box->state ) {
        prim = &btlBackdrops[buf][1];
        x = gameSettings.screenX + box->panel.rect.x;
        y = gameSettings.screenY + box->panel.rect.y;
        SetSemiTrans( prim, 1 );
        setRGB0( prim, 0x20, 0x20, 0x20 );
        setRGB1( prim, 0x20, 0x20, 0x20 );
        setRGB2( prim, 0x20, 0x20, 0x20 );
        setRGB3( prim, 0x20, 0x20, 0x20 );
        setXYWH( prim, x, y, box->panel.rect.w, box->panel.rect.h );
        o = ot[4];
        Btl_DrawPartyStatus( &box->panel, o, buf );
        addPrim( o, prim );
        Btl_AddDrMode( o, 2 );
        Menu_DrawPanel( &box->panel, o, buf, 0 );
    }
}

/* ===== The numbers ===== */

/*
================
Btl_SetNumSprite

Sets prim up as sprite i of num: its texture rectangle and its place, at the neutral colour
================
*/
POLY_FT4 *Btl_SetNumSprite( btlNum_t *num, s32 i, POLY_FT4 *prim )
{
    POLY_FT4 *next;     // BUG: never set; the callers drop the result

    SetPolyFT4( prim );
    SetSemiTrans( prim, 0 );
    SetShadeTex( prim, 0 );
    setUVWH( prim, num->rects[i].u, num->rects[i].v, num->rects[i].w,
             num->rects[i].h );
    setXYWH( prim, num->x[i], num->y[i], num->rects[i].w, num->rects[i].h );
    setRGB0( prim, 0x80, 0x80, 0x80 );
    return next;
}

/*
================
Btl_StackNums

Stacks the n number records in list (kind 0: the party's, 1: the others') so that they do not
cover each other: takes the box of their btlObjs records on screen (kind 1 first projects
every live unit again, lifted to the mean height of the units), then gives each record a y
offset in numOffsets: to the box's mean y when the box is flat, minus the records before it on
the same unit (numCounts), and a sway along the depth (rcos of its place in the box)
================
*/
void Btl_StackNums( btlCtx_t *ctx, u8 *list, u8 n, s32 kind )
{
    SVECTOR             pos;
    SVECTOR             box[2] = { { 320, 240, 0x800, 0 }, { 0, 0, 0, 0 } };  // min, max of
                                    // x, y and the depth; pad: the sums of y and the heights
    long                p;
    long                flag;
    btlNum_t     *num;
    btlObj_t            *obj;
    btlGroup_t          *group;
    btlUnit_t           *unit;
    s32                 count;
    s32                 dy;
    s32                 avg;
    s32                 dz;
    s32                 step;
    s32                 scale;
    s32                 angle;
    s32                 i;
    s32                 j;

    if ( kind == 0 ) {
        for ( i = 0; i < n; i++ ) {
            num = &ctx->nums[list[i]];
            obj = &btlObjs[num->objId];
            if ( obj->screen.xy.vx < box[0].vx ) {
                box[0].vx = obj->screen.xy.vx;
            }
            if ( obj->screen.xy.vx > box[1].vx ) {
                box[1].vx = obj->screen.xy.vx;
            }
            if ( obj->screen.xy.vy < box[0].vy ) {
                box[0].vy = obj->screen.xy.vy;
            }
            if ( obj->screen.xy.vy > box[1].vy ) {
                box[1].vy = obj->screen.xy.vy;
            }
            if ( obj->depth < box[0].vz ) {
                box[0].vz = obj->depth;
            }
            if ( obj->depth > box[1].vz ) {
                box[1].vz = obj->depth;
            }
            box[0].pad += obj->screen.xy.vy;
        }
        count = n;
    } else {
        count = 0;
        for ( i = 0; i < ctx->groups.count; i++ ) {
            group = &ctx->groups.group[ctx->groups.ids[i]];
            for ( j = 0; j < group->count; j++ ) {
                unit = &group->unit[group->ids[j]];
                obj = &btlObjs[unit->objId];
                if ( obj->view.scale.vy != 0 ) {
                    count++;
                    box[1].pad += obj->anchor.vy
                                  + ( obj->view.trans.vy << 12 ) / obj->view.scale.vy;
                }
            }
        }
        if ( count == 0 ) {
            count = 1;
        }
        avg = box[1].pad / count;
        for ( i = 0; i < ctx->groups.count; i++ ) {
            group = &ctx->groups.group[ctx->groups.ids[i]];
            for ( j = 0; j < group->count; j++ ) {
                unit = &group->unit[group->ids[j]];
                obj = &btlObjs[unit->objId];
                if ( obj->view.scale.vy != 0 ) {
                    SetRotMatrix( &btlObjViews[unit->objId].matrix );
                    SetTransMatrix( &btlObjViews[unit->objId].cam );
                    pos.vx = obj->anchor.vx;
                    pos.vy = ( -obj->view.trans.vy << 12 ) / obj->view.scale.vy
                             + ( avg << 12 ) / obj->view.scale.vy;
                    pos.vz = obj->anchor.vz;
                    obj->depth = RotTransPers( &pos, &obj->screen.sxy, &p, &flag );
                    if ( obj->screen.xy.vx < box[0].vx ) {
                        box[0].vx = obj->screen.xy.vx;
                    }
                    if ( obj->screen.xy.vx > box[1].vx ) {
                        box[1].vx = obj->screen.xy.vx;
                    }
                    if ( obj->screen.xy.vy < box[0].vy ) {
                        box[0].vy = obj->screen.xy.vy;
                    }
                    if ( obj->screen.xy.vy > box[1].vy ) {
                        box[1].vy = obj->screen.xy.vy;
                    }
                    if ( obj->depth < box[0].vz ) {
                        box[0].vz = obj->depth;
                    }
                    if ( obj->depth > box[1].vz ) {
                        box[1].vz = obj->depth;
                    }
                    box[0].pad += obj->screen.xy.vy;
                }
            }
        }
    }
    avg = box[0].pad / count;
    dy = box[1].vy - box[0].vy;
    dz = box[1].vz - box[0].vz;
    if ( dz != 0 ) {
        if ( n < 4 ) {
            step = dz / 6;
        } else if ( n < 8 ) {
            step = dz / 5;
        } else {
            step = dz / 4;
        }
    } else {
        step = 0;
    }
    for ( i = 0; i < n; i++ ) {
        num = &ctx->nums[list[i]];
        obj = &btlObjs[num->objId];
        // BUG: scale keeps the previous record's value (or none) when depth is 0
        if ( obj->depth != 0 ) {
            scale = 0x4000 / obj->depth;
        }
        if ( scale < 0x40 ) {
            scale = 0x40;
        }
        if ( scale > 0x80 ) {
            scale = 0x80;
        }
        scale /= 5;
        if ( dz != 0 ) {
            angle = ( ( obj->depth - box[0].vz ) << 11 ) / dz - 0x800;
        } else {
            angle = 0;
        }
        if ( dy < step ) {
            numOffsets[list[i]] = avg - obj->screen.xy.vy;
        } else {
            numOffsets[list[i]] = 0;
        }
        numOffsets[list[i]] += -scale * ( numCounts[num->objId].count - 1 );
        numOffsets[list[i]] += scale * numCounts[num->objId].placed;
        numCounts[num->objId].placed++;
        numOffsets[list[i]] += -rcos( angle ) * step / 4096;
    }
}

/*
================
Btl_DrawNums

Draws the number records ctx->nums into ot[4] of main()'s OTs (sprites from btlNumPrims):
first counts the live ones per btlObjs record (numCounts) and lists them, the party's
(records 0..2, units in partyList) and the others', for Btl_StackNums to stack; then kind 0
fades out by 0x10 a frame, kinds 4..6 are drawn at their record's screen position, scaled by
the record's depth (0x4000 / depth, 0x40..0x80) and grown by grow, each sprite turning
about its middle by turn (CLUT row 13, 14 for kind 5, the font's for kind 6)
================
*/
void Btl_DrawNums( btlCtx_t *ctx, u_long **ot, s32 buf )
{
    s32             i;
    s32             clut;
    btlObj_t *obj;
    btlNum_t *num;
    POLY_FT4        *prim;
    s32             flags;
    s32             scale;
    s32             x;
    s32             y;
    s32             w;
    s32             h;
    s32             half;
    s32             c;
    s32             j;
    s32             k;

    flags = 0;
    for ( i = 0; i < 11; i++ ) {
        numCounts[i].count = numCounts[i].placed = 0;
    }
    otherNumCount = 0;
    partyNumCount = 0;
    for ( i = 0; i < 11; i++ ) {
        num = &ctx->nums[i];
        obj = &btlObjs[num->objId];
        if ( num->state != 0 && obj->depth > 0 ) {
            numCounts[num->objId].count++;
            if ( num->objId < 3 ) {
                for ( k = 0; k < partySize; k++ ) {
                    if ( i == partyList.ids[k] ) {
                        break;
                    }
                }
                if ( k < partySize ) {
                    partyNums[partyNumCount] = i;
                    partyNumCount++;
                    flags |= 0x1;
                }
            } else {
                otherNums[otherNumCount] = i;
                otherNumCount++;
                flags |= 0x2;
            }
        }
    }
    if ( flags & 0x1 ) {
        Btl_StackNums( ctx, partyNums, partyNumCount, 0 );
    }
    if ( flags & 0x2 ) {
        Btl_StackNums( ctx, otherNums, otherNumCount, 1 );
    }

    prim = btlNumPrims[buf];
    for ( i = 0; i < 11; i++ ) {
        num = &ctx->nums[i];
        if ( num->state == 0 ) {
            continue;
        }
        switch ( num->kind ) {
        case 0:
            if ( num->grow != 0 ) {
                num->grow -= 0x10;
            }
            if ( num->state == 1 && num->grow == 0 && --num->frames == 0 ) {
                num->state = 0;
            }
            for ( j = 0; j < num->count; j++ ) {
                Btl_SetNumSprite( num, j, prim );
                prim->clut = GetClut( 0x3E0, 0x10A );
                prim->tpage = GetTPage( 0, 1, 0x380, 0x100 );
                addPrim( ot[4], prim );
                prim++;
            }
            break;
        case 4:
        case 5:
        case 6:
            obj = &btlObjs[num->objId];
            if ( obj->depth > 0 ) {
                clut = 13;
                if ( num->kind == 5 ) {
                    clut = 14;
                }
                for ( j = 0; j < num->count; j++ ) {
                    Btl_SetNumSprite( num, j, prim );
                    scale = 0;
                    if ( obj->depth != 0 ) {
                        scale = 0x4000 / obj->depth;
                    }
                    if ( scale < 0x40 ) {
                        scale = 0x40;
                    }
                    if ( scale > 0x80 ) {
                        scale = 0x80;
                    }
                    scale = scale * num->grow / 16;
                    x = num->x[j] * scale / 64 + obj->screen.xy.vx;
                    y = num->y[j] * scale / 64 + obj->screen.xy.vy;
                    w = num->rects[j].w * scale / 64;
                    h = num->rects[j].h * scale / 64;
                    half = w / 2;
                    c = half * rcos( num->turn[j] * 16 ) / 4096;
                    x = x + half - c;
                    setXY4( prim, x, y + numOffsets[i], x + c * 2, y + numOffsets[i],
                            x, y + numOffsets[i] + h, x + c * 2, y + numOffsets[i] + h );
                    if ( num->kind == 6 ) {
                        prim->clut = GetClut( 0x3C0, fontClutRows[textColour] + 0x100 );
                        prim->tpage = GetTPage( 0, 1, 0x3C0, 0x100 );
                    } else {
                        prim->clut = GetClut( 0x3E0, clut + 0x100 );
                        prim->tpage = GetTPage( 0, 1, 0x380, 0x100 );
                    }
                    addPrim( ot[4], prim );
                    prim++;
                    if ( ( num->turn[j] += 16 ) > 0 ) {
                        num->turn[j] = 0;
                    }
                    if ( ( num->grow += 2 ) > 16 ) {
                        num->grow = 16;
                    }
                }
            }
            if ( num->state == 1 && --num->frames == 0 ) {
                num->state = 0;
            }
            break;
        }
    }
}

/* ===== The debug camera ===== */

/*
================
Btl_PadCamera

Moves the camera by the buttons in pad, unless system flag 0x4 is set: bits 0x1..0x200 move the
point of ctx->cam.moves[0], bits 0x10..0x800 the one of ctx->cam.moves[1], by
ctx->clockStep / 32 per frame; both of 0xC00 put cam.moves[1] back at cam.home[1]
================
*/
void Btl_PadCamera( s32 pad, btlCtx_t *ctx )
{
    VECTOR  pos;    // R36: declared, unused; EU (cdk) keeps the same 0x10 (make eucheck: source)
    s32     step;

    if ( !( runFlags & RUNF_MENU ) ) {
        step = ctx->clockStep / 32;
        if ( pad & 0x1 ) {
            ctx->cam.moves[CAM_EYE].pos.vz += step << 8;
        }
        if ( pad & 0x2 ) {
            ctx->cam.moves[CAM_EYE].pos.vz -= step << 8;
        }
        if ( pad & 0x4 ) {
            ctx->cam.moves[CAM_EYE].pos.vx -= step << 8;
        }
        if ( pad & 0x8 ) {
            ctx->cam.moves[CAM_EYE].pos.vx += step << 8;
        }
        if ( pad & 0x100 ) {
            ctx->cam.moves[CAM_EYE].pos.vy -= step << 8;
        }
        if ( pad & 0x200 ) {
            ctx->cam.moves[CAM_EYE].pos.vy += step << 8;
        }
        step = ctx->clockStep / 32;
        if ( pad & 0x10 ) {
            ctx->cam.moves[CAM_AT].pos.vz += step << 8;
        }
        if ( pad & 0x20 ) {
            ctx->cam.moves[CAM_AT].pos.vz -= step << 8;
        }
        if ( pad & 0x40 ) {
            ctx->cam.moves[CAM_AT].pos.vx -= step << 8;
        }
        if ( pad & 0x80 ) {
            ctx->cam.moves[CAM_AT].pos.vx += step << 8;
        }
        if ( pad & 0x400 ) {
            ctx->cam.moves[CAM_AT].pos.vy -= step << 8;
        }
        if ( pad & 0x800 ) {
            ctx->cam.moves[CAM_AT].pos.vy += step << 8;
        }
        if ( ( pad & 0xC00 ) == 0xC00 ) {
            Btl_SetMovePos( &ctx->cam.moves[CAM_AT], &ctx->cam.home[CAM_AT] );
        }
    }
}

/*
================
Btl_PrintCamera

With system flag 0x40000000, prints the battle's btlEncounter, btlBackdropId and camShotKind and the
two camera points (ctx->cam.moves[0] and cam.moves[1]) into ot from prim; returns the next free
primitive. The distance and the two angles between the points are computed and dropped
================
*/
void *Btl_PrintCamera( u_long *ot, void *prim )
{
    btlCtx_t            *ctx;
    btlMove_t    move;

    ctx = btlCtx;
    if ( !( runFlags & RUNF_BATTLE ) ) {
        return prim;
    }
    move.from = ctx->cam.moves[CAM_AT].pos;
    move.to = ctx->cam.moves[CAM_EYE].pos;
    Btl_MoveLength( &move );
    Btl_AngleTo( move.from.vz, move.from.vx, move.to.vz, move.to.vx );
    Btl_AngleTo( move.to.vz, move.to.vx, move.from.vz, move.from.vx );
    prim = Sys_Print( 6, 12, ot, prim, "%3d,%2d %2d\n", btlEncounter, btlBackdropId, camShotKind );
    return Sys_Print( 6, 188, ot, prim, "(%d,%d,%d[%d,%d,%d",
                          ctx->cam.moves[CAM_EYE].pos.vx / 256,
                          ctx->cam.moves[CAM_EYE].pos.vy / 256,
                          ctx->cam.moves[CAM_EYE].pos.vz / 256,
                          ctx->cam.moves[CAM_AT].pos.vx / 256,
                          ctx->cam.moves[CAM_AT].pos.vy / 256,
                          ctx->cam.moves[CAM_AT].pos.vz / 256 );
}

/* ===== Chances, moves and small helpers ===== */

/*
================
func_8006C04C

Empty; no caller
================
*/
void func_8006C04C( void )
{
}

/*
================
Btl_Chance

1 when chance of range comes up: always when range is below chance, never without a chance,
else rand() % range < chance
================
*/
s32 Btl_Chance( s32 range, s32 chance )
{
    if ( range < chance ) {
        return 1;
    }
    if ( chance > 0 ) {
        return rand() % range < chance;
    }
    return 0;
}

/*
================
Btl_PickWeighted

Picks an index by weight: weights[0..n-1] add up to total
================
*/
s32 Btl_PickWeighted( s32 *weights, s32 n, s32 total )
{
    s32 sum;
    s32 r;
    s32 i;

    r = rand() % total;
    sum = 0;
    for ( i = 0; i < n; i++ ) {
        sum += weights[i];
        if ( r < sum ) {
            return i;
        }
    }
    return n - 1;
}

/*
================
Btl_Vary

value moved by a random amount below percent % of it: down if dir < 0, up if dir > 0, either
way at random if dir is 0
================
*/
s32 Btl_Vary( s32 value, s32 percent, s32 dir )
{
    s32 range;
    s32 r;

    range = value * percent / 100;
    if ( range == 0 ) {
        return value;
    }
    r = rand() % range;
    if ( dir == 0 ) {
        dir = -1;
        if ( rand() & 1 ) {
            dir = 1;
        }
    }
    if ( dir < 0 ) {
        return value - r;
    } else if ( dir > 0 ) {
        return value + r;
    }
    // R36: no return for dir 0, which cannot happen here (it was set above); retail leaves
    // value - r in $v0, as this does
}

/*
================
Btl_StepMove

Steps a linear move from `from` towards `to` into pos (invented name, R7); returns the frames that
were left
================
*/
s32 Btl_StepMove( btlMove_t *move )
{
    s32 left;

    if ( move->left < 0 ) {
        move->left = 0;
    }
    move->pos.vx = move->to.vx
                         + ( move->from.vx - move->to.vx ) * move->left / move->frames;
    move->pos.vy = move->to.vy
                         + ( move->from.vy - move->to.vy ) * move->left / move->frames;
    move->pos.vz = move->to.vz
                         + ( move->from.vz - move->to.vz ) * move->left / move->frames;
    left = move->left;
    if ( left > 0 ) {
        move->left = left - 1;
    }
    return left;
}

/*
================
Btl_EaseMove

Eases a move into pos (invented name, R7): the distance from `to` shrinks by ease / 256 for every
elapsed frame; returns the frames that were left
================
*/
s32 Btl_EaseMove( btlMove_t *move )
{
    s32 dx;
    s32 dy;
    s32 dz;
    s32 n;
    s32 i;
    s32 left;

    if ( move->left < 0 ) {
        move->left = 0;
    }
    n = move->frames - move->left;
    dx = move->from.vx - move->to.vx;
    dy = move->from.vy - move->to.vy;
    dz = move->from.vz - move->to.vz;
    for ( i = n - 1; i != -1; i-- ) {
        if ( dx == 0 ) {
            break;
        }
        dx = dx * move->ease / 256;
    }
    for ( i = n - 1; i != -1; i-- ) {
        if ( dy == 0 ) {
            break;
        }
        dy = dy * move->ease / 256;
    }
    for ( i = n - 1; i != -1; i-- ) {
        if ( dz == 0 ) {
            break;
        }
        dz = dz * move->ease / 256;
    }
    move->pos.vx = move->to.vx + dx;
    move->pos.vy = move->to.vy + dy;
    move->pos.vz = move->to.vz + dz;
    left = move->left;
    if ( left > 0 ) {
        move->left = left - 1;
    }
    return left;
}

/*
================
Btl_RunMove

Steps move one frame, eased when its ease is set (invented name, R7)
================
*/
void Btl_RunMove( btlMove_t *move )
{
    if ( move->ease == 0 ) {
        Btl_StepMove( move );
    } else {
        Btl_EaseMove( move );
    }
}

/*
================
Btl_SwapShorts

Swaps the halfwords at a and b (invented name, R7)
================
*/
void Btl_SwapShorts( s16 *a, s16 *b )
{
    s16 t;

    t = *a;
    *a = *b;
    *b = t;
}

/*
================
Btl_LowestBit

The index of the lowest set bit of the low n bits of flags, -1 if none
================
*/
s32 Btl_LowestBit( s32 flags, s32 n )
{
    s32 i;
    s32 bit;

    bit = 1;
    for ( i = 0; i < n; i++ ) {
        if ( flags & bit ) {
            return i;
        }
        bit <<= 1;
    }
    return -1;
}

/*
================
Btl_MulMovePos

Multiplies the move's position by scale (invented name, R7); undoes Btl_DivMovePos
================
*/
void Btl_MulMovePos( btlMove_t *move, s32 scale )
{
    move->pos.vx *= scale;
    move->pos.vy *= scale;
    move->pos.vz *= scale;
}

/*
================
Btl_DivMovePos

Divides the move's position by scale (invented name, R7): Btl_Draw brings the camera and light
moves down from 24.8 by 256 for the frame's drawing
================
*/
void Btl_DivMovePos( btlMove_t *move, s32 scale )
{
    move->pos.vx /= scale;
    move->pos.vy /= scale;
    move->pos.vz /= scale;
}
