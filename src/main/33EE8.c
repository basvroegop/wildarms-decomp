// 33EE8.c -- the field's contact tests, items and spells, the field tools and the field script
// interpreter (placeholder unit name, R7; probably several source files, reports/units.md, 5)

#define PARTY_MENU_RING_AS_FIELDS /* decision N: see 472B0.h */
#define D_800D3048_AS_ARRAY     /* decision R: see 33EE8.h */
#include "common.h"
#include "main/main.h"

// BUG: this unit was compiled against a loose byte at partyMenuRing + 6 (the low byte of the
// record's sound field unk_6), not the record (decision N in AGENTS.md): retail reads and writes it
// with lbu/sb, which no access to the s16 member gives
extern u8               D_800D2E12;     // RULE-EXCEPTION: R2, decision N (see above)
// BUG: 2D704's ground value, declared here as a larger object of unknown size (decision R): this
// unit keeps its address in a register over the probes (Game_UseOcarina), which GCC 2.7 does only
// for an object that is not small data; 2D704 reaches the same u16 through $gp. US and EU exact
// with this view
extern u16              D_800D3048[];   // RULE-EXCEPTION: R2, decision R
#include <abs.h>
#include <memory.h>
#include <rand.h>

// this unit's .sdata
s32 D_800D2620 = 0;
s32 D_800D2624 = 0;
s16 D_800D2628 = 0;
s16 D_800D262A = 0;
s16 D_800D262C = 0;
s32 D_800D2630 = -1;
s32 D_800D2634 = -1;
s32 D_800D2638 = 0;
s32 D_800D263C = -1;
s32 D_800D2640 = 0;

s16 D_800D2E54;                     /* .sbss common: this unit reaches it through $gp */
s16 partySize;
s32 D_800D2E24;
s16 D_800D2F18;
s16 D_800D2F1A;
s16 D_800D2F1C;
s16 D_800D2F1E;
s16 D_800D2F24;
s16 D_800D2F26;
s16 D_800D2F2C;
s16 D_800D2F2E;
s16 D_800D2F34;
s16 D_800D2F36;
s16 D_800D2F38;
s16 D_800D2F6C;
s16 D_800D2F6E;
s16 currentRect;
s16 pendingStartCount;
s16 D_800D2E40;
u8 D_800D2D3C;
RECT *textBoxRects;
s32 D_800D2F0C;
s32 areaLeft;
s32 areaTop;
s32 D_800D2CC0;
s32 D_800D2CC8;
s32 areaRows;
s32 areaCols;
s32 textBoxColour;
s32 D_800D2FB8;
s16 D_800D2D50;
unk800D2D38_t *D_800D2D38;
u8 *D_800D2C80;
u8 *D_800D2C74;

/* ===== Field: bodies against the party leader and the actors ===== */

/* Collision of a moving body with the leader and the other actors, the world map's zoom towards
   nearby places, and which actor the leader touches */

/*
================
func_80044B08

Stops the move *dx, *dz of body (sets both to 0) when it would end inside the party leader's
extent on the same layer
================
*/
void func_80044B08( fldBody_t *body, s32 *dx, s32 *dz )
{
    s32 x;
    s32 z;
    s32 distX;
    s32 distZ;
    s32 w;
    s32 d;
    fldBody_t *leader;

    x = body->x + body->centreX + *dx;
    z = body->z + body->centreZ + *dz;
    leader = &gameState.leader->body;
    if ( body->layer == leader->layer ) {
        distX = x - ( leader->x + leader->centreX );
        if ( distX < 0 ) {
            distX = leader->x + leader->centreX - x;
        }
        distZ = z - ( leader->z + leader->centreZ );
        if ( distZ < 0 ) {
            distZ = leader->z + leader->centreZ - z;
        }
        w = ( body->width + leader->width ) / 2;
        d = ( body->depth + leader->depth ) / 2;
        if ( distX <= w && distZ <= d ) {
            if ( distX < w && distZ < d ) {
                *dx = 0;
                *dz = 0;
            }
        }
    }
}

/*
================
func_80044BF4

Moves body by *dx, *dz against the other actors (flag 2, one of 0x30001, none of 0x40000188,
and 0x2000 too without mask, kind on in D_8012D108.unk_40, the same layer). The player's body
slides along an actor it would end inside (none with actor flag 1, nor with 0x1000 while
D_800D2C50 bit 1 is set); any other body stops at the first one, which gets flag 0x10000000
as body does. *dx, *dz get the move left; 1 + the actor that stopped it, -1 when the player
was stopped, else 0
================
*/
s32 func_80044BF4( fldBody_t *body, s32 mask, s32 *dx, s32 *dz )
{
    fldActor_t *actor;
    fldBody_t *other;
    s32 result;
    s32 stopped;
    s32 moveX;
    s32 moveZ;
    s32 baseX;
    s32 baseZ;
    s32 x;
    s32 z;
    s32 n;
    s32 isPlayer;
    s32 layer;
    s32 w;
    s32 d;
    u16 *kinds;
    u32 flags;
    u32 actorFlags;
    s32 distX;
    s32 distZ;
    s32 absX;
    s32 absZ;
    s32 halfW;
    s32 halfD;
    s32 overX;
    s32 overZ;
    s32 push;
    s32 i;

    body->flags |= 0x10000000;
    result = 0;
    stopped = 0;
    if ( !( *dx | *dz ) ) {
        return 0;
    }
    moveX = *dx;
    moveZ = *dz;
    baseX = body->x + body->centreX;
    baseZ = body->z + body->centreZ;
    n = D_800D2D1C;
    isPlayer = body == &gameState.leader->body;
    layer = body->layer;
    w = body->width;
    d = body->depth;
    kinds = D_8012D108.unk_40;
    x = baseX + moveX;
    z = baseZ + moveZ;
    for ( actor = D_80120350, i = 0; i < n; i++, actor++ ) {
        if ( !( moveX | moveZ ) ) {
            break;
        }
        other = &actor->body;
        if ( body == other || layer != other->layer ) {
            continue;
        }
        flags = other->flags;
        if ( !( flags & 2 ) || !( flags & 0x30001 )
             || ( flags & ( mask ? 0x40000188 : 0x40002188 ) ) || !kinds[actor->def->unk_A] ) {
            continue;
        }
        actorFlags = actor->flags;
        if ( isPlayer ) {
            if ( ( actorFlags & 0x1000 ) && ( D_800D2C50 & 2 ) ) {
                continue;
            }
        } else if ( ( actorFlags & 1 ) && !( actorFlags & mask ) ) {
            continue;
        }
        distX = x - ( other->x + other->centreX );
        absX = distX < 0 ? -distX : distX;
        distZ = z - ( other->z + other->centreZ );
        absZ = distZ < 0 ? -distZ : distZ;
        halfW = ( w + other->width ) / 2;
        halfD = ( d + other->depth ) / 2;
        if ( absX <= halfW && absZ <= halfD && absX < halfW && absZ < halfD ) {
            if ( isPlayer ) {
                if ( actorFlags & 1 ) {
                    continue;
                }
                overX = absX - halfW;
                overZ = absZ - halfD;
                if ( overZ < overX ) {
                    push = halfW - absX;
                    if ( distX < 0 ) {
                        moveX -= push;
                    } else {
                        moveX += push;
                    }
                } else if ( overX < overZ ) {
                    push = halfD - absZ;
                    if ( distZ < 0 ) {
                        moveZ -= push;
                    } else {
                        moveZ += push;
                    }
                } else {
                    moveZ = 0;
                    moveX = 0;
                }
                x = baseX + moveX;
                z = baseZ + moveZ;
            } else {
                moveX = 0;
                moveZ = 0;
                stopped = 1;
                other->flags |= 0x10000000;
                break;
            }
        }
    }
    if ( !( moveX | moveZ ) ) {
        result = stopped ? i + 1 : -1;
    }
    *dx = moveX;
    *dz = moveZ;
    return result;
}

/*
================
func_80044F64

Sets D_800D2EE8 (subtracted from the view's translation z) to 32
================
*/
void func_80044F64( void )
{
    D_800D2EE8 = 32;
}

/*
================
func_80044F78

Clears D_800D2EE8
================
*/
void func_80044F78( void )
{
    D_800D2EE8 = 0;
}

/*
================
func_80044F88

While worldMode is set: finds the nearest actor with body flag 2 and actor flag 0x800 within
96 of body (with flag 1; not those whose definition's unk_C is negative while the player
holds a character in mode 2), and keeps in D_800D2EBE 1 + the one body stands inside (0 for
none). Unless the player holds one in mode 1, D_800D2EE8 moves by 2 towards three times how
much nearer than 96 it is (0 without one), with Fld_RedrawLayers( 60 ) on each step
================
*/
void func_80044F88( fldBody_t *body )
{
    fldActor_t *actor;
    s32 best;
    s32 inside;
    s32 n;
    s32 near;
    s32 x;
    s32 z;
    s32 dx;
    s32 dz;
    s32 dist;
    s32 i;

    if ( worldMode == 0 ) {
        return;
    }
    best = 96;
    inside = 0;
    n = D_800D2D1C;
    near = 0;
    D_800D2624 = 0;
    x = body->x + body->centreX;
    z = body->z + body->centreZ;
    if ( D_800D2E2C == 0 && ( body->flags & 1 ) ) {
        for ( i = 0, actor = D_80120350; i < n; i++, actor++ ) {
            if ( !( actor->body.flags & 2 ) || !( actor->flags & 0x800 ) ) {
                continue;
            }
            if ( gameState.player->vehicle != 0 && gameState.player->vehicleKind == 2
                 && actor->def->unk_C < 0 ) {
                continue;
            }
            dx = x - ( actor->body.x + actor->body.centreX );
            dz = z - ( actor->body.z + actor->body.centreZ );
            dist = SquareRoot0( dx * dx + dz * dz );
            if ( dist < best ) {
                near++;
                if ( ABS( dx ) <= actor->body.width / 2 && ABS( dz ) <= actor->body.depth / 2 ) {
                    inside = i + 1;
                }
                best = dist;
            }
        }
        if ( inside != 0 ) {
            if ( inside != ABS( D_800D2EBE ) ) {
                D_800D2EBE = inside;
            }
        } else {
            D_800D2EBE = 0;
        }
    }
    if ( gameState.player->vehicle != 0 && gameState.player->vehicleKind == 1 ) {
        return;
    }
    if ( near != 0 ) {
        D_800D2624 = ( 96 - best ) * 3;
        if ( D_800D2EE8 < D_800D2624 ) {
            D_800D2EE8 += 2;
            if ( D_800D2EE8 > D_800D2624 ) {
                D_800D2EE8 = D_800D2624;
            }
            Fld_RedrawLayers( 60 );
        } else if ( D_800D2EE8 > D_800D2624 ) {
            D_800D2EE8 -= 2;
            if ( D_800D2EE8 < 0 ) {
                D_800D2EE8 = 0;
            }
            Fld_RedrawLayers( 60 );
        }
    } else {
        if ( D_800D2EE8 != 0 ) {
            D_800D2EE8 -= 2;
            if ( D_800D2EE8 < 0 ) {
                D_800D2EE8 = 0;
            }
            Fld_RedrawLayers( 60 );
        }
        D_800D2EBE = 0;
    }
}

/*
================
func_800452BC

Tests the leader's record against the actors on its layer. Actors with flag 9 in unk_90 block
where they overlap the leader; the others only when the player faces dir (a multiple of 6) and
the step (dx, dz) along dir would overlap them, the nearest one counting. The last actor hit
goes to the record's unk_28/unk_2C, the earlier one's unk_64 is cleared. With push set, a
pushable actor (flag 2) that the leader keeps walking into for 20 frames is moved
(func_8003CB6C). Returns 1 when the actor hit does not have flag 1
================
*/
s32 func_800452BC( gameState_t *game, s32 dir, s32 dx, s32 dz, s32 push )
{
    fldPlace_t *self;
    fldActor_t *actor;
    s32 result;
    s32 facing;
    s32 layer;
    s32 w;
    s32 d;
    s32 angle;
    s32 x;
    s32 z;
    s32 nx;
    s32 nz;
    s32 distX;
    s32 distZ;
    s32 halfW;
    s32 halfD;
    s32 best;
    s32 hit;
    s32 found;
    s32 hitFlags;
    s32 flags;
    s32 i;

    result = 0;
    self = game->leader;
    facing = game->player->dir;
    layer = self->body.layer;
    w = self->body.width;
    d = self->body.depth;
    if ( D_800D2C50 & 2 ) {
        return 0;
    }
    angle = ( dir / 3 ) << 9;
    dx += rsin( angle ) / 4096;
    dz += -rcos( angle ) / 4096;
    best = 0x7FFFFFFF;
    found = 0;
    hitFlags = 0;
    actor = &D_80120350[D_800D2D1C - 1];
    i = D_800D2D1C - 1;
    x = self->body.x + self->body.centreX;
    z = self->body.z + self->body.centreZ;
    nx = x + dx;
    nz = z + dz;
    for ( ; i >= 0; i--, actor-- ) {
        flags = actor->body.flags;
        if ( layer != actor->body.layer || !( flags & 2 ) || !( flags & 0x30001 )
             || ( flags & 0x60000188 ) ) {
            continue;
        }
        if ( actor->flags & 9 ) {
            distX = x - ( actor->body.x + actor->body.centreX );
            if ( distX < 0 ) {
                distX = ( actor->body.x + actor->body.centreX ) - x;
            }
            distZ = z - ( actor->body.z + actor->body.centreZ );
            if ( distZ < 0 ) {
                distZ = ( actor->body.z + actor->body.centreZ ) - z;
            }
            if ( actor->flags & 8 ) {
                halfW = ( w + actor->body.width ) / 2;
                halfD = ( d + actor->body.depth ) / 2;
            } else {
                halfW = actor->body.width / 2;
                halfD = actor->body.depth / 2;
            }
            hit = halfW >= distX && halfD >= distZ;
        } else {
            if ( facing != dir || facing % 6 != 0 ) {
                continue;
            }
            distX = nx - ( actor->body.x + actor->body.centreX );
            if ( distX < 0 ) {
                distX = ( actor->body.x + actor->body.centreX ) - nx;
            }
            distZ = nz - ( actor->body.z + actor->body.centreZ );
            if ( distZ < 0 ) {
                distZ = ( actor->body.z + actor->body.centreZ ) - nz;
            }
            halfW = ( w + actor->body.width ) / 2;
            halfD = ( d + actor->body.depth ) / 2;
            if ( ( ( dz != 0 && distX < halfW && halfD >= distZ )
                   || ( dx != 0 && halfW >= distX && distZ < halfD ) )
                 && distX + distZ < best ) {
                best = distX + distZ;
                hit = -1;
            } else {
                hit = 0;
            }
        }
        if ( hit ) {
            if ( found != 0 ) {
                D_80120350[found - 1].held = 0;
            }
            hitFlags = actor->flags;
            found = i + 1;
            if ( ( hitFlags & 2 ) && game->player->knock.state == 0
                 && game->player->unk_E8 == 0 ) {
                hitFlags |= 0x40000000;
                if ( push != 0 && ( ( dz != 0 && distX < halfW / 2 && halfD >= distZ )
                                    || ( dx != 0 && halfW >= distX && distZ < halfD / 2 ) ) ) {
                    if ( ++D_800D2620 >= 20 ) {
                        D_800D2620 = 20;
                        if ( !( actor->flags & 0x40000000 ) ) {
                            func_8003CB6C( actor, ( hitFlags & 0x1000000 ) ? -1 : 8 );
                        }
                    }
                    break;
                }
                D_800D2620 = 0;
            }
        } else {
            actor->held = 0;
        }
    }
    if ( found != 0 ) {
        if ( D_8012D108.unk_40[D_80120350[found - 1].def->unk_A] != 0 ) {
            self->touched = found;
        }
        self->unk_2C = hitFlags;
        result = !( hitFlags & 1 );
    } else {
        self->touched = 0;
        self->unk_2C = 0;
        D_800D2620 = 0;
    }
    return result;
}

/*
================
func_800457C8

1 + the actor standing at body's place (same layer, same x and z), or 0. Only visible actors
(flag 2, one of 0x30001, none of 0x60000188) whose kind is on in D_8012D108.unk_40 count
================
*/
s32 func_800457C8( fldBody_t *body )
{
    fldActor_t *actor;
    fldBody_t *other;
    s32 layer;
    s32 x;
    s32 z;
    s32 n;
    u16 *kinds;
    s32 flags;
    s32 found;
    s32 i;

    actor = D_80120350;
    i = 0;
    layer = body->layer;
    x = body->x;
    z = body->z;
    n = D_800D2D1C;
    kinds = D_8012D108.unk_40;
    found = 0;
    for ( ; i < n; i++, actor++ ) {
        other = &actor->body;
        flags = other->flags;
        if ( body != other && layer == other->layer && ( flags & 2 ) && ( flags & 0x30001 )
             && !( flags & 0x60000188 ) && kinds[actor->def->unk_A] && x == other->x
             && z == other->z ) {
            found = i + 1;
            break;
        }
    }
    return found;
}

/* ===== Menus: the item windows' list and the text colours ===== */

/* The list the item, skill and equipment windows show (D_8010E6C0 with its counts D_80104E00),
   filled from the character's ARMs, Fast Draws or spells or from the item list */

/*
================
func_800458BC

Sets the list length D_800D2D5A to 6 (slot is not read)
================
*/
void func_800458BC( s32 slot )
{
    D_800D2D5A = 6;
}

/*
================
Menu_DrawCharName

Draws the name of the character in party slot slot, coloured by its state
================
*/
void Menu_DrawCharName( s32 slot )
{
    s32 id;

    id = gameState.party.ids[slot];
    Menu_DrawText( charNames[id], 0, 500, 12, 0, Menu_CharColour( &gameState.chars[id] ) | 0x300 );
}

/*
================
Menu_FillSkillList

Fills the list the item windows show with the list of the character in party slot: character
0's eight arms records, character 1's sixteen fastDraws records or character 2's 64 spells
entries (counts from spellDefs), then 0xFF up to 64; moves win's cursor and first row back
into it. R36: an implicit-int definition that falls off its end (no return value)
================
*/
// RULE-EXCEPTION: R25, an int with no return value: 4A38C's func_8005C130 schedules its
// func_8005C05C call and the scale stores only as GCC does when a later callee returns a value
// (exact in US and EU only then). guess: this callee (decision T); func_8005C054 or
// Menu_OpenWindow as s32 gives the same bytes everywhere. Chosen because it builds the list and
// its count D_800D2D5A, which its callers read, the most likely of the three to have returned one
s32 Menu_FillSkillList( menuWindow_t *win, s32 slot )
{
    s32 i;

    D_800D2D5A = 0;
    switch ( gameState.party.ids[slot] ) {
    case CHAR_RUDY:
        for ( i = 0; i < 8; i++ ) {
            D_8010E6C0[i] = gameState.arms[i].id;
            D_80104E00[i] = gameState.arms[i].bullets;
            D_800D2D5A++;
        }
        break;
    case CHAR_JACK:
        for ( i = 0; i < 16; i++ ) {
            D_8010E6C0[i] = gameState.fastDraws[i].id;
            D_80104E00[i] = gameState.fastDraws[i].cost;
            D_800D2D5A++;
        }
        break;
    case CHAR_CECILIA:
        for ( i = 0; i < 64; i++ ) {
            D_8010E6C0[i] = gameState.spells[i];
            D_80104E00[i] = spellDefs[gameState.spells[i]].cost;
            D_800D2D5A++;
        }
        break;
    }
    // BUG: i is not set for any other character id
    for ( ; i < 64; i++ ) {
        D_8010E6C0[i] = 0xFF;
    }
    while ( D_800D2D5A <= win->cursor[0] ) {
        win->cursor[0]--;
        if ( win->top != 0 ) {
            win->top--;
        }
    }
}

/*
================
Menu_FillItemList

Copies the entry list gameState.items and its counts into the list the item windows show;
win is not read
================
*/
void Menu_FillItemList( menuWindow_t *win )
{
    s32 i;

    D_800D2D5A = 0;
    for ( i = 0; i < 0x100; i++ ) {
        D_8010E6C0[i] = gameState.items[i];
        D_80104E00[i] = gameState.itemCounts[i];
        D_800D2D5A++;
    }
}

/*
================
Menu_FillEquipList

Fills the list the item windows show with the entries of gameState.items that character ch
can put in slot (Game_CanEquip), plus one empty row, and moves win's cursor and first row
back into it
================
*/
void Menu_FillEquipList( menuWindow_t *win, s32 ch, s32 slot )
{
    s32 i;

    D_800D2D5A = 0;
    for ( i = 0; i < 0x100; i++ ) {
        if ( gameState.itemCounts[i] != 0 && Game_CanEquip( ch, slot, i ) ) {
            D_8010E6C0[D_800D2D5A] = i;
            D_80104E00[D_800D2D5A] = gameState.itemCounts[i];
            D_800D2D5A++;
        }
    }
    for ( i = D_800D2D5A; i < 0x100; i++ ) {
        D_80104E00[i] = 0;
    }
    if ( D_800D2D5A < 0x100 ) {
        D_800D2D5A++;
    }
    while ( D_800D2D5A <= win->cursor[0] ) {
        win->cursor[0]--;
        if ( win->top != 0 ) {
            win->top--;
        }
    }
}

/*
================
Menu_FillHeldItems

Copies the entries of gameState.items that are held (count not 0) and their counts into the
list the item windows show
================
*/
void Menu_FillHeldItems( void )
{
    s32 i;

    D_800D2D5A = 0;
    for ( i = 0; i < 0x100; i++ ) {
        if ( gameState.itemCounts[i] != 0 ) {
            D_8010E6C0[D_800D2D5A] = gameState.items[i];
            D_80104E00[D_800D2D5A] = gameState.itemCounts[i];
            D_800D2D5A++;
        }
    }
}

/*
================
Menu_StoreItemList

Copies the item windows' list back into gameState.items and its counts, clearing the counts
past its end
================
*/
void Menu_StoreItemList( void )
{
    s32 i;

    for ( i = 0; i < D_800D2D5A; i++ ) {
        gameState.items[i] = D_8010E6C0[i];
        gameState.itemCounts[i] = D_80104E00[i];
    }
    for ( i = D_800D2D5A; i < 0x100; i++ ) {
        gameState.itemCounts[i] = 0;
        D_80104E00[i] = 0;
    }
}

/*
================
Menu_SortItems

Sorts the item windows' list (and its counts) by the entries' unk_1F
================
*/
void Menu_SortItems( void )
{
    s32 i;
    s32 j;
    s32 a;
    s32 b;
    s32 n;
    s32 m;

    for ( i = 0; i < D_800D2D5A - 1; i++ ) {
        for ( j = i + 1; j < D_800D2D5A; j++ ) {
            a = D_8010E6C0[i];
            b = D_8010E6C0[j];
            if ( itemDefs[a].sortKey > itemDefs[b].sortKey ) {
                D_8010E6C0[i] = b;
                D_8010E6C0[j] = a;
                n = D_80104E00[i];
                m = D_80104E00[j];
                D_80104E00[i] = m;
                D_80104E00[j] = n;
            }
        }
    }
}

/*
================
func_80045F84

n, but 3 for 2 while script variable 19 is 0
================
*/
s32 func_80045F84( s32 n )
{
    if ( n == 2 && D_8010DFB8.unk_0[19].n == 0 ) {
        n = 3;
    }
    return n;
}

/*
================
Menu_WarnColour

Text colour of a value out of max: 2 at or below a tenth of max or when status is set, else 0
================
*/
s32 Menu_WarnColour( s32 value, s32 max, s32 status )
{
    if ( value <= max / 10 ) {
        return 2;
    }
    return ( status != 0 ) << 1;
}

/*
================
Menu_CharColour

Text colour for ch: 3, or textColour when its autoBattle plan is 0 ("Manual")
================
*/
s32 Menu_CharColour( gameChar_t *ch )
{
    s32 colour;

    colour = 3;
    if ( ch->autoBattle == 0 ) {
        colour = textColour;
    }
    return colour;
}

/*
================
Menu_ValueColour

Text colour of value out of max: 6 at 0, 5 at max, 2 at or below a tenth of max, else the
text colour
================
*/
s32 Menu_ValueColour( s32 value, s32 max )
{
    if ( value == 0 ) {
        return 6;
    }
    if ( value == max ) {
        return 5;
    }
    if ( value > max / 10 ) {
        return textColour;
    }
    return 2;
}

/* ===== Items, equipment, levels and walking ===== */

/* The item list, equipment and the stats it adds, levels and experience, and what each step of
   walking does to the party */

/*
================
Game_FindItemSlot

The slot of entry id in gameState.items, or the first free one (-1 for none)
================
*/
s32 Game_FindItemSlot( s32 id )
{
    s32 slot;
    s32 i;
    s32 free;

    for ( i = 0, free = -1; i < 0x100; i++ ) {
        if ( gameState.itemCounts[i] == 0 ) {
            if ( free < 0 ) {
                free = i;
            }
        } else if ( id == gameState.items[i] ) {
            slot = i;
            break;
        }
    }
    if ( i == 0x100 ) {
        slot = free;
    }
    return slot;
}

/*
================
Game_CountItem

How many of entry id the list gameState.items holds (its itemCounts), 0 when none
================
*/
s32 Game_CountItem( s32 id )
{
    s32 n;
    s32 i;

    n = 0;
    for ( i = 0; i < 0x100; i++ ) {
        if ( gameState.itemCounts[i] != 0 && id == gameState.items[i] ) {
            n = gameState.itemCounts[i];
            break;
        }
    }
    return n;
}

/*
================
Game_CountEquipped

How many equipment slots of the three characters hold entry id
================
*/
s32 Game_CountEquipped( s32 id )
{
    s32 n;
    s32 i;
    s32 j;

    n = 0;
    for ( i = 0; i < 3; i++ ) {
        for ( j = 0; j < 5; j++ ) {
            if ( id == gameState.chars[i].equip[j] ) {
                n++;
            }
        }
    }
    return n;
}

/*
================
Game_CanEquip

Whether the entry in list slot i of gameState.items is for character ch (its unk_0_0 bit)
and slot slot (unk_1 bit 4 - slot)
================
*/
s32 Game_CanEquip( s32 ch, s32 slot, s32 i )
{
    s32 id;
    s32 result;

    id = gameState.items[i];
    result = 0;
    if ( ( itemDefs[id].chars >> ch ) & 1 ) {
        result = ( itemDefs[id].slots & EQUIP_BIT( slot ) ) != 0;
    }
    return result;
}

