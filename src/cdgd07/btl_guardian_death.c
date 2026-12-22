// btl_guardian_death.c -- the attack of Ge Ramtos, the Guardian of the Death Rune (guardianNames,
// runeNames) (BIN\CDGD.BIN entry 7, loaded at 0x8017C000 while it is summoned): its command, the
// camera and the effects. All names are invented (R7): the Guardian and its rune come from main's
// tables, the other names say what the code does. Map and evidence: reports/overlays.md, section 5.
// Text at offset 0x1C of the overlay, formerly 1C.c; the file name is invented (R7).

#include "common.h"
#include "cdgd07/btl_guardian_death.h"

#include <rand.h>

/* ===== The command ===== */

/*
================
Btl_RunGeRamtosCmd

The command of Ge Ramtos, the Guardian of the Death Rune (guardianCmds[7]): main's
Btl_RunGuardianCmd runs it on each new frame of the Guardian's animation, until it returns 1. Its
attack: a circle of ten sprites around it; as the High Guardian a portal over the enemies, with
bursts around it. Step 0 loads the Guardian (model 0xB) at scale 0 and plays its first animation of
guardianAnims, step 1 grows it to 0xC00, step 2 on the cue frame (by plainGuardian) fades the field
to black, turns the light up, places it above the model and starts the effects, steps 2-4 play the
animations of the table one after the other, step 5 fades to white 60 frames after the cue once no
effect is left, step 6 waits for the fade and returns 1. Each frame plays the sound of the animation
it is in on its cue frames (guardianSounds)
================
*/
s32 Btl_RunGeRamtosCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;
    btlUnit_t  *target;
    s32        done;
    s32        anim;
    s32        k;
    s32        i;

    plainGuardian = unit->cmd->action < RUNE_COUNT;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( OBJF_LIVE, 0xB, ctx );
        obj->view.trans.vx = 0;
        obj->view.trans.vy = -0x96;
        obj->view.trans.vz = -0xFA;
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, guardianAnims[plainGuardian][0], 4 );
        if ( !plainGuardian ) {
            Btl_CamEnterHigh( ctx, obj );
        } else {
            Btl_CamEnter( ctx, obj );
        }
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x100;
        obj->view.scale.vy += 0x100;
        obj->view.scale.vz += 0x100;
        if ( obj->view.scale.vx >= 0xC00 ) {
            unit->step++;
            if ( !plainGuardian ) {
                Btl_CamGrownHigh( ctx, obj );
            } else {
                Btl_CamGrown( ctx, obj );
            }
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        break;
    case 2:
        if ( !plainGuardian ) {
            if ( obj->anim.frame == 35 ) {
                Btl_SetFieldColor( ctx, 0, 0, 0, 0x20, 0 );
                Btl_SetLightColor( ctx, 0x7000, 0x7000, 0x7000, 0, 0, LIGHTF_COLOR );
                Btl_SetLightColor( ctx, 0, 0, 0, 0, 0, LIGHTF_BACK );
                ctx->light.move.pos.vx = obj->view.trans.vx << 8;
                ctx->light.move.pos.vy = ( obj->view.trans.vy + 0x1F4 ) << 8;
                ctx->light.move.pos.vz = ( obj->view.trans.vz + 0x50 ) << 8;
                cueFrames = 0;
                Btl_CamAttackHigh( ctx, obj );
                group = &ctx->groups.group[ctx->groups.ids[0]];
                target = &group->unit[group->ids[0]];
                Btl_SpawnPortal( ctx, unit, target );
                Btl_SpawnBarrage( ctx, unit, target );
            }
        } else if ( obj->anim.frame == 15 ) {
            Btl_SetFieldColor( ctx, 0, 0, 0, 0x20, 0 );
            Btl_SetLightColor( ctx, 0x7000, 0x7000, 0x7000, 0, 0, LIGHTF_COLOR );
            Btl_SetLightColor( ctx, 0, 0, 0, 0, 0, LIGHTF_BACK );
            ctx->light.move.pos.vx = obj->view.trans.vx << 8;
            ctx->light.move.pos.vy = ( obj->view.trans.vy + 0x1F4 ) << 8;
            ctx->light.move.pos.vz = ( obj->view.trans.vz + 0x50 ) << 8;
            cueFrames = 0;
            Btl_SpawnSpriteCircle( ctx, &obj->view.trans );
        }
    case 3:
    case 4:
        if ( obj->anim.flags & 0x1 ) {
            anim = guardianAnims[plainGuardian][unit->step - 1];
            if ( anim >= 0 ) {
                Btl_PlayAnim( ctx, 0xB, anim, 4 );
                unit->step++;
            } else {
                unit->step = 5;
            }
        }
        break;
    case 5:
        if ( ++cueFrames >= 60 && btlEffectsLeft <= 0 ) {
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
Btl_CamEnterHigh

The camera as the Guardian comes in (step 0), for the High Guardian: the eye stands still and the
target stays where it is put
================
*/
void Btl_CamEnterHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0x38C00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0xB000;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x1F000;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = 0;
    ctx->cam.moves[CAM_AT].pos.vy = -0x7A00;
    ctx->cam.moves[CAM_AT].pos.vz = 0x3000;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamGrownHigh

The camera once the Guardian has its full size (the end of step 1), for the High Guardian: the eye
and the target move on in 16 frames
================
*/
void Btl_CamGrownHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x21400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x8000;
    ctx->cam.moves[CAM_EYE].to.vz = -0x4000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0xAA00;
    ctx->cam.moves[CAM_AT].to.vz = -0xB000;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamAttackHigh

The camera as the attack starts, for the High Guardian: the eye and the target move on in 16 frames
================
*/
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0;
    ctx->cam.moves[CAM_EYE].to.vy = -0x55800;
    ctx->cam.moves[CAM_EYE].to.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0xAA00;
    ctx->cam.moves[CAM_AT].to.vz = 0x4000;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamEnter

The camera as the Guardian comes in (step 0): the eye stands still and the target stays where it is
put
================
*/
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0x38C00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0xB000;
    ctx->cam.moves[CAM_EYE].pos.vz = 0x1F000;
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = 0;
    ctx->cam.moves[CAM_AT].pos.vy = -0x7A00;
    ctx->cam.moves[CAM_AT].pos.vz = 0x3000;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamGrown

The camera once the Guardian has its full size (the end of step 1): the eye and the target move on
in 16 frames
================
*/
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0;
    ctx->cam.moves[CAM_EYE].to.vy = -0x26A00;
    ctx->cam.moves[CAM_EYE].to.vz = 0x36000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0xAA00;
    ctx->cam.moves[CAM_AT].to.vz = -0xF000;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/* ===== The barrage ===== */

/*
================
Btl_SpawnBarrage

Starts FXKIND_BARRAGE around target's place (x cleared, 40 units up): within 16 units at first, for
60 frames
================
*/
s32 Btl_SpawnBarrage( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 0;
        entries[i].gfxId = 0;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vx = 0;
        entries[i].move.from.vy = -0x2800;
        entries[i].move.left = 0x10;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_BARRAGE, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x3C;
    }
    return 0;
}

/*
================
Btl_EffectBarrage

The handler of FXKIND_BARRAGE: the attack goes on for as long as its timer runs, at random places
that lie further apart each time. While the record's timer runs, on every other frame starts
Btl_SpawnBurst at a random place around the first entry's start (x and z within its spread
move.left, which then grows by 0x20); then the record ends and takes one from btlEffectsLeft
================
*/
void Btl_EffectBarrage( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; cdef08 Btl_FxBreak uses it at sp+0x10
    btlEffectEntry_t entry;
    btlMove_t *move = &rec->entries[0].move;
    s32 d;

    if ( rec->timer != 0 ) {
        if ( !( rec->timer & 1 ) ) {
            move->pos.vx = move->from.vx + ( ( rand() % move->left - move->left / 2 ) << 8 );
            d = rand() % move->left - move->left / 2;
            move->pos.vy = move->from.vy;
            move->pos.vz = move->from.vz + ( d << 8 );
            Btl_SpawnBurst( ctx, &move->pos );
            move->left += 0x20;
        }
        rec->timer--;
    } else {
        rec->step = 0;
        btlEffectsLeft--;
    }
}

/*
================
Btl_SpawnBurst

Starts main's FXKIND_BURST once at pos: four sprites, the first 0x8A and the others 0x81
================
*/
s32 Btl_SpawnBurst( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        entries[i].flags = 0;
        entries[i].gfxId = ( i != 0 ) ? 0x81 : 0x8A;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz;
    }
    for ( i = 0; i < 1; i++ ) {
        id = Btl_StartUpperEffect( ctx, FXKIND_BURST, 4, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
            btlEffectArgs[id].flags = FXF_SCATTER_RISE;
        }
    }
    return 0;
}

