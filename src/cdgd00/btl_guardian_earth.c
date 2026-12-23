// btl_guardian_earth.c -- the attack of Gurdijeff, the Guardian of the Earth Rune (guardianNames,
// runeNames) (BIN\CDGD.BIN entry 0, loaded at 0x8017C000 while it is summoned): its command, the
// camera and the effects. All names are invented (R7): the Guardian and its rune come from main's
// tables, the other names say what the code does. Map and evidence: reports/overlays.md, section 5.
// Text at offset 0x1C of the overlay, formerly 1C.c; the file name is invented (R7).

#define FUNC_80079FA8_UNPROTOTYPED   // see the call below (BUG, R25)

#include "common.h"
#include "cdgd00/btl_guardian_earth.h"

#include <rand.h>

/* ===== The command ===== */

INCLUDE_ASM("asm/cdgd00/nonmatchings/btl_guardian_earth", Btl_RunGurdijeffCmd);
#ifdef NON_MATCHING
/*
================
Btl_RunGurdijeffCmd

The command of Gurdijeff, the Guardian of the Earth Rune (guardianCmds[0]): main's
Btl_RunGuardianCmd runs it on each new frame of the Guardian's animation, until it returns 1. Its
attack: bursts and whirls at random places around it, further out each time (Btl_SpawnBarrage); as
the High Guardian also models that fall and break into shards. Step 0 loads the Guardian (model 0xB)
at scale 0 and plays its first animation of guardianAnims, step 1 grows it to 0x1000, step 2 at
frame 30 of its animation sets the camera, fades the field to black, moves the light and starts
Btl_SpawnBarrage at the model; steps 2-4 play the animations of the table one after the other, step
5 fades to white once no effect is left, step 6 waits for the fade and returns 1. Each frame plays
the sound of the first animation on its cue frames (guardianSounds)

NON_MATCHING: two walls left (lane ovl-18). (1) Frame: retail's is 0x60, this 0x48; the 0x18 bytes
above pos that nothing reads are not one type (make eucheck: source, gap 28 in US and EU), so no B3
local, nor an array (decision Q); a VECTOR plus a RECT there closes the frame (probe only). (2) With
that frame the only difference is ctx and obj swapped between s0 and s1. The tail is exact with the
template's row variable k (cdgd10/cdgd20 read it from obj->anim.loaded; here it is 0); a constant
[0] index lets cse keep the table's address in a register. The &pos call is proven (see
Btl_EffectBarrage in cdgd20)
Lane 144: the swap is one reference. obj has 21 references over 162 insns (priority 5185), ctx 15
over 105 (4285); with a 16th reference ctx would rank first (6095) and take $s0 as in retail. No
form found that adds a reference to ctx without adding code: the animation step written out again
under case 2 (instead of falling into cases 3 and 4) does not merge back (20 words more)
================
*/
s32 Btl_RunGurdijeffCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    VECTOR pos;
    s32    done;
    s32    anim;
    s32    k;
    s32    i;

    highGuardian = unit->cmd->action >= RUNE_COUNT;
    done = 0;
    switch ( unit->step ) {
    case 0:
        unit->step++;
        Btl_SetObjFlags( OBJF_LIVE, 0xB, ctx );
        obj->view.trans.vx = 0;
        obj->view.trans.vy = 0;
        obj->view.trans.vz = -0xC8;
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
        if ( obj->anim.frame == 30 ) {
            Btl_CamAttack( ctx, obj );
            Btl_SetFieldColor( ctx, 0, 0, 0, 0x20, 0 );
            setVector( &pos, 0, 0x3E8, 0 );
            // BUG: passes &pos where Btl_PlaceLight (btl_camera) takes the VECTOR by value (as
            // cdgd20's Btl_EffectBarrage). RULE-EXCEPTION: R25, called without btl_camera's
            // prototype
            Btl_PlaceLight( ctx, &pos );
            setVector( &pos, 0, 0x7D0, 0 );
            Btl_MoveLight( ctx, &ctx->light.move.pos, &pos, 0x10 );
            Btl_SpawnBarrage( ctx, &obj->view.trans );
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
    k = 0;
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
#endif

/* ===== The camera ===== */

/*
================
Btl_CamEnter

The camera as the Guardian comes in (step 0): the eye stands still and the target moves to the
Guardian in 16 frames
================
*/
void Btl_CamEnter( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].pos.vx = ((obj->view.trans.vx + 0x16C) << 8);
    ctx->cam.moves[CAM_EYE].pos.vy = (( obj->view.trans.vy - 0xAA ) << 8);
    ctx->cam.moves[CAM_EYE].pos.vz = ((obj->view.trans.vz + 0x270) << 8);
    ctx->cam.handler[CAM_EYE] = CAMH_STOP;
    ctx->cam.moves[CAM_AT].pos.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].pos.vy = obj->view.trans.vy << 8;
    ctx->cam.moves[CAM_AT].pos.vz = obj->view.trans.vz << 8;
    ctx->cam.moves[CAM_AT].to.vx = obj->view.trans.vx << 8;
    ctx->cam.moves[CAM_AT].to.vy = (( obj->view.trans.vy - 0xAA ) << 8);
    ctx->cam.moves[CAM_AT].to.vz = obj->view.trans.vz << 8;
    ctx->cam.moves[CAM_AT].frames = 16;
    ctx->cam.moves[CAM_AT].left = 16;
    ctx->cam.moves[CAM_AT].ease = 0;
    ctx->cam.handler[CAM_AT] = CAMH_MOVE;
}

