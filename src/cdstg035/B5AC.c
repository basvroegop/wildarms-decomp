// B5AC.c -- the program of map 35, Berry Cave; BIN\CDSTG.BIN entry 35; placeholder unit name
// (R7). Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg035/B5AC.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F040);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F088);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F08C);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F190);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F194);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F198);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F19C);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F1A0);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F2DC);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F2E0);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F8A4);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F8A8);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8014F94C);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154078);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8015407C);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154080);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154084);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154120);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154124);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154148);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_8015415C);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_80154190);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_801541B0);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_801541B4);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_801541CC);

INCLUDE_RODATA("asm/cdstg035/nonmatchings/B5AC", D_801541D0);

/*
================
Map_StartFallers

Start handler: starts up to 8 free records with handler n, each with its own animation record
(resource 402, entry 7..9 at random) at a random point above the top of the screen and a random
fall speed of 32..63 in unk_16
================
*/
void Map_StartFallers( s32 n )
{
    progRec_t *rec;
    s32 count;
    s32 i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 8 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->unk_1C = 0;
            count++;
            rec->unk_16 = ( mainIface->rand() & 0x1F ) + 32;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 0;
            rec->anim->resId = 402;
            rec->anim->entry = mainIface->rand() % 3 + 7;
            rec->anim->pos.vx = mainIface->rand() % 320 - 160;
            rec->anim->pos.vy = -120 - ( mainIface->rand() & 0x7F );
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
Map_StepFallers

Step handler: lets the record's animation fall by unk_16 (in 16ths) against the player's step, and
starts it again at a random point above the top once it is past the bottom (or ends the record,
when id is negative)
================
*/
void Map_StepFallers( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->unk_1C -= mainIface->gameState->player->stepZ;
    rec->unk_1C += rec->unk_16;
    rec->anim->pos.vy += rec->unk_1C >> 4;
    rec->unk_1C &= 0xF;
    if ( rec->anim->pos.vy > 120 ) {
        if ( rec->id < 0 ) {
            rec->id = 0;
            return;
        }
        rec->anim->pos.vx = mainIface->rand() % 320 - 160;
        rec->anim->pos.vy = -136;
    }
}

/*
================
Map_StartWaveStrips

Start handler: records that run handler 2 or 5 switch to handler n; else takes the first free
record for handler n, with its counters cleared and a random start line (0..236, a multiple of 4),
and sets up both buffers' 120 semi-transparent textured strips and their texture windows
================
*/
void Map_StartWaveStrips( s32 n )
{
    RECT            tw[2] = { { 0, 0, 128, 128 }, { 0, 0, 256, 256 } };
    progRec_t   *rec;
    POLY_FT4        *poly;
    s32             count;
    s32             i;
    s32             buf;

    count = 0;
    for ( i = 0; i < 32; i++ ) {
        if ( mapRecs[i].id == 2 || mapRecs[i].id == 5 ) {
            mapRecs[i].id = n;
            count++;
        }
    }
    if ( count != 0 ) {
        return;
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_18 = 0;
            rec->unk_1E = ABS( mainIface->rand() ) % 240 & ~3;
            // RULE-EXCEPTION: R31, setPolyFT4, setSemiTrans and setShadeTex store the length
            // alone (sb) and the code three times; retail writes the whole tag word, length 9 and
            // no link, and code 0x2F once
            for ( buf = 0; buf < 2; buf++ ) {
                // RULE-EXCEPTION: R30, count is the strips' counter as well: retail keeps both in
                // one register, and a counter of its own moves the record loop's i
                for ( count = 0; count < 120; count++ ) {
                    poly = &waveStrips[buf][count];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2F );
                    poly->tpage = getTPage( 0, 1, 704, 0 );
                    poly->clut = getClut( 16, 486 );
                }
                setStgTexWindow( &waveStripWindows[buf][0], &tw[0] );
                setStgTexWindow( &waveStripWindows[buf][1], &tw[1] );
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg035/nonmatchings/B5AC", Map_StepWaveStrips);

#ifdef NON_MATCHING
/*
================
Map_StepWaveStrips

Step handler of Map_StartWaveStrips' record: the wave. Unless a battle, a screen or the menu is on
(a record turned off is freed), adds the 120 strips (every other one for handler 2) to entry 4 of
the fifth ordering table, inside their texture window. While neither the debug view nor the menu
is on it moves the phases unk_1A, unk_1C on (mod 256) and the start line unk_1E by 4 every 16
frames, and bends each strip by the sine of its line: the odd ones over the whole screen, the even
ones on the start line's band

Parked, 10 words off (2026-12-02): the strip's upper line as a local y = i * 2 set before the odd
test and the lower line as ( i + 1 ) * 2 give retail's induction variables (only i * 2 + 2 is
reduced; i * 2 is computed afresh before the test). Left: retail's v2 is rec->unk_1C / 2 + ( i + 1 )
with i + 1 computed afresh; spelled so, GCC combines that i + 1 with the two inside the lower lines
and reduces it (-dL: worth while with three, not with two); without the grouping it adds i, then 1.
Lane 68: 216 spellings of the upper / lower lines and v2 (i * 2 + 2, 2 * ( i + 1 ), << 1, a y2
local) no better; a second counter y2 += step * 2 is 5 words off (only its init sits before the
hoisted constants, where a reduced giv's init goes)
================
*/
void Map_StepWaveStrips( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         step;
    s32         i;
    s32         odd;
    s32         x;
    s32         y;

    ot = &arg->ot[4][4];
    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    addPrim( ot, &waveStripWindows[buf][1] );
    if ( !( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_MENU ) ) ) {
        if ( !( ++rec->unk_18 & 0xF ) ) {
            rec->unk_1E = ( rec->unk_1E + 4 ) % 240;
        }
        rec->unk_1A++;
        rec->unk_1A %= 256;
        rec->unk_1C++;
        rec->unk_1C %= 256;
    }
    step = 2;
    if ( rec->id == 2 ) {
        step = 1;
    }
    for ( i = 0; i < 120; i += step ) {
        odd = i & 1;
        x = mainIface->rsin( ( ( rec->unk_1A + i ) << 5 ) + ( odd << 11 ) ) / 64;
        poly = &waveStrips[buf][i];
        if ( !( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_MENU ) ) ) {
            y = i * 2;
            if ( odd ) {
                poly->x0 = poly->x2 = x - 64;
                poly->y0 = poly->y1 = y;
                poly->x1 = poly->x3 = x + 384;
                poly->y2 = poly->y3 = ( i + 1 ) * 2;
            } else if ( ( y + rec->unk_1E ) % 240 < ( ( i + 1 ) * 2 + rec->unk_1E ) % 240 ) {
                poly->x0 = poly->x2 = x - 64;
                poly->x1 = poly->x3 = x + 384;
                poly->y0 = poly->y1 = ( y + rec->unk_1E ) % 240;
                poly->y2 = poly->y3 = ( ( i + 1 ) * 2 + rec->unk_1E ) % 240;
            }
            poly->u0 = poly->u2 = rec->unk_1A / 2;
            poly->u1 = poly->u3 = rec->unk_1A / 2 + 127;
            poly->v0 = poly->v1 = rec->unk_1C / 2 + i;
            poly->v2 = poly->v3 = rec->unk_1C / 2 + i + 1;
        }
        addPrim( ot, poly );
    }
    addPrim( ot, &waveStripWindows[buf][0] );
}
#endif

/*
================
Map_StartCirclers

Start handler: starts up to 8 free records with handler n, each with its own animation record
(resource 400, entry 18) about a random point (unk_8, unk_C) of the screen, circling it with
random phases unk_14 / unk_16, steps unk_1A / unk_1C, radius unk_18 and delay unk_10
================
*/
void Map_StartCirclers( s32 n )
{
    progRec_t *rec;
    s32 count;
    s32 i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 8 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            count++;
            rec->unk_8 = mainIface->rand() % 320 - 160;
            rec->unk_C = mainIface->rand() % 240 - 120;
            rec->unk_14 = mainIface->rand() & 0xFFF;
            rec->unk_16 = mainIface->rand() & 0xFFF;
            rec->unk_1A = mainIface->rand() & 0x1F;
            rec->unk_1C = mainIface->rand() & 0x1F;
            rec->unk_10 = mainIface->rand() & 0x3F;
            rec->unk_18 = mainIface->rand() & 0x3F;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 3;
            rec->anim->resId = 400;
            rec->anim->entry = 18;
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
Map_StepCirclers

Step handler of Map_StartCirclers' records: ends a record with id < 0. Holds the animation for the
delay unk_10, then circles it about the point against the player's step; once it has played its
entry to the end, is stopped or leaves the screen, starts it again about a new random point after
a new delay
================
*/
void Map_StepCirclers( progRec_t *rec )
{
    fldAnim_t *anim;
    fldAnimEntry_t *entry;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( rec->unk_10 != 0 ) {
        rec->unk_10--;
        if ( rec->anim->frame >= 0 ) {
            rec->anim->hold++;
        }
    }
    rec->unk_8 -= mainIface->gameState->player->stepX;
    rec->unk_C -= mainIface->gameState->player->stepZ;
    rec->anim->pos.vx =
        rec->unk_8 + mainIface->rsin( rec->unk_14 & 0xFFF ) * rec->unk_18 / 4096;
    rec->anim->pos.vy =
        rec->unk_C + mainIface->rsin( rec->unk_16 & 0xFFF ) * rec->unk_18 / 4096;
    rec->unk_14 += rec->unk_1A;
    rec->unk_16 += rec->unk_1C;
    anim = rec->anim;
    entry = &anim->entries[anim->entry];
    if ( ( anim->hold == 0 && anim->frame + 1 >= entry->count ) || anim->hold == 0x8000
         || anim->pos.vy < -136 || anim->pos.vy > 136 ) {
        rec->unk_8 = mainIface->rand() % 320 - 160;
        rec->unk_C = mainIface->rand() % 240 - 120;
        rec->unk_10 = mainIface->rand() & 0x3F;
        rec->anim->frame = -1;
        rec->anim->hold = 0;
    }
}

/*
================
Map_StartHoppers

Start handler: up to 12 records with handler n in all; each new one circles a random point near
the top left with its own animation record (resource 400, entry 17) and a random radius step. The
first also restarts the two timers hopperTimers, keeps itself in hopperTimerRec and requests the
map's sound 8
================
*/
void Map_StartHoppers( s32 n )
{
    progRec_t *rec;
    s32 count;
    s32 i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == n ) {
            count++;
        }
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 12 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->unk_8 = ( mainIface->rand() & 0x1F ) - 15;
            rec->unk_C = ( mainIface->rand() & 0x1F ) + 15;
            rec->unk_14 = mainIface->rand() & 0xFFF;
            rec->unk_16 = mainIface->rand() & 0xFFF;
            rec->unk_1A = mainIface->rand() & 0x1F;
            rec->unk_1C = mainIface->rand() & 0x1F;
            rec->unk_10 = 0;
            rec->unk_18 = 4;
            rec->unk_1E = ( mainIface->rand() & 0x3F ) + 15;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 0;
            rec->anim->resId = 400;
            rec->anim->entry = 17;
            rec->anim->pos.vz = 0;
            if ( count == 0 ) {
                hopperTimers[0] = 0;
                hopperTimerRec = rec;
                hopperTimers[1] = mainIface->rand() & 0x1F;
                mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x8;
            }
            count++;
        }
    }
}