/*
================
Game_GetEquipStat

Stat i that entry id adds to rec: its unk_8[i], or with unk_1 bit 0 set that percentage of
rec's own stat (at least 1; 0 when the percentage is 0)
================
*/
s32 Game_GetEquipStat( UnkStruct_800A8950 *rec, s32 i, s32 id )
{
    itemDef_t *e;
    s32 n;
    s32 result;

    e = &itemDefs[id];
    if ( e->slots & EQUIP_BIT( EQUIP_RUNE ) ) {
        if ( e->stats[i] != 0 ) {
            n = rec->unk_C[i] * e->stats[i] / 100;
            result = 1;
            if ( n != 0 ) {
                result = n;
            }
        } else {
            result = 0;
        }
    } else {
        result = e->stats[i];
    }
    return result;
}

/*
================
Game_CalcStats

Sums ch's nine stats with what its equipment adds into D_801064C0: row 0 as equipped, row 1
with the list entry of item window slot list in equipment slot slot (none when its count is
0); the derived stats 4..7 add half or a tenth of 0..3, 7 is kept within 0..99, 8 within 0..4,
the others below 1000. The twin of 97C70's func_800A8950
================
*/
void Game_CalcStats( gameChar_t *ch, s32 slot, s32 list )
{
    s32 i;
    s32 j;
    s32 k;

    // ch is read as the UnkStruct_800A8950 Game_GetEquipStat takes: the same offsets, and whether
    // they are one type is the open R1 question of game_state.h
    for ( i = 0; i < 9; i++ ) {
        D_801064C0[0][i] = D_801064C0[1][i] = 0;
    }
    for ( j = 0; j < 5; j++ ) {
        for ( i = 0; i < 9; i++ ) {
            if ( ch->equip[j] >= 0 ) {
                D_801064C0[0][i] += Game_GetEquipStat( (UnkStruct_800A8950 *)ch, i, ch->equip[j] );
            }
            if ( slot == j ) {
                if ( D_80104E00[list] ) {
                    D_801064C0[1][i] += Game_GetEquipStat( (UnkStruct_800A8950 *)ch, i,
                                                       gameState.items[D_8010E6C0[list]] );
                }
            } else if ( ch->equip[j] >= 0 ) {
                D_801064C0[1][i] += Game_GetEquipStat( (UnkStruct_800A8950 *)ch, i, ch->equip[j] );
            }
        }
    }
    for ( i = 0; i < 9; i++ ) {
        for ( k = 0; k < 2; k++ ) {
            switch ( i ) {
            case 4:
                D_801064C0[k][i] += D_801064C0[k][0];
                break;
            case 5:
                D_801064C0[k][i] += D_801064C0[k][1] / 2;
                break;
            case 6:
                D_801064C0[k][i] += D_801064C0[k][2] / 2;
                break;
            case 7:
                D_801064C0[k][i] += D_801064C0[k][3] / 10;
                break;
            default:
                D_801064C0[k][i] += ( (UnkStruct_800A8950 *)ch )->unk_C[i];
                break;
            }
            switch ( i ) {
            case 8:
                if ( D_801064C0[k][i] < 0 ) {
                    D_801064C0[k][i] = 0;
                }
                if ( D_801064C0[k][i] >= 5 ) {
                    D_801064C0[k][i] = 4;
                }
                break;
            case 7:
                if ( D_801064C0[k][i] < 0 ) {
                    D_801064C0[k][i] = 0;
                }
                if ( D_801064C0[k][i] >= 100 ) {
                    D_801064C0[k][i] = 99;
                }
                break;
            default:
                if ( D_801064C0[k][i] >= 1000 ) {
                    D_801064C0[k][i] = 999;
                }
                break;
            }
        }
    }
}

/*
================
Game_RaiseLevelStats

Raises character id's stats by its level record: unk_4..unk_12 grow by the record's fields,
unk_14..unk_1A follow from them (unk_C, half of unk_E and unk_10, a tenth of unk_12), and
condition moves by a random step of conditionSteps, kept within 0..4
================
*/
void Game_RaiseLevelStats( s32 id, s32 level )
{
    gameChar_t *ch;
    charLevel_t *levels;
    s32 row;

    ch = &gameState.chars[id];
    levels = charLevels[id];
    ch->hp += levels[level].hp;
    ch->maxHp += levels[level].hp;
    ch->mp += levels[level].mp;
    ch->maxMp += levels[level].mp;
    ch->unk_C += levels[level].unk_4_16;
    ch->unk_E += levels[level].unk_4_20;
    ch->unk_10 += levels[level].unk_4_24;
    ch->unk_12 += levels[level].unk_4_28;
    ch->unk_14 = ch->unk_C;
    ch->unk_16 = ch->unk_E / 2;
    ch->unk_18 = ch->unk_10 / 2;
    ch->unk_1A = ch->unk_12 / 10;
    row = ch->condition == 4 ? 0 : ch->condition == 0 ? 1 : 2;
    ch->condition += conditionSteps[row][rand() & 0xF];
    if ( ch->condition > 4 ) {
        ch->condition = 4;
    }
    if ( ch->condition < 0 ) {
        ch->condition = 0;
    }
}

/*
================
Game_AddExp

Adds exp to character id's exp (at most 9999999) and raises its level while it reaches the
next level's unk_0, up to D_800D2D50 (Snd_Play sound 5, Game_RaiseLevelStats each); then
recomputes its stats for the entry in its slot 1. How many levels it gained
================
*/
s32 Game_AddExp( s32 id, s32 exp )
{
    gameChar_t *ch;
    charLevel_t *levels;
    s32 n;

    ch = &gameState.chars[id];
    ch->exp += exp;
    n = 0;
    if ( ch->exp > 9999999 ) {
        ch->exp = 9999999;
    }
    levels = charLevels[id];
    while ( ch->level < D_800D2D50 && ch->exp >= levels[ch->level + 1].exp ) {
        Snd_Play( 5 );
        n++;
        ch->level++;
        Game_RaiseLevelStats( id, ch->level );
    }
    if ( ch->equip[EQUIP_ACCESSORY] >= 0 ) {
        Game_CalcMaxHpMp( ch, ch->equip[EQUIP_ACCESSORY], 0 );
        Game_AddHpMpBonus( ch, ch->equip[EQUIP_ACCESSORY] );
    }
    return n;
}

/*
================
Fld_ResetSteps

Clears D_800D2628 and D_800D262A
================
*/
void Fld_ResetSteps( void )
{
    D_800D262A = 0;
    D_800D2628 = 0;
}

/*
================
Fld_CountSteps

Per frame of walking: adds the player's step to the distance D_800D2628, D_800D262A; each 32 of
it is a step (D_800D262C counts four). Each step a party member may lose its flags 8 (1 in 8)
and 0x10 (1 in 16), gains 1 of unk_4 up to unk_6 or, each fourth step, of unk_8 up to unk_A by
its equipment (itemDefs flags), and with flag 0x80 loses D_80011AB0[0] of unk_4 (to 1) with
a screen flash
================
*/
void Fld_CountSteps( void )
{
    gameState_t *game = &gameState;
    fldPlayer_t *player = gameState.player;
    gameChar_t *ch;
    s32 dz;
    s32 dx;
    s32 i;

    if ( D_800D2C50 & 2 ) {
        Fld_ResetSteps();
        D_800D262C = 0;
    } else {
        dx = abs( player->stepX );
        dz = abs( player->stepZ );
        if ( dx | dz ) {
            D_800D2628 += dx;
            D_800D262A += dz;
            if ( ( D_800D2628 + D_800D262A ) / 32 != 0 ) {
                D_800D262C++;
                if ( D_8010DFB8.unk_D4 == 0 ) {
                    for ( i = 0; i < partySize; i++ ) {
                        ch = &game->chars[game->party.ids[i]];
                        if ( ( ch->unk_1 & 8 ) && !( rand() & 7 ) ) {
                            ch->unk_1 &= ~8;
                        }
                        if ( ( ch->unk_1 & 0x10 ) && !( rand() & 0xF ) ) {
                            ch->unk_1 &= ~0x10;
                        }
                        if ( ( itemDefs[ch->equip[EQUIP_ACCESSORY]].unk_20[1] & 0x40 )
                             && ch->hp < ch->maxHp ) {
                            ch->hp++;
                        }
                        if ( ( itemDefs[ch->equip[EQUIP_ACCESSORY]].unk_20[2] & 0x80 ) && D_800D262C >= 4
                             && ch->mp < ch->maxMp ) {
                            ch->mp++;
                        }
                        if ( ch->unk_1 & 0x80 ) {
                            ch->hp -= D_80011AB0[0];
                            if ( ch->hp <= 0 ) {
                                ch->hp = 1;
                            }
                            if ( !func_8002DCCC() ) {
                                func_8002DC34( 0x60, 0, 0, 0, 0, 0, 1, -16 );
                            }
                        }
                    }
                }
                Fld_ResetSteps();
                if ( D_800D262C >= 4 ) {
                    D_800D262C = 0;
                }
            }
        }
    }
}

/*
================
Game_AddHpMpBonus

Raises ch's maxHp (unk_20[2] flags 0x60) and maxMp (flags 0x18) by the percentage of entry id,
at most 9999
================
*/
void Game_AddHpMpBonus( gameChar_t *ch, s32 id )
{
    itemDef_t *e;
    u8 flags;

    e = &itemDefs[id];
    flags = e->unk_20[2];
    if ( flags & 0x60 ) {
        ch->maxHp += ch->maxHp * e->unk_1C.byte[0] / 100;
        if ( ch->maxHp > 9999 ) {
            ch->maxHp = 9999;
        }
    }
    if ( flags & 0x18 ) {
        ch->maxMp += ch->maxMp * e->unk_1C.byte[0] / 100;
        if ( ch->maxMp > 9999 ) {
            ch->maxMp = 9999;
        }
    }
}

/*
================
Game_CalcMaxHpMp

Recomputes ch's maxHp (unk_20[2] flags 0x60 of entry id) and maxMp (flags 0x18) from its level
records up to its level; with clamp, hp and mp are cut down to them. Each column is
walked with a byte pointer from the member's address, stepping one record at a time
================
*/
void Game_CalcMaxHpMp( gameChar_t *ch, s32 id, s32 clamp )
{
    u8 flags;
    charLevel_t *levels;
    s16 *stat;
    u8 *gain;
    s32 i;

    levels = charLevels[ch - gameState.chars];
    flags = itemDefs[id].unk_20[2];
    if ( flags & 0x60 ) {
        stat = &ch->hp;
        ch->maxHp = 0;
        for ( gain = &levels->hp, i = 0; i <= ch->level; i++, gain += sizeof( charLevel_t ) ) {
            stat[1] += *gain;
        }
        if ( clamp && stat[1] < stat[0] ) {
            stat[0] = stat[1];
        }
    }
    if ( flags & 0x18 ) {
        stat = &ch->mp;
        ch->maxMp = 0;
        for ( gain = &levels->mp, i = 0; i <= ch->level; i++, gain += sizeof( charLevel_t ) ) {
            stat[1] += *gain;
        }
        if ( clamp && stat[1] < stat[0] ) {
            stat[0] = stat[1];
        }
    }
}

/*
================
Btl_SyncCharUnit

With D_800D2C50 bit 30 set: copies ch's hp..maxMp to unk_C..unk_18 of the party unit that
ch belongs to
================
*/
void Btl_SyncCharUnit( gameChar_t *ch )
{
    btlCtx_t *ctx;
    s32 i;
    s32 id;

    if ( D_800D2C50 & 0x40000000 ) {
        ctx = btlCtx;
        for ( i = 0; i < partySize; i++ ) {
            id = partyList.ids[i];
            if ( ctx->party->unit[id].chr == ch ) {
                ctx->party->unit[id].hp = ch->hp;
                ctx->party->unit[id].maxHp = ch->maxHp;
                ctx->party->unit[id].mp = ch->mp;
                ctx->party->unit[id].maxMp = ch->maxMp;
                break;
            }
        }
    }
}

/*
================
Game_Equip

Equips ch's slot from list slot list (gameState.items/itemCounts; -1 or an empty list slot
empties it): what the slot held goes back to the list first. Slot 1 recomputes the stats and
updates the battle unit
================
*/
void Game_Equip( gameChar_t *ch, s32 slot, s32 list )
{
    s32 i;

    if ( ch->equip[slot] >= 0 ) {
        i = Game_FindItemSlot( ch->equip[slot] );
        gameState.items[i] = ch->equip[slot];
        gameState.itemCounts[i]++;
        if ( slot == 1 ) {
            Game_CalcMaxHpMp( ch, gameState.items[i], 1 );
            Btl_SyncCharUnit( ch );
        }
    }
    if ( list >= 0 && gameState.itemCounts[list] != 0 ) {
        ch->equip[slot] = gameState.items[list];
        gameState.itemCounts[list]--;
        if ( slot == 1 ) {
            Game_AddHpMpBonus( ch, gameState.items[list] );
            Btl_SyncCharUnit( ch );
        }
    } else {
        ch->equip[slot] = -1;
    }
}

/*
================
Game_GetItemDef

The itemDefs record of id
================
*/
itemDef_t *Game_GetItemDef( s32 id )
{
    return &itemDefs[id];
}

/*
================
Game_IsItemUsable

Flag bit 1 (bit 2 when D_800D2C50 bit 30 is clear) of entry id's itemDefs record
================
*/
s32 Game_IsItemUsable( s32 id )
{
    u32 flags;

    flags = Game_GetItemDef( id )->unk_2.half >> 1;
    if ( D_800D2C50 & 0x40000000 ) {
        return flags & 1;
    }
    return flags & 2;
}

/*
================
Game_GetItemTarget

The 5-bit field at bit 3 of entry id's itemDefs flags
================
*/
s32 Game_GetItemTarget( s32 id )
{
    return ( Game_GetItemDef( id )->unk_2.half >> 3 ) & 0x1F;
}

/*
================
Game_UseUpItem

Takes one of the current list slot (menuState->unk_C) when rec's flag bit 0 is set; returns
how many are left
================
*/
s32 Game_UseUpItem( itemDef_t *rec )
{
    gameState.itemCounts[menuState->unk_C] -= rec->unk_2.half & 1;
    return gameState.itemCounts[menuState->unk_C];
}

/* ===== Item use: the handlers of the item table ===== */

/* itemUseFns, by item id (itemNames): the berries and cures, the apples, the Bullet Clip, the
   Secret Sign, the Magic Map, the Gella Coin, the Ocarina, the Lucky Card and the equipment that
   casts a spell */

/*
================
Game_UseCureItem

itemUseFns handler, a healing entry used on character target (all three when target < 0):
takes the states its masks clear off (ids 0x48..0x4F: the bits of unk_20[0], unk_20[1] are
cleared instead), then heals unk_4 by unk_8[0] (0xFFFF: three times the unit's unk_DE[1],
clearing state bit 9) and unk_8 by unk_8[1], up to unk_6 and unk_A. In battle the party units
follow and show it (not while state bit 9, or 1 for unk_4, is set); elsewhere ids 0..2 skip a
character with flag 0x40. Then the entry is used up (2 once none are left) and the item list
redone; 0 when nothing changed. oldHp/oldMp: invented names (guess: unk_4/unk_8 are HP and MP)
================
*/
s32 Game_UseCureItem( s32 id, s32 mode, s32 target )
{
    btlCtx_t *ctx;
    itemDef_t *e;
    btlUnit_t *unit;
    gameChar_t *ch;
    s32 result;
    s32 first;
    s32 end;
    s32 n;
    s32 oldHp;
    s32 oldMp;
    s32 i;

    ctx = btlCtx;
    e = Game_GetItemDef( id );
    first = target;
    if ( first < 0 ) {
        first = 0;
    }
    end = target < 0 ? 3 : target + 1;
    if ( D_800D2C50 & 0x40000000 ) {
        result = 1;
        for ( i = first; i < end; i++ ) {
            unit = &ctx->party->unit[i];
            if ( id >= 0x48 && id < 0x50 ) {
                unit->chr->unk_1 &= ~e->unk_20[0];
                unit->stateBits[0] &= ~e->unk_20[0];
                unit->stateBits[1] &= ~e->unk_20[1];
            } else {
                unit->chr->unk_1 &= e->unk_2.byte[1];
                unit->stateBits[0] &= e->unk_2.byte[1];
                unit->stateBits[1] &= e->unk_4;
            }
            oldHp = unit->chr->hp;
            if ( e->stats[0] != 0 ) {
                if ( e->stats[0] == 0xFFFF ) {
                    n = unit->stats[1] * 3;
                    Btl_ClearBit( unit, unit->stateBits, UST_DOWN );
                } else {
                    n = e->stats[0];
                }
                if ( Btl_TestBit( unit->stateBits, UST_DOWN ) ) {
                    n = 0;
                }
                if ( Btl_TestBit( unit->stateBits, UST_DISEASE ) ) {
                    n = 0;
                }
                if ( ( unit->chr->hp += n ) > unit->chr->maxHp ) {
                    unit->chr->hp = unit->chr->maxHp;
                }
                func_800700E4( unit );
                ctx->party->unit[i].unk_154 = unit->chr->hp - oldHp;
                func_8007DDBC( 5, 4, i );
            }
            oldMp = unit->chr->mp;
            if ( e->stats[1] != 0 ) {
                n = e->stats[1];
                if ( Btl_TestBit( unit->stateBits, UST_DOWN ) ) {
                    n = 0;
                }
                if ( ( unit->chr->mp += n ) > unit->chr->maxMp ) {
                    unit->chr->mp = unit->chr->maxMp;
                }
                func_80070160( unit );
                if ( e->stats[0] == 0 ) {
                    ctx->party->unit[i].unk_154 = unit->chr->mp - oldMp;
                    func_8007DDBC( 5, 4, i );
                }
            }
            func_8006D880( ctx, i );
        }
    } else {
        result = 0;
        for ( i = first; i < end; i++ ) {
            ch = &gameState.chars[i];
            if ( ch->unk_1 & ~e->unk_2.byte[1] ) {
                ch->unk_1 &= e->unk_2.byte[1];
                result = 1;
            }
            if ( ( id == ITEM_HEAL_BERRY || id == ITEM_POTION_BERRY || id == ITEM_MEGA_BERRY )
                 && ( ch->unk_1 & 0x40 ) ) {
                continue;
            }
            if ( e->stats[0] != 0 && ch->hp < ch->maxHp ) {
                ch->hp += e->stats[0];
                result = 1;
                if ( ch->hp > ch->maxHp ) {
                    ch->hp = ch->maxHp;
                }
            }
            if ( e->stats[1] != 0 && ch->mp < ch->maxMp ) {
                ch->mp += e->stats[1];
                result = 1;
                if ( ch->mp > ch->maxMp ) {
                    ch->mp = ch->maxMp;
                }
            }
        }
    }
    if ( result != 0 ) {
        if ( !Game_UseUpItem( e ) ) {
            result = 2;
        }
        Menu_FillItemList( NULL );
    }
    return result;
}

/*
================
Game_UseStatItem

itemUseFns handler: adds item id's stats to character target (stats[0..3] to unk_C..unk_12,
stats[8] to condition, which stops at 4), and derives unk_14..unk_1A from them; uses up the item
then (2 once none are left). 0 when condition was already full
================
*/
s32 Game_UseStatItem( s32 id, s32 mode, s32 target )
{
    gameChar_t *ch;
    itemDef_t *rec;
    s32 result;

    ch = &gameState.chars[target];
    rec = Game_GetItemDef( id );
    ch->unk_C += rec->stats[0];
    ch->unk_E += rec->stats[1];
    ch->unk_10 += rec->stats[2];
    ch->unk_12 += rec->stats[3];
    ch->unk_14 = ch->unk_C;
    ch->unk_16 = ch->unk_E / 2;
    ch->unk_18 = ch->unk_10 / 2;
    ch->unk_1A = ch->unk_12 / 10;
    ch->condition += rec->stats[8];
    result = 1;
    if ( ch->condition > 4 ) {
        ch->condition = 4;
        result = 0;
    }
    if ( result != 0 ) {
        if ( Game_UseUpItem( rec ) == 0 ) {
            result = 2;
        }
        Menu_FillItemList( NULL );
    }
    return result;
}

/*
================
Game_UseBulletClip

itemUseFns handler: Game_UpdateArmBullets for the menu's choice (unk_E[0], or unk_1A[0] when
D_800D2C50 bit 30 is clear); when that succeeds, uses up the entry and returns 2 once none are
left
================
*/
s32 Game_UseBulletClip( s32 id, s32 mode, s32 target )
{
    itemDef_t *rec;
    s32 result;

    rec = Game_GetItemDef( id );
    if ( D_800D2C50 & 0x40000000 ) {
        result = Game_UpdateArmBullets( menuState->unk_E[0] );
    } else {
        result = Game_UpdateArmBullets( menuState->unk_1A[0] );
    }
    if ( result != 0 && Game_UseUpItem( rec ) == 0 ) {
        result = 2;
    }
    return result;
}

/*
================
Game_UseSecretSign

itemUseFns handler: takes one from the unk_1 of character 1's list record chosen in the menu
(unk_E[1], or unk_1A[1] when D_800D2C50 bit 30 is clear; low four bits) while more than one is
left; then uses up the entry, 2 once none are left. 0 when nothing was taken
================
*/
s32 Game_UseSecretSign( s32 id, s32 mode, s32 target )
{
    itemDef_t *rec;
    fastDrawSlot_t *e;
    s32 slot;
    s32 result;

    rec = Game_GetItemDef( id );
    if ( D_800D2C50 & 0x40000000 ) {
        slot = menuState->unk_E[1];
    } else {
        slot = menuState->unk_1A[1];
    }
    e = &gameState.fastDraws[slot & 0xF];
    result = 0;
    if ( e->cost > 1 ) {
        e->cost--;
        result = 1;
    }
    if ( result != 0 && Game_UseUpItem( rec ) == 0 ) {
        result = 2;
    }
    return result;
}

/*
================
Game_UseMagicMap
================
*/
s32 Game_UseMagicMap( s32 arg0, s32 arg1, s32 arg2 )
{
    func_800A67B0( 12, ( worldMode & WORLD_MAP_MASK ) - 1, 0 );
    return 1;
}

/*
================
Game_UseGellaCoin

itemUseFns handler: in battle (D_800D2C50 bit 30) caps the battle's state value 5 at 3 and
sets its state bit 5 once it gets there; elsewhere starts script 7 or 8 at random; 1
================
*/
s32 Game_UseGellaCoin( void )
{
    btlCtx_t *ctx;
    u8 *bits;

    ctx = btlCtx;
    if ( D_800D2C50 & 0x40000000 ) {
        bits = ctx->states.bits;
        if ( ctx->states.values[BST_GELLA_COIN] >= 3 ) {
            ctx->states.values[BST_GELLA_COIN] = 3;
            Btl_SetBit( NULL, bits, BST_GELLA_COIN );
        }
    } else {
        func_800502E0( ( rand() & 1 ) + 7 );
    }
    return 1;
}

/*
================
Game_UseOcarina

itemUseFns handler: probes the ground (func_80043024) at four points in front of the party
leader (x +- 7, z - 8 and z - 24); flag 0x1ED is cleared when one is ground 0x1000, 0x3000 or
0x4000 or an actor stands 16 ahead, else set. Flag 0x1EE follows flag 1 of the Fld_FindVehicle
actor of kind 2, if there is one; then starts the map's script 1; 1

================
*/
s32 Game_UseOcarina( void )
{
    gameState_t *game;
    fldPlace_t *leader;
    s32 ground[4];
    s32 x;
    s32 z;
    s32 right;
    s32 left;
    s32 n;

    game = &gameState;
    leader = gameState.leader;
    z = leader->body.z;
    x = leader->body.x;
    right = x + 7;
    leader->body.z = z - 8;
    leader->body.x = right;
    func_80043024( game, 0, 0 );
    left = x - 7;
    ground[0] = D_800D3048[0];
    leader->body.x = left;
    func_80043024( game, 0, 0 );
    ground[1] = D_800D3048[0];
    leader->body.z = z - 24;
    leader->body.x = right;
    func_80043024( game, 0, 0 );
    ground[2] = D_800D3048[0];
    leader->body.x = left;
    func_80043024( game, 0, 0 );
    ground[3] = D_800D3048[0];
    leader->body.x = x;
    leader->body.z = z;
    if ( ground[0] == 0x1000 || ground[0] == 0x3000 || ground[0] == 0x4000
         || ground[1] == 0x1000 || ground[1] == 0x3000 || ground[1] == 0x4000
         || ground[2] == 0x1000 || ground[2] == 0x3000 || ground[2] == 0x4000
         || ground[3] == 0x1000 || ground[3] == 0x3000 || ground[3] == 0x4000
         || func_800449B0( 0, -16 ) ) {
        func_80050E04( 0x1ED );
    } else {
        func_80050DC0( 0x1ED );
    }
    n = Fld_FindVehicle( 2 );
    if ( n != 0 ) {
        if ( Fld_GetActor( n - 1 )->body.flags & 1 ) {
            func_80050DC0( 0x1EE );
        } else {
            func_80050E04( 0x1EE );
        }
    }
    func_80050354( 1 );
    return 1;
}

/*
================
Game_UseLuckyCard

itemUseFns handler: sets the battle's state bit 6, then uses up the entry; 1, or 2 when none
are left
================
*/
s32 Game_UseLuckyCard( s32 id, s32 arg1, s32 arg2 )
{
    itemDef_t *rec;
    s32 result;

    rec = Game_GetItemDef( id );
    result = 1;
    Btl_SetBit( NULL, btlCtx->states.bits, BST_LUCKY_CARD );
    if ( Game_UseUpItem( rec ) == 0 ) {
        result = 2;
    }
    return result;
}

/*
================
Game_UseSpellItem

itemUseFns handler: when the battle's current party unit has unk_F9 1 and unk_0 2, its command
becomes kind 3 with the entry's unk_1E (func_8006F100) and func_8007D660 effect 0x26 shows it,
else effect 0x25; uses up the entry; how many are left
================
*/
s32 Game_UseSpellItem( s32 id, s32 mode, s32 target )
{
    itemDef_t *rec;
    btlCtx_t *ctx;
    btlUnit_t *unit;

    rec = Game_GetItemDef( id );
    ctx = btlCtx;
    unit = &ctx->party->unit[ctx->slot];
    if ( unit->unk_F9 == 1 && unit->slot == 2 ) {
        unit->cmd->kind = 3;
        unit->cmd->action = rec->unk_1E;
        func_8006F100( ctx, unit, 3 );
        // RULE-EXCEPTION: R25, seven arguments here and six below, in one function (6C9EC.h)
        func_8007D660( 0x26, 0, ctx->slot, unit->cmd->action, 0, 0, 0 );
    } else {
        func_8007D660( 0x25, 0, 0, 0, 0, 0 );
    }
    return Game_UseUpItem( rec );
}

