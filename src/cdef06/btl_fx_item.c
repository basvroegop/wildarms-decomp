// btl_fx_item.c -- the effects of the items used in battle: the berries, Magic Carrot, Revive
// Fruit, Full Revive, the cures (Antidote .. Light Shroom), Nectar, Ambrosia and Bullet Clip
// (itemNames 0-13, 15, 16, 25) (BIN\CDEF.BIN entry 6, loaded at 0x8017C000). All names are invented
// (R7): the items' own names come from main's tables, the other names say what the code does. Map
// and evidence: reports/overlays.md, section 4.
// Text at offset 0x0 of the overlay, formerly 0.c; the file name is invented (R7).

#include "common.h"
#include "cdef06/btl_fx_item.h"

#include <rand.h>

/* ===== The shared effects ===== */

/*
================
Btl_SpawnHeal

Starts FXKIND_HEAL on unit: 16 sprites gfxId that circle over it and sink to the ground, each two
frames after the one before; timer < 0: without the sparks they leave
================
*/
s32 Btl_SpawnHeal( btlCtx_t *ctx, btlUnit_t *unit, s32 gfxId, s32 timer )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 n;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = gfxId;
        entries[i].arg = 0;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
        entries[i].move.from.vy -= 0x800 + Btl_GetUnitHeight( unit );
        entries[i].move.left = i * 2;
    }
    n = Btl_StartUpperEffect( ctx, FXKIND_HEAL, 16, entries );
    if ( n >= 0 ) {
        effect = &btlEffects[n];
        effect->timer = timer;
        effect->entries[0].move.to.vz = 0;
        effect->entries[0].move.ease = Btl_GetUnitRadius( unit ) / 256;
    }
    return 0;
}

/*
================
Btl_SpawnGather

Starts FXKIND_GATHER count times on unit, four frames apart: 16 sprites gfxId of the size scale
that fly together to its place
================
*/
s32 Btl_SpawnGather( btlCtx_t *ctx, btlUnit_t *unit, s32 gfxId, s32 count, s32 scale )
{
    btlEffectEntry_t entries[16];
    btlEffect_t *effect;
    s32 i;
    s32 id;

    for ( i = 0; i < 16; i++ ) {
        entries[i].flags = 4;
        entries[i].gfxId = gfxId;
        entries[i].move.from = Btl_GetUnitMove( unit )->pos;
        Btl_AddPos( &entries[i].move.from, Btl_GetUnitOffset( unit ) );
    }
    for ( i = 0; i < count; i++ ) {
        id = Btl_StartUpperEffect( ctx, FXKIND_GATHER, 16, entries );
        if ( id >= 0 ) {
            effect = &btlEffects[id];
            effect->timer = i * 4;
            btlEffectArgs[id].arg = scale;
        }
    }
    return 0;
}

/* ===== The items' effects ===== */

/*
================
Btl_FxHealBerry

The item "Heal Berry" (btl_itemcmd's Btl_ItemCmdHealBerry): the healing sprites 0x15
(Btl_SpawnHeal)
================
*/
void Btl_FxHealBerry( btlCtx_t *ctx, btlUnit_t *target )
{
    Btl_SpawnHeal( ctx, target, 0x15, 0 );
}

/*
================
Btl_FxPotionBerry

The item "Potion Berry" (btl_itemcmd's Btl_ItemCmdPotionBerry): the healing sprites 0x17 without
sparks (Btl_SpawnHeal)
================
*/
void Btl_FxPotionBerry( btlCtx_t *ctx, btlUnit_t *target )
{
    Btl_SpawnHeal( ctx, target, 0x17, -1 );
}

/*
================
Btl_FxMegaBerry

The item "Mega Berry" (btl_itemcmd's Btl_ItemCmdMegaBerry): the healing sprites 0x58 without sparks
(Btl_SpawnHeal)
================
*/
void Btl_FxMegaBerry( btlCtx_t *ctx, btlUnit_t *target )
{
    Btl_SpawnHeal( ctx, target, 0x58, -1 );
}

/*
================
Btl_FxMagicCarrot

The item "Magic Carrot" (btl_itemcmd's Btl_ItemCmdMagicCarrot): sprites 0x58 that fly together to
target (Btl_SpawnGather)
================
*/
void Btl_FxMagicCarrot( btlCtx_t *ctx, btlUnit_t *target )
{
    Btl_SpawnGather( ctx, target, 0x58, 1, 4 );
}

