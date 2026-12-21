// 20.c -- BIN\CDGD.BIN entry 13, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd13/20.h"

#include <rand.h>

/*
================
func_8017C020

The guardian's command handler (a D_800C9C74 handler), as cdgd05's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017DE28, step 1 grows it to 0x1000, step 3 moves it
back until frame 41 and on frame 65 starts the effect of the kind (D_8017DE80), step 4 waits for
the effects, step 5 turns it and shrinks it away, and each animation of the table that ends
starts the next one (placing the model for it: 0 the far place, others the near one) once no
effect is left; step 6 fades to white, step 7 waits for the fade and returns 1. Each frame plays
the sound of the loaded animation's D_8017DE50 row on its cue frames
================
*/
s32 func_8017C020( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;
    btlUnit_t         *target;
    s32               done;
    s32               k;
    s32               i;

    D_8017DE80 = unit->cmd->action >= 21;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( 1, 0xB, ctx );
        obj->view.trans.vx = 0;
        obj->view.trans.vy = -0x8C;
        obj->view.trans.vz = -0x172;
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, D_8017DE28[D_8017DE80][0], 4 );
        func_8017C538( ctx, obj );
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x100;
        obj->view.scale.vy += 0x100;
        obj->view.scale.vz += 0x100;
        if ( obj->view.scale.vx >= 0x1000 ) {
            unit->step++;
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        break;
    case 2:
    case 3:
        if ( unit->step == 3 ) {
            if ( obj->anim.frame < 41 ) {
                obj->view.trans.vz += 3;
            } else if ( obj->anim.frame == 65 ) {
                Btl_SetAnimDone( ctx, 0xB, 1 );
                if ( !D_8017DE80 ) {
                    // BUG: target is never set; retail passes whatever $s3 holds
                    func_8017CD24( ctx, unit, target );
                    func_8017C68C( ctx, obj );
                } else {
                    group = &ctx->groups.group[ctx->groups.ids[0]];
                    func_8017D880( ctx, &group->unit[group->ids[0]], &obj->view.trans );
                    func_8017C628( ctx, obj );
                }
                unit->step++;
                break;
            }
        }
    case 4:
        if ( unit->step == 4 ) {
            if ( btlEffectsLeft > 0 ) {
                break;
            }
            btlEffectsLeft = 0;
            Btl_SetAnimDone( ctx, 0xB, 0 );
            func_8017C6F0( ctx, obj );
            unit->step++;
        }
    case 5:
        if ( unit->step == 5 ) {
            obj->view.rot.vx -= 0x100;
            obj->view.trans.vz -= 0x14;
            obj->view.trans.vy -= 0x14;
            if ( obj->view.scale.vx >= 0x80 ) {
                obj->view.scale.vx -= 0x80;
                obj->view.scale.vy -= 0x80;
                obj->view.scale.vz -= 0x80;
            }
        }
        if ( ( obj->anim.flags & 0x1 ) && btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            if ( D_8017DE28[D_8017DE80][unit->step - 1] >= 0 ) {
                Btl_PlayAnim( ctx, 0xB, D_8017DE28[D_8017DE80][unit->step - 1], 4 );
                if ( D_8017DE28[D_8017DE80][unit->step - 1] == 0 ) {
                    setVector( &obj->view.trans, 0, 0, -0x172 );
                } else {
                    setVector( &obj->view.trans, 0, -0x8C, -0xFA );
                }
                unit->step++;
            } else {
                unit->step = 6;
            }
        }
        break;
    case 6:
        if ( btlEffectsLeft <= 0 ) {
            btlEffectsLeft = 0;
            func_8002DC34( 0, 0, 0, 0xFF, 0xFF, 0xFF, 1, 4 );
            unit->step++;
            Snd_FadeOutXaTrack();
        }
        break;
    case 7:
        if ( !func_8002DCCC() ) {
            Btl_ReturnLightColor( ctx, 0, 6 );
            Btl_ReturnLight( ctx, 1 );
            done = 1;
        }
        break;
    }
    k = obj->anim.loaded;
    if ( k < 3 ) {
        if ( k >= 0 && D_8017DE50[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017DE50[k][i] < 0 ) {
                    break;
                }
                if ( obj->anim.frame == D_8017DE50[k][i] ) {
                    Snd_Play( D_8017DE50[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C538

Moves the camera eye over 32 frames, and puts the camera target at the unit
================
*/
void func_8017C538( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0;
    ctx->cam.moves[CAM_EYE].pos.vy = 0x4B000;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x4B000;
    ctx->cam.moves[CAM_EYE].to.vz = 0x4B000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = obj->view.trans.vy << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C5BC

Sets up the camera moves
================
*/
void func_8017C5BC( btlCtx_t *ctx, btlUnit_t *unit )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x3200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x32000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = unit->hp << 8;
    ctx->cam.moves[CAM_AT].pos.vy = unit->maxHp << 8;
    ctx->cam.moves[CAM_AT].pos.vz = unit->mp << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C628

Sets up the camera moves
================
*/
void func_8017C628( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x4B000;
    ctx->cam.moves[CAM_EYE].to.vz = 0x56000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x8C00;
    ctx->cam.moves[CAM_AT].to.vz = 0;
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C68C

Sets up the camera moves
================
*/
void func_8017C68C( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x1F400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x4B000;
    ctx->cam.moves[CAM_EYE].to.vz = 0x56000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x8C00;
    ctx->cam.moves[CAM_AT].to.vz = 0;
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C6F0

Sets up the camera moves
================
*/
void func_8017C6F0( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x56C00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0xA000;
    ctx->cam.moves[CAM_EYE].pos.vz = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x8C00;
    ctx->cam.moves[CAM_AT].to.vz = 0;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C72C

Starts effect 0x5EE: two entries from pos to unit's place plus its offset (x cleared, z moved
by 0x3E800), the first of kind 0x7A, the second of kind 0x65
================
*/
s32 func_8017C72C( btlCtx_t *ctx, btlUnit_t *unit, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 i;

    for ( i = 0; i < 2; i++ ) {
        if ( i == 0 ) {
            entries[i].flags = 4;
            entries[i].unk_1 = 0x7A;
        } else {
            entries[i].flags = 2;
            entries[i].unk_1 = 0x65;
        }
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz;
        entries[i].move.to = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( unit ) );
        entries[i].move.to.vx = 0;
        entries[i].move.to.vz += 0x3E800;
    }
    Btl_StartUpperEffect( ctx, 0x5EE, 2, entries );
    return 0;
}

/*
================
func_8017C844

Command callback
================
*/
void func_8017C844( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    Btl_StartBurst( ctx, target, 0x11, 2, 7, 0x85, 0x85 );
    Btl_StartModelBurst( ctx, target, 6, 2, 0xA );
}

/*
================
func_8017C8B4

Effect handler. Step 1: the record moves on; each entry with a model turns it on (Btl_SetModel,
flags 0x1 and 0x4, unk_2 = 6) facing along its move (Btl_AngleTo; pitched by Btl_NegAngleTo less
a quarter) at scale 0x6000, 0x6000, 0, over 4 frames; an entry without one shows its object
(kind unk_1, 1) over 16. Step 2 counts the record's timer unk_6 up; each model steps its move but
stays at the place before the step and stretches to half the length of the step (from its
start's height, Btl_MoveLength); once its frames are out it shrinks by 0x400 a frame and goes at
0. Each object steps and shows Btl_StartPlainEffect's kind 0, 0x7A at its place every fourth frame until
its frames run out. When nothing is left the record ends, takes one from btlEffectsLeft and is freed
================
*/
void func_8017C8B4( btlCtx_t *ctx, btlEffect_t *rec )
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
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->unk_2, entry->unk_1 );
                    model->flags |= 0x1;
                    model->flags |= 0x4;
                    model->unk_2 = 6;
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
                    model->view.scale.vx = model->view.scale.vy = 0x6000;
                    model->view.scale.vz = 0;
                    entry->move.frames = 4;
                    entry->move.left = 4;
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                    entry->move.frames = 16;
                    entry->move.left = 16;
                    Btl_PlaceView( move, &obj->view );
                }
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        rec->timer++;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            move = &entry->move;
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    prev = move->pos;
                    Btl_StepMove( move );
                    next = move->pos;
                    move->pos = prev;
                    Btl_PlaceView( move, &model->view );
                    prev = move->to;
                    move->to = next;
                    dy = move->from.vy - move->pos.vy;
                    dxz = Btl_MoveLength( move );
                    move->to = prev;
                    model->view.scale.vz = ( SquareRoot0( dy * dy + dxz * dxz ) << 12 ) / 200;
                    if ( move->left == 0 ) {
                        model->view.scale.vx -= 0x400;
                        model->view.scale.vy -= 0x400;
                    }
                    if ( model->view.scale.vx <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                    }
                } else {
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &obj->view );
                    if ( ( move->left & 3 ) == 1 ) {
                        Btl_StartPlainEffect( ctx, 0, 0x7A, move->pos, 0x7D00 );
                    }
                    if ( move->left > 0 ) {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
        }
        break;
    }
}

/*
================
func_8017CD24

Starts effect 0x5EF twice from unit to target: 10 entries of kind 2 at random places ahead, each
moving 0x60000 in z over 0x20..0x2F frames
================
*/
s32 func_8017CD24( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 2; j++ ) {
        for ( i = 0; i < 10; i++ ) {
            entries[i].flags = 2;
            entries[i].unk_1 = 2;
            entries[i].move.from.vx = ( ( rand() & 0x3FF ) - 0x1FF ) << 8;
            entries[i].move.from.vy = -( ( rand() & 0x1FF ) + 0x200 ) << 8;
            entries[i].move.from.vz = -( ( rand() & 0x1FF ) + 0x400 ) << 8;
            entries[i].move.to.vy = 0;
            entries[i].move.to.vx = entries[i].move.from.vx;
            entries[i].move.to.vz = entries[i].move.from.vz + 0x60000;
            entries[i].move.frames = entries[i].move.left = ( rand() & 0xF ) + 0x20;
            entries[i].move.ease = j * 16 + i;
        }
        id = Btl_StartUpperEffect( ctx, 0x5EF, 10, entries );
        if ( id >= 0 ) {
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
func_8017CE84

Starts effect 0x65 1 time(s), four frames apart: 8 entries of kind 0x6A at pos
================
*/
s32 func_8017CE84( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 0;
        entries[i].unk_1 = 0x6A;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz;
    }
    for ( i = 0; i < 1; i++ ) {
        id = Btl_StartUpperEffect( ctx, 0x65, 8, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
            btlEffectArgs[id].flags = 0x10;
        }
    }
    return 0;
}

/*
================
func_8017CF70

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(Btl_SetModel, flags 0x1 and 0x8) at its place, turned at random (the same angle about all
three axes), grey 4; the colour D_8017DE84 starts at 0x1000. Step 2: each entry counts down its
delay unk_4.unk_8, then steps its move, turns by 0x80 a frame and brightens by 4 up to 0x80,
showing Btl_StartPlainEffect's kind 0, 0x50 at its place every fourth frame; once its frames run out
the model goes and the entry starts func_8017CE84 and func_8017D34C (delay 5) there. Each frame
of step 2 raises the colour by 0x80 up to 0x4000 and sets it (Btl_SetLightColor); when nothing is
left the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017CF70( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->unk_4. R36: declared, unused
    view_t           view;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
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
                move = &entry->move;
                Btl_PlaceView( move, &model->view );
                model->view.rot.vx = model->view.rot.vy = model->view.rot.vz =
                    rand() & 0xFFF;
                model->flags |= 0x8;
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 4;
            }
        }
        D_8017DE84.vx = D_8017DE84.vy = D_8017DE84.vz = 0x1000;
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( entry->move.ease != 0 ) {
                    entry->move.ease--;
                    live++;
                } else if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    move = &entry->move;
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &model->view );
                    model->view.rot.vx += 0x80;
                    model->view.rot.vy += 0x80;
                    model->view.rot.vz += 0x80;
                    if ( entry->move.left != 0 ) {
                        if ( !( entry->move.left & 3 ) ) {
                            Btl_StartPlainEffect( ctx, 0, 0x50, entry->move.pos, 0x7D00 );
                        }
                        model->flags |= 0x8;
                        live++;
                        if ( model->unk_6C[0] ) {
                            model->unk_6C[0] += 4;
                        }
                        if ( model->unk_6C[1] ) {
                            model->unk_6C[1] += 4;
                        }
                        if ( model->unk_6C[2] ) {
                            model->unk_6C[2] += 4;
                        }
                        if ( model->unk_6C[0] >= 0x80 ) {
                            model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                        }
                    } else {
                        entry->flags &= ~0x1;
                        model->used = 0;
                        func_8017CE84( ctx, &entry->move.pos );
                        func_8017D34C( ctx, &entry->move.pos, 5 );
                    }
                }
            }
        }
        if ( D_8017DE84.vx < 0x4000 ) {
            D_8017DE84.vx += 0x80;
            D_8017DE84.vy += 0x80;
            D_8017DE84.vz += 0x80;
        }
        Btl_SetLightColor( ctx, D_8017DE84.vx, D_8017DE84.vy, D_8017DE84.vz, 0, 0, 2 );
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/*
================
func_8017D34C

Starts effect 0x5F0 D_8017DE80 + 1 times, five frames apart: 10 entries of kind 0x50 at pos
================
*/
void func_8017D34C( btlCtx_t *ctx, VECTOR *pos, s32 delay )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 10; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 0x50;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz;
        entries[i].move.left = delay;
    }
    for ( i = 0; i < D_8017DE80 + 1; i++ ) {
        id = Btl_StartUpperEffect( ctx, 0x5F0, 10, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 5;
        }
    }
}

/*
================
func_8017D444

Effect handler: waits out the record's timer, then shows the model of each entry in use at
six times scale (in colour slot unk_4.unk_4 unless it is negative) and a random turn, spread
around the first entry's place (Btl_ScatterEntry), as a 20-frame move to twice its end point.
After that it spins the models a little faster each frame and shrinks them to nothing over 20
frames; the record ends when no model is left, and takes one from btlEffectsLeft (as cdgd01's
func_8017CFA4)
================
*/
void func_8017D444( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    VECTOR                  pos;
    s32                     i;
    s32                     live;
    s32                     scale;
    s32                     frames;

    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        pos = rec->entries[0].move.pos;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->unk_2, entry->unk_1 );
                model->flags |= 0x1;
                if ( entry->move.left >= 0 ) {
                    model->flags |= 0x4;
                    model->unk_2 = entry->move.left;
                }
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0x6000;
                model->view.rot.vx = model->view.rot.vy = model->view.rot.vz =
                    rand() & 0xFFF;
                Btl_ScatterEntry( entry, pos, i, 1 );
                entry->move.frames = 20;
                entry->move.left = 20;
                entry->move.to.vx *= 2;
                entry->move.to.vy *= 2;
                entry->move.to.vz *= 2;
                Btl_PlaceView( &entry->move, &model->view );
            }
        }
        rec->timer = 20;
    } else {
        live = 0;
        entry = rec->entries;
        scale = 6;
        frames = 20;
        if ( rec->timer != 0 ) {
            rec->timer--;
        }
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->view.rot.vx += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
                model->view.rot.vy += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
                model->view.rot.vz += ( rand() % 4 + 4 ) * 8 + rec->timer * 6;
                model->view.scale.vx -= ( scale << 12 ) / frames;
                model->view.scale.vy -= ( scale << 12 ) / frames;
                model->view.scale.vz -= ( scale << 12 ) / frames;
                Btl_StepMove( &entry->move );
                Btl_PlaceView( &entry->move, &model->view );
                if ( model->used ) {
                    if ( rec->timer <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                    }
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
    }
}