/*
================
func_80047C88

Shaped as an item handler, but in no table (nothing in the binary refers to it): when the
battle's current party unit has unk_F9 1 and unk_0 2, clears its state bit 0 (UST_POISON) and runs
func_8007FA2C( 1 ). Looks item id up first (Game_GetItemDef) and drops it
================
*/
s32 func_80047C88( s32 id )
{
    btlCtx_t *ctx;
    btlUnit_t *unit;

    Game_GetItemDef( id );
    ctx = btlCtx;
    unit = &ctx->party->unit[ctx->slot];
    if ( unit->unk_F9 == 1 && unit->slot == 2 ) {
        Btl_ClearBit( unit, unit->stateBits, UST_POISON );
        func_8007FA2C( 1 );
    }
    // R36: no return; it falls off the end with $v0 live, as retail (a K&R implicit int)
}

/*
================
Game_UseSheriffWhop

itemUseFns handler: starts func_8007D660 effect 0x25 and uses up the entry; how many are left
================
*/
s32 Game_UseSheriffWhop( s32 id, s32 mode, s32 target )
{
    itemDef_t *rec;

    rec = Game_GetItemDef( id );
    func_8007D660( 0x25, 0, 0, 0, 0, 0 );
    return Game_UseUpItem( rec );
}

/*
================
Game_UseItem

Uses the entry of the current list slot (menuState->unk_C): runs its itemUseFns handler in
mode 4, on the character in party slot menuState->unk_4 unless the entry's flags have bit 3
(target -1); 0 when the slot is empty, -1 when the entry has no handler
================
*/
s32 Game_UseItem( void )
{
    s32 id;
    s32 target;

    if ( gameState.itemCounts[menuState->unk_C] == 0 ) {
        return 0;
    }
    id = menuState->unk_8;
    if ( Game_GetItemTarget( id ) & 8 ) {
        target = -1;
    } else {
        target = gameState.party.ids[menuState->unk_4];
    }
    if ( itemUseFns[id] == NULL ) {
        return -1;
    }
    return itemUseFns[id]( id, 4, target );
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", Btl_UseItem);
#ifdef NON_MATCHING
/*
================
Btl_UseItem

Uses the entry of unit's command from battle: runs its itemUseFns handler with the command's
list slot and character in the menu state, which is restored after; ctx is not read

NON_MATCHING: only the frame: retail reserves 0x20 more bytes below the saved registers
that nothing reads or writes (an unused stack area, AGENTS.md deferred decisions). make eucheck:
source (EU the same 0x20), but no type of the function or its family fills 0x20 as one type or
an array of one (the itemUseFns handlers declare only s32 ground[4]), so decision Q does not apply
================
*/
s32 Btl_UseItem( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 id;
    s32 group;
    s32 slot;
    s32 savedSlot;
    s32 savedChar;
    s32 result;

    id = unit->cmd->action;
    group = unit->cmd->targetGroup;
    slot = unit->cmd->targetSlot;
    savedSlot = menuState->unk_C;
    menuState->unk_C = unit->cmd->unk_2;
    savedChar = menuState->unk_E[0];
    menuState->unk_E[0] = unit->cmd->unk_3;
    if ( group == -3 ) {
        result = itemUseFns[id]( id, -3, 0 );
    } else if ( group == 4 ) {
        result = itemUseFns[id]( id, 4, slot );
    } else {
        result = itemUseFns[id]( id, group, slot );
    }
    menuState->unk_C = savedSlot;
    menuState->unk_E[0] = savedChar;
    return result;
}
#endif

/* ===== Spells: the handlers of the spell table and casting ===== */

/* spellFns, by spell id (spellNames): one handler per spell or per family (the attacks share
   one, the states the last ten ids inflict share another), and the casting from the menu and
   from a battle command */

/*
================
Game_GetSpellDef

The spellDefs entry of id
================
*/
spellDef_t *Game_GetSpellDef( s32 id )
{
    return &spellDefs[id];
}

/*
================
Game_IsSpellUsable

Bit 0 (bit 1 when D_800D2C50 bit 30 is clear) of the spellDefs entry of id
================
*/
s32 Game_IsSpellUsable( s32 id )
{
    u32 flags;

    flags = Game_GetSpellDef( id )->unk_6_0;
    if ( !( D_800D2C50 & 0x40000000 ) ) {
        return flags & 2;
    }
    return flags & 1;
}

/*
================
Game_GetSpellTarget

The 5-bit field at bit 2 of the spellDefs entry of id
================
*/
s32 Game_GetSpellTarget( s32 id )
{
    return Game_GetSpellDef( id )->unk_6_2;
}

/*
================
Game_CanCastSpell

1 when CHAR_CECILIA can pay the cost of spell id (spellDefs) from its mp (never while
its flags 0x30 are set)
================
*/
s32 Game_CanCastSpell( s32 id )
{
    s32 ok;

    ok = 0;
    if ( !( gameState.chars[CHAR_CECILIA].unk_1 & 0x30 ) ) {
        ok = gameState.chars[CHAR_CECILIA].mp - Game_GetSpellDef( id )->cost >= 0;
    }
    return ok;
}

/*
================
Game_PaySpell

Takes the cost of spell e from CHAR_CECILIA's mp; 1 while enough is left for
another
================
*/
s32 Game_PaySpell( spellDef_t *e )
{
    gameState.chars[CHAR_CECILIA].mp -= e->cost;
    return gameState.chars[CHAR_CECILIA].mp - e->cost >= 0;
}

/*
================
Btl_AddHp

Adds n to unit->unk_C, at most up to unit->unk_10 and at most 9999; returns what was added
================
*/
s32 Btl_AddHp( btlUnit_t *unit, s32 n )
{
    if ( unit->hp + n > unit->maxHp ) {
        n = unit->maxHp - unit->hp;
    }
    if ( n >= 10000 ) {
        n = 9999;
    }
    unit->hp += n;
    return n;
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", Spell_Heal);
#ifdef NON_MATCHING
/*
================
Spell_Heal

spellFns handler, a healing entry: takes the states the entry's masks clear off unit (in
battle) or off the characters from slot (all three when slot < 0). In battle the unit heals by
unk_8[0] times the acting unit's unk_DE[2] (ids 0x24, 0x25, 0x57: fully; not while its state
bit 9 or 1 is set; 0x27, 0x58 do not heal) and its slot is updated; 1. Elsewhere each
character heals unk_4 by unk_8[0] times character 2's stat 2 (0x25, 0x57: fully; 5, 0x25,
0x26, 0x57 skip a character with flag 0x40), then the entry is paid (Game_PaySpell); 0 when
nothing changed, 2 once the entry runs out

NON_MATCHING: registers only (call set, CFG and frame match). Retail keeps the heal amount
and the result in one register, as one variable (an R30 case, as in 97C70); with that, slot and
its clamped copy first sit in s6 and s3 where GCC gives s3 and s6, and the loop's temporaries
shift by one register. Tried: the declaration order, the amount as a ternary or inverted if.
e = ... before first = slot gives retail's prologue (slot s6, first s3: slot stays CSE's canonical
copy), but i loses its a3 preference (26 words)
Sweep 2 (2026-12-02): every scalar local declared at each other width (s32, u32, s16, u16, s8, u8;
func_8007E340 closed with a u8 flag): none closer than the base
Lane 101 (2026-12-17): result = 1 after the clamp instead of before it leaves US at 23 words and
brings EU (cdk) from 33 to 25; US and EU now show the same residue (make why: source spelling):
the slot/first prologue swap and the loop shift (retail: ch a2, ch->unk_4 a1; ours: ch a1). Tried
without effect: first = slot < 0 ? 0 : slot (before or after e), if ( slot < 0 ) first = 0,
if ( ( first = slot ) < 0 ), first/end in one if/else or with defaults and if ( slot >= 0 ) (both
much worse), end as if/else, a separate amount local (R30 split: 63 words), a pointer loop
(69), ch = gameState.chars + i, the compare and clamp operands swapped, -( hp - maxHp ).
US keeps 8 unread frame bytes (artefact; EU 0). Open
================
*/
s32 Spell_Heal( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    spellDef_t *e;
    btlCtx_t *ctx;
    btlUnit_t *actor;
    gameChar_t *ch;
    s32 first;
    s32 end;
    s32 result;
    s32 i;

    first = slot;
    e = &spellDefs[id];
    if ( first < 0 ) {
        first = 0;
    }
    end = slot < 0 ? 3 : slot + 1;
    result = 0;
    if ( D_800D2C50 & 0x40000000 ) {
        if ( unit->chr != NULL ) {
            unit->chr->unk_1 &= e->mask;
        }
        unit->stateBits[0] &= e->mask;
        unit->stateBits[1] &= e->unk_8[2];
        ctx = btlCtx;
        actor = &ctx->groups.group[ctx->group].unit[ctx->slot];
        if ( id == SPELL_HI_REVIVE || id == SPELL_HI_HEAL || id == SPELL_HI_REMEDY ) {
            result = unit->maxHp - unit->hp;
        } else {
            result = e->unk_8[0] * actor->stats[2];
        }
        if ( Btl_TestBit( unit->stateBits, UST_DOWN ) ) {
            result = 0;
        }
        if ( Btl_TestBit( unit->stateBits, UST_DISEASE ) ) {
            result = 0;
        }
        if ( id != 0x27 && id != 0x58 ) {
            unit->unk_154 = Btl_AddHp( unit, result );
            func_8007DDBC( 5, group, slot );
            func_8007012C( unit );
        }
        if ( unit->chr != NULL ) {
            func_8006D880( ctx, unit->slot );
        } else {
            func_8006D7B4( ctx, unit );
        }
        result = 1;
    } else {
        Game_CalcStats( &gameState.chars[CHAR_CECILIA], -1, -1 );
        for ( i = first; i < end; i++ ) {
            ch = &gameState.chars[i];
            if ( ch->unk_1 & ~e->mask ) {
                ch->unk_1 &= e->mask;
                result = 1;
            }
            if ( ( id == SPELL_HEAL || id == SPELL_HI_HEAL || id == SPELL_REMEDY
                   || id == SPELL_HI_REMEDY )
                 && ( ch->unk_1 & 0x40 ) ) {
                continue;
            }
            if ( e->power != 0 && ch->hp < ch->maxHp ) {
                if ( id == SPELL_HI_HEAL || id == SPELL_HI_REMEDY ) {
                    result = ch->maxHp - ch->hp;
                } else {
                    result = e->unk_8[0] * D_801064C0[0][2];
                }
                ch->hp += result;
                if ( ch->hp > ch->maxHp ) {
                    ch->hp = ch->maxHp;
                }
                result = 1;
            }
        }
        if ( result != 0 && !Game_PaySpell( e ) ) {
            result = 2;
        }
    }
    return result;
}
#endif

/*
================
Spell_Curse

spellFns handler: func_800350A8 on the game state, then pays the spellDefs entry of id
(Game_PaySpell); 1
================
*/
s32 Spell_Curse( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    func_800350A8( &gameState, 1 );
    Game_PaySpell( e );
    return 1;
}

/*
================
Spell_Escape

spellFns handler: func_80034914 on the game state, then pays the spellDefs entry of id
(Game_PaySpell); 1
================
*/
s32 Spell_Escape( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    func_80034914( &gameState );
    Game_PaySpell( e );
    return 1;
}

/*
================
Spell_Invisible

spellFns handler: func_80034DAC on the game state, then pays the spellDefs entry of id
(Game_PaySpell); 1
================
*/
s32 Spell_Invisible( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    func_80034DAC( &gameState );
    Game_PaySpell( e );
    return 1;
}

/*
================
Spell_Shield

spellFns handler: sets state bit 12 of unit and raises its value by the spellDefs entry of
id, to 1000 at most; func_8007D660 effect 0x2C shows the rise; 1
================
*/
s32 Spell_Shield( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_SHIELD );
    old = unit->stateValues[UST_SHIELD];
    unit->stateValues[UST_SHIELD] += e->power;
    if ( unit->stateValues[UST_SHIELD] > 1000 ) {
        unit->stateValues[UST_SHIELD] = 1000;
    }
    func_8007D660( 0x2C, arg2, arg3, unit->stateValues[UST_SHIELD] - old, 0, 0 );
    return 1;
}

/*
================
Spell_Protect

spellFns handler: sets state bit 16 of unit and raises its value by the spellDefs entry of
id, to 1000 at most; func_8007D660 effect 0x2B shows the rise; 1
================
*/
s32 Spell_Protect( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_PROTECT );
    old = unit->stateValues[UST_PROTECT];
    unit->stateValues[UST_PROTECT] += e->power;
    if ( unit->stateValues[UST_PROTECT] > 1000 ) {
        unit->stateValues[UST_PROTECT] = 1000;
    }
    func_8007D660( 0x2B, arg2, arg3, unit->stateValues[UST_PROTECT] - old, 0, 0 );
    return 1;
}

/*
================
Spell_Suction

spellFns handler: sets state bit 17 of unit, its counter from the spellDefs entry of id; 1
================
*/
s32 Spell_Suction( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_SUCTION );
    unit->stateTimers[UST_SUCTION] = e->unk_8[0];
    return 1;
}

/*
================
Spell_Hide

spellFns handler: sets state bit 18 of the unit (Btl_SetBit); 1
================
*/
s32 Spell_Hide( btlUnit_t *unit )
{
    Btl_SetBit( unit, unit->stateBits, UST_HIDE );
    return 1;
}

/*
================
Spell_Revive

spellFns handler: clears state bit 9 of the unit and heals it by three times its stat
unk_DE[1], up to unk_10; shows the amount healed (func_8007DDBC kind 5 at group, slot); 1
================
*/
s32 Spell_Revive( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t *ctx;
    s32 old;

    ctx = btlCtx;
    Btl_ClearBit( unit, unit->stateBits, UST_DOWN );
    old = unit->hp;
    unit->hp += unit->stats[1] * 3;
    if ( unit->hp > unit->maxHp ) {
        unit->hp = unit->maxHp;
    }
    unit->unk_154 = unit->hp - old;
    func_8007DDBC( 5, group, slot );
    func_8007012C( unit );
    if ( unit->chr != NULL ) {
        func_8006D880( ctx, unit->slot );
    }
    return 1;
}

/*
================
Spell_Awaken

spellFns handler: sets the battle's state bit 0 and clears state bit 8 of every unit of
group 4; 1
================
*/
s32 Spell_Awaken( btlUnit_t *unit, s32 id )
{
    btlCtx_t *ctx;
    btlUnit_t *u;
    s32 i;

    ctx = btlCtx;
    Btl_SetBit( NULL, ctx->states.bits, BST_AWAKEN );
    for ( i = 0; i < ctx->groups.group[GROUP_PARTY].count; i++ ) {
        u = &ctx->groups.group[GROUP_PARTY].unit[ctx->groups.group[GROUP_PARTY].ids[i]];
        Btl_ClearBit( u, u->stateBits, UST_SLEEP );
    }
    return 1;
}

/*
================
Spell_Field

spellFns handler: sets one of the battle's flag bits 1..7 (value 1 of the battle's state
record): the one of the status mask of the unit's entry (itemDefs unk_2.byte[1]) when the
current unit has a definition and that bit is still clear, else a random clear one;
func_8007D660 effect 0x36 shows it; 1
================
*/
s32 Spell_Field( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    btlCtx_t *ctx;
    btlUnit_t *cur;
    btlStates_t *state;
    s32 i;      // RULE-EXCEPTION: R30, the entry, then the loop counter: retail keeps both in a1
    u16 flags;
    s32 n;

    ctx = btlCtx;
    n = 0;
    cur = &ctx->groups.group[ctx->group].unit[ctx->slot];
    state = &ctx->states;
    if ( cur->chr != NULL ) {
        i = unit->chr->equip[EQUIP_ACCESSORY];
        if ( i >= 0 ) {
            n = itemDefs[i].unk_2.byte[1];
        }
    }
    if ( n == 0 || ( state->values[1] & n ) ) {
        n = rand() % 7;
        flags = state->values[1];
        for ( i = 0; i < 7; i++ ) {
            if ( !( ( flags >> ( n + 1 ) ) & 1 ) ) {
                break;
            }
            n = ( n + 1 ) % 7;
        }
        state->values[1] = flags | ( 1 << ( n + 1 ) );
    } else {
        state->values[1] |= n;
        // RULE-EXCEPTION: R30, retail turns the mask into its bit number in the same register
        for ( i = 0; i < 7; i++ ) {
            if ( ( n >> ( i + 1 ) ) & 1 ) {
                n = i;
                break;
            }
        }
    }
    func_8007D660( 0x36, arg2, arg3, n + 1, 0, 0 );
    return 1;
}

/*
================
Spell_DarkBlow

spellFns handler: clears state bit 21 of unit, sets bit 20, and starts func_8007D660 effect
0x2E; 1
================
*/
s32 Spell_DarkBlow( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    Btl_ClearBit( unit, unit->stateBits, UST_LIGHT_BLOW );
    Btl_SetBit( unit, unit->stateBits, UST_DARK_BLOW );
    func_8007D660( 0x2E, arg2, arg3, 0, 0, 0 );
    return 1;
}

/*
================
Spell_LightBlow

spellFns handler: clears state bit 20 of unit, sets bit 21, and starts func_8007D660 effect
0x2D; 1
================
*/
s32 Spell_LightBlow( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    Btl_ClearBit( unit, unit->stateBits, UST_DARK_BLOW );
    Btl_SetBit( unit, unit->stateBits, UST_LIGHT_BLOW );
    func_8007D660( 0x2D, arg2, arg3, 0, 0, 0 );
    return 1;
}

/*
================
Spell_Rage

spellFns handler: sets state bit 22 of unit and raises its value by the spellDefs entry of
id, to 10000 at most; func_8007D660 effect 0x2F shows the rise; 1
================
*/
s32 Spell_Rage( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_RAGE );
    old = unit->stateValues[UST_RAGE];
    unit->stateValues[UST_RAGE] += e->power;
    if ( unit->stateValues[UST_RAGE] > 10000 ) {
        unit->stateValues[UST_RAGE] = 10000;
    }
    func_8007D660( 0x2F, arg2, arg3, unit->stateValues[UST_RAGE] - old, 0, 0 );
    return 1;
}

/*
================
Spell_Reflect

spellFns handler: sets state bit 23 of unit, its counter from the spellDefs entry of id; 1
================
*/
s32 Spell_Reflect( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_REFLECT );
    unit->stateTimers[UST_REFLECT] = e->unk_8[0];
    return 1;
}

/*
================
Spell_AirScreen

spellFns handler: sets state bit 24 of unit and raises its value by the spellDefs entry of
id, to 100 at most; func_8007D660 effect 0x31 shows the rise; 1
================
*/
s32 Spell_AirScreen( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_AIR_SCREEN );
    old = unit->stateValues[UST_AIR_SCREEN];
    unit->stateValues[UST_AIR_SCREEN] += e->power;
    if ( unit->stateValues[UST_AIR_SCREEN] > 100 ) {
        unit->stateValues[UST_AIR_SCREEN] = 100;
    }
    func_8007D660( 0x31, arg2, arg3, unit->stateValues[UST_AIR_SCREEN] - old, 0, 0 );
    return 1;
}

/*
================
Spell_Quick

spellFns handler: sets state bit 14 of unit and raises its value by the spellDefs entry of
id, to 1000 at most; func_8007D660 effect 0x30 shows the rise; 1
================
*/
s32 Spell_Quick( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_QUICK );
    old = unit->stateValues[UST_QUICK];
    unit->stateValues[UST_QUICK] += e->power;
    if ( unit->stateValues[UST_QUICK] > 1000 ) {
        unit->stateValues[UST_QUICK] = 1000;
    }
    func_8007D660( 0x30, arg2, arg3, unit->stateValues[UST_QUICK] - old, 0, 0 );
    return 1;
}

/*
================
Spell_ArmDown

spellFns handler: by the chance in the spellDefs entry of id, sets state bit 12 of unit and
lowers its value by the entry's amount, to -100 at least; func_8007D660 effect 0x33 shows the
drop; 1
================
*/
s32 Spell_ArmDown( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    if ( Btl_Chance( 100, e->unk_8[1] ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_SHIELD );
        old = unit->stateValues[UST_SHIELD];
        unit->stateValues[UST_SHIELD] -= e->power;
        if ( unit->stateValues[UST_SHIELD] < -100 ) {
            unit->stateValues[UST_SHIELD] = -100;
        }
        func_8007D660( 0x33, arg2, arg3, old - unit->stateValues[UST_SHIELD], 0, 0 );
    }
    return 1;
}

/*
================
Spell_SlowDown

spellFns handler: by the chance in the spellDefs entry of id, sets state bit 14 of unit and
lowers its value by the entry's amount, to -100 at least; func_8007D660 effect 0x32 shows the
drop; 1
================
*/
s32 Spell_SlowDown( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    if ( Btl_Chance( 100, e->unk_8[1] ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_QUICK );
        old = unit->stateValues[UST_QUICK];
        unit->stateValues[UST_QUICK] -= e->power;
        if ( unit->stateValues[UST_QUICK] < -100 ) {
            unit->stateValues[UST_QUICK] = -100;
        }
        func_8007D660( 0x32, arg2, arg3, old - unit->stateValues[UST_QUICK], 0, 0 );
    }
    return 1;
}

/*
================
Spell_Sleep

spellFns handler: unless the unit's stats have flag 0x8000 or Btl_ResistsState refuses mode 8,
sets its state bit 8 by the chance in the spellDefs entry of id, with the entry's counter, as
Spell_TryState does for mode 8; 1
================
*/
s32 Spell_Sleep( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t *ctx;
    spellDef_t *e;

    ctx = btlCtx;
    e = &spellDefs[id];
    if ( !( unit->def->unk_88 & 0x8000 ) && !Btl_ResistsState( unit, UST_SLEEP )
         && Btl_Chance( 100, e->unk_8[1] ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_SLEEP );
        unit->stateTimers[UST_SLEEP] = e->unk_8[0];
        func_8006DE08( 0, group, slot );
        func_8006DEA4( 0, group, slot );
        Btl_ClearBit( unit, unit->stateBits, 0x2B );
        func_8006DCA0( ctx, unit->objId, -1, 1 );
    }
    return 1;
}

/*
================
Spell_Analyze

Returns 1
================
*/
s32 Spell_Analyze( void )
{
    return 1;
}

/*
================
Btl_ClearBoosts

Clears a fixed set of unit's state bits: 11..14, 16, 24 and 28 only while their value is not
negative, 17, 22, 23, 30, 31, 46, 47 with their counter, 40 with its value, 18 with its
model record (func_80080800); and the battle's state bit 1
================
*/
void Btl_ClearBoosts( btlUnit_t *unit )
{
    btlStates_t *state;

    state = &btlCtx->states;
    if ( Btl_TestBit( unit->stateBits, UST_SHIELD ) && unit->stateValues[UST_SHIELD] >= 0 ) {
        Btl_ClearBit( unit, unit->stateBits, UST_SHIELD );
    }
    if ( Btl_TestBit( unit->stateBits, UST_PROTECT ) && unit->stateValues[UST_PROTECT] >= 0 ) {
        Btl_ClearBit( unit, unit->stateBits, UST_PROTECT );
    }
    if ( Btl_TestBit( unit->stateBits, UST_HYPER ) && unit->stateValues[UST_HYPER] >= 0 ) {
        Btl_ClearBit( unit, unit->stateBits, UST_HYPER );
    }
    if ( Btl_TestBit( unit->stateBits, UST_QUICK ) && unit->stateValues[UST_QUICK] >= 0 ) {
        Btl_ClearBit( unit, unit->stateBits, UST_QUICK );
    }
    if ( Btl_TestBit( unit->stateBits, UST_AIR_SCREEN )
         && unit->stateValues[UST_AIR_SCREEN] >= 0 ) {
        Btl_ClearBit( unit, unit->stateBits, UST_AIR_SCREEN );
    }
    if ( Btl_TestBit( unit->stateBits, 13 ) && unit->stateValues[13] >= 0 ) {
        Btl_ClearBit( unit, unit->stateBits, 13 );
    }
    // BUG: clears bit 13 again where the counter is bit 17's
    if ( Btl_TestBit( unit->stateBits, UST_SUCTION ) ) {
        unit->stateTimers[UST_SUCTION] = 0;
        Btl_ClearBit( unit, unit->stateBits, 13 );
    }
    if ( Btl_TestBit( unit->stateBits, UST_DARK_BLOW ) ) {
        Btl_ClearBit( unit, unit->stateBits, UST_DARK_BLOW );
    }
    if ( Btl_TestBit( unit->stateBits, UST_LIGHT_BLOW ) ) {
        Btl_ClearBit( unit, unit->stateBits, UST_LIGHT_BLOW );
    }
    if ( Btl_TestBit( unit->stateBits, UST_RAGE ) ) {
        unit->stateTimers[UST_RAGE] = 0;
        Btl_ClearBit( unit, unit->stateBits, UST_RAGE );
    }
    if ( Btl_TestBit( unit->stateBits, UST_REFLECT ) ) {
        unit->stateTimers[UST_REFLECT] = 0;
        Btl_ClearBit( unit, unit->stateBits, UST_REFLECT );
    }
    if ( Btl_TestBit( unit->stateBits, UST_LIFE_GUARD ) ) {
        Btl_ClearBit( unit, unit->stateBits, UST_LIFE_GUARD );
    }
    if ( Btl_TestBit( unit->stateBits, UST_SOUL_GUARD ) ) {
        unit->stateTimers[UST_SOUL_GUARD] = 0;
        Btl_ClearBit( unit, unit->stateBits, UST_SOUL_GUARD );
    }
    if ( Btl_TestBit( unit->stateBits, UST_COUNTER_UP )
         && unit->stateValues[UST_COUNTER_UP] >= 0 ) {
        Btl_ClearBit( unit, unit->stateBits, UST_COUNTER_UP );
    }
    if ( Btl_TestBit( unit->stateBits, UST_BOMB ) ) {
        Btl_ClearBit( unit, unit->stateBits, UST_BOMB );
    }
    if ( Btl_TestBit( unit->stateBits, UST_LOCK_STATE ) ) {
        unit->stateTimers[UST_LOCK_STATE] = 0;
        Btl_ClearBit( unit, unit->stateBits, UST_LOCK_STATE );
    }
    if ( Btl_TestBit( unit->stateBits, UST_DUMMY_DOLL ) ) {
        unit->stateValues[UST_DUMMY_DOLL] = 0;
        Btl_ClearBit( unit, unit->stateBits, UST_DUMMY_DOLL );
    }
    if ( Btl_TestBit( unit->stateBits, UST_HIDE ) ) {
        Btl_ClearBit( unit, unit->stateBits, UST_HIDE );
        func_80080800( unit, &btlObjs[unit->objId] );
    }
    if ( Btl_TestBit( state->bits, 1 ) ) {
        Btl_ClearBit( NULL, state->bits, 1 );
    }
    if ( Btl_TestBit( unit->stateBits, 46 ) ) {
        unit->stateTimers[46] = 0;
        Btl_ClearBit( unit, unit->stateBits, 46 );
    }
    if ( Btl_TestBit( unit->stateBits, 47 ) ) {
        unit->stateTimers[47] = 0;
        Btl_ClearBit( unit, unit->stateBits, 47 );
    }
}

