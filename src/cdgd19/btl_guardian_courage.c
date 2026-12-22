// btl_guardian_courage.c -- the attack of Justine, the Guardian of the Courage Rune (guardianNames,
// runeNames) (BIN\CDGD.BIN entry 19, loaded at 0x8017C000 while it is summoned): its command, the
// camera and the effects. All names are invented (R7): the Guardian and its rune come from main's
// tables, the other names say what the code does. Map and evidence: reports/overlays.md, section 5.
// Text at offset 0x1C of the overlay, formerly 1C.c; the file name is invented (R7).

#include "common.h"
#include "cdgd19/btl_guardian_courage.h"

#include <rand.h>

/* ===== The command ===== */

/*
================
Btl_RunJustineCmd

The command of Justine, the Guardian of the Courage Rune (guardianCmds[19]): main's
Btl_RunGuardianCmd runs it on each new frame of the Guardian's animation, until it returns 1. It
dashes forward and leaves copies of itself behind. Its attack: eight shots at every enemy, with a
trail; as the High Guardian whirls in all colours around the first, and a big one to end it. Step 0
loads the Guardian (model 0xB) at scale 0 and plays its first animation of guardianAnims, step 1
grows it to 0x1000; at step 3 the model moves back from frame 8 and forward from frame 17 (with
Btl_SpawnDash there), and the camera turns on frame 1; step 4 on frame 10 flashes the screen and
starts the attack (by highGuardian): on every enemy, or on the first enemy; steps 2-4 play the
animations of the table one after the other, step 5 fades to white once no effect is left, step 6
waits for the fade and returns 1. Each frame plays the sound of the animation it is in on its cue
frames (guardianSounds)
================
*/
s32 Btl_RunJustineCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;
    s32        done;
    s32        anim;
    s32        k;
    s32        i;
    s32        j;

    highGuardian = unit->cmd->action >= RUNE_COUNT;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( OBJF_LIVE, 0xB, ctx );
        obj->view.trans.vx = 0;
        obj->view.trans.vy = 0;
        obj->view.trans.vz = -0xFA;
        obj->view.scale.vx = 0;
        obj->view.scale.vy = 0;
        obj->view.scale.vz = 0;
        Btl_PlayAnim( ctx, 0xB, guardianAnims[highGuardian][0], 4 );
        Btl_CamEnter( ctx, obj );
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
            if ( obj->anim.frame == 1 ) {
                Btl_CamCharge( ctx, obj );
            } else if ( obj->anim.frame >= 8 ) {
                if ( obj->anim.frame < 17 ) {
                    obj->view.trans.vz -= 5;
                } else {
                    if ( obj->anim.frame == 17 ) {
                        Btl_SpawnDash( ctx, &obj->view.trans );
                    }
                    obj->view.trans.vz += 50;
                }
            }
        }
    case 4:
        if ( unit->step == 4 && obj->anim.frame == 10 ) {
            Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0xFA, 0xFA, 0xFA, 1, -1 );
            if ( !highGuardian ) {
                for ( i = 0; i < ctx->groups.count; i++ ) {
                    // RULE-EXCEPTION: R30, k holds the group index here and the animation row
                    // below, as in cdgd09's handler
                    k = ctx->groups.ids[i];
                    group = &ctx->groups.group[k];
                    for ( j = 0; j < group->count; j++ ) {
                        Btl_SpawnShots( ctx, unit, &ctx->groups.group[k].unit[group->ids[j]],
                                        &obj->view.trans );
                    }
                }
            } else {
                group = &ctx->groups.group[ctx->groups.ids[0]];
                Btl_SpawnBarrage( ctx, unit, &group->unit[group->ids[0]] );
                Btl_CamAttackHigh( ctx, obj );
            }
        }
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

