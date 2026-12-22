// 0.c -- BIN\CDEF.BIN entry 6, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef06/0.h"

#include <rand.h>

/*
================
func_8017C000

Starts effect 0xC8 on unit: 16 entries of the given kind at the unit's place, raised by its
height, each starting two frames after the one before
================
*/
s32 func_8017C000( btlCtx_t *ctx, btlUnit_t *unit, s32 kind, s32 time )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 n;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = kind;
        entries[i].arg = 0;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        entries[i].move.from.vy -= 0x800 + Btl_GetUnitHeight( unit );
        entries[i].move.left = i * 2;
    }
    n = Btl_StartUpperEffect( ctx, 0xC8, 16, entries );
    if ( n >= 0 ) {
        effect = &btlEffects[n];
        effect->timer = time;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = Btl_GetUnitRadius( unit ) / 256;
    }
    return 0;
}

/*
================
func_8017C14C

Starts effect 0xCA count times on unit, four frames apart: 16 entries of the given kind at its
place plus its offset; the records' btlEffectArgs word unk_C is arg4
================
*/
s32 func_8017C14C( btlCtx_t *ctx, btlUnit_t *unit, s32 kind, s32 count, s32 arg4 )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = kind;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
    }
    for ( i = 0; i < count; i++ ) {
        id = Btl_StartUpperEffect( ctx, 0xCA, 16, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
            btlEffectArgs[id].arg = arg4;
        }
    }
    return 0;
}

/*
================
func_8017C290
================
*/
void func_8017C290( btlCtx_t *ctx, btlUnit_t *target )
{
    func_8017C000( ctx, target, 0x15, 0 );
}

/*
================
func_8017C2B4
================
*/
void func_8017C2B4( btlCtx_t *ctx, btlUnit_t *target )
{
    func_8017C000( ctx, target, 0x17, -1 );
}

/*
================
func_8017C2D8
================
*/
void func_8017C2D8( btlCtx_t *ctx, btlUnit_t *target )
{
    func_8017C000( ctx, target, 0x58, -1 );
}

/*
================
func_8017C2FC
================
*/
void func_8017C2FC( btlCtx_t *ctx, btlUnit_t *target )
{
    func_8017C14C( ctx, target, 0x58, 1, 4 );
}

/*
================
func_8017C328

Starts effect 0xCB on unit after time frames: 16 entries of kind 0x3B at its place plus its
offset, on the ground; the record keeps unit and its Btl_SizeKindRadius value
================
*/
void func_8017C328( btlCtx_t *ctx, btlUnit_t *unit, s16 time )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = 0x3B;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        entries[i].move.from.vy = 0;
    }
    id = Btl_StartUpperEffect( ctx, 0xCB, 16, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = time;
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].arg = Btl_SizeKindRadius( Btl_GetUnitSizeKind( unit ) ) / 256;
    }
}

/*
================
func_8017C474
================
*/
void func_8017C474( btlCtx_t *ctx, btlUnit_t *target )
{
    func_8017C328( ctx, target, 0 );
}

/*
================
func_8017C494

Starts effect 0xCC on target: eight entries of kind 0x3D at its place plus its offset, timer
0x60; the record keeps target's Btl_SizeKindRadius value and its height (Btl_GetUnitHeight), each
/ 2560; then func_8017C328 on target with time 0
================
*/
void func_8017C494( btlCtx_t *ctx, btlUnit_t *target )
{
    btlEffectEntry_t entries[8];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 8; i++ ) {
        entries[i].flags = 0;
        entries[i].gfxId = 0x3D;
        entries[i].move.from = Btl_GetUnitMove( target )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( target ) );
    }
    id = Btl_StartUpperEffect( ctx, 0xCC, 8, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x60;
        btlEffectArgs[id].arg = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 2560;
        btlEffectArgs[id].arg2 = Btl_GetUnitHeight( target ) / 2560;
    }
    func_8017C328( ctx, target, 0 );
}

