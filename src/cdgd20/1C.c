// 1C.c -- BIN\CDGD.BIN entry 20, a guardian overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#define FUNC_80079FA8_UNPROTOTYPED   // see the call below (BUG, R25)

#include "common.h"
#include "cdgd20/1C.h"

#include <rand.h>

/*
================
func_8017C01C

The guardian's command handler (a D_800C9C74 handler), as cdgd05's: step 0 loads model 0xB at
scale 0 and plays its first animation of D_8017D894, step 1 grows it to 0x1000, step 2 runs the
camera and effect cues of the kind (D_8017D8E4), steps 2-4 play the animations of the table one
after the other, step 5 drops the model of the second kind to scale 0 and fades to white once no
effect is left, step 6 waits for the fade and returns 1. Each frame plays the sound of the loaded
animation's D_8017D8B4 row on its cue frames
================
*/
s32 func_8017C01C( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj )
{
    btlGroup_t *group;
    btlUnit_t         *target;
    s32               done;
    s32               anim;
    s32               k;
    s32               i;
    s32               n;

    D_8017D8E4 = unit->cmd->action >= 21;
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
        Btl_PlayAnim( ctx, 0xB, D_8017D894[D_8017D8E4][0], 4 );
        func_8017C4BC( ctx, obj );
        break;
    case 1:
        Btl_SetAnimDone( ctx, 0xB, 1 );
        obj->view.scale.vx += 0x80;
        obj->view.scale.vy += 0x80;
        obj->view.scale.vz += 0x80;
        if ( obj->view.scale.vx >= 0x1000 ) {
            unit->step++;
            func_8017C544( ctx, obj );
            Btl_SetAnimDone( ctx, 0xB, 0 );
        }
        break;
    case 2:
        if ( !D_8017D8E4 ) {
            if ( obj->anim.frame == 55 ) {
                func_8017CE9C( ctx, &obj->view.trans );
                func_8017C5A8( ctx, obj );
            } else if ( obj->anim.frame == 107 ) {
                func_8017C610( ctx, obj );
            } else if ( obj->anim.frame == 123 ) {
                // RULE-EXCEPTION: R30, n is the group's index, then the unit's slot: retail
                // loads the slot into the index's register (the 140 cue below does not)
                n = ctx->groups.ids[0];
                group = &ctx->groups.group[n];
                n = group->ids[0];
                target = &group->unit[n];
                func_8017C744( ctx, unit, target );
            }
        } else {
            if ( obj->anim.frame == 67 ) {
                func_8017C674( ctx, obj );
            } else if ( obj->anim.frame == 132 ) {
                func_8017C6DC( ctx, obj );
            } else if ( obj->anim.frame == 140 ) {
                group = &ctx->groups.group[ctx->groups.ids[0]];
                target = &group->unit[group->ids[0]];
                func_8017CB20( ctx, unit, target, &obj->view.trans );
                func_8017C744( ctx, unit, target );
            }
        }
    case 3:
    case 4:
        if ( obj->anim.flags & 0x1 ) {
            anim = D_8017D894[D_8017D8E4][unit->step - 1];
            if ( anim >= 0 ) {
                Btl_PlayAnim( ctx, 0xB, anim, 4 );
                unit->step++;
            } else {
                unit->step = 5;
            }
        }
        break;
    case 5:
        if ( D_8017D8E4 && obj->view.scale.vx != 0 ) {
            obj->view.scale.vx -= 0x1000;
            obj->view.scale.vy -= 0x1000;
            obj->view.scale.vz -= 0x1000;
        }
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
func_8017C4BC

Moves the camera eye over 30 frames, and puts the camera target 0x9C above the model
================
*/
void func_8017C4BC( btlCtx_t *ctx, btlObj_t *obj )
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
func_8017C544

Moves the camera eye and target over 32 frames
================
*/
void func_8017C544( btlCtx_t *ctx, btlObj_t *obj )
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
func_8017C5A8

Sets up the camera moves
================
*/
void func_8017C5A8( btlCtx_t *ctx, btlObj_t *obj )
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
func_8017C610

Sets up the camera moves
================
*/
void func_8017C610( btlCtx_t *ctx, btlObj_t *obj )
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
func_8017C674

Sets up the camera moves
================
*/
void func_8017C674( btlCtx_t *ctx, btlObj_t *obj )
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
func_8017C6DC

Sets up the camera moves
================
*/
void func_8017C6DC( btlCtx_t *ctx, btlObj_t *obj )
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

/*
================
func_8017C744

Starts effect 0x5F1 on target (one entry of kind 0 at its place plus its offset, x and y
cleared, 16 frames left; the effect's timer 0x78), clears the colour D_8017D8E8 and fades the
screen to (0x80, 0, 0) over 0x40 frames
================
*/
s32 func_8017C744( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 1; i++ ) {
        entries[i].flags = 0;
        entries[i].unk_1 = 0;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
        entries[i].move.from.vx = 0;
        entries[i].move.from.vy = 0;
        entries[i].move.left = 0x10;
    }
    id = Btl_StartUpperEffect( ctx, 0x5F1, 1, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x78;
    }
    D_8017D8E8.unk_0 = D_8017D8E8.unk_4 = D_8017D8E8.unk_8 = 0;
    Btl_SetFieldColor( ctx, 0x80, 0, 0, 0x40, 0 );
    return 0;
}