/*
================
Btl_SpawnRevive

Starts FXKIND_REVIVE on unit: 16 sprites (0x3B) in a circle on the ground as wide as unit, that
rise one after the other; timer is not read by the handler
================
*/
void Btl_SpawnRevive( btlCtx_t *ctx, btlUnit_t *unit, s16 timer )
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
    id = Btl_StartUpperEffect( ctx, FXKIND_REVIVE, 16, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = timer;
        btlEffectArgs[id].unit = unit;
        btlEffectArgs[id].arg = Btl_SizeKindRadius( Btl_GetUnitSizeKind( unit ) ) / 256;
    }
}

/*
================
Btl_FxReviveFruit

The item "Revive Fruit" (btl_itemcmd's Btl_ItemCmdReviveFruit): Btl_SpawnRevive
================
*/
void Btl_FxReviveFruit( btlCtx_t *ctx, btlUnit_t *target )
{
    Btl_SpawnRevive( ctx, target, 0 );
}

/*
================
Btl_FxFullRevive

The item "Full Revive" (btl_itemcmd's Btl_ItemCmdFullRevive): eight sparkling sprites (0x3D) all
over target after 0x60 frames (FXKIND_SPARKLE), and Btl_SpawnRevive
================
*/
void Btl_FxFullRevive( btlCtx_t *ctx, btlUnit_t *target )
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
    id = Btl_StartUpperEffect( ctx, FXKIND_SPARKLE, 8, entries );
    if ( id >= 0 ) {
        effect = &btlEffects[id];
        effect->timer = 0x60;
        btlEffectArgs[id].arg = Btl_SizeKindRadius( Btl_GetUnitSizeKind( target ) ) / 2560;
        btlEffectArgs[id].arg2 = Btl_GetUnitHeight( target ) / 2560;
    }
    Btl_SpawnRevive( ctx, target, 0 );
}

/*
================
Btl_FxCure

The items that cure an ailment (btl_itemcmd's Btl_ItemCmdCure, ITEM_ANTIDOTE on: "Antidote",
"Medicine", "Violet Rose", "Heat Salve", "Pin Wheel", "Toy Hammer", "Holy Symbol", "Light Shroom"):
the healing sprites of the item (cureSprites)
================
*/
void Btl_FxCure( btlCtx_t *ctx, btlUnit_t *target, s32 item )
{
    Btl_SpawnHeal( ctx, target, cureSprites[item - ITEM_ANTIDOTE], 0 );
}

/*
================
Btl_FxNectar

The items "Nectar" and "Ambrosia" (btl_itemcmd's Btl_ItemCmdNectar): the healing sprites of the
item (cureSprites, whose last two are theirs: item id 14 has no sprite)
================
*/
void Btl_FxNectar( btlCtx_t *ctx, btlUnit_t *target, s32 item )
{
    Btl_SpawnHeal( ctx, target, cureSprites[item - 7], 0 );
}

/*
================
Btl_FxSheriffWhop

The item "Sheriff Whop" (btl_itemcmd's Btl_ItemCmdSheriffWhop): nothing. The item's action files
name no overlay, so main calls it in whichever overlay is loaded
================
*/
void Btl_FxSheriffWhop( void )
{
}

/*
================
Btl_FxBulletClip

The item "Bullet Clip" (btl_itemcmd's Btl_ItemCmdBulletClip): 12 sprites (0x40) in a circle around
unit that close in on it, each a frame after the one before (FXKIND_BULLET_CLIP); the timer is the
record's own number
================
*/
s32 Btl_FxBulletClip( btlCtx_t *ctx, btlUnit_t *unit )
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
    n = Btl_StartUpperEffect( ctx, FXKIND_BULLET_CLIP, 12, entries );
    if ( n >= 0 ) {
        effect = &btlEffects[n];
        effect->timer = n;
        effect->entries[0].move.to.vz = 0x100;
        effect->entries[0].move.ease = Btl_GetUnitRadius( unit ) / 256;
        btlEffectArgs[n].unit = unit;
    }
    return 0;
}

/* ===== Their handlers ===== */