/*
================
func_8017C5FC
================
*/
void func_8017C5FC( btlCtx_t *ctx, btlUnit_t *target, s32 arg2 )
{
    func_8017C000( ctx, target, D_8017DE34[arg2 - 6], 0 );
}

/*
================
func_8017C628
================
*/
void func_8017C628( btlCtx_t *ctx, btlUnit_t *target, s32 arg2 )
{
    func_8017C000( ctx, target, D_8017DE34[arg2 - 7], 0 );
}

void func_8017C654(void) {
}

/*
================
func_8017C65C

Starts effect 0xC9 on unit: 12 entries of kind 0x40 at its place plus its offset, each starting
a frame after the one before; the effect's timer is its own record number
================
*/
s32 func_8017C65C( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlEffectEntry_t entries[12];
    btlEffect_t *effect;
    s32 i;
    s32 n;

    for ( i = 0; i < 12; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = 0x40;
        entries[i].arg = 0;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        entries[i].move.left = i;
    }
    n = Btl_StartUpperEffect( ctx, 0xC9, 12, entries );
    if ( n >= 0 ) {
        effect = &btlEffects[n];
        effect->timer = n;
        effect->entries[0].move.to.vz = 0x100;
        effect->entries[0].move.ease = Btl_GetUnitRadius( unit ) / 256;
        btlEffectArgs[n].unit = unit;
    }
    return 0;
}

/*
================
func_8017C798

Effect handler. Step 1: the record moves on and each entry shows its object (kind unk_1, 1) on a
circle around its place: angle i * 0x1000 / n (unk_1C.vy) at the first entry's radius
(unk_1C.vz), Btl_CircleMoveXZ; the light goes to 0x40 and the camera looks at the first entry's
place. Step 2: each entry whose object plays widens its radius by 4 a frame up to the first
entry's unk_8, then waits out its frames; then it rises by 0x600 a frame to its place, where its
object stops, and one entry picked at random shows Btl_StartPlainEffect's kind 0, unk_1 + 1 at its place
(while the record's timer unk_6 is not negative). The camera follows the first entry still
playing; the record ends when none is left, takes one from btlEffectsLeft, is freed (Btl_FreeEffectObjs)
and the colours and view go back. B2 holds for the unused 0x40 (cdef06 func_8017CB60's burst).
cdef07 func_8017E128 and cdef10 func_8017DD8C are the same function
================
*/
void func_8017C798( btlCtx_t *ctx, btlEffect_t *rec )
{
    // cdef06 func_8017CB60 uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    btlEffectEntry_t burst;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;
    s32                     pick;

    if ( rec->step == 1 ) {
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                entry->move.to.vy = angle;
                entry->move.to.vz = rec->entries[0].move.to.vz;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                              entry->move.to.vz ),
                               &obj->view );
            }
        }
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, 0x40, 0x40, 0x40, 0, 0, 4 );
        Btl_StopLight( ctx );
        Btl_PlaceLight( ctx, rec->entries[0].move.pos );
    } else {
        entry = rec->entries;
        pick = rand() % rec->count;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                obj = &btlAnimObjs[entry->objId];
                if ( obj->anim.shown ) {
                    entry->move.to.vz += 4;
                    move = &entry->move;
                    if ( move->to.vz >= rec->entries[0].move.ease ) {
                        move->to.vz = rec->entries[0].move.ease;
                        if ( move->left != 0 ) {
                            move->left--;
                        } else {
                            if ( move->pos.vy < 0 ) {
                                move->pos.vy += 0x600;
                            } else {
                                obj->anim.shown = 0;
                            }
                            if ( i == pick && rec->timer >= 0 ) {
                                Btl_StartPlainEffect( ctx, 0, entry->gfxId + 1, move->pos, 0x7D00 );
                            }
                        }
                    }
                    Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, move->to.vy,
                                                  move->to.vz ),
                                   &obj->view );
                    live++;
                }
            }
        }
        if ( live ) {
            Btl_PlaceLight( ctx, rec->entries[rec->count - live].move.pos );
        } else {
            rec->step = 0;
            btlEffectsLeft--;
            Btl_FreeEffectObjs( rec );
            Btl_ReturnLightColor( ctx, 0x20, 6 );
            Btl_ReturnLight( ctx, 0x20 );
        }
    }
}