/*
================
func_8017C874

Starts effect 0x65 1 time(s), four frames apart: 4 entries of kind 0x6A at pos
================
*/
s32 func_8017C874( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        entries[i].flags = 0;
        entries[i].unk_1 = 0x6A;
        entries[i].move.from.vx = pos->vx;
        entries[i].move.from.vy = pos->vy;
        entries[i].move.from.vz = pos->vz;
    }
    for ( i = 0; i < 1; i++ ) {
        id = Btl_StartUpperEffect( ctx, 0x65, 4, entries );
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
func_8017C960

Effect handler: turns the view to (0, 0x7D0, 0) and raises the red of D_8017D8E8 by 0x40 a
frame up to 0x1000 (Btl_SetLightColor); while its timer runs, on every other frame starts
func_8017C874 at a random place around the first entry's start (x and z within its spread
unk_4.unk_4, which then grows by 0x10); then the record ends, takes one from btlEffectsLeft and
starts func_8017D3CC at that start
================
*/
void func_8017C960( btlCtx_t *ctx, btlEffect_t *rec )
{
    // R36: declared, unused; EU (cdk) keeps the same 0x40 (make eucheck: source)
    btlEffectEntry_t entry;
    btlMove_t *move = &rec->entries[0].move;
    VECTOR pos;
    s32 d;

    pos.vx = 0;
    pos.vy = 0x7D0;
    pos.vz = 0;
    // BUG: passes &pos where Btl_PlaceLight (6824C) takes the VECTOR by value: main's callers
    // pass the four words in a1-a3 and at sp+0x10, retail here passes a1 = sp+0x60 (the
    // callee stores the address as vx and a2, a3, sp+0x10 as vy..pad). As cdgd00's
    // func_8017C01C.
    // RULE-EXCEPTION: R25, the overlay called it without 6824C's prototype (the bytes: a1 = &pos,
    // nothing in a2, a3, sp+0x10)
    Btl_PlaceLight( ctx, &pos );
    if ( D_8017D8E8.unk_0 < 0x1000 ) {
        D_8017D8E8.unk_0 += 0x40;
    }
    Btl_SetLightColor( ctx, D_8017D8E8.unk_0, D_8017D8E8.unk_4, D_8017D8E8.unk_8, 0, 0, 2 );
    if ( rec->timer != 0 ) {
        if ( !( rec->timer & 1 ) ) {
            move->pos.vx = move->from.vx + ( ( rand() % move->left - move->left / 2 ) << 8 );
            d = rand() % move->left - move->left / 2;
            move->pos.vy = move->from.vy;
            move->pos.vz = move->from.vz + ( d << 8 );
            func_8017C874( ctx, &move->pos );
            move->left += 0x10;
        }
        rec->timer--;
    } else {
        rec->step = 0;
        btlEffectsLeft--;
        func_8017D3CC( ctx, &move->from );
    }
}