/*
================
Spell_Dispell

spellFns handler: by the spellDefs chance of id, clears a set of the unit's states
(Btl_ClearBoosts) and starts func_8007D660 effect 0x35; 1
================
*/
s32 Spell_Dispell( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    if ( Btl_Chance( 100, spellDefs[id].unk_8[1] ) ) {
        Btl_ClearBoosts( unit );
        func_8007D660( 0x35, group, slot, 0, 0, 0 );
        func_8006D7B4( ctx, unit );
    }
    return 1;
}

/*
================
Spell_Prison

spellFns handler: unless the unit's stats have flag 0x8000 or its unk_F5 bit 25 is set, sets
its state bit 25 by the chance in the spellDefs entry of id, with the entry's counter; 1
================
*/
s32 Spell_Prison( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    if ( !( unit->def->unk_88 & 0x8000 ) && !Btl_TestBit( unit->unk_F5, 25 )
         && Btl_Chance( 100, e->unk_8[1] ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_PRISON );
        unit->stateTimers[UST_PRISON] = e->unk_8[0];
    }
    return 1;
}

/*
================
Spell_Flash

spellFns handler: unless Btl_ResistsState refuses mode 7, sets state bit 7 of unit by the
chance in the spellDefs entry of id, then func_8006D880 for its slot when it has a definition
and func_8007D660 effect 0x45; 1
================
*/
s32 Spell_Flash( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    btlCtx_t *ctx;
    spellDef_t *e;

    ctx = btlCtx;
    e = &spellDefs[id];
    if ( !Btl_ResistsState( unit, UST_FLASH ) && Btl_Chance( 100, e->unk_8[1] ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_FLASH );
        if ( unit->chr != NULL ) {
            func_8006D880( ctx, unit->slot );
        }
        func_8007D660( 0x45, arg2, arg3, 0, 0, 0 );
    }
    return 1;
}

/*
================
Spell_Confusion

spellFns handler: unless the unit's stats have flag 0x8000 or Btl_ResistsState refuses mode 4,
sets its state bit 4 by the chance in the spellDefs entry of id, with the entry's counter, as
Spell_TryState does for mode 4; 1
================
*/
s32 Spell_Confusion( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t *ctx;
    spellDef_t *e;

    ctx = btlCtx;
    e = &spellDefs[id];
    if ( !( unit->def->unk_88 & 0x8000 ) && !Btl_ResistsState( unit, UST_CONFUSION )
         && Btl_Chance( 100, e->unk_8[1] ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_CONFUSION );
        unit->stateTimers[UST_CONFUSION] = e->unk_8[0];
        if ( Btl_TestBit( unit->stateBits, UST_NULLIFY )
             || Btl_TestBit( unit->stateBits, UST_SLEEP ) ) {
            func_8006DE08( 0, unit->group, unit->slot );
        } else {
            func_80083B1C( ctx, unit->cmds );
        }
        unit->unk_10D = 0;
        func_8006DEA4( 0, group, slot );
    }
    return 1;
}

/*
================
Spell_Silence

spellFns handler: unless the unit's stats have flag 0x8000 or Btl_ResistsState refuses mode 2,
sets its state bit 2 by the chance in the spellDefs entry of id and starts func_8007D660
effect 0x34; 1
================
*/
s32 Spell_Silence( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;

    e = &spellDefs[id];
    if ( !( unit->def->unk_88 & 0x8000 ) && !Btl_ResistsState( unit, UST_SILENCE )
         && Btl_Chance( 100, e->unk_8[1] ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_SILENCE );
        func_8007D660( 0x34, arg2, arg3, 0, 0, 0 );
    }
    return 1;
}

/*
================
Spell_LifeGuard

spellFns handler: sets state bit 26 of the unit (Btl_SetBit); 1
================
*/
s32 Spell_LifeGuard( btlUnit_t *unit )
{
    Btl_SetBit( unit, unit->stateBits, UST_LIFE_GUARD );
    return 1;
}

/*
================
Spell_Hyper

spellFns handler: unless state bit 11 of unit is set, sets it, raises its value by the
spellDefs entry of id (to 100 at most), takes its counter from the entry and starts
func_8007D660 effect 0x39; 1
================
*/
s32 Spell_Hyper( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;

    e = &spellDefs[id];
    if ( !Btl_TestBit( unit->stateBits, UST_HYPER ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_HYPER );
        unit->stateValues[UST_HYPER] += e->power;
        if ( unit->stateValues[UST_HYPER] > 100 ) {
            unit->stateValues[UST_HYPER] = 100;
        }
        unit->stateTimers[UST_HYPER] = e->unk_8[0];
        func_8007D660( 0x39, arg2, arg3, 0, 0, 0 );
    }
    return 1;
}

/*
================
Spell_CounterUp

spellFns handler: sets state bit 28 of unit and raises its value by the spellDefs entry of
id, to 100 at most; func_8007D660 effect 0x3A shows the rise; 1
================
*/
s32 Spell_CounterUp( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_COUNTER_UP );
    old = unit->stateValues[UST_COUNTER_UP];
    unit->stateValues[UST_COUNTER_UP] += e->power;
    if ( unit->stateValues[UST_COUNTER_UP] > 100 ) {
        unit->stateValues[UST_COUNTER_UP] = 100;
    }
    func_8007D660( 0x3A, arg2, arg3, unit->stateValues[UST_COUNTER_UP] - old, 0, 0 );
    return 1;
}

/*
================
Spell_AntiMagic

spellFns handler: sets the battle's state bit 2, its counter from the spellDefs entry of id; 1
================
*/
s32 Spell_AntiMagic( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;
    btlCtx_t *ctx;

    e = &spellDefs[id];
    ctx = btlCtx;
    Btl_SetBit( NULL, ctx->states.bits, BST_ANTI_MAGIC );
    ctx->states.timers[BST_ANTI_MAGIC] = e->unk_8[0];
    return 1;
}

/*
================
Spell_Bomb

spellFns handler: sets state bit 29 of the unit (Btl_SetBit); 1
================
*/
s32 Spell_Bomb( btlUnit_t *unit )
{
    Btl_SetBit( unit, unit->stateBits, UST_BOMB );
    return 1;
}

/*
================
Spell_SoulGuard

spellFns handler: sets state bit 30 of unit, its counter from the spellDefs entry of id; 1
================
*/
s32 Spell_SoulGuard( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_SOUL_GUARD );
    unit->stateTimers[UST_SOUL_GUARD] = e->unk_8[0];
    return 1;
}

/*
================
Spell_LockState

spellFns handler: sets state bit 31 of unit, its counter from the spellDefs entry of id; 1
================
*/
s32 Spell_LockState( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    Btl_SetBit( unit, unit->stateBits, UST_LOCK_STATE );
    unit->stateTimers[UST_LOCK_STATE] = e->unk_8[0];
    return 1;
}

/*
================
Spell_DummyDoll

Sets state bit 0x28 of unit, with unit->unk_10 as its value
================
*/
s32 Spell_DummyDoll( btlUnit_t *unit )
{
    Btl_SetBit( unit, unit->stateBits, UST_DUMMY_DOLL );
    unit->stateValues[UST_DUMMY_DOLL] = unit->maxHp;
    return 1;
}

/*
================
Spell_Eraser

spellFns handler: unless the unit's stats have flag 0x8000, sets its state bit 42 and starts
func_8007D660 effect 0x3E; 1
================
*/
s32 Spell_Eraser( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    if ( !( unit->def->unk_88 & 0x8000 ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_ERASER );
        func_8007D660( 0x3E, arg2, arg3, 0, 0, 0 );
    }
    return 1;
}

/*
================
Spell_LifeDrain

spellFns handler: gives unit a share of what the acting unit lacks of its unk_10 (half of it
over group's unit count, plus 1, at most unit->unk_C), kept in both units' unk_154; 1
================
*/
s32 Spell_LifeDrain( btlUnit_t *unit, s32 id, s32 group )
{
    btlCtx_t *ctx;
    btlGroup_t *grp;
    btlUnit_t *actor;
    s32 lack;
    s32 n;
    s32 share;

    ctx = btlCtx;
    grp = &ctx->groups.group[group];
    actor = &ctx->groups.group[ctx->group].unit[ctx->slot];
    lack = actor->maxHp - actor->hp;
    n = lack / 2 / grp->count + 1;
    share = unit->hp;
    if ( n < share ) {
        share = n;
    }
    if ( actor->hp + actor->unk_154 + share > actor->maxHp ) {
        share = lack - actor->unk_154;
    }
    unit->unk_154 = share;
    actor->unk_154 += share;
    return 1;
}

/*
================
Spell_Banish

spellFns handler: unless the unit's stats have flag 0x8000, its unk_F5 bit 24 or its state
bit 32 is set, sets state bit 32 by the chance in the spellDefs entry of id and quarters its
unk_14 and unk_C (unk_C at least 1); 1
================
*/
s32 Spell_Banish( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    if ( !( unit->def->unk_88 & 0x8000 ) && !Btl_TestBit( unit->unk_F5, 24 )
         && !Btl_TestBit( unit->stateBits, UST_BANISH ) && Btl_Chance( 100, e->unk_8[1] ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_BANISH );
        unit->mp /= 4;
        unit->hp /= 4;
        if ( unit->hp <= 0 ) {
            unit->hp = 1;
        }
    }
    return 1;
}

/*
================
Spell_MpDrain

spellFns handler: takes from unit's unk_14 a random share (10..30 over group's unit count,
plus 1, at most unit->unk_14) for the acting unit, up to what it lacks of its unk_18; 1
================
*/
s32 Spell_MpDrain( btlUnit_t *unit, s32 id, s32 group )
{
    btlCtx_t *ctx;
    btlGroup_t *grp;
    btlUnit_t *actor;
    s32 n;
    s32 share;

    ctx = btlCtx;
    grp = &ctx->groups.group[group];
    actor = &ctx->groups.group[ctx->group].unit[ctx->slot];
    n = ( rand() % 21 + 10 ) / grp->count + 1;
    share = unit->mp;
    if ( n < share ) {
        share = n;
    }
    if ( actor->mp + actor->unk_154 + share > actor->maxMp ) {
        share = actor->maxMp - actor->mp - actor->unk_154;
    }
    unit->unk_154 = share;
    func_8007DDBC( 4, unit->group, unit->slot );
    unit->mp -= unit->unk_154;
    func_800701A8( unit );
    unit->unk_154 = 0;
    actor->unk_154 += share;
    return 1;
}

/*
================
Spell_Attack

D_800C83xx handler: the unit's unk_154 from func_80081D3C with flag 1; 1
================
*/
s32 Spell_Attack( btlUnit_t *unit )
{
    unit->unk_154 = func_80081D3C( btlCtx, unit, 1 );
    return 1;
}

/*
================
Spell_TryState

Sets state bit mode of unit by the chance in the spellDefs entry of id (unless Btl_ResistsState
refuses it), with the follow-up of modes 3, 4 and 8; mode 9 fails while unit has state bit 30
or its unk_F5 bit 11. Returns whether the bit is set
================
*/
s32 Spell_TryState( btlUnit_t *unit, s32 id, s32 mode )
{
    spellDef_t *e;
    btlCtx_t *ctx;
    u8 *bits;

    e = &spellDefs[id];
    ctx = btlCtx;
    if ( mode == UST_DOWN && ( Btl_TestBit( unit->stateBits, UST_SOUL_GUARD )
                               || Btl_TestBit( unit->unk_F5, 11 ) ) ) {
        return 0;
    }
    if ( Btl_Chance( 100, e->unk_8[1] ) && !Btl_ResistsState( unit, mode ) ) {
        bits = unit->stateBits;
        Btl_SetBit( unit, bits, mode );
        switch ( mode ) {
        case UST_NULLIFY:
            unit->stateTimers[UST_NULLIFY] = -6;
            func_8006DE08( 0, unit->group, unit->slot );
            func_8006DEA4( 0, unit->group, unit->slot );
            Btl_ClearBit( unit, bits, 0x2B );
            break;
        case UST_CONFUSION:
            unit->stateTimers[UST_CONFUSION] = -4;
            if ( Btl_TestBit( bits, UST_NULLIFY ) || Btl_TestBit( bits, UST_SLEEP ) ) {
                func_8006DE08( 0, unit->group, unit->slot );
            } else {
                func_80083B1C( ctx, unit->cmds );
            }
            unit->unk_10D = 0;
            func_8006DEA4( 0, unit->group, unit->slot );
            break;
        case UST_SLEEP:
            unit->stateTimers[UST_SLEEP] = -3;
            func_8006DE08( 0, unit->group, unit->slot );
            func_8006DEA4( 0, unit->group, unit->slot );
            Btl_ClearBit( unit, bits, 0x2B );
            func_8006DCA0( ctx, unit->objId, -1, 1 );
            break;
        }
    }
    return Btl_TestBit( unit->stateBits, mode );
}

/*
================
Spell_Poison

spellFns handler: Spell_TryState with mode 0, then func_8006D880 for the unit's slot when it has
a definition; 1
================
*/
s32 Spell_Poison( btlUnit_t *unit, s32 id )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    Spell_TryState( unit, id, UST_POISON );
    if ( unit->chr != NULL ) {
        func_8006D880( ctx, unit->slot );
    }
    return 1;
}

/*
================
Spell_Nullify

spellFns handler: Spell_TryState with mode 3
================
*/
s32 Spell_Nullify( btlUnit_t *unit, s32 id )
{
    return Spell_TryState( unit, id, UST_NULLIFY );
}

/*
================
Spell_SleepState

spellFns handler: Spell_TryState with mode 8
================
*/
s32 Spell_SleepState( btlUnit_t *unit, s32 id )
{
    return Spell_TryState( unit, id, UST_SLEEP );
}

/*
================
Spell_ConfusionState

spellFns handler: Spell_TryState with mode 4
================
*/
s32 Spell_ConfusionState( btlUnit_t *unit, s32 id )
{
    return Spell_TryState( unit, id, UST_CONFUSION );
}

/*
================
Spell_Amnesia

spellFns handler: Spell_TryState with mode 5
================
*/
s32 Spell_Amnesia( btlUnit_t *unit, s32 id )
{
    return Spell_TryState( unit, id, UST_AMNESIA );
}

/*
================
Spell_Disease

spellFns handler: Spell_TryState with mode 1, then func_8006D880 for the unit's slot when it has
a definition; 1
================
*/
s32 Spell_Disease( btlUnit_t *unit, s32 id )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    Spell_TryState( unit, id, UST_DISEASE );
    if ( unit->chr != NULL ) {
        func_8006D880( ctx, unit->slot );
    }
    return 1;
}

/*
================
Spell_SilenceState

spellFns handler: Spell_TryState with mode 2
================
*/
s32 Spell_SilenceState( btlUnit_t *unit, s32 id )
{
    return Spell_TryState( unit, id, UST_SILENCE );
}

/*
================
Spell_BadOmen

spellFns handler: Spell_TryState with mode 6
================
*/
s32 Spell_BadOmen( btlUnit_t *unit, s32 id )
{
    return Spell_TryState( unit, id, UST_BAD_OMEN );
}

/*
================
Spell_Heavy

spellFns handler: by the chance in the spellDefs entry of id, sets state bit 14 of unit and
lowers its value by the entry's amount, to -100 at least; func_8007D660 effect 0x32 shows the
drop; 1
================
*/
s32 Spell_Heavy( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    if ( Btl_Chance( 100, e->unk_8[1] ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_QUICK );
        old = unit->stateValues[UST_QUICK];
        unit->stateValues[UST_QUICK] -= e->power;
        if ( unit->stateValues[UST_QUICK] < -100 ) {
            unit->stateValues[UST_QUICK] = -100;
        }
        func_8007D660( 0x32, arg2, arg3, old - unit->stateValues[UST_QUICK], 0, 0 );
    }
    return 1;
}

/*
================
func_8004A338

spellFns handler: when Spell_TryState sets state bit 9 of unit, func_80080EC4 shows it and
unk_154 takes the unit's unk_C, else -1
================
*/
void func_8004A338( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    if ( Spell_TryState( unit, id, UST_DOWN ) ) {
        func_80080EC4( ctx, group, slot );
        unit->unk_154 = unit->hp;
    } else {
        unit->unk_154 = -1;
    }
}

/*
================
Game_CastSpell

Uses entry menuState->unk_E[2] from the menu with its spellFns handler (no unit, mode 4) on
the character in party slot menuState->unk_4 unless the entry's flags have bit 3 (target
-1); 0 when Game_CanCastSpell refuses it, -1 when the entry has no handler
================
*/
s32 Game_CastSpell( void )
{
    s32 id;
    s32 target;

    id = menuState->unk_E[2];
    if ( !Game_CanCastSpell( id ) ) {
        return 0;
    }
    if ( Game_GetSpellTarget( id ) & 8 ) {
        target = -1;
    } else {
        target = gameState.party.ids[menuState->unk_4];
    }
    if ( spellFns[id] == NULL ) {
        return -1;
    }
    return spellFns[id]( NULL, id, 4, target );
}

/*
================
Btl_IsMagicBlocked

1 while the battle's state bit 2 is set, except for unit 2 with unk_F9 at 1 in group 4: any unit
of another group counts, and in group 4 every other one
================
*/
s32 Btl_IsMagicBlocked( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 result;

    result = 0;
    if ( Btl_TestBit( ctx->states.bits, BST_ANTI_MAGIC ) ) {
        if ( ctx->group != GROUP_PARTY ) {
            result = 1;
        } else if ( unit->unk_F9 != 1 || unit->slot != 2 ) {
            result = 1;
        }
    }
    return result;
}

/*
================
Btl_CastSpell

Runs the acting unit's entry command (its unk_128) through the spellFns handlers: ids 6, 7
and 0x29 once, on the acting unit; the others on the target (group unk_4, slot unk_6), or on
every unit of the target groups when the slot is negative (every group in ctx->groups.ids when the
group is too). A target must be alive (unk_C) unless the id is 4, 0x24 or 0x47; a target
with flag 0x40 only shows the effect when func_80081ED4 lets it through, which otherwise gives
Spell_AbsorbMp instead of the handler. Ids 0x33 and 0x3C then show what the acting unit gained.
Nothing while Btl_IsMagicBlocked holds the battle (1); else the last handler's result
================
*/
s32 Btl_CastSpell( btlCtx_t *ctx )
{
    btlUnit_t *actor;
    btlUnit_t *unit;
    s32 result;
    s32 group;
    s32 slot;
    s32 first;
    s32 end;
    s32 i;
    s32 k;
    s32 id;

    actor = &ctx->groups.group[ctx->group].unit[ctx->slot];
    id = actor->cmd->action;
    if ( Btl_IsMagicBlocked( ctx, actor ) ) {
        return 1;
    }
    if ( id == 0x33 || id == 0x3C ) {
        actor->unk_154 = 0;
    }
    if ( id == 6 || id == 7 || id == 0x29 ) {
        result = spellFns[id]( actor, id, actor->cmd->targetGroup, actor->cmd->targetSlot );
    } else {
        if ( actor->cmd->targetSlot < 0 ) {
            if ( actor->cmd->targetGroup < 0 ) {
                first = 0;
                end = ctx->groups.count;
            } else {
                first = actor->cmd->targetGroup;
                end = first + 1;
            }
            for ( k = first; k < end; k++ ) {
                group = actor->cmd->targetGroup < 0 ? ctx->groups.ids[k] : actor->cmd->targetGroup;
                for ( i = 0; i < ctx->groups.group[group].count; i++ ) {
                    slot = ctx->groups.group[group].ids[i];
                    unit = &ctx->groups.group[group].unit[slot];
                    if ( unit->hp != 0 || id == 4 || id == 0x24 || id == 0x47 ) {
                        if ( !( unit->flags & 0x40 ) ) {
                            if ( func_80081ED4( ctx, group, slot, id ) ) {
                                result = Spell_AbsorbMp( unit, id, group, slot );
                            } else {
                                result = spellFns[id]( unit, id, group, slot );
                            }
                        } else if ( func_80081ED4( ctx, group, slot, id ) ) {
                            func_80089394( func_80071AAC( unit ) );
                        }
                    }
                }
            }
        } else {
            slot = actor->cmd->targetSlot;
            group = actor->cmd->targetGroup;
            unit = &ctx->groups.group[group].unit[slot];
            if ( unit->hp != 0 || id == 4 || id == 0x24 || id == 0x47 ) {
                if ( !( unit->flags & 0x40 ) ) {
                    if ( func_80081ED4( ctx, group, slot, id ) ) {
                        result = Spell_AbsorbMp( unit, id, group, slot );
                    } else {
                        result = spellFns[id]( unit, id, group, slot );
                    }
                } else if ( func_80081ED4( ctx, group, slot, id ) ) {
                    func_80089394( func_80071AAC( unit ) );
                }
            }
        }
        if ( id == 0x33 ) {
            func_8007DDBC( 5, actor->group, actor->slot );
            actor->hp += actor->unk_154;
            actor->unk_154 = 0;
            func_8007012C( actor );
            if ( actor->chr != NULL ) {
                func_8006D880( ctx, actor->slot );
            }
        }
        if ( id == 0x3C ) {
            func_8007DDBC( 5, actor->group, actor->slot );
            actor->mp += actor->unk_154;
            actor->unk_154 = 0;
            func_800701A8( actor );
        }
    }
    func_8007FA2C( 1 );
    // BUG: result is unset when no handler ran; every caller drops it
    return result;
}

/*
================
Spell_AbsorbMp

spellFns handler: raises unit's unk_14 by the spellDefs entry of id, to its unk_18 at most;
func_8007DDBC kind 5 shows the rise (unk_154 for the call), then func_800701A8 and
func_80089394 on its btlObjs record; 1
================
*/
s32 Spell_AbsorbMp( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    old = unit->mp;
    unit->mp += e->cost;     // the cost byte doubles as the MP it gives
    if ( unit->mp > unit->maxMp ) {
        unit->mp = unit->maxMp;
    }
    unit->unk_154 = unit->mp - old;
    func_8007DDBC( 5, arg2, arg3 );
    unit->unk_154 = 0;
    func_800701A8( unit );
    func_80089394( func_80071AAC( unit ) );
    return 1;
}

/* ===== Field: the tools ===== */

/* The player's tool action (fldPlayer_t.act, kind = toolNames id: Bombs .. Wand) */

/*
================
func_8004A9F8

Clears D_800D2F1E..D_800D2F6E
================
*/
void func_8004A9F8( void )
{
    D_800D2F26 = 0;
    D_800D2F38 = 0;
    D_800D2F2E = 0;
    D_800D2F24 = 0;
    D_800D2F2C = 0;
    D_800D2F34 = 0;
    D_800D2F6C = 0;
    D_800D2F6E = 0;
    D_800D2F1E = 0;
}

/*
================
func_8004AA24

When the actor rec touches has flag 0x80000: sets its unk_64 and calls func_800500F4 with its
kind and 0x1E7; 1 when it did
================
*/
s32 func_8004AA24( fldPlace_t *rec )
{
    fldActor_t *actor;
    s32 result;

    result = 0;
    if ( rec->touched != 0 ) {
        actor = Fld_GetActor( rec->touched - 1 );
        if ( actor->flags & 0x80000 ) {
            result = 1;
            actor->held = 1;
            func_800500F4( actor->def->unk_A, 0x1E7, actor );
        }
    }
    return result;
}

/*
================
func_8004AA90

Starts the player's action unk_14A with kind when nothing else holds the player: no menu
(worldMode, D_800D2C38), kind not 0xFF, the player idle (no action, func_8003126C, unk_58,
unk_60, the leader's flag 0x80, unk_18 0x8E000) and, for kind 4, no D_8012DEA8 record of kind
0x10; otherwise clears D_800D2D44
================
*/
void func_8004AA90( gameState_t *game, s32 kind )
{
    fldPlayer_t *player;

    player = game->player;
    if ( worldMode == 0 && D_800D2C38 == 0 && kind != 0xFF && player->act.state == 0
         && !func_8003126C() && player->dash.state == 0 && player->lift.actor == 0
         && !( game->leader->body.flags & 0x80 ) && !( player->attr & 0x8E000 )
         && ( player->act.kind != 4 || !func_80042870( 0x10 ) ) ) {
        player->act.state = 1;
        player->act.kind = kind;
        return;
    }
    D_800D2D44 = 0;
}

/*
================
Fld_ActorDefFlagOff

Whether def's flag unk_0 is clear, or def has none (invented name, R7). Retail materialises the
result (1 on the branch, the call's == 0 after it) before func_8004AB98 tests it, as an inlined
return value is; an || in the test itself branches instead
================
*/
static inline s32 Fld_ActorDefFlagOff( UnkActorDef_800588A4 *def )
{
    if ( def->unk_0 < 0 ) {
        return 1;
    }
    return !func_80050E4C( def->unk_0 );
}