/* ===== The portal ===== */

/*
================
Btl_SpawnPortal

Starts FXKIND_PORTAL at target's place (x cleared): one model (0x53) that stays open for 30 frames
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_SpawnPortal( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x53;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vy = i * -200;
        entries[i].move.from.vx = 0;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_PORTAL, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x1E;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = 0xCC;
        effect->entries[0].move.left = 0;
    }
}

/*
================
Btl_EffectPortal

The handler of FXKIND_PORTAL: a ring of models that opens, stays and closes, turning. Step 1: the
record moves on and each entry with a model turns it on (Btl_SetModel, MDLF_SHOWN and MDLF_CLUT,
CLUT row 3) at its place with no width or depth, at an angle i * 0x1000 / n and the first entry's
move.to.vz. Then every frame each entry turns by 0x40 and counts up its move.left; step 2 widens
each model by 0x100 a frame while its vz grows by 4 up to the first entry's move.ease, step 3 waits
out the record's timer, step 4 narrows them again and drops them once vz is down to 0. When no entry
is left in a step, the next one starts; after step 4 the record ends and takes one from
btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's Btl_EffectRiseRing)
s32 Btl_EffectPortal( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x80 below model and obj (make eucheck: source); the starters
    // of the family (cdef01, cdef05, cdef08, cdef09, cdef11, cdef12) use entries[2].
    // R36: declared, unused
    btlEffectEntry_t entries[2];
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32              i;
    s32              angle;
    s32              step;
    s32              live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                move = &entry->move;
                move->to.vy = angle;
                move->to.vz = rec->entries[0].move.to.vz;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = model->view.scale.vz = 0;
                model->flags |= MDLF_CLUT;
                model->clutRow = 3;
            }
        }
        break;
    case 2:
    case 3:
    case 4:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->to.vy += 0x40;
                if ( rec->step == 2 ) {
                    move->to.vz += 4;
                    if ( move->to.vz < rec->entries[0].move.ease ) {
                        live++;
                        model->view.scale.vx += 0x100;
                        model->view.scale.vz += 0x100;
                    }
                } else if ( rec->step == 3 ) {
                    if ( rec->timer != 0 ) {
                        live++;
                        rec->timer--;
                    }
                } else if ( rec->step == 4 ) {
                    move->to.vz -= 4;
                    if ( move->to.vz <= 0 ) {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    } else {
                        live++;
                        model->view.scale.vx -= 0x100;
                        model->view.scale.vz -= 0x100;
                    }
                }
                move->left++;
            }
        }
        if ( !live ) {
            if ( ++rec->step >= 5 ) {
                rec->step = 0;
                btlEffectsLeft--;
            }
        }
        break;
    }
}

/* ===== The circle of sprites ===== */

