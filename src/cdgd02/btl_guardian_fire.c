// btl_guardian_fire.c -- the attack of Moa Gault, the Guardian of the Fire Rune (guardianNames,
// runeNames) (BIN\CDGD.BIN entry 2, loaded at 0x8017C000 while it is summoned): its command, the
// camera and the effects. All names are invented (R7): the Guardian and its rune come from main's
// tables, the other names say what the code does. Map and evidence: reports/overlays.md, section 5.
// Text at offset 0x1C of the overlay, formerly 1C.c; the file name is invented (R7).

#include "common.h"
#include "cdgd02/btl_guardian_fire.h"

#include <rand.h>

/* ===== The command ===== */

/*
================
Btl_RunMoaGaultCmd

The command of Moa Gault, the Guardian of the Fire Rune (guardianCmds[2]): main's Btl_RunGuardianCmd
runs it on each new frame of the Guardian's animation, until it returns 1. Its attack: three volleys
of sprites at the first enemy; as the High Guardian it rises, dives and shoots all the way, up to a
whirl at the enemy. Step 0 loads the Guardian (model 0xB) at scale 0 at its place (by highGuardian)
and plays its first animation of guardianAnims, step 1 grows it to 0x1000 while it rises, step 2
runs the cues (the High Guardian rises, drops and bobs on a sine while it starts its effects), steps
2-4 play the animations of the table one after the other, step 5 fades to white once no effect is
left, step 6 waits for the fade and returns 1. Each frame plays the sound of the animation it is in
on its cue frames (guardianSounds)
================
*/
s32 Btl_RunMoaGaultCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    VECTOR     pos;
    btlGroup_t *group;
    s32        done;
    s32        anim;
    s32        k;
    s32        i;

    highGuardian = unit->cmd->action >= RUNE_COUNT;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( OBJF_LIVE, 0xB, ctx );
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, guardianAnims[highGuardian][0], 4 );
        if ( !highGuardian ) {
            Btl_CamEnter( ctx, obj, highGuardian );
            setVector( &obj->view.trans, 0, -0x64, -0xFA );
        } else {
            Btl_CamEnterHigh( ctx, obj, highGuardian );
            setVector( &obj->view.trans, 0, -0x64, -0x177 );
        }
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.trans.vy -= 10;
        obj->view.scale.vx += 0x100;
        obj->view.scale.vy += 0x100;
        obj->view.scale.vz += 0x100;
        if ( obj->view.scale.vx >= 0x1000 ) {
            unit->step++;
            if ( !highGuardian ) {
                Btl_CamGrown( ctx, obj );
            } else {
                Btl_CamGrownHigh( ctx, obj );
            }
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        break;
    case 2:
        if ( !highGuardian ) {
            if ( obj->anim.frame == 18 ) {
                Btl_CamAttack( ctx, obj );
            } else if ( obj->anim.frame == 21 || obj->anim.frame == 33 ||
                        obj->anim.frame == 45 ) {
                group = &ctx->groups.group[ctx->groups.ids[0]];
                Btl_SpawnShots( ctx, unit, &group->unit[group->ids[0]], &obj->view.trans );
            }
        } else {
            if ( obj->anim.frame < 26 ) {
                obj->view.trans.vy -= 0x30;
            } else if ( obj->anim.frame < 35 ) {
                obj->view.trans.vy += 0x60;
            } else if ( obj->anim.frame >= 35 && obj->anim.frame < 43 ) {
                if ( obj->anim.frame == 35 ) {
                    bobBaseY = obj->view.trans.vy;
                }
                obj->view.trans.vz += 100;
                obj->view.trans.vy = bobBaseY +
                                      rsin( ( obj->anim.frame - 35 ) * 192 ) * 300 / 4096;
                group = &ctx->groups.group[ctx->groups.ids[0]];
                Btl_SpawnShots( ctx, unit, &group->unit[group->ids[0]], &obj->view.trans );
            } else if ( obj->anim.frame == 43 ) {
                Btl_CamHitHigh( ctx, obj );
                group = &ctx->groups.group[ctx->groups.ids[0]];
                pos = Btl_GetUnitMove( &group->unit[group->ids[0]] )->pos;
                Btl_SpawnWhirl( ctx, &pos );
            } else {
                obj->view.trans.vy -= 6;
            }
            if ( obj->anim.frame == 39 ) {
                Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            }
            Btl_CamFollow( ctx, obj );
        }
    case 3:
    case 4:
        if ( obj->anim.flags & 0x1 ) {
            anim = guardianAnims[highGuardian][unit->step - 1];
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
            Gfx_SetFade( 0, 0, 0, 0xFF, 0xFF, 0xFF, 1, 4 );
            unit->step++;
            Snd_FadeOutXaTrack();
        }
        break;
    case 6:
        if ( !Gfx_IsFading() ) {
            Btl_ReturnLightColor( ctx, 0, LIGHTF_COLOR | LIGHTF_BACK );
            Btl_ReturnLight( ctx, 1 );
            done = 1;
        }
        break;
    }
    k = obj->anim.loaded;
    if ( k < 3 ) {
        if ( k >= 0 && guardianSounds[k][0] >= 0 ) {
            for ( i = 1; i < 4; i++ ) {
                if ( guardianSounds[k][i] < 0 ) {
                    break;
                }
                if ( obj->anim.frame == guardianSounds[k][i] ) {
                    Snd_Play( guardianSounds[k][0] );
                    break;
                }
            }
        }
    }
    return done;
}

