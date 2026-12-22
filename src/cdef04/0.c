// 0.c -- BIN\CDEF.BIN entry 4, a battle effect overlay; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdef04/0.h"

/*
================
func_8017C000

Starts effect 0x12C on target: five entries (flags 0x1C) of kind 0x54, the last of kind 0x56;
the record keeps target and the words 0x55 (unk_C) and 0x57 (unk_10)
================
*/
s32 func_8017C000( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[5];
    s32 i;
    s32 id;

    for ( i = 0; i < 5; i++ ) {
        entries[i].flags = 0x1C;
        entries[i].gfxId = ( i != 4 ) ? 0x54 : 0x56;
    }
    id = Btl_StartUpperEffect( ctx, 0x12C, 5, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].arg = 0x55;
        btlEffectArgs[id].target = target;
        btlEffectArgs[id].arg2 = 0x57;
    }
    return 0;
}

/*
================
func_8017C0B4

Starts effect 0x12C on target: five entries (flags 0x1C) of kind 0x54, the last of kind 0x94;
the record keeps target and the words 0x95 (unk_C) and 0x94 (unk_10)
================
*/
s32 func_8017C0B4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[5];
    s32 i;
    s32 id;

    for ( i = 0; i < 5; i++ ) {
        entries[i].flags = 0x1C;
        entries[i].gfxId = ( i != 4 ) ? 0x54 : 0x94;
    }
    id = Btl_StartUpperEffect( ctx, 0x12C, 5, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].arg = 0x95;
        btlEffectArgs[id].target = target;
        btlEffectArgs[id].arg2 = 0x94;
    }
    return 0;
}

/*
================
func_8017C168

Command callback that does nothing
================
*/
s32 func_8017C168( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    return 0;
}

/*
================
func_8017C170

Starts effect 0x12E on unit: one entry of kind 0x58 at its place plus its offset, 64 frames,
sized by its Btl_SizeKindRadius value and its height; sound 5
================
*/
s32 func_8017C170( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entry;

    entry.flags = 4;
    entry.gfxId = 0x58;
    entry.move.from = Btl_GetUnitMove( unit )->pos;
    Btl_AddPos( &entry.move.from, Btl_GetUnitOffset( unit ) );
    entry.move.to.vx = Btl_SizeKindRadius( Btl_GetUnitSizeKind( unit ) );
    entry.move.to.vz = entry.move.to.vx / 256;
    entry.move.left = 0x40;
    entry.move.frames = ( Btl_GetUnitHeight( unit ) + 0xA00 ) / 64;
    entry.move.ease = entry.move.to.vx / 64;
    Btl_StartUpperEffect( ctx, 0x12E, 1, &entry );
    Snd_Play( 5 );
    return 0;
}