/*
================
func_8017CB60

Effect handler. Step 1: the record moves on and each entry shows its object (kind unk_1, 0) on a
circle around its place: angle i * 0x1000 / n (unk_1C.vy) at the first entry's radius
(unk_1C.vz), Btl_CircleMoveXZ. Step 2: each entry waits out its frames, then lets its object play
(unk_66) and pulls its radius in by 0x20 a frame down to the first entry's unk_8; once every
radius is in, the record moves on and starts effect 0x64 (kind 0x41) at the unit's place 0x1000
above it plus its height, 60 frames later. Step 3: each radius shrinks by 4 to 0; the record
ends when every one is 0, takes one from btlEffectsLeft and is freed (Btl_FreeEffectObjs)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 func_8017CB60( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t burst;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    btlUnit_t               *unit;
    s32                     i;
    s32                     angle;
    s32                     step;
    s32                     live;
    s32                     id;

    switch ( rec->step ) {
    case 1:
        entry = rec->entries;
        rec->step++;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 0 );
                entry->move.to.vy = angle;
                entry->move.to.vz = rec->entries[0].move.to.vz;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                              entry->move.to.vz ),
                               &obj->view );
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
                    if ( --move->left == 0 ) {
                        obj->anim.shown = 1;
                    }
                } else {
                    move->to.vz -= 0x20;
                    if ( move->to.vz <= rec->entries[0].move.ease ) {
                        move->to.vz = rec->entries[0].move.ease;
                    } else {
                        live++;
                    }
                }
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                               &obj->view );
            }
        }
        if ( !live ) {
            rec->step++;
            unit = btlEffectArgs[rec - btlEffects].unit;
            burst.flags = 4;
            burst.gfxId = 0x41;
            burst.move.from = Btl_GetUnitMove( unit )->pos;
            Btl_AddPos( &burst.move.from, Btl_GetUnitOffset( unit ) );
            burst.move.from.vy -= 0x1000 + Btl_GetUnitHeight( unit );
            id = Btl_StartUpperEffect( ctx, FXKIND_PLAIN, 1, &burst );
            if ( id >= 0 ) {
                btlEffects[id].timer = 60;
            }
        }
        break;
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                move->to.vz -= 4;
                if ( move->to.vz <= 0 ) {
                    move->to.vz = 0;
                } else {
                    live++;
                }
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                               &obj->view );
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
func_8017CF60

Effect handler. Step 1, after the record's delay: the record moves on; an entry with a model
turns it on (Btl_SetModel, flag 0x1) and places it, one with an object shows it (kind unk_1, 1)
at the record's btlEffectArgs size unk_C and moves it from its place to a random point up to 7
units off on each axis, times the entry's number, in 12..43 frames; the light D_8017DE54 starts
at 0x20 and the camera looks at the first entry's start (at height 0). Step 2: the models go
when the record's timer runs out; each object moves and shrinks with its frames left and goes
once its move ends; while something is left the light grows by one up to 0x80 and the camera
keeps looking, else the record ends, and once btlEffectsLeft runs out the colours go back
================
*/
void func_8017CF60( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR                  center;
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
        // R36: copied and never read, as retail (a dead store to the stack; func_8017D7F0 in
        // cdef00 has the same)
        center = rec->entries[0].move.pos;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( entry->flags & 0x1 ) {
                if ( Btl_GetEntryObj( entry, &model, &obj ) ) {
                    Btl_SetModel( entry->objId, entry->gfxId );
                    model->flags |= 0x1;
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
        D_8017DE54.r = D_8017DE54.g = D_8017DE54.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, D_8017DE54.r, D_8017DE54.g, D_8017DE54.b, 0, 0, 4 );
        Btl_StopLight( ctx );
        pos = rec->entries[0].move.to;
        pos.vy = 0;
        Btl_PlaceLight( ctx, pos );
    } else {
        // RULE-EXCEPTION: R30, n is the scatter offset in step 1 and the count of what is
        // left here: retail keeps both in one saved register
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
        if ( n ) {
            if ( D_8017DE54.r < 0x80 ) {
                D_8017DE54.r++;
                D_8017DE54.g++;
                D_8017DE54.b++;
                Btl_SetLightColor( ctx, D_8017DE54.r, D_8017DE54.g, D_8017DE54.b, 0, 0, 4 );
            }
            pos = rec->entries[0].move.to;
            pos.vy = 0;
            Btl_PlaceLight( ctx, pos );
        } else {
            rec->step = 0;
            if ( --btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                Btl_ReturnLightColor( ctx, 0x20, 6 );
                Btl_ReturnLight( ctx, 0x20 );
            }
        }
    }
}