/*
================
func_8004AB98

One step of Fld_RunPlayer's chain: runs the player's action unk_14A (func_8004AA90 starts it)
by its kind, with its sound (kind + 10). State 1 starts the action; -1 and -2 run it; on 1 or 3
afterwards it ends, starting the script of the actor the leader touches when the kind asks for
it (func_8004AA24), and 1 then goes on to 2, which waits for the player's animation to end
(kind 7 then takes the map's exit, func_800657C8). Kind 2 also holds the player and the party
(flags | 0x30000000). D_800D2D44 is cleared once the action is over
================
*/
s32 func_8004AB98( gameState_t *game, s32 v, s32 *p )
{
    fldPlayer_t         *pl;
    fldPlace_t          *leader;
    fldAct_t            *act;
    fldActor_t          *actor;
    fldAnim_t           *anim;
    fldAnimEntry_t *entry;
    s32                 x;
    s32                 z;
    s32                 i;
    s32                 n;
    u8                  c;
    s32                 touched;

    touched = 0;
    pl = game->player;
    leader = game->leader;
    act = &pl->act;
    if ( act->state == 0 ) {
        return v;
    }
    D_8010DFB8.unk_0[13].n = act->kind;
    switch ( act->kind ) {
    case 0:
        Fld_SpawnEffect( 3, 0x25A, 2, leader->body.x, leader->body.z, leader->body.y,
                       pl->knock.state != 0 ? -1 : leader->body.dir, leader->body.layer,
                       -1 );
        act->state = 0;
        break;
    case 1:
        if ( act->state == 1 ) {
            Snd_Play( act->kind + 10 );
            x = game->leader->body.x;
            z = game->leader->body.z;
            for ( i = 0; i < 20; i++ ) {
                Fld_SpawnEffect( 0x13, 0x25A, 0x2E, x + D_800C8554[i], z + D_800C857C[i],
                               leader->body.y, -1, leader->body.layer, -1 );
            }
            act->state = -1;
        } else if ( D_800D2F24 == 0 ) {
            actor = Fld_GetActor( 0 );
            for ( i = 0; i < D_800D2D1C; i++, actor++ ) {
                if ( ( actor->body.flags & 2 ) && actor->def->unk_C != -1
                     && actor->body.x >= scrollBounds[0] && actor->body.x < scrollBounds[2]
                     && actor->body.z >= scrollBounds[1] && actor->body.z < scrollBounds[3]
                     && Fld_ActorDefFlagOff( actor->def ) ) {
                    if ( actor->body.flags & 1 ) {
                        // BUG: z is not set on this path (retail passes whatever $s2 holds)
                        n = Fld_SpawnEffect( 0x14, 0x25A, 0x23,
                                           actor->body.z + actor->body.centreZ, z,
                                           actor->body.y, -1, actor->body.layer, i );
                        if ( n >= 0 ) {
                            func_8003E3A8( n )->unk_0.loops = 3;
                        }
                    }
                    Snd_Play( 0x28 );
                }
            }
            act->state = 0;
        }
        break;
    case 2:
        v |= 0x30000000;
        switch ( act->state ) {
        case 1:
            Snd_Play( act->kind + 10 );
            act->state = -1;
            break;
        case -1:
        case -2:
            if ( pl->dash.state == 0 ) {
                act->state = 0;
            } else if ( act->state == -1 ) {
                x = game->leader->body.x;
                z = game->leader->body.z;
                for ( i = 0; i < 6; i++ ) {
                    D_800D2F26 = i;
                    if ( pl->unk_F4 == 2 ) {
                        break;
                    }
                    n = Fld_SpawnEffect( 0xF, 0x6A, 8, x, z, leader->body.y,
                                       leader->body.dir, leader->body.layer, -1 );
                    if ( n < 0 ) {
                        break;
                    }
                    anim = &func_8003E3A8( n )->unk_0;
                    anim->r = anim->g = anim->b = 0x40 - i * 8;
                    anim->loops = 0;
                }
                act->state = -2;
            }
            break;
        }
        break;
    case 3:
        if ( act->state == 1 ) {
            act->state = -1;
            D_800D2F2C = 0;
            D_800D2F1A = leader->touched;
        } else if ( act->state == -1 ) {
            if ( ++D_800D2F2C == 16 ) {
                Snd_PlayPanned( act->kind + 10, D_800D2FD8 );
                x = game->leader->body.x + rsin( (s16)( game->player->dir / 3 ) << 9 ) / 512;
                z = game->leader->body.z - rcos( (s16)( game->player->dir / 3 ) << 9 ) / 512;
                if ( leader->touched != 0 ) {
                    actor = Fld_GetActor( leader->touched - 1 );
                    Fld_SpawnEffect( 1, 0x25A, 0x24, x, z, leader->body.y - 0x200, -1,
                                   leader->body.layer, -1 );
                    if ( actor->body.flags & 0x2000 ) {
                        touched = 0;
                    } else {
                        touched = 1;
                    }
                } else {
                    viewMotion.shakeY.half.step = 0x1F;
                    viewMotion.shakeY.half.start = 0;
                    for ( i = 0; i < 8; i++ ) {
                        Fld_SpawnEffect( 0x15, 0x25A, 0x2B, x, z, leader->body.y, -1,
                                       leader->body.layer, -1 );
                    }
                    touched = 0;
                }
                act->state = 1;
            }
        }
        break;
    case 4:
        if ( act->state == 1 ) {
            Snd_PlayPanned( act->kind + 10, D_800D2FD8 );
            x = game->leader->body.x
                + rsin( (s16)( game->player->dir / 3 ) << 9 ) * 12 / 4096;
            z = game->leader->body.z
                - rcos( (s16)( game->player->dir / 3 ) << 9 ) * 12 / 4096;
            for ( i = 0; i < 4; ) {
                D_800D2F38 = i;
                n = Fld_SpawnEffect( 0x10, 0x25A, 0, x, z, 0, game->player->dir,
                                   leader->body.layer, -1 );
                if ( n < 0 ) {
                    break;
                }
                anim = &func_8003E3A8( n )->unk_0;
                c = 0x80 - i * 32;
                i++;
                anim->r = anim->g = anim->b = c;
            }
        }
        break;
    case 5:
        if ( act->state == 1 ) {
            D_800D2F34 = 0;
            act->state = -1;
        } else if ( act->state == -1 ) {
            if ( ++D_800D2F34 == 1 ) {
                Snd_PlayPanned( act->kind + 10, D_800D2FD8 );
                x = game->leader->body.x
                    + rsin( (s16)( game->player->dir / 3 ) << 9 ) * 12 / 4096;
                z = game->leader->body.z
                    - rcos( (s16)( game->player->dir / 3 ) << 9 ) * 12 / 4096;
                Fld_SpawnEffect( 1, 0x25A, 0x25, x, z, leader->body.y - 0x300, -1,
                               leader->body.layer, -1 );
                touched = 1;
                act->state = 1;
            }
        }
        break;
    case 6:
        if ( act->state == 1 ) {
            Snd_PlayPanned( act->kind + 10, D_800D2FD8 );
            game->leader->body.flags &= ~4;
            x = game->leader->body.x + rsin( (s16)( game->player->dir / 3 ) << 9 ) / 1024;
            z = game->leader->body.z - rcos( (s16)( game->player->dir / 3 ) << 9 ) / 1024;
            for ( i = 0; i < 2; i++ ) {
                D_800D2F2E = i;
                if ( Fld_SpawnEffect( 0x11, 0x25A, 0x2B, x, z, leader->body.y - 0x180,
                                    game->player->dir, leader->body.layer, -1 ) < 0 ) {
                    break;
                }
            }
            act->state = -1;
        } else if ( act->state == -1 && D_800D2F18 == 0 ) {
            game->leader->body.flags |= 4;
            act->state = 0;
        }
        break;
    case 7:
        if ( act->state == 1 ) {
            Snd_PlayPanned( 0x11, D_800D2FD8 );
        } else if ( ( D_801322B8.unk_0 & 0xF ) == 0xF ) {
            act->state = 2;
            x = game->leader->body.x;
            z = game->leader->body.z;
            func_8003E3A8( Fld_SpawnEffect( 0xE, 0x25A, ( rand() & 1 ) | 0x2C, x, z,
                                          leader->body.y - 0x200, -1, leader->body.layer,
                                          -1 ) )->unk_0.loops = 0;
        }
        break;
    case 8:
        if ( act->state == 1 ) {
            Snd_Play( act->kind + 10 );
            D_800D2F36 = 60;
            act->state = -1;
        } else if ( act->state == -1 ) {
            if ( --D_800D2F36 == 0 ) {
                act->state = -2;
            } else {
                x = game->leader->body.x;
                z = game->leader->body.z;
                Fld_SpawnEffect( 0x12, 0x25A, 0x2E, x - 8, z, leader->body.y - 0x2C0, -1,
                               leader->body.layer, -1 );
            }
        } else if ( act->state == -2 ) {
            if ( D_800D2F1E == 0 ) {
                touched = 1;
                Snd_Play( ( act->kind + 10 ) | 0x20000 );
                act->state = 3;
            }
        }
        break;
    case 9:
        if ( act->state == 1 ) {
            Snd_Play( act->kind + 10 );
            D_800D2F1C = 60;
            act->state = -1;
        } else if ( act->state == -1 ) {
            if ( --D_800D2F1C == 0 ) {
                func_800502E0( 1 );
                act->state = -2;
            }
        } else if ( act->state == -2 ) {
            if ( D_8012D0B0.unk_0 == 2 ) {
                act->state = 0;
            }
        }
        break;
    case 10:
        if ( act->state == 1 ) {
            D_800D2F6C = 0;
            act->state = -1;
        } else if ( act->state == -1 ) {
            Snd_PlayPanned( act->kind + 10, D_800D2FD8 );
            x = game->leader->body.x
                + rsin( (s16)( game->player->dir / 3 ) << 9 ) * 12 / 4096;
            z = game->leader->body.z
                - rcos( (s16)( game->player->dir / 3 ) << 9 ) * 12 / 4096;
            anim = &func_8003E3A8( Fld_SpawnEffect( 1, 0x25A, 0x2F, x, z - 4, leader->body.y,
                                                  -1, leader->body.layer, -1 ) )->unk_0;
            touched = 1;
            anim->flags |= 2;
            act->state = 1;
        }
        break;
    case 11:
        if ( act->state == 1 ) {
            D_800D2F6E = 0;
            act->state = -1;
        } else if ( act->state == -1 ) {
            if ( ++D_800D2F6E == 20 ) {
                Snd_PlayPanned( act->kind + 10, D_800D2FD8 );
                act->state = 1;
                touched = 1;
                if ( leader->touched != 0 ) {
                    actor = Fld_GetActor( leader->touched - 1 );
                    if ( actor->flags & 0x80000 ) {
                        Fld_SpawnEffect( 1, 0x25A, 0x30, actor->body.x, actor->body.z + 2,
                                       0, -1, leader->body.layer, -1 );
                    }
                }
            }
        }
        break;
    }
    switch ( act->state ) {
    case 1:
    case 3:
        if ( touched ) {
            func_8004AA24( leader );
        }
        act->state = act->state == 1 ? 2 : 0;
        break;
    case 2:
        anim = &game->player->anim;
        entry = &anim->entries[anim->entry];
        if ( ( anim->hold == 0 && anim->frame + 1 >= entry->count && anim->loops == 1 )
             || anim->hold >= 0x7000 ) {
            act->state = 0;
            if ( act->kind == 7 ) {
                Snd_PlayPanned( 0x20011, D_800D2FD8 );
                switch ( func_800657C8() ) {
                case 0:
                    break;
                case 2:
                    func_80050354( 2 );
                    break;
                default:
                    func_800656DC( -1, -1, 0, 0, 1 );
                    break;
                }
            }
        }
        break;
    }
    if ( act->state == 0 ) {
        D_800D2D44 = 0;
    }
    return v;
}

/* ===== Field: the view size and the map start ===== */

/*
================
Fld_SetViewSize

Sets the field view from the world map mode (worldMode): WORLDF_FLYING selects the large view
(FLD_VIEW_COLS_LARGE x FLD_VIEW_ROWS_LARGE tiles at x scale 2, projection distance 0x80) instead
of FLD_VIEW_COLS x FLD_VIEW_ROWS (0x200); the view's size in tiles and pixels, the grid's columns
and rows and the period of the flight view's sine curve (viewRows)

The scale and the distance are named locals, as w and h are; storing them directly flips the
branch. Reviewed 2026-12-12: meaningful values, not steering temps (US and EU exact)
================
*/
void Fld_SetViewSize( s32 flags )
{
    s32 large;
    s32 scale;
    s32 w;
    s32 h;
    s32 dist;

    worldMode = flags;
    large = flags & WORLDF_FLYING;
    scale = large ? 2 : 1;
    scaleX = scale;
    scaleY = 1;
    w = large ? FLD_VIEW_COLS_LARGE : FLD_VIEW_COLS;
    viewCols = w;
    h = large ? FLD_VIEW_ROWS_LARGE : FLD_VIEW_ROWS;
    drawCols = w + 1;
    drawRows = h + 1;
    gridCols = w + 2;
    gridRows = h + 2;
    viewW = w * FLD_TILE;
    viewRows = h;
    viewH = h * FLD_TILE;
    dist = large ? 0x80 : 0x200;
    projDist = dist;
}

/*
================
func_8004BBC4

Resets D_800D2630..D_800D2640
================
*/
void func_8004BBC4( void )
{
    D_800D2630 = -1;
    D_800D2634 = -1;
    D_800D2638 = 0;
    D_800D263C = -1;
    D_800D2640 = 0;
}

/*
================
func_8004BBE4

Takes the map data (func_80025208 buffer -4): its pointer table at +0x40 gives D_8012D108's
map record pointers, D_800D2D38, D_800D2C80 and D_800D2C74; then unk_24 becomes the buffer's
64K base. The exec header (a buffer -4 too) only when the map's unk_2 is set
================
*/
void func_8004BBE4( void )
{
    D_8012D108.unk_24 = (void **)func_80025208( -4 ) + 16;
    D_8012D108.unk_28 = D_8012D108.unk_24[0];
    D_8012D108.unk_2C = D_8012D108.unk_24[1];
    D_8012D108.unk_30 = D_8012D108.unk_24[2];
    D_8012D108.unk_34 = D_8012D108.unk_24[3];
    D_8012D108.unk_38 = D_8012D108.unk_24[4];
    D_8012D108.unk_3C = D_8012D108.unk_24[5];
    D_8012D108.unk_40 = D_8012D108.unk_24[6];
    D_8012D108.unk_44 = D_8012D108.unk_24[7];
    D_8012D108.unk_50 = D_8012D108.unk_24[8];
    D_8012D108.soundBanks = D_8012D108.unk_24[9];
    D_8012D108.sounds = D_8012D108.unk_24[10];
    D_8012D108.unk_74.unk_0 = D_8012D108.unk_24[11];
    D_8012D108.unk_7C = D_8012D108.unk_24[12];
    D_8012D108.unk_70 = D_8012D108.unk_24[13];
    D_8012D108.unk_48 = D_8012D108.unk_24[14];
    D_800D2D38 = D_8012D108.unk_24[15];
    D_800D2C80 = D_8012D108.unk_24[16];
    D_800D2C74 = D_8012D108.unk_24[17];
    D_8012D108.unk_24 = (void **)( (u32)func_80025208( -4 ) & 0xFFFF0000 );
    if ( D_8012D108.unk_28->unk_2 != 0 ) {
        D_8012D108.unk_4C = func_80025208( -4 );
        D_8012D108.unk_4C->s_addr = 0;
    } else {
        D_8012D108.unk_4C = NULL;
    }
    D_800D2E9C = 0;
}

/*
================
func_8004BD4C

Starts the map: loads its data (func_8004BBE4), takes the leader's place from the map header
unless D_800D2F0C keeps the old one, clears the script state, the timer and the waiting
starts, sets D_800D2D9C from D_800C75E8[0], clears the flags and script variables when
D_800D2DE0 asks for it, sets flag 0x1EB and resets the screen record D_80120340
================
*/
void func_8004BD4C( void )
{
    func_8004BBE4();
    if ( D_800D2F0C == 0 ) {
        gameState.unk_470 = D_8012D108.unk_28->unk_A;
        gameState.unk_474 = D_8012D108.unk_28->unk_C;
        gameState.unk_478 = D_8012D108.unk_28->unk_E;
    }
    D_8012D108.unk_14 = 0;
    D_8012D108.unk_18 = 0;
    D_8012D108.unk_1C = 0;
    D_8012D108.unk_54 = 0;
    D_8012D108.unk_5C = 0;
    D_8012D108.unk_58 = 0;
    D_800D2E2C = 0;
    Fld_SetViewSize( D_8012D108.unk_28->unk_0 );
    Fld_SetCullBounds();
    D_800D2D9C[0] = D_800C75E8[D_800D2E2C][0];
    D_800D2D9C[1] = D_800C75E8[D_800D2E2C][1];
    D_800D2D9C[2] = D_800C75E8[D_800D2E2C][2];
    D_800D2EE8 = 0;
    D_800D2EBE = 0;
    pendingStartCount = 0;
    D_800D2D98 = 0;
    D_800D2E54 = 0;
    D_800D2E40 = 0;
    D_800D2E12 = 0;
    D_800D2E24 = -1;
    D_8012D108.unk_0 = NULL;
    D_8012D108.unk_C = 0;
    D_8012D108.unk_10 = 0;
    if ( D_800D2DE0 != 0 ) {
        memset( D_80104570, 0, sizeof( D_80104570 ) );
        // 0x200 bytes, as func_800A73A0 copies over the block (more than unk8010DFB8_t)
        memset( &D_8010DFB8, 0, 0x200 );
        D_8010E150 = -1;
        D_800D2F0C = 0;
    }
    func_80050DC0( 0x1EB );
    func_8004BBC4();
    D_800D2618 = 0x37;
    D_800D2604 = 0;
    D_800D2614 = 0;
    D_8010E158 = 0;
    D_8010E15C = 0;
    D_8010E160 = 0;
    D_80120340.unk_0 = 0;
    D_80120340.unk_2 = 0;
    D_800D2D3C = 2;
    D_80120340.unk_4 = D_80120340.unk_6 = gameSettings.screenW;
    D_80120340.unk_8 = D_80120340.unk_A = gameSettings.screenH;
}

/*
================
func_8004BF6C

Sets up the script's text box: textBox with the panel rects of D_800C85A4, its colour
textColour | 0x300, and the panel D_80117A18 at rect 4
================
*/
void func_8004BF6C( void )
{
    D_8012D108.unk_4 = &textBox;
    textBoxRects = D_800C85A4;
    D_800D2FB8 = 0;
    textBoxColour = textColour | 0x300;
    Menu_AddPanel( &D_80117A18, 0, &D_800C85A4[4], PANELF_INSTANT );
}

/* ===== Script: the text helpers and the commands ===== */

/* The field script: a byte code at fldMap.script, run by func_80050464 through the command table
   D_800C85DC (by opcode). A command returns -2 to go on, -1 to stop for this frame, or its
   opcode to run again next frame */

/*
================
func_8004BFCC

Moves the script cursor past the text at it, which ends on 0, 0xFE, 0xFF or 0xFD (Shift-JIS
lead bytes take their second byte along); 1 when the text holds a 0x1B
================
*/
s32 func_8004BFCC( void )
{
    s32 found;
    u8 c;

    found = 0;
    while ( *D_8012D108.unk_0 != 0 && *D_8012D108.unk_0 != 0xFE && *D_8012D108.unk_0 != 0xFF
            && ( c = *D_8012D108.unk_0 ) != 0xFD ) {
        if ( c == 0x1B ) {
            found = 1;
        }
        if ( ( c >= 0x81 && c <= 0x9F ) || ( c >= 0xE0 && c <= 0xFC ) ) {
            D_8012D108.unk_0++;
        }
        D_8012D108.unk_0++;
    }
    D_8012D108.unk_0++;
    return found;
}

/*
================
func_8004C0BC

Moves the script cursor past the next 0xFE or 0xFF byte
================
*/
void func_8004C0BC( void )
{
    while ( *D_8012D108.unk_0 != 0xFE && *D_8012D108.unk_0 != 0xFF ) {
        D_8012D108.unk_0++;
    }
    D_8012D108.unk_0++;
}

/*
================
func_8004C140

D_8012D108.unk_20
================
*/
s32 func_8004C140( void )
{
    return D_8012D108.unk_20;
}

/*
================
func_8004C150

Script command, return: back to the caller on the call stack, if there is one (-2). Else the
script ends: the actor the leader touches is released, the leader's place is kept in
gameState.unk_470..unk_478 (when D_800D2F0C asks for it), and the first waiting script start
goes on (func_800500F4); with none, flag 0x1FE is cleared; -1
================
*/
s32 func_8004C150( void )
{
    fldActor_t *actor;
    s32 kind;
    s32 flag;
    s32 result;
    s32 i;

    if ( D_8012D108.unk_C != 0 ) {
        D_8012D108.unk_0 = scriptReturnStack[--D_8012D108.unk_C];
        result = -2;
    } else {
        if ( D_800D2C4F != 0 ) {
            func_80024F48();
        }
        D_8012D108.unk_0 = NULL;
        D_800D2C50 &= ~2;
        if ( gameState.leader->touched != 0 ) {
            Fld_GetActor( gameState.leader->touched - 1 )->held = 0;
        }
        if ( D_800D2C38 == 0 && D_800D2F0C != 0 ) {
            gameState.unk_470 = gameState.leader->body.x;
            gameState.unk_474 = gameState.leader->body.z;
            D_8010E150 = D_800D2634;
            gameState.unk_478 = (s16)( gameState.player->dir / 3 );
        }
        if ( pendingStartCount != 0 ) {
            kind = pendingStartKinds[0];
            flag = pendingStartFlags[0];
            actor = pendingStartActors[0];
            for ( i = 0; i < pendingStartCount - 1; i++ ) {
                pendingStartKinds[i] = pendingStartKinds[i + 1];
                pendingStartFlags[i] = pendingStartFlags[i + 1];
                pendingStartActors[i] = pendingStartActors[i + 1];
            }
            pendingStartCount--;
            func_800500F4( kind, flag, actor );
        } else {
            func_80050E04( 0x1FE );
        }
        result = -1;
    }
    return result;
}

/*
================
func_8004C34C

Script command: calls the script at the 16-bit offset after the opcode (0xFFFE: the script of
the current rectangle currentRect), returning after the offset; the call stack
scriptReturnStack keeps at most 10
================
*/
s32 func_8004C34C( void )
{
    if ( D_8012D108.unk_C >= 10 ) {
        D_8012D108.unk_C--;
    }
    scriptReturnStack[D_8012D108.unk_C++] = D_8012D108.unk_0 + 2;
    if ( ( D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 ) ) == 0xFFFE ) {
        D_8012D108.unk_0 =
            func_80050BD4( (u8 *)D_8012D108.unk_24 + D_8012D108.unk_44[currentRect] );
    } else {
        D_8012D108.unk_0 = func_80050C14( D_8012D108.unk_0 );
    }
    return -2;
}

/*
================
func_8004C41C

Script command: ends the script
================
*/
s32 func_8004C41C( void )
{
    D_8012D108.unk_0 = NULL;
    D_8012D108.unk_C = 0;
    D_8012D108.unk_10 = 0;
    D_800D2C50 &= ~2;
    return -1;
}

/*
================
func_8004C454

Script command: places the text box by the byte after it: 0 the first rect of D_800C85A4 (the
second while the player's draw offset unk_28.unk_28 is 19 or more), 1 and 2 that rect, 3 the
third, with the 16-bit flags and its x, y, w, h after it. A new height clears the text box's
lines; then the box's panel is set to the rect (flags | 0x30 while it is in state 3, else 0x20)
================
*/
s32 func_8004C454( void )
{
    RECT *rect;
    s16 h;

    h = textBoxRects->h;
    switch ( *D_8012D108.unk_0++ ) {
    case 0:
        D_800D2FB8 = 0;
        textBoxRects = gameState.player->anim.pos.vy >= 19 ? &D_800C85A4[1] : &D_800C85A4[0];
        break;
    case 1:
    case 2:
        D_800D2FB8 = 0;
        textBoxRects = &D_800C85A4[D_8012D108.unk_0[-1] - 1];
        break;
    case 3:
        D_800D2FB8 = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        rect = &D_800C85A4[D_8012D108.unk_0[-1] - 1];
        textBoxRects = rect;
        rect->x = D_8012D108.unk_0[2] | ( D_8012D108.unk_0[3] << 8 );
        rect->y = D_8012D108.unk_0[4] | ( D_8012D108.unk_0[5] << 8 );
        rect->w = D_8012D108.unk_0[6] | ( D_8012D108.unk_0[7] << 8 );
        rect->h = D_8012D108.unk_0[8] | ( D_8012D108.unk_0[9] << 8 );
        D_8012D108.unk_0 += 10;
        break;
    }
    if ( textBoxRects->h != h ) {
        textBox.lineCount = 0;
    }
    if ( D_8012D108.unk_4->panel.state == PANEL_OPEN ) {
        Menu_OpenPanel( &D_8012D108.unk_4->panel, textBoxRects, D_800D2FB8 | 0x30 );
    } else {
        Menu_OpenPanel( &D_8012D108.unk_4->panel, textBoxRects, D_800D2FB8 | 0x20 );
    }
    return -1;
}

/*
================
func_8004C660

Script commands 4 and 5: opens the panel of the script's text box (state 5 next), then waits
for it to close and closes the box (-1, done)
================
*/
s32 func_8004C660( s32 op )
{
    if ( op == 5 ) {
        if ( Menu_IsPanelClosed( &D_8012D108.unk_4->panel ) ) {
            Menu_CloseTextBox( D_8012D108.unk_4 );
            op = -1;
        }
    } else {
        Menu_ClosePanel( &D_8012D108.unk_4->panel );
        op = 5;
    }
    return op;
}

/*
================
func_8004C6DC

Script command, the text with a choice: op 7 goes on while the text box shows it. The box's
unk_9E picks the stage: at 2 and 3 the choice panel (the text box's unk_20, D_800C85A4[3]
widened to the lines func_8005403C draws, and the money panel while D_8010E154 is set) opens
with unk_B0 at unk_9E - 1, then up and down (0x4000, 0x8000) move unk_B0 between 1 and 2 and
0x200000 picks it (D_800D2D98 = unk_B0 - 1; 0x80000 cancels with 2); at 4 the panels close and
the command ends (-2). Else the text starts: 7, or -2 when it is the last
================
*/
s32 func_8004C6DC( s32 op )
{
    s32 pad;
    s32 sound;

    if ( op == 7 ) {
        switch ( D_8012D108.unk_4->unk_9E ) {
        case 1:
            // retail tests this stage as a case of its own
            break;
        case 2:
        case 3:
            if ( textBox.unk_B0 == 0 ) {
                textBox.unk_B2 = func_8005403C( textBoxColour );
                textBox.unk_B2 = ( textBox.unk_B2 / 16 + ( ( textBox.unk_B2 % 16 ) != 0 ) ) * 16;
                D_800C85A4[3].w = textBox.unk_B2 + 16;
                Menu_OpenPanel( &textBox.unk_20, &D_800C85A4[3], 0 );
                if ( D_8010E154 != 0 ) {
                    Menu_OpenPanel( &D_80117A18, &D_800C85A4[6], PANELF_INSTANT );
                }
                textBox.unk_B0 = D_8012D108.unk_4->unk_9E - 1;
                Snd_Play( 24 );
                break;
            }
            sound = -1;
            pad = func_80026520();
            if ( ( pad & 0x4000 ) && textBox.unk_B0 == 2 ) {
                textBox.unk_B0 = 1;
                sound = 0;
            } else if ( ( pad & 0x8000 ) && textBox.unk_B0 == 1 ) {
                textBox.unk_B0 = 2;
                sound = 0;
            }
            if ( pad & 0x200000 ) {
                sound = 1;
                D_800D2D98 = textBox.unk_B0 - 1;
            }
            if ( pad & 0x80000 ) {
                D_800D2D98 = 2;
                sound = 2;
            }
            if ( sound >= 0 ) {
                Snd_Play( sound );
                if ( sound != 0 ) {
                    func_800526B0( D_8012D108.unk_4 );
                }
            }
            break;
        case 4:
            switch ( textBox.unk_B0 ) {
            case 0:
                op = -2;
                break;
            case 1:
            case 2:
                Menu_ClosePanel( &textBox.unk_20 );
                if ( D_8010E154 != 0 ) {
                    Menu_ClosePanel( &D_80117A18 );
                }
                textBox.unk_B0 = 3;
                break;
            case 3:
                if ( Menu_IsPanelClosed( &textBox.unk_20 ) ) {
                    textBox.unk_B0 = 4;
                    op = -2;
                }
                break;
            }
            break;
        }
    } else {
        Menu_OpenTextBox( D_8012D108.unk_4, (char *)D_8012D108.unk_0, textBoxRects, textBoxColour );
        op = 7;
        if ( func_8004BFCC() ) {
            op = -2;
        }
    }
    return op;
}

