// btl_fx_force.c -- the effects of the Force commands ARM Lock On, Fury Shot and Mystic (the
// overlay is also loaded for Accelerator and Sonic Vision, which draw main's Btl_ForceRings)
// (BIN\CDEF.BIN entry 4, loaded at 0x8017C000). All names are invented (R7): the skills' own names
// come from main's tables, the other names say what the code does. Map and evidence:
// reports/overlays.md, section 4.
// Text at offset 0x0 of the overlay, formerly 0.c; the file name is invented (R7).

#include "common.h"
#include "cdef04/btl_fx_force.h"

/* ===== The Force commands' effects ===== */

/*
================
Btl_FxLockOn

Rudy's Force command "ARM Lock On" (btl_party's Btl_PartyAim, for each target): four marks (0x54)
that close in on target and a centre (0x56), then drawn as 0x55 and 0x57 (FXKIND_LOCK_ON)
================
*/
s32 Btl_FxLockOn( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[5];
    s32 i;
    s32 id;

    for ( i = 0; i < 5; i++ ) {
        entries[i].flags = 0x1C;
        entries[i].gfxId = ( i != 4 ) ? 0x54 : 0x56;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_LOCK_ON, 5, entries );
    if ( id >= 0 ) {
        btlEffectArgs[id].arg = 0x55;
        btlEffectArgs[id].target = target;
        btlEffectArgs[id].arg2 = 0x57;
    }
    return 0;
}

/*
================
Btl_FxFuryShot

Rudy's Force command "Fury Shot" (btl_party's Btl_PartyAim, for each target): Btl_FxLockOn with the
centre 0x94, then drawn as 0x95 and the centre as 0x94
================
*/
s32 Btl_FxFuryShot( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    btlEffectEntry_t entries[5];
    s32 i;
    s32 id;

    for ( i = 0; i < 5; i++ ) {
        entries[i].flags = 0x1C;
        entries[i].gfxId = ( i != 4 ) ? 0x54 : 0x94;
    }
    id = Btl_StartUpperEffect( ctx, FXKIND_LOCK_ON, 5, entries );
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

Command callback that does nothing. Main uses this address only for another overlay's effect
(cdef11's Btl_FxSaintHit, btl_spellcmd), so its role is open and it keeps its placeholder
================
*/
s32 func_8017C168( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    return 0;
}

/*
================
Btl_FxMystic

Cecilia's Force command "Mystic" (btl_party's Btl_PartyAim): one sprite (0x58) that spirals in and
up around unit for 64 frames, as wide and as high as unit (FXKIND_MYSTIC); sound 5
================
*/
s32 Btl_FxMystic( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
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
    Btl_StartUpperEffect( ctx, FXKIND_MYSTIC, 1, &entry );
    Snd_Play( 5 );
    return 0;
}

/* ===== Their handlers ===== */

/*
================
Btl_EffectLockOn

The handler of FXKIND_LOCK_ON ("ARM Lock On", "Fury Shot"), on the screen. Step 1: each entry gets
its sprite (the centre, entry 4, hidden) and 32 frames from beside the target's screen position
(lockOnFromX, lockOnFromY) to that position, as large as lockOnScaleX and lockOnScaleY say. Step 2:
the marks close in and shrink by lockOnShrinkX and lockOnShrinkY a frame; on even frames each
leaves a plain effect of its own size for 8 frames. Step 3: for 32 frames the sprites blink as arg
(the centre: arg2) of the record's btlEffectArgs; then the record takes one from btlEffectsLeft and
is freed (Btl_FreeEffectObjs)
================
*/
void Btl_EffectLockOn( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t burst;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlModel_t *partModel;
    btlAnimObj_t *partObj;
    btlObj_t *view;
    btlEffectEntry_t *entry;
    btlEffectEntry_t *part;
    btlMove_t *move;
    s32 x;
    s32 y;
    s32 i;
    s32 j;
    s32 id;
    s32 live;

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
                move->from.vx = x + lockOnFromX[i];
                move->from.vy = y + lockOnFromY[i];
                move->from.vz = 0;
                move->to.vx = x;
                move->to.vy = y;
                move->to.vz = 0;
                move->pos = move->from;
                Btl_MulMovePos( move, 0x100 );
                Btl_PlaceView( move, &obj->view );
                obj->anim.scale.vx = lockOnScaleX[i];
                obj->anim.scale.vy = lockOnScaleY[i];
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
                obj->anim.scale.vx -= lockOnShrinkX[i];
                obj->anim.scale.vy -= lockOnShrinkY[i];
                if ( move->left >= 3 ) {
                    if ( i != 4 && !( move->left & 0x1 ) ) {
                        burst.flags = 0x1C;
                        burst.gfxId = entry->gfxId;
                        burst.move.from = move->pos;
                        id = Btl_StartUpperEffect( ctx, FXKIND_PLAIN, 1, &burst );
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
Btl_EffectMystic

The handler of FXKIND_MYSTIC ("Mystic"). Step 1 shows each sprite on a circle around its place
(Btl_CircleMoveXZ). Step 2: the circle shrinks by move.ease a frame while the sprite goes round and
rises by move.frames, with a plain effect of its own animation every fourth frame. When the frames
are out the record takes one from btlEffectsLeft and is freed (Btl_FreeEffectObjs)
================
*/
void Btl_EffectMystic( btlCtx_t *ctx, btlEffect_t *rec )
{
    // cdef06 Btl_EffectBulletClip uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    btlEffectEntry_t burst;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    s32 i;
    s32 live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        entry = rec->entries;
        for ( i = 0; i < rec->count; i++, entry++ ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                entry->move.to.vy = 0;
                Btl_PlaceView( Btl_CircleMoveXZ( &entry->move, entry->move.to.vy,
                                                 entry->move.to.vz ), &obj->view );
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
                Btl_PlaceView( Btl_CircleMoveXZ( move, move->to.vy, move->to.vz ), &obj->view );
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