/* ===== The camera ===== */

/*
================
Btl_CamEnter

The camera as the Guardian comes in (step 0): the eye stands still and the target stays where it is
put
================
*/
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj, s32 arg2 )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x3B000;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x12C00;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x4A000;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = 0xA000;
    ctx->cam.moves[CAM_AT].pos.vy = -0xA800;
    ctx->cam.moves[CAM_AT].pos.vz = -0xFA00;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamEnterHigh

The camera as the Guardian comes in (step 0), for the High Guardian: the eye stands still and the
target stays where it is put
================
*/
void Btl_CamEnterHigh( btlCtx_t *ctx, btlObj_t *obj, s32 arg2 )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x3C000;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x3400;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x4A000;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = 0;
    ctx->cam.moves[CAM_AT].pos.vy = -0x15800;
    ctx->cam.moves[CAM_AT].pos.vz = -0x6A00;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamGrown

The camera once the Guardian has its full size (the end of step 1): the eye swings to its place in
16 frames and the target stays on the Guardian
================
*/
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x13400;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x8400;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x12700;
    ctx->cam.moves[CAM_EYE].to.vx = 0x22C00;
    ctx->cam.moves[CAM_EYE].to.vy = -0x8400;
    ctx->cam.moves[CAM_EYE].to.vz = 0x12700;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = ( obj->view.trans.vy - 0x30 ) << 8;
    ctx->cam.moves[CAM_AT].pos.vz = ( obj->view.trans.vz + 0xAA ) << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamGrownHigh

The camera once the Guardian has its full size (the end of step 1), for the High Guardian: the eye
swings to its place in 48 frames and the target stays on the Guardian
================
*/
void Btl_CamGrownHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x3F000;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x2C00;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x19000;
    ctx->cam.moves[CAM_EYE].to.vx = 0;
    ctx->cam.moves[CAM_EYE].to.vy = -0xC800;
    ctx->cam.moves[CAM_EYE].to.vz = -0x64000;
    ctx->cam.moves[CAM_EYE].frames = 48;
    ctx->cam.moves[CAM_EYE].left = 48;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = obj->view.trans.vy << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamAttack

The camera as the attack starts: the eye moves on in 96 frames and the target moves on in 64 frames
================
*/
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x73600;
    ctx->cam.moves[CAM_EYE].to.vy = -0x1B400;
    ctx->cam.moves[CAM_EYE].to.vz = -0x35900;
    ctx->cam.moves[CAM_EYE].frames = 96;
    ctx->cam.moves[CAM_EYE].left = 96;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0xB400;
    ctx->cam.moves[CAM_AT].to.vz = 0;
    ctx->cam.moves[CAM_AT].frames = 64;
    ctx->cam.moves[CAM_AT].left = 64;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamFollow

The camera on each frame of the dive (step 2): the target stays on the Guardian
================
*/
void Btl_CamFollow( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = obj->view.trans.vy << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamHitHigh

The camera as the attack hits, for the High Guardian: the eye stands still
================
*/
void Btl_CamHitHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0x46000;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x2A800;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x4E000;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
}

/* ===== Shots ===== */

/*
================
Btl_SpawnShots

Starts FXKIND_SHOTS twice around pos, for unit on target: ten sprites (every fourth 0x71, the others
0x68) at random points, each moving a random way forward in 13 to 16 frames; as the High Guardian
they start later (delays from 8 on, 12 the second time)
================
*/
s32 Btl_SpawnShots( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                    VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;
    s32 n;
    s32 id;

    for ( j = 0; j < 2; j++ ) {
        for ( i = 0; i < 10; i++ ) {
            entries[i].flags = 4;
            entries[i].gfxId = ( i & 3 ) ? 0x68 : 0x71;
            entries[i].move.from.vx = pos->vx + ( ( ( rand() & 0x1FF ) - 0xFF ) << 8 );
            entries[i].move.from.vy = pos->vy - ( ( ( rand() & 0x1FF ) - 0x3F ) << 8 );
            entries[i].move.from.vz = pos->vz - 0xC800;
            entries[i].move.to = Btl_GetUnitMove( target )->pos;
            entries[i].move.to.vy = 0;
            entries[i].move.to.vx = entries[i].move.from.vx;
            entries[i].move.to.vz += ( ( rand() & 0x1FF ) - 0x3F ) << 8;
            entries[i].move.frames = entries[i].move.left = 0x10 - ( rand() & 3 );
            n = 0;
            if ( highGuardian != 0 ) {
                n = i + ( j + 2 ) * 4;
            }
            entries[i].move.ease = n;
        }
        id = Btl_StartUpperEffect( ctx, FXKIND_SHOTS, 10, entries );
        if ( id >= 0 ) {
            btlEffectArgs[id].unit = unit;
            btlEffectArgs[id].target = target;
        }
    }
    return 0;
}

/*
================
Btl_EffectShots

The handler of FXKIND_SHOTS: sprites that fly at the target one after the other, growing, and break
into shards. Step 1: the record moves on and each entry with an object shows it (animation gfxId,
shown 1) at its place, at scale 0x800 (0 for a repeat, highGuardian); lightColor starts at 0x1000.
Step 2: each entry counts down its delay move.ease, then steps its move and grows by 0x200 a frame;
when its frames run out the object goes and starts Btl_SpawnShards (delay 5) at its place, and for a
repeat Btl_SpawnPuffs too. Each frame of step 2 raises lightColor by 0x80 up to 0x4000 and sets it
(Btl_SetLightColor); when nothing is left the record ends and takes one from btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's Btl_EffectRiseRing)
s32 Btl_EffectShots( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps 0x50 below model and obj (make eucheck: mixed; the rest of the US gap is
    // 2.7.2's own): one view, the type of obj->view. R36: declared, unused
    view_t           view;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32              i;
    s32              live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                move = &entry->move;
                Btl_PlaceView( move, &obj->view );
                obj->anim.scale.vx = obj->anim.scale.vy = highGuardian ? 0 : 0x800;
            }
        }
        lightColor.vx = lightColor.vy = lightColor.vz = 0x1000;
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( entry->move.ease != 0 ) {
                    entry->move.ease--;
                    live++;
                } else if ( !Btl_GetEntryObj( entry, &model, &obj ) ) {
                    move = &entry->move;
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &obj->view );
                    obj->anim.scale.vx += 0x200;
                    obj->anim.scale.vy += 0x200;
                    if ( entry->move.left != 0 ) {
                        live++;
                    } else {
                        entry->flags &= ~0x1;
                        obj->flags = 0;
                        Btl_SpawnShards( ctx, move->pos.vx, move->pos.vy, move->pos.vz, 5 );
                        if ( highGuardian ) {
                            Btl_SpawnPuffs( ctx, move->pos.vx, move->pos.vy, move->pos.vz,
                                            1, 4, 0x51, 0x50 );
                        }
                    }
                }
            }
        }
        if ( lightColor.vx < 0x4000 ) {
            lightColor.vx += 0x80;
            lightColor.vy += 0x80;
            lightColor.vz += 0x80;
        }
        Btl_SetLightColor( ctx, lightColor.vx, lightColor.vy, lightColor.vz, 0, 0, LIGHTF_COLOR );
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
        }
        break;
    }
}

/* ===== Shards ===== */