/*
================
func_8004C9E0

Script command: evaluates an assignment into D_800D2D98
================
*/
s32 func_8004C9E0( void )
{
    D_800D2D98 = func_80052128( &D_8012D108.unk_0, 1 );
    return -2;
}

/*
================
func_8004CA10

Script command: jumps to the 16-bit offset after it
================
*/
s32 func_8004CA10( void )
{
    D_8012D108.unk_0 = func_80050C4C( D_8012D108.unk_0, -1 );
    return -2;
}

/*
================
func_8004CA4C

Script command: jumps to the 16-bit offset after it, leaving one level of D_8012D108.unk_10
================
*/
s32 func_8004CA4C( void )
{
    D_8012D108.unk_0 = func_80050C4C( D_8012D108.unk_0, -1 );
    if ( D_8012D108.unk_10 != 0 ) {
        D_8012D108.unk_10--;
    }
    return -2;
}

/*
================
func_8004CAA4

Script command: if; evaluates the expression after it and jumps to the 16-bit offset after
that when it is 0
================
*/
s32 func_8004CAA4( void )
{
    s32 value;

    value = func_80052128( &D_8012D108.unk_0, 0 );
    D_8012D108.unk_0 = func_80050C4C( D_8012D108.unk_0, value == 0 );
    return -2;
}

/*
================
func_8004CAEC

Script command: a loop while the condition after the opcode holds. The first pass pushes the
loop's start and end on the loop stack (at most 20); when the condition fails, the script goes
on after the loop and the level is popped
================
*/
s32 func_8004CAEC( void )
{
    u8 *start;
    s32 cond;

    start = D_8012D108.unk_0;
    cond = func_80052128( &D_8012D108.unk_0, 0 );
    if ( D_8012D108.unk_10 == 0 || start - 1 != D_8012D108.unk_80[D_8012D108.unk_10 - 1].unk_0 ) {
        if ( D_8012D108.unk_10 >= 20 ) {
            D_8012D108.unk_10--;
        }
        D_8012D108.unk_80[D_8012D108.unk_10].unk_0 = start - 1;
        D_8012D108.unk_80[D_8012D108.unk_10].unk_4 = func_80050C14( D_8012D108.unk_0 );
        D_8012D108.unk_10++;
    }
    D_8012D108.unk_0 = func_80050C4C( D_8012D108.unk_0, cond == 0 );
    if ( cond == 0 && D_8012D108.unk_10 != 0 ) {
        D_8012D108.unk_10--;
    }
    return -2;
}

/* ===== Script: areas and party placement ===== */

/* The map's areas (tile rectangles copied to where they are placed) and placing the party, for
   the go-to command after them */

/*
================
func_8004CBFC

Makes area (of D_8012D108.unk_30) the current one: its tile rectangle in areaLeft, areaTop
and areaCols x areaRows, where it is placed in D_800D2CC0, D_800D2CC8. Nothing for area < 0
================
*/
void func_8004CBFC( s32 area )
{
    UnkArea_8012D138 *rec;

    if ( area >= 0 ) {
        rec = &D_8012D108.unk_30[area];
        D_800D2CC0 = rec->unk_8;
        D_800D2CC8 = rec->unk_A;
        areaLeft = rec->unk_0;
        areaTop = rec->unk_2;
        areaCols = rec->unk_4 - rec->unk_0 + 1;
        areaRows = rec->unk_6 - rec->unk_2 + 1;
    }
}

/*
================
func_8004CC68

Copies the layer's tiles of the current area's rectangle (n < 0), or of where it is placed, row
by row into D_800D2540
================
*/
void func_8004CC68( s32 n )
{
    u16             *buf;
    fldLayer_t      *layer;
    s32             x;
    s32             y;
    s32             i;

    buf = (u16 *)D_800D2540;
    layer = gameState.player->layer;
    for ( y = 0; y < areaRows; y++ ) {
        for ( x = 0; x < areaCols; x++ ) {
            if ( n < 0 ) {
                i = ( y + areaTop ) * layer->cols + ( x + areaLeft );
            } else {
                i = ( y + D_800D2CC8 ) * layer->cols + ( x + D_800D2CC0 );
            }
            *buf++ = layer->cells[i];
        }
    }
}

/*
================
func_8004CD30

Puts the tiles func_8004CC68 saved in D_800D2540 back where area is placed, without their bit
15; nothing for area < 0
================
*/
void func_8004CD30( s32 area )
{
    u16             *buf;
    fldLayer_t      *layer;
    s32             x;
    s32             y;

    if ( area >= 0 ) {
        buf = (u16 *)D_800D2540;
        layer = gameState.player->layer;
        for ( y = 0; y < areaRows; y++ ) {
            for ( x = 0; x < areaCols; x++ ) {
                layer->cells[( y + D_800D2CC8 ) * layer->cols + ( x + D_800D2CC0 )] =
                    *buf++ & 0x7FFF;
            }
        }
    }
}

/*
================
func_8004CDD0

Copies the layer's tiles of the current area's rectangle to where it is placed (n is not read)
================
*/
void func_8004CDD0( s32 n )
{
    fldLayer_t      *layer;
    s32             x;
    s32             y;
    s32             from;
    s32             to;

    layer = gameState.player->layer;
    for ( y = 0; y < areaRows; y++ ) {
        for ( x = 0; x < areaCols; x++ ) {
            from = ( y + areaTop ) * layer->cols + ( x + areaLeft );
            to = ( y + D_800D2CC8 ) * layer->cols + ( x + D_800D2CC0 );
            layer->cells[to] = layer->cells[from];
        }
    }
}

/*
================
func_8004CE8C

Moves to the area D_800D2634: with none (< 0) the current one D_800D2630 is put back first
(func_8004CD30, func_8003B11C); then the pending func_8003B1B0 of D_800D263C, if any
================
*/
void func_8004CE8C( void )
{
    if ( D_800D2634 < 0 ) {
        func_8004CD30( D_800D2630 );
        func_8003B11C( D_800D2630 );
    }
    D_800D2630 = D_800D2634;
    func_8004CBFC( D_800D2630 );
    if ( D_800D263C >= 0 ) {
        func_8003B1B0( D_800D263C );
        D_800D263C = -1;
    }
}

/*
================
func_8004CEF8

Per frame: counts D_800D2638 down by 8 (not while D_800D2C50 has 0x60000004); at the end it runs
func_8004CE8C, and func_8004BBC4 with D_800D2640 set. Then Fld_RedrawLayers( 15 )
================
*/
void func_8004CEF8( void )
{
    if ( D_800D2638 != 0 && !( D_800D2C50 & 0x60000004 ) ) {
        D_800D2638 -= 8;
        if ( D_800D2638 <= 0 ) {
            D_800D2638 = 0;
            func_8004CE8C();
            if ( D_800D2640 != 0 ) {
                func_8004BBC4();
            }
        }
    }
    Fld_RedrawLayers( 15 );
}

/*
================
func_8004CF6C

D_800D2630
================
*/
s32 func_8004CF6C( void )
{
    return D_800D2630;
}

/*
================
func_8004CF78

Puts every party member at x, z, facing dir unless dir is -1 (also the player record's
direction)
================
*/
void func_8004CF78( s32 x, s32 z, s32 dir )
{
    gameState_t *game;
    s32 i;
    s32 id;

    game = &gameState;
    for ( i = 0; i < partySize; i++ ) {
        id = game->party.ids[i];
        game->places[id].body.x = x;
        game->places[id].body.z = z;
        if ( dir != -1 ) {
            game->places[id].body.dir = dir * 3;
        }
    }
    if ( dir != -1 ) {
        game->player->dir = dir * 3;
    }
}

/*
================
func_8004D000

Moves to the leader's rectangle (Fld_EnterRect) and sets the two layer records up for it; each
party member's place loses the second part's offset of the layer (and moves for op 0xFB and
0xFA)
================
*/
void func_8004D000( s32 op )
{
    gameState_t *game = &gameState;
    fldLayer_t *rec;
    s32 id;
    s32 i;

    rec = fldLayers;
    currentRect = Fld_EnterRect( gameState.leader->body.x, gameState.leader->body.z );
    for ( i = 0; i < 2; i++, rec++ ) {
        Fld_SetupLayer( rec, i, currentRect );
    }
    for ( i = 0; i < partySize; i++ ) {
        id = game->party.ids[i];
        game->places[id].body.x -= gameState.player->layer->srcX;
        game->places[id].body.z -= gameState.player->layer->srcY;
        if ( op == 0xFB ) {
            game->places[id].body.x -= 16;
        }
        if ( op == 0xFA ) {
            game->places[id].body.x += 16;
            game->places[id].body.z -= 8;
        }
    }
    for ( rec = fldLayers, i = 0; i < 2; i++, rec++ ) {
        Fld_PlaceLayer( rec );
    }
}

/* ===== Script: the commands (continued) ===== */

/*
================
func_8004D174

Script command, go to a place: kind, x, z (16-bit; 0xFFFE keeps the leader's, from the place
kept in gameState.unk_470) and a direction byte (-2 keeps the leader's). Kinds below 0x80
change the map (func_800309A0); the others place the party on this map (func_8004CF78),
taking the kept area back when the place is the leader's. 0xFD and 0xFE then enter the area
in the byte after it, 0xFC marks the area in the byte after it; 0 for x and z only does that
================
*/
s32 func_8004D174( void )
{
    gameState_t *game;
    s32 kept;
    s32 redraw;
    s32 x;
    s32 z;
    s32 dir;
    s32 kind;

    kept = 0;
    game = &gameState;
    dir = (s8)D_8012D108.unk_0[5];
    kind = D_8012D108.unk_0[0];
    x = D_8012D108.unk_0[1] | ( D_8012D108.unk_0[2] << 8 );
    z = D_8012D108.unk_0[3] | ( D_8012D108.unk_0[4] << 8 );
    D_8012D108.unk_0 += 6;
    if ( x == 0xFFFE ) {
        kept = 1;
        x = gameState.unk_470 + gameState.player->layer->srcX;
    }
    if ( z == 0xFFFE ) {
        kept = 1;
        z = gameState.unk_474 + gameState.player->layer->srcY;
    }
    if ( dir == -2 ) {
        dir = gameState.unk_478;
        kept = 1;
    }
    if ( x | z ) {
        if ( kind < 0x80 || kind == 0xFF || kind == 0xFA || kind == 0xFB ) {
            D_800D2F0C = 1;
        }
        if ( kind < 0x80 ) {
            D_800D2E9C = 1;
            D_8012D108.unk_1C = -1;
            game->unk_470 = x;
            game->unk_474 = z;
            game->unk_478 = dir;
            D_8010E150 = -1;
            func_800309A0( kind );
            D_800D2C38 = -1;
            D_800D2DD0 = 3;
        } else {
            D_800D2D3C = 2;
            redraw = 1;
            if ( kept ) {
                if ( D_8010E150 >= 0 ) {
                    if ( D_800D2630 >= 0 ) {
                        func_8004CD30( D_800D2630 );
                        func_8003B11C( D_800D2630 );
                        func_8003B1B0( D_800D263C );
                        func_8003CFCC();
                        D_800D263C = -1;
                    } else {
                        func_8003CFCC();
                    }
                    D_800D2638 = 1;
                    D_800D2634 = D_8010E150;
                    redraw = 0;
                    func_8004CBFC( D_800D2634 );
                    func_8004CC68( D_800D2634 );
                    func_8003AEB4( D_800D2634, 1 );
                    func_8004CDD0( D_800D2634 );
                } else if ( D_800D2630 >= 0 ) {
                    D_800D2638 = 0x80;
                    D_800D2634 = -1;
                    func_8003B11C( D_800D2630 );
                }
            }
            if ( kept && gameState.player->lift.actor != 0 ) {
                gameState.player->lift.actor = 0;
            }
            func_8003E324( 1 );
            func_8004CF78( x, z, dir );
            func_8004D000( kind );
            if ( redraw ) {
                func_8003CFCC();
            }
        }
    }
    if ( game->leader->touched != 0 ) {
        Fld_GetActor( game->leader->touched - 1 )->held = 0;
    }
    if ( kind == 0xFD || kind == 0xFE ) {
        if ( D_800D2638 != 0 ) {
            func_8004CE8C();
        }
        D_800D2638 = ( x | z ) ? 1 : 0x80;
        D_800D2634 = (s8)*D_8012D108.unk_0++;
        func_8004CBFC( D_800D2634 );
        if ( D_800D2634 < 0 ) {
            func_8003B11C( D_800D2630 );
        } else {
            if ( kind == 0xFD ) {
                D_800D2640 = 1;
            }
            if ( D_800D2630 < 0 ) {
                func_8004CC68( D_800D2634 );
                func_8003AEB4( D_800D2634, 1 );
                func_8004CDD0( D_800D2634 );
            } else {
                func_8003E324( 1 );
                func_8003B11C( D_800D2630 );
                func_8003AEB4( D_800D2634, 1 );
                func_8004CDD0( D_800D2634 );
                func_8004CBFC( D_800D2630 );
            }
        }
    }
    if ( kind == 0xFC ) {
        D_800D2634 = (s8)*D_8012D108.unk_0++;
        func_8004CBFC( D_800D2634 );
        func_8003AEB4( D_800D2634, 0 );
        func_8004CDD0( D_800D2634 );
        D_800D2634 = -1;
    }
    Fld_RedrawLayers( 15 );
    return -2;
}

/*
================
func_8004D5E0

With arg0 set, clears D_800D2E54 and returns -2; else 0
================
*/
s32 func_8004D5E0( s32 arg0 )
{
    if ( arg0 != 0 ) {
        D_800D2E54 = 0;
        return -2;
    }
    return 0;
}

/*
================
func_8004D5FC

Script command, wait (D_800D2E54 holds what for): first the 16-bit kind after it, with an
actor id (as func_8004F394 reads it, 0 none) for kinds -4, -7, -13 and -14 (D_800D2E40); then
each frame until the wait is over (-2, or -1 for none): -1 the screen fade (func_8002DCCC) and
-2 the leader's actor (unless its flag 0x100 is set) move on to 1; -3..-18 wait for a script
counter, an actor's animation or move, the party, the tiles, the leader, the screen, the
target place, D_800D2E12 or the sound; a positive kind counts frames down
================
*/
s32 func_8004D5FC( s32 op )
{
    s16 id;
    s32 result;
    s32 timed;

    if ( D_800D2E54 != 0 ) {
        if ( D_800D2E54 == -1 ) {
            if ( !func_8002DCCC() ) {
                D_800D2E54 = 1;
            }
            result = op;
        } else if ( D_800D2E54 == -2 ) {
            if ( !( gameState.leader->body.flags & 0x100 ) && !func_8003B7B4( -1 ) ) {
                D_800D2E54 = 1;
            }
            result = op;
        } else {
            timed = 0;
            if ( D_800D2E54 == -3 ) {
                result = D_8012D108.unk_1C == 0;
            } else if ( D_800D2E54 == -4 ) {
                result = func_8003B3A0( D_800D2E40 );
            } else if ( D_800D2E54 == -6 ) {
                result = D_800D2638 == 0;
            } else if ( D_800D2E54 == -7 || D_800D2E54 == -14 ) {
                if ( D_800D2E40 != 0 ) {
                    result = func_8003B8A0( D_800D2E40 );
                } else {
                    result = func_80034584( &gameState );
                }
            } else if ( D_800D2E54 == -8 ) {
                result = func_8002F328() == 0;
            } else if ( D_800D2E54 == -9 ) {
                result = !( gameState.leader->body.flags & 0x100 );
            } else if ( D_800D2E54 == -13 ) {
                result = func_8003B7B4( D_800D2E40 ) == 0;
            } else if ( D_800D2E54 == -15 ) {
                result = D_80120340.unk_0 != 1;
            } else if ( D_800D2E54 == -16 ) {
                result = ( D_8011FB08.unk_8 | D_8011FB08.unk_A ) == 0;
            } else if ( D_800D2E54 == -17 ) {
                result = D_800D2E12 == 0;
            } else if ( D_800D2E54 == -18 ) {
                result = Snd_GetXaState() >= 4;
            } else {
                D_800D2E54 -= D_800D300C;
                timed = 1;
                if ( D_800D2E54 <= 0 ) {
                    D_800D2E54 = 0;
                    result = -1;
                } else {
                    result = op;
                }
            }
            if ( !timed ) {
                if ( result ) {
                    D_800D2E54 = 0;
                    result = -2;
                } else {
                    result = op;
                }
            }
        }
    } else {
        D_800D2E54 = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        if ( D_800D2E54 == -4 || D_800D2E54 == -7 || D_800D2E54 == -14 || D_800D2E54 == -13 ) {
            id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            if ( id == 0 ) {
                D_800D2E40 = 0;
            } else if ( id == -1 ) {
                D_800D2E40 = func_8004C140();
            } else {
                if ( id < 0 ) {
                    id = ( &D_8010DFB8.unk_0[20] )[id].n;
                }
                D_800D2E40 = func_8003AE04( id, 2 );
            }
        }
        if ( D_800D2E54 == 0 ) {
            result = -1;
        } else {
            result = op;
        }
    }
    return result;
}

/*
================
func_8004D968

Script command op (0xF or 0x10) on the 16-bit id after it: 1000 frees the D_8012DEA8 records
of kind 0x10; 0 sets (0xF) or clears (0x10) the leader's flag 1; else the actor (-1
func_8004C140's, a negative id a script variable, else the func_8003AE04 actor of that kind,
-id when there is none) gets func_8003B418 (0xF) or func_8003B528 (0x10)
================
*/
s32 func_8004D968( s32 op )
{
    s16 id;
    s16 index;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    if ( id == 1000 ) {
        func_800428A8( 0x10 );
        return -2;
    }
    if ( id == 0 ) {
        if ( op == 0xF ) {
            gameState.leader->body.flags |= 1;
        } else if ( op == 0x10 ) {
            gameState.leader->body.flags &= ~1;
        }
        return -2;
    }
    if ( id == -1 ) {
        index = func_8004C140();
    } else {
        if ( id < 0 ) {
            id = ( &D_8010DFB8.unk_0[20] )[id].n;
        }
        if ( op == 0xF ) {
            index = func_8003AE04( id, 0 );
        } else if ( op == 0x10 ) {
            index = func_8003AE04( id, 2 );
        }
        if ( index < 0 ) {
            index = -id;
        }
    }
    if ( op == 0xF ) {
        func_8003B418( index, 2 );
    } else if ( op == 0x10 ) {
        func_8003B528( index, 0xF0000102 );
    }
    return -2;
}

/*
================
func_8004DB04

Script command, place actors: a 16-bit id, x, z, a direction and a layer byte, a 16-bit value
and a state byte, each kept unless -1. Id 0 places every party member (their gameState.places
records; the layer also picks the player's fldLayers record, x and z are taken relative to
it); else the actors of kind id (-1 func_8004C140's, a negative one a script variable) start
there (Fld_PlaceActor). x, z -2 are the leader's (z -3 16 nearer), -4 the actor of kind 2's
while worldMode bit 0 is set
================
*/
s32 func_8004DB04( void )
{
    fldActor_t *actor;
    s16 id;
    s16 x;
    s16 z;
    s16 dir;
    s16 layer;
    s16 n;
    s16 state;
    s16 index;
    s32 c;
    s32 i;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    x = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    z = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    dir = (s8)*D_8012D108.unk_0++;
    layer = (s8)*D_8012D108.unk_0++;
    n = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    state = (s8)*D_8012D108.unk_0++;
    if ( id == 0 ) {
        for ( i = 0; i < partySize; i++ ) {
            c = gameState.party.ids[i];
            if ( layer != -1 ) {
                gameState.places[c].body.layer = layer;
                gameState.player->layer = &fldLayers[layer / 2];
            }
            if ( n != -1 ) {
                gameState.places[c].body.speed = n;
            }
            if ( x != -1 ) {
                gameState.places[c].body.x = x - gameState.player->layer->srcX;
            }
            if ( z != -1 ) {
                gameState.places[c].body.z = z - gameState.player->layer->srcY;
            }
            if ( dir != -1 ) {
                gameState.places[c].body.dir = gameState.player->dir = dir * 3 % 24;
            }
        }
        return -2;
    }
    if ( worldMode & 1 ) {
        c = Fld_FindVehicle( 2 );
        if ( c != 0 ) {
            actor = Fld_GetActor( c - 1 );
            if ( x == -4 ) {
                x = actor->body.x;
            }
            if ( z == -4 ) {
                z = actor->body.z;
            }
        }
    }
    if ( x == -2 ) {
        x = gameState.leader->body.x;
    }
    if ( z == -2 ) {
        z = gameState.leader->body.z;
    }
    if ( z == -3 ) {
        z = gameState.leader->body.z - 16;
    }
    if ( id == -1 ) {
        index = func_8004C140();
        Fld_PlaceActor( index, x, z, dir, layer, n, state );
        return -2;
    }
    if ( id < 0 ) {
        id = ( &D_8010DFB8.unk_0[20] )[id].n;
    }
    actor = Fld_GetActor( 0 );
    for ( i = 0; i < D_800D2D1C; i++, actor++ ) {
        if ( actor->def->unk_A == id ) {
            Fld_PlaceActor( i, x, z, dir, layer, n, state );
        }
    }
    return -2;
}

/*
================
func_8004DFDC

Script command: the 16-bit id after it, a 16-bit animation and a byte n. Id 0 is the party,
for which the animation picks an action of 1EEF4 (0..8; 5, 7 and 8 take n); else the actor
(-1 func_8004C140's, a negative id a script variable, else the func_8003AE04 actor of that
kind with mask 2) starts the animation (-1 and -2: its definition's unk_4 and unk_6) with n,
unless its flag 0x80000000 is set
================
*/
s32 func_8004DFDC( void )
{
    s16 id;
    s16 index;
    s16 anim;
    u8 n;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    anim = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    n = *D_8012D108.unk_0++;
    if ( id == 0 ) {
        if ( anim == 0 ) {
            func_80034898( &gameState );
        }
        if ( anim == 1 ) {
            func_80033134( &gameState, 0, 0, 1 );
        }
        if ( anim == 2 ) {
            func_80033AF4( &gameState );
        }
        if ( anim == 3 ) {
            func_80033C94( &gameState );
        }
        if ( anim == 4 ) {
            func_80033134( &gameState, 0, 0, -1 );
        }
        if ( anim == 5 ) {
            func_80033FA0( &gameState, n );
        }
        if ( anim == 6 ) {
            func_80033808( &gameState );
        }
        if ( anim == 7 ) {
            func_800351B0( &gameState, n );
        }
        if ( anim == 8 ) {
            func_80033518( &gameState, 0, 0, n * 16 );
        }
        return -2;
    }
    if ( id == -1 ) {
        index = func_8004C140();
    } else {
        if ( id < 0 ) {
            id = ( &D_8010DFB8.unk_0[20] )[id].n;
        }
        index = func_8003AE04( id, 2 );
    }
    if ( !( Fld_GetActor( index )->flags & 0x80000000 ) ) {
        if ( anim == -1 ) {
            anim = Fld_GetActor( index )->def->unk_4;
        } else if ( anim == -2 ) {
            anim = Fld_GetActor( index )->def->unk_6;
        }
        func_8003B330( index, anim, n );
    }
    return -2;
}

/*
================
func_8004E264

Script command: gives the byte script after the 16-bit id to an actor (-1 func_8004C140's, a
negative id a script variable, else the func_8003AE04 actor of that kind with mask 2), or for
id 0 to the leader through D_8012F9F8: leading 0xFD bytes toggle the leader's flag 4, an 0xF0
pair sets the player's unk_7E.unk_0, and the first step's frames and direction are taken
================
*/
s32 func_8004E264( void )
{
    fldPlace_t *leader;
    unk8012F9F8_t *walk;
    fldPlayer_t *player;
    s16 id;
    s16 index;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    if ( id == 0 ) {
        leader = gameState.leader;
        walk = gameState.unk_40C;
        player = gameState.player;
        leader->body.flags = ( leader->body.flags & ~4 ) | 0x100;
        walk->unk_0 = walk->unk_4 = D_8012D108.unk_0;
        while ( *walk->unk_4 == 0xFD ) {
            leader->body.flags ^= 4;
            walk->unk_4++;
        }
        if ( walk->unk_4[0] == 0xF0 ) {
            player->mode.state = walk->unk_4[1];
            walk->unk_4 += 2;
        }
        walk->unk_8 = walk->unk_4[1];
        if ( walk->unk_4[0] & 0x80 ) {
            leader->body.facing = ( ( walk->unk_4[0] >> 4 ) & 7 ) * 3;
        } else {
            leader->body.facing = -1;
        }
    } else {
        if ( id == -1 ) {
            index = func_8004C140();
        } else {
            if ( id < 0 ) {
                id = ( &D_8010DFB8.unk_0[20] )[id].n;
            }
            index = func_8003AE04( id, 2 );
        }
        func_8003B770( index, D_8012D108.unk_0 );
    }
    func_8004C0BC();
    return -2;
}

