// sys_meter.c -- main's debug meter and keys, and the player's mode characters
// Starts at file offset 0x55710 of WILDARMS.EXE; split from btl_main.c (formerly 55710.c) in lane
// 137. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#define FUNC_800647A0_UNPROTOTYPED  /* decision A: see Fld_DrawModeChars */
#include "common.h"
#include <libapi.h>
#include <rand.h>
#include "main/main.h"

// .sbss commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2)
s16 meterHolds[2];
s16 meterPeaks[2];

/* ===== The debug meter and keys ===== */

INCLUDE_ASM("asm/main/nonmatchings/sys_meter", Sys_InitMeter);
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
