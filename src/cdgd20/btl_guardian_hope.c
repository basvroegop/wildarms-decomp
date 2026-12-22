// btl_guardian_hope.c -- the attack of Zephyr, the Guardian of the Hope Rune (guardianNames,
// runeNames) (BIN\CDGD.BIN entry 20, loaded at 0x8017C000 while it is summoned): its command, the
// camera and the effects. All names are invented (R7): the Guardian and its rune come from main's
// tables, the other names say what the code does. Map and evidence: reports/overlays.md, section 5.
// Text at offset 0x1C of the overlay, formerly 1C.c; the file name is invented (R7).

#define FUNC_80079FA8_UNPROTOTYPED   // see the call below (BUG, R25)

#include "common.h"
#include "cdgd20/btl_guardian_hope.h"

#include <rand.h>

/* ===== The command ===== */

/*
================
Btl_RunZephyrCmd

The command of Zephyr, the Guardian of the Hope Rune (guardianCmds[20]): main's Btl_RunGuardianCmd
runs it on each new frame of the Guardian's animation, until it returns 1. Its attack: sprites
gather at it, then bursts around the first enemy under a red light, and a whirl to end it; as the
High Guardian a crack in the air instead of the gathering. Step 0 loads the Guardian (model 0xB) at
scale 0 and plays its first animation of guardianAnims, step 1 grows it to 0x1000, step 2 runs the
camera and effect cues (by highGuardian), steps 2-4 play the animations of the table one after the
other, step 5 drops the High Guardian's model to scale 0 and fades to white once no effect is left,
step 6 waits for the fade and returns 1. Each frame plays the sound of the animation it is in on its
cue frames (guardianSounds)
================
*/
s32 Btl_RunZephyrCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;
    btlUnit_t  *target;
    s32        done;
    s32        anim;
    s32        k;
    s32        i;
    s32        n;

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
        obj->view.scale.vx += 0x80;
        obj->view.scale.vy += 0x80;
        obj->view.scale.vz += 0x80;
        if ( obj->view.scale.vx >= 0x1000 ) {
            unit->step++;
            Btl_CamGrown( ctx, obj );
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        break;
    case 2:
        if ( !highGuardian ) {
            if ( obj->anim.frame == 55 ) {
                Btl_SpawnGather( ctx, &obj->view.trans );
                Btl_CamCharge( ctx, obj );
            } else if ( obj->anim.frame == 107 ) {
                Btl_CamAttack( ctx, obj );
            } else if ( obj->anim.frame == 123 ) {
                // RULE-EXCEPTION: R30, n is the group's index, then the unit's slot: retail
                // loads the slot into the index's register (the 140 cue below does not)
                n = ctx->groups.ids[0];
                group = &ctx->groups.group[n];
                n = group->ids[0];
                target = &group->unit[n];
                Btl_SpawnBarrage( ctx, unit, target );
            }
        } else {
            if ( obj->anim.frame == 67 ) {
                Btl_CamChargeHigh( ctx, obj );
            } else if ( obj->anim.frame == 132 ) {
                Btl_CamAttackHigh( ctx, obj );
            } else if ( obj->anim.frame == 140 ) {
                group = &ctx->groups.group[ctx->groups.ids[0]];
                target = &group->unit[group->ids[0]];
                Btl_SpawnCrack( ctx, unit, target, &obj->view.trans );
                Btl_SpawnBarrage( ctx, unit, target );
            }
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
        if ( highGuardian && obj->view.scale.vx != 0 ) {
            obj->view.scale.vx -= 0x1000;
            obj->view.scale.vy -= 0x1000;
            obj->view.scale.vz -= 0x1000;
        }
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

The camera as the Guardian comes in (step 0): the eye swings to its place in 30 frames and the
target stays on the Guardian
================
*/
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = 0;
    ctx->cam.moves[CAM_EYE].pos.vy = 0x4B000;
    ctx->cam.moves[CAM_EYE].pos.vz = -0x32000;
    ctx->cam.moves[CAM_EYE].to.vx = -0x16300;
    ctx->cam.moves[CAM_EYE].to.vy = -0x32000;
    ctx->cam.moves[CAM_EYE].to.vz = -0x38400;
    ctx->cam.moves[CAM_EYE].frames = 30;
    ctx->cam.moves[CAM_EYE].left = 30;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = ( obj->view.trans.vy - 0x9C ) << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.handler[CAM_AT] = CAMH_STOP;
}

/*
================
Btl_CamGrown

The camera once the Guardian has its full size (the end of step 1): the eye and the target move on
in 32 frames
================
*/
void Btl_CamGrown( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x34000;
    ctx->cam.moves[CAM_EYE].to.vy = -0xE400;
    ctx->cam.moves[CAM_EYE].to.vz = 0x46000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0x12C00;
    ctx->cam.moves[CAM_AT].to.vz = 0;
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamCharge

The camera as the attack builds up: the eye and the target move on in 32 frames
================
*/
void Btl_CamCharge( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x27000;
    ctx->cam.moves[CAM_EYE].to.vy = -0x8400;
    ctx->cam.moves[CAM_EYE].to.vz = 0xD000;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0x17000;
    ctx->cam.moves[CAM_AT].to.vy = -0xE600;
    ctx->cam.moves[CAM_AT].to.vz = 0;
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamAttack

The camera as the attack starts: the eye and the target move on in 16 frames
================
*/
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x1B000;
    ctx->cam.moves[CAM_EYE].to.vy = -0x34400;
    ctx->cam.moves[CAM_EYE].to.vz = -0x47000;
    ctx->cam.moves[CAM_EYE].frames = 16;
    ctx->cam.moves[CAM_EYE].left = 16;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0xE600;
    ctx->cam.moves[CAM_AT].to.vz = 0;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamChargeHigh

The camera as the attack builds up, for the High Guardian: the eye and the target move on in 64
frames
================
*/
void Btl_CamChargeHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x1E000;
    ctx->cam.moves[CAM_EYE].to.vy = -0x8400;
    ctx->cam.moves[CAM_EYE].to.vz = 0x9000;
    ctx->cam.moves[CAM_EYE].frames = 64;
    ctx->cam.moves[CAM_EYE].left = 64;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0x17000;
    ctx->cam.moves[CAM_AT].to.vy = -0xE600;
    ctx->cam.moves[CAM_AT].to.vz = 0;
    ctx->cam.moves[CAM_AT].frames = 64;
    ctx->cam.moves[CAM_AT].left = 64;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamAttackHigh

The camera as the attack starts, for the High Guardian: the eye and the target move on in 32 frames
================
*/
void Btl_CamAttackHigh( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = 0x44200;
    ctx->cam.moves[CAM_EYE].to.vy = -0x13400;
    ctx->cam.moves[CAM_EYE].to.vz = -0x46C00;
    ctx->cam.moves[CAM_EYE].frames = 32;
    ctx->cam.moves[CAM_EYE].left = 32;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
    ctx->cam.moves[CAM_AT].to.vx = 0;
    ctx->cam.moves[CAM_AT].to.vy = -0xDC00;
    ctx->cam.moves[CAM_AT].to.vz = 0xFA00;
    ctx->cam.moves[CAM_AT].frames = 32;
    ctx->cam.moves[CAM_AT].left = 32;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/* ===== The barrage ===== */

/*
================
Btl_SpawnBarrage

Starts FXKIND_BARRAGE around target's place on the ground (x cleared): within 16 units at first, for
120 frames. Clears lightColor and turns the field red over 0x40 frames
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
        effect->timer = 0x78;
    }
    lightColor.vx = lightColor.vy = lightColor.vz = 0;
    Btl_SetFieldColor( ctx, 0x80, 0, 0, 0x40, 0 );
    return 0;
}

/*
================
Btl_SpawnBurst

Starts main's FXKIND_BURST once at pos: four sprites (0x6A) that scatter straight up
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
        entries[i].gfxId = 0x6A;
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

/*
================
Btl_EffectBarrage

The handler of FXKIND_BARRAGE: the attack goes on for as long as its timer runs, at random places
that lie further apart each time. Places the light at (0, 0x7D0, 0) and raises the red of lightColor
by 0x40 a frame up to 0x1000 (Btl_SetLightColor); while its timer runs, on every other frame starts
Btl_SpawnBurst at a random place around the first entry's start (x and z within its spread
move.left, which then grows by 0x10); then the record ends, takes one from btlEffectsLeft and starts
Btl_SpawnWhirl at that start
================
*/
void Btl_EffectBarrage( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x40 (make eucheck: source)
    btlEffectEntry_t entry;
    btlMove_t *move = &rec->entries[0].move;
    VECTOR pos;
    s32 d;

    pos.vx = 0;
    pos.vy = 0x7D0;
    pos.vz = 0;
    // BUG: passes &pos where Btl_PlaceLight (btl_camera) takes the VECTOR by value: main's callers
    // pass the four words in a1-a3 and at sp+0x10, retail here passes a1 = sp+0x60 (the
    // callee stores the address as vx and a2, a3, sp+0x10 as vy..pad). As cdgd00's
    // Btl_RunGurdijeffCmd.
    // RULE-EXCEPTION: R25, the overlay called it without btl_camera's prototype (the bytes: a1 =
    // &pos, nothing in a2, a3, sp+0x10)
    Btl_PlaceLight( ctx, &pos );
    if ( lightColor.vx < 0x1000 ) {
        lightColor.vx += 0x40;
    }
    Btl_SetLightColor( ctx, lightColor.vx, lightColor.vy, lightColor.vz, 0, 0, LIGHTF_COLOR );
    if ( rec->timer != 0 ) {
        if ( !( rec->timer & 1 ) ) {
            move->pos.vx = move->from.vx + ( ( rand() % move->left - move->left / 2 ) << 8 );
            d = rand() % move->left - move->left / 2;
            move->pos.vy = move->from.vy;
            move->pos.vz = move->from.vz + ( d << 8 );
            Btl_SpawnBurst( ctx, &move->pos );
            move->left += 0x10;
        }
        rec->timer--;
    } else {
        rec->step = 0;
        btlEffectsLeft--;
        Btl_SpawnWhirl( ctx, &move->from );
    }
}

/* ===== The crack ===== */

/*
================
Btl_SpawnCrack

Starts FXKIND_CRACK on target: one model (0x61) at its depth, on the ground in the middle
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit). pos is not read: Btl_RunZephyrCmd passes it (the (ctx, unit, target, pos)
// starters of the guardian overlays, as cdgd18's)
s32 Btl_SpawnCrack( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                    VECTOR *pos )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.gfxId = 0x61;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.from.vx = 0;
    entry.move.from.vy = 0;
    id = Btl_StartUpperEffect( ctx, FXKIND_CRACK, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
}

/*
================
Btl_EffectCrack

The handler of FXKIND_CRACK: a crack in the air that fades slowly. Step 1: shows each entry's model
(MDLF_SHOWN and MDLF_TURNED), placed, white, and runs Btl_PlayAnim on the record target's
Btl_GetUnitObjId id. Step 2: each model, coloured (MDLF_COLOR), spins by 0x10 a frame and fades by
one a frame until its colour is gone, then is dropped; the record ends when no entry is left, and
takes one from btlEffectsLeft
================
*/
void Btl_EffectCrack( btlCtx_t *ctx, btlEffect_t *rec )
{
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
                move = &entry->move;
                Btl_SetModel( entry->objId, entry->gfxId );
                model->flags |= MDLF_SHOWN;
                model->flags |= MDLF_TURNED;
                Btl_PlaceView( move, &model->view );
                model->color[0] = 0x80;
                model->color[1] = 0x80;
                model->color[2] = 0x80;
                Btl_PlayAnim( ctx, Btl_GetUnitObjId( btlEffectArgs[rec - btlEffects].target ),
                               -1, 1 );
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && Btl_GetEntryObj( entry, &model, &obj ) ) {
                model->view.rot.vz += 0x10;
                model->flags |= MDLF_COLOR;
                model->color[0]--;
                model->color[1]--;
                model->color[2]--;
                if ( model->color[2] != 0 ) {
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

/* ===== Gathering ===== */

/*
================
Btl_SpawnGather

Starts FXKIND_GATHER four times, four frames apart: 16 sprites (0x35 or 0x53, at random) at four
times their size around the Guardian (pos in whole units, 0x1C2 up and 0xA forward)
================
*/
s32 Btl_SpawnGather( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = ( rand() & 1 ) ? 0x53 : 0x35;
        entries[i].move.from.vx = pos->vx << 8;
        entries[i].move.from.vy = ( pos->vy - 0x1C2 ) << 8;
        entries[i].move.from.vz = ( pos->vz + 0xA ) << 8;
    }
    for ( i = 0; i < 4; i++ ) {
        id = Btl_StartUpperEffect( ctx, FXKIND_GATHER, 16, entries );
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
Btl_EffectGather

The handler of FXKIND_GATHER: sprites that come together at a point from all around it, shrinking.
Step 1, after the record's delay: the record moves on; an entry with a model turns it on
(Btl_SetModel, MDLF_SHOWN) and places it, one with an object shows it (animation gfxId, shown 1) at
the record's btlEffectArgs size arg and moves it to its place from a random point, times the entry's
number, in 12..43 frames: up to 7 units either way in x, 0..31 units in +y and 0..15 units in +z
(cdgd15's Btl_EffectGather scatters all three axes both ways). Step 2: the models go when the
record's timer runs out; each object moves and shrinks with its frames left and goes once its move
ends; the record ends when nothing is left, and takes one from btlEffectsLeft (as cdgd15's
Btl_EffectGather)
================
*/
void Btl_EffectGather( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR                  center;
    // R36: declared, unused; cdgd13 Btl_EffectShards uses it at sp+0x20
    VECTOR           pos;
    btlModel_t       *model;
    btlAnimObj_t     *obj;
    btlEffectEntry_t *entry;
    s32              i;
    s32              r;
    s32              m;
    s32              n;
    s32              more;

    if ( rec->step == 1 ) {
        if ( rec->timer != 0 ) {
            rec->timer--;
            return;
        }
        rec->step++;
        entry = rec->entries;
        // R36: copied and never read, as retail (a dead store to the stack, as in cdef06's
        // Btl_EffectGather)
        center = rec->entries[0].move.pos;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= MDLF_SHOWN;
                    Btl_PlaceView( &entry->move, &model->view );
                } else {
                    Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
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

                    n = ( rand() & 0x1F ) << 8;
                    entry->move.to.vy = entry->move.pos.vy;
                    entry->move.from.vy = entry->move.pos.vy + n * ( i + 1 );

                    n = ( rand() & 0xF ) << 8;
                    entry->move.to.vz = entry->move.pos.vz;
                    entry->move.from.vz = entry->move.pos.vz + n * ( i + 1 );

                    entry->move.left = entry->move.frames = ( rand() & 0x1F ) + 12;
                    Btl_PlaceView( &entry->move, &obj->view );
                }
            }
        }
    } else {
        // RULE-EXCEPTION: R30, n is the scatter offset in step 1 and the count of what is
        // left here: retail keeps both in one saved register (as cdef06's Btl_EffectGather)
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

/* ===== Whirls ===== */

/*
================
Btl_SpawnWhirl

Starts FXKIND_WHIRL: four models (0x4A..0x4D) at pos, that turn one way and the other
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
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz;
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