The camera as the Guardian comes in (step 0): the eye swings to its place in 16 frames and the
target stays on the Guardian
================
*/
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = -0x2AC00;
    ctx->cam.moves[CAM_EYE].pos.vy = -0x10000;
    ctx->cam.moves[CAM_EYE].pos.vz = 0xAA00;
    ctx->cam.moves[CAM_EYE].to.vx = -0x5C00;
    ctx->cam.moves[CAM_EYE].to.vy = -0x10000;
    ctx->cam.moves[CAM_EYE].to.vz = 0xAA00;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = ((obj->view.trans.vx + 0x20) << 8);
    ctx->cam.moves[CAM_AT].pos.vy = (( obj->view.trans.vy - 0x92 ) << 8);
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamCharge

The camera as the attack builds up: the eye and the target move on in 16 frames
================
*/
void Btl_CamCharge( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x4E400;
    ctx->cam.moves[CAM_EYE].to.vy = -0xC200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x2E000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = -0x12000;
    ctx->cam.moves[CAM_AT].to.vy = -0x9200;
    ctx->cam.moves[CAM_AT].to.vz = -0xFA00;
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
    ctx->cam.moves[CAM_EYE].to.vx = 0x50400;
    ctx->cam.moves[CAM_EYE].to.vy = -0x1F200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x21000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = -0x23000;
    ctx->cam.moves[CAM_AT].to.vy = -0xE00;
    ctx->cam.moves[CAM_AT].to.vz = -0xAA00;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/* ===== The barrage ===== */

/*
================
Btl_SpawnBarrage

Starts FXKIND_BARRAGE around target's place on the ground (x cleared): within 16 units at first, for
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
        entries[i].move.from.vy = 0;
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
that lie further apart each time. While the record's timer runs, on every fourth frame starts
Btl_SpawnWhirl at a random place around the first entry's start (x and z within its spread
move.left, which then grows by 0x20); then it starts Btl_SpawnBigWhirl at that start, and the record
ends and takes one from btlEffectsLeft
================
*/
void Btl_EffectBarrage( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; cdef08 Btl_FxBreak uses it at sp+0x10
    btlEffectEntry_t entry;
    btlMove_t *move = &rec->entries[0].move;
    s32 d;

    if ( rec->timer != 0 ) {
        if ( !( rec->timer & 3 ) ) {
            move->pos.vx = move->from.vx + ( ( rand() % move->left - move->left / 2 ) << 8 );
            d = rand() % move->left - move->left / 2;
            move->pos.vy = move->from.vy;
            move->pos.vz = move->from.vz + ( d << 8 );
            Btl_SpawnWhirl( ctx, &move->pos );
            move->left += 0x20;
        }
        rec->timer--;
    } else {
        Btl_SpawnBigWhirl( ctx, &move->from );
        rec->step = 0;
        btlEffectsLeft--;
    }
}

/* ===== Whirls ===== */

/*
================
Btl_SpawnWhirl

Starts FXKIND_WHIRL: one model (0x45) at pos, in a random colour
================
*/
s32 Btl_SpawnWhirl( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x45;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz;
        entries[i].move.left = 1;
        entries[i].move.ease = 0x40;
        entries[i].move.frames = -1;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_WHIRL, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 8;
    }
    return 0;
}

/*
================
Btl_SpawnBigWhirl

Starts FXKIND_WHIRL: the model that ends the attack (0x43) at pos, in colour 4, which widens twice
as fast as Btl_SpawnWhirl's and does not turn
================
*/
s32 Btl_SpawnBigWhirl( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0x43;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz;
        entries[i].move.left = 2;
        entries[i].move.ease = 0;
        entries[i].move.frames = 4;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_WHIRL, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 4;
    }
    return 0;
}

