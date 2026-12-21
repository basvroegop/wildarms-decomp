// 1C.c -- BIN\CDGD.BIN entry 4, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd04/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd09's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017D3E8, step 1 grows it to 0x1000, step 2 runs the
cues of the kind (D_8017D438): screen flashes, func_8017C974 bursts, the effect on every unit of
every group (once for the first kind, D_8017D43C), camera turns, and for the second kind the
model moves forward from frame 25 to 54; steps 2-4 play the animations of the table one after
the other, step 5 fades to white once no effect is left, step 6 waits for the fade and returns
1. Each frame plays the sound of the loaded animation's D_8017D408 row on its cue frames
================
*/
s32 func_8017C01C( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;
    s32               done;
    s32               anim;
    s32               k;
    s32               i;
    s32               j;

    D_8017D438 = unit->cmd->action >= 21;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( 1, 0xB, ctx );
        obj->view.trans.vx = 0;
        obj->view.trans.vy = -0x64;
        obj->view.trans.vz = -0xFA;
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, D_8017D3E8[D_8017D438][0], 4 );
        if ( !D_8017D438 ) {
            func_8017C6AC( ctx, obj );
        } else {
            func_8017C7E8( ctx, obj );
        }
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x100;
        obj->view.scale.vy += 0x100;
        obj->view.scale.vz += 0x100;
        if ( obj->view.scale.vx >= 0x1000 ) {
            unit->step++;
            if ( !D_8017D438 ) {
                func_8017C70C( ctx, obj );
            } else {
                func_8017C830( ctx, obj );
            }
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        D_8017D43C = 0;
        break;
    case 2:
        if ( !D_8017D438 ) {
            if ( obj->anim.frame == 19 || obj->anim.frame == 24 ||
                 obj->anim.frame == 43 || obj->anim.frame == 45 ) {
                func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            } else if ( obj->anim.frame == 20 ) {
                func_8017C974( ctx, unit, NULL, &obj->view.trans, -0x118, -0x136 );
            } else if ( obj->anim.frame == 40 ) {
                if ( !D_8017D43C ) {
                    D_8017D43C = 1;
                    for ( i = 0; i < ctx->groups.count; i++ ) {
                        // RULE-EXCEPTION: R30, k holds the group index here and the animation
                        // row below, as in cdgd09's handler
                        k = ctx->groups.ids[i];
                        group = &ctx->groups.group[k];
                        for ( j = 0; j < group->count; j++ ) {
                            func_8017CC28( ctx, unit,
                                           &ctx->groups.group[k].unit[group->ids[j]],
                                           &obj->view.trans );
                        }
                    }
                }
                func_8017C780( ctx, obj );
            }
        } else {
            if ( obj->anim.frame == 8 || obj->anim.frame == 12 ||
                 obj->anim.frame == 38 || obj->anim.frame == 42 ) {
                func_8002DC34( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            } else if ( obj->anim.frame == 10 ) {
                func_8017C974( ctx, unit, NULL, &obj->view.trans, -0xB4, -0xB4 );
                func_8017C8B0( ctx, obj );
            } else if ( obj->anim.frame == 30 ) {
                func_8017C930( ctx, obj );
            } else if ( obj->anim.frame == 40 ) {
                for ( i = 0; i < ctx->groups.count; i++ ) {
                    k = ctx->groups.ids[i];
                    group = &ctx->groups.group[k];
                    for ( j = 0; j < group->count; j++ ) {
                        func_8017D0A8( ctx, unit, &ctx->groups.group[k].unit[group->ids[j]] );
                    }
                }
            }
            if ( obj->anim.frame >= 25 && obj->anim.frame < 55 ) {
                obj->view.trans.vz += 0x48;
            }
        }
    case 3:
    case 4:
        if ( obj->anim.flags & 0x1 ) {
            anim = D_8017D3E8[D_8017D438][unit->step - 1];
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
        if ( k >= 0 && D_8017D408[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D408[k][i] < 0 ) {
                    break;
                }
                if ( obj->anim.frame == D_8017D408[k][i] ) {
                    Snd_Play( D_8017D408[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C6AC

Sets up the camera moves
================
*/
void func_8017C6AC( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x23200;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x10600;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x2EA00;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = obj->view.trans.vy << 8;
    ctx->cam.moves[CAM_AT].pos.vz = ((obj->view.trans.vz + 0xFA) << 8);
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C70C

Sets up the camera moves
================
*/
void func_8017C70C( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x29A00;
    ctx->cam.moves[CAM_EYE].to.vy = 0;
    ctx->cam.moves[CAM_EYE].to.vz = 0xB200;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].to.vy = (( obj->view.trans.vy - 0x86 ) << 8);
    ctx->cam.moves[CAM_AT].to.vz = obj->view.trans.vz << 8;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C780

Sets up the camera moves
================
*/
void func_8017C780( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x15200;
    ctx->cam.moves[CAM_EYE].to.vy = -0x18600;
    ctx->cam.moves[CAM_EYE].to.vz = -0x3D600;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x8A00;
    ctx->cam.moves[CAM_AT].to.vz = -0x7000;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C7E8

Sets up the camera moves
================
*/
void func_8017C7E8( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x15200;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x18600;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x3D600;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = 0;
    ctx->cam.moves[CAM_AT].pos.vy = -0x8A00;
    ctx->cam.moves[CAM_AT].pos.vz = -0x7000;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C830

Sets up the camera moves
================
*/
void func_8017C830( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x31200;
    ctx->cam.moves[CAM_EYE].to.vy = -0x5600;
    ctx->cam.moves[CAM_EYE].to.vz = -0x19600;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].to.vy = (( obj->view.trans.vy - 0x40 ) << 8);
    ctx->cam.moves[CAM_AT].to.vz = ((obj->view.trans.vz + 0x28) << 8);
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C8B0

Sets up the camera moves
================
*/
void func_8017C8B0( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x18200;
    ctx->cam.moves[CAM_EYE].to.vy = -0x5600;
    ctx->cam.moves[CAM_EYE].to.vz = -0x10800;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].to.vy = (( obj->view.trans.vy - 0x50 ) << 8);
    ctx->cam.moves[CAM_AT].to.vz = ((obj->view.trans.vz + 0x38) << 8);
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C930

Sets up the camera moves
================
*/
void func_8017C930( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x2C200;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x5600;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x38800;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = 0;
    ctx->cam.moves[CAM_AT].pos.vy = -0xB400;
    ctx->cam.moves[CAM_AT].pos.vz = 0xFE00;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C974

Starts effect 0x5F3 from unit to target: one entry of kind 0x5D at pos moved by (dy, dz)
and raised by 0x258
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017C974( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                    VECTOR *pos, s32 dy, s32 dz )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.unk_1 = 0x5D;
    entry.move.from.vx = pos->vx;
    entry.move.from.vy = pos->vy + ( dy << 8 ) - 0x25800;
    entry.move.from.vz = pos->vz + ( dz << 8 );
    id = Btl_StartUpperEffect( ctx, 0x5F3, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
}

/*
================
func_8017CA30

Effect handler. Step 1: shows each entry's model, placed, sized (0xAAA, 0x2000), for 10
frames. Step 2: places each model, turned to a random y angle, until its frames run out, then
drops it; the record ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void func_8017CA30( btlCtx_t *ctx, btlEffect_t *rec )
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
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = 0xAAA;
                model->view.scale.vy = 0x2000;
                entry->move.left = 10;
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
                if ( entry->move.left > 0 ) {
                    entry->move.left--;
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
func_8017CC28

Starts effect 0x5F4 from unit to target: one entry of kind 0x5D from pos moved by (0, -0x8200,
-0x7800) to target's place plus its offset; the effect's timer is the move's length
================
*/
void func_8017CC28( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                    VECTOR *pos )
{
    btlEffectEntry_t entry;
    btlEffect_t *effect;
    s32 id;

    entry.flags = 2;
    entry.unk_1 = 0x5D;
    entry.move.from.vx = pos->vx;
    entry.move.from.vy = pos->vy - 0x8200;
    entry.move.from.vz = pos->vz - 0x7800;
    entry.move.to = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.to, Btl_GetUnitOffset( target ) );
    id = Btl_StartUpperEffect( ctx, 0x5F4, 1, &entry );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = Btl_MoveLength( &entry.move );
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
}

/*
================
func_8017CD4C

Effect handler. Step 1: shows each entry's model (0x1), placed, 0x400 wide and as tall as the
record's timer / 300, turned to face along its move, for 40 frames. Step 2: each model flickers
in width and rocks from side to side by its frames; at 40 and 20 frames left runs
Btl_StartBurst on the record target, and when the frames run out drops the model; the record
ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void func_8017CD4C( btlCtx_t *ctx, btlEffect_t *rec )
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
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vy = ( rec->timer << 12 ) / 300;
                model->view.scale.vx = 0x400;
                // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended (5BA18.h)
                model->view.rot.vy = Btl_AngleTo( entry->move.from.vz, entry->move.from.vx,
                                                       entry->move.to.vz,
                                                       entry->move.to.vx );
                entry->move.left = 0x28;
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
                model->view.scale.vx = ( rand() & 0x1FF ) + 0x400;
                if ( move->left & 1 ) {
                    model->view.rot.vy += 0x400;
                    model->view.rot.vx = Btl_NegAngleTo( move->from.vy,
                                                           move->from.vz,
                                                           move->to.vy,
                                                           move->to.vz ) + 0x800;
                    model->view.rot.vz = 0;
                } else {
                    model->view.rot.vy -= 0x400;
                    model->view.rot.vz = Btl_NegAngleTo( move->from.vy,
                                                           move->from.vz,
                                                           move->to.vy,
                                                           move->to.vz );
                    model->view.rot.vx = 0x800;
                }
                if ( move->left == 40 || move->left == 20 ) {
                    Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10, 2, 4, 0x6D,
                                   0x5A );
                }
                if ( move->left > 0 ) {
                    move->left--;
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
func_8017D0A8

Starts effect 0x5F5 from unit to target: one entry of kind 0x5D at target's place plus its
offset, at height -0x25800
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017D0A8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.unk_1 = 0x5D;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.from.vy = -0x25800;
    id = Btl_StartUpperEffect( ctx, 0x5F5, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].target = target;
    }
}

/*
================
func_8017D180

Effect handler. Step 1: shows each entry's model, placed, at height scale 0x2000, for 0x20
frames. Step 2: places each model, turned to a random y angle, with Btl_StartBurst's hit on the
record's target at 16 frames left, until its frames run out, then drops it; the record ends
when no entry is left, and takes one from btlEffectsLeft
================
*/
void func_8017D180( btlCtx_t *ctx, btlEffect_t *rec )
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
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vy = 0x2000;
                entry->move.left = 0x20;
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
                if ( entry->move.left == 0x10 ) {
                    Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10,
                                   2, 7, 0x6D, 0x5A );
                }
                if ( entry->move.left > 0 ) {
                    entry->move.left--;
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