INCLUDE_ASM("asm/cdef06/nonmatchings/0", func_8017D4F0);
#ifdef NON_MATCHING
/*
================
func_8017D4F0

Effect handler. Step 1: the record moves on; the entries' objects show (kind unk_1, 1) on a
circle (Btl_CircleMoveXZ, angle i * 0x1000 / n, radius the record's btlEffectArgs word unk_C), each
to rise from height -0x9600 to its place in 32 frames, started after 32 + 4 * k frames in a
shuffled order k; the screen fades from grey, the light goes to 0x20, the camera looks at the
first entry's start and the unit's object takes colour mode 5 (Btl_SetObjTint). Step 2: each
entry counts down, then moves and shows Btl_StartPlainEffect's kind 0, 0x3C at its place every 8th
frame; once its frames run out it goes; the record ends when no entry is left, takes one from
btlEffectsLeft and the colours go back
NON_MATCHING: first draft (315 words; frame 8 bytes short, registers). Also group B: retail's
frame has 16 bytes at sp+0x20, below pos (sp+0x30), that nothing touches (the unused VECTOR
here); func_8017CF60 has its center VECTOR (written, never read) at the same offset. Open:
retail spills the angle step (sp+0x68) and keeps unit in $fp. cdef07 func_8017EFC8 and cdef10
func_8017E154 are the same function
Lane 104: on opcodes only 8 of 336 differ; the rest is colouring. Retail reduces &entry->unk_4 in
the step-1 loop to its own register ($s2, +0x40 a pass; entry->unk_1 is -3($s2)) and copies it to
move ($s0) for the stores: one more register live over the loop, hence the step spill and unit in
$fp. Here CSE folds move = &entry->unk_4 into entry+N addresses (entry is the class leader), so
loop.c finds that giv not worth while. Tried, same or worse: move in step 1 (set before or after
Btl_StartEntryAnim, with or without move in step 2, block-scoped), &rec->unk_8[i] instead of entry++,
step before entry (EU's order)
================
*/
void func_8017D4F0( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR                  center;     // group B: the unused 16 bytes of retail's frame
    VECTOR                  pos;
    s16                     order[16];
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlUnit_t               *unit = btlEffectArgs[rec - btlEffects].unit;
    btlEffectEntry_t *entry;
    btlMove_t        *move;
    s32                     i;
    s32                     a;
    s32                     b;
    s32                     t;
    s32                     angle;
    s32                     step;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        angle = 0;
        step = 0x1000 / rec->count;
        for ( i = 15; i >= 0; i-- ) {
            order[i] = i;
        }
        for ( i = 0; i < 16; i++ ) {
            a = rand() % 16;
            b = rand() % 16;
            t = order[a];
            order[a] = order[b];
            order[b] = t;
        }
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, angle,
                                              btlEffectArgs[rec - btlEffects].arg ),
                               &obj->view );
                entry->move.from = entry->move.pos;
                entry->move.to = entry->move.pos;
                entry->move.to.vy = -0x9600;
                entry->move.frames = 32;
                entry->move.left = order[i] * 4 + 32;
            }
        }
        Btl_SetFieldColor( ctx, 0x20, 0x20, 0x20, 0x20, 0 );
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, 2 );
        Btl_SetLightColor( ctx, 0x20, 0x20, 0x20, 0, 0, 4 );
        Btl_StopLight( ctx );
        pos = rec->entries[0].move.to;
        Btl_PlaceLight( ctx, pos );
        Btl_SetObjTint( ctx, Btl_GetUnitObjId( unit ), 5, Btl_GetUnitSlot( unit ) );
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                if ( move->left != 0 ) {
                    if ( move->left <= 32 ) {
                        Btl_StepMove( move );
                        Btl_PlaceView( move, &obj->view );
                        if ( !( move->left & 7 ) ) {
                            Btl_StartPlainEffect( ctx, 0, 0x3C, move->pos, 0x7D00 );
                        }
                    } else {
                        move->left--;
                    }
                    if ( entry->move.left > 0 ) {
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
            Btl_SetObjTint( ctx, Btl_GetUnitObjId( unit ), 0, Btl_GetUnitSlot( unit ) );
            Btl_ReturnLightColor( ctx, 0x20, 6 );
            Btl_ReturnLight( ctx, 0x20 );
            Btl_ReturnFieldColor( ctx, 0x20 );
        }
        break;
    }
}
#endif