/*
================
Btl_SpawnSpriteCircle

Starts FXKIND_SPRITE_CIRCLE around pos (in whole units): ten sprites (0..9), each a tenth of a turn
on from the one before and three frames after it, 0x118 units out
================
*/
s32 Btl_SpawnSpriteCircle( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 i;

    for ( i = 0; i < 10; i++ ) {
        entries[i].flags = 0x20;
        entries[i].gfxId = i;
        entries[i].move.from.vx = pos->vx << 8;
        entries[i].move.from.vy = pos->vy << 8;
        entries[i].move.from.vz = pos->vz << 8;
        entries[i].move.frames = i * -0x199;
        entries[i].move.left = i * 3 + 1;
        entries[i].move.ease = 0x118;
    }
    Btl_StartUpperEffect( ctx, FXKIND_SPRITE_CIRCLE, 10, entries );
    return 0;
}

/*
================
Btl_EffectSpriteCircle

The handler of FXKIND_SPRITE_CIRCLE: ten sprites that appear in a circle one after the other and
play once. Step 1: the record moves on and each entry with an object shows it (animation gfxId,
shown 0) on a circle around its start move.from: angle move.frames, radius move.ease (in 1/256
units). Step 2: an entry counts down its delay move.left and then shows its object again (animation
gfxId, shown 1); once the delay is out it keeps its place on the circle until its object's model is
done (anim.shown 0), when it goes. When nothing is left the record ends and takes one from
btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's Btl_EffectRiseRing)
s32 Btl_EffectSpriteCircle( btlCtx_t *ctx, btlEffect_t *rec )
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
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 0 );
                move = &entry->move;
                move->pos.vx = move->from.vx
                                  + ( ( rcos( move->frames ) * move->ease / 4096 ) << 8 );
                move->pos.vy = move->from.vy
                                  + ( ( rsin( move->frames ) * move->ease / 4096 ) << 8 );
                move->pos.vz = move->from.vz;
                Btl_PlaceView( move, &obj->view );
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( move->left != 0 ) {
                    live++;
                    if ( --move->left == 0 ) {
                        Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                    }
                } else {
                    move->pos.vx = move->from.vx
                                      + ( ( rcos( move->frames ) * move->ease / 4096 ) << 8 );
                    move->pos.vy = move->from.vy
                                      + ( ( rsin( move->frames ) * move->ease / 4096 ) << 8 );
                    Btl_PlaceView( move, &obj->view );
                    if ( obj->anim.shown ) {
                        live++;
                    } else {
                        entry->flags &= ~0x1;
                        obj->flags = 0;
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