/*
================
Btl_EffectWhirl

The handler of FXKIND_WHIRL: models that turn, widen and light up, then fade. Step 1: the record
moves on and each entry with a model turns it on (Btl_SetModel, MDLF_SHOWN) at its place at scale 0,
coloured by row move.frames of whirlColors (a random row when it is negative) times the record's
timer, which becomes the entry's count. Steps 2 and 3: each model turns by move.ease, widens by
move.left << 8 and grows by 0x100; its count and its lit colours move by timer. In step 2 a count
reaching 0x80 holds the colours at 0x80; in step 3 a count reaching 0 drops the model. When nothing
is left step 2 moves on to step 3 with timer negated, and step 3 ends the record and takes one from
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
    s32              c;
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
                model->view.scale.vx = 0;
                model->view.scale.vy = 0;
                model->view.scale.vz = 0;
                model->flags |= MDLF_COLOR;
                c = move->frames;
                if ( c < 0 ) {
                    c = rand() & 7;
                }
                model->color[0] = whirlColors[c].r * rec->timer;
                model->color[1] = whirlColors[c].g * rec->timer;
                model->color[2] = whirlColors[c].b * rec->timer;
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
                model->view.scale.vx += move->left << 8;
                model->view.scale.vy += 0x100;
                model->view.scale.vz += move->left << 8;
                move->frames += rec->timer;
                if ( model->color[0] ) {
                    model->color[0] += rec->timer;
                }
                if ( model->color[1] ) {
                    model->color[1] += rec->timer;
                }
                if ( model->color[2] ) {
                    model->color[2] += rec->timer;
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

/* ===== The dash ===== */

/*
================
Btl_SpawnDash

Starts FXKIND_DASH: eight models (0) in a row from the Guardian's place (pos) forward, each showing
a frame after the one before
================
*/
s32 Btl_SpawnDash( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 i;

    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 2;
        entries[i].gfxId = 0;
        entries[i].move.from.vx = pos->vx + 0xB400;
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz + i * 0x1E00 - 0x1D600;
        entries[i].move.left = i;
    }
    Btl_StartUpperEffect( ctx, FXKIND_DASH, 8, entries );
    return 0;
}

/*
================
Btl_EffectDash

The handler of FXKIND_DASH: copies of the model in a row that light up one after the other and
shrink. Step 1: places each entry's model, turned half a turn, at full size. Step 2: each model
waits out its frames, is shown when they run out, then shrinks by 0x100 a frame until it is gone and
is dropped; the record ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectDash( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
    view_t           view;
    btlEffectEntry_t *entry;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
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
                Btl_PlaceView( move, &model->view );
                model->view.rot.vy = 0x800;
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0x1000;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( move->left != 0 ) {
                    live++;
                    if ( --move->left != 0 ) {
                        continue;
                    }
                    model->flags |= MDLF_SHOWN;
                }
                model->view.scale.vx -= 0x100;
                model->view.scale.vy -= 0x100;
                model->view.scale.vz -= 0x100;
                if ( model->view.scale.vz <= 0 ) {
                    entry->flags &= ~0x1;
                    model->used = 0;
                } else {
                    live++;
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

/* ===== Shots ===== */

/*
================
Btl_SpawnShots

Starts FXKIND_SHOTS on target, for unit: eight models (0x62) from random points around target, 0x190
in front of the Guardian's depth pos, to target and up to 0x1FF units past it, in 18 frames each,
one frame after the other
================
*/
s32 Btl_SpawnShots( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                    VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;
    s32 id;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 8; i++ ) {
            entries[i].flags = 2;
            entries[i].gfxId = 0x62;
            entries[i].move.from = Btl_GetUnitMove( target )->pos;
            Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
            entries[i].move.from.vx += ( ( rand() & 0xFF ) - 0x7F ) << 8;
            entries[i].move.from.vy += ( ( rand() & 0x7F ) - 0xCF ) << 8;
            entries[i].move.from.vz = ( pos->vz - 0x190 ) << 8;
            entries[i].move.to = Btl_GetUnitMove( target )->pos;
            Btl_AddPos( &entries[i].move.to, Btl_GetUnitOffset( target ) );
            entries[i].move.to.vz += ( rand() & 0x1FF ) << 8;
            entries[i].move.left = 0x12;
            entries[i].move.frames = 0x12;
            entries[i].move.ease = j * 8 + i;
        }
        id = Btl_StartUpperEffect( ctx, FXKIND_SHOTS, 8, entries );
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

