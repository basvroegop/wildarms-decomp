// 30AC.c -- BIN\CDEF.BIN entry 8, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef08/30AC.h"

/*
================
func_8017F0AC

Effect handler. Step 1: for each entry that Btl_GetEntryObj finds no model for, colours the
record target's Btl_GetUnitObj object (identity colour matrix, grey 0x40) on its first frame
(64 frames left), then counts it down and drops the colour when it runs out; the record ends
when no entry is left, takes one from btlEffectsLeft and is freed (Btl_FreeEffectObjs). cdef11's
func_8017D188 is this function
================
*/
void func_8017F0AC( btlCtx_t *ctx, btlEffect_t *rec )
{
    MATRIX                  colours = { { { ONE, 0, 0 }, { 0, ONE, 0 }, { 0, 0, ONE } } };
    CVECTOR                 colour = { 0x40, 0x40, 0x40 };
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlObj_t                *target;
    s32                     i;
    s32                     live;

    if ( rec->step == 1 ) {
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                target = Btl_GetUnitObj( btlEffectArgs[rec - btlEffects].target );
                if ( entry->move.left == 0x40 ) {
                    Btl_SetObjLight( target, colours, colour );
                }
                if ( entry->move.left > 0 ) {
                    entry->move.left--;
                    live++;
                } else {
                    Btl_ClearObjLight( target );
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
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
camera at the first entry. Step 2: steps each move (Btl_EaseMove) while its frames last; when
none is left the record ends, takes one from btlEffectsLeft, is freed (Btl_FreeEffectObjs), and the
colours and camera return over 32 frames
NON_MATCHING: register/frame. The overlays build at -G0 now, which gives retail's hoisted
&D_8017F9D4; still open: retail's frame is 8 bytes smaller and its loop pointer is
&entry->unk_4 (this build: &entry->unk_4.unk_1C.vz); 56 of 200 words differ (53 with the angle
step in the for header, kept here as cdef09 func_8018074C, the same template, has it; move set at
the loop top, move from rec->unk_8[i], or step 2 without move: worse). Retail reduces move to a
register of its own (rec + 0xC, 0x40 a pass) and copies it after Btl_StartEntryAnim
Lane 12: the 8 frame bytes are one dead-pseudo slot (combine leaves the copied entry tests of
both loops and the switch index's sign extension; retail has one fewer, as cdef08 E45C)
Lane 43 (cc1 -dL): retail's step-1 accesses stay on move ($s0) and only entry->unk_1 is a giv,
so move's giv takes it (-3($s1)) and is reduced; here CSE folds every move-> access into an
entry address, the last one takes all and move is not worth while. move->unk_4 in step 2, move
set before Btl_StartEntryAnim: unchanged; move->unk_4 for step 1's rec->unk_8[i] read: worse
Lane 67: a second move = &entry->unk_4 (loop top or before the call), i or live per case block:
worse (55..77 words)
================
*/
void func_8017F2B8( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     live;
    s32                     angle;
    s32                     step;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                move = &entry->move;
                move->to.vy = angle;
                move->to.vz = 0;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                               &obj->view );
                move->to.vy = angle;
                move->from.vx = move->pos.vx;
                move->from.vy = move->pos.vy;
                move->from.vz = move->pos.vz;
                move->to.vz = rec->entries[i].move.left;
                Btl_CircleMoveXZ( move, move->to.vy, move->to.vz );
                move->ease = 0xE0;
                move->left = 0x18;
                move->frames = 0x18;
                move->to.vx = move->pos.vx;
                move->to.vy = move->pos.vy;
                move->to.vz = move->pos.vz;
            }
        }
        D_8017F9D4.r = D_8017F9D4.g = D_8017F9D4.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, D_8017F9D4.r, D_8017F9D4.g, D_8017F9D4.b, 0, 0, 4 );
        Btl_StopLight( ctx );
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_EaseMove( move );
                Btl_PlaceView( move, &obj->view );
                if ( entry->move.left > 0 ) {
                    live++;
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            Btl_ReturnLightColor( ctx, 0x20, 6 );
            Btl_ReturnLight( ctx, 0x20 );
        }
        break;
    }
}
#endif

/*
================
func_8017F5D8

Effect handler, as cdef05 func_8017DB18: step 1 turns each entry's model on (Btl_SetModel,
flag 0x1) facing along its move (Btl_AngleTo, pitched by Btl_NegAngleTo) at scale 0x400, over
32 frames; the light D_8017F9D4 starts at 0x20. Step 2 steps and places each move, shows
Btl_StartPlainEffect's kind 0, 0x58 at its place every fourth frame and drops the model once its frames
run out; when none is left Btl_StartModelBurst runs on the record target, the record ends, takes one
from btlEffectsLeft and the colours go back. While the record runs the camera looks at the first
entry's place
================
*/
void func_8017F5D8( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= 0x1;
                Btl_PlaceView( move, &model->view );
                // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                // (5BA18.h)
                model->view.rot.vy = Btl_AngleTo( entry->move.from.vz,
                                                       entry->move.from.vx,
                                                       entry->move.to.vz,
                                                       entry->move.to.vx );
                model->view.rot.vx = Btl_NegAngleTo( entry->move.from.vy,
                                                       entry->move.from.vz,
                                                       entry->move.to.vy,
                                                       entry->move.to.vz );
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0x400;
                entry->move.frames = 32;
                entry->move.left = 32;
            }
        }
        D_8017F9D4.r = D_8017F9D4.g = D_8017F9D4.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, D_8017F9D4.r, D_8017F9D4.g, D_8017F9D4.b, 0, 0, 4 );
        Btl_StopLight( ctx );
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StepMove( move );
                Btl_PlaceView( move, &model->view );
                if ( !( move->left & 3 ) ) {
                    Btl_StartPlainEffect( ctx, 0, 0x58, move->pos, 0x7D00 );
                }
                if ( move->left > 0 ) {
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            }
        }
        if ( !live ) {
            Btl_StartModelBurst( ctx, btlEffectArgs[rec - btlEffects].target, 2, 2, 0xA );
            rec->step = 0;
            btlEffectsLeft--;
            Btl_ReturnLightColor( ctx, 0x20, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            return;
        }
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        break;
    }
}