/*
================
Btl_SpawnShards

Starts FXKIND_SHARDS once, or twice for the High Guardian (five frames apart): 10 models (0x50) at
(x, y, z), which show after delay frames
================
*/
void Btl_SpawnShards( btlCtx_t *ctx, s32 x, s32 y, s32 z, s32 delay )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 10; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x50;
        entries[i].move.from.vx = x;
        entries[i].move.from.vy = y;
        entries[i].move.from.vz = z;
        entries[i].move.left = delay;
    }
    for ( i = 0; i < highGuardian + 1; i++ ) {
        id = Btl_StartUpperEffect( ctx, FXKIND_SHARDS, 10, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 5;
        }
    }
}

/*
================
Btl_EffectShards

The handler of FXKIND_SHARDS: models that fly apart from one point, spinning, and shrink to nothing.
Waits out the record's timer, then shows the model of each entry in use at full scale and a random
turn, spread around the first entry's place, as a 20-frame move. After that it spins the models a
little faster each frame and shrinks them to nothing over 20 frames; the record ends when no model
is left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectShards( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    VECTOR           pos;
    s32              i;
    s32              live;
    s32              scale;
    s32              frames;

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
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                if ( entry->move.left >= 0 ) {
                    model->flags |= MDLF_CLUT;
                    model->clutRow = entry->move.left;
                }
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0x6000;
                model->view.rot.vx = model->view.rot.vy = model->view.rot.vz =
                    rand() & 0xFFF;
                Btl_ScatterEntry( entry, pos, i, 1 );
                entry->move.frames = 20;
                entry->move.left = 20;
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

/* ===== Puffs ===== */

/*
================
Btl_SpawnPuffs

Starts FXKIND_PUFFS as often as times says, four frames apart: count sprites at (x, y, z), every
fourth kind0 and the others kind1
================
*/
s32 Btl_SpawnPuffs( btlCtx_t *ctx, s32 x, s32 y, s32 z, s32 times, s32 count, s32 kind0,
                    s32 kind1 )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < count; i++ ) {
        entries[i].flags = 0;
        if ( ( i & 3 ) == 0 ) {
            entries[i].gfxId = kind0;
        } else {
            entries[i].gfxId = kind1;
        }
        entries[i].move.from.vx = x;
        entries[i].move.from.vy = y;
        entries[i].move.from.vz = z;
    }
    for ( i = 0; i < times; i++ ) {
        id = Btl_StartUpperEffect( ctx, FXKIND_PUFFS, count, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
        }
    }
    return 0;
}