/*
================
Btl_CamAttack

The camera as the attack starts: the eye moves on in 128 frames. obj is not read (the command
passes it, as to the other Guardians' camera functions, which read it)
================
*/
void Btl_CamAttack( btlCtx_t *ctx, btlObj_t *obj )
{
    ctx->cam.moves[CAM_EYE].to.vx = -0x7D000;
    ctx->cam.moves[CAM_EYE].to.vy = -0x67200;
    ctx->cam.moves[CAM_EYE].to.vz = 0x96000;
    ctx->cam.moves[CAM_EYE].frames = 128;
    ctx->cam.moves[CAM_EYE].left = 128;
    ctx->cam.moves[CAM_EYE].ease = 0;
    ctx->cam.handler[CAM_EYE] = CAMH_MOVE;
}

/* ===== Fall ===== */

/*
================
Btl_SpawnFall

Starts FXKIND_FALL: four models (1) from random points high over the back of the field, that come
down to the ground 0x600 units further forward in 16 frames, four frames after each other
================
*/
s32 Btl_SpawnFall( btlCtx_t *ctx )
{
    btlEffectEntry_t entries[16];
    s32 i;
    s32 j;

    for ( j = 0; j < 1; j++ ) {
        for ( i = 0; i < 4; i++ ) {
            entries[i].flags = 2;
            entries[i].gfxId = 1;
            entries[i].move.from.vx = ( ( rand() & 0x3FF ) - 0x1FF ) << 8;
            entries[i].move.from.vy = -( ( rand() & 0x1FF ) + 0x200 ) << 8;
            entries[i].move.from.vz = -( ( rand() & 0x1FF ) + 0x400 ) << 8;
            entries[i].move.to.vx = entries[i].move.from.vx;
            entries[i].move.to.vy = 0;
            entries[i].move.to.vz = entries[i].move.from.vz + 0x60000;
            entries[i].move.left = 0x10;
            entries[i].move.frames = 0x10;
            entries[i].move.ease = i * 4 + j * 2;
        }
        Btl_StartUpperEffect( ctx, FXKIND_FALL, 4, entries );
    }
    return 0;
}

/*
================
Btl_EffectFall

The handler of FXKIND_FALL: models that come down on the field one after the other. Step 1: the
record moves on and each entry with a model turns it on (Btl_SetModel, MDLF_SHOWN and MDLF_COLOR) at
its place at size 0x4000, turned at random (the same angle about all three axes), grey 4; lightColor
starts at 0x1000. Step 2: each entry counts down its delay move.ease, then steps its move, turns by
0x80 a frame and brightens by 4 up to 0x80; once its frames run out the model goes and the entry
starts Btl_SpawnShards (delay 7) there. Each frame of step 2 raises lightColor by 0x80 up to 0x4000
and sets it (Btl_SetLightColor); when nothing is left the record ends and takes one from
btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's Btl_EffectRiseRing)
s32 Btl_EffectFall( btlCtx_t *ctx, btlEffect_t *rec )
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
                model->flags |= MDLF_SHOWN;
                move = &entry->move;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0x4000;
                model->view.rot.vx = model->view.rot.vy = model->view.rot.vz =
                    rand() & 0xFFF;
                model->flags |= MDLF_COLOR;
                model->color[0] = model->color[1] = model->color[2] = 4;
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
                } else if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    move = &entry->move;
                    Btl_StepMove( move );
                    Btl_PlaceView( move, &model->view );
                    model->view.rot.vx += 0x80;
                    model->view.rot.vy += 0x80;
                    model->view.rot.vz += 0x80;
                    if ( entry->move.left != 0 ) {
                        model->flags |= MDLF_COLOR;
                        live++;
                        if ( model->color[0] ) {
                            model->color[0] += 4;
                        }
                        if ( model->color[1] ) {
                            model->color[1] += 4;
                        }
                        if ( model->color[2] ) {
                            model->color[2] += 4;
                        }
                        if ( model->color[0] >= 0x80 ) {
                            model->color[0] = model->color[1] = model->color[2] = 0x80;
                        }
                    } else {
                        entry->flags &= ~0x1;
                        model->used = 0;
                        Btl_SpawnShards( ctx, move->pos.vx, move->pos.vy, move->pos.vz, 7 );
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

Starts FXKIND_SHARDS twice, five frames apart: ten models (0x50) at (x, y, z), which show after
delay frames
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
    for ( i = 0; i < 2; i++ ) {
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

/* ===== The barrage ===== */