/*
================
func_8004E418

Script command, screen effects, by the signed sub-op byte after it: 0 and 1 a fade
(func_8002DB64), -1 a colour fade from eight bytes (func_8002DC34), -3 three 16-bit values to
D_8012D108.unk_14..unk_1C, -5 the x and y shake on or off, -10 the view's move and -11 its turn
(three signed bytes; all 0 resets the view), -12 the colour fade D_8011FB28 (a target colour,
16-bit frames and a byte; 0 frames sets it at once), -15 the D_80120340 record
================
*/
s32 func_8004E418( void )
{
    s16 op;
    s16 x;
    s16 y;
    s16 z;
    u8 r;
    u8 g;
    u8 b;
    s32 fromR;
    s32 fromG;
    s32 fromB;
    s32 toR;
    s32 toG;
    s32 toB;
    s32 arg6;
    s32 arg7;
    s32 n;
    s32 m;

    op = (s8)*D_8012D108.unk_0++;
    switch ( op ) {
    case 0:
    case 1:
        func_8002DB64( op );
        break;
    case -1:
        fromR = *D_8012D108.unk_0++;
        fromG = *D_8012D108.unk_0++;
        fromB = *D_8012D108.unk_0++;
        toR = *D_8012D108.unk_0++;
        toG = *D_8012D108.unk_0++;
        toB = *D_8012D108.unk_0++;
        arg6 = *D_8012D108.unk_0++;
        arg7 = *D_8012D108.unk_0++;
        func_8002DC34( fromR, fromG, fromB, toR, toG, toB, arg6, arg7 );
        break;
    case -3:
        D_8012D108.unk_14 = (s16)( D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 ) );
        D_8012D108.unk_0 += 2;
        D_8012D108.unk_18 = (s16)( D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 ) );
        D_8012D108.unk_0 += 2;
        D_8012D108.unk_1C = (s16)( D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 ) );
        D_8012D108.unk_0 += 2;
        D_8012D108.unk_60 = 0;
        D_8012D108.unk_64 = 0;
        break;
    case -5:
        x = *D_8012D108.unk_0++;
        y = *D_8012D108.unk_0++;
        if ( x != 0 ) {
            viewMotion.shakeX.half.start = 3;
        } else {
            viewMotion.shakeX.half.start = 0;
            viewMotion.shakeX.half.step = 1;
        }
        if ( y != 0 ) {
            viewMotion.shakeY.half.start = 3;
        } else {
            viewMotion.shakeY.half.start = 0;
            viewMotion.shakeY.half.step = 1;
        }
        Fld_RedrawLayers( 48 );
        break;
    case -10:
        x = (s8)*D_8012D108.unk_0++;
        y = (s8)*D_8012D108.unk_0++;
        z = (s8)*D_8012D108.unk_0++;
        if ( x != 0 ) {
            viewMotion.move.vx = x;
        } else {
            viewMotion.move.vx = 0;
        }
        if ( y != 0 ) {
            viewMotion.move.vy = y;
        } else {
            viewMotion.move.vy = 0;
        }
        if ( z != 0 ) {
            viewMotion.move.vz = z;
        } else {
            viewMotion.move.vz = 0;
        }
        if ( viewMotion.move.vx == 0 && viewMotion.move.vy == 0 && viewMotion.move.vz == 0 ) {
            Gfx_ResetViewMove( &fldView );
            Fld_RedrawLayers( 60 );
        }
        break;
    case -11:
        x = (s8)*D_8012D108.unk_0++;
        y = (s8)*D_8012D108.unk_0++;
        z = (s8)*D_8012D108.unk_0++;
        if ( x != 0 ) {
            viewMotion.turn.vx = x;
        } else {
            viewMotion.turn.vx = 0;
        }
        if ( y != 0 ) {
            viewMotion.turn.vy = y;
        } else {
            viewMotion.turn.vy = 0;
        }
        if ( z != 0 ) {
            viewMotion.turn.vz = z;
        } else {
            viewMotion.turn.vz = 0;
        }
        if ( viewMotion.turn.vx == 0 && viewMotion.turn.vy == 0 && viewMotion.turn.vz == 0 ) {
            Gfx_ResetViewTurn( &fldView );
            Fld_RedrawLayers( 60 );
        }
        break;
    case -12:
        D_8011FB28.unk_8 = r = *D_8012D108.unk_0++;
        D_8011FB28.unk_C = g = *D_8012D108.unk_0++;
        D_8011FB28.unk_10 = b = *D_8012D108.unk_0++;
        D_8011FB28.unk_2 = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        D_8011FB28.unk_4 = *D_8012D108.unk_0++;
        if ( D_8011FB28.unk_2 != 0 ) {
            D_8011FB28.unk_0 = 1;
        } else {
            D_8011FB28.unk_0 = 0;
            D_8011FB28.unk_6 = r;
            D_8011FB28.unk_A = g;
            D_8011FB28.unk_E = b;
            Fld_RedrawLayers( 3 );
        }
        break;
    case -15:
        D_80120340.unk_6 = n = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        D_80120340.unk_A = m = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        D_80120340.unk_2 = (s8)*D_8012D108.unk_0++;
        if ( D_80120340.unk_2 > 0 ) {
            D_80120340.unk_0 = 1;
        } else if ( D_80120340.unk_2 < 0 ) {
            D_80120340.unk_0 = 0;
        } else {
            D_80120340.unk_0 = 2;
            D_80120340.unk_4 = n;
            D_80120340.unk_8 = m;
        }
        break;
    }
    return -2;
}

/*
================
func_8004E9F0

Script command: func_800656DC with the signed byte, the 16-bit value, the byte and the 24-bit
value after it, unless D_800D2638 is set or func_8004CF6C has one; D_800D2D98 tells whether it
ran
================
*/
s32 func_8004E9F0( void )
{
    s16 kind;
    s32 a;
    s32 b;
    s32 c;

    kind = (s8)*D_8012D108.unk_0++;
    a = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    b = *D_8012D108.unk_0++;
    c = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 ) | ( D_8012D108.unk_0[2] << 16 );
    D_8012D108.unk_0 += 3;
    if ( D_800D2638 == 0 && func_8004CF6C() < 0 ) {
        func_800656DC( kind, a, b, c, 0 );
        D_800D2D98 = 1;
    } else {
        D_800D2D98 = 0;
    }
    return -1;
}

/*
================
func_8004EAF0

Script command: opens menu kind (the signed byte after it; D_800D2E12 is set instead when it
is negative). Kinds 8 and 9 take a byte, 2 a byte and a script variable, 3 an entry list ended
by 0xFF (into D_8010E6C0, one each). Kinds 1 and 9 go to func_80025130, the others to
func_800A67B0
================
*/
s32 func_8004EAF0( void )
{
    s16 kind;
    u8 a;
    u8 b;
    u8 id;
    s32 i;

    a = 0;
    kind = (s8)*D_8012D108.unk_0++;
    D_800D2E5C = kind;
    b = 0;
    if ( kind < 0 ) {
        D_800D2E12 = 1;
        return -1;
    }
    switch ( kind ) {
    case 1:
    case 4:
    case 5:
    case 6:
    case 7:
    case 10:
        break;
    case 8:
    case 9:
        a = *D_8012D108.unk_0++;
        break;
    case 2:
        a = *D_8012D108.unk_0++;
        b = D_8010DFB8.unk_0[*D_8012D108.unk_0++].n;
        break;
    case 3:
        D_800D2D5A = 0;
        for ( i = 0; ( id = *D_8012D108.unk_0++ ) != 0xFF; i++ ) {
            D_8010E6C0[i] = id;
            D_80104E00[i] = 1;
            D_800D2D5A++;
        }
        D_80104E00[i] = 0;
        break;
    }
    if ( D_800D2E5C == 1 || D_800D2E5C == 9 ) {
        func_80025130( D_800D2E5C, a, b );
    } else {
        func_800A67B0( D_800D2E5C, a, b );
    }
    return -1;
}

/*
================
func_8004ECB0

Script command: func_8002FB14 with the signed byte after it, unless 0
================
*/
s32 func_8004ECB0( void )
{
    s32 n;

    n = (s8)*D_8012D108.unk_0++;
    if ( n != 0 ) {
        func_8002FB14( n );
    }
    return -2;
}

/*
================
func_8004ECF8

Script command: calls the code at the 32-bit address after it, with the actor count in the lead
block (unk_28) and the address in its unk_0; the result goes to D_800D2D98. Then the setup the
called code asked for in the lead block's unk_60 (func_8002FC1C)
================
*/
s32 func_8004ECF8( void )
{
    u32 addr;

    D_80011420.unk_28 = D_800D2D1C;
    addr = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 ) | ( D_8012D108.unk_0[2] << 16 )
         | ( D_8012D108.unk_0[3] << 24 );
    D_8012D108.unk_0 += 4;
    D_80011420.unk_0 = addr;
    D_800D2D98 = ( (s32 (*)( void ))addr )();
    if ( D_80011420.unk_60 != 0 ) {
        func_8002FC1C( D_80011420.unk_60 );
    }
    return -2;
}

/*
================
func_8004ED94

Script command op (0x19 sets the flag): the 16-bit id after it and a signed mode byte, which
-1 follows with three colour bytes. Id 0 is the party (func_80034530), -1 func_8004C140's
actor, a negative one a script variable, else the func_8003AE04 actor of that kind with mask 2
(func_8003B83C)
================
*/
s32 func_8004ED94( s32 op )
{
    s16 id;
    s16 index;
    s16 mode;
    u8 r;
    u8 g;
    u8 b;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    mode = (s8)*D_8012D108.unk_0++;
    // r, g and b are left unset for the other modes, which do not read them
    if ( mode == -1 ) {
        r = *D_8012D108.unk_0++;
        g = *D_8012D108.unk_0++;
        b = *D_8012D108.unk_0++;
    }
    if ( id == 0 ) {
        func_80034530( &gameState, mode, op == 0x19, r, g, b );
        return -2;
    }
    if ( id == -1 ) {
        index = func_8004C140();
    } else {
        if ( id < 0 ) {
            id = ( &D_8010DFB8.unk_0[20] )[id].n;
        }
        index = func_8003AE04( id, 2 );
    }
    func_8003B83C( index, mode, op == 0x19, r, g, b );
    return -2;
}

/*
================
func_8004EEE8

Script command, by the byte after it: 0xFF copies map tiles (pairs of 16-bit destination and
source tiles for func_8002F130, ended by 0xFFFF); 0xFE loads images (16-bit resource ids past
206, ended by 0xFFFF, each with the rect of its plain pixels and the rect of the LZSS data that
follows them); else it is a state for func_8002F2F4 with each byte after it, ended by 0xFF
================
*/
s32 func_8004EEE8( void )
{
    RECT rect;
    u16 *image;
    s32 src;
    // RULE-EXCEPTION: R30, one id for the destination tile, the image and the animated tile:
    // retail holds all three in $a0 and copies the tile to $a1 for func_8002F130; a local of its
    // own is built in $a1 directly
    s32 id;
    s32 mode;

    mode = *D_8012D108.unk_0++;
    if ( mode == 0xFF ) {
        while ( 1 ) {
            id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            if ( id == 0xFFFF ) {
                break;
            }
            src = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            // RULE-EXCEPTION: R25, no parameter list in scope: id and src go unextended (1E30C.h)
            func_8002F130( gameState.player->layer, id, src );
        }
    } else if ( mode == 0xFE ) {
        while ( 1 ) {
            id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            if ( id == 0xFFFF ) {
                break;
            }
            image = func_80025208( id + 206 );
            rect.x = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            rect.y = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            rect.w = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            rect.h = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            LoadImage( &rect, (u_long *)image );
            image += rect.w * rect.h;
            rect.x = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            rect.y = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            rect.w = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            rect.h = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
            D_8012D108.unk_0 += 2;
            Sys_LzLoadImage( &rect, (u8 *)image );
        }
    } else {
        while ( ( id = *D_8012D108.unk_0++ ) != 0xFF ) {
            func_8002F2F4( id, mode );
        }
    }
    return -2;
}

/*
================
func_8004F1B0

Script command: the 16-bit id after it, a signed mode byte and four 16-bit values (a place x, z
unless -1, and a speed); id 0 sets them on the party (func_80034074), -1 on func_8004C140's
actor, a negative one names a script variable, else the func_8003AE04 actor of that kind with
mask 2 (func_8003B8DC)
================
*/
s32 func_8004F1B0( void )
{
    s16 id;
    s16 index;
    s16 mode;
    s16 x;
    s16 z;
    s16 vx;
    s16 vz;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    mode = (s8)*D_8012D108.unk_0++;
    x = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    z = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    vx = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    vz = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    if ( id == 0 ) {
        func_80034074( &gameState, mode, x, z, vx, vz );
        return -2;
    }
    if ( id == -1 ) {
        index = func_8004C140();
    } else {
        if ( id < 0 ) {
            id = ( &D_8010DFB8.unk_0[20] )[id].n;
        }
        index = func_8003AE04( id, 2 );
    }
    func_8003B8DC( index, mode, x, z, vx, vz );
    return -2;
}

/*
================
func_8004F394

Script command: func_800428E0 of the given kind (the byte) on an actor: the 16-bit id after the
command, -1 for func_8004C140's actor, a negative one for a script variable; then the
func_8003AE04 actor of that kind with mask 2. Nothing for id 0
================
*/
s32 func_8004F394( void )
{
    fldActor_t *actor;
    s16 id;
    s16 index;
    u8 kind;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    kind = *D_8012D108.unk_0++;
    if ( id != 0 ) {
        if ( id == -1 ) {
            index = func_8004C140();
        } else {
            if ( id < 0 ) {
                // counted back from the end of the 20 variables; retail folds the 20 into the
                // base address, which unk_0[id + 20] does not give
                id = ( &D_8010DFB8.unk_0[20] )[id].n;
            }
            index = func_8003AE04( id, 2 );
        }
        actor = Fld_GetActor( index );
        func_800428E0( &actor->body, actor, kind );
    }
    return -2;
}

/*
================
func_8004F458

Script command: the 16-bit id, x and z after it. Sets flags 0x1100 on the leader (id 0) or on
an actor (-1 func_8004C140's, a negative id a script variable, else the func_8003AE04 actor of
that kind with mask 2), which also gets state 2; x and z (-1: the actor's, -2: the leader's)
go to the target place D_8011FB08, whose timer is cleared.
Each arm stores the target place itself: one store sequence after the if leaves the five stores
and the return value in one block, where sched1 puts v0 = -2 first; per arm, jump2 merges the
two identical tails after sched1 (US and EU exact)
================
*/
s32 func_8004F458( void )
{
    fldActor_t *actor;
    s16 id;
    s16 index;
    s16 x;
    s16 z;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    x = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    z = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    if ( id == 0 ) {
        gameState.leader->body.flags |= 0x1100;
        D_8011FB08.unk_C = x;
        D_8011FB08.unk_8 = x;
        D_8011FB08.unk_E = z;
        D_8011FB08.unk_A = z;
        D_8011FB08.unk_0 = 0;
    } else {
        if ( id == -1 ) {
            index = func_8004C140();
        } else {
            if ( id < 0 ) {
                id = ( &D_8010DFB8.unk_0[20] )[id].n;
            }
            index = func_8003AE04( id, 2 );
        }
        actor = Fld_GetActor( index );
        actor->state = 2;
        actor->body.flags |= 0x1100;
        if ( x == -1 ) {
            x = actor->body.x;
        }
        if ( z == -1 ) {
            z = actor->body.z;
        }
        if ( x == -2 ) {
            x = gameState.leader->body.x;
        }
        if ( z == -2 ) {
            z = gameState.leader->body.z;
        }
        D_8011FB08.unk_C = x;
        D_8011FB08.unk_8 = x;
        D_8011FB08.unk_E = z;
        D_8011FB08.unk_A = z;
        D_8011FB08.unk_0 = 0;
    }
    return -2;
}

/*
================
func_8004F618

Script command on the second layer's windows (D_8012D288, bits 16 and 17 of fldLayers[1]):
a mode byte and a 16-bit value. Mode 1 or 2 opens window mode - 1 at the place and size after
it (-1, -2 close it); the layer is drawn with them while one is open (D_800D2DC0). Mode 0
opens the next free window on the actor of that kind, when the map allows it (unk_9)
================
*/
s32 func_8004F618( void )
{
    fldActor_t *actor;
    unk8012D288_t *win;
    s16 id;
    s16 mode;
    s32 i;

    mode = (s8)*D_8012D108.unk_0++;
    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    if ( mode != 0 ) {
        win = &D_8012D288[ABS( mode ) - 1];
        win->unk_0 = id;
        win->unk_2 = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        win->unk_4 = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        win->unk_6 = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        win->unk_8 = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        win->unk_A = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        if ( mode == 1 ) {
            fldLayers[1].flags |= LAYERF_WINDOW0;
        }
        if ( mode == -1 ) {
            fldLayers[1].flags &= ~LAYERF_WINDOW0;
        }
        if ( mode == 2 ) {
            fldLayers[1].flags |= LAYERF_WINDOW1;
        }
        if ( mode == -2 ) {
            fldLayers[1].flags &= ~LAYERF_WINDOW1;
        }
        if ( fldLayers[1].flags & LAYERF_WINDOWS ) {
            fldLayers[1].flags |= LAYERF_DRAWN;
        } else {
            fldLayers[1].flags &= ~LAYERF_DRAWN;
        }
        if ( fldLayers[1].flags & LAYERF_WINDOWS ) {
            D_800D2DC0 = 1;
            Fld_RedrawWindows( &fldLayers[1] );
        } else {
            D_800D2DC0 = 0;
        }
    } else {
        if ( D_8012D108.unk_28->unk_9 != 0 ) {
            actor = Fld_GetActor( func_8003AE04( id, 0 ) );
            i = ( fldLayers[1].flags >> 16 ) & 1;
            win = &D_8012D288[i];
            win->unk_0 = actor->body.x / 16 - win->unk_4 / 2;
            win->unk_2 = actor->body.z / 16 - win->unk_6 / 2;
            fldLayers[1].flags |= LAYERF_DRAWN;
            switch ( i ) {
            case 0:
                fldLayers[1].flags |= LAYERF_WINDOW0;
                actor->body.flags |= 0x40000;
                break;
            case 1:
                fldLayers[1].flags |= LAYERF_WINDOW1;
                actor->body.flags |= 0x80000;
                break;
            }
        }
        if ( fldLayers[1].flags & LAYERF_WINDOWS ) {
            Fld_RedrawWindows( &fldLayers[1] );
        }
    }
    return -2;
}

/*
================
func_8004F9D8

Script command: starts the on-screen timer D_8012D108.unk_58 (frames) at the minutes and
seconds after it, towards the minutes and seconds after those (unk_5C), counting up (unk_54
1, to the end of that second) or down (-1); the fifth value hides the tenths. Equal times
close the timer's panel
================
*/
s32 func_8004F9D8( void )
{
    s16 minutes;
    s16 seconds;
    s16 endMinutes;
    s16 endSeconds;
    s16 noTenths;
    s32 start;
    s32 end;

    minutes = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    seconds = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    endMinutes = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    endSeconds = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    noTenths = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    start = minutes * 3600 + seconds * 60;
    end = endMinutes * 3600 + endSeconds * 60;
    D_8012D108.unk_58 = start;
    D_8012D108.unk_5C = end;
    D_8012D108.unk_56 = noTenths;
    if ( start == end ) {
        D_8012D108.unk_54 = 0;
        Menu_ClosePanel( &D_80117A18 );
    } else {
        if ( start < end ) {
            D_8012D108.unk_54 = 1;
            D_8012D108.unk_5C = end + 59;
        }
        if ( D_8012D108.unk_5C < start ) {
            D_8012D108.unk_54 = -1;
            // BUG (decision V): retail reloads unk_5C and stores it back unchanged here (lw, sw);
            // the statement that compiled to it is unknown (the up branch adds 59 to the end).
            // Not setVector or another SDK macro: retail stores only this one word, not the
            // words around it. EU (cdk) is exact with this line and 15 words off without it,
            // and `= end` is 3 words off in US and 9 in EU (lane 77): the original had a
            // statement here that stores unk_5C unchanged; its spelling is open
            // RULE-EXCEPTION: R17, decision V: EU proves a statement here; its spelling is open
            D_8012D108.unk_5C = D_8012D108.unk_5C;
        }
        if ( noTenths ) {
            Menu_OpenPanel( &D_80117A18, &D_800C85A4[4], PANELF_INSTANT );
        } else {
            Menu_OpenPanel( &D_80117A18, &D_800C85A4[5], PANELF_INSTANT );
        }
    }
    return -2;
}

/*
================
func_8004FBC4

Script command: the 24-bit id after it: with bit 23 set, kept (without that bit) in
D_800D2E24; with bit 12, Snd_SetupSfxTables with its low 12 bits; else played with Snd_Play
================
*/
s32 func_8004FBC4( void )
{
    s32 id;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 ) | ( D_8012D108.unk_0[2] << 16 );
    D_8012D108.unk_0 += 3;
    if ( id & 0x800000 ) {
        id &= ~0x800000;
        D_800D2E24 = id;
    } else if ( id & 0x1000 ) {
        Snd_SetupSfxTables( 3, id & 0xFFF );
    } else {
        Snd_Play( id );
    }
    return -2;
}

/*
================
func_8004FC5C

Script command: Snd_PlayMusic with the 24-bit id after it, which also goes to D_800D2D18 when
none of its bits 0xF3F000 are set
================
*/
s32 func_8004FC5C( void )
{
    s32 id;

    id = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 ) | ( D_8012D108.unk_0[2] << 16 );
    D_8012D108.unk_0 += 3;
    Snd_PlayMusic( id );
    if ( !( id & 0xF3F000 ) ) {
        D_800D2D18 = id;
    }
    return -2;
}

/*
================
func_8004FCD8

Script command on vehicle c's record gameState.vehicles[c] (the signed bytes after it: c, then
a state): a state of 0 or more takes the highest flight level, x, z (16-bit; -2 the leader's, z
-3 the leader's - 16) and a direction byte, each kept unless -1, and places the vehicle
(Fld_PlaceVehicle, while worldMode is set); the player gets off it first. State -2 clears
flag 0x2 of its actor, any other negative one puts the player on it
================
*/
s32 func_8004FCD8( void )
{
    fldActor_t *actor;
    gameVehicle_t *rec;
    s16 c;
    s16 state;
    s16 b;
    s16 x;
    s16 z;
    s16 dir;

    c = (s8)*D_8012D108.unk_0++;
    state = (s8)*D_8012D108.unk_0++;
    if ( state >= 0 ) {
        b = (s8)*D_8012D108.unk_0++;
        x = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        z = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
        D_8012D108.unk_0 += 2;
        dir = (s8)*D_8012D108.unk_0++;
        if ( x == -2 ) {
            x = gameState.leader->body.x;
        }
        if ( z == -2 ) {
            z = gameState.leader->body.z;
        }
        if ( z == -3 ) {
            z = gameState.leader->body.z - 16;
        }
        rec = &gameState.vehicles[c];
        rec->placed = state;
        if ( gameState.player->vehicle == c ) {
            gameState.player->vehicle = 0;
            D_800D25EC = 0;
        }
        if ( state != 0 ) {
            if ( b != -1 ) {
                rec->maxLevel = b;
            }
            if ( x != -1 ) {
                rec->x = x;
            }
            if ( z != -1 ) {
                rec->z = z;
            }
            if ( dir != -1 ) {
                rec->dir = dir * 3;
            }
            if ( worldMode != 0 ) {
                Fld_PlaceVehicle( c );
            }
        }
        return -2;
    }
    if ( state == -2 ) {
        func_8003B528( Fld_FindVehicle( c ) - 1, 2 );
        return -2;
    }
    gameState.player->vehicle = Fld_FindVehicle( c );
    actor = Fld_GetActor( gameState.player->vehicle - 1 );
    gameState.player->vehicleKind = actor->def->unk_6;
    func_8003B528( gameState.player->vehicle - 1, 2 );
    func_8004CF78( actor->body.x, actor->body.z, actor->body.facing );
    func_8004D000( 0 );
    gameState.leader->body.speed = c != 2 ? leaderSpeed * 2 : leaderSpeed;
    D_800D25EC = 1;
    return -2;
}

/*
================
func_8004FFDC

Script command: sets setting byte 6 and D_800D2CAB, then runs func_80024F48
================
*/
void func_8004FFDC( void )
{
    D_800D2544->unk_6 = 1;
    D_800D2CAB = 1;
    func_80024F48();
}

/*
================
func_80050014

Script command: the two 16-bit values and the signed byte after it go to gameState.unk_464,
unk_468 and unk_46C
================
*/
s32 func_80050014( void )
{
    gameState.unk_464 = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    gameState.unk_468 = D_8012D108.unk_0[0] | ( D_8012D108.unk_0[1] << 8 );
    D_8012D108.unk_0 += 2;
    gameState.unk_46C = (s8)*D_8012D108.unk_0++;
    return -2;
}

void func_80050084(void) {
}

/*
================
func_8005008C

func_80021D14 (back to main's setjmp)
================
*/
void func_8005008C( void )
{
    func_80021D14();
}

/*
================
func_800500AC

Script command: func_8002F5D0 with the two bytes after it
================
*/
s32 func_800500AC( void )
{
    s32 i;
    s32 set;

    i = *D_8012D108.unk_0++;
    set = *D_8012D108.unk_0++;
    func_8002F5D0( i, set );
    return -2;
}

/* ===== Script: starting scripts and the interpreter ===== */

/*
================
func_800500F4

Starts the map's script for actor kind kind, as actor (-1 for none), after clearing flags
0x1E0..0x1EA (not 0x1E3) and setting flag (unless negative). While a script runs the start
waits in pendingStartKinds (four at most); nothing while D_800D2C38 is set or the player's action is
of kind 9
================
*/
void func_800500F4( s32 kind, s32 flag, fldActor_t *actor )
{
    if ( D_800D2C38 != 0 ) {
        return;
    }
    if ( gameState.player->act.state != 0 && gameState.player->act.kind == 9 ) {
        return;
    }
    D_800D2D44 = 0;
    if ( D_8012D108.unk_0 != NULL ) {
        if ( pendingStartCount < 4 ) {
            pendingStartKinds[pendingStartCount] = kind;
            pendingStartFlags[pendingStartCount] = flag;
            pendingStartActors[pendingStartCount] = actor;
            pendingStartCount++;
        }
        return;
    }
    D_800D2DC0 = 0;
    D_800D2C50 |= 2;
    func_80050E04( 0x1E0 );
    func_80050E04( 0x1E1 );
    func_80050E04( 0x1E2 );
    func_80050E04( 0x1E4 );
    func_80050E04( 0x1E5 );
    func_80050E04( 0x1E6 );
    func_80050E04( 0x1E7 );
    func_80050E04( 0x1E8 );
    func_80050E04( 0x1E9 );
    func_80050E04( 0x1EA );
    if ( flag >= 0 ) {
        func_80050DC0( flag );
    }
    D_8012D108.unk_0 = func_80050BD4( (u8 *)D_8012D108.unk_24 + D_8012D108.unk_40[kind] );
    D_8012D108.unk_8 = -1;
    if ( actor == (fldActor_t *)-1 ) {
        D_8012D108.unk_20 = -1;
    } else {
        D_8012D108.unk_20 = actor - Fld_GetActor( 0 );
    }
    D_800D2F0C = 0;
}

/*
================
func_800502E0

Starts script i of D_80019B08 (not while D_800D2C38 is set): no command pending, D_800D2C50
bit 1 set, and its number in D_8010DFB8.unk_CC
================
*/
void func_800502E0( s32 i )
{
    u8 *script;

    if ( D_800D2C38 == 0 ) {
        script = D_80019B08[i];
        D_8012D108.unk_8 = -1;
        D_800D2DC0 = 0;
        D_8012D108.unk_20 = -1;
        D_800D2F0C = 0;
        D_8010DFB8.unk_CC = i;
        D_800D2C50 |= 2;
        D_8012D108.unk_0 = script;
    }
}

/*
================
func_80050354

Starts the map's script i (D_8012D108.unk_50), unless a script runs or the map has none
================
*/
void func_80050354( s32 i )
{
    if ( D_8012D108.unk_50 != NULL && D_8012D108.unk_0 == NULL ) {
        D_800D2DC0 = 0;
        D_800D2C50 |= 2;
        D_8012D108.unk_0 = func_80050BD4( (u8 *)D_8012D108.unk_24 + D_8012D108.unk_50[i] );
        D_8012D108.unk_8 = -1;
        D_8012D108.unk_20 = -1;
        D_800D2F0C = 0;
    }
}

