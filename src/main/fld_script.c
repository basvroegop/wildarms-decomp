// fld_script.c -- the field's contact tests, items and spells, the field tools and the field script
// interpreter (to be split: reports/units.md, section 11)
// Starts at file offset 0x33EE8 of WILDARMS.EXE, formerly 33EE8.c; the file name is invented (R7).

#define PARTY_MENU_RING_AS_FIELDS /* decision N: see menu_main.h */
#define GROUND_AHEAD_AS_ARRAY     /* decision R: see fld_script.h */
#include "common.h"
#include "main/main.h"

// BUG: this unit was compiled against a loose byte at partyMenuRing + 6 (the low byte of the
// record's sound field sound), not the record (decision N in AGENTS.md): retail reads and writes it
// with lbu/sb, which no access to the s16 member gives
extern u8               partyMenuRequest;   // RULE-EXCEPTION: R2, decision N (see above)
// BUG: fld_effect's ground value, declared here as a larger object of unknown size (decision R):
// this unit keeps its address in a register over the probes (Game_UseOcarina), which GCC 2.7 does
// only for an object that is not small data; fld_effect reaches the same u16 through $gp. US and EU
// exact with this view
extern u16              groundAhead[];   // RULE-EXCEPTION: R2, decision R
#include <abs.h>
#include <memory.h>
#include <rand.h>

// this unit's .sdata
s32 pushFrames = 0;
s32 viewZoomTarget = 0;
s16 stateWalkX = 0;
s16 stateWalkZ = 0;
s16 stateWalkSteps = 0;
s32 currentArea = -1;
s32 nextArea = -1;
s32 areaGlow = 0;
s32 leavingArea = -1;
s32 resetAreaMove = 0;

s16 scriptWait;                     /* .sbss common: this unit reaches it through $gp */
s16 partySize;
s32 breakSound;
s16 grappleState;
s16 gloveTouched;
s16 watchTime;
s16 tearDropCount;
s16 radarRunning;
s16 skatesIndex;
s16 gloveTime;
s16 grappleIndex;
s16 lighterTime;
s16 tearTime;
s16 hanpanIndex;
s16 vaseTime;
s16 wandTime;
s16 currentRect;
s16 pendingStartCount;
s16 scriptWaitActor;
u8 encounterDelay;
RECT *textBoxRects;
s32 keepPartyPlace;
s32 areaLeft;
s32 areaTop;
s32 areaToX;
s32 areaToZ;
s32 areaRows;
s32 areaCols;
s32 textBoxColour;
s32 textPanelFlags;
s16 levelCap;
progRec_t *progRecs;
u8 *mapSoundOffsets;
u8 *mapSoundData;

/* ===== Field: bodies against the party leader and the actors ===== */

/* Collision of a moving body with the leader and the other actors, the world map's zoom towards
   nearby places, and which actor the leader touches */

/*
================
Fld_StopAtLeader

Stops the move *dx, *dz of body (sets both to 0) when it would end inside the party leader's
extent on the same layer
================
*/
void Fld_StopAtLeader( fldBody_t *body, s32 *dx, s32 *dz )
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
Fld_MoveAgainstActors