/*
================
Btl_SpawnBarrage

Starts FXKIND_BARRAGE around pos (in whole units): within 16 units at first, for 120 frames
================
*/
s32 Btl_SpawnBarrage( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 0;
        entries[i].gfxId = 0;
        entries[i].move.from.vx = pos->vx << 8;
        entries[i].move.from.vy = pos->vy << 8;
        entries[i].move.from.vz = pos->vz << 8;
        entries[i].move.left = 16;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_BARRAGE, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 120;
    }
    return 0;
}

/*
================
Btl_SpawnBurst

Starts main's FXKIND_BURST four times at pos, four frames apart: four sprites (0x7F) that scatter
straight up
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
        entries[i].gfxId = 0x7F;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz;
    }
    for ( i = 0; i < 4; i++ ) {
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
that lie further apart each time. While the record's timer runs, on every other frame starts
Btl_SpawnBurst at a random place around the first entry's start (x and z within its spread
move.left, which then grows by 0x10), and on every eighth frame Btl_SpawnWhirl at that start and,
with highGuardian set, Btl_SpawnFall; then the record ends and takes one from btlEffectsLeft
================
*/
void Btl_EffectBarrage( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; cdef08 Btl_FxBreak uses it at sp+0x10
    btlEffectEntry_t entry;
    btlMove_t *move;
    s32 d;

    if ( rec->timer != 0 ) {
        if ( !( rec->timer & 1 ) ) {
            move = &rec->entries[0].move;
            move->pos.vx = move->from.vx + ( ( rand() % move->left - move->left / 2 ) << 8 );
            d = rand() % move->left - move->left / 2;
            move->pos.vy = move->from.vy;
            move->pos.vz = move->from.vz + ( d << 8 );
            Btl_SpawnBurst( ctx, &move->pos );
            if ( !( rec->timer & 7 ) ) {
                Btl_SpawnWhirl( ctx, &move->from );
                if ( highGuardian ) {
                    Btl_SpawnFall( ctx );
                }
            }
            move->left += 0x10;
        }
        rec->timer--;
    } else {
        rec->step = 0;
        btlEffectsLeft--;
    }
}

/* ===== Whirls ===== */

/*
================
Btl_SpawnWhirl

Starts FXKIND_WHIRL: one model (0x45) at pos, on the ground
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
        entries[i].move.from.vy = 0;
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
Btl_EffectWhirl

The handler of FXKIND_WHIRL: models that turn, widen and light up, then fade. Step 1: the record
moves on and each entry with a model turns it on (Btl_SetModel, MDLF_SHOWN) at its place at scale 0,
grey 8, and gives the entry the record's timer as its count. Steps 2 and 3: each model turns by
move.ease, widens by move.left << 10 and grows by 0x200; its count and its lit colours move by
timer. In step 2 a count reaching 0x80 holds the colours at 0x80; in step 3 a count reaching 0 drops
the model. When nothing is left step 2 moves on to step 3 with timer negated, and step 3 ends the
record and takes one from btlEffectsLeft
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
                model->view.scale.vx = 0;
                model->view.scale.vy = 0;
                model->view.scale.vz = 0;
                model->flags |= MDLF_COLOR;
                model->color[0] = 8;
                model->color[1] = 8;
                model->color[2] = 8;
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
                model->view.scale.vx += move->left << 10;
                model->view.scale.vy += 0x200;
                model->view.scale.vz += move->left << 10;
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
