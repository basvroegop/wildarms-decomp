// btl_fx_dispell.c -- the last effect handlers of cdef08 (BIN\CDEF.BIN entry 8), of the spells
// Dispell, Eraser and Prison. All names are invented (R7). Map and evidence: reports/overlays.md,
// section 4.
// Text at offset 0x30AC of the overlay, formerly 30AC.c; the file name is invented (R7).

#include "common.h"
#include "cdef08/btl_fx_dispell.h"

/* ===== The handlers, continued ===== */

/*
================
Btl_EffectTargetLight

The handler of FXKIND_TARGET_LIGHT (named for what it does; "Dispell", "Eraser"): for each entry
with a sprite, gives the record target's object a light of its own (an identity colour matrix, back
colour 0x40; Btl_SetObjLight) on its first frame (64 frames left), then counts it down and takes
the light away; the record ends when no entry is left, takes one from btlEffectsLeft and is freed
(Btl_FreeEffectObjs). cdef11's Btl_EffectTargetLight is this function
================
*/
void Btl_EffectTargetLight( btlCtx_t *ctx, btlEffect_t *rec )
{
    MATRIX colours = { { { ONE, 0, 0 }, { 0, ONE, 0 }, { 0, 0, ONE } } };
    CVECTOR colour = { 0x40, 0x40, 0x40 };
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlObj_t *target;
    s32 i;
    s32 live;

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

INCLUDE_ASM("asm/cdef08/nonmatchings/btl_fx_dispell", Btl_EffectDispell);
#ifdef NON_MATCHING
/*
================
Btl_EffectDispell

The handler of FXKIND_DISPELL ("Dispell", "Eraser"). Step 1: shows each entry's sprite on a circle
around its place, a turn split evenly between the entries, to move out from radius 0 to its
move.left in 24 frames, slowing (move.ease 0xE0); the back colour lightBackColor goes to 0x20 and
the light to the first entry. Step 2: steps each move (Btl_EaseMove) while its frames last; when
none is left the record ends, takes one from btlEffectsLeft, is freed (Btl_FreeEffectObjs), and the
light goes back over 32 frames
NON_MATCHING: register/frame. The overlays build at -G0 now, which gives retail's hoisted
&lightBackColor; still open: retail's frame is 8 bytes smaller and its loop pointer is
&entry->move (this build: &entry->move.to.vz); 56 of 200 words differ (53 with the angle
step in the for header, kept here as cdef09 Btl_EffectFlash, the same template, has it; move set at
the loop top, move from rec->entries[i], or step 2 without move: worse). Retail reduces move to a
register of its own (rec + 0xC, 0x40 a pass) and copies it after Btl_StartEntryAnim
Lane 12: the 8 frame bytes are one dead-pseudo slot (combine leaves the copied entry tests of
both loops and the switch index's sign extension; retail has one fewer, as cdef08 E45C)
Lane 43 (cc1 -dL): retail's step-1 accesses stay on move ($s0) and only entry->gfxId is a giv,
so move's giv takes it (-3($s1)) and is reduced; here CSE folds every move-> access into an
entry address, the last one takes all and move is not worth while. move->left in step 2, move
set before Btl_StartEntryAnim: unchanged; move->left for step 1's rec->entries[i] read: worse
Lane 67: a second move = &entry->move (loop top or before the call), i or live per case block:
worse (55..77 words)
================
*/
void Btl_EffectDispell( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlMove_t *move;
    s32 i;
    s32 live;
    s32 angle;
    s32 step;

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
        lightBackColor.r = lightBackColor.g = lightBackColor.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
        Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b, 0, 0,
                           LIGHTF_BACK );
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
            Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
            Btl_ReturnLight( ctx, 0x20 );
        }
        break;
    }
}
#endif

/*
================
Btl_EffectPrison

The handler of FXKIND_PRISON ("Prison", "Hi-Prison"), as cdef05's Btl_EffectMissile: step 1 shows
each entry's model facing along its move (Btl_AngleTo, pitched by Btl_NegAngleTo) at scale 0x400,
to fly there in 32 frames; the back colour lightBackColor goes to 0x20. Step 2 steps and places
each move, leaves a plain effect (0x58) at its place every fourth frame and drops the model once
its frames run out; when none is left a model burst (2) starts on the record target, the record
ends, takes one from btlEffectsLeft and the light goes back. While the record runs the light
follows the first entry
================
*/
void Btl_EffectPrison( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlMove_t *move;
    s32 i;
    s32 live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                Btl_PlaceView( move, &model->view );
                // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended
                // (btl_model.h)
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
        lightBackColor.r = lightBackColor.g = lightBackColor.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
        Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b, 0, 0,
                           LIGHTF_BACK );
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
            Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
            Btl_ReturnLight( ctx, 0x20 );
            return;
        }
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
        break;
    }
}