/*
================
Map_StepHoppers

Step handler of Map_StartHoppers' records: circles the animation about the point against the
player's step. While it is on the ground (depth 0) it takes depth 3 over a tile of the layer with
bits 0x7000; else it now and then jumps (unk_18 up to -384, then back down to 0). The first record
counts the timers: every 40 frames the map's sound 4, every 64 plus a random part the map's sound
8. A record ends once it is off the screen or id is negative
================
*/
void Map_StepHoppers( progRec_t *rec )
{
    fldAnim_t *anim;
    fldLayer_t *layer;
    s32 x;
    s32 z;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id >= 0 ) {
        rec->unk_8 -= mainIface->gameState->player->stepX;
        rec->unk_C -= mainIface->gameState->player->stepZ;
        rec->anim->pos.vx =
            rec->unk_8 + mainIface->rsin( rec->unk_14 & 0xFFF ) * rec->unk_1E / 4096;
        rec->anim->pos.vy =
            rec->unk_C + mainIface->rsin( rec->unk_16 & 0xFFF ) * rec->unk_1E / 4096;
        rec->unk_14 += rec->unk_1A;
        rec->unk_16 += rec->unk_1C;
        anim = rec->anim;
        if ( anim->depth == 0 ) {
            // RULE-EXCEPTION: R30, one layer pointer for both layer records: retail reads the
            // second record into the first one's register (a3), and only after the first
            // record's four fields, as one variable set twice gives
            layer = mainIface->layers[1];
            x = anim->pos.vx + 160 + layer->scrollX + layer->srcX;
            z = anim->pos.vy + 120 + layer->scrollY + layer->srcY;
            layer = mainIface->layers[0];
            if ( layer->cells[( z >> 4 ) % layer->rows * layer->cols + ( x >> 4 ) % layer->cols]
                 & 0x7000 ) {
                anim->depth = 3;
            }
        } else if ( anim->pos.vz == 0 ) {
            if ( ( mainIface->rand() & 0xFF ) == 0 ) {
                rec->anim->pos.vz -= rec->unk_18;
            }
        } else {
            anim->pos.vz -= rec->unk_18;
            if ( rec->unk_18 > 0 ) {
                if ( rec->anim->pos.vz < -384 ) {
                    rec->unk_18 = -rec->unk_18;
                }
            } else if ( rec->anim->pos.vz >= 0 ) {
                rec->anim->pos.vz = 0;
                rec->unk_18 = -rec->unk_18;
            }
        }
        if ( rec == hopperTimerRec ) {
            if ( ++hopperTimers[0] > 40 ) {
                hopperTimers[0] = 0;
                mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x4;
            }
            if ( ++hopperTimers[1] >= 64 ) {
                hopperTimers[1] = mainIface->rand() & 0x1F;
                mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x8;
            }
        }
        if ( rec->anim->pos.vx >= -176 && rec->anim->pos.vx <= 176
             && rec->anim->pos.vy >= -136 && rec->anim->pos.vy <= 136 ) {
            return;
        }
    }
    rec->id = 0;
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[5] = {
    { Map_StartFallers, Map_StepFallers },
    { Map_StartWaveStrips, Map_StepWaveStrips },
    { Map_StartCirclers, Map_StepCirclers },
    { Map_StartHoppers, Map_StepHoppers },
    { Map_StartWaveStrips, Map_StepWaveStrips },
};

/*
================
main

The program's entry, run by WILDARMS.EXE's Exec with argc n: n > 0 starts effect n; n = 0 steps the
effect of the record WILDARMS.EXE runs the program for
================
*/
int main( int argc, char **argv )
{
    progRec_t *rec;

    if ( argc != 0 ) {
        mapHandlers[argc - 1].start( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            mapHandlers[ABS( rec->id ) - 1].step( rec, argv, mainIface->buf );
        }
    }
}

/*
================
Map_SetFootprintSound

For a script: the footprints of the map sound with the map's sound 16
================
*/
void Map_SetFootprintSound( void )
{
    mainIface->requests = MAPREQ_FOOTPRINT_SOUND | SND_MAP | 0x10;
}