/*
================
Btl_EffectPuffs

The handler of FXKIND_PUFFS: sprites that appear around a point one after the other and play once.
Step 1: waits out the record's timer, then shows each entry's obj (animation gfxId, shown 0) spread
around the first entry's place (Btl_ScatterEntry, by i & 3), after a delay of i + 1 frames, moving
over 16 frames (8 for every fourth). Step 2: counts each delay down and shows the obj (1) when it
runs out, then steps its move until the obj is done and drops it; the record ends when no entry is
left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectPuffs( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    VECTOR           pos;
    s32              i;
    s32              far;
    s32              live;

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
                    Btl_StartEntryAnim( entry, obj, entry->gfxId, 0 );
                    Btl_ScatterEntry( entry, pos, far, 1 );
                    entry->move.ease = i + 1;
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
                        Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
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
            btlEffectsLeft--;
        }
    }
}

/* ===== Whirls ===== */

/*
================
Btl_SpawnWhirl

Starts FXKIND_WHIRL: four models (0x4A..0x4D) at pos on the ground, that turn one way and the other
================
*/
s32 Btl_SpawnWhirl( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = i + 0x4A;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = 0;
        entries[i].move.from.vz = pos->vz;
        entries[i].move.from.vy = 0;
        entries[i].move.left = 4 - i;
        if ( i & 1 ) {
            entries[i].move.ease = 0x10;
        } else {
            entries[i].move.ease = -0x10;
        }
        entries[i].move.frames = 0;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_WHIRL, 4, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 8;
    }
    return 0;
}

/*
================
Btl_EffectWhirl

The handler of FXKIND_WHIRL: models that turn, widen and light up, then fade. Step 1: the record
moves on and each entry with a model turns it on (Btl_SetModel, MDLF_SHOWN) at its place at scale 0,
red 8, and gives the entry the record's timer as its count. Steps 2 and 3: each model turns by
move.ease and grows (0x2AA wide, 0x200 high); its count moves by timer. In step 2 its lit colours
move by timer too, and a count reaching 0x80 holds them at 0x80; in step 3 the model shrinks in
height by 0x400 and rises by move.left * 0xC00, and a count reaching 0 drops it. When nothing is
left step 2 moves on to step 3 with timer negated, and step 3 ends the record and takes one from
btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's Btl_EffectRiseRing)
s32 Btl_EffectWhirl( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
    view_t           view;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32              i;
    s32              live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                move = &entry->move;
                model->flags |= MDLF_SHOWN;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0;
                model->flags |= MDLF_COLOR;
                model->color[0] = 8;
                model->color[1] = model->color[2] = 0;
                move->frames = rec->timer;
            }
        }
        break;
    case 2:
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                model->view.rot.vy += move->ease;
                model->view.scale.vx += 0x2AA;
                model->view.scale.vy += 0x200;
                model->view.scale.vz += 0x2AA;
                move->frames += rec->timer;
                if ( rec->step == 2 ) {
                    if ( model->color[0] ) {
                        model->color[0] += rec->timer;
                    }
                    if ( model->color[1] ) {
                        model->color[1] += rec->timer;
                    }
                    if ( model->color[2] ) {
                        model->color[2] += rec->timer;
                    }
                }
                model->flags |= MDLF_COLOR;
                if ( rec->step == 2 ) {
                    if ( move->frames >= 0x80 ) {
                        if ( model->color[0] ) {
                            model->color[0] = 0x80;
                        }
                        if ( model->color[1] ) {
                            model->color[1] = 0x80;
                        }
                        if ( model->color[2] ) {
                            model->color[2] = 0x80;
                        }
                    } else {
                        live++;
                    }
                } else if ( rec->step == 3 ) {
                    model->view.scale.vy -= 0x400;
                    move->pos.vy -= move->left * 0xC00;
                    Btl_PlaceView( move, &model->view );
                    if ( move->frames <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                        model->color[0] = model->color[1] = model->color[2] = 0;
                    } else {
                        live++;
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