/*
================
Btl_EffectHeal

The handler of FXKIND_HEAL (the berries, the cures, "Nectar" and "Ambrosia"). Step 1: the record
moves on and each entry shows its object (gfxId, 1) on a circle around its place: angle i * 0x1000
/ n (to.vy) at the first entry's radius (to.vz), Btl_CircleMoveXZ; the back colour goes to 0x40 and
the light to the first entry's place. Step 2: each entry whose object plays widens its radius by 4
a frame up to the first entry's move.ease, then waits out its frames; then it sinks by 0x600 a
frame to the ground, where its object stops, and one entry picked at random leaves a plain effect
of the next sprite (gfxId + 1) at its place (while the record's timer is not negative). The light
follows the first entry still playing; the record ends when none is left, takes one from
btlEffectsLeft, is freed (Btl_FreeEffectObjs) and the light goes back. B2 holds for the unused 0x40
(cdef06 Btl_EffectBulletClip's burst). cdef07 and cdef10 have byte twins of it
================
*/
void Btl_EffectHeal( btlCtx_t *ctx, btlEffect_t *rec )
{
    // cdef06 Btl_EffectBulletClip uses it at sp+0x10, the same slot among its locals (here sp+0x20,
    // above the outgoing arguments). R36: declared, unused
    btlEffectEntry_t burst;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    s32 i;
    s32 angle;
    s32 step;
    s32 live;
    s32 pick;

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
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
        Btl_SetLightColor( ctx, 0x40, 0x40, 0x40, 0, 0, LIGHTF_BACK );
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
            Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
            Btl_ReturnLight( ctx, 0x20 );
        }
    }
}

/*
================
Btl_EffectBulletClip

The handler of FXKIND_BULLET_CLIP ("Bullet Clip"). Step 1: the record moves on and each entry shows
its object (kind gfxId, 0) on a circle around its place: angle i * 0x1000 / n (to.vy) at the first
entry's radius (to.vz), Btl_CircleMoveXZ. Step 2: each entry waits out its frames, then lets its
object play (anim.shown) and pulls its radius in by 0x20 a frame down to the first entry's
move.ease; once every radius is in, the record moves on and starts a plain effect (0x41) at the
unit's place 0x1000 above it plus its height, 60 frames later. Step 3: each radius shrinks by 4 to
0; the record ends when every one is 0, takes one from btlEffectsLeft and is freed
(Btl_FreeEffectObjs)
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail keeps $v0
// live at the exit)
s32 Btl_EffectBulletClip( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t burst;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    btlUnit_t *unit;
    s32 i;
    s32 angle;
    s32 step;
    s32 live;
    s32 id;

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
Btl_EffectGather

The handler of FXKIND_GATHER (named for what it does; "Magic Carrot"): sprites that fly together to
a place and shrink. Step 1, after the record's delay: the record moves on; an entry with a model
turns it on (Btl_SetModel, MDLF_SHOWN) and places it, one with an object shows it (gfxId, 1) at the
size arg of the record's btlEffectArgs and moves it to its place from a random point up to 7 units
off on each axis, times the entry's number, in 12..43 frames; the back colour lightBackColor starts
at 0x20 and the light goes to the first entry's place (at height 0). Step 2: the models go when the
record's timer runs out; each object moves and shrinks with its frames left and goes once its move
ends; while something is left the back colour grows by one up to 0x80, else the record ends, and
once btlEffectsLeft runs out the light goes back. cdef07 and cdef10 have byte twins of it
================
*/
void Btl_EffectGather( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR center;
    VECTOR pos;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlEffectEntry_t *entry;
    s32 i;
    s32 r;
    s32 m;
    s32 n;
    s32 more;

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
        lightBackColor.r = lightBackColor.g = lightBackColor.b = 0x20;
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
        Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b, 0, 0,
                           LIGHTF_BACK );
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
            if ( lightBackColor.r < 0x80 ) {
                lightBackColor.r++;
                lightBackColor.g++;
                lightBackColor.b++;
                Btl_SetLightColor( ctx, lightBackColor.r, lightBackColor.g, lightBackColor.b, 0, 0,
                                   LIGHTF_BACK );
            }
            pos = rec->entries[0].move.to;
            pos.vy = 0;
            Btl_PlaceLight( ctx, pos );
        } else {
            rec->step = 0;
            if ( --btlEffectsLeft <= 0 ) {
                btlEffectsLeft = 0;
                Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
                Btl_ReturnLight( ctx, 0x20 );
            }
        }
    }
}