/*
================
func_8017CB20

Starts effect 0x5F2 on target: one entry of kind 0x61 at its place plus its offset, with x and
y then cleared
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit). pos is not read: func_8017C01C passes it (the (ctx, unit, target, pos)
// starters of the guardian overlays, as cdgd18's)
s32 func_8017CB20( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target,
                   VECTOR *pos )
{
    btlEffectEntry_t entry;
    s32 id;

    entry.flags = 2;
    entry.unk_1 = 0x61;
    entry.move.from = Btl_GetUnitMove( target )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( target ) );
    entry.move.from.vx = 0;
    entry.move.from.vy = 0;
    id = Btl_StartUpperEffect( ctx, 0x5F2, 1, &entry );
    if ( id >= 0 ) {
        btlEffectArgs[id].target = target;
    }
}

/*
================
func_8017CBDC

Effect handler. Step 1: shows each entry's model (flags 0x1, 0x20), placed, white, and runs
Btl_PlayAnim on the record target's Btl_GetUnitObjId id. Step 2: each model, coloured (0x8),
spins by 0x10 a frame and fades by one a frame until its colour is gone, then is dropped; the
record ends when no entry is left, and takes one from btlEffectsLeft
================
*/
void func_8017CBDC( btlCtx_t *ctx, btlEffect_t *rec )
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
                model->flags |= 0x20;
                Btl_PlaceView( move, &model->view );
                model->unk_6C[0] = 0x80;
                model->unk_6C[1] = 0x80;
                model->unk_6C[2] = 0x80;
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
                model->flags |= 0x8;
                model->unk_6C[0]--;
                model->unk_6C[1]--;
                model->unk_6C[2]--;
                if ( model->unk_6C[2] != 0 ) {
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
func_8017CE9C

Starts effect 0x62C four times, four frames apart: 16 entries of kind 0x35 or 0x53 (at
random) at pos, raised by 0x1C2 and moved 0xA forward; the records' btlEffectArgs word unk_C
is 4
================
*/
s32 func_8017CE9C( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 4;
        entries[i].unk_1 = ( rand() & 1 ) ? 0x53 : 0x35;
        entries[i].move.from.vx = pos->vx << 8;
        entries[i].move.from.vy = ( pos->vy - 0x1C2 ) << 8;
        entries[i].move.from.vz = ( pos->vz + 0xA ) << 8;
    }
    for ( i = 0; i < 4; i++ ) {
        id = Btl_StartUpperEffect( ctx, 0x62C, 16, entries );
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
func_8017CFC8

Effect handler. Step 1, after the record's delay: the record moves on; an entry with a model
turns it on (Btl_SetModel, flag 0x1) and places it, one with an object shows it (kind unk_1, 1)
at the record's btlEffectArgs size unk_C and moves it from its place to a random point, times
the entry's number, in 12..43 frames: up to 7 units either way in x, 0..31 units in +y and
0..15 units in +z (cdgd15's func_8017D46C scatters all three axes both ways). Step 2: the models go when the record's timer runs out; each object moves and
shrinks with its frames left and goes once its move ends; the record ends when nothing is
left, and takes one from btlEffectsLeft (as cdgd15's func_8017D46C)
================
*/
void func_8017CFC8( btlCtx_t *ctx, btlEffect_t *rec )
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

/*
================
func_8017D3CC

Starts effect 0x62D: four entries of kinds 0x4A..0x4D at pos, turning one way and the other;
the effect's timer 8
================
*/
s32 func_8017D3CC( btlCtx_t *ctx, VECTOR *pos )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 4; i++ ) {
        entries[i].flags = 2;
        entries[i].unk_1 = i + 0x4A;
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
    id = Btl_StartUpperEffect( ctx, 0x62D, 4, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 8;
    }
    return 0;
}

/*
================
func_8017D49C

Effect handler. Step 1: the record moves on and each entry with a model turns it on
(Btl_SetModel, flag 0x1) at its place at scale 0, red 8, and gives the entry the record's
unk_6 as its count. Steps 2 and 3: each model turns by unk_4.unk_8 and grows (0x2AA wide,
0x200 high); its count moves by unk_6. In step 2 its lit colours move by unk_6 too, and a
count reaching 0x80 holds them at 0x80; in step 3 the model shrinks in height by 0x400 and
sinks by unk_4.unk_4 * 0xC00, and a count reaching 0 drops it. When nothing is left step 2
moves on to step 3 with unk_6 negated, and step 3 ends the record and takes one from
btlEffectsLeft
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit, so a delay slot stays empty; as cdgd18's func_8017C760)
s32 func_8017D49C( btlCtx_t *ctx, btlEffect_t *rec )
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
                move = &entry->move;
                model->flags |= 0x1;
                Btl_PlaceView( move, &model->view );
                model->view.scale.vx = model->view.scale.vy = model->view.scale.vz = 0;
                model->flags |= 0x8;
                model->unk_6C[0] = 8;
                model->unk_6C[1] = model->unk_6C[2] = 0;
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
                    if ( model->unk_6C[0] ) {
                        model->unk_6C[0] += rec->timer;
                    }
                    if ( model->unk_6C[1] ) {
                        model->unk_6C[1] += rec->timer;
                    }
                    if ( model->unk_6C[2] ) {
                        model->unk_6C[2] += rec->timer;
                    }
                }
                model->flags |= 0x8;
                if ( rec->step == 2 ) {
                    if ( move->frames >= 0x80 ) {
                        if ( model->unk_6C[0] ) {
                            model->unk_6C[0] = 0x80;
                        }
                        if ( model->unk_6C[1] ) {
                            model->unk_6C[1] = 0x80;
                        }
                        if ( model->unk_6C[2] ) {
                            model->unk_6C[2] = 0x80;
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
                        model->unk_6C[0] = model->unk_6C[1] = model->unk_6C[2] = 0;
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