/*
================
func_8017C270

Effect handler. Step 1: the record moves on; each entry shows its object (kind unk_1, flag 0
for entry 4) and moves 32 frames from the target's screen position (Btl_GetUnitObj) plus its
offset (D_8017CA40/D_8017CA4C) to the position itself, with the object's scale
D_8017CA58/D_8017CA64. Step 2: the entries step, their scales shrink by D_8017CA70/D_8017CA7C;
on every even frame above 2 (not entry 4) a burst of kind 0x64 starts at the entry's place with
the entry's scale; the step ends when no entry has frames left. Step 3: the entries count their
frames back up to 32, showing model btlEffectArgs's unk_C (entry 4: unk_10), flag 1 on even
frames; then the record takes one from btlEffectsLeft and is freed (Btl_FreeEffectObjs)
================
*/
void func_8017C270( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t burst;
    btlModel_t              *model;
    btlAnimObj_t            *obj;
    btlModel_t              *partModel;
    btlAnimObj_t            *partObj;
    btlObj_t                *view;
    btlEffectEntry_t *entry;
    btlEffectEntry_t *part;
    btlMove_t        *move;
    s32                     x;
    s32                     y;
    s32                     i;
    s32                     j;
    s32                     id;
    s32                     live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        view = Btl_GetUnitObj( btlEffectArgs[rec - btlEffects].target );
        x = view->screen.xy.vx - 160;
        y = view->screen.xy.vy - 120;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, i != 4 );
                move = &entry->move;
                move->from.vx = x + D_8017CA40[i];
                move->from.vy = y + D_8017CA4C[i];
                move->from.vz = 0;
                move->to.vx = x;
                move->to.vy = y;
                move->to.vz = 0;
                move->pos = move->from;
                Btl_MulMovePos( move, 0x100 );
                Btl_PlaceView( move, &obj->view );
                obj->anim.scale.vx = D_8017CA58[i];
                obj->anim.scale.vy = D_8017CA64[i];
                move->frames = 0x20;
                move->left = 0x20;
            }
        }
        break;
    case 2:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_StepMove( move );
                Btl_MulMovePos( move, 0x100 );
                Btl_PlaceView( move, &obj->view );
                obj->anim.scale.vx -= D_8017CA70[i];
                obj->anim.scale.vy -= D_8017CA7C[i];
                if ( move->left >= 3 ) {
                    if ( i != 4 && !( move->left & 0x1 ) ) {
                        burst.flags = 0x1C;
                        burst.gfxId = entry->gfxId;
                        burst.move.from = move->pos;
                        id = Btl_StartUpperEffect( ctx, 0x64, 1, &burst );
                        if ( id >= 0 ) {
                            btlEffects[id].timer = 8;
                            part = btlEffects[id].entries;
                            for ( j = 0; j < btlEffects[id].count; j++, part++ ) {
                                if ( ( part->flags & 0x1 ) &&
                                     !Btl_GetEntryObj( part, &partModel, &partObj ) ) {
                                    partObj->anim.scale.vx = obj->anim.scale.vx;
                                    partObj->anim.scale.vy = obj->anim.scale.vy;
                                }
                            }
                        }
                    }
                    live++;
                } else {
                    move->left = 0;
                }
            }
        }
        if ( !live ) {
            rec->step++;
        }
        break;
    case 3:
        entry = rec->entries;
        live = 0;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                move = &entry->move;
                Btl_PlaceView( move, &obj->view );
                // RULE-EXCEPTION: R30, one local for the burst's record id (step 2) and the
                // entries' model id here: retail keeps both in $a2
                if ( i != 4 ) {
                    id = btlEffectArgs[rec - btlEffects].arg;
                } else {
                    id = btlEffectArgs[rec - btlEffects].arg2;
                }
                if ( !( move->left & 0x1 ) ) {
                    Btl_StartEntryAnim( entry, obj, id, 1 );
                } else {
                    Btl_StartEntryAnim( entry, obj, id, 0 );
                }
                if ( move->left < 0x20 ) {
                    move->left++;
                    live++;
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
func_8017C7F4

Effect handler. Step 1: the record moves on and each entry shows its object (kind unk_1, 1) at
angle 0 and its radius (unk_1C.vz) around its place (Btl_CircleMoveXZ). Step 2: each entry's
radius follows unk_1C.vx, which shrinks by unk_8 a frame (in 1/256), while its angle turns by
0x60 and its place sinks by unk_0; every fourth frame shows Btl_StartPlainEffect's kind 0, unk_1 at its
place; the record ends when every entry's frames are out, takes one from btlEffectsLeft and is freed
(Btl_FreeEffectObjs)
================
*/
void func_8017C7F4( btlCtx_t *ctx, btlEffect_t *rec )
{
    // cdef06 func_8017CB60 uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    btlEffectEntry_t burst;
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
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                entry->move.to.vy = 0;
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
                move->to.vy += 0x60;
                move->to.vx -= move->ease;
                move->to.vz = move->to.vx / 256;
                move->pos.vy -= move->frames;
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ),
                               &obj->view );
                if ( !( move->left & 3 ) ) {
                    Btl_StartPlainEffect( ctx, 0, entry->gfxId, move->pos, 0x7D00 );
                }
                if ( move->left > 0 ) {
                    move->left--;
                    live++;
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
