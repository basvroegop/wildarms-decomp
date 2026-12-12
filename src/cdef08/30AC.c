// 30AC.c -- BIN\CDEF.BIN entry 8, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef08/30AC.h"

/*
================
func_8017F0AC

Effect handler. Step 1: for each entry that func_800A1778 finds no model for, colours the
record target's func_80071AAC object (identity colour matrix, grey 0x40) on its first frame
(64 frames left), then counts it down and drops the colour when it runs out; the record ends
when no entry is left, takes one from D_800D3034 and is freed (func_800A189C). cdef11's
func_8017D188 is this function
================
*/
void func_8017F0AC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    MATRIX                  colours = { { { ONE, 0, 0 }, { 0, ONE, 0 }, { 0, 0, ONE } } };
    CVECTOR                 colour = { 0x40, 0x40, 0x40 };
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkObj_8008E14C         *target;
    s32                     i;
    s32                     live;

    if ( rec->unk_0 == 1 ) {
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                target = func_80071AAC( D_8012D3F0[rec - D_800D2CDC].unk_4 );
                if ( entry->unk_4.unk_4 == 0x40 ) {
                    func_800890F8( target, colours, colour );
                }
                if ( entry->unk_4.unk_4 > 0 ) {
                    entry->unk_4.unk_4--;
                    live++;
                } else {
                    func_80089394( target );
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
        }
    }
}

INCLUDE_ASM("asm/cdef08/nonmatchings/30AC", func_8017F2B8);
#ifdef NON_MATCHING
/*
================
func_8017F2B8

Effect handler. Step 1: shows each entry's obj (kind unk_1, 1) on a circle around its place,
a turn split evenly between the entries, moving out from radius 0 to its unk_4.unk_4 over 24
frames after 0xE0, colours the scene (0x2000 grey, then D_8017F9D4, grey 0x20) and points the
camera at the first entry. Step 2: steps each move (func_8006C37C) while its frames last; when
none is left the record ends, takes one from D_800D3034, is freed (func_800A189C), and the
colours and camera return over 32 frames
NON_MATCHING: register/frame. The overlays build at -G0 now, which gives retail's hoisted
&D_8017F9D4; still open: retail's frame is 8 bytes smaller and its loop pointer is
&entry->unk_4 (this build: &entry->unk_4.unk_1C.vz); 56 of 200 words differ (53 with the angle
step in the for header, kept here as cdef09 func_8018074C, the same template, has it; move set at
the loop top, move from rec->unk_8[i], or step 2 without move: worse). Retail reduces move to a
register of its own (rec + 0xC, 0x40 a pass) and copies it after func_800A17F0
Lane 12: the 8 frame bytes are one dead-pseudo slot (combine leaves the copied entry tests of
both loops and the switch index's sign extension; retail has one fewer, as cdef08 E45C)
Lane 43 (cc1 -dL): retail's step-1 accesses stay on move ($s0) and only entry->unk_1 is a giv,
so move's giv takes it (-3($s1)) and is reduced; here CSE folds every move-> access into an
entry address, the last one takes all and move is not worth while. move->unk_4 in step 2, move
set before func_800A17F0: unchanged; move->unk_4 for step 1's rec->unk_8[i] read: worse
Lane 67: a second move = &entry->unk_4 (loop top or before the call), i or live per case block:
worse (55..77 words)
================
*/
void func_8017F2B8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;
    s32                     angle;
    s32                     step;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        angle = 0;
        step = 0x1000 / rec->unk_4;
        for ( i = 0; i < rec->unk_4; i++, entry++, angle += step ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                func_800A17F0( entry, obj, entry->unk_1, 1 );
                move = &entry->unk_4;
                move->unk_1C.vy = angle;
                move->unk_1C.vz = 0;
                func_8006CF9C( func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz ),
                               &obj->unk_4 );
                move->unk_1C.vy = angle;
                move->unk_C.vx = move->unk_2C.vx;
                move->unk_C.vy = move->unk_2C.vy;
                move->unk_C.vz = move->unk_2C.vz;
                move->unk_1C.vz = rec->unk_8[i].unk_4.unk_4;
                func_800A1918( move, move->unk_1C.vy, move->unk_1C.vz );
                move->unk_8 = 0xE0;
                move->unk_4 = 0x18;
                move->unk_0 = 0x18;
                move->unk_1C.vx = move->unk_2C.vx;
                move->unk_1C.vy = move->unk_2C.vy;
                move->unk_1C.vz = move->unk_2C.vz;
            }
        }
        D_8017F9D4.r = D_8017F9D4.g = D_8017F9D4.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_8017F9D4.r, D_8017F9D4.g, D_8017F9D4.b, 0, 0, 4 );
        func_80079FDC( ctx );
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            if ( ( entry->unk_0 & 0x1 ) && !func_800A1778( entry, &model, &obj ) ) {
                move = &entry->unk_4;
                func_8006C37C( move );
                func_8006CF9C( move, &obj->unk_4 );
                if ( entry->unk_4.unk_4 > 0 ) {
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->unk_0 = 0;
            D_800D3034--;
            func_800A189C( rec );
            func_800889E8( ctx, 0x20, 6 );
            func_80079FE4( ctx, 0x20 );
        }
        break;
    }
}
#endif

