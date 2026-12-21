// 1C.c -- BIN\CDGD.BIN entry 15, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd15/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd05's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017D894, step 1 grows it to 0x1000 and fades the
colour back over 0x20 frames, steps 2-4 play the animations of the table one after the other
(effect cues on frame 1 of step 3 and frame 5 of step 4), step 5 fades to white once no effect
is left, step 6 waits for the fade and returns 1. Each frame plays the sound of the loaded
animation's D_8017D8B4 row on its cue frames. The step-4 cue sits in the template's two arms by
kind (cdgd16, cdgd20 give the arms different cues); here both kinds have the same one, and GCC
merges the arms (the register allocation shows them)
================
*/
s32 func_8017C01C( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlUnit_t         *target;
    s32               done;
    s32               anim;
    s32               k;
    s32               i;

    D_8017D904 = unit->cmd->action >= 21;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( 1, 0xB, ctx );
        obj->view.trans.vx = 0;
        obj->view.trans.vy = 0;
        obj->view.trans.vz = -0xFA;
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, D_8017D894[D_8017D904][0], 4 );
        func_8017C39C( ctx, obj );
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x100;
        obj->view.scale.vy += 0x100;
        obj->view.scale.vz += 0x100;
        if ( obj->view.scale.vx >= 0x1000 ) {
            unit->step++;
            Btl_SetFieldColor( ctx, 0, 0, 0, 0x20, 0 );
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        break;
    case 2:
    case 3:
        if ( unit->step == 3 && obj->anim.frame == 1 ) {
            // BUG: target is never set; retail passes whatever $a3 holds (func_8017D360 does not
            // read it)
            func_8017D360( ctx, unit, target, &obj->view.trans );
        }
    case 4:
        if ( !D_8017D904 ) {
            if ( unit->step == 4 && obj->anim.frame == 5 ) {
                func_8017CEBC( ctx, &obj->view.trans );
                func_8017C490( ctx, obj );
            }
        } else {
            if ( unit->step == 4 && obj->anim.frame == 5 ) {
                func_8017CEBC( ctx, &obj->view.trans );
                func_8017C490( ctx, obj );
            }
        }
        if ( obj->anim.flags & 0x1 ) {
            anim = D_8017D894[D_8017D904][unit->step - 1];
            if ( anim >= 0 ) {
                Btl_PlayAnim( ctx, 0xB, anim, 4 );
                unit->step++;
            } else {
                unit->step = 5;
            }
        }
        break;
    case 5:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            func_8002DC34( 0, 0, 0, 0xFF, 0xFF, 0xFF, 1, 4 );
            unit->step++;
            Snd_FadeOutXaTrack();
        }
        break;
    case 6:
        if ( !func_8002DCCC() ) {
            Btl_ReturnLightColor( ctx, 0, 6 );
            Btl_ReturnLight( ctx, 1 );
            done = 1;
        }
        break;
    }
    k = obj->anim.loaded;
    if ( k < 3 ) {
        if ( k >= 0 && D_8017D8B4[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D8B4[k][i] < 0 ) {
                    break;
                }
                if ( obj->anim.frame == D_8017D8B4[k][i] ) {
                    Snd_Play( D_8017D8B4[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C39C

Sets up the camera moves
================
*/
void func_8017C39C( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0;
    ctx->cam.moves[CAM_EYE].pos.vy = 0x4B000;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].to.vx = -0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x4B000;
    ctx->cam.moves[CAM_EYE].to.vz = 0x4B000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = ( obj->view.trans.vy - 0x96 ) << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C424

Sets up the camera moves
================
*/
void func_8017C424( btlCtx_t *ctx )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x4AC00;
    ctx->cam.moves[CAM_EYE].to.vy = -0x14200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x34000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = -0x1000;
    ctx->cam.moves[CAM_AT].to.vy = -0x9600;
    ctx->cam.moves[CAM_AT].to.vz = 0x4600;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C490

Sets up the camera moves
================
*/
void func_8017C490( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x4AC00;
    ctx->cam.moves[CAM_EYE].to.vy = -0x14200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x34000;
    ctx->cam.moves[CAM_EYE].frames = 64;
    ctx->cam.moves[CAM_EYE].left = 64;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0x1000;
    ctx->cam.moves[CAM_AT].to.vy = -0x9600;
    ctx->cam.moves[CAM_AT].to.vz = 0x4600;
    ctx->cam.moves[CAM_AT].frames = 64;
    ctx->cam.moves[CAM_AT].left = 64;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C4FC

Starts effect 0x609 from unit to target: one entry of kind 0 from pos moved by (0, -0xC800,
-0x5000) to target's place plus its offset, on the ground and in line with pos, over 8 frames
================
*/
s32 func_8017C4FC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                   VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 1; i++ ) {
            entries[i].flags = 2;
            entries[i].unk_1 = 0;
            entries[i].move.from.vx = pos->vx;
            entries[i].move.from.vy = pos->vy - 0xC800;
            entries[i].move.from.vz = pos->vz - 0x5000;
            entries[i].move.to = Btl_GetUnitMove( target )->pos;
            Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
            entries[i].move.to.vy = 0;
            entries[i].move.left = 8;
            entries[i].move.frames = 8;
            entries[i].move.to.vx = entries[i].move.from.vx;
        }
        id = Btl_StartUpperEffect( ctx, 0x609, 1, entries );
        if ( id >= 0 ) {
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
func_8017C65C

Effect handler. Step 1: the record moves on; each entry with a model turns it on (Btl_SetModel,
flags 0x1 and 0x8, unk_6C[0..2] 0x80) facing along its move (Btl_AngleTo; pitched by
Btl_NegAngleTo less a quarter), 0x20 wide and flat. Step 2: while its frames run, each model
steps its move but stays at the place before the step and stretches to a fifth of the length of
the step (from its start's height, Btl_MoveLength); then it widens by 0x200 a frame while
unk_6C[2], then [1], then [0] count down by 0x10 a frame, and goes. Each model's height shrinks
by 0x200 a frame down to 0. When nothing is left the record ends and takes one from btlEffectsLeft
================
*/
void func_8017C65C( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR                  prev;
    VECTOR                  next;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     live;
    s32                     dy;
    s32                     dxz;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                model->flags |= 0x8;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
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
                                                       entry->move.to.vz ) - 0x400;
                model->view.scale.vx = 0x20;
                model->view.scale.vz = 0;
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( move->left > 0 ) {
                    prev = move->pos;
                    Btl_StepMove( move );
                    next = move->pos;
                    move->pos = prev;
                    Btl_PlaceView( move, &model->view );
                    prev = move->to;
                    move->to = next;
                    dy = move->from.vy - move->pos.vy;
                    dxz = Btl_MoveLength( move );
                    model->view.scale.vz = ( SquareRoot0( dy * dy + dxz * dxz ) << 12 ) / 500;
                    move->to = prev;
                    live++;
                } else {
                    model->view.scale.vx += 0x200;
                    model->flags |= 0x8;
                    if ( model->unk_6C[2] != 0 ) {
                        model->unk_6C[2] -= 0x10;
                        live++;
                    } else if ( model->unk_6C[1] != 0 ) {
                        model->unk_6C[1] -= 0x10;
                        live++;
                    } else if ( model->unk_6C[0] != 0 ) {
                        model->unk_6C[0] -= 0x10;
                        live++;
                    } else {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    }
                }
                model->view.scale.vy -= 0x200;
                if ( model->view.scale.vy <= 0 ) {
                    model->view.scale.vy = 0;
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/*
================
func_8017CA80

Starts effect 0x60A: 1 entry
================
*/
s32 func_8017CA80( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 1;
        entries[i].move.from.vx = 0;
        entries[i].move.from.vy = 0;
        entries[i].move.from.vz = pos->vz;
    }
    id = Btl_StartUpperEffect( ctx, 0x60A, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 4;
    }
    return 0;
}

/*
================
func_8017CB10

Effect handler: shows the model of each entry in use at scale 0, coloured (0, unk_6, unk_6) from
the record's unk_6; then grows the models and turns them by 0x40 a frame, each after its delay
unk_4.unk_0, lowering all but the first, and fades their colours by the record's step unk_6: up
to 0x80 (step 2), then, with the step negated, down to 0 (step 3), when the record ends and
takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CB10( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    view_t           view;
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
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                entry->move.frames = 0;
                Btl_PlaceView( &entry->move, &model->view );
                model->view.scale.vx = 0;
                model->view.scale.vy = 0;
                model->view.scale.vz = 0;
                model->unk_6C[0] = 0;
                model->unk_6C[1] = model->unk_6C[2] = rec->timer;
                model->flags |= 0x8;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->view.rot.vy += 0x40;
                model->view.scale.vx += 0x100;
                model->view.scale.vy += 0x100;
                model->view.scale.vz += 0x100;
                move = &entry->move;
                if ( move->frames != 0 ) {
                    if ( --move->frames == 0 ) {
                        model->flags |= 0x1;
                    }
                } else {
                    if ( i != 0 ) {
                        move->pos.vz -= move->left;
                        Btl_PlaceView( move, &model->view );
                    }
                    if ( model->unk_6C[0] != 0 ) {
                        model->unk_6C[0] += rec->timer;
                    }
                    if ( model->unk_6C[1] != 0 ) {
                        model->unk_6C[1] += rec->timer;
                    }
                    if ( model->unk_6C[2] != 0 ) {
                        model->unk_6C[2] += rec->timer;
                    }
                    model->flags |= 0x8;
                    if ( rec->step == 2 ) {
                        if ( model->unk_6C[1] >= 0x80 ) {
                            model->unk_6C[0] = 0;
                            model->unk_6C[1] = model->unk_6C[2] = 0x80;
                        } else {
                            live++;
                        }
                    } else if ( rec->step == 3 ) {
                        if ( model->unk_6C[1] == 0 ) {
                            entry->flags &= ~0x1;
                            model->used = 0;
                            model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0;
                        } else {
                            live++;
                        }
                    }
                }
            }
        }
        if ( !live ) {
            if ( rec->step == 2 ) {
                rec->step = 3;
                rec->timer *= -1;
            } else {
                rec->step = 0;
                btlEffectsLeft--;
            }
        }
        break;
    }
}

/*
================
func_8017CEBC

Starts effect 0x60B: 1 entry
================
*/
s32 func_8017CEBC( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 0;
        entries[i].unk_1 = 0;
        entries[i].move.from.vx = pos->vx << 8;
        entries[i].move.from.vy = 0;
        entries[i].move.from.vz = pos->vz << 8;
        entries[i].move.left = 16;
    }
    id = Btl_StartUpperEffect( ctx, 0x60B, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 60;
    }
    return 0;
}

/*
================
func_8017CF58

Effect handler: while its timer runs, on every other frame starts func_8017D0C0 at a random
place around the first entry's start (x and z within its spread unk_4.unk_4, which then grows
by 0x20); then, with D_8017D904 set, it starts func_8017CA80 at that start, and the record
ends and takes one from btlEffectsLeft
================
*/
void func_8017CF58( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; cdef08 func_8017C1F0 uses it at sp+0x10
    btlEffectEntry_t entry;
    btlMove_t *move = &rec->entries[0].move;
    s32 d;

    if ( rec->timer != 0 ) {
        if ( !( rec->timer & 1 ) ) {
            move->pos.vx = move->from.vx + ( ( rand() % move->left - move->left / 2 ) << 8 );
            d = rand() % move->left - move->left / 2;
            move->pos.vy = move->from.vy;
            move->pos.vz = move->from.vz + ( d << 8 );
            func_8017D0C0( ctx, &move->pos );
            move->left += 0x20;
        }
        rec->timer--;
    } else {
        if ( D_8017D904 ) {
            func_8017CA80( ctx, &move->from );
        }
        rec->step = 0;
        btlEffectsLeft--;
    }
}

/*
================
func_8017D0C0

Starts effect 0x60C: one entry of kind 0x5D
================
*/
void func_8017D0C0( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entry;

    entry.flags = 2;
    entry.unk_1 = 0x5D;
    entry.move.from.vx = pos->vx;
    entry.move.from.vy = -0x25800;
    entry.move.from.vz = pos->vz;
    Btl_StartUpperEffect( ctx, 0x60C, 1, &entry );
}

/*
================
func_8017D114

Effect handler. Step 1: shows each entry's model, placed, at height scale 0x2000, coloured
from D_8017D8E4 at random. Step 2: places each model, turned to a random y angle, shrinking
by 0x400 a frame in x and z until it is gone, then drops it; the record ends when no entry
is left, and takes one from btlEffectsLeft
================
*/
void func_8017D114( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     k;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vy = 0x2000;
                model->flags |= 0x8;
                k = rand() & 7;
                model->unk_6C[0] = D_8017D8E4[k].r;
                model->unk_6C[1] = D_8017D8E4[k].g;
                model->unk_6C[2] = D_8017D8E4[k].b;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_PlaceView( move, &model->view );
                model->view.rot.vy = rand() & 0xFFF;
                model->view.scale.vx -= 0x400;
                model->view.scale.vz -= 0x400;
                if ( model->view.scale.vz > 0 ) {
                    live++;
                } else {
                    entry->flags &= ~0x1;
                    model->used = 0;
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/*
================
func_8017D360

Starts effect 0x60D four times, four frames apart: 16 entries of kind 0x4E at pos, raised by
0x8C and moved 0xC8 back (in 1/256 units); the records' btlEffectArgs word unk_C is 4
================
*/
s32 func_8017D360( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                   VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 4;
        entries[i].unk_1 = 0x4E;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy - 0x8C00;
        entries[i].move.from.vz = pos->vz - 0xC800;
    }
    for ( i = 0; i < 4; i++ ) {
        id = Btl_StartUpperEffect( ctx, 0x60D, 16, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
            btlEffectArgs[id].arg = 4;
        }
    }
    return 0;
}

/*
================
func_8017D46C

Effect handler. Step 1, after the record's delay: the record moves on; an entry with a model
turns it on (Btl_SetModel, flag 0x1) and places it, one with an object shows it (kind unk_1, 1)
at the record's btlEffectArgs size unk_C and moves it from its place to a random point up to 7
units off on each axis, times the entry's number, in 12..43 frames (as cdef06's
func_8017CF60). Step 2: the models go when the record's timer runs out; each object moves and
shrinks with its frames left and goes once its move ends; the record ends when nothing is
left, and takes one from btlEffectsLeft (cdgd13's func_8017D9A0 without its closing effect)
================
*/
void func_8017D46C( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR                  center;
    // R36: declared, unused; cdgd13 func_8017D444 uses it at sp+0x20
    VECTOR                  pos;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    s32                     i;
    s32                     r;
    s32                     m;
    s32                     n;
    s32                     more;

    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        // R36: copied and never read, as retail (a dead store to the stack, as in cdef06's
        // func_8017CF60)
        center = rec->entries[0].move.pos;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->unk_2, entry->unk_1 );
                    model->flags |= 0x1;
                    Btl_PlaceView( &entry->move, &model->view );
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                    obj->anim.scale.vx = obj->anim.scale.vy =
                        btlEffectArgs[rec - btlEffects].arg << 12;

                    r = rand();
                    m = r & 7;
                    if ( r & 0x40 ) {
                        n = m << 8;
                    } else {
                        n = -( m << 8 );
                    }
                    entry->move.to.vx = entry->move.pos.vx;
                    entry->move.from.vx = entry->move.pos.vx + n * ( i + 1 );

                    r = rand();
                    m = r & 7;
                    if ( r & 0x40 ) {
                        n = m << 8;
                    } else {
                        n = -( m << 8 );
                    }
                    entry->move.to.vy = entry->move.pos.vy;
                    entry->move.from.vy = entry->move.pos.vy + n * ( i + 1 );

                    r = rand();
                    m = r & 7;
                    if ( r & 0x40 ) {
                        n = m << 8;
                    } else {
                        n = -( m << 8 );
                    }
                    entry->move.to.vz = entry->move.pos.vz;
                    entry->move.from.vz = entry->move.pos.vz + n * ( i + 1 );

                    entry->move.left = entry->move.frames = ( rand() & 0x1F ) + 12;
                    Btl_PlaceView( &entry->move, &obj->view );
                }
            }
        }
    } else {
        // RULE-EXCEPTION: R30, n is the scatter offset in step 1 and the count of what is
        // left here: retail keeps both in one saved register (as cdef06's func_8017CF60)
        n = 0;
        if ( rec->timer < 0x7D00 ) {
            rec->timer--;
        }
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    if ( model->used ) {
                        if ( rec->timer <= 0 ) {
                            entry->flags &= ~0x1;
                            model->used = 0;
                        } else {
                            n++;
                        }
                    }
                } else if ( obj->flags ) {
                    obj->anim.scale.vx = obj->anim.scale.vy =
                        btlEffectArgs[rec - btlEffects].arg *
                            ( entry->move.left << 12 ) / entry->move.frames;
                    more = Btl_StepMove( &entry->move );
                    Btl_PlaceView( &entry->move, &obj->view );
                    if ( !more ) {
                        entry->flags &= ~0x1;
                        obj->flags = 0;
                    } else {
                        n++;
                    }
                }
            }
        }
        if ( !n ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
    }
}