/*
================
func_8017D880

Starts effect 0x623 four times on target, four frames apart: 16 entries of kind 0x53 at pos,
raised by 0x96 and moved 0x8C forward; the records' btlEffectArgs word unk_C is 4
================
*/
s32 func_8017D880( btlCtx_t *ctx, btlUnit_t *target, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 4;
        entries[i].unk_1 = 0x53;
        entries[i].move.from.vx = pos->vx << 8;
        entries[i].move.from.vy = ( pos->vy - 0x96 ) << 8;
        entries[i].move.from.vz = ( pos->vz + 0x8C ) << 8;
    }
    for ( i = 0; i < 4; i++ ) {
        id = Btl_StartUpperEffect( ctx, 0x623, 16, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
            btlEffectArgs[id].arg = 4;
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
func_8017D9A0

Effect handler. Step 1, after the record's delay: the record moves on; an entry with a model
turns it on (Btl_SetModel, flag 0x1) and places it, one with an object shows it (kind unk_1, 1)
at the record's btlEffectArgs size unk_C and moves it from its place to a random point up to 7
units off on each axis, times the entry's number, in 12..43 frames (as cdef06's
func_8017CF60). Step 2: the models go when the record's timer runs out; each object moves and
shrinks with its frames left and goes once its move ends; the record ends when nothing is
left, and once btlEffectsLeft runs out it starts func_8017C72C from the first entry's start
================
*/
void func_8017D9A0( btlCtx_t *ctx, btlEffect_t *rec )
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
            if ( --btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                func_8017C72C( ctx, btlEffectArgs[rec - btlEffects].target,
                               &rec->entries[0].move.pos );
            }
        }
    }
}