/*
================
func_8017DA38

Effect handler. Step 1 (after the record's delay): shows each entry's obj (kind unk_1, 1),
scatters it by a random amount in both directions within the record's btlEffectArgs ranges (unk_C
across, unk_10 up, in 10-unit steps), places it and starts it i * 4 + 1 frames later. Step 2:
counts each entry down, then lets its obj play (unk_66, unk_64 2) and drops the entry once it
has stopped; the record ends when no entry is left, and takes one from btlEffectsLeft. cdef10's
func_8017E69C is this function
================
*/
void func_8017DA38( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlMove_t        *move;
    s32                     i;
    s32                     n;
    s32                     d;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        if ( rec->timer > 0 ) {
            rec->timer--;
            break;
        }
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                n = rand() % btlEffectArgs[rec - btlEffects].arg * 5;
                if ( rand() & 1 ) {
                    d = n << 9;
                } else {
                    d = -( n << 9 );
                }
                move->pos.vx += d;
                n = rand() % btlEffectArgs[rec - btlEffects].arg * 5;
                if ( rand() & 1 ) {
                    d = n << 9;
                } else {
                    d = -( n << 9 );
                }
                move->pos.vz += d;
                n = rand() % btlEffectArgs[rec - btlEffects].arg2 * 5;
                if ( rand() & 1 ) {
                    d = n << 9;
                } else {
                    d = -( n << 9 );
                }
                move->pos.vy += d;
                Btl_PlaceView( &entry->move, &obj->view );
                obj->anim.shown = 0;
                move->left = i * 4 + 1;
            }
        }
        break;
    case 2:
        live = 0;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                if ( entry->move.left == 0 ) {
                    if ( obj->flags != 0 ) {
                        if ( obj->anim.shown == 0 ) {
                            entry->flags &= ~0x1;
                            obj->flags = 0;
                        } else {
                            live++;
                        }
                    }
                } else {
                    if ( --entry->move.left == 0 ) {
                        obj->anim.shown = 1;
                        obj->anim.entrySet = -1;
                        obj->anim.loops = 2;
                    }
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