INCLUDE_ASM("asm/cdef06/nonmatchings/btl_fx_item", Btl_EffectRevive);
#ifdef NON_MATCHING
/*
================
Btl_EffectRevive

The handler of FXKIND_REVIVE ("Revive Fruit", "Full Revive"). Step 1: the record moves on; the
entries' objects show (gfxId, 1) on a circle (Btl_CircleMoveXZ, angle i * 0x1000 / n, radius arg of
the record's btlEffectArgs) on the ground, each to rise from its place to height -0x9600 in 32
frames, started after 4 * k frames in a shuffled order k; the field darkens, the back colour goes
to 0x20, the light to the first entry's end and the unit's object takes colour mode 5
(Btl_SetObjTint). Step 2: each entry counts down, then moves and leaves a plain effect (0x3C) at
its place every eighth frame; once its frames run out it goes; the record ends when no entry is
left, takes one from btlEffectsLeft and the colours go back
NON_MATCHING: 47 of 338 words off after alignment (EU 82), frame and registers as retail. Lane 142
found what was missing: the shuffle's second index and live are one variable (retail keeps both in
$s3, which gives the frame and the spilled step), move->left takes move->frames in one expression,
and every access goes through move. Two walls are left:
1. Step 1's loop: the source below reads as retail does, but CSE turns every access through move into
entry's own addresses, which it cannot do when two paths join between move's assignment and the
stores: with a conditional there EU is exact in this loop. No such conditional is known. With move
taken from Btl_CircleMoveXZ's result the loop is 3 instructions off, but retail passes that result
on without keeping it
2. The head: retail sets entry, angle and i after the division, which needs one more instruction after
it when GCC schedules the block. With the count read into i first (i = rec->count) the order is
right, but then the count sits in $s1 instead of $v1
Also group B: retail's frame has 16 bytes at sp+0x20, below pos (sp+0x30), that nothing touches (the
unused VECTOR here); Btl_EffectGather has its center VECTOR (written, never read) at the same offset
Excluded: move set at the loop top, in the for header, twice; every order of the head
================
*/
void Btl_EffectRevive( btlCtx_t *ctx, btlEffect_t *rec )
{
    VECTOR center;     // group B: the unused 16 bytes of retail's frame
    VECTOR pos;
    s16 order[16];
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlUnit_t *unit = btlEffectArgs[rec - btlEffects].unit;
    btlEffectEntry_t *entry;
    btlMove_t *move;
    s32 i;
    s32 a;
    s32 t;
    s32 angle;
    s32 step;
    s32 live;

    switch ( rec->step ) {
    case 1:
        rec->step++;
        step = 0x1000 / rec->count;
        entry = rec->entries;
        angle = 0;
        for ( i = 15; i >= 0; i-- ) {
            order[i] = i;
        }
        for ( i = 0; i < 16; i++ ) {
            a = rand() % 16;
            live = rand() % 16;
            t = order[a];
            order[a] = order[live];
            order[live] = t;
        }
        for ( i = 0; i < rec->count; i++, entry++, angle += step ) {
            if ( ( entry->flags & 0x1 ) && !Btl_GetEntryObj( entry, &model, &obj ) ) {
                Btl_StartEntryAnim( entry, obj, entry->gfxId, 1 );
                move = &entry->move;
                Btl_PlaceView( Btl_CircleMoveXZ( move, angle,
                                              btlEffectArgs[rec - btlEffects].arg ),
                               &obj->view );
                move->from = move->pos;
                move->to = move->pos;
                move->to.vy = -0x9600;
                move->left = order[i] * 4 + ( move->frames = 32 );
            }
        }
        Btl_SetFieldColor( ctx, 0x20, 0x20, 0x20, 0x20, 0 );
        Btl_SetLightColor( ctx, 0x2000, 0x2000, 0x2000, 0, 0, LIGHTF_COLOR );
        Btl_SetLightColor( ctx, 0x20, 0x20, 0x20, 0, 0, LIGHTF_BACK );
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
                    if ( move->left > 0 ) {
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
            Btl_ReturnLightColor( ctx, 0x20, LIGHTF_COLOR | LIGHTF_BACK );
            Btl_ReturnLight( ctx, 0x20 );
            Btl_ReturnFieldColor( ctx, 0x20 );
        }
        break;
    }
}
#endif

/*
================
Btl_EffectSparkle

The handler of FXKIND_SPARKLE (named for what it does; "Full Revive"): sprites that sparkle one
after the other all over the unit. Step 1, after the record's delay: shows each entry's object
(gfxId, 1), moves it by a random amount within the ranges of the record's btlEffectArgs (arg
across, arg2 up and down, in 10-unit steps) and hides it for i * 4 + 1 frames. Step 2: each entry
counts down, then lets its object play twice (anim.shown, anim.loops 2) and goes once it has
stopped; the record ends when no entry is left, and takes one from btlEffectsLeft. cdef10 has a
byte twin of it
================
*/
void Btl_EffectSparkle( btlCtx_t *ctx, btlEffect_t *rec )
{
    btlEffectEntry_t *entry;
    btlModel_t *model;
    btlAnimObj_t *obj;
    btlMove_t *move;
    s32 i;
    s32 n;
    s32 d;
    s32 live;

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