The handler of FXKIND_SHOTS: models that fly at the target one after the other and leave a trail.
Step 1: the record moves on and each entry with a model places it (Btl_SetModel) at full size,
turned a quarter (0x400) about z, MDLF_CLUT, CLUT row 6. Step 2: an entry whose delay move.ease runs
turns its model on (MDLF_SHOWN) when the delay runs out; any other steps its move, and on every
other frame starts Btl_SpawnShotTrail from its place to the model's view.scale; once its frames run
out the model goes. When nothing is left the record ends, takes one from btlEffectsLeft and hits the
record's target (Btl_StartBurst)
================
*/
void Btl_EffectShots( btlCtx_t *ctx, btlEffect_t *rec )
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
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = 0x1000;
                model->view.scale.vy = 0x1000;
                model->view.scale.vz = 0x1000;
                model->view.rot.vz += 0x400;
                model->flags |= MDLF_CLUT;
                model->clutRow = 6;
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( entry->move.ease != 0 ) {
                    if ( --entry->move.ease == 0 ) {
                        model->flags |= MDLF_SHOWN;
                    }
                    live++;
                } else if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    move = &entry->move;
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &model->view );
                    if ( move->left != 0 ) {
                        live++;
                        if ( !( move->left & 1 ) ) {
                            Btl_SpawnShotTrail( ctx, &move->pos, &model->view.scale );
                        }
                    } else {
                        entry->flags &= ~0x1;
                        model->used = 0;
                    }
                }
            }
        }
        if ( !live ) {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_StartBurst( ctx, btlEffectArgs[rec - btlEffects].target, 0x10, 2, 7, 0x91, 0x88 );
        }
        break;
    }
}

/* ===== The trail of the shots ===== */

/*
================
Btl_SpawnShotTrail

Starts FXKIND_SHOT_TRAIL: one model (0x62) at pos, of the size scale (handed on in the entry's
move.to)
================
*/
s32 Btl_SpawnShotTrail( btlCtx_t *ctx, VECTOR *pos, VECTOR *dest )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 1; i++ ) {
            entries[i].flags = 2;
            entries[i].gfxId = 0x62;
            entries[i].move.from.vx = pos->vx;
            entries[i].move.from.vy = pos->vy;
            entries[i].move.from.vz = pos->vz;
            entries[i].move.to.vx = dest->vx;
            entries[i].move.to.vy = dest->vy;
            entries[i].move.to.vz = dest->vz;
        }
        Btl_StartUpperEffect( ctx, FXKIND_SHOT_TRAIL, 1, entries );
    }
    return 0;
}

/*
================
Btl_EffectShotTrail

The handler of FXKIND_SHOT_TRAIL: the copy a shot leaves behind, which fades. Step 1: the record
moves on and each entry with a model turns it on (Btl_SetModel, MDLF_SHOWN, MDLF_CLUT and
MDLF_COLOR) at its place with the entry's scale move.to, turned a quarter (0x400) about z, CLUT row
6 or 7 at random and grey 0x20. Step 2: each model fades by 8 a frame and is dropped once its colour
is gone; the record ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void Btl_EffectShotTrail( btlCtx_t *ctx, btlEffect_t *rec )
{
    // EU (cdk) keeps the same 0x50 below model and obj (make eucheck: source): one view, the
    // type of model->view. R36: declared, unused
    view_t           view;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    btlEffectEntry_t *entry;
    s32              i;
    s32              live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                Btl_PlaceView( &entry->move, &model->view );
                model->view.scale.vx = entry->move.to.vx;
                model->view.scale.vy = entry->move.to.vy;
                model->view.scale.vz = entry->move.to.vz;
                model->view.rot.vz += 0x400;
                model->flags |= MDLF_CLUT | MDLF_COLOR;
                model->clutRow = ( rand() & 1 ) ? 6 : 7;
                model->color[0] = model->color[1] = model->color[2] = 0x20;
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->color[0] -= 8;
                model->color[1] -= 8;
                model->color[2] -= 8;
                if ( model->color[0] != 0 ) {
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