Moves body by *dx, *dz against the other actors (flag 2, one of 0x30001, none of 0x40000188,
and 0x2000 too without mask, kind on in fldMap.kindScripts, the same layer). The player's body
slides along an actor it would end inside (none with actor flag 1, nor with 0x1000 while
RUNF_SCRIPT is set); any other body stops at the first one, which gets flag 0x10000000
as body does. *dx, *dz get the move left; 1 + the actor that stopped it, -1 when the player
was stopped, else 0
================
*/
s32 Fld_MoveAgainstActors( fldBody_t *body, s32 mask, s32 *dx, s32 *dz )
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

    body->flags |= BODYF_TESTED;
    result = 0;
    stopped = 0;
    if ( !( *dx | *dz ) ) {
        return 0;
    }
    moveX = *dx;
    moveZ = *dz;
    baseX = body->x + body->centreX;
    baseZ = body->z + body->centreZ;
    n = actorCount;
    isPlayer = body == &gameState.leader->body;
    layer = body->layer;
    w = body->width;
    d = body->depth;
    kinds = fldMap.kindScripts;
    x = baseX + moveX;
    z = baseZ + moveZ;
    for ( actor = fldActors, i = 0; i < n; i++, actor++ ) {
        if ( !( moveX | moveZ ) ) {
            break;
        }
        other = &actor->body;
        if ( body == other || layer != other->layer ) {
            continue;
        }
        flags = other->flags;
        if ( !( flags & BODYF_SHOWN ) || !( flags & BODYF_DRAWN )
             || ( flags & ( mask ? BODYF_CARRIED | BODYF_FALLING | BODYF_SCRIPTED | BODYF_UNDER_AREA
                                  : BODYF_CARRIED | BODYF_FALLING | BODYF_SCRIPTED
                                        | BODYF_PASSES_LEADER | BODYF_UNDER_AREA ) )
             || !kinds[actor->def->kind] ) {
            continue;
        }
        actorFlags = actor->flags;
        if ( isPlayer ) {
            if ( ( actorFlags & ACTF_VEHICLE ) && ( runFlags & RUNF_SCRIPT ) ) {
                continue;
            }
        } else if ( ( actorFlags & ACTF_PASSABLE ) && !( actorFlags & mask ) ) {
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
                if ( actorFlags & ACTF_PASSABLE ) {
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
Fld_StartViewZoom

Starts the zoom on the world map (viewZoom) at 32, as the leader takes off (Fld_StepInput);
Fld_StepViewZoom lets it run out (invented name, R7)
================
*/
void Fld_StartViewZoom( void )
{
    viewZoom = 32;
}

/*
================
Fld_ClearViewZoom

Clears viewZoom; nothing calls it (invented name, R7)
================
*/
void Fld_ClearViewZoom( void )
{
    viewZoom = 0;
}

/*
================
Fld_StepViewZoom

Steps the zoom near the places of the world map (invented name, R7), while worldMode is set:
finds the nearest shown place (ACTF_PLACE) within 96 of body, not one whose definition's item is
negative while the player rides vehicle 2, and keeps in placeActor 1 + the one body stands
inside (0 for none). Unless the player rides vehicle 1, viewZoom moves by 2 towards three times
how much nearer than 96 it is (0 without one), with Fld_RedrawLayers( 60 ) on each step
================
*/
void Fld_StepViewZoom( fldBody_t *body )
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
    n = actorCount;
    near = 0;
    viewZoomTarget = 0;
    x = body->x + body->centreX;
    z = body->z + body->centreZ;
    if ( flightLevel == 0 && ( body->flags & BODYF_IN_VIEW ) ) {
        for ( i = 0, actor = fldActors; i < n; i++, actor++ ) {
            if ( !( actor->body.flags & BODYF_SHOWN ) || !( actor->flags & ACTF_PLACE ) ) {
                continue;
            }
            if ( gameState.player->vehicle != 0 && gameState.player->vehicleKind == 2
                 && actor->def->item < 0 ) {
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
            if ( inside != ABS( placeActor ) ) {
                placeActor = inside;
            }
        } else {
            placeActor = 0;
        }
    }
    if ( gameState.player->vehicle != 0 && gameState.player->vehicleKind == 1 ) {
        return;
    }
    if ( near != 0 ) {
        viewZoomTarget = ( 96 - best ) * 3;
        if ( viewZoom < viewZoomTarget ) {
            viewZoom += 2;
            if ( viewZoom > viewZoomTarget ) {
                viewZoom = viewZoomTarget;
            }
            Fld_RedrawLayers( 60 );
        } else if ( viewZoom > viewZoomTarget ) {
            viewZoom -= 2;
            if ( viewZoom < 0 ) {
                viewZoom = 0;
            }
            Fld_RedrawLayers( 60 );
        }
    } else {
        if ( viewZoom != 0 ) {
            viewZoom -= 2;
            if ( viewZoom < 0 ) {
                viewZoom = 0;
            }
            Fld_RedrawLayers( 60 );
        }
        placeActor = 0;
    }
}

/*
================
Fld_TouchActors

Tests the leader's record against the actors on its layer. ACTF_PASSABLE and
ACTF_ANY_SIDE actors count where they overlap the leader; the others only when the player faces
dir (a multiple of 6) and the step (dx, dz) along dir would overlap them, the nearest one
counting. The last actor hit goes to the record's touched and touchedFlags, the earlier one is let
go (held). With push set, an ACTF_PUSHABLE actor that the leader keeps walking into for 20 frames
is moved (Fld_PushActor). Returns 1 when the actor hit is not ACTF_PASSABLE
================
*/
s32 Fld_TouchActors( gameState_t *game, s32 dir, s32 dx, s32 dz, s32 push )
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
    if ( runFlags & RUNF_SCRIPT ) {
        return 0;
    }
    angle = ( dir / 3 ) << 9;
    dx += rsin( angle ) / 4096;
    dz += -rcos( angle ) / 4096;
    best = 0x7FFFFFFF;
    found = 0;
    hitFlags = 0;
    actor = &fldActors[actorCount - 1];
    i = actorCount - 1;
    x = self->body.x + self->body.centreX;
    z = self->body.z + self->body.centreZ;
    nx = x + dx;
    nz = z + dz;
    for ( ; i >= 0; i--, actor-- ) {
        flags = actor->body.flags;
        if ( layer != actor->body.layer || !( flags & BODYF_SHOWN ) || !( flags & BODYF_DRAWN )
             || ( flags & BODYF_NO_TOUCH ) ) {
            continue;
        }
        if ( actor->flags & ( ACTF_PASSABLE | ACTF_ANY_SIDE ) ) {
            distX = x - ( actor->body.x + actor->body.centreX );
            if ( distX < 0 ) {
                distX = ( actor->body.x + actor->body.centreX ) - x;
            }
            distZ = z - ( actor->body.z + actor->body.centreZ );
            if ( distZ < 0 ) {
                distZ = ( actor->body.z + actor->body.centreZ ) - z;
            }
            if ( actor->flags & ACTF_ANY_SIDE ) {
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
                fldActors[found - 1].held = 0;
            }
            hitFlags = actor->flags;
            found = i + 1;
            if ( ( hitFlags & ACTF_PUSHABLE ) && game->player->knock.state == 0
                 && game->player->bounce == 0 ) {
                hitFlags |= ACTF_PUSHED;
                if ( push != 0 && ( ( dz != 0 && distX < halfW / 2 && halfD >= distZ )
                                    || ( dx != 0 && halfW >= distX && distZ < halfD / 2 ) ) ) {
                    if ( ++pushFrames >= 20 ) {
                        pushFrames = 20;
                        if ( !( actor->flags & ACTF_PUSHED ) ) {
                            Fld_PushActor( actor, ( hitFlags & ACTF_SLIDES ) ? -1 : 8 );
                        }
                    }
                    break;
                }
                pushFrames = 0;
            }
        } else {
            actor->held = 0;
        }
    }
    if ( found != 0 ) {
        if ( fldMap.kindScripts[fldActors[found - 1].def->kind] != 0 ) {
            self->touched = found;
        }
        self->touchedFlags = hitFlags;
        result = !( hitFlags & ACTF_PASSABLE );
    } else {
        self->touched = 0;
        self->touchedFlags = 0;
        pushFrames = 0;
    }
    return result;
}

/*
================
Fld_FindActorAt

1 + the actor standing at body's place (same layer, same x and z), or 0. Only visible actors
(flag 2, one of 0x30001, none of 0x60000188) whose kind is on in fldMap.kindScripts count
================
*/
s32 Fld_FindActorAt( fldBody_t *body )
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

    actor = fldActors;
    i = 0;
    layer = body->layer;
    x = body->x;
    z = body->z;
    n = actorCount;
    kinds = fldMap.kindScripts;
    found = 0;
    for ( ; i < n; i++, actor++ ) {
        other = &actor->body;
        flags = other->flags;
        if ( body != other && layer == other->layer && ( flags & BODYF_SHOWN )
             && ( flags & BODYF_DRAWN )
             && !( flags & BODYF_NO_TOUCH ) && kinds[actor->def->kind] && x == other->x
             && z == other->z ) {
            found = i + 1;
            break;
        }
    }
    return found;
}

/* ===== Menus: the item windows' list and the text colours ===== */

/* The list the item, skill and equipment windows show (menuListIds with its counts menuListCounts),
   filled from the character's ARMs, Fast Draws or spells or from the item list */

/*
================
Menu_SetAutoBattleListLen

Sets the list length menuListLen to 6, the settings of Auto Battle each member has
(autoBattleHelp); slot, the member's, is not read. The Force window calls it too, with four Forces
to show (invented name, R7: from the length and the callers)
================
*/
void Menu_SetAutoBattleListLen( s32 slot )
{
    menuListLen = 6;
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
// RULE-EXCEPTION: R25, an int with no return value: menu_skill's Menu_SkillWinOpen schedules its
// Menu_GetSkillWinChar call and the scale stores only as GCC does when a later callee returns a
// value (exact in US and EU only then). guess: this callee (decision T); func_8005C054 or
// Menu_OpenWindow as s32 gives the same bytes everywhere. Chosen because it builds the list and
// its count menuListLen, which its callers read, the most likely of the three to have returned one
s32 Menu_FillSkillList( menuWindow_t *win, s32 slot )
{
    s32 i;

    menuListLen = 0;
    switch ( gameState.party.ids[slot] ) {
    case CHAR_RUDY:
        for ( i = 0; i < 8; i++ ) {
            menuListIds[i] = gameState.arms[i].id;
            menuListCounts[i] = gameState.arms[i].bullets;
            menuListLen++;
        }
        break;
    case CHAR_JACK:
        for ( i = 0; i < 16; i++ ) {
            menuListIds[i] = gameState.fastDraws[i].id;
            menuListCounts[i] = gameState.fastDraws[i].cost;
            menuListLen++;
        }
        break;
    case CHAR_CECILIA:
        for ( i = 0; i < 64; i++ ) {
            menuListIds[i] = gameState.spells[i];
            menuListCounts[i] = spellDefs[gameState.spells[i]].cost;
            menuListLen++;
        }
        break;
    }
    // BUG: i is not set for any other character id
    for ( ; i < 64; i++ ) {
        menuListIds[i] = 0xFF;
    }
    while ( menuListLen <= win->cursor[0] ) {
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

    menuListLen = 0;
    for ( i = 0; i < 0x100; i++ ) {
        menuListIds[i] = gameState.items[i];
        menuListCounts[i] = gameState.itemCounts[i];
        menuListLen++;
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

    menuListLen = 0;
    for ( i = 0; i < 0x100; i++ ) {
        if ( gameState.itemCounts[i] != 0 && Game_CanEquip( ch, slot, i ) ) {
            menuListIds[menuListLen] = i;
            menuListCounts[menuListLen] = gameState.itemCounts[i];
            menuListLen++;
        }
    }
    for ( i = menuListLen; i < 0x100; i++ ) {
        menuListCounts[i] = 0;
    }
    if ( menuListLen < 0x100 ) {
        menuListLen++;
    }
    while ( menuListLen <= win->cursor[0] ) {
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

    menuListLen = 0;
    for ( i = 0; i < 0x100; i++ ) {
        if ( gameState.itemCounts[i] != 0 ) {
            menuListIds[menuListLen] = gameState.items[i];
            menuListCounts[menuListLen] = gameState.itemCounts[i];
            menuListLen++;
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

    for ( i = 0; i < menuListLen; i++ ) {
        gameState.items[i] = menuListIds[i];
        gameState.itemCounts[i] = menuListCounts[i];
    }
    for ( i = menuListLen; i < 0x100; i++ ) {
        gameState.itemCounts[i] = 0;
        menuListCounts[i] = 0;
    }
}

/*
================
Menu_SortItems

Sorts the item windows' list (and its counts) by the entries' sortKey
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

    for ( i = 0; i < menuListLen - 1; i++ ) {
        for ( j = i + 1; j < menuListLen; j++ ) {
            a = menuListIds[i];
            b = menuListIds[j];
            if ( itemDefs[a].sortKey > itemDefs[b].sortKey ) {
                menuListIds[i] = b;
                menuListIds[j] = a;
                n = menuListCounts[i];
                m = menuListCounts[j];
                menuListCounts[i] = m;
                menuListCounts[j] = n;
            }
        }
    }
}

/*
================
Game_GetCharLook

Returns the look of character n, the index of their face and their sprites: n, but 3 for Cecilia
while script variable 19 is 0
================
*/
s32 Game_GetCharLook( s32 n )
{
    if ( n == CHAR_CECILIA && scriptBlock.vars[19].n == 0 ) {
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

Whether the entry in list slot i of gameState.items is for character ch (chars)
and slot slot (EQUIP_BIT of its slots)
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

Stat i that entry id adds to rec: its stats[i], or with slots bit 0 set that percentage of
rec's own stat (at least 1; 0 when the percentage is 0)
================
*/
s32 Game_GetEquipStat( charEquip_t *rec, s32 i, s32 id )
{
    itemDef_t *e;
    s32 n;
    s32 result;

    e = &itemDefs[id];
    if ( e->slots & EQUIP_BIT( EQUIP_RUNE ) ) {
        if ( e->stats[i] != 0 ) {
            n = rec->stats[i] * e->stats[i] / 100;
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

Sums ch's nine stats with what its equipment adds into statTotals: row 0 as equipped, row 1
with the list entry of item window slot list in equipment slot slot (none when its count is
0); the derived stats 4..7 add half or a tenth of 0..3, 7 is kept within 0..99, 8 within 0..4,
the others below 1000. The twin of menu_shop's Menu_CalcBuyStats
================
*/
void Game_CalcStats( gameChar_t *ch, s32 slot, s32 list )
{
    s32 i;
    s32 j;
    s32 k;

    // ch is read as the charEquip_t Game_GetEquipStat takes: the same offsets, and whether
    // they are one type is the open R1 question of game_state.h
    for ( i = 0; i < 9; i++ ) {
        statTotals[0][i] = statTotals[1][i] = 0;
    }
    for ( j = 0; j < 5; j++ ) {
        for ( i = 0; i < 9; i++ ) {
            if ( ch->equip[j] >= 0 ) {
                statTotals[0][i] += Game_GetEquipStat( (charEquip_t *)ch, i, ch->equip[j] );
            }
            if ( slot == j ) {
                if ( menuListCounts[list] ) {
                    statTotals[1][i] += Game_GetEquipStat( (charEquip_t *)ch, i,
                                                       gameState.items[menuListIds[list]] );
                }
            } else if ( ch->equip[j] >= 0 ) {
                statTotals[1][i] += Game_GetEquipStat( (charEquip_t *)ch, i, ch->equip[j] );
            }
        }
    }
    for ( i = 0; i < STAT_COUNT; i++ ) {
        for ( k = 0; k < 2; k++ ) {
            switch ( i ) {
            case STAT_ATTACK:
                statTotals[k][i] += statTotals[k][STAT_STRENGTH];
                break;
            case STAT_DEFENCE:
                statTotals[k][i] += statTotals[k][STAT_VITALITY] / 2;
                break;
            case STAT_RESISTANCE:
                statTotals[k][i] += statTotals[k][STAT_SORCERY] / 2;
                break;
            case STAT_PARRY:
                statTotals[k][i] += statTotals[k][STAT_RESPONSE] / 10;
                break;
            default:
                statTotals[k][i] += ( (charEquip_t *)ch )->stats[i];
                break;
            }
            switch ( i ) {
            case STAT_LUCK:
                if ( statTotals[k][i] < 0 ) {
                    statTotals[k][i] = 0;
                }
                if ( statTotals[k][i] >= 5 ) {
                    statTotals[k][i] = 4;
                }
                break;
            case STAT_PARRY:
                if ( statTotals[k][i] < 0 ) {
                    statTotals[k][i] = 0;
                }
                if ( statTotals[k][i] >= 100 ) {
                    statTotals[k][i] = 99;
                }
                break;
            default:
                if ( statTotals[k][i] >= 1000 ) {
                    statTotals[k][i] = 999;
                }
                break;
            }
        }
    }
}

/*
================
Game_RaiseLevelStats

Raises character id's stats by its level record: strength..response grow by the record's fields,
attack..parry follow from them (strength, half of vitality and sorcery, a tenth of response), and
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
    ch->strength += levels[level].strength;
    ch->vitality += levels[level].vitality;
    ch->sorcery += levels[level].sorcery;
    ch->response += levels[level].response;
    ch->attack = ch->strength;
    ch->defence = ch->vitality / 2;
    ch->resistance = ch->sorcery / 2;
    ch->parry = ch->response / 10;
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
next level's exp, up to levelCap (Snd_Play sound 5, Game_RaiseLevelStats each); then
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
    while ( ch->level < levelCap && ch->exp >= levels[ch->level + 1].exp ) {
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

Clears the distance walked since the last step (stateWalkX, stateWalkZ)
================
*/
void Fld_ResetSteps( void )
{
    stateWalkZ = 0;
    stateWalkX = 0;
}

/*
================
Fld_CountSteps

Per frame of walking: adds the player's step to the distance stateWalkX, stateWalkZ; each 32 of it
is a step (stateWalkSteps counts four). Each step a party member may lose its flags 8 (1 in 8) and
0x10 (1 in 16), gains 1 of hp up to maxHp or, each fourth step, of mp up to maxMp by its equipment
(ABIL_REGEN_HP, ABIL_REGEN_MP), and with flag 0x80 loses floorDamage[0] of hp (to 1) with a screen
flash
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

    if ( runFlags & RUNF_SCRIPT ) {
        Fld_ResetSteps();
        stateWalkSteps = 0;
    } else {
        dx = abs( player->stepX );
        dz = abs( player->stepZ );
        if ( dx | dz ) {
            stateWalkX += dx;
            stateWalkZ += dz;
            if ( ( stateWalkX + stateWalkZ ) / 32 != 0 ) {
                stateWalkSteps++;
                if ( scriptBlock.walkOnly == 0 ) {
                    for ( i = 0; i < partySize; i++ ) {
                        ch = &game->chars[game->party.ids[i]];
                        if ( ( ch->states & 8 ) && !( rand() & 7 ) ) {
                            ch->states &= ~8;
                        }
                        if ( ( ch->states & 0x10 ) && !( rand() & 0xF ) ) {
                            ch->states &= ~0x10;
                        }
                        if ( ( itemDefs[ch->equip[EQUIP_ACCESSORY]].abilities[1] & 0x40 )
                             && ch->hp < ch->maxHp ) {
                            ch->hp++;
                        }
                        if ( ( itemDefs[ch->equip[EQUIP_ACCESSORY]].abilities[2] & 0x80 )
                             && stateWalkSteps >= 4 && ch->mp < ch->maxMp ) {
                            ch->mp++;
                        }
                        if ( ch->states & 0x80 ) {
                            ch->hp -= floorDamage[0];
                            if ( ch->hp <= 0 ) {
                                ch->hp = 1;
                            }
                            if ( !Gfx_IsFading() ) {
                                Gfx_SetFade( 0x60, 0, 0, 0, 0, 0, 1, -16 );
                            }
                        }
                    }
                }
                Fld_ResetSteps();
                if ( stateWalkSteps >= 4 ) {
                    stateWalkSteps = 0;
                }
            }
        }
    }
}

/*
================
Game_AddHpMpBonus

Raises ch's maxHp (ABIL_MAX_HP_25, _50: 0x60 of abilities[2]) and maxMp (ABIL_MAX_MP_25, _50: 0x18)
by the percentage of entry id, at most 9999
================
*/
void Game_AddHpMpBonus( gameChar_t *ch, s32 id )
{
    itemDef_t *e;
    u8 flags;

    e = &itemDefs[id];
    flags = e->abilities[2];
    if ( flags & 0x60 ) {
        ch->maxHp += ch->maxHp * e->mysticUse.byte[0] / 100;
        if ( ch->maxHp > 9999 ) {
            ch->maxHp = 9999;
        }
    }
    if ( flags & 0x18 ) {
        ch->maxMp += ch->maxMp * e->mysticUse.byte[0] / 100;
        if ( ch->maxMp > 9999 ) {
            ch->maxMp = 9999;
        }
    }
}

/*
================
Game_CalcMaxHpMp

Recomputes ch's maxHp (entry id's abilities[2] flags 0x60) and maxMp (flags 0x18) from its level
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
    flags = itemDefs[id].abilities[2];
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

With RUNF_BATTLE set: copies ch's hp..maxMp to hp..maxMp of the party unit that
ch belongs to
================
*/
void Btl_SyncCharUnit( gameChar_t *ch )
{
    btlCtx_t *ctx;
    s32 i;
    s32 id;

    if ( runFlags & RUNF_BATTLE ) {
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

Flag bit 1 (bit 2 when RUNF_BATTLE is clear) of entry id's itemDefs record
================
*/
s32 Game_IsItemUsable( s32 id )
{
    u32 flags;

    flags = Game_GetItemDef( id )->use.half >> 1;
    if ( runFlags & RUNF_BATTLE ) {
        return flags & USABLE_IN_BATTLE;
    }
    return flags & USABLE_ON_FIELD;
}

/*
================
Game_GetItemTarget

The 5-bit field at bit 3 of entry id's itemDefs flags
================
*/
s32 Game_GetItemTarget( s32 id )
{
    return ( Game_GetItemDef( id )->use.half >> 3 ) & 0x1F;
}

/*
================
Game_UseUpItem

Takes one of the current list slot (menuState->itemSlot) when rec's flag bit 0 is set; returns
how many are left
================
*/
s32 Game_UseUpItem( itemDef_t *rec )
{
    gameState.itemCounts[menuState->itemSlot] -= rec->use.half & ITEMF_USED_UP;
    return gameState.itemCounts[menuState->itemSlot];
}

/* ===== Item use: the handlers of the item table ===== */

/* itemUseFns, by item id (itemNames): the berries and cures, the apples, the Bullet Clip, the
   Secret Sign, the Magic Map, the Gella Coin, the Ocarina, the Lucky Card and the equipment that
   casts a spell */

/*
================
Game_UseCureItem

itemUseFns handler, a healing entry used on character target (all three when target < 0): takes the
states its masks clear off (ids 0x48..0x4F, the charms: the bits of abilities[0] and [1] are cleared
instead), then heals hp by stats[0] (0xFFFF: three times the unit's stats[STAT_VITALITY], clearing
UST_DOWN) and mp by stats[1], up to maxHp and maxMp. In battle the party units follow and show it
(not while UST_DOWN, or UST_DISEASE for hp, is set); elsewhere ids 0..2 skip a character with flag
0x40. Then the entry is used up (2 once none are left) and the item list redone; 0 when nothing
changed. oldHp/oldMp: invented names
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
    if ( runFlags & RUNF_BATTLE ) {
        result = 1;
        for ( i = first; i < end; i++ ) {
            unit = &ctx->party->unit[i];
            if ( id >= 0x48 && id < 0x50 ) {
                unit->chr->states &= ~e->abilities[0];
                unit->stateBits[0] &= ~e->abilities[0];
                unit->stateBits[1] &= ~e->abilities[1];
            } else {
                unit->chr->states &= e->use.byte[1];
                unit->stateBits[0] &= e->use.byte[1];
                unit->stateBits[1] &= e->weakElements;
            }
            oldHp = unit->chr->hp;
            if ( e->stats[0] != 0 ) {
                if ( e->stats[0] == 0xFFFF ) {
                    n = unit->stats[STAT_VITALITY] * 3;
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
                Btl_LoadHp( unit );
                ctx->party->unit[i].hitAmount = unit->chr->hp - oldHp;
                Btl_ShowNum( BTLNUM_HEAL, 4, i );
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
                Btl_LoadMp( unit );
                if ( e->stats[0] == 0 ) {
                    ctx->party->unit[i].hitAmount = unit->chr->mp - oldMp;
                    Btl_ShowNum( BTLNUM_HEAL, 4, i );
                }
            }
            Btl_ResetPartyPose( ctx, i );
        }
    } else {
        result = 0;
        for ( i = first; i < end; i++ ) {
            ch = &gameState.chars[i];
            if ( ch->states & ~e->use.byte[1] ) {
                ch->states &= e->use.byte[1];
                result = 1;
            }
            if ( ( id == ITEM_HEAL_BERRY || id == ITEM_POTION_BERRY || id == ITEM_MEGA_BERRY )
                 && ( ch->states & 0x40 ) ) {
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

itemUseFns handler: adds item id's stats to character target (strength .. response, and
STAT_LUCK to condition, which stops at 4), and derives attack .. parry from them; uses up the item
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
    ch->strength += rec->stats[STAT_STRENGTH];
    ch->vitality += rec->stats[STAT_VITALITY];
    ch->sorcery += rec->stats[STAT_SORCERY];
    ch->response += rec->stats[STAT_RESPONSE];
    ch->attack = ch->strength;
    ch->defence = ch->vitality / 2;
    ch->resistance = ch->sorcery / 2;
    ch->parry = ch->response / 10;
    ch->condition += rec->stats[STAT_LUCK];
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

itemUseFns handler: Game_UpdateArmBullets for the menu's choice (skillId[0], or skillSlot[0] when
RUNF_BATTLE is clear); when that succeeds, uses up the entry and returns 2 once none are
left
================
*/
s32 Game_UseBulletClip( s32 id, s32 mode, s32 target )
{
    itemDef_t *rec;
    s32 result;

    rec = Game_GetItemDef( id );
    if ( runFlags & RUNF_BATTLE ) {
        result = Game_UpdateArmBullets( menuState->skillId[0] );
    } else {
        result = Game_UpdateArmBullets( menuState->skillSlot[0] );
    }
    if ( result != 0 && Game_UseUpItem( rec ) == 0 ) {
        result = 2;
    }
    return result;
}

/*
================
Game_UseSecretSign

itemUseFns handler: takes one from the cost of Jack's Fast Draw chosen in the menu
(skillId[1], or skillSlot[1] when RUNF_BATTLE is clear; low four bits) while more than one is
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
    if ( runFlags & RUNF_BATTLE ) {
        slot = menuState->skillId[1];
    } else {
        slot = menuState->skillSlot[1];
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
    Menu_EnterScreen( MSCREEN_MAGIC_MAP, ( worldMode & WORLD_MAP_MASK ) - 1, 0 );
    return 1;
}

/*
================
Game_UseGellaCoin

itemUseFns handler: in battle (RUNF_BATTLE) caps the battle's state value 5 at 3 and
sets its state bit 5 once it gets there; elsewhere starts script 7 or 8 at random; 1
================
*/
s32 Game_UseGellaCoin( void )
{
    btlCtx_t *ctx;
    u8 *bits;

    ctx = btlCtx;
    if ( runFlags & RUNF_BATTLE ) {
        bits = ctx->states.bits;
        if ( ctx->states.values[BST_GELLA_COIN] >= 3 ) {
            ctx->states.values[BST_GELLA_COIN] = 3;
            Btl_SetBit( NULL, bits, BST_GELLA_COIN );
        }
    } else {
        Fld_StartCommonScript( ( rand() & 1 ) + 7 );
    }
    return 1;
}

/*
================
Game_UseOcarina

itemUseFns handler: probes the ground (Fld_ReadTileAhead) at four points in front of the party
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
    Fld_ReadTileAhead( game, 0, 0 );
    left = x - 7;
    ground[0] = groundAhead[0];
    leader->body.x = left;
    Fld_ReadTileAhead( game, 0, 0 );
    ground[1] = groundAhead[0];
    leader->body.z = z - 24;
    leader->body.x = right;
    Fld_ReadTileAhead( game, 0, 0 );
    ground[2] = groundAhead[0];
    leader->body.x = left;
    Fld_ReadTileAhead( game, 0, 0 );
    ground[3] = groundAhead[0];
    leader->body.x = x;
    leader->body.z = z;
    if ( ground[0] == 0x1000 || ground[0] == 0x3000 || ground[0] == 0x4000
         || ground[1] == 0x1000 || ground[1] == 0x3000 || ground[1] == 0x4000
         || ground[2] == 0x1000 || ground[2] == 0x3000 || ground[2] == 0x4000
         || ground[3] == 0x1000 || ground[3] == 0x3000 || ground[3] == 0x4000
         || Fld_LeaderHitsActor( 0, -16 ) ) {
        Game_ClearFlag( 0x1ED );
    } else {
        Game_SetFlag( 0x1ED );
    }
    n = Fld_FindVehicle( 2 );
    if ( n != 0 ) {
        if ( Fld_GetActor( n - 1 )->body.flags & BODYF_IN_VIEW ) {
            Game_SetFlag( 0x1EE );
        } else {
            Game_ClearFlag( 0x1EE );
        }
    }
    Fld_StartMapScript( 1 );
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

itemUseFns handler: when the battle's current party unit is Cecilia using FORCE_MYSTIC, its command
becomes CMD_SKILL with the item's spell (Btl_StartCmd) and message 0x26 shows it, else message
0x25; uses up the entry; how many are left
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
    if ( unit->force == FORCE_MYSTIC && unit->slot == CHAR_CECILIA ) {
        unit->cmd->kind = CMD_SKILL;
        unit->cmd->action = rec->spell;
        Btl_StartCmd( ctx, unit, CMD_SKILL );
        // RULE-EXCEPTION: R25, seven arguments here and six below, in one function (btl_unit.h)
        Btl_ShowMessage( 0x26, 0, ctx->slot, unit->cmd->action, 0, 0, 0 );
    } else {
        Btl_ShowMessage( 0x25, 0, 0, 0, 0, 0 );
    }
    return Game_UseUpItem( rec );
}

/*
================
func_80047C88

Shaped as an item handler, but in no table (nothing in the binary refers to it): when the battle's
current party unit is Cecilia using FORCE_MYSTIC, clears its state bit 0 (UST_POISON) and runs
Btl_RefreshUnits( 1 ). Looks item id up first (Game_GetItemDef) and drops it
================
*/
s32 func_80047C88( s32 id )
{
    btlCtx_t *ctx;
    btlUnit_t *unit;

    Game_GetItemDef( id );
    ctx = btlCtx;
    unit = &ctx->party->unit[ctx->slot];
    if ( unit->force == 1 && unit->slot == 2 ) {
        Btl_ClearBit( unit, unit->stateBits, UST_POISON );
        Btl_RefreshUnits( 1 );
    }
    // R36: no return; it falls off the end with $v0 live, as retail (a K&R implicit int)
}

/*
================
Game_UseSheriffWhop

itemUseFns handler: starts Btl_ShowMessage effect 0x25 and uses up the entry; how many are left
================
*/
s32 Game_UseSheriffWhop( s32 id, s32 mode, s32 target )
{
    itemDef_t *rec;

    rec = Game_GetItemDef( id );
    Btl_ShowMessage( 0x25, 0, 0, 0, 0, 0 );
    return Game_UseUpItem( rec );
}

/*
================
Game_UseItem

Uses the entry of the current list slot (menuState->itemSlot): runs its itemUseFns handler in
mode 4, on the character in party slot menuState->target unless the entry's flags have bit 3
(target -1); 0 when the slot is empty, -1 when the entry has no handler
================
*/
s32 Game_UseItem( void )
{
    s32 id;
    s32 target;

    if ( gameState.itemCounts[menuState->itemSlot] == 0 ) {
        return 0;
    }
    id = menuState->itemId;
    if ( Game_GetItemTarget( id ) & TARGET_PARTY ) {
        target = -1;
    } else {
        target = gameState.party.ids[menuState->target];
    }
    if ( itemUseFns[id] == NULL ) {
        return -1;
    }
    return itemUseFns[id]( id, 4, target );
}

INCLUDE_ASM("asm/main/nonmatchings/fld_script", Btl_UseItem);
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
    savedSlot = menuState->itemSlot;
    menuState->itemSlot = unit->cmd->entry;
    savedChar = menuState->skillId[0];
    menuState->skillId[0] = unit->cmd->arg;
    if ( group == -3 ) {
        result = itemUseFns[id]( id, -3, 0 );
    } else if ( group == 4 ) {
        result = itemUseFns[id]( id, 4, slot );
    } else {
        result = itemUseFns[id]( id, group, slot );
    }
    menuState->itemSlot = savedSlot;
    menuState->skillId[0] = savedChar;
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

Bit 0 (bit 1 when RUNF_BATTLE is clear) of the spellDefs entry of id
================
*/
s32 Game_IsSpellUsable( s32 id )
{
    u32 flags;

    flags = Game_GetSpellDef( id )->usable;
    if ( !( runFlags & RUNF_BATTLE ) ) {
        return flags & USABLE_ON_FIELD;
    }
    return flags & USABLE_IN_BATTLE;
}

/*
================
Game_GetSpellTarget

The 5-bit field at bit 2 of the spellDefs entry of id
================
*/
s32 Game_GetSpellTarget( s32 id )
{
    return Game_GetSpellDef( id )->targets;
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
    if ( !( gameState.chars[CHAR_CECILIA].states & 0x30 ) ) {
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

Adds n to unit->hp, at most up to unit->maxHp and at most 9999; returns what was added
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

INCLUDE_ASM("asm/main/nonmatchings/fld_script", Spell_Heal);
#ifdef NON_MATCHING
/*
================
Spell_Heal

spellFns handler, a healing entry: takes the states the entry's masks clear off unit (in battle) or
off the characters from slot (all three when slot < 0). In battle the unit heals by timer times the
acting unit's stats[STAT_SORCERY] (ids 0x24, 0x25, 0x57: fully; not while its state bit UST_DOWN or
UST_DISEASE is set; 0x27, 0x58 do not heal) and its slot is updated; 1. Elsewhere each character
heals hp by timer times Cecilia's STAT_SORCERY (0x25, 0x57: fully; 5, 0x25, 0x26, 0x57 skip a
character with flag 0x40), then the entry is paid (Game_PaySpell); 0 when nothing changed, 2 once
the entry runs out

NON_MATCHING: registers only (call set, CFG and frame match). Retail keeps the heal amount
and the result in one register, as one variable (an R30 case, as in menu_shop); with that, slot and
its clamped copy first sit in s6 and s3 where GCC gives s3 and s6, and the loop's temporaries
shift by one register. Tried: the declaration order, the amount as a ternary or inverted if.
e = ... before first = slot gives retail's prologue (slot s6, first s3: slot stays CSE's canonical
copy), but i loses its a3 preference (26 words)
Sweep 2 (2026-12-02): every scalar local declared at each other width (s32, u32, s16, u16, s8, u8;
Btl_CanAffordSkill closed with a u8 flag): none closer than the base
Lane 101 (2026-12-17): result = 1 after the clamp instead of before it leaves US at 23 words and
brings EU (cdk) from 33 to 25; US and EU now show the same residue (make why: source spelling):
the slot/first prologue swap and the loop shift (retail: ch a2, ch->hp a1; ours: ch a1). Tried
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
    if ( runFlags & RUNF_BATTLE ) {
        if ( unit->chr != NULL ) {
            unit->chr->states &= e->mask;
        }
        unit->stateBits[0] &= e->mask;
        unit->stateBits[1] &= e->keepStates;
        ctx = btlCtx;
        actor = &ctx->groups.group[ctx->group].unit[ctx->slot];
        if ( id == SPELL_HI_REVIVE || id == SPELL_HI_HEAL || id == SPELL_HI_REMEDY ) {
            result = unit->maxHp - unit->hp;
        } else {
            result = e->timer * actor->stats[STAT_SORCERY];
        }
        if ( Btl_TestBit( unit->stateBits, UST_DOWN ) ) {
            result = 0;
        }
        if ( Btl_TestBit( unit->stateBits, UST_DISEASE ) ) {
            result = 0;
        }
        if ( id != 0x27 && id != 0x58 ) {
            unit->hitAmount = Btl_AddHp( unit, result );
            Btl_ShowNum( BTLNUM_HEAL, group, slot );
            Btl_SaveHp( unit );
        }
        if ( unit->chr != NULL ) {
            Btl_ResetPartyPose( ctx, unit->slot );
        } else {
            Btl_SetStateTint( ctx, unit );
        }
        result = 1;
    } else {
        Game_CalcStats( &gameState.chars[CHAR_CECILIA], -1, -1 );
        for ( i = first; i < end; i++ ) {
            ch = &gameState.chars[i];
            if ( ch->states & ~e->mask ) {
                ch->states &= e->mask;
                result = 1;
            }
            if ( ( id == SPELL_HEAL || id == SPELL_HI_HEAL || id == SPELL_REMEDY
                   || id == SPELL_HI_REMEDY )
                 && ( ch->states & 0x40 ) ) {
                continue;
            }
            if ( e->power != 0 && ch->hp < ch->maxHp ) {
                if ( id == SPELL_HI_HEAL || id == SPELL_HI_REMEDY ) {
                    result = ch->maxHp - ch->hp;
                } else {
                    result = e->timer * statTotals[0][2];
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

spellFns handler: Fld_StartCurse on the game state, then pays the spellDefs entry of id
(Game_PaySpell); 1
================
*/
s32 Spell_Curse( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    Fld_StartCurse( &gameState, 1 );
    Game_PaySpell( e );
    return 1;
}

/*
================
Spell_Escape

spellFns handler: Fld_StartEscape on the game state, then pays the spellDefs entry of id
(Game_PaySpell); 1
================
*/
s32 Spell_Escape( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    Fld_StartEscape( &gameState );
    Game_PaySpell( e );
    return 1;
}

/*
================
Spell_Invisible

spellFns handler: Fld_StartInvisible on the game state, then pays the spellDefs entry of id
(Game_PaySpell); 1
================
*/
s32 Spell_Invisible( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    Fld_StartInvisible( &gameState );
    Game_PaySpell( e );
    return 1;
}

/*
================
Spell_Shield

spellFns handler: sets state bit 12 of unit and raises its value by the spellDefs entry of
id, to 1000 at most; Btl_ShowMessage effect 0x2C shows the rise; 1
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
    Btl_ShowMessage( 0x2C, arg2, arg3, unit->stateValues[UST_SHIELD] - old, 0, 0 );
    return 1;
}

/*
================
Spell_Protect

spellFns handler: sets state bit 16 of unit and raises its value by the spellDefs entry of
id, to 1000 at most; Btl_ShowMessage effect 0x2B shows the rise; 1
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
    Btl_ShowMessage( 0x2B, arg2, arg3, unit->stateValues[UST_PROTECT] - old, 0, 0 );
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
    unit->stateTimers[UST_SUCTION] = e->timer;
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

spellFns handler: clears UST_DOWN of the unit and heals it by three times its
stats[STAT_VITALITY], up to maxHp; shows the amount healed (Btl_ShowNum BTLNUM_HEAL at group,
slot); 1
================
*/
s32 Spell_Revive( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t *ctx;
    s32 old;

    ctx = btlCtx;
    Btl_ClearBit( unit, unit->stateBits, UST_DOWN );
    old = unit->hp;
    unit->hp += unit->stats[STAT_VITALITY] * 3;
    if ( unit->hp > unit->maxHp ) {
        unit->hp = unit->maxHp;
    }
    unit->hitAmount = unit->hp - old;
    Btl_ShowNum( BTLNUM_HEAL, group, slot );
    Btl_SaveHp( unit );
    if ( unit->chr != NULL ) {
        Btl_ResetPartyPose( ctx, unit->slot );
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
record): the one of the elements of the unit's accessory (itemDefs use.byte[1]) when the
current unit has a definition and that bit is still clear, else a random clear one;
Btl_ShowMessage effect 0x36 shows it; 1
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
            n = itemDefs[i].use.byte[1];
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
    Btl_ShowMessage( 0x36, arg2, arg3, n + 1, 0, 0 );
    return 1;
}

/*
================
Spell_DarkBlow

spellFns handler: clears state bit 21 of unit, sets bit 20, and starts Btl_ShowMessage effect
0x2E; 1
================
*/
s32 Spell_DarkBlow( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    Btl_ClearBit( unit, unit->stateBits, UST_LIGHT_BLOW );
    Btl_SetBit( unit, unit->stateBits, UST_DARK_BLOW );
    Btl_ShowMessage( 0x2E, arg2, arg3, 0, 0, 0 );
    return 1;
}

/*
================
Spell_LightBlow

spellFns handler: clears state bit 20 of unit, sets bit 21, and starts Btl_ShowMessage effect
0x2D; 1
================
*/
s32 Spell_LightBlow( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    Btl_ClearBit( unit, unit->stateBits, UST_DARK_BLOW );
    Btl_SetBit( unit, unit->stateBits, UST_LIGHT_BLOW );
    Btl_ShowMessage( 0x2D, arg2, arg3, 0, 0, 0 );
    return 1;
}

/*
================
Spell_Rage

spellFns handler: sets state bit 22 of unit and raises its value by the spellDefs entry of
id, to 10000 at most; Btl_ShowMessage effect 0x2F shows the rise; 1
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
    Btl_ShowMessage( 0x2F, arg2, arg3, unit->stateValues[UST_RAGE] - old, 0, 0 );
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
    unit->stateTimers[UST_REFLECT] = e->timer;
    return 1;
}

/*
================
Spell_AirScreen

spellFns handler: sets state bit 24 of unit and raises its value by the spellDefs entry of
id, to 100 at most; Btl_ShowMessage effect 0x31 shows the rise; 1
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
    Btl_ShowMessage( 0x31, arg2, arg3, unit->stateValues[UST_AIR_SCREEN] - old, 0, 0 );
    return 1;
}

/*
================
Spell_Quick

spellFns handler: sets state bit 14 of unit and raises its value by the spellDefs entry of
id, to 1000 at most; Btl_ShowMessage effect 0x30 shows the rise; 1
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
    Btl_ShowMessage( 0x30, arg2, arg3, unit->stateValues[UST_QUICK] - old, 0, 0 );
    return 1;
}

/*
================
Spell_ArmDown

spellFns handler: by the chance in the spellDefs entry of id, sets state bit 12 of unit and
lowers its value by the entry's amount, to -100 at least; Btl_ShowMessage effect 0x33 shows the
drop; 1
================
*/
s32 Spell_ArmDown( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    if ( Btl_Chance( 100, e->chance ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_SHIELD );
        old = unit->stateValues[UST_SHIELD];
        unit->stateValues[UST_SHIELD] -= e->power;
        if ( unit->stateValues[UST_SHIELD] < -100 ) {
            unit->stateValues[UST_SHIELD] = -100;
        }
        Btl_ShowMessage( 0x33, arg2, arg3, old - unit->stateValues[UST_SHIELD], 0, 0 );
    }
    return 1;
}

/*
================
Spell_SlowDown

spellFns handler: by the chance in the spellDefs entry of id, sets state bit 14 of unit and
lowers its value by the entry's amount, to -100 at least; Btl_ShowMessage effect 0x32 shows the
drop; 1
================
*/
s32 Spell_SlowDown( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    if ( Btl_Chance( 100, e->chance ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_QUICK );
        old = unit->stateValues[UST_QUICK];
        unit->stateValues[UST_QUICK] -= e->power;
        if ( unit->stateValues[UST_QUICK] < -100 ) {
            unit->stateValues[UST_QUICK] = -100;
        }
        Btl_ShowMessage( 0x32, arg2, arg3, old - unit->stateValues[UST_QUICK], 0, 0 );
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
    if ( !( unit->def->flags & MONF_BOSS ) && !Btl_ResistsState( unit, UST_SLEEP )
         && Btl_Chance( 100, e->chance ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_SLEEP );
        unit->stateTimers[UST_SLEEP] = e->timer;
        Btl_ClearCmds( 0, group, slot );
        Btl_CancelForce( 0, group, slot );
        Btl_ClearBit( unit, unit->stateBits, UST_PROTECTOR );
        Btl_PlayAnim( ctx, unit->objId, -1, 1 );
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
model record (Btl_EndHide); and the battle's state bit 1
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
        Btl_EndHide( unit, &btlObjs[unit->objId] );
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
(Btl_ClearBoosts) and starts Btl_ShowMessage effect 0x35; 1
================
*/
s32 Spell_Dispell( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    if ( Btl_Chance( 100, spellDefs[id].chance ) ) {
        Btl_ClearBoosts( unit );
        Btl_ShowMessage( 0x35, group, slot, 0, 0, 0 );
        Btl_SetStateTint( ctx, unit );
    }
    return 1;
}

/*
================
Spell_Prison

spellFns handler: unless the unit's stats have flag 0x8000 or its abilities bit 25 is set, sets
its state bit 25 by the chance in the spellDefs entry of id, with the entry's counter; 1
================
*/
s32 Spell_Prison( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    if ( !( unit->def->flags & MONF_BOSS ) && !Btl_TestBit( unit->abilities, ABIL_NO_PRISON )
         && Btl_Chance( 100, e->chance ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_PRISON );
        unit->stateTimers[UST_PRISON] = e->timer;
    }
    return 1;
}

/*
================
Spell_Flash

spellFns handler: unless Btl_ResistsState refuses mode 7, sets state bit 7 of unit by the
chance in the spellDefs entry of id, then Btl_ResetPartyPose for its slot when it has a definition
and Btl_ShowMessage effect 0x45; 1
================
*/
s32 Spell_Flash( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    btlCtx_t *ctx;
    spellDef_t *e;

    ctx = btlCtx;
    e = &spellDefs[id];
    if ( !Btl_ResistsState( unit, UST_FLASH ) && Btl_Chance( 100, e->chance ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_FLASH );
        if ( unit->chr != NULL ) {
            Btl_ResetPartyPose( ctx, unit->slot );
        }
        Btl_ShowMessage( 0x45, arg2, arg3, 0, 0, 0 );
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
    if ( !( unit->def->flags & MONF_BOSS ) && !Btl_ResistsState( unit, UST_CONFUSION )
         && Btl_Chance( 100, e->chance ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_CONFUSION );
        unit->stateTimers[UST_CONFUSION] = e->timer;
        if ( Btl_TestBit( unit->stateBits, UST_NULLIFY )
             || Btl_TestBit( unit->stateBits, UST_SLEEP ) ) {
            Btl_ClearCmds( 0, unit->group, unit->slot );
        } else {
            Btl_SetRandomAttack( ctx, unit->cmds );
        }
        unit->defends = 0;
        Btl_CancelForce( 0, group, slot );
    }
    return 1;
}

/*
================
Spell_Silence

spellFns handler: unless the unit's stats have flag 0x8000 or Btl_ResistsState refuses mode 2,
sets its state bit 2 by the chance in the spellDefs entry of id and starts Btl_ShowMessage
effect 0x34; 1
================
*/
s32 Spell_Silence( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;

    e = &spellDefs[id];
    if ( !( unit->def->flags & MONF_BOSS ) && !Btl_ResistsState( unit, UST_SILENCE )
         && Btl_Chance( 100, e->chance ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_SILENCE );
        Btl_ShowMessage( 0x34, arg2, arg3, 0, 0, 0 );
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
Btl_ShowMessage effect 0x39; 1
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
        unit->stateTimers[UST_HYPER] = e->timer;
        Btl_ShowMessage( 0x39, arg2, arg3, 0, 0, 0 );
    }
    return 1;
}

/*
================
Spell_CounterUp

spellFns handler: sets state bit 28 of unit and raises its value by the spellDefs entry of
id, to 100 at most; Btl_ShowMessage effect 0x3A shows the rise; 1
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
    Btl_ShowMessage( 0x3A, arg2, arg3, unit->stateValues[UST_COUNTER_UP] - old, 0, 0 );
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
    ctx->states.timers[BST_ANTI_MAGIC] = e->timer;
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
    unit->stateTimers[UST_SOUL_GUARD] = e->timer;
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
    unit->stateTimers[UST_LOCK_STATE] = e->timer;
    return 1;
}

/*
================
Spell_DummyDoll

Sets UST_DUMMY_DOLL of unit, with unit->maxHp as its value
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
Btl_ShowMessage effect 0x3E; 1
================
*/
s32 Spell_Eraser( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    if ( !( unit->def->flags & MONF_BOSS ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_ERASER );
        Btl_ShowMessage( 0x3E, arg2, arg3, 0, 0, 0 );
    }
    return 1;
}

/*
================
Spell_LifeDrain

spellFns handler: gives unit a share of what the acting unit lacks of its maxHp (half of it
over group's unit count, plus 1, at most unit->hp), kept in both units' hitAmount; 1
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
    if ( actor->hp + actor->hitAmount + share > actor->maxHp ) {
        share = lack - actor->hitAmount;
    }
    unit->hitAmount = share;
    actor->hitAmount += share;
    return 1;
}

/*
================
Spell_Banish

spellFns handler: unless the unit is a MONF_BOSS, has ABIL_NO_BANISH or its state
bit 32 is set, sets state bit 32 by the chance in the spellDefs entry of id and quarters its
mp and hp (hp at least 1); 1
================
*/
s32 Spell_Banish( btlUnit_t *unit, s32 id )
{
    spellDef_t *e;

    e = &spellDefs[id];
    if ( !( unit->def->flags & MONF_BOSS ) && !Btl_TestBit( unit->abilities, ABIL_NO_BANISH )
         && !Btl_TestBit( unit->stateBits, UST_BANISH ) && Btl_Chance( 100, e->chance ) ) {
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

spellFns handler: takes from unit's mp a random share (10..30 over group's unit count,
plus 1, at most unit->mp) for the acting unit, up to what it lacks of its maxMp; 1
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
    if ( actor->mp + actor->hitAmount + share > actor->maxMp ) {
        share = actor->maxMp - actor->mp - actor->hitAmount;
    }
    unit->hitAmount = share;
    Btl_ShowNum( BTLNUM_DAMAGE, unit->group, unit->slot );
    unit->mp -= unit->hitAmount;
    Btl_SaveMp( unit );
    unit->hitAmount = 0;
    actor->hitAmount += share;
    return 1;
}

/*
================
Spell_Attack

D_800C83xx handler: the unit's hitAmount from Btl_GetSpellAmount with flag 1; 1
================
*/
s32 Spell_Attack( btlUnit_t *unit )
{
    unit->hitAmount = Btl_GetSpellAmount( btlCtx, unit, 1 );
    return 1;
}

/*
================
Spell_TryState

Sets state bit mode of unit by the chance in the spellDefs entry of id (unless Btl_ResistsState
refuses it), with the follow-up of modes 3, 4 and 8; mode 9 fails while unit has state bit 30
or its abilities bit 11. Returns whether the bit is set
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
                               || Btl_TestBit( unit->abilities, 11 ) ) ) {
        return 0;
    }
    if ( Btl_Chance( 100, e->chance ) && !Btl_ResistsState( unit, mode ) ) {
        bits = unit->stateBits;
        Btl_SetBit( unit, bits, mode );
        switch ( mode ) {
        case UST_NULLIFY:
            unit->stateTimers[UST_NULLIFY] = -6;
            Btl_ClearCmds( 0, unit->group, unit->slot );
            Btl_CancelForce( 0, unit->group, unit->slot );
            Btl_ClearBit( unit, bits, 0x2B );
            break;
        case UST_CONFUSION:
            unit->stateTimers[UST_CONFUSION] = -4;
            if ( Btl_TestBit( bits, UST_NULLIFY ) || Btl_TestBit( bits, UST_SLEEP ) ) {
                Btl_ClearCmds( 0, unit->group, unit->slot );
            } else {
                Btl_SetRandomAttack( ctx, unit->cmds );
            }
            unit->defends = 0;
            Btl_CancelForce( 0, unit->group, unit->slot );
            break;
        case UST_SLEEP:
            unit->stateTimers[UST_SLEEP] = -3;
            Btl_ClearCmds( 0, unit->group, unit->slot );
            Btl_CancelForce( 0, unit->group, unit->slot );
            Btl_ClearBit( unit, bits, 0x2B );
            Btl_PlayAnim( ctx, unit->objId, -1, 1 );
            break;
        }
    }
    return Btl_TestBit( unit->stateBits, mode );
}

/*
================
Spell_Poison

spellFns handler: Spell_TryState with mode 0, then Btl_ResetPartyPose for the unit's slot when it
has a definition; 1
================
*/
s32 Spell_Poison( btlUnit_t *unit, s32 id )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    Spell_TryState( unit, id, UST_POISON );
    if ( unit->chr != NULL ) {
        Btl_ResetPartyPose( ctx, unit->slot );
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

spellFns handler: Spell_TryState with mode 1, then Btl_ResetPartyPose for the unit's slot when it
has a definition; 1
================
*/
s32 Spell_Disease( btlUnit_t *unit, s32 id )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    Spell_TryState( unit, id, UST_DISEASE );
    if ( unit->chr != NULL ) {
        Btl_ResetPartyPose( ctx, unit->slot );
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
lowers its value by the entry's amount, to -100 at least; Btl_ShowMessage effect 0x32 shows the
drop; 1
================
*/
s32 Spell_Heavy( btlUnit_t *unit, s32 id, s32 arg2, s32 arg3 )
{
    spellDef_t *e;
    s32 old;

    e = &spellDefs[id];
    if ( Btl_Chance( 100, e->chance ) ) {
        Btl_SetBit( unit, unit->stateBits, UST_QUICK );
        old = unit->stateValues[UST_QUICK];
        unit->stateValues[UST_QUICK] -= e->power;
        if ( unit->stateValues[UST_QUICK] < -100 ) {
            unit->stateValues[UST_QUICK] = -100;
        }
        Btl_ShowMessage( 0x32, arg2, arg3, old - unit->stateValues[UST_QUICK], 0, 0 );
    }
    return 1;
}

/*
================
Spell_DownState

Shaped as the spellFns handlers of a single state, for UST_DOWN, but in no table (nothing in the
binary refers to it): when Spell_TryState sets the state, Btl_SpellHitTargets shows it and
hitAmount takes all of the unit's hp, else -1 (invented name, R7)
================
*/
void Spell_DownState( btlUnit_t *unit, s32 id, s32 group, s32 slot )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    if ( Spell_TryState( unit, id, UST_DOWN ) ) {
        Btl_SpellHitTargets( ctx, group, slot );
        unit->hitAmount = unit->hp;
    } else {
        unit->hitAmount = -1;
    }
}

/*
================
Game_CastSpell

Uses entry menuState->skillId[2] from the menu with its spellFns handler (no unit, mode 4) on
the character in party slot menuState->target unless the entry's flags have bit 3 (target
-1); 0 when Game_CanCastSpell refuses it, -1 when the entry has no handler
================
*/
s32 Game_CastSpell( void )
{
    s32 id;
    s32 target;

    id = menuState->skillId[2];
    if ( !Game_CanCastSpell( id ) ) {
        return 0;
    }
    if ( Game_GetSpellTarget( id ) & TARGET_PARTY ) {
        target = -1;
    } else {
        target = gameState.party.ids[menuState->target];
    }
    if ( spellFns[id] == NULL ) {
        return -1;
    }
    return spellFns[id]( NULL, id, 4, target );
}

/*
================
Btl_IsMagicBlocked

1 while the battle's state bit 2 is set, except for unit 2 with force at 1 in group 4: any unit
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
        } else if ( unit->force != 1 || unit->slot != 2 ) {
            result = 1;
        }
    }
    return result;
}

/*
================
Btl_CastSpell

Runs the acting unit's entry command (its cmd) through the spellFns handlers: ids 6, 7 and 0x29
once, on the acting unit; the others on the target (group targetGroup, slot targetSlot), or on every
unit of the target groups when the slot is negative (every group in ctx->groups.ids when the group
is too). A target must be alive (hp) unless the id is 4, 0x24 or 0x47; a target with flag 0x40 only
shows the effect when Btl_AbsorbsSpell lets it through, which otherwise gives Spell_AbsorbMp instead
of the handler. Ids 0x33 and 0x3C then show what the acting unit gained. Nothing while
Btl_IsMagicBlocked holds the battle (1); else the last handler's result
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
        actor->hitAmount = 0;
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
                            if ( Btl_AbsorbsSpell( ctx, group, slot, id ) ) {
                                result = Spell_AbsorbMp( unit, id, group, slot );
                            } else {
                                result = spellFns[id]( unit, id, group, slot );
                            }
                        } else if ( Btl_AbsorbsSpell( ctx, group, slot, id ) ) {
                            Btl_ClearObjLight( Btl_GetUnitObj( unit ) );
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
                    if ( Btl_AbsorbsSpell( ctx, group, slot, id ) ) {
                        result = Spell_AbsorbMp( unit, id, group, slot );
                    } else {
                        result = spellFns[id]( unit, id, group, slot );
                    }
                } else if ( Btl_AbsorbsSpell( ctx, group, slot, id ) ) {
                    Btl_ClearObjLight( Btl_GetUnitObj( unit ) );
                }
            }
        }
        if ( id == 0x33 ) {
            Btl_ShowNum( BTLNUM_HEAL, actor->group, actor->slot );
            actor->hp += actor->hitAmount;
            actor->hitAmount = 0;
            Btl_SaveHp( actor );
            if ( actor->chr != NULL ) {
                Btl_ResetPartyPose( ctx, actor->slot );
            }
        }
        if ( id == 0x3C ) {
            Btl_ShowNum( BTLNUM_HEAL, actor->group, actor->slot );
            actor->mp += actor->hitAmount;
            actor->hitAmount = 0;
            Btl_SaveMp( actor );
        }
    }
    Btl_RefreshUnits( 1 );
    // BUG: result is unset when no handler ran; every caller drops it
    return result;
}

/*
================
Spell_AbsorbMp

spellFns handler: raises unit's mp by the spellDefs entry of id, to its maxMp at most;
Btl_ShowNum BTLNUM_HEAL shows the rise (hitAmount for the call), then Btl_SaveMp and
Btl_ClearObjLight on its btlObjs record; 1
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
    unit->hitAmount = unit->mp - old;
    Btl_ShowNum( BTLNUM_HEAL, arg2, arg3 );
    unit->hitAmount = 0;
    Btl_SaveMp( unit );
    Btl_ClearObjLight( Btl_GetUnitObj( unit ) );
    return 1;
}

/* ===== Field: the tools ===== */

/* The player's tool action (fldPlayer_t.act, kind = toolNames id: Bombs .. Wand) */

/*
================
Fld_ResetTools

Clears the counters of the tools' actions and effects (tearDropCount .. wandTime)
================
*/
void Fld_ResetTools( void )
{
    skatesIndex = 0;
    hanpanIndex = 0;
    grappleIndex = 0;
    radarRunning = 0;
    gloveTime = 0;
    lighterTime = 0;
    vaseTime = 0;
    wandTime = 0;
    tearDropCount = 0;
}

/*
================
Fld_StartToolScript

When the actor rec touches has ACTF_TOOL_SCRIPT: holds it and calls Fld_StartActorScript with its
kind and 0x1E7; 1 when it did
================
*/
s32 Fld_StartToolScript( fldPlace_t *rec )
{
    fldActor_t *actor;
    s32 result;

    result = 0;
    if ( rec->touched != 0 ) {
        actor = Fld_GetActor( rec->touched - 1 );
        if ( actor->flags & ACTF_TOOL_SCRIPT ) {
            result = 1;
            actor->held = 1;
            Fld_StartActorScript( actor->def->kind, 0x1E7, actor );
        }
    }
    return result;
}

/*
================
Fld_StartTool

Starts the player's action act with kind when nothing else holds the player: no menu
(worldMode, mapChange), kind not 0xFF, the player idle (no action, Fld_IsPlayerBusy, dash,
lift, the leader's flag 0x80, attr 0x8E000) and, for the Hanpan, no fldEffects record of kind
0x10; otherwise clears toolRequest
================
*/
void Fld_StartTool( gameState_t *game, s32 kind )
{
    fldPlayer_t *player;

    player = game->player;
    if ( worldMode == 0 && mapChange == 0 && kind != 0xFF && player->act.state == 0
         && !Fld_IsPlayerBusy() && player->dash.state == 0 && player->lift.actor == 0
         && !( game->leader->body.flags & BODYF_FALLING ) && !( player->attr & 0x8E000 )
         && ( player->act.kind != TOOL_HANPAN || !Fld_CountEffects( FLDFX_HANPAN ) ) ) {
        player->act.state = 1;
        player->act.kind = kind;
        return;
    }
    toolRequest = 0;
}

/*
================
Fld_ActorDefFlagOff

Whether def's flag showFlag is clear, or def has none (invented name, R7). Retail materialises the
result (1 on the branch, the call's == 0 after it) before Fld_RunTool tests it, as an inlined
return value is; an || in the test itself branches instead
================
*/
static inline s32 Fld_ActorDefFlagOff( actorDef_t *def )
{
    if ( def->showFlag < 0 ) {
        return 1;
    }
    return !Game_TestFlag( def->showFlag );
}

/*
================
Fld_RunTool

One step of Fld_RunPlayer's chain: runs the player's action act (Fld_StartTool starts it)
by its kind, with its sound (kind + 10). State 1 starts the action; -1 and -2 run it; on 1 or 3
afterwards it ends, starting the script of the actor the leader touches when the kind asks for
it (Fld_StartToolScript), and 1 then goes on to 2, which waits for the player's animation to end
(the Guitar then calls a random encounter, or starts map script 2 where Fld_GetEncounterKind says
so). The Skates also hold the player and the party (flags | 0x30000000). toolRequest is cleared once
the action is over
================
*/
s32 Fld_RunTool( gameState_t *game, s32 v, s32 *p )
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
    scriptBlock.vars[13].n = act->kind;
    switch ( act->kind ) {
    case TOOL_BOMBS:
        Fld_SpawnEffect( FLDFX_BOMBS, 0x25A, 2, leader->body.x, leader->body.z, leader->body.y,
                         pl->knock.state != 0 ? -1 : leader->body.dir, leader->body.layer, -1 );
        act->state = 0;
        break;
    case TOOL_RADAR:
        if ( act->state == 1 ) {
            Snd_Play( act->kind + 10 );
            x = game->leader->body.x;
            z = game->leader->body.z;
            for ( i = 0; i < 20; i++ ) {
                Fld_SpawnEffect( FLDFX_RADAR, 0x25A, 0x2E, x + radarOffsetX[i], z + radarOffsetZ[i],
                                 leader->body.y, -1, leader->body.layer, -1 );
            }
            act->state = -1;
        } else if ( radarRunning == 0 ) {
            actor = Fld_GetActor( 0 );
            for ( i = 0; i < actorCount; i++, actor++ ) {
                if ( ( actor->body.flags & BODYF_SHOWN ) && actor->def->item != -1
                     && actor->body.x >= scrollBounds[0] && actor->body.x < scrollBounds[2]
                     && actor->body.z >= scrollBounds[1] && actor->body.z < scrollBounds[3]
                     && Fld_ActorDefFlagOff( actor->def ) ) {
                    if ( actor->body.flags & BODYF_IN_VIEW ) {
                        // BUG: z is not set on this path (retail passes whatever $s2 holds)
                        n = Fld_SpawnEffect( FLDFX_RADAR_MARK, 0x25A, 0x23,
                                             actor->body.z + actor->body.centreZ, z, actor->body.y,
                                             -1, actor->body.layer, i );
                        if ( n >= 0 ) {
                            Fld_GetEffect( n )->anim.loops = 3;
                        }
                    }
                    Snd_Play( 0x28 );
                }
            }
            act->state = 0;
        }
        break;
    case TOOL_SKATES:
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
                    skatesIndex = i;
                    if ( pl->invisible == 2 ) {
                        break;
                    }
                    n = Fld_SpawnEffect( FLDFX_SKATES, 0x6A, 8, x, z, leader->body.y,
                                         leader->body.dir, leader->body.layer, -1 );
                    if ( n < 0 ) {
                        break;
                    }
                    anim = &Fld_GetEffect( n )->anim;
                    anim->r = anim->g = anim->b = 0x40 - i * 8;
                    anim->loops = 0;
                }
                act->state = -2;
            }
            break;
        }
        break;
    case TOOL_P_GLOVE:
        if ( act->state == 1 ) {
            act->state = -1;
            gloveTime = 0;
            gloveTouched = leader->touched;
        } else if ( act->state == -1 ) {
            if ( ++gloveTime == 16 ) {
                Snd_PlayPanned( act->kind + 10, leaderScreenX );
                x = game->leader->body.x + rsin( (s16)( game->player->dir / 3 ) << 9 ) / 512;
                z = game->leader->body.z - rcos( (s16)( game->player->dir / 3 ) << 9 ) / 512;
                if ( leader->touched != 0 ) {
                    actor = Fld_GetActor( leader->touched - 1 );
                    Fld_SpawnEffect( FLDFX_ANIM, 0x25A, 0x24, x, z, leader->body.y - 0x200, -1,
                                     leader->body.layer, -1 );
                    if ( actor->body.flags & BODYF_PASSES_LEADER ) {
                        touched = 0;
                    } else {
                        touched = 1;
                    }
                } else {
                    viewMotion.shakeY.half.step = 0x1F;
                    viewMotion.shakeY.half.start = 0;
                    for ( i = 0; i < 8; i++ ) {
                        Fld_SpawnEffect( FLDFX_PGLOVE, 0x25A, 0x2B, x, z, leader->body.y, -1,
                                         leader->body.layer, -1 );
                    }
                    touched = 0;
                }
                act->state = 1;
            }
        }
        break;
    case TOOL_HANPAN:
        if ( act->state == 1 ) {
            Snd_PlayPanned( act->kind + 10, leaderScreenX );
            x = game->leader->body.x
                + rsin( (s16)( game->player->dir / 3 ) << 9 ) * 12 / 4096;
            z = game->leader->body.z
                - rcos( (s16)( game->player->dir / 3 ) << 9 ) * 12 / 4096;
            for ( i = 0; i < 4; ) {
                hanpanIndex = i;
                n = Fld_SpawnEffect( FLDFX_HANPAN, 0x25A, 0, x, z, 0, game->player->dir,
                                     leader->body.layer, -1 );
                if ( n < 0 ) {
                    break;
                }
                anim = &Fld_GetEffect( n )->anim;
                c = 0x80 - i * 32;
                i++;
                anim->r = anim->g = anim->b = c;
            }
        }
        break;
    case TOOL_LIGHTER:
        if ( act->state == 1 ) {
            lighterTime = 0;
            act->state = -1;
        } else if ( act->state == -1 ) {
            if ( ++lighterTime == 1 ) {
                Snd_PlayPanned( act->kind + 10, leaderScreenX );
                x = game->leader->body.x
                    + rsin( (s16)( game->player->dir / 3 ) << 9 ) * 12 / 4096;
                z = game->leader->body.z
                    - rcos( (s16)( game->player->dir / 3 ) << 9 ) * 12 / 4096;
                Fld_SpawnEffect( FLDFX_ANIM, 0x25A, 0x25, x, z, leader->body.y - 0x300, -1,
                                 leader->body.layer, -1 );
                touched = 1;
                act->state = 1;
            }
        }
        break;
    case TOOL_GRAPPLE:
        if ( act->state == 1 ) {
            Snd_PlayPanned( act->kind + 10, leaderScreenX );
            game->leader->body.flags &= ~BODYF_SOLID;
            x = game->leader->body.x + rsin( (s16)( game->player->dir / 3 ) << 9 ) / 1024;
            z = game->leader->body.z - rcos( (s16)( game->player->dir / 3 ) << 9 ) / 1024;
            for ( i = 0; i < 2; i++ ) {
                grappleIndex = i;
                if ( Fld_SpawnEffect( FLDFX_GRAPPLE, 0x25A, 0x2B, x, z, leader->body.y - 0x180,
                                      game->player->dir, leader->body.layer, -1 ) < 0 ) {
                    break;
                }
            }
            act->state = -1;
        } else if ( act->state == -1 && grappleState == 0 ) {
            game->leader->body.flags |= BODYF_SOLID;
            act->state = 0;
        }
        break;
    case TOOL_GUITAR:
        if ( act->state == 1 ) {
            Snd_PlayPanned( 0x11, leaderScreenX );
        } else if ( ( frameTimer.vsyncs & 0xF ) == 0xF ) {
            act->state = 2;
            x = game->leader->body.x;
            z = game->leader->body.z;
            Fld_GetEffect( Fld_SpawnEffect( FLDFX_GUITAR, 0x25A, ( rand() & 1 ) | 0x2C, x, z,
                                            leader->body.y - 0x200, -1, leader->body.layer,
                                            -1 ) )->anim.loops = 0;
        }
        break;
    case TOOL_TEAR:
        if ( act->state == 1 ) {
            Snd_Play( act->kind + 10 );
            tearTime = 60;
            act->state = -1;
        } else if ( act->state == -1 ) {
            if ( --tearTime == 0 ) {
                act->state = -2;
            } else {
                x = game->leader->body.x;
                z = game->leader->body.z;
                Fld_SpawnEffect( FLDFX_TEAR, 0x25A, 0x2E, x - 8, z, leader->body.y - 0x2C0, -1,
                                 leader->body.layer, -1 );
            }
        } else if ( act->state == -2 ) {
            if ( tearDropCount == 0 ) {
                touched = 1;
                Snd_Play( ( act->kind + 10 ) | 0x20000 );
                act->state = 3;
            }
        }
        break;
    case TOOL_WATCH:
        if ( act->state == 1 ) {
            Snd_Play( act->kind + 10 );
            watchTime = 60;
            act->state = -1;
        } else if ( act->state == -1 ) {
            if ( --watchTime == 0 ) {
                Fld_StartCommonScript( 1 );
                act->state = -2;
            }
        } else if ( act->state == -2 ) {
            if ( screenFade.mode == 2 ) {
                act->state = 0;
            }
        }
        break;
    case TOOL_VASE:
        if ( act->state == 1 ) {
            vaseTime = 0;
            act->state = -1;
        } else if ( act->state == -1 ) {
            Snd_PlayPanned( act->kind + 10, leaderScreenX );
            x = game->leader->body.x
                + rsin( (s16)( game->player->dir / 3 ) << 9 ) * 12 / 4096;
            z = game->leader->body.z
                - rcos( (s16)( game->player->dir / 3 ) << 9 ) * 12 / 4096;
            anim = &Fld_GetEffect( Fld_SpawnEffect( FLDFX_ANIM, 0x25A, 0x2F, x, z - 4,
                                                    leader->body.y, -1, leader->body.layer,
                                                    -1 ) )->anim;
            touched = 1;
            anim->flags |= 2;
            act->state = 1;
        }
        break;
    case TOOL_WAND:
        if ( act->state == 1 ) {
            wandTime = 0;
            act->state = -1;
        } else if ( act->state == -1 ) {
            if ( ++wandTime == 20 ) {
                Snd_PlayPanned( act->kind + 10, leaderScreenX );
                act->state = 1;
                touched = 1;
                if ( leader->touched != 0 ) {
                    actor = Fld_GetActor( leader->touched - 1 );
                    if ( actor->flags & ACTF_TOOL_SCRIPT ) {
                        Fld_SpawnEffect( FLDFX_ANIM, 0x25A, 0x30, actor->body.x, actor->body.z + 2,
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
            Fld_StartToolScript( leader );
        }
        act->state = act->state == 1 ? 2 : 0;
        break;
    case 2:
        anim = &game->player->anim;
        entry = &anim->entries[anim->entry];
        if ( ( anim->hold == 0 && anim->frame + 1 >= entry->count && anim->loops == 1 )
             || anim->hold >= 0x7000 ) {
            act->state = 0;
            if ( act->kind == TOOL_GUITAR ) {
                Snd_PlayPanned( 0x20011, leaderScreenX );
                switch ( Fld_GetEncounterKind() ) {
                case 0:
                    break;
                case 2:
                    Fld_StartMapScript( 2 );
                    break;
                default:
                    Fld_SetEncounter( -1, -1, 0, 0, 1 );
                    break;
                }
            }
        }
        break;
    }
    if ( act->state == 0 ) {
        toolRequest = 0;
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
Fld_ResetAreaMove

Resets currentArea .. resetAreaMove
================
*/
void Fld_ResetAreaMove( void )
{
    currentArea = -1;
    nextArea = -1;
    areaGlow = 0;
    leavingArea = -1;
    resetAreaMove = 0;
}

/*
================
Fld_LoadMapData

Takes the map data (Sys_GetResource buffer -4): its pointer table at +0x40 gives fldMap's
map record pointers, progRecs, mapSoundOffsets and mapSoundData; then base becomes the buffer's
64K base. The exec header (a buffer -4 too) only when the map's hasProgram is set
================
*/
void Fld_LoadMapData( void )
{
    fldMap.base = (void **)Sys_GetResource( -4 ) + 16;
    fldMap.header = fldMap.base[0];
    fldMap.rects = fldMap.base[1];
    fldMap.areas = fldMap.base[2];
    fldMap.tileAnims = fldMap.base[3];
    fldMap.images = fldMap.base[4];
    fldMap.actorDefs = fldMap.base[5];
    fldMap.kindScripts = fldMap.base[6];
    fldMap.rectScripts = fldMap.base[7];
    fldMap.scripts = fldMap.base[8];
    fldMap.soundBanks = fldMap.base[9];
    fldMap.sounds = fldMap.base[10];
    fldMap.encounterTables.byRect = fldMap.base[11];
    fldMap.regions = fldMap.base[12];
    fldMap.flightMask = fldMap.base[13];
    fldMap.unk_48 = fldMap.base[14];
    progRecs = fldMap.base[15];
    mapSoundOffsets = fldMap.base[16];
    mapSoundData = fldMap.base[17];
    fldMap.base = (void **)( (u32)Sys_GetResource( -4 ) & 0xFFFF0000 );
    if ( fldMap.header->hasProgram != 0 ) {
        fldMap.exec = Sys_GetResource( -4 );
        fldMap.exec->s_addr = 0;
    } else {
        fldMap.exec = NULL;
    }
    placeNameRise = 0;
}

/*
================
Fld_StartMap

Starts the map: loads its data (Fld_LoadMapData), takes the leader's place from the map header
unless keepPartyPlace keeps the old one, clears the script state, the timer and the waiting
starts, sets flightView from flightViews[0], clears the flags and script variables when
newGame asks for it, sets flag 0x1EB and resets the screen record viewClip
================
*/
void Fld_StartMap( void )
{
    Fld_LoadMapData();
    if ( keepPartyPlace == 0 ) {
        gameState.partyX = fldMap.header->startX;
        gameState.partyZ = fldMap.header->startZ;
        gameState.partyDir = fldMap.header->startDir;
    }
    fldMap.scrollX = 0;
    fldMap.scrollZ = 0;
    fldMap.scrollTime = 0;
    fldMap.timerStep = 0;
    fldMap.timerEnd = 0;
    fldMap.timer = 0;
    flightLevel = 0;
    Fld_SetViewSize( fldMap.header->worldMode );
    Fld_SetCullBounds();
    flightView[0] = flightViews[flightLevel][0];
    flightView[1] = flightViews[flightLevel][1];
    flightView[2] = flightViews[flightLevel][2];
    viewZoom = 0;
    placeActor = 0;
    pendingStartCount = 0;
    scriptResult = 0;
    scriptWait = 0;
    scriptWaitActor = 0;
    partyMenuRequest = 0;
    breakSound = -1;
    fldMap.script = NULL;
    fldMap.callDepth = 0;
    fldMap.loopDepth = 0;
    if ( newGame != 0 ) {
        memset( gameFlags, 0, sizeof( gameFlags ) );
        // all 0x200 bytes of it, as Game_RestoreSave copies them (more than scriptBlock_t)
        memset( &scriptBlock, 0, 0x200 );
        returnArea = -1;
        keepPartyPlace = 0;
    }
    Game_SetFlag( 0x1EB );
    Fld_ResetAreaMove();
    hurtSound = 0x37;
    stepSound = 0;
    footprintStepSound = 0;
    encounterSound = 0;
    timerSound = 0;
    breakScriptForced = 0;
    viewClip.state = VIEWCLIP_OFF;
    viewClip.step = 0;
    encounterDelay = 2;
    viewClip.w = viewClip.wTo = gameSettings.screenW;
    viewClip.h = viewClip.hTo = gameSettings.screenH;
}

/*
================
Fld_SetupScriptTextBox

Sets up the script's text box: textBox with the panel rects of textPanelRects, its colour
textColour | 0x300, and the panel infoPanel at rect 4
================
*/
void Fld_SetupScriptTextBox( void )
{
    fldMap.textBox = &textBox;
    textBoxRects = textPanelRects;
    textPanelFlags = 0;
    textBoxColour = textColour | 0x300;
    Menu_AddPanel( &infoPanel, 0, &textPanelRects[4], PANELF_INSTANT );
}

/* ===== Script: the text helpers and the commands ===== */

/* The field script: a byte code at fldMap.script, run by Fld_RunScript through the command table
   scriptCmds (by opcode). A command returns -2 to go on, -1 to stop for this frame, or its
   opcode to run again next frame */

/*
================
Fld_ScrSkipText

Moves the script cursor past the text at it, which ends on 0, 0xFE, 0xFF or 0xFD (Shift-JIS
lead bytes take their second byte along); 1 when the text holds a 0x1B
================
*/
s32 Fld_ScrSkipText( void )
{
    s32 found;
    u8 c;

    found = 0;
    while ( *fldMap.script != 0 && *fldMap.script != 0xFE && *fldMap.script != 0xFF
            && ( c = *fldMap.script ) != 0xFD ) {
        if ( c == 0x1B ) {
            found = 1;
        }
        if ( ( c >= 0x81 && c <= 0x9F ) || ( c >= 0xE0 && c <= 0xFC ) ) {
            fldMap.script++;
        }
        fldMap.script++;
    }
    fldMap.script++;
    return found;
}

/*
================
Fld_ScrSkipMoves

Moves the script cursor past the next 0xFE or 0xFF byte
================
*/
void Fld_ScrSkipMoves( void )
{
    while ( *fldMap.script != 0xFE && *fldMap.script != 0xFF ) {
        fldMap.script++;
    }
    fldMap.script++;
}

/*
================
Fld_ScrGetActor

fldMap.actor
================
*/
s32 Fld_ScrGetActor( void )
{
    return fldMap.actor;
}

/*
================
Fld_ScrReturn

Script command, return: back to the caller on the call stack, if there is one (-2). Else the
script ends: the actor the leader touches is released, the leader's place is kept in
gameState.partyX..partyDir (when keepPartyPlace asks for it), and the first waiting script start
goes on (Fld_StartActorScript); with none, flag 0x1FE is cleared; -1
================
*/
s32 Fld_ScrReturn( void )
{
    fldActor_t *actor;
    s32 kind;
    s32 flag;
    s32 result;
    s32 i;

    if ( fldMap.callDepth != 0 ) {
        fldMap.script = scriptReturnStack[--fldMap.callDepth];
        result = SCR_NEXT;
    } else {
        if ( attractMode != 0 ) {
            Sys_ExecOpening();
        }
        fldMap.script = NULL;
        runFlags &= ~RUNF_SCRIPT;
        if ( gameState.leader->touched != 0 ) {
            Fld_GetActor( gameState.leader->touched - 1 )->held = 0;
        }
        if ( mapChange == 0 && keepPartyPlace != 0 ) {
            gameState.partyX = gameState.leader->body.x;
            gameState.partyZ = gameState.leader->body.z;
            returnArea = nextArea;
            gameState.partyDir = (s16)( gameState.player->dir / 3 );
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
            Fld_StartActorScript( kind, flag, actor );
        } else {
            Game_ClearFlag( 0x1FE );
        }
        result = SCR_YIELD;
    }
    return result;
}

/*
================
Fld_ScrCall

Script command: calls the script at the 16-bit offset after the opcode (0xFFFE: the script of
the current rectangle currentRect), returning after the offset; the call stack
scriptReturnStack keeps at most 10
================
*/
s32 Fld_ScrCall( void )
{
    if ( fldMap.callDepth >= 10 ) {
        fldMap.callDepth--;
    }
    scriptReturnStack[fldMap.callDepth++] = fldMap.script + 2;
    if ( ( fldMap.script[0] | ( fldMap.script[1] << 8 ) ) == 0xFFFE ) {
        fldMap.script =
            Fld_MapPtr( (u8 *)fldMap.base + fldMap.rectScripts[currentRect] );
    } else {
        fldMap.script = Fld_ScrTarget( fldMap.script );
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrEnd

Script command: ends the script
================
*/
s32 Fld_ScrEnd( void )
{
    fldMap.script = NULL;
    fldMap.callDepth = 0;
    fldMap.loopDepth = 0;
    runFlags &= ~RUNF_SCRIPT;
    return SCR_YIELD;
}

/*
================
Fld_ScrPlaceTextBox

Script command: places the text box by the byte after it: 0 the first rect of textPanelRects (the
second while the player's draw offset anim.pos.vy is 19 or more), 1 and 2 that rect, 3 the
third, with the 16-bit flags and its x, y, w, h after it. A new height clears the text box's
lines; then the box's panel is set to the rect (flags | 0x30 while it is in state 3, else 0x20)
================
*/
s32 Fld_ScrPlaceTextBox( void )
{
    RECT *rect;
    s16 h;

    h = textBoxRects->h;
    switch ( *fldMap.script++ ) {
    case 0:
        textPanelFlags = 0;
        textBoxRects = gameState.player->anim.pos.vy >= 19 ? &textPanelRects[1]
                                                           : &textPanelRects[0];
        break;
    case 1:
    case 2:
        textPanelFlags = 0;
        textBoxRects = &textPanelRects[fldMap.script[-1] - 1];
        break;
    case 3:
        textPanelFlags = fldMap.script[0] | ( fldMap.script[1] << 8 );
        rect = &textPanelRects[fldMap.script[-1] - 1];
        textBoxRects = rect;
        rect->x = fldMap.script[2] | ( fldMap.script[3] << 8 );
        rect->y = fldMap.script[4] | ( fldMap.script[5] << 8 );
        rect->w = fldMap.script[6] | ( fldMap.script[7] << 8 );
        rect->h = fldMap.script[8] | ( fldMap.script[9] << 8 );
        fldMap.script += 10;
        break;
    }
    if ( textBoxRects->h != h ) {
        textBox.lineCount = 0;
    }
    if ( fldMap.textBox->panel.state == PANEL_OPEN ) {
        Menu_OpenPanel( &fldMap.textBox->panel, textBoxRects, textPanelFlags | 0x30 );
    } else {
        Menu_OpenPanel( &fldMap.textBox->panel, textBoxRects, textPanelFlags | 0x20 );
    }
    return SCR_YIELD;
}

/*
================
Fld_ScrCloseTextBox

Script commands 4 and 5: opens the panel of the script's text box (state 5 next), then waits
for it to close and closes the box (-1, done)
================
*/
s32 Fld_ScrCloseTextBox( s32 op )
{
    if ( op == SCR_CLOSE_TEXTBOX_WAIT ) {
        if ( Menu_IsPanelClosed( &fldMap.textBox->panel ) ) {
            Menu_CloseTextBox( fldMap.textBox );
            op = SCR_YIELD;
        }
    } else {
        Menu_ClosePanel( &fldMap.textBox->panel );
        op = SCR_CLOSE_TEXTBOX_WAIT;
    }
    return op;
}

/*
================
Fld_ScrText

Script command, the text with a choice: op 7 goes on while the text box shows it. The box's
state picks the stage: at 2 and 3 the choice panel (the text box's choicePanel, textPanelRects[3]
widened to the lines Menu_DrawTextLines draws, and the money panel while showGella is set) opens
with choice at state - 1, then up and down (0x4000, 0x8000) move choice between 1 and 2 and
0x200000 picks it (scriptResult = choice - 1; 0x80000 cancels with 2); at 4 the panels close and
the command ends (-2). Else the text starts: 7, or -2 when it is the last
================
*/
s32 Fld_ScrText( s32 op )
{
    s32 pad;
    s32 sound;

    if ( op == SCR_TEXT_WAIT ) {
        switch ( fldMap.textBox->state ) {
        case TEXTBOX_ENDED:
            // retail tests this stage as a case of its own
            break;
        case TEXTBOX_ASK_FIRST:
        case TEXTBOX_ASK_SECOND:
            if ( textBox.choice == 0 ) {
                textBox.choiceW = Menu_DrawTextLines( textBoxColour );
                textBox.choiceW = ( textBox.choiceW / 16 + ( ( textBox.choiceW % 16 ) != 0 ) ) * 16;
                textPanelRects[3].w = textBox.choiceW + 16;
                Menu_OpenPanel( &textBox.choicePanel, &textPanelRects[3], 0 );
                if ( showGella != 0 ) {
                    Menu_OpenPanel( &infoPanel, &textPanelRects[6], PANELF_INSTANT );
                }
                textBox.choice = fldMap.textBox->state - 1;
                Snd_Play( 24 );
                break;
            }
            sound = -1;
            pad = Sys_GetPadActions();
            if ( ( pad & 0x4000 ) && textBox.choice == 2 ) {
                textBox.choice = 1;
                sound = 0;
            } else if ( ( pad & 0x8000 ) && textBox.choice == 1 ) {
                textBox.choice = 2;
                sound = 0;
            }
            if ( pad & 0x200000 ) {
                sound = 1;
                scriptResult = textBox.choice - 1;
            }
            if ( pad & 0x80000 ) {
                scriptResult = 2;
                sound = 2;
            }
            if ( sound >= 0 ) {
                Snd_Play( sound );
                if ( sound != 0 ) {
                    Menu_EndText( fldMap.textBox );
                }
            }
            break;
        case TEXTBOX_DONE:
            switch ( textBox.choice ) {
            case 0:
                op = SCR_NEXT;
                break;
            case 1:
            case 2:
                Menu_ClosePanel( &textBox.choicePanel );
                if ( showGella != 0 ) {
                    Menu_ClosePanel( &infoPanel );
                }
                textBox.choice = 3;
                break;
            case 3:
                if ( Menu_IsPanelClosed( &textBox.choicePanel ) ) {
                    textBox.choice = 4;
                    op = SCR_NEXT;
                }
                break;
            }
            break;
        }
    } else {
        Menu_OpenTextBox( fldMap.textBox, (char *)fldMap.script, textBoxRects, textBoxColour );
        op = SCR_TEXT_WAIT;
        if ( Fld_ScrSkipText() ) {
            op = SCR_NEXT;
        }
    }
    return op;
}

/*
================
Fld_ScrLet

Script command: evaluates an assignment into scriptResult
================
*/
s32 Fld_ScrLet( void )
{
    scriptResult = Fld_ScrEvalSet( &fldMap.script, 1 );
    return SCR_NEXT;
}

/*
================
Fld_ScrJump

Script command: jumps to the 16-bit offset after it
================
*/
s32 Fld_ScrJump( void )
{
    fldMap.script = Fld_ScrBranch( fldMap.script, -1 );
    return SCR_NEXT;
}

/*
================
Fld_ScrBreak

Script command: jumps to the 16-bit offset after it, leaving one level of fldMap.loopDepth
================
*/
s32 Fld_ScrBreak( void )
{
    fldMap.script = Fld_ScrBranch( fldMap.script, -1 );
    if ( fldMap.loopDepth != 0 ) {
        fldMap.loopDepth--;
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrIf

Script command: if; evaluates the expression after it and jumps to the 16-bit offset after
that when it is 0
================
*/
s32 Fld_ScrIf( void )
{
    s32 value;

    value = Fld_ScrEvalSet( &fldMap.script, 0 );
    fldMap.script = Fld_ScrBranch( fldMap.script, value == 0 );
    return SCR_NEXT;
}

/*
================
Fld_ScrWhile

Script command: a loop while the condition after the opcode holds. The first pass pushes the
loop's start and end on the loop stack (at most 20); when the condition fails, the script goes
on after the loop and the level is popped
================
*/
s32 Fld_ScrWhile( void )
{
    u8 *start;
    s32 cond;

    start = fldMap.script;
    cond = Fld_ScrEvalSet( &fldMap.script, 0 );
    if ( fldMap.loopDepth == 0 || start - 1 != fldMap.loops[fldMap.loopDepth - 1].start ) {
        if ( fldMap.loopDepth >= 20 ) {
            fldMap.loopDepth--;
        }
        fldMap.loops[fldMap.loopDepth].start = start - 1;
        fldMap.loops[fldMap.loopDepth].end = Fld_ScrTarget( fldMap.script );
        fldMap.loopDepth++;
    }
    fldMap.script = Fld_ScrBranch( fldMap.script, cond == 0 );
    if ( cond == 0 && fldMap.loopDepth != 0 ) {
        fldMap.loopDepth--;
    }
    return SCR_NEXT;
}

/* ===== Script: areas and party placement ===== */

/* The map's areas (tile rectangles copied to where they are placed) and placing the party, for
   the go-to command after them */

/*
================
Fld_SelectArea

Makes area (of fldMap.areas) the current one: its tile rectangle in areaLeft, areaTop
and areaCols x areaRows, where it is placed in areaToX, areaToZ. Nothing for area < 0
================
*/
void Fld_SelectArea( s32 area )
{
    mapArea_t *rec;

    if ( area >= 0 ) {
        rec = &fldMap.areas[area];
        areaToX = rec->toX;
        areaToZ = rec->toZ;
        areaLeft = rec->x0;
        areaTop = rec->z0;
        areaCols = rec->x1 - rec->x0 + 1;
        areaRows = rec->z1 - rec->z0 + 1;
    }
}

/*
================
Fld_SaveAreaTiles

Copies the layer's tiles of the current area's rectangle (n < 0), or of where it is placed, row
by row into lzRing
================
*/
void Fld_SaveAreaTiles( s32 n )
{
    u16             *buf;
    fldLayer_t      *layer;
    s32             x;
    s32             y;
    s32             i;

    buf = (u16 *)lzRing;
    layer = gameState.player->layer;
    for ( y = 0; y < areaRows; y++ ) {
        for ( x = 0; x < areaCols; x++ ) {
            if ( n < 0 ) {
                i = ( y + areaTop ) * layer->cols + ( x + areaLeft );
            } else {
                i = ( y + areaToZ ) * layer->cols + ( x + areaToX );
            }
            *buf++ = layer->cells[i];
        }
    }
}

/*
================
Fld_RestoreAreaTiles

Puts the tiles Fld_SaveAreaTiles saved in lzRing back where area is placed, without their bit
15; nothing for area < 0
================
*/
void Fld_RestoreAreaTiles( s32 area )
{
    u16             *buf;
    fldLayer_t      *layer;
    s32             x;
    s32             y;

    if ( area >= 0 ) {
        buf = (u16 *)lzRing;
        layer = gameState.player->layer;
        for ( y = 0; y < areaRows; y++ ) {
            for ( x = 0; x < areaCols; x++ ) {
                layer->cells[( y + areaToZ ) * layer->cols + ( x + areaToX )] =
                    *buf++ & 0x7FFF;
            }
        }
    }
}

/*
================
Fld_CopyAreaTiles

Copies the layer's tiles of the current area's rectangle to where it is placed (n is not read)
================
*/
void Fld_CopyAreaTiles( s32 n )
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
            to = ( y + areaToZ ) * layer->cols + ( x + areaToX );
            layer->cells[to] = layer->cells[from];
        }
    }
}

/*
================
Fld_ChangeArea

Moves to the area nextArea: with none (< 0) the current one currentArea is put back first
(Fld_RestoreAreaTiles, Fld_MarkActorsLeaving); then the pending Fld_MoveActorsBack of leavingArea,
if any
================
*/
void Fld_ChangeArea( void )
{
    if ( nextArea < 0 ) {
        Fld_RestoreAreaTiles( currentArea );
        Fld_MarkActorsLeaving( currentArea );
    }
    currentArea = nextArea;
    Fld_SelectArea( currentArea );
    if ( leavingArea >= 0 ) {
        Fld_MoveActorsBack( leavingArea );
        leavingArea = -1;
    }
}

/*
================
Fld_UpdateArea

Per frame: counts areaGlow down by 8 (not in a battle or while a menu is open); at the end it runs
Fld_ChangeArea, and Fld_ResetAreaMove with resetAreaMove set. Then Fld_RedrawLayers( 15 )
================
*/
void Fld_UpdateArea( void )
{
    if ( areaGlow != 0 && !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) ) {
        areaGlow -= 8;
        if ( areaGlow <= 0 ) {
            areaGlow = 0;
            Fld_ChangeArea();
            if ( resetAreaMove != 0 ) {
                Fld_ResetAreaMove();
            }
        }
    }
    Fld_RedrawLayers( 15 );
}

/*
================
Fld_GetArea

currentArea
================
*/
s32 Fld_GetArea( void )
{
    return currentArea;
}

/*
================
Fld_PlaceParty

Puts every party member at x, z, facing dir unless dir is -1 (also the player record's
direction)
================
*/
void Fld_PlaceParty( s32 x, s32 z, s32 dir )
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
Fld_EnterLeaderRect

Moves to the leader's rectangle (Fld_EnterRect) and sets the two layer records up for it; each
party member's place loses the second part's offset of the layer (and moves for op 0xFB and
0xFA)
================
*/
void Fld_EnterLeaderRect( s32 op )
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
Fld_ScrGoTo

Script command, go to a place: kind, x, z (16-bit; 0xFFFE keeps the leader's, from the place
kept in gameState.partyX) and a direction byte (-2 keeps the leader's). Kinds below 0x80
change the map (Fld_SetMap); the others place the party on this map (Fld_PlaceParty),
taking the kept area back when the place is the leader's. 0xFD and 0xFE then enter the area
in the byte after it, 0xFC marks the area in the byte after it; 0 for x and z only does that
================
*/
s32 Fld_ScrGoTo( void )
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
    dir = (s8)fldMap.script[5];
    kind = fldMap.script[0];
    x = fldMap.script[1] | ( fldMap.script[2] << 8 );
    z = fldMap.script[3] | ( fldMap.script[4] << 8 );
    fldMap.script += 6;
    if ( x == 0xFFFE ) {
        kept = 1;
        x = gameState.partyX + gameState.player->layer->srcX;
    }
    if ( z == 0xFFFE ) {
        kept = 1;
        z = gameState.partyZ + gameState.player->layer->srcY;
    }
    if ( dir == -2 ) {
        dir = gameState.partyDir;
        kept = 1;
    }
    if ( x | z ) {
        if ( kind < 0x80 || kind == 0xFF || kind == 0xFA || kind == 0xFB ) {
            keepPartyPlace = 1;
        }
        if ( kind < 0x80 ) {
            placeNameRise = 1;
            fldMap.scrollTime = -1;
            game->partyX = x;
            game->partyZ = z;
            game->partyDir = dir;
            returnArea = -1;
            Fld_SetMap( kind );
            mapChange = -1;
            mapChangeFlags = MAPCHGF_SET | MAPCHGF_LOAD;
        } else {
            encounterDelay = 2;
            redraw = 1;
            if ( kept ) {
                if ( returnArea >= 0 ) {
                    if ( currentArea >= 0 ) {
                        Fld_RestoreAreaTiles( currentArea );
                        Fld_MarkActorsLeaving( currentArea );
                        Fld_MoveActorsBack( leavingArea );
                        Fld_ResetActors();
                        leavingArea = -1;
                    } else {
                        Fld_ResetActors();
                    }
                    areaGlow = 1;
                    nextArea = returnArea;
                    redraw = 0;
                    Fld_SelectArea( nextArea );
                    Fld_SaveAreaTiles( nextArea );
                    Fld_MoveActorsToArea( nextArea, 1 );
                    Fld_CopyAreaTiles( nextArea );
                } else if ( currentArea >= 0 ) {
                    areaGlow = 0x80;
                    nextArea = -1;
                    Fld_MarkActorsLeaving( currentArea );
                }
            }
            if ( kept && gameState.player->lift.actor != 0 ) {
                gameState.player->lift.actor = 0;
            }
            Fld_ClearEffects( 1 );
            Fld_PlaceParty( x, z, dir );
            Fld_EnterLeaderRect( kind );
            if ( redraw ) {
                Fld_ResetActors();
            }
        }
    }
    if ( game->leader->touched != 0 ) {
        Fld_GetActor( game->leader->touched - 1 )->held = 0;
    }
    if ( kind == 0xFD || kind == 0xFE ) {
        if ( areaGlow != 0 ) {
            Fld_ChangeArea();
        }
        areaGlow = ( x | z ) ? 1 : 0x80;
        nextArea = (s8)*fldMap.script++;
        Fld_SelectArea( nextArea );
        if ( nextArea < 0 ) {
            Fld_MarkActorsLeaving( currentArea );
        } else {
            if ( kind == 0xFD ) {
                resetAreaMove = 1;
            }
            if ( currentArea < 0 ) {
                Fld_SaveAreaTiles( nextArea );
                Fld_MoveActorsToArea( nextArea, 1 );
                Fld_CopyAreaTiles( nextArea );
            } else {
                Fld_ClearEffects( 1 );
                Fld_MarkActorsLeaving( currentArea );
                Fld_MoveActorsToArea( nextArea, 1 );
                Fld_CopyAreaTiles( nextArea );
                Fld_SelectArea( currentArea );
            }
        }
    }
    if ( kind == 0xFC ) {
        nextArea = (s8)*fldMap.script++;
        Fld_SelectArea( nextArea );
        Fld_MoveActorsToArea( nextArea, 0 );
        Fld_CopyAreaTiles( nextArea );
        nextArea = -1;
    }
    Fld_RedrawLayers( 15 );
    return SCR_NEXT;
}

/*
================
func_8004D5E0

With arg0 set, clears scriptWait and returns -2; else 0
================
*/
s32 func_8004D5E0( s32 arg0 )
{
    if ( arg0 != 0 ) {
        scriptWait = 0;
        return -2;
    }
    return 0;
}

/*
================
Fld_ScrWait

Script command, wait (scriptWait holds what for): first the 16-bit kind after it, with an
actor id (as Fld_ScrBreakActor reads it, 0 none) for kinds -4, -7, -13 and -14 (scriptWaitActor);
then each frame until the wait is over (-2, or -1 for none): -1 the screen fade (Gfx_IsFading) and
-2 the leader's actor (unless its flag 0x100 is set) move on to 1; -3..-18 wait for a script
counter, an actor's animation or move, the party, the tiles, the leader, the screen, the
target place, partyMenuRequest or the sound; a positive kind counts frames down
================
*/
s32 Fld_ScrWait( s32 op )
{
    s16 id;
    s32 result;
    s32 timed;

    if ( scriptWait != 0 ) {
        if ( scriptWait == -1 ) {
            if ( !Gfx_IsFading() ) {
                scriptWait = 1;
            }
            result = op;
        } else if ( scriptWait == -2 ) {
            if ( !( gameState.leader->body.flags & BODYF_SCRIPTED ) && !Fld_IsActorMoving( -1 ) ) {
                scriptWait = 1;
            }
            result = op;
        } else {
            timed = 0;
            if ( scriptWait == -3 ) {
                result = fldMap.scrollTime == 0;
            } else if ( scriptWait == -4 ) {
                result = Fld_IsActorAnimDone( scriptWaitActor );
            } else if ( scriptWait == -6 ) {
                result = areaGlow == 0;
            } else if ( scriptWait == -7 || scriptWait == -14 ) {
                if ( scriptWaitActor != 0 ) {
                    result = Fld_IsActorTintDone( scriptWaitActor );
                } else {
                    result = Fld_IsPartyTintDone( &gameState );
                }
            } else if ( scriptWait == -8 ) {
                result = Fld_IsTileAnimRunning() == 0;
            } else if ( scriptWait == -9 ) {
                result = !( gameState.leader->body.flags & BODYF_SCRIPTED );
            } else if ( scriptWait == -13 ) {
                result = Fld_IsActorMoving( scriptWaitActor ) == 0;
            } else if ( scriptWait == -15 ) {
                result = viewClip.state != VIEWCLIP_STEP;
            } else if ( scriptWait == -16 ) {
                result = ( moveTarget.toX | moveTarget.toZ ) == 0;
            } else if ( scriptWait == -17 ) {
                result = partyMenuRequest == 0;
            } else if ( scriptWait == -18 ) {
                result = Snd_GetXaState() >= 4;
            } else {
                scriptWait -= frameStep;
                timed = 1;
                if ( scriptWait <= 0 ) {
                    scriptWait = 0;
                    result = SCR_YIELD;
                } else {
                    result = op;
                }
            }
            if ( !timed ) {
                if ( result ) {
                    scriptWait = 0;
                    result = SCR_NEXT;
                } else {
                    result = op;
                }
            }
        }
    } else {
        scriptWait = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        if ( scriptWait == -4 || scriptWait == -7 || scriptWait == -14 || scriptWait == -13 ) {
            id = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            if ( id == 0 ) {
                scriptWaitActor = 0;
            } else if ( id == -1 ) {
                scriptWaitActor = Fld_ScrGetActor();
            } else {
                if ( id < 0 ) {
                    id = ( &scriptBlock.vars[20] )[id].n;
                }
                scriptWaitActor = Fld_FindActor( id, BODYF_SHOWN );
            }
        }
        if ( scriptWait == 0 ) {
            result = SCR_YIELD;
        } else {
            result = op;
        }
    }
    return result;
}

/*
================
Fld_ScrShowActor

Script command op (0xF or 0x10) on the 16-bit id after it: 1000 frees the fldEffects records
of kind 0x10; 0 sets (0xF) or clears (0x10) the leader's flag 1; else the actor (-1
Fld_ScrGetActor's, a negative id a script variable, else the Fld_FindActor actor of that kind,
-id when there is none) gets Fld_ShowActor (0xF) or Fld_HideActor (0x10)
================
*/
s32 Fld_ScrShowActor( s32 op )
{
    s16 id;
    s16 index;

    id = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    if ( id == 1000 ) {
        Fld_FreeEffects( FLDFX_HANPAN );
        return SCR_NEXT;
    }
    if ( id == 0 ) {
        if ( op == SCR_SHOW_ACTOR ) {
            gameState.leader->body.flags |= BODYF_IN_VIEW;
        } else if ( op == SCR_HIDE_ACTOR ) {
            gameState.leader->body.flags &= ~BODYF_IN_VIEW;
        }
        return SCR_NEXT;
    }
    if ( id == -1 ) {
        index = Fld_ScrGetActor();
    } else {
        if ( id < 0 ) {
            id = ( &scriptBlock.vars[20] )[id].n;
        }
        if ( op == SCR_SHOW_ACTOR ) {
            index = Fld_FindActor( id, 0 );
        } else if ( op == SCR_HIDE_ACTOR ) {
            index = Fld_FindActor( id, BODYF_SHOWN );
        }
        if ( index < 0 ) {
            index = -id;
        }
    }
    if ( op == SCR_SHOW_ACTOR ) {
        Fld_ShowActor( index, BODYF_SHOWN );
    } else if ( op == SCR_HIDE_ACTOR ) {
        Fld_HideActor( index, BODYF_IN_AREA | BODYF_UNDER_AREA | BODYF_LEAVING_AREA | BODYF_TESTED
                                  | BODYF_SCRIPTED | BODYF_SHOWN );
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrPlaceActors

Script command, place actors: a 16-bit id, x, z, a direction and a layer byte, a 16-bit value
and a state byte, each kept unless -1. Id 0 places every party member (their gameState.places
records; the layer also picks the player's fldLayers record, x and z are taken relative to
it); else the actors of kind id (-1 Fld_ScrGetActor's, a negative one a script variable) start
there (Fld_PlaceActor). x, z -2 are the leader's (z -3 16 nearer), -4 the actor of kind 2's
while worldMode bit 0 is set
================
*/
s32 Fld_ScrPlaceActors( void )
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

    id = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    x = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    z = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    dir = (s8)*fldMap.script++;
    layer = (s8)*fldMap.script++;
    n = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    state = (s8)*fldMap.script++;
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
        return SCR_NEXT;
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
        index = Fld_ScrGetActor();
        Fld_PlaceActor( index, x, z, dir, layer, n, state );
        return SCR_NEXT;
    }
    if ( id < 0 ) {
        id = ( &scriptBlock.vars[20] )[id].n;
    }
    actor = Fld_GetActor( 0 );
    for ( i = 0; i < actorCount; i++, actor++ ) {
        if ( actor->def->kind == id ) {
            Fld_PlaceActor( i, x, z, dir, layer, n, state );
        }
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrAnimate

Script command: the 16-bit id after it, a 16-bit animation and a byte n. Id 0 is the party,
for which the animation picks an action of fld_player (0..8; 5, 7 and 8 take n); else the actor
(-1 Fld_ScrGetActor's, a negative id a script variable, else the Fld_FindActor actor of that
kind with mask 2) starts the animation (-1 and -2: its definition's anim and altAnim) with n,
unless its flag 0x80000000 is set
================
*/
s32 Fld_ScrAnimate( void )
{
    s16 id;
    s16 index;
    s16 anim;
    u8 n;

    id = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    anim = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    n = *fldMap.script++;
    if ( id == 0 ) {
        if ( anim == 0 ) {
            Fld_StopPlayerActs( &gameState );
        }
        if ( anim == 1 ) {
            Fld_KnockBack( &gameState, 0, 0, 1 );
        }
        if ( anim == 2 ) {
            Fld_StartFall( &gameState );
        }
        if ( anim == 3 ) {
            Fld_StartDrop( &gameState );
        }
        if ( anim == 4 ) {
            Fld_KnockBack( &gameState, 0, 0, -1 );
        }
        if ( anim == 5 ) {
            Fld_SetMode( &gameState, n );
        }
        if ( anim == 6 ) {
            Fld_StartBounce( &gameState );
        }
        if ( anim == 7 ) {
            Fld_StartStrips( &gameState, n );
        }
        if ( anim == 8 ) {
            Fld_StartJump( &gameState, 0, 0, n * 16 );
        }
        return SCR_NEXT;
    }
    if ( id == -1 ) {
        index = Fld_ScrGetActor();
    } else {
        if ( id < 0 ) {
            id = ( &scriptBlock.vars[20] )[id].n;
        }
        index = Fld_FindActor( id, BODYF_SHOWN );
    }
    if ( !( Fld_GetActor( index )->flags & ACTF_LOOSE ) ) {
        if ( anim == -1 ) {
            anim = Fld_GetActor( index )->def->anim;
        } else if ( anim == -2 ) {
            anim = Fld_GetActor( index )->def->altAnim;
        }
        Fld_StartActorAnim( index, anim, n );
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrMoves

Script command: gives the byte script after the 16-bit id to an actor (-1 Fld_ScrGetActor's, a
negative id a script variable, else the Fld_FindActor actor of that kind with mask 2), or for
id 0 to the leader through fldLeaderMove: leading 0xFD bytes toggle the leader's BODYF_SOLID,
an 0xF0 pair sets the player's mode.state, and the first step's frames and direction are taken
================
*/
s32 Fld_ScrMoves( void )
{
    fldPlace_t *leader;
    fldLeaderMove_t *walk;
    fldPlayer_t *player;
    s16 id;
    s16 index;

    id = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    if ( id == 0 ) {
        leader = gameState.leader;
        walk = gameState.leaderMove;
        player = gameState.player;
        leader->body.flags = ( leader->body.flags & ~BODYF_SOLID ) | BODYF_SCRIPTED;
        walk->script = walk->step = fldMap.script;
        while ( *walk->step == 0xFD ) {
            leader->body.flags ^= BODYF_SOLID;
            walk->step++;
        }
        if ( walk->step[0] == 0xF0 ) {
            player->mode.state = walk->step[1];
            walk->step += 2;
        }
        walk->frames = walk->step[1];
        if ( walk->step[0] & 0x80 ) {
            leader->body.facing = ( ( walk->step[0] >> 4 ) & 7 ) * 3;
        } else {
            leader->body.facing = -1;
        }
    } else {
        if ( id == -1 ) {
            index = Fld_ScrGetActor();
        } else {
            if ( id < 0 ) {
                id = ( &scriptBlock.vars[20] )[id].n;
            }
            index = Fld_FindActor( id, BODYF_SHOWN );
        }
        Fld_StartActorMoves( index, fldMap.script );
    }
    Fld_ScrSkipMoves();
    return SCR_NEXT;
}

/*
================
Fld_ScrScreen

Script command, screen effects, by the signed sub-op byte after it: 0 and 1 a fade
(Gfx_StartFade), -1 a colour fade from eight bytes (Gfx_SetFade), -3 three 16-bit values to
fldMap.scrollX..scrollTime, -5 the x and y shake on or off, -10 the view's move and -11 its turn
(three signed bytes; all 0 resets the view), -12 the colour fade mapTint (a target colour,
16-bit frames and a byte; 0 frames sets it at once), -15 the viewClip record
================
*/
s32 Fld_ScrScreen( void )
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

    op = (s8)*fldMap.script++;
    switch ( op ) {
    case 0:
    case 1:
        Gfx_StartFade( op );
        break;
    case -1:
        fromR = *fldMap.script++;
        fromG = *fldMap.script++;
        fromB = *fldMap.script++;
        toR = *fldMap.script++;
        toG = *fldMap.script++;
        toB = *fldMap.script++;
        arg6 = *fldMap.script++;
        arg7 = *fldMap.script++;
        Gfx_SetFade( fromR, fromG, fromB, toR, toG, toB, arg6, arg7 );
        break;
    case -3:
        fldMap.scrollX = (s16)( fldMap.script[0] | ( fldMap.script[1] << 8 ) );
        fldMap.script += 2;
        fldMap.scrollZ = (s16)( fldMap.script[0] | ( fldMap.script[1] << 8 ) );
        fldMap.script += 2;
        fldMap.scrollTime = (s16)( fldMap.script[0] | ( fldMap.script[1] << 8 ) );
        fldMap.script += 2;
        fldMap.scrollSumX = 0;
        fldMap.scrollSumZ = 0;
        break;
    case -5:
        x = *fldMap.script++;
        y = *fldMap.script++;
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
        x = (s8)*fldMap.script++;
        y = (s8)*fldMap.script++;
        z = (s8)*fldMap.script++;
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
        x = (s8)*fldMap.script++;
        y = (s8)*fldMap.script++;
        z = (s8)*fldMap.script++;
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
        mapTint.rTo = r = *fldMap.script++;
        mapTint.gTo = g = *fldMap.script++;
        mapTint.bTo = b = *fldMap.script++;
        mapTint.frames = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        mapTint.step = *fldMap.script++;
        if ( mapTint.frames != 0 ) {
            mapTint.on = 1;
        } else {
            mapTint.on = 0;
            mapTint.r = r;
            mapTint.g = g;
            mapTint.b = b;
            Fld_RedrawLayers( 3 );
        }
        break;
    case -15:
        viewClip.wTo = n = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        viewClip.hTo = m = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        viewClip.step = (s8)*fldMap.script++;
        if ( viewClip.step > 0 ) {
            viewClip.state = VIEWCLIP_STEP;
        } else if ( viewClip.step < 0 ) {
            viewClip.state = VIEWCLIP_OFF;
        } else {
            viewClip.state = VIEWCLIP_HELD;
            viewClip.w = n;
            viewClip.h = m;
        }
        break;
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrEncounter

Script command: starts a battle, Fld_SetEncounter with the backdrop (a signed byte), the battle (16
bits), the wipe's mode (a byte) and the music (24 bits) after it, unless areaGlow is set or
Fld_GetArea has one; scriptResult tells whether it ran
================
*/
s32 Fld_ScrEncounter( void )
{
    s16 kind;
    s32 a;
    s32 b;
    s32 c;

    kind = (s8)*fldMap.script++;
    a = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    b = *fldMap.script++;
    c = fldMap.script[0] | ( fldMap.script[1] << 8 ) | ( fldMap.script[2] << 16 );
    fldMap.script += 3;
    if ( areaGlow == 0 && Fld_GetArea() < 0 ) {
        Fld_SetEncounter( kind, a, b, c, 0 );
        scriptResult = 1;
    } else {
        scriptResult = 0;
    }
    return SCR_YIELD;
}

/*
================
Fld_ScrOpenMenu

Script command: opens menu screen kind (MSCREEN_*, the signed byte after it; when it is negative,
partyMenuRequest is set instead, for the party menu). The Magic Guild and the save screen take a
byte, the name entry a byte and a script variable, the shop an item list ended by 0xFF (into
menuListIds, one each). The two card screens go to Menu_EnterOverlayScreen, the others to
Menu_EnterScreen
================
*/
s32 Fld_ScrOpenMenu( void )
{
    s16 kind;
    u8 a;
    u8 b;
    u8 id;
    s32 i;

    a = 0;
    kind = (s8)*fldMap.script++;
    scriptScreen = kind;
    b = 0;
    if ( kind < 0 ) {
        partyMenuRequest = 1;
        return SCR_YIELD;
    }
    switch ( kind ) {
    case MSCREEN_CARD_FILES:
    case MSCREEN_SHOP_SELL:
    case MSCREEN_ICON_EDITOR:
    case MSCREEN_WINDOW_EDITOR:
    case MSCREEN_ARM_UPGRADE:
    case MSCREEN_RELOAD:
        break;
    case MSCREEN_MAGIC_GUILD:
    case MSCREEN_CARD_SAVE:
        a = *fldMap.script++;
        break;
    case MSCREEN_NAME:
        a = *fldMap.script++;
        b = scriptBlock.vars[*fldMap.script++].n;
        break;
    case MSCREEN_SHOP_BUY:
        menuListLen = 0;
        for ( i = 0; ( id = *fldMap.script++ ) != 0xFF; i++ ) {
            menuListIds[i] = id;
            menuListCounts[i] = 1;
            menuListLen++;
        }
        menuListCounts[i] = 0;
        break;
    }
    if ( scriptScreen == MSCREEN_CARD_FILES || scriptScreen == MSCREEN_CARD_SAVE ) {
        Menu_EnterOverlayScreen( scriptScreen, a, b );
    } else {
        Menu_EnterScreen( scriptScreen, a, b );
    }
    return SCR_YIELD;
}

/*
================
Fld_ScrMapProgram

Script command: Fld_CallMapProgram with the signed byte after it, unless 0 (invented name, R7)
================
*/
s32 Fld_ScrMapProgram( void )
{
    s32 n;

    n = (s8)*fldMap.script++;
    if ( n != 0 ) {
        Fld_CallMapProgram( n );
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrCallCode

Script command: calls the code at the 32-bit address after it, with the actor count and the
address in mapIface; the result goes to scriptResult. Then the setup the
called code asked for in mapIface.requests (Fld_DoMapRequests)
================
*/
s32 Fld_ScrCallCode( void )
{
    u32 addr;

    mapIface.actorCount = actorCount;
    addr = fldMap.script[0] | ( fldMap.script[1] << 8 ) | ( fldMap.script[2] << 16 )
         | ( fldMap.script[3] << 24 );
    fldMap.script += 4;
    mapIface.code = addr;
    scriptResult = ( (s32 (*)( void ))addr )();
    if ( mapIface.requests != 0 ) {
        Fld_DoMapRequests( mapIface.requests );
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrTint

Script command op (0x19 sets the flag): the 16-bit id after it and a signed mode byte, which
-1 follows with three colour bytes. Id 0 is the party (Fld_SetPartyTint), -1 Fld_ScrGetActor's
actor, a negative one a script variable, else the Fld_FindActor actor of that kind with mask 2
(Fld_SetActorTint)
================
*/
s32 Fld_ScrTint( s32 op )
{
    s16 id;
    s16 index;
    s16 mode;
    u8 r;
    u8 g;
    u8 b;

    id = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    mode = (s8)*fldMap.script++;
    // r, g and b are left unset for the other modes, which do not read them
    if ( mode == -1 ) {
        r = *fldMap.script++;
        g = *fldMap.script++;
        b = *fldMap.script++;
    }
    if ( id == 0 ) {
        Fld_SetPartyTint( &gameState, mode, op == SCR_TINT_SET, r, g, b );
        return SCR_NEXT;
    }
    if ( id == -1 ) {
        index = Fld_ScrGetActor();
    } else {
        if ( id < 0 ) {
            id = ( &scriptBlock.vars[20] )[id].n;
        }
        index = Fld_FindActor( id, BODYF_SHOWN );
    }
    Fld_SetActorTint( index, mode, op == SCR_TINT_SET, r, g, b );
    return SCR_NEXT;
}

/*
================
Fld_ScrTiles

Script command, by the byte after it: 0xFF copies map tiles (pairs of 16-bit destination and
source tiles for Fld_CopyTile, ended by 0xFFFF); 0xFE loads images (16-bit resource ids past
206, ended by 0xFFFF, each with the rect of its plain pixels and the rect of the LZSS data that
follows them); else it is a state for Fld_SetTileAnim with each byte after it, ended by 0xFF
================
*/
s32 Fld_ScrTiles( void )
{
    RECT rect;
    u16 *image;
    s32 src;
    // RULE-EXCEPTION: R30, one id for the destination tile, the image and the animated tile:
    // retail holds all three in $a0 and copies the tile to $a1 for Fld_CopyTile; a local of its
    // own is built in $a1 directly
    s32 id;
    s32 mode;

    mode = *fldMap.script++;
    if ( mode == 0xFF ) {
        while ( 1 ) {
            id = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            if ( id == 0xFFFF ) {
                break;
            }
            src = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            // RULE-EXCEPTION: R25, no parameter list in scope: id and src go unextended
            // (gfx_vram.h)
            Fld_CopyTile( gameState.player->layer, id, src );
        }
    } else if ( mode == 0xFE ) {
        while ( 1 ) {
            id = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            if ( id == 0xFFFF ) {
                break;
            }
            image = Sys_GetResource( id + 206 );
            rect.x = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            rect.y = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            rect.w = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            rect.h = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            LoadImage( &rect, (u_long *)image );
            image += rect.w * rect.h;
            rect.x = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            rect.y = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            rect.w = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            rect.h = fldMap.script[0] | ( fldMap.script[1] << 8 );
            fldMap.script += 2;
            Sys_LzLoadImage( &rect, (u8 *)image );
        }
    } else {
        while ( ( id = *fldMap.script++ ) != 0xFF ) {
            Fld_SetTileAnim( id, mode );
        }
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrMoveActor

Script command: the 16-bit id after it, a signed mode byte and four 16-bit values (a place x, z
unless -1, and a speed); id 0 sets them on the party (Fld_SetPartyScale), -1 on Fld_ScrGetActor's
actor, a negative one names a script variable, else the Fld_FindActor actor of that kind with
mask 2 (Fld_SetActorScale)
================
*/
s32 Fld_ScrMoveActor( void )
{
    s16 id;
    s16 index;
    s16 mode;
    s16 x;
    s16 z;
    s16 vx;
    s16 vz;

    id = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    mode = (s8)*fldMap.script++;
    x = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    z = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    vx = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    vz = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    if ( id == 0 ) {
        Fld_SetPartyScale( &gameState, mode, x, z, vx, vz );
        return SCR_NEXT;
    }
    if ( id == -1 ) {
        index = Fld_ScrGetActor();
    } else {
        if ( id < 0 ) {
            id = ( &scriptBlock.vars[20] )[id].n;
        }
        index = Fld_FindActor( id, BODYF_SHOWN );
    }
    Fld_SetActorScale( index, mode, x, z, vx, vz );
    return SCR_NEXT;
}

/*
================
Fld_ScrBreakActor

Script command: Fld_BreakActor of the given kind (the byte) on an actor: the 16-bit id after the
command, -1 for Fld_ScrGetActor's actor, a negative one for a script variable; then the
Fld_FindActor actor of that kind with mask 2. Nothing for id 0 (invented
name, R7)
================
*/
s32 Fld_ScrBreakActor( void )
{
    fldActor_t *actor;
    s16 id;
    s16 index;
    u8 kind;

    id = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    kind = *fldMap.script++;
    if ( id != 0 ) {
        if ( id == -1 ) {
            index = Fld_ScrGetActor();
        } else {
            if ( id < 0 ) {
                // counted back from the end of the 20 variables; retail folds the 20 into the
                // base address, which vars[id + 20] does not give
                id = ( &scriptBlock.vars[20] )[id].n;
            }
            index = Fld_FindActor( id, BODYF_SHOWN );
        }
        actor = Fld_GetActor( index );
        Fld_BreakActor( &actor->body, actor, kind );
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrSetTarget

Script command: the 16-bit id, x and z after it. Sets flags 0x1100 on the leader (id 0) or on
an actor (-1 Fld_ScrGetActor's, a negative id a script variable, else the Fld_FindActor actor of
that kind with mask 2), which also gets state 2; x and z (-1: the actor's, -2: the leader's)
go to the target place moveTarget, whose timer is cleared.
Each arm stores the target place itself: one store sequence after the if leaves the five stores
and the return value in one block, where sched1 puts v0 = -2 first; per arm, jump2 merges the
two identical tails after sched1 (US and EU exact)
================
*/
s32 Fld_ScrSetTarget( void )
{
    fldActor_t *actor;
    s16 id;
    s16 index;
    s16 x;
    s16 z;

    id = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    x = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    z = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    if ( id == 0 ) {
        gameState.leader->body.flags |= BODYF_SCRIPTED | BODYF_TO_TARGET;
        moveTarget.x = x;
        moveTarget.toX = x;
        moveTarget.z = z;
        moveTarget.toZ = z;
        moveTarget.turnTime = 0;
    } else {
        if ( id == -1 ) {
            index = Fld_ScrGetActor();
        } else {
            if ( id < 0 ) {
                id = ( &scriptBlock.vars[20] )[id].n;
            }
            index = Fld_FindActor( id, BODYF_SHOWN );
        }
        actor = Fld_GetActor( index );
        actor->state = 2;
        actor->body.flags |= BODYF_SCRIPTED | BODYF_TO_TARGET;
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
        moveTarget.x = x;
        moveTarget.toX = x;
        moveTarget.z = z;
        moveTarget.toZ = z;
        moveTarget.turnTime = 0;
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrWindow

Script command on the second layer's windows (fldWindows, bits 16 and 17 of fldLayers[1]):
a mode byte and a 16-bit value. Mode 1 or 2 opens window mode - 1 at the place and size after
it (-1, -2 close it); the layer is drawn with them while one is open (scriptWindows). Mode 0
opens the next free window on the actor of that kind, when the map allows it (header->windows)
================
*/
s32 Fld_ScrWindow( void )
{
    fldActor_t *actor;
    fldWindow_t *win;
    s16 id;
    s16 mode;
    s32 i;

    mode = (s8)*fldMap.script++;
    id = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    if ( mode != 0 ) {
        win = &fldWindows[ABS( mode ) - 1];
        win->tileX = id;
        win->tileZ = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        win->w = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        win->h = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        win->x = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        win->y = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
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
            scriptWindows = 1;
            Fld_RedrawWindows( &fldLayers[1] );
        } else {
            scriptWindows = 0;
        }
    } else {
        if ( fldMap.header->windows != 0 ) {
            actor = Fld_GetActor( Fld_FindActor( id, 0 ) );
            i = ( fldLayers[1].flags >> 16 ) & 1;
            win = &fldWindows[i];
            win->tileX = actor->body.x / 16 - win->w / 2;
            win->tileZ = actor->body.z / 16 - win->h / 2;
            fldLayers[1].flags |= LAYERF_DRAWN;
            switch ( i ) {
            case 0:
                fldLayers[1].flags |= LAYERF_WINDOW0;
                actor->body.flags |= BODYF_HAS_WINDOW0;
                break;
            case 1:
                fldLayers[1].flags |= LAYERF_WINDOW1;
                actor->body.flags |= BODYF_HAS_WINDOW1;
                break;
            }
        }
        if ( fldLayers[1].flags & LAYERF_WINDOWS ) {
            Fld_RedrawWindows( &fldLayers[1] );
        }
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrTimer

Script command: starts the on-screen timer fldMap.timer (frames) at the minutes and
seconds after it, towards the minutes and seconds after those (timerEnd), counting up (timerStep
1, to the end of that second) or down (-1); the fifth value hides the tenths. Equal times
close the timer's panel
================
*/
s32 Fld_ScrTimer( void )
{
    s16 minutes;
    s16 seconds;
    s16 endMinutes;
    s16 endSeconds;
    s16 noTenths;
    s32 start;
    s32 end;

    minutes = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    seconds = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    endMinutes = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    endSeconds = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    noTenths = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    start = minutes * 3600 + seconds * 60;
    end = endMinutes * 3600 + endSeconds * 60;
    fldMap.timer = start;
    fldMap.timerEnd = end;
    fldMap.timerScript = noTenths;
    if ( start == end ) {
        fldMap.timerStep = 0;
        Menu_ClosePanel( &infoPanel );
    } else {
        if ( start < end ) {
            fldMap.timerStep = 1;
            fldMap.timerEnd = end + 59;
        }
        if ( fldMap.timerEnd < start ) {
            fldMap.timerStep = -1;
            // BUG (decision V): retail reloads timerEnd and stores it back unchanged here (lw, sw);
            // the statement that compiled to it is unknown (the up branch adds 59 to the end).
            // Not setVector or another SDK macro: retail stores only this one word, not the
            // words around it. EU (cdk) is exact with this line and 15 words off without it,
            // and `= end` is 3 words off in US and 9 in EU (lane 77): the original had a
            // statement here that stores timerEnd unchanged; its spelling is open
            // RULE-EXCEPTION: R17, decision V: EU proves a statement here; its spelling is open
            fldMap.timerEnd = fldMap.timerEnd;
        }
        if ( noTenths ) {
            Menu_OpenPanel( &infoPanel, &textPanelRects[4], PANELF_INSTANT );
        } else {
            Menu_OpenPanel( &infoPanel, &textPanelRects[5], PANELF_INSTANT );
        }
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrSound

Script command: the 24-bit id after it: with bit 23 set, kept (without that bit) in
breakSound; with bit 12, Snd_SetupSfxTables with its low 12 bits; else played with Snd_Play
================
*/
s32 Fld_ScrSound( void )
{
    s32 id;

    id = fldMap.script[0] | ( fldMap.script[1] << 8 ) | ( fldMap.script[2] << 16 );
    fldMap.script += 3;
    if ( id & 0x800000 ) {
        id &= ~0x800000;
        breakSound = id;
    } else if ( id & 0x1000 ) {
        Snd_SetupSfxTables( 3, id & 0xFFF );
    } else {
        Snd_Play( id );
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrMusic

Script command: Snd_PlayMusic with the 24-bit id after it, which also goes to fldMusic when
none of its bits 0xF3F000 are set
================
*/
s32 Fld_ScrMusic( void )
{
    s32 id;

    id = fldMap.script[0] | ( fldMap.script[1] << 8 ) | ( fldMap.script[2] << 16 );
    fldMap.script += 3;
    Snd_PlayMusic( id );
    if ( !( id & 0xF3F000 ) ) {
        fldMusic = id;
    }
    return SCR_NEXT;
}

/*
================
Fld_ScrVehicle

Script command on vehicle c's record gameState.vehicles[c] (the signed bytes after it: c, then
a state): a state of 0 or more takes the highest flight level, x, z (16-bit; -2 the leader's, z
-3 the leader's - 16) and a direction byte, each kept unless -1, and places the vehicle
(Fld_PlaceVehicle, while worldMode is set); the player gets off it first. State -2 clears
flag 0x2 of its actor, any other negative one puts the player on it
================
*/
s32 Fld_ScrVehicle( void )
{
    fldActor_t *actor;
    gameVehicle_t *rec;
    s16 c;
    s16 state;
    s16 b;
    s16 x;
    s16 z;
    s16 dir;

    c = (s8)*fldMap.script++;
    state = (s8)*fldMap.script++;
    if ( state >= 0 ) {
        b = (s8)*fldMap.script++;
        x = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        z = fldMap.script[0] | ( fldMap.script[1] << 8 );
        fldMap.script += 2;
        dir = (s8)*fldMap.script++;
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
            vehicleBoarded = 0;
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
        return SCR_NEXT;
    }
    if ( state == -2 ) {
        Fld_HideActor( Fld_FindVehicle( c ) - 1, BODYF_SHOWN );
        return SCR_NEXT;
    }
    gameState.player->vehicle = Fld_FindVehicle( c );
    actor = Fld_GetActor( gameState.player->vehicle - 1 );
    gameState.player->vehicleKind = actor->def->altAnim;
    Fld_HideActor( gameState.player->vehicle - 1, BODYF_SHOWN );
    Fld_PlaceParty( actor->body.x, actor->body.z, actor->body.facing );
    Fld_EnterLeaderRect( 0 );
    gameState.leader->body.speed = c != 2 ? leaderSpeed * 2 : leaderSpeed;
    vehicleBoarded = 1;
    return SCR_NEXT;
}

/*
================
Fld_ScrEnding

Script command: the end of the game; OPENING.EXE plays the ending movie (its third, WAEND)
================
*/
void Fld_ScrEnding( void )
{
    bootSettings->ending = 1;
    showEnding = 1;
    Sys_ExecOpening();
}

/*
================
Fld_ScrSetEntrance

Script command: the two 16-bit values and the signed byte after it become the entrance the Escape
spell warps to (gameState.entranceX, entranceZ and entranceDir; invented name, R7)
================
*/
s32 Fld_ScrSetEntrance( void )
{
    gameState.entranceX = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    gameState.entranceZ = fldMap.script[0] | ( fldMap.script[1] << 8 );
    fldMap.script += 2;
    gameState.entranceDir = (s8)*fldMap.script++;
    return SCR_NEXT;
}

/*
================
Fld_ScrNop

A script command that does nothing (invented name, R7)
================
*/
void Fld_ScrNop(void) {
}

/*
================
Fld_ScrRestart

Game_Restart (back to main's setjmp)
================
*/
void Fld_ScrRestart( void )
{
    Game_Restart();
}

/*
================
Fld_ScrAnimTile

Script command: Gfx_EnableClutAnim with the two bytes after it: a colour animation of the map and
whether it runs
================
*/
s32 Fld_ScrAnimTile( void )
{
    s32 i;
    s32 set;

    i = *fldMap.script++;
    set = *fldMap.script++;
    Gfx_EnableClutAnim( i, set );
    return SCR_NEXT;
}

/* ===== Script: starting scripts and the interpreter ===== */

/*
================
Fld_StartActorScript

Starts the map's script for actor kind kind, as actor (-1 for none), after clearing flags
0x1E0..0x1EA (not 0x1E3) and setting flag (unless negative). While a script runs the start
waits in pendingStartKinds (four at most); nothing while mapChange is set or the player's action is
of kind 9
================
*/
void Fld_StartActorScript( s32 kind, s32 flag, fldActor_t *actor )
{
    if ( mapChange != 0 ) {
        return;
    }
    if ( gameState.player->act.state != 0 && gameState.player->act.kind == TOOL_WATCH ) {
        return;
    }
    toolRequest = 0;
    if ( fldMap.script != NULL ) {
        if ( pendingStartCount < 4 ) {
            pendingStartKinds[pendingStartCount] = kind;
            pendingStartFlags[pendingStartCount] = flag;
            pendingStartActors[pendingStartCount] = actor;
            pendingStartCount++;
        }
        return;
    }
    scriptWindows = 0;
    runFlags |= RUNF_SCRIPT;
    Game_ClearFlag( 0x1E0 );
    Game_ClearFlag( 0x1E1 );
    Game_ClearFlag( 0x1E2 );
    Game_ClearFlag( 0x1E4 );
    Game_ClearFlag( 0x1E5 );
    Game_ClearFlag( 0x1E6 );
    Game_ClearFlag( 0x1E7 );
    Game_ClearFlag( 0x1E8 );
    Game_ClearFlag( 0x1E9 );
    Game_ClearFlag( 0x1EA );
    if ( flag >= 0 ) {
        Game_SetFlag( flag );
    }
    fldMap.script = Fld_MapPtr( (u8 *)fldMap.base + fldMap.kindScripts[kind] );
    fldMap.resumeOp = -1;
    if ( actor == (fldActor_t *)-1 ) {
        fldMap.actor = -1;
    } else {
        fldMap.actor = actor - Fld_GetActor( 0 );
    }
    keepPartyPlace = 0;
}

/*
================
Fld_StartCommonScript

Starts script i of commonScripts (not while mapChange is set): no command pending, runFlags
bit 1 set, and its number in scriptBlock.commonScript
================
*/
void Fld_StartCommonScript( s32 i )
{
    u8 *script;

    if ( mapChange == 0 ) {
        script = commonScripts[i];
        fldMap.resumeOp = -1;
        scriptWindows = 0;
        fldMap.actor = -1;
        keepPartyPlace = 0;
        scriptBlock.commonScript = i;
        runFlags |= RUNF_SCRIPT;
        fldMap.script = script;
    }
}

/*
================
Fld_StartMapScript

Starts the map's script i (fldMap.scripts), unless a script runs or the map has none
================
*/
void Fld_StartMapScript( s32 i )
{
    if ( fldMap.scripts != NULL && fldMap.script == NULL ) {
        scriptWindows = 0;
        runFlags |= RUNF_SCRIPT;
        fldMap.script = Fld_MapPtr( (u8 *)fldMap.base + fldMap.scripts[i] );
        fldMap.resumeOp = -1;
        fldMap.actor = -1;
        keepPartyPlace = 0;
    }
}

/*
================
Fld_StartTimerScript

Starts the map's script fldMap.timerScript, if it has one
================
*/
void Fld_StartTimerScript( void )
{
    if ( fldMap.timerScript != 0 ) {
        scriptWindows = 0;
        runFlags |= RUNF_SCRIPT;
        fldMap.script = Fld_MapPtr( (u8 *)fldMap.base + fldMap.timerScript );
        fldMap.resumeOp = -1;
        fldMap.actor = -1;
        keepPartyPlace = 0;
    }
}

/*
================
Fld_RunScript

The map's part of a frame, given the pad word. Counts the script timer fldMap.timer up (a
tick sound every 60 frames, Fld_StartTimerScript at its end); handles the actor the leader
touches (its script starts with Fld_StartActorScript: 0x1E5 with ACTF_TOUCH_SCRIPT, 0x1E1
for a chest or a loose item, else 0x1E0; an ACTF_LIFTABLE one is lifted, Fld_GrabActor) and the
one it stopped touching (0x1E6); then runs the script commands while RUNF_SCRIPT on.
Returns pad, without 0x20340000 once the script has ended
================
*/
s32 Fld_RunScript( s32 pad )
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
    gameState.player->effects = 0;
    if ( !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU | RUNF_SCRIPT ) ) ) {
        if ( fldMap.timerStep != 0
             && ( gameState.player->act.state == 0 || gameState.player->act.kind != TOOL_WATCH )
             && gameState.player->escape == 0 && !( gameState.leader->body.flags & BODYF_FALLING )
             && fldMap.timer >= 0 && fldMap.timer <= 215998 ) {
            fldMap.timer += fldMap.timerStep;
            if ( fldMap.timer % 60 == 0 && timerSound != 0 ) {
                Snd_Play( timerSound | 0x40000 );
            }
            if ( fldMap.timer == fldMap.timerEnd ) {
                fldMap.timerStep = 0;
                Fld_StartTimerScript();
            }
        }
        game = &gameState;
        pl = gameState.player;
        if ( gameState.leader->touched != 0 ) {
            actor = Fld_GetActor( gameState.leader->touched - 1 );
            ok = 1;
            if ( pl->vehicle != 0 && pl->vehicleKind == 2 && vehicleBoarded != 0
                 && ( !( actor->flags & ACTF_PLACE ) || actor->def->item < 0 ) ) {
                ok = 0;
            }
            // the test for a new actor under ACTF_ON_TOUCH is written in both branches: retail
            // jumps from the first into the one copy GCC keeps (cross-jumping)
            if ( ( pad & 0x200000 ) && pl->escape == 0 && pl->strips == 0 && pl->act.state == 0
                 && pl->knock.state == 0 && pl->jump == 0 && pl->bounce == 0
                 && pl->lift.actor == 0 && Fld_CountEffects( FLDFX_HANPAN ) == 0 && ok ) {
                if ( !( game->leader->touchedFlags & ACTF_ON_TOUCH ) ) {
                    touch = 1;
                    Fld_StopDash( &gameState );
                } else if ( game->leader->lastTouched == 0
                            || actor->def->kind
                                   != Fld_GetActor( game->leader->lastTouched - 1 )->def->kind ) {
                    touch = 1;
                }
            } else if ( pl->escape == 0 && pl->strips == 0
                        && ( game->leader->touchedFlags & ACTF_ON_TOUCH ) ) {
                if ( game->leader->lastTouched == 0
                     || actor->def->kind
                            != Fld_GetActor( game->leader->lastTouched - 1 )->def->kind ) {
                    touch = 1;
                }
            }
            if ( touch ) {
                bits = game->leader->touchedFlags;
                if ( bits & ACTF_LIFTABLE ) {
                    if ( pl->lift.actor == 0 ) {
                        Fld_GrabActor( game );
                        game->leader->body.speed = leaderSpeed;
                    }
                } else {
                    kind = actor->def->kind;
                    if ( kind != 0 ) {
                        // BUG: flag stays unset for an ACTF_LOOSE actor without an item
                        if ( bits & ACTF_TOUCH_SCRIPT ) {
                            scriptBlock.vars[15].n = -1;
                            flag = 0x1E5;
                        } else if ( bits & ( ACTF_CHEST | ACTF_LOOSE ) ) {
                            if ( actor->def->item >= 0 || ( bits & ACTF_CHEST ) ) {
                                scriptBlock.vars[12].n = actor->def->item;
                                flag = 0x1E1;
                            }
                        } else {
                            flag = 0x1E0;
                            if ( !( bits & ( ACTF_PASSABLE | ACTF_ON_TOUCH ) ) ) {
                                for ( i = 0; i < partySize; i++ ) {
                                    gameState.places[gameState.party.ids[i]].body.speed =
                                        leaderSpeed;
                                }
                            }
                        }
                        if ( fldMap.kindScripts[kind] >= 2 ) {
                            actor->held = 1;
                            Fld_StartActorScript( kind, flag, actor );
                        }
                        game->leader->lastTouched = game->leader->touched;
                    } else if ( worldMode != 0 && pl->vehicle == 0 ) {
                        pl->vehicle = game->leader->touched;
                        pl->vehicleKind = Fld_GetActor( pl->vehicle - 1 )->def->altAnim;
                        if ( pl->vehicleKind == 2 ) {
                            stepSound = 0x40002;
                        }
                        if ( pl->vehicleKind == 0 || pl->vehicleKind == 2 ) {
                            Fld_StartCommonScript( abs( pl->dir ) % 24 / 6 + 3 );
                        }
                        pl->invisible = 0;
                        pl->anim.flags &= ~4;
                        Fld_SetFootprints( 0 );
                        leaderShadow.r = leaderShadow.g = leaderShadow.b = 0x80;
                    }
                }
            }
        } else {
            if ( gameState.leader->lastTouched != 0 ) {
                gameState.leader->touched = gameState.leader->lastTouched;
                actor = Fld_GetActor( gameState.leader->lastTouched - 1 );
                if ( actor->flags & ACTF_TOUCH_SCRIPT ) {
                    kind = actor->def->kind;
                    scriptBlock.vars[15].n = -1;
                    Fld_StartActorScript( kind, 0x1E6, actor );
                }
            }
            game->leader->lastTouched = 0;
        }
    }
    if ( ( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) )
         && scriptBlock.battleScript == 0 ) {
        return pad;
    }
    if ( runFlags & RUNF_SCRIPT ) {
        do {
            op = fldMap.resumeOp;
            if ( op < 0 ) {
                if ( fldMap.loopDepth != 0
                     && fldMap.script == fldMap.loops[fldMap.loopDepth - 1].end ) {
                    fldMap.script = fldMap.loops[fldMap.loopDepth - 1].start;
                }
                op = *fldMap.script++;
            }
            fldMap.resumeOp = scriptCmds[op]( op, pad );
        } while ( fldMap.resumeOp == SCR_NEXT );
        if ( !( runFlags & RUNF_SCRIPT ) ) {
            pad &= 0xDFCBFFFF;
        }
    }
    return pad;
}

/* ===== Script: map offsets, expressions, variables and flags ===== */

/* The expression evaluator: an operator byte (exprOps) and its operands; the operands that
   name a variable take a new value with set > 0. The flag bits gameFlags */

/*
================
Fld_MapPtr

p, moved up 64 KiB when it lies below the buffer of resource -4
================
*/
u8 *Fld_MapPtr( u8 *p )
{
    if ( p < (u8 *)Sys_GetResource( -4 ) ) {
        p += 0x10000;
    }
    return p;
}

/*
================
Fld_ScrTarget

The map data at the 16-bit offset at p (low byte first)
================
*/
u8 *Fld_ScrTarget( u8 *p )
{
    return Fld_MapPtr( (u8 *)fldMap.base + ( p[0] | ( p[1] << 8 ) ) );
}

/*
================
Fld_ScrBranch

Past the 16-bit offset at p when cond is 0, else its target
================
*/
u8 *Fld_ScrBranch( u8 *p, s32 cond )
{
    if ( cond != 0 ) {
        return Fld_ScrTarget( p );
    }
    return p + 2;
}

/*
================
Fld_ScrEval

Evaluates the script expression at *cursor: runs the operator its first byte names
(exprOps), which reads its operands past it
================
*/
s32 Fld_ScrEval( u8 **cursor )
{
    return exprOps[*( *cursor )++]( cursor, 0 );
}

/*
================
Fld_ExprConst

Script operand: a 16-bit signed constant (low byte first)
================
*/
s32 Fld_ExprConst( u8 **cursor, s32 set )
{
    u8 *p;

    p = *cursor;
    *cursor = p + 2;
    return (s16)( p[0] | ( p[1] << 8 ) );
}

/*
================
Fld_ExprResult

Script variable scriptResult: set from the next expression when set > 0
================
*/
s32 Fld_ExprResult( u8 **cursor, s32 set )
{
    if ( set > 0 ) {
        scriptResult = Fld_ScrEval( cursor );
    }
    return scriptResult;
}

/*
================
Fld_ExprRand

Script operand: a random number
================
*/
s32 Fld_ExprRand( u8 **cursor, s32 set )
{
    return rand();
}

/*
================
Fld_ExprVar

Script operand: a variable of scriptBlock (a negative number n is variable n + 20); with set > 0
it first takes the value of the expression after it
================
*/
s32 Fld_ExprVar( u8 **cursor, s32 set )
{
    s32 i;

    i = Fld_ScrEval( cursor );
    if ( i < 0 ) {
        i += 20;
    }
    if ( set > 0 ) {
        scriptBlock.vars[i].n = Fld_ScrEval( cursor );
    }
    return scriptBlock.vars[i].n;
}

/*
================
Game_SetFlag

Sets flag i of gameFlags
================
*/
void Game_SetFlag( s32 i )
{
    gameFlags[i / 32] |= 1 << ( i % 32 );
}

/*
================
Game_ClearFlag

Clears flag i of gameFlags
================
*/
void Game_ClearFlag( s32 i )
{
    gameFlags[i / 32] &= ~( 1 << ( i % 32 ) );
}

INCLUDE_ASM("asm/main/nonmatchings/fld_script", Game_TestFlag);
#ifdef NON_MATCHING
/*
================
Game_TestFlag

Flag i of gameFlags: -1 when set, else 0

NON_MATCHING (exact, parked): byte-exact only with the single-use locals word and bit, which
keep GCC from folding the test into (word >> r) & 1; its siblings Game_SetFlag and
Game_ClearFlag match only without them. A temp that steers codegen (Section F), so open
Sweep 2 (2026-12-02): an if with return -1 / return 0, a ?:, the plain -( ( ... ) != 0 ), and a word
or a bit local alone all fold into the shift (850..1190 against 0); only both locals keep the and
Reviewed 2026-12-12: still parked; EU@cdk is 1 word off with these locals (counterpart ratio 0.70)
Lane 79: the EU counterpart is right (neighbours map 1:1, DC0/E04/E90 exact; the 0.70 is cdk's
branch for the != 0). EU's one word: it sets up gameFlags's address before the sll; the same with
?:, a bit = *word & mask local or gameFlags + i / 32 (an if/return: EU 19 words), so still parked
Lane 106: word = gameFlags then word += i / 32 (US 8, EU 7), word as a value local (US 3, EU 5),
bit declared first, u32 bit: none better than EU 1 word, so still parked
================
*/
s32 Game_TestFlag( s32 i )
{
    s32 *word;
    s32 bit;

    word = &gameFlags[i / 32];
    bit = 1 << ( i % 32 );
    return -( ( *word & bit ) != 0 );
}
#endif

/*
================
Fld_ExprFlag

Script variable: flag n of gameFlags (-1 and -2: the current actor's two flag ids), set or
cleared from the next expression when set > 0; flags from 0x500 on read as 0
================
*/
s32 Fld_ExprFlag( u8 **cursor, s32 set )
{
    s32 n;
    s32 value;

    n = Fld_ScrEval( cursor );
    if ( n == -1 ) {
        n = Fld_GetActor( Fld_ScrGetActor() )->def->showFlag;
    } else if ( n == -2 ) {
        n = Fld_GetActor( Fld_ScrGetActor() )->def->hideFlag;
    }
    if ( set > 0 ) {
        value = Fld_ScrEval( cursor );
    }
    if ( (u32)n < 0x500 ) {
        if ( set > 0 ) {
            if ( value != 0 ) {
                Game_SetFlag( n );
            } else {
                Game_ClearFlag( n );
            }
        }
        return Game_TestFlag( n );
    }
    return 0;
}

/*
================
Fld_ExprAddr

Script operand: the address of the map data at a 16-bit offset
================
*/
s32 Fld_ExprAddr( u8 **cursor, s32 set )
{
    u8 *p;

    p = *cursor;
    *cursor = p + 2;
    return (s32)Fld_MapPtr( (u8 *)fldMap.base + ( p[0] | ( p[1] << 8 ) ) );
}

/*
================
Fld_ExprPartySize

The party size partySize
================
*/
s16 Fld_ExprPartySize( void )
{
    return partySize;
}

/*
================
Fld_ExprGella

Script variable gameState.gella: set from the next expression when set > 0
================
*/
s32 Fld_ExprGella( u8 **cursor, s32 set )
{
    if ( set > 0 ) {
        gameState.gella = Fld_ScrEval( cursor );
    }
    return gameState.gella;
}

/*
================
Fld_ExprParty

Script variable: party slot n (set <= 0). With set > 0, n = -1 adds the character of the next
expression to the party at the leader's place (-1 when the party is full or has it), and
n = -2 takes it out (-1 when it was not in the party); the leader's record and
Fld_SetLeader follow the new first slot
================
*/
s32 Fld_ExprParty( u8 **cursor, s32 set )
{
    s32 id;
    s32 x;
    s32 z;
    s32 dir;
    s32 i;
    s32 j;
    s32 ch;

    id = Fld_ScrEval( cursor );
    if ( set > 0 ) {
        if ( id == -1 ) {
            id = Fld_ScrEval( cursor );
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
                            gameState.partyRoles[gameState.party.ids[j]] = 1;
                        }
                        for ( ch = 0; ch < 3; ch++ ) {
                            if ( Game_FindInParty( ch ) == 0 && gameState.partyRoles[ch] != 0 ) {
                                gameState.party.ids[partySize++] = ch;
                                gameState.places[ch].body.x = x;
                                gameState.places[ch].body.z = z;
                                gameState.places[ch].body.dir = dir;
                            }
                        }
                        gameState.partyRoles[gameState.party.ids[0]] = 2;
                    }
                }
            }
        } else if ( id == -2 ) {
            id = Fld_ScrEval( cursor );
            for ( i = 0; i < partySize; i++ ) {
                if ( gameState.party.ids[i] == id ) {
                    for ( j = i; j < partySize - 1; j++ ) {
                        gameState.party.ids[j] = gameState.party.ids[j + 1];
                    }
                    gameState.party.ids[j] = -1;
                    gameState.partyRoles[id] = 0;
                    if ( --partySize == 1 ) {
                        gameState.partyRoles[gameState.party.ids[0]] = 0;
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
Fld_ExprLevel

Script variable: level of character n (level), set from the next expression when set > 0
================
*/
s32 Fld_ExprLevel( u8 **cursor, s32 set )
{
    s32 n;

    n = Fld_ScrEval( cursor );
    if ( set > 0 ) {
        gameState.chars[n].level = Fld_ScrEval( cursor );
    }
    return gameState.chars[n].level;
}

/*
================
Fld_ExprExp

Script variable: exp of character n, set from the next expression when set > 0
================
*/
s32 Fld_ExprExp( u8 **cursor, s32 set )
{
    s32 n;

    n = Fld_ScrEval( cursor );
    if ( set > 0 ) {
        gameState.chars[n].exp = Fld_ScrEval( cursor );
    }
    return gameState.chars[n].exp;
}

/*
================
Fld_ExprCharFlags

Script variable: states of character n, set from the next expression when set > 0
================
*/
s32 Fld_ExprCharFlags( u8 **cursor, s32 set )
{
    s32 n;

    n = Fld_ScrEval( cursor );
    if ( set > 0 ) {
        gameState.chars[n].states = Fld_ScrEval( cursor );
    }
    return gameState.chars[n].states;
}

/*
================
Game_ChangeItem

The entry list gameState.items for the scripts: n 0 asks whether entry id is held (-1 when
it is, else 0); n > 0 adds one (up to 99 with the ones equipped, or into a free slot), n < 0
takes one away. 0 when that was done, else -1
================
*/
s32 Game_ChangeItem( s32 id, s32 n )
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
Fld_ExprItem

Script variable: whether the entry named by the next expression is held (Game_ChangeItem). With
set, that expression is followed by an entry id: one of it is added, or taken away when the
first value was -2
================
*/
s32 Fld_ExprItem( u8 **cursor, s32 set )
{
    s32 value;

    value = Fld_ScrEval( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        return Game_ChangeItem( Fld_ScrEval( cursor ), set );
    }
    return Game_ChangeItem( value, 0 );
}

/*
================
Fld_ExprSpell

Script variable: whether character 2's list gameState.spells holds the entry named by the
next expression (-1 when it does). With set, that expression is followed by an entry id: it
is added into a free place (0xFF), or taken out when the first value was -2
================
*/
s32 Fld_ExprSpell( u8 **cursor, s32 set )
{
    s32 result;
    s32 value;
    s32 i;

    value = Fld_ScrEval( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        // RULE-EXCEPTION: R30, retail keeps the first value and the entry id in one register
        // (a2)
        value = Fld_ScrEval( cursor );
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
Fld_ExprArm

Script variable: whether character 0's list gameState.arms holds the entry named by the
next expression (-1 when it does). With set, that expression is followed by an entry id: it
is added into a free place (0xFF), its bullets from armDefs, or taken out when the first
value was -2
================
*/
s32 Fld_ExprArm( u8 **cursor, s32 set )
{
    s32 result;
    s32 value;
    s32 i;

    value = Fld_ScrEval( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        // RULE-EXCEPTION: R30, retail keeps the first value and the entry id in one register
        // (a2), as in Fld_ExprSpell
        value = Fld_ScrEval( cursor );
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
Fld_ExprFastDraw

Script variable: whether character 1's list gameState.fastDraws holds the entry named by the
next expression (-1 when it does). With set, that expression is followed by an entry id: it
is added into a free place (0xFF) with its fastDrawDefs count, or taken out when the first value
was -2
================
*/
s32 Fld_ExprFastDraw( u8 **cursor, s32 set )
{
    s32 value;
    s32 result;
    s32 i;

    value = Fld_ScrEval( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        // RULE-EXCEPTION: R30, retail keeps the first value and the entry id in one register
        // (a1); a separate id local moves 18 words
        value = Fld_ScrEval( cursor );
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
Fld_ExprTool

Script variable: whether a character holds tool id (the next expression; tools, 0xFF for an
empty place), -1 when one does. With set, that expression is followed by the tool: it is given
to its owner (character id / 4) in a free place, or taken away when the first value was -2
(the others move up, and tool with them); 0 once done, else -1
================
*/
s32 Fld_ExprTool( u8 **cursor, s32 set )
{
    gameChar_t *ch;
    s32 id;
    s32 result;
    s32 i;
    s32 j;
    s32 k;

    id = Fld_ScrEval( cursor );
    if ( set != 0 ) {
        if ( id == -2 ) {
            set = -set;
        }
        id = Fld_ScrEval( cursor );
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
Fld_ExprEq

Script operator: a == b (-1 for true)
================
*/
s32 Fld_ExprEq( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return -( a == b );
}

/*
================
Fld_ExprNe

Script operator: a != b (-1 for true)
================
*/
s32 Fld_ExprNe( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return -( a != b );
}

/*
================
Fld_ExprGt

Script operator: a > b (-1 for true)
================
*/
s32 Fld_ExprGt( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return -( a > b );
}

/*
================
Fld_ExprGe

Script operator: a >= b (-1 for true)
================
*/
s32 Fld_ExprGe( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return -( a >= b );
}

/*
================
Fld_ExprLt

Script operator: a < b (-1 for true)
================
*/
s32 Fld_ExprLt( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return -( a < b );
}

/*
================
Fld_ExprLe

Script operator: a <= b (-1 for true)
================
*/
s32 Fld_ExprLe( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return -( a <= b );
}

/*
================
Fld_ExprAnd

Script operator: a & b
================
*/
s32 Fld_ExprAnd( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a & b;
}

/*
================
Fld_ExprOr

Script operator: a | b
================
*/
s32 Fld_ExprOr( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a | b;
}

/*
================
Fld_ExprXor

Script operator: a ^ b
================
*/
s32 Fld_ExprXor( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a ^ b;
}

/*
================
Fld_ExprNot

Script operator: !a (1 for true, unlike the comparisons)
================
*/
s32 Fld_ExprNot( u8 **cursor, s32 set )
{
    return Fld_ScrEval( cursor ) == 0;
}

/*
================
Fld_ExprAdd

Script operator: a + b
================
*/
s32 Fld_ExprAdd( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a + b;
}

/*
================
Fld_ExprSub

Script operator: a - b
================
*/
s32 Fld_ExprSub( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a - b;
}

/*
================
Fld_ExprMul

Script operator: a * b
================
*/
s32 Fld_ExprMul( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a * b;
}

/*
================
Fld_ExprDiv

Script operator: a / b
================
*/
s32 Fld_ExprDiv( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a / b;
}

/*
================
Fld_ExprMod

Script operator: a % b
================
*/
s32 Fld_ExprMod( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a % b;
}

/*
================
Fld_ScrEvalSet

Evaluates the script expression at *cursor like Fld_ScrEval, passing set to its operator
================
*/
s32 Fld_ScrEvalSet( u8 **cursor, s32 set )
{
    return exprOps[*( *cursor )++]( cursor, set );
}
