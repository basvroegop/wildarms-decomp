// 1C.c -- BIN\CDGD.BIN entry 16, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdgd16/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd05's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017D420, step 1 grows it to 0xC00, steps 2-4 play
the animations of the table one after the other (at step 2 the camera and effect cues, by
D_8017D470), step 5 fades to white once no effect is left, step 6 waits for the fade and
returns 1. Each frame plays the sound of the loaded animation's D_8017D440 row on its cue frames
================
*/
s32 func_8017C01C( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    s32               done;
    s32               anim;
    s32               k;
    s32               i;

    D_8017D470 = unit->cmd->action >= 21;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( 1, 0xB, ctx );
        obj->view.trans.vx = 0;
        obj->view.trans.vy = -0x78;
        obj->view.trans.vz = -0xFA;
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, D_8017D420[D_8017D470][0], 4 );
        if ( D_8017D470 ) {
            func_8017C430( ctx, obj );
        } else {
            func_8017C578( ctx, obj );
        }
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x100;
        obj->view.scale.vy += 0x100;
        obj->view.scale.vz += 0x100;
        if ( obj->view.scale.vx >= 0xC00 ) {
            unit->step++;
            if ( D_8017D470 ) {
                func_8017C478( ctx, obj );
            } else {
                func_8017C5F4( ctx, obj );
            }
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        break;
    case 2:
        if ( !D_8017D470 ) {
            if ( obj->anim.frame == 20 ) {
                func_8017C4F8( ctx, obj );
            } else if ( obj->anim.frame == 30 ) {
                func_8017C758( ctx, &obj->view.trans );
            } else if ( obj->anim.frame == 35 ) {
                func_8017C534( ctx, obj );
            }
        } else {
            if ( obj->anim.frame == 20 ) {
                func_8017C68C( ctx, obj );
                func_8017CF28( ctx );
            } else if ( obj->anim.frame == 60 ) {
                func_8017CAEC( ctx, &obj->view.trans );
            } else if ( obj->anim.frame == 62 ) {
                func_8017C6F8( ctx, obj );
            }
        }
    case 3:
    case 4:
        if ( obj->anim.flags & 0x1 ) {
            anim = D_8017D420[D_8017D470][unit->step - 1];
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
        if ( k >= 0 && D_8017D440[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( D_8017D440[k][i] < 0 ) {
                    break;
                }
                if ( obj->anim.frame == D_8017D440[k][i] ) {
                    Snd_Play( D_8017D440[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/*
================
func_8017C430

Sets up the camera moves
================
*/
void func_8017C430( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x54A00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x16800;
    ctx->cam.moves[CAM_EYE].pos.vz = -0xEC00;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0xA800;
    ctx->cam.moves[CAM_AT].to.vz = -0x3A00;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C478

Sets up the camera moves
================
*/
void func_8017C478( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x24C00;
    ctx->cam.moves[CAM_EYE].to.vy = -0xC200;
    ctx->cam.moves[CAM_EYE].to.vz = -0x14000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].to.vy = ( obj->view.trans.vy - 0x40 ) << 8;
    ctx->cam.moves[CAM_AT].to.vz = obj->view.trans.vz << 8;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C4F8

Sets up the camera moves
================
*/
void func_8017C4F8( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x2400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x20000;
    ctx->cam.moves[CAM_EYE].to.vz = 0x12000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C534

Sets up the camera moves
================
*/
void func_8017C534( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x3A400;
    ctx->cam.moves[CAM_EYE].to.vy = -0xF200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x1B000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C578

Sets up the camera moves
================
*/
void func_8017C578( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x12800;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x4B400;
    ctx->cam.moves[CAM_EYE].to.vx = 0;
    ctx->cam.moves[CAM_EYE].to.vy = -0x42800;
    ctx->cam.moves[CAM_EYE].to.vz = 0x4B400;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = obj->view.trans.vy << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C5F4

Sets up the camera moves
================
*/
void func_8017C5F4( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x22A00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x1F400;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x1C00;
    ctx->cam.moves[CAM_EYE].to.vx = -0x25A00;
    ctx->cam.moves[CAM_EYE].to.vy = -0x19000;
    ctx->cam.moves[CAM_EYE].to.vz = -0xEC00;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = ( obj->view.trans.vy + 0x10 ) << 8;
    ctx->cam.moves[CAM_AT].pos.vz = ( obj->view.trans.vz + 0x1A ) << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
func_8017C68C

Sets up the camera moves
================
*/
void func_8017C68C( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x23A00;
    ctx->cam.moves[CAM_EYE].to.vy = -0x7800;
    ctx->cam.moves[CAM_EYE].to.vz = -0x35C00;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0x4000;
    ctx->cam.moves[CAM_AT].to.vy = -0xC800;
    ctx->cam.moves[CAM_AT].to.vz = -0xD000;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C6F8

Sets up the camera moves
================
*/
void func_8017C6F8( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0xA00;
    ctx->cam.moves[CAM_EYE].to.vy = -0x75800;
    ctx->cam.moves[CAM_EYE].to.vz = -0x1EC00;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = 0xBC00;
    ctx->cam.moves[CAM_AT].to.vz = 0x4000;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
func_8017C758

Starts effect 0x5FA: 16 entries of kind 0x20 at pos moved by (0, -0xFA00, -0xDC00)
================
*/
s32 func_8017C758( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 0x20;
        entries[i].unk_1 = 0;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy - 0xFA00;
        entries[i].move.from.vz = pos->vz - 0xDC00;
    }
    for ( i = 0; i < 1; i++ ) {
        id = Btl_StartUpperEffect( ctx, 0x5FA, 16, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
        }
    }
    return 0;
}

/*
================
func_8017C838

Effect handler. Step 1: waits out the record's timer, then shows each entry's obj (kind
unk_1, 0) spread around the first entry's place (Btl_ScatterEntry, by i & 3), after a delay of
i * 2 + 1 frames, moving over 16 frames (8 for every fourth). Step 2: counts each delay down
and shows the obj (1) when it runs out, then steps its move until the obj is done and drops
it; the record ends when no entry is left, and takes one from btlEffectsLeft, running
func_8017CF28 when none is left (cdgd05's func_8017CFEC otherwise)
================
*/
void func_8017C838( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    VECTOR                  pos;
    s32                     i;
    s32                     far;
    s32                     live;

    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        pos = rec->entries[0].move.from;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                far = i & 3;
                if ( !Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_StartEntryAnim( entry, obj, entry->unk_1, 0 );
                    Btl_ScatterEntry( entry, pos, far, 1 );
                    entry->move.ease = i * 2 + 1;
                    entry->move.left = entry->move.frames = far ? 16 : 8;
                    Btl_PlaceView( &entry->move, &obj->view );
                }
            }
        }
    } else {
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( entry->move.ease != 0 ) {
                    if ( --entry->move.ease == 0 ) {
                        Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                    }
                    live++;
                } else {
                    Btl_StepMove( &entry->move );
                    Btl_PlaceView( &entry->move, &obj->view );
                    if ( obj->flags ) {
                        if ( !obj->anim.shown ) {
                            entry->flags &= ~0x1;
                            obj->flags = 0;
                        } else {
                            live++;
                        }
                    }
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            if ( --btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                func_8017CF28( ctx );
            }
        }
    }
}

/*
================
func_8017CAEC

Starts effect 0x5FB: 1 entry
================
*/
s32 func_8017CAEC( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = 0;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz - 0x13600;
    }
    id = Btl_StartUpperEffect( ctx, 0x5FB, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 8;
    }
    return 0;
}

/*
================
func_8017CB94

Effect handler: shows the model of each entry in use at scale 0 and the record's colour; then
grows the models, each after its delay unk_4.unk_0, lowering all but the first, and fades
their colours by the record's step unk_6: up to 0x80 (step 2), then, with the step negated,
down to 0 (step 3), when the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CB94( btlCtx_t *ctx, btlEffect_t *rec )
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
                model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = rec->timer;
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
                        if ( model->unk_6C[0] >= 0x80 ) {
                            model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0x80;
                        } else {
                            live++;
                        }
                    } else if ( rec->step == 3 ) {
                        if ( model->unk_6C[0] == 0 ) {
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
func_8017CF28

Starts effect 0x626 8 times: 16 entries each, of kinds 0x17 and 0x18 by turns, at random places
ahead, each moving 0x20000 in z over 0x30..0x4F frames
================
*/
s32 func_8017CF28( btlCtx_t *ctx )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;

    for ( j = 0; j < 8; j++ ) {
        for ( i = 0; i < 16; i++ ) {
            entries[i].flags = 4;
            entries[i].unk_1 = ( i & 1 ) + 0x17;
            entries[i].move.from.vx = ( ( rand() & 0x3FF ) - 0x1FF ) << 8;
            entries[i].move.from.vy = -( ( rand() & 0xFF ) + 0x100 ) << 8;
            entries[i].move.from.vz = -( ( rand() & 0xFF ) + 0x200 ) << 8;
            entries[i].move.to.vy = 0;
            entries[i].move.to.vx = entries[i].move.from.vx;
            entries[i].move.to.vz = entries[i].move.from.vz + 0x20000;
            entries[i].move.frames = entries[i].move.left = ( rand() & 0x1F ) + 0x30;
            entries[i].move.ease = j * 16 + i;
        }
        Btl_StartUpperEffect( ctx, 0x626, 16, entries );
    }
    return 0;
}

/*
================
func_8017D044

Effect handler. Step 1: the record moves on; each entry with a model turns it on (Btl_SetModel,
flags 0x1 and 0x8) at its place at size 0x4000 (0x6000 with D_8017D470), turned at random (the
same angle about all three axes), grey 4; an entry with an object places it at scale 0. Step 2:
an entry counts down its delay unk_4.unk_8, and an object shows (kind unk_1, 1) when it runs
out; then each entry steps its move: a model turns by 0x80 a frame and brightens by 4 up to
0x80, an object grows by 0x200 a frame up to 0x1000; either goes when its frames run out. When
nothing is left the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017D044( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps 0x50 below model and obj (make eucheck: mixed; the rest of the US gap is
    // 2.7.2's own): one view, the type of model->unk_4. R36: declared, unused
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
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->unk_2, entry->unk_1 );
                    model->flags |= 0x1;
                    move = &entry->move;
                    Btl_PlaceView( move, &model->view );
                    model->view.scale.vx = model->view.scale.vy = model->view.scale.vz =
                        D_8017D470 ? 0x6000 : 0x4000;
                    model->view.rot.vx = model->view.rot.vy = model->view.rot.vz =
                        rand() & 0xFFF;
                    model->flags |= 0x8;
                    model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 4;
                } else {
                    move = &entry->move;
                    Btl_PlaceView( move, &obj->view );
                    obj->anim.scale.vx = obj->anim.scale.vy = 0;
                }
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( entry->move.ease != 0 ) {
                    if ( --entry->move.ease == 0 && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                        Btl_StartEntryAnim( entry, obj, entry->unk_1, 1 );
                    }
                    live++;
                } else {
                    if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                        move = &entry->move;
                        Btl_StepMove( move );
                        Btl_PlaceView( move, &model->view );
                        model->view.rot.vx += 0x80;
                        model->view.rot.vy += 0x80;
                        model->view.rot.vz += 0x80;
                        if ( move->left != 0 ) {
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
                        }
                    } else {
                        move = &entry->move;
                        Btl_StepMove( move );
                        Btl_PlaceView( move, &obj->view );
                        if ( obj->anim.scale.vx < 0x1000 ) {
                            obj->anim.scale.vx += 0x200;
                            obj->anim.scale.vy += 0x200;
                        }
                        if ( move->left != 0 ) {
                            live++;
                        } else {
                            entry->flags &= ~0x1;
                            obj->flags = 0;
                        }
                    }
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