/*
================
func_8017F5D8

Effect handler, as cdef05 func_8017DB18: step 1 turns each entry's model on (func_80078A7C,
flag 0x1) facing along its move (func_8006C6A0, pitched by func_8006C7B8) at scale 0x400, over
32 frames; the light D_8017F9D4 starts at 0x20. Step 2 steps and places each move, shows
func_800A1BB0's kind 0, 0x58 at its place every fourth frame and drops the model once its frames
run out; when none is left func_800A2470 runs on the record target, the record ends, takes one
from D_800D3034 and the colours go back. While the record runs the camera looks at the first
entry's place
================
*/
void func_8017F5D8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec )
{
    UnkEffectEntry_80087A74 *entry;
    UnkModel_800789BC       *model;
    UnkObj_800A17F0         *obj;
    UnkMove_8006C250        *move;
    s32                     i;
    s32                     live;

    switch ( rec->unk_0 ) {
    case 1:
        rec->unk_0++;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_80078A7C( entry->unk_2, entry->unk_1 );
                model->unk_1 |= 0x1;
                func_8006CF9C( move, &model->unk_4 );
                // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                // (5BA18.h)
                model->unk_4.unk_4.vy = func_8006C6A0( entry->unk_4.unk_C.vz,
                                                       entry->unk_4.unk_C.vx,
                                                       entry->unk_4.unk_1C.vz,
                                                       entry->unk_4.unk_1C.vx );
                model->unk_4.unk_4.vx = func_8006C7B8( entry->unk_4.unk_C.vy,
                                                       entry->unk_4.unk_C.vz,
                                                       entry->unk_4.unk_1C.vy,
                                                       entry->unk_4.unk_1C.vz );
                model->unk_4.unk_1C.vx = model->unk_4.unk_1C.vy = model->unk_4.unk_1C.vz = 0x400;
                entry->unk_4.unk_0 = 32;
                entry->unk_4.unk_4 = 32;
            }
        }
        D_8017F9D4.r = D_8017F9D4.g = D_8017F9D4.b = 0x20;
        func_80088870( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        func_80088870( ctx, D_8017F9D4.r, D_8017F9D4.g, D_8017F9D4.b, 0, 0, 4 );
        func_80079FDC( ctx );
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        break;
    case 2:
        live = 0;
        entry = rec->unk_8;
        for ( i = 0; i < rec->unk_4; i++, entry++ ) {
            move = &entry->unk_4;
            if ( ( entry->unk_0 & 0x1 ) && func_800A1778( entry, &model, &obj ) ) {
                func_8006C250( move );
                func_8006CF9C( move, &model->unk_4 );
                if ( !( move->unk_4 & 3 ) ) {
                    func_800A1BB0( ctx, 0, 0x58, move->unk_2C, 0x7D00 );
                }
                if ( move->unk_4 > 0 ) {
                    live++;
                } else {
                    entry->unk_0 &= ~0x1;
                    model->unk_0 = 0;
                }
            }
        }
        if ( !live ) {
            func_800A2470( ctx, D_8012D3F0[rec - D_800D2CDC].unk_4, 2, 2, 0xA );
            rec->unk_0 = 0;
            D_800D3034--;
            func_800889E8( ctx, 0x20, 6 );
            func_80079FE4( ctx, 0x20 );
            return;
        }
        func_80079FA8( ctx, rec->unk_8[0].unk_4.unk_2C );
        break;
    }
}