/*
================
func_800503F0

Starts the map's script D_8012D108.unk_56, if it has one
================
*/
void func_800503F0( void )
{
    if ( D_8012D108.unk_56 != 0 ) {
        D_800D2DC0 = 0;
        D_800D2C50 |= 2;
        D_8012D108.unk_0 = func_80050BD4( (u8 *)D_8012D108.unk_24 + D_8012D108.unk_56 );
        D_8012D108.unk_8 = -1;
        D_8012D108.unk_20 = -1;
        D_800D2F0C = 0;
    }
}

/*
================
func_80050464

The map's part of a frame, given the pad word. Counts the script timer D_8012D108.unk_58 up
(a tick sound every 60 frames, func_800503F0 at its end); handles the actor the leader touches
(its script starts with func_800500F4: 0x1E5 for flag 0x40000, 0x1E1 for 0x80004000, else
0x1E0; flag 4 is a way out, func_8003205C) and the one it stopped touching (0x1E6); then runs
the script commands while D_800D2C50 has flag 2. Returns pad, without 0x20340000 once the
script has ended
================
*/
s32 func_80050464( s32 pad )
{
    fldActor_t *actor;
    fldPlayer_t *pl;
    gameState_t *game;
    s32 ok;
    s32 touch;
    s32 bits;
    s32 kind;
    s32 flag;
    s32 op;
    s32 i;

    touch = 0;
    gameState.player->unk_10 = 0;
    if ( !( D_800D2C50 & 0x60000006 ) ) {
        if ( D_8012D108.unk_54 != 0
             && ( gameState.player->act.state == 0 || gameState.player->act.kind != 9 )
             && gameState.player->unk_F2 == 0 && !( gameState.leader->body.flags & 0x80 )
             && D_8012D108.unk_58 >= 0 && D_8012D108.unk_58 <= 215998 ) {
            D_8012D108.unk_58 += D_8012D108.unk_54;
            if ( D_8012D108.unk_58 % 60 == 0 && D_8010E15C != 0 ) {
                Snd_Play( D_8010E15C | 0x40000 );
            }
            if ( D_8012D108.unk_58 == D_8012D108.unk_5C ) {
                D_8012D108.unk_54 = 0;
                func_800503F0();
            }
        }
        game = &gameState;
        pl = gameState.player;
        if ( gameState.leader->touched != 0 ) {
            actor = Fld_GetActor( gameState.leader->touched - 1 );
            ok = 1;
            if ( pl->vehicle != 0 && pl->vehicleKind == 2 && D_800D25EC != 0
                 && ( !( actor->flags & 0x800 ) || actor->def->unk_C < 0 ) ) {
                ok = 0;
            }
            // the test for a new actor under flag 0x10000 is written in both branches: retail
            // jumps from the first into the one copy GCC keeps (cross-jumping)
            if ( ( pad & 0x200000 ) && pl->unk_F2 == 0 && pl->unk_F8 == 0 && pl->act.state == 0
                 && pl->knock.state == 0 && pl->unk_E0 == 0 && pl->unk_E8 == 0
                 && pl->lift.actor == 0 && func_80042870( 0x10 ) == 0 && ok ) {
                if ( !( game->leader->unk_2C & 0x10000 ) ) {
                    touch = 1;
                    func_8003296C( &gameState );
                } else if ( game->leader->unk_2A == 0
                            || actor->def->unk_A
                                   != Fld_GetActor( game->leader->unk_2A - 1 )->def->unk_A ) {
                    touch = 1;
                }
            } else if ( pl->unk_F2 == 0 && pl->unk_F8 == 0 && ( game->leader->unk_2C & 0x10000 ) ) {
                if ( game->leader->unk_2A == 0
                     || actor->def->unk_A
                            != Fld_GetActor( game->leader->unk_2A - 1 )->def->unk_A ) {
                    touch = 1;
                }
            }
            if ( touch ) {
                bits = game->leader->unk_2C;
                if ( bits & 4 ) {
                    if ( pl->lift.actor == 0 ) {
                        func_8003205C( game );
                        game->leader->body.speed = leaderSpeed;
                    }
                } else {
                    kind = actor->def->unk_A;
                    if ( kind != 0 ) {
                        // BUG: flag stays unset when unk_C is negative without flag 0x4000
                        if ( bits & 0x40000 ) {
                            D_8010DFB8.unk_0[15].n = -1;
                            flag = 0x1E5;
                        } else if ( bits & 0x80004000 ) {
                            if ( actor->def->unk_C >= 0 || ( bits & 0x4000 ) ) {
                                D_8010DFB8.unk_0[12].n = actor->def->unk_C;
                                flag = 0x1E1;
                            }
                        } else {
                            flag = 0x1E0;
                            if ( !( bits & 0x10001 ) ) {
                                for ( i = 0; i < partySize; i++ ) {
                                    gameState.places[gameState.party.ids[i]].body.speed =
                                        leaderSpeed;
                                }
                            }
                        }
                        if ( D_8012D108.unk_40[kind] >= 2 ) {
                            actor->held = 1;
                            func_800500F4( kind, flag, actor );
                        }
                        game->leader->unk_2A = game->leader->touched;
                    } else if ( worldMode != 0 && pl->vehicle == 0 ) {
                        pl->vehicle = game->leader->touched;
                        pl->vehicleKind = Fld_GetActor( pl->vehicle - 1 )->def->unk_6;
                        if ( pl->vehicleKind == 2 ) {
                            D_800D2604 = 0x40002;
                        }
                        if ( pl->vehicleKind == 0 || pl->vehicleKind == 2 ) {
                            func_800502E0( abs( pl->dir ) % 24 / 6 + 3 );
                        }
                        pl->unk_F4 = 0;
                        pl->anim.flags &= ~4;
                        func_80040018( 0 );
                        D_800E1110.r = D_800E1110.g = D_800E1110.b = 0x80;
                    }
                }
            }
        } else {
            if ( gameState.leader->unk_2A != 0 ) {
                gameState.leader->touched = gameState.leader->unk_2A;
                actor = Fld_GetActor( gameState.leader->unk_2A - 1 );
                if ( actor->flags & 0x40000 ) {
                    kind = actor->def->unk_A;
                    D_8010DFB8.unk_0[15].n = -1;
                    func_800500F4( kind, 0x1E6, actor );
                }
            }
            game->leader->unk_2A = 0;
        }
    }
    if ( ( D_800D2C50 & 0x60000004 ) && D_8010DFB8.unk_D8 == 0 ) {
        return pad;
    }
    if ( D_800D2C50 & 2 ) {
        do {
            op = D_8012D108.unk_8;
            if ( op < 0 ) {
                if ( D_8012D108.unk_10 != 0
                     && D_8012D108.unk_0 == D_8012D108.unk_80[D_8012D108.unk_10 - 1].unk_4 ) {
                    D_8012D108.unk_0 = D_8012D108.unk_80[D_8012D108.unk_10 - 1].unk_0;
                }
                op = *D_8012D108.unk_0++;
            }
            D_8012D108.unk_8 = D_800C85DC[op]( op, pad );
        } while ( D_8012D108.unk_8 == -2 );
        if ( !( D_800D2C50 & 2 ) ) {
            pad &= 0xDFCBFFFF;
        }
    }
    return pad;
}

/* ===== Script: map offsets, expressions, variables and flags ===== */

/* The expression evaluator: an operator byte (D_800C8680) and its operands; the operands that
   name a variable take a new value with set > 0. The flag bits D_80104570 */

/*
================
func_80050BD4

p, moved up 64 KiB when it lies below the buffer of resource -4
================
*/
u8 *func_80050BD4( u8 *p )
{
    if ( p < (u8 *)func_80025208( -4 ) ) {
        p += 0x10000;
    }
    return p;
}

/*
================
func_80050C14

The map data at the 16-bit offset at p (low byte first)
================
*/
u8 *func_80050C14( u8 *p )
{
    return func_80050BD4( (u8 *)D_8012D108.unk_24 + ( p[0] | ( p[1] << 8 ) ) );
}

/*
================
func_80050C4C

Past the 16-bit offset at p when cond is 0, else its target
================
*/
u8 *func_80050C4C( u8 *p, s32 cond )
{
    if ( cond != 0 ) {
        return func_80050C14( p );
    }
    return p + 2;
}

/*
================
func_80050C78

Evaluates the script expression at *cursor: runs the operator its first byte names
(D_800C8680), which reads its operands past it
================
*/
s32 func_80050C78( u8 **cursor )
{
    return D_800C8680[*( *cursor )++]( cursor, 0 );
}

/*
================
func_80050CC4

Script operand: a 16-bit signed constant (low byte first)
================
*/
s32 func_80050CC4( u8 **cursor, s32 set )
{
    u8 *p;

    p = *cursor;
    *cursor = p + 2;
    return (s16)( p[0] | ( p[1] << 8 ) );
}

/*
================
func_80050CF0

Script variable D_800D2D98: set from the next expression when set > 0
================
*/
s32 func_80050CF0( u8 **cursor, s32 set )
{
    if ( set > 0 ) {
        D_800D2D98 = func_80050C78( cursor );
    }
    return D_800D2D98;
}

/*
================
func_80050D24

Script operand: a random number
================
*/
s32 func_80050D24( u8 **cursor, s32 set )
{
    return rand();
}

/*
================
func_80050D44

Script operand: a variable of D_8010DFB8 (a negative number n is variable n + 20); with set > 0
it first takes the value of the expression after it
================
*/
s32 func_80050D44( u8 **cursor, s32 set )
{
    s32 i;

    i = func_80050C78( cursor );
    if ( i < 0 ) {
        i += 20;
    }
    if ( set > 0 ) {
        D_8010DFB8.unk_0[i].n = func_80050C78( cursor );
    }
    return D_8010DFB8.unk_0[i].n;
}

/*
================
func_80050DC0

Sets flag i of D_80104570
================
*/
void func_80050DC0( s32 i )
{
    D_80104570[i / 32] |= 1 << ( i % 32 );
}

/*
================
func_80050E04

Clears flag i of D_80104570
================
*/
void func_80050E04( s32 i )
{
    D_80104570[i / 32] &= ~( 1 << ( i % 32 ) );
}

INCLUDE_ASM("asm/main/nonmatchings/33EE8", func_80050E4C);
#ifdef NON_MATCHING
/*
================
func_80050E4C

Flag i of D_80104570: -1 when set, else 0

NON_MATCHING (exact, parked): byte-exact only with the single-use locals word and bit, which
keep GCC from folding the test into (word >> r) & 1; its siblings func_80050DC0 and
func_80050E04 match only without them. A temp that steers codegen (Section F), so open
Sweep 2 (2026-12-02): an if with return -1 / return 0, a ?:, the plain -( ( ... ) != 0 ), and a word
or a bit local alone all fold into the shift (850..1190 against 0); only both locals keep the and
Reviewed 2026-12-12: still parked; EU@cdk is 1 word off with these locals (counterpart ratio 0.70)
Lane 79: the EU counterpart is right (neighbours map 1:1, DC0/E04/E90 exact; the 0.70 is cdk's
branch for the != 0). EU's one word: it sets up D_80104570's address before the sll; the same with
?:, a bit = *word & mask local or D_80104570 + i / 32 (an if/return: EU 19 words), so still parked
Lane 106: word = D_80104570 then word += i / 32 (US 8, EU 7), word as a value local (US 3, EU 5),
bit declared first, u32 bit: none better than EU 1 word, so still parked
================
*/
s32 func_80050E4C( s32 i )
{
    s32 *word;
    s32 bit;

    word = &D_80104570[i / 32];
    bit = 1 << ( i % 32 );
    return -( ( *word & bit ) != 0 );
}
#endif

/*
================
func_80050E90

Script variable: flag n of D_80104570 (-1 and -2: the current actor's two flag ids), set or
cleared from the next expression when set > 0; flags from 0x500 on read as 0
================
*/
s32 func_80050E90( u8 **cursor, s32 set )
{
    s32 n;
    s32 value;

    n = func_80050C78( cursor );
    if ( n == -1 ) {
        n = Fld_GetActor( func_8004C140() )->def->unk_0;
    } else if ( n == -2 ) {
        n = Fld_GetActor( func_8004C140() )->def->unk_2;
    }
    if ( set > 0 ) {
        value = func_80050C78( cursor );
    }
    if ( (u32)n < 0x500 ) {
        if ( set > 0 ) {
            if ( value != 0 ) {
                func_80050DC0( n );
            } else {
                func_80050E04( n );
            }
        }
        return func_80050E4C( n );
    }
    return 0;
}

/*
================
func_80050F88

Script operand: the address of the map data at a 16-bit offset
================
*/
s32 func_80050F88( u8 **cursor, s32 set )
{
    u8 *p;

    p = *cursor;
    *cursor = p + 2;
    return (s32)func_80050BD4( (u8 *)D_8012D108.unk_24 + ( p[0] | ( p[1] << 8 ) ) );
}

/*
================
func_80050FD0

The party size partySize
================
*/
s16 func_80050FD0( void )
{
    return partySize;
}

/*
================
func_80050FDC

Script variable gameState.gella: set from the next expression when set > 0
================
*/
s32 func_80050FDC( u8 **cursor, s32 set )
{
    if ( set > 0 ) {
        gameState.gella = func_80050C78( cursor );
    }
    return gameState.gella;
}

/*
================
func_80051010

Script variable: party slot n (set <= 0). With set > 0, n = -1 adds the character of the next
expression to the party at the leader's place (-1 when the party is full or has it), and
n = -2 takes it out (-1 when it was not in the party); the leader's record and
Fld_SetLeader follow the new first slot
================
*/
s32 func_80051010( u8 **cursor, s32 set )
{
    s32 id;
    s32 x;
    s32 z;
    s32 dir;
    s32 i;
    s32 j;
    s32 ch;

    id = func_80050C78( cursor );
    if ( set > 0 ) {
        if ( id == -1 ) {
            id = func_80050C78( cursor );
            if ( partySize == 3 ) {
                id = -1;
            } else {
                x = gameState.leader->body.x;
                z = gameState.leader->body.z;
                dir = gameState.leader->body.dir;
                for ( i = 0; i < partySize; i++ ) {
                    if ( gameState.party.ids[i] == id ) {
                        id = -1;
                        break;
                    }
                }
                if ( i >= partySize ) {
                    gameState.party.ids[partySize++] = id;
                    gameState.places[id].body.x = x;
                    gameState.places[id].body.z = z;
                    gameState.places[id].body.dir = dir;
                    if ( partySize >= 2 ) {
                        for ( j = 0; j < partySize; j++ ) {
                            gameState.unk_43A[gameState.party.ids[j]] = 1;
                        }
                        for ( ch = 0; ch < 3; ch++ ) {
                            if ( func_8003050C( ch ) == 0 && gameState.unk_43A[ch] != 0 ) {
                                gameState.party.ids[partySize++] = ch;
                                gameState.places[ch].body.x = x;
                                gameState.places[ch].body.z = z;
                                gameState.places[ch].body.dir = dir;
                            }
                        }
                        gameState.unk_43A[gameState.party.ids[0]] = 2;
                    }
                }
            }
        } else if ( id == -2 ) {
            id = func_80050C78( cursor );
            for ( i = 0; i < partySize; i++ ) {
                if ( gameState.party.ids[i] == id ) {
                    for ( j = i; j < partySize - 1; j++ ) {
                        gameState.party.ids[j] = gameState.party.ids[j + 1];
                    }
                    gameState.party.ids[j] = -1;
                    gameState.unk_43A[id] = 0;
                    if ( --partySize == 1 ) {
                        gameState.unk_43A[gameState.party.ids[0]] = 0;
                    }
                    break;
                }
            }
            if ( i >= partySize ) {
                id = -1;
            }
        }
    } else {
        id = gameState.party.ids[id];
    }
    if ( gameState.party.ids[0] != -1 ) {
        gameState.leader = &gameState.places[gameState.party.ids[0]];
        Fld_SetLeader( gameState.party.ids[0] );
    }
    return id;
}

/*
================
func_800513C4

Script variable: unk_2 of character n (level), set from the next expression when set > 0
================
*/
s32 func_800513C4( u8 **cursor, s32 set )
{
    s32 n;

    n = func_80050C78( cursor );
    if ( set > 0 ) {
        gameState.chars[n].level = func_80050C78( cursor );
    }
    return gameState.chars[n].level;
}

/*
================
func_80051450

Script variable: unk_20 of character n, set from the next expression when set > 0
================
*/
s32 func_80051450( u8 **cursor, s32 set )
{
    s32 n;

    n = func_80050C78( cursor );
    if ( set > 0 ) {
        gameState.chars[n].exp = func_80050C78( cursor );
    }
    return gameState.chars[n].exp;
}

/*
================
func_800514DC

Script variable: unk_1 of character n (flags), set from the next expression when set > 0
================
*/
s32 func_800514DC( u8 **cursor, s32 set )
{
    s32 n;

    n = func_80050C78( cursor );
    if ( set > 0 ) {
        gameState.chars[n].unk_1 = func_80050C78( cursor );
    }
    return gameState.chars[n].unk_1;
}

/*
================
func_80051568

The entry list gameState.items for the scripts: n 0 asks whether entry id is held (-1 when
it is, else 0); n > 0 adds one (up to 99 with the ones equipped, or into a free slot), n < 0
takes one away. 0 when that was done, else -1
================
*/
s32 func_80051568( s32 id, s32 n )
{
    s32 result;
    s32 full;
    s32 i;

    if ( n != 0 ) {
        full = 0;
        result = -1;
        for ( i = 0; i < 0x100; i++ ) {
            if ( gameState.items[i] == id && gameState.itemCounts[i] != 0 ) {
                if ( n > 0 ) {
                    if ( gameState.itemCounts[i] + Game_CountEquipped( id ) < 99 ) {
                        gameState.itemCounts[i]++;
                        result = 0;
                    } else {
                        full = 1;
                    }
                } else {
                    gameState.itemCounts[i]--;
                    result = 0;
                }
                break;
            }
        }
        if ( result != 0 && n > 0 && !full ) {
            for ( i = 0; i < 0x100; i++ ) {
                if ( gameState.itemCounts[i] == 0 ) {
                    gameState.items[i] = id;
                    gameState.itemCounts[i] = 1;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 0x100; i++ ) {
            if ( gameState.itemCounts[i] != 0 && id == gameState.items[i] ) {
                result = -1;
                break;
            }
        }
    }
    return result;
}

/*
================
func_80051714

Script variable: whether the entry named by the next expression is held (func_80051568). With
set, that expression is followed by an entry id: one of it is added, or taken away when the
first value was -2
================
*/
s32 func_80051714( u8 **cursor, s32 set )
{
    s32 value;

    value = func_80050C78( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        return func_80051568( func_80050C78( cursor ), set );
    }
    return func_80051568( value, 0 );
}

/*
================
func_80051780

Script variable: whether character 2's list gameState.spells holds the entry named by the
next expression (-1 when it does). With set, that expression is followed by an entry id: it
is added into a free place (0xFF), or taken out when the first value was -2
================
*/
s32 func_80051780( u8 **cursor, s32 set )
{
    s32 result;
    s32 value;
    s32 i;

    value = func_80050C78( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        // RULE-EXCEPTION: R30, retail keeps the first value and the entry id in one register
        // (a2)
        value = func_80050C78( cursor );
        result = -1;
        for ( i = 0; i < 64; i++ ) {
            if ( gameState.spells[i] == value ) {
                result = 0;
                if ( set <= 0 ) {
                    gameState.spells[i] = 0xFF;
                }
                break;
            }
        }
        if ( result != 0 && set > 0 ) {
            for ( i = 0; i < 64; i++ ) {
                if ( gameState.spells[i] == 0xFF ) {
                    gameState.spells[i] = value;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 64; i++ ) {
            if ( gameState.spells[i] == 0xFF ) {
                break;
            }
            if ( value == gameState.spells[i] ) {
                result = -1;
                break;
            }
        }
    }
    return result;
}

/*
================
func_800518B8

Script variable: whether character 0's list gameState.arms holds the entry named by the
next expression (-1 when it does). With set, that expression is followed by an entry id: it
is added into a free place (0xFF), its unk_4 from armDefs, or taken out when the first
value was -2
================
*/
s32 func_800518B8( u8 **cursor, s32 set )
{
    s32 result;
    s32 value;
    s32 i;

    value = func_80050C78( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        // RULE-EXCEPTION: R30, retail keeps the first value and the entry id in one register
        // (a2), as in func_80051780
        value = func_80050C78( cursor );
        result = -1;
        for ( i = 0; i < 8; i++ ) {
            if ( gameState.arms[i].id == value ) {
                result = 0;
                if ( set <= 0 ) {
                    gameState.arms[i].id = 0xFF;
                }
                break;
            }
        }
        if ( result != 0 && set > 0 ) {
            for ( i = 0; i < 8; i++ ) {
                if ( gameState.arms[i].id == 0xFF ) {
                    gameState.arms[i].id = value;
                    gameState.arms[i].bullets =
                        armDefs[gameState.arms[i].id].bullets;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 8; i++ ) {
            if ( gameState.arms[i].id == 0xFF ) {
                break;
            }
            if ( value == gameState.arms[i].id ) {
                result = -1;
                break;
            }
        }
    }
    return result;
}

/*
================
func_80051A20

Script variable: whether character 1's list gameState.fastDraws holds the entry named by the
next expression (-1 when it does). With set, that expression is followed by an entry id: it
is added into a free place (0xFF) with its fastDrawDefs count, or taken out when the first value
was -2
================
*/
s32 func_80051A20( u8 **cursor, s32 set )
{
    s32 value;
    s32 result;
    s32 i;

    value = func_80050C78( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        // RULE-EXCEPTION: R30, retail keeps the first value and the entry id in one register
        // (a1); a separate id local moves 18 words
        value = func_80050C78( cursor );
        result = -1;
        for ( i = 0; i < 16; i++ ) {
            if ( gameState.fastDraws[i].id == value ) {
                result = 0;
                if ( set <= 0 ) {
                    gameState.fastDraws[i].id = 0xFF;
                }
                break;
            }
        }
        if ( result != 0 && set > 0 ) {
            for ( i = 0; i < 16; i++ ) {
                if ( gameState.fastDraws[i].id == 0xFF ) {
                    gameState.fastDraws[i].id = value;
                    gameState.fastDraws[i].cost = fastDrawDefs[value & 0xF].cost;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 16; i++ ) {
            if ( gameState.fastDraws[i].id == 0xFF ) {
                break;
            }
            if ( value == gameState.fastDraws[i].id ) {
                result = -1;
                break;
            }
        }
    }
    return result;
}

/*
================
func_80051B80

Script variable: whether a character holds tool id (the next expression; tools, 0xFF for an
empty place), -1 when one does. With set, that expression is followed by the tool: it is given
to its owner (character id / 4) in a free place, or taken away when the first value was -2
(the others move up, and tool with them); 0 once done, else -1
================
*/
s32 func_80051B80( u8 **cursor, s32 set )
{
    gameChar_t *ch;
    s32 id;
    s32 result;
    s32 i;
    s32 j;
    s32 k;

    id = func_80050C78( cursor );
    if ( set != 0 ) {
        if ( id == -2 ) {
            set = -set;
        }
        id = func_80050C78( cursor );
        result = -1;
        for ( i = 0; i < 3; i++ ) {
            ch = &gameState.chars[i];
            for ( j = 0; j < 4; j++ ) {
                if ( ch->tools[j] == id ) {
                    if ( set <= 0 ) {
                        for ( k = j; k < 3; k++ ) {
                            ch->tools[k] = ch->tools[k + 1];
                            if ( ch->tool == k && k != 0 ) {
                                ch->tool--;
                            }
                        }
                        ch->tools[k] = 0xFF;
                        if ( ch->tool == k && k != 0 ) {
                            ch->tool--;
                        }
                    }
                    result = 0;
                    break;
                }
            }
        }
        if ( result != 0 && set > 0 ) {
            i = id / 4;
            ch = &gameState.chars[i];
            for ( j = 0; j < 4; j++ ) {
                if ( ch->tools[j] == 0xFF ) {
                    ch->tools[j] = id;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 3; i++ ) {
            ch = &gameState.chars[i];
            for ( j = 0; j < 4; j++ ) {
                if ( ch->tools[j] == 0xFF ) {
                    break;
                }
                if ( id == ch->tools[j] ) {
                    result = -1;
                    break;
                }
            }
        }
    }
    return result;
}

/*
================
func_80051D7C

Script operator: a == b (-1 for true)
================
*/
s32 func_80051D7C( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return -( a == b );
}

/*
================
func_80051DBC

Script operator: a != b (-1 for true)
================
*/
s32 func_80051DBC( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return -( a != b );
}

/*
================
func_80051DFC

Script operator: a > b (-1 for true)
================
*/
s32 func_80051DFC( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return -( a > b );
}

/*
================
func_80051E38

Script operator: a >= b (-1 for true)
================
*/
s32 func_80051E38( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return -( a >= b );
}

/*
================
func_80051E78

Script operator: a < b (-1 for true)
================
*/
s32 func_80051E78( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return -( a < b );
}

/*
================
func_80051EB4

Script operator: a <= b (-1 for true)
================
*/
s32 func_80051EB4( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return -( a <= b );
}

/*
================
func_80051EF4

Script operator: a & b
================
*/
s32 func_80051EF4( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return a & b;
}

/*
================
func_80051F2C

Script operator: a | b
================
*/
s32 func_80051F2C( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return a | b;
}

/*
================
func_80051F64

Script operator: a ^ b
================
*/
s32 func_80051F64( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return a ^ b;
}

/*
================
func_80051F9C

Script operator: !a (1 for true, unlike the comparisons)
================
*/
s32 func_80051F9C( u8 **cursor, s32 set )
{
    return func_80050C78( cursor ) == 0;
}

/*
================
func_80051FBC

Script operator: a + b
================
*/
s32 func_80051FBC( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return a + b;
}

/*
================
func_80051FF4

Script operator: a - b
================
*/
s32 func_80051FF4( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return a - b;
}

/*
================
func_8005202C

Script operator: a * b
================
*/
s32 func_8005202C( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return a * b;
}

/*
================
func_80052068

Script operator: a / b
================
*/
s32 func_80052068( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return a / b;
}

/*
================
func_800520C8

Script operator: a % b
================
*/
s32 func_800520C8( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = func_80050C78( cursor );
    b = func_80050C78( cursor );
    return a % b;
}

/*
================
func_80052128

Evaluates the script expression at *cursor like func_80050C78, passing set to its operator
================
*/
s32 func_80052128( u8 **cursor, s32 set )
{
    return D_800C8680[*( *cursor )++]( cursor, set );
}
