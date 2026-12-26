// enemies.c -- where the fighters of a battle are in the picture, how much HP they have and what the monsters are weak against, for
// port/sys/hpbars.c. Monsters and party are the same to it: units of the game with a model each
//
// Everything here only reads. The place of a figure is that of the picture the game has just put together: Btl_DrawObjs has left the
// camera's view of each in btlObjViews.
//
// The middle of a figure is where the game puts the numbers of a hit (btlObj_t.anchor). How tall it is, the game knows only roughly
// (btlUnit_t.height is for its effects, and never more than 250). So the height comes from the model itself: the highest corner near that
// middle. A tail, a wing or a spear beside the body does not count. It is measured once, when the battle has begun and the monster stands
// still; from then on the bar does not follow each breath. Somebody of the party can be on the knees by then (few HP) or in the middle of a blow
// (a save state): that is measured once more when they stand.
#include "common.h"
#include "main/main.h"
#include "main/btl_local.h"
#include "main/btl_main.h"
#include "main/btl_menu.h"
#include "main/btl_unit.h"
#include "sides.h"
#include "../include/enemies.h"
#include "../include/lower.h"

#define NEAR_MIDDLE     0.5f            // of the model's reach to the side
#define BREATH          6               // so far a head moves while somebody stands and waits; one of the party is about 100 high
#define PARTY_WAITS     0               // the number of the animation in which one of the party stands and waits

typedef struct {
    s32     kind;                       // of the figure it was measured for, and 1; 0: nothing yet
    s32     hasStood;                   // it stood upright then
    float   top;                        // in the model. Up is less, as in the game
    s32     part;                       // that this corner belongs to: the head, or a hat
    s32     partAt[3];                  // where the part was then, in the model
    float   size;
} shape_t;

#define PARTY_KINDS     0x100           // their fighter_t.kind begins behind those of the monsters

static shape_t  shapes[FIGHTERS_MOST];

/* ===== The model ===== */

// Calls look for every corner of the model as it stands: how far from its middle to the side, squared, and how far down.
static void EachCorner( s32 id, void (*look)( float across2, float y, s32 part, shape_t *shape ), shape_t *shape )
{
    const btlMesh_t *mesh = &btlObjs[id].mesh;
    const SVECTOR   *middle = &btlObjs[id].anchor;
    const u_long    *cursor = (const u_long *)( mesh->data + 0xC );
    s32             groups = *cursor++, group, blocks, count, i, k;

    for ( group = 0; group < groups; group++ ) {
        const MATRIX    *part = &btlCtx->partMatrices[id][group];

        for ( blocks = *cursor++; blocks > 0; blocks-- ) {
            const btlMeshBlock_t    *block = (const btlMeshBlock_t *)( mesh->data + *cursor++ );
            s32                     size = ( block->kind & 0xF ) == 0xA ? sizeof( btlMeshGT3_t ) : sizeof( btlMeshG3_t );

            if ( ( btlCtx->partFlags[id][group] & 1 ) || ( ( block->kind & 0xF ) != 0xA && ( block->kind & 0xF ) != 0xE ) ) {
                continue;
            }
            for ( count = 1; count <= block->count; count++ ) {
                const u_long *corners = (const u_long *)( (const u8 *)( block + 1 ) + count * size ) - 3;   // the last words of a record

                for ( i = 0; i < 3; i++ ) {
                    const s16   *from = (const s16 *)( mesh->verts + corners[i] );
                    float       at[3];

                    for ( k = 0; k < 3; k++ ) {
                        at[k] = ( part->m[k][0] * from[0] + part->m[k][1] * from[1] + part->m[k][2] * from[2] ) / 4096.0f + part->t[k];
                    }
                    at[0] -= middle->vx;
                    at[2] -= middle->vz;
                    look( at[0] * at[0] + at[2] * at[2], at[1], group, shape );
                }
            }
        }
    }
}

static float    reach2, low;            // while a model is measured: how far it goes to the side, squared, and down

static void LookReach( float across2, float y, s32 part, shape_t *shape )
{
    (void)part;
    (void)shape;
    reach2 = across2 > reach2 ? across2 : reach2;
    low = y > low ? y : low;
}

static void LookTop( float across2, float y, s32 part, shape_t *shape )
{
    if ( across2 <= reach2 * NEAR_MIDDLE * NEAR_MIDDLE && y < shape->top ) {
        shape->top = y;
        shape->part = part;
    }
}

static s32 IsUpright( const btlUnit_t *unit )
{
    const btlObjAnim_t *anim = &btlObjs[unit->objId].anim;

    return !unit->chr || ( anim->next == PARTY_WAITS && anim->loaded == PARTY_WAITS );
}

static const shape_t *ShapeOf( const btlUnit_t *unit, s32 kind )
{
    shape_t *shape = &shapes[unit->objId];
    s32     across, k;

    if ( shape->kind != kind + 1 || ( !shape->hasStood && IsUpright( unit ) ) ) {
        shape->kind = kind + 1;
        shape->hasStood = IsUpright( unit );
        shape->top = btlObjs[unit->objId].anchor.vy;
        reach2 = low = 0;
        EachCorner( unit->objId, LookReach, shape );
        shape->part = 0;
        EachCorner( unit->objId, LookTop, shape );
        for ( k = 0; k < 3; k++ ) {
            shape->partAt[k] = btlCtx->partMatrices[unit->objId][shape->part].t[k];
        }
        across = 2 * SquareRoot0( reach2 );
        shape->size = low - shape->top > across ? low - shape->top : across;
    }
    return shape;
}

// How far the head is from where it was when the shape was measured, without the breathing. In a plain attack of the party the game moves only the
// shadow along: the leap is in the animation. And who has few HP goes down on a knee.
static void HeadStep( const btlUnit_t *unit, const shape_t *shape, float step[3] )
{
    float   far = 0;
    s32     k;

    for ( k = 0; k < 3; k++ ) {
        step[k] = btlCtx->partMatrices[unit->objId][shape->part].t[k] - shape->partAt[k];
        far += step[k] * step[k];
    }
    far = SquareRoot0( far );
    for ( k = 0; k < 3; k++ ) {
        step[k] = far > BREATH ? step[k] * ( far - BREATH ) / far : 0;
    }
}

/* ===== The fighters ===== */

// Not while the monsters come, and not when the party has won, runs away or is beaten.
static s32 IsFighting( void )
{
    if ( !( runFlags & RUNF_BATTLE ) || btlLoadState != -1 ) {
        return 0;
    }
    switch ( btlCtx->state ) {
    case BTL_STATE_ENCOUNTER:
    case BTL_STATE_INPUT:
    case BTL_STATE_RUN_FAILED:
    case BTL_STATE_TURN:
    case BTL_STATE_NEXT_UNIT:
    case BTL_STATE_PARTY_ACT:
    case BTL_STATE_MONSTER_ACT:
    case BTL_STATE_ACTED:
    case BTL_STATE_TURN_END:
        return 1;
    }
    return 0;
}

static void ReadPlace( const btlUnit_t *unit, fighter_t *to )
{
    const btlObj_t  *obj = &btlObjs[unit->objId];
    const MATRIX    *turn = &btlObjViews[unit->objId].matrix;
    const long      *place = btlObjViews[unit->objId].cam.t;
    const shape_t   *shape;
    float           at[3], over[3], step[3] = { 0, 0, 0 };
    s32             k;

    if ( !( obj->flags & OBJF_LIVE ) || ( obj->flags & OBJF_HIDDEN ) || obj->depth <= 0 || obj->view.scale.vy <= 0 ) {
        return;
    }
    shape = ShapeOf( unit, to->kind );
    if ( to->isParty ) {
        HeadStep( unit, shape, step );
    }
    over[0] = obj->anchor.vx + step[0];
    over[1] = shape->top + step[1];
    over[2] = obj->anchor.vz + step[2];
    for ( k = 0; k < 3; k++ ) {
        at[k] = place[k] + ( turn->m[k][0] * over[0] + turn->m[k][1] * over[1] + turn->m[k][2] * over[2] ) / 4096;
    }
    if ( at[2] < btlCtx->projDist / 2 ) {
        return;                         // too close for the geometry unit as well
    }
    to->isSeen = 1;
    to->x = btlCtx->offsetX + at[0] * btlCtx->projDist / at[2];
    to->y = btlCtx->offsetY + at[1] * btlCtx->projDist / at[2];
    to->bodyY = obj->screen.xy.vy;
    to->size = shape->size * obj->view.scale.vy / 4096;
}

// The elements that hit it double, as Btl_ElementFactor reckons for a blow with that element alone: of what it finds, the last one counts, and that
// is never the weakness when it is resisted, void or absorbed as well. The game works the four out anew after each command, so a state that
// changes them (Eraser) is in them. Its lowest bit is no element of a blow (elementNames has "Mind" there) and no monster has it.
int Enemies_WeakTo( const void *of )
{
    const btlUnit_t *unit = of;

    return ( unit->weakElements & ~( unit->resistElements | unit->nullElements | unit->absorbElements ) ) >> 1;
}

static void ReadParty( fighter_t to[PARTY_MOST] )
{
    const btlGroup_t    *party = &btlCtx->groups.group[GROUP_PARTY];
    s32                 i;

    for ( i = 0; i < party->count; i++ ) {
        btlUnit_t   *unit = &party->unit[party->ids[i]];
        fighter_t   *member = &to[unit->objId];

        member->isThere = member->isParty = 1;
        member->kind = PARTY_KINDS + unit->slot;
        member->hp = unit->hp;
        member->maxHp = unit->maxHp;
        // From when the last number has gone and the fall begins, as with a monster. A blow that kills sets the state before it is seen.
        member->hasFallen = unit->hp <= 0 && Btl_TestBit( unit->stateBits, UST_DOWN ) && !( unit->handler == UNITH_DOWN && unit->step == 0 );
        if ( !member->hasFallen ) {
            ReadPlace( unit, member );
        }
    }
}

int Enemies_Read( fighter_t to[FIGHTERS_MOST] )
{
    const btlGroups_t   *groups;
    s32                 i, j;

    memset( to, 0, FIGHTERS_MOST * sizeof( *to ) );
    if ( !IsFighting() ) {
        return 0;
    }
    ReadParty( to );
    groups = &btlCtx->groups;
    for ( i = 0; i < groups->count; i++ ) {
        const btlGroup_t *group = &groups->group[groups->ids[i]];

        for ( j = 0; j < group->count; j++ ) {
            const btlUnit_t *unit = &group->unit[group->ids[j]];
            fighter_t       *enemy = &to[unit->objId];

            if ( unit->handler == UNITH_DOWN && unit->step > 0 ) {
                continue;               // beaten: its last number has gone, and it falls
            }
            enemy->isThere = 1;
            enemy->kind = unit->def->name;
            enemy->isBoss = ( unit->def->flags & MONF_BOSS ) != 0;
            enemy->weak = Enemies_WeakTo( unit );
            enemy->hp = unit->hp;
            enemy->maxHp = unit->maxHp;
            ReadPlace( unit, enemy );
        }
    }
    return 1;
}

/* ===== What lies over them ===== */

static cover_t *AddCover( cover_t *to, const cover_t *end, s32 x, s32 y, s32 w, s32 h )
{
    if ( to < end && w > 0 && h > 0 ) {
        to->x0 = x;
        to->y0 = y;
        to->x1 = to->x0 + w;
        to->y1 = to->y0 + h;
        to++;
    }
    return to;
}

static cover_t *AddWindow( cover_t *to, const cover_t *end, const RECT *rect, s32 shift )
{
    return AddCover( to, end, gameSettings.screenX + rect->x + shift, gameSettings.screenY + rect->y, rect->w, rect->h );
}

// The number of a hit, as Btl_DrawNums draws it: a row of digits about the middle of a figure, smaller when it is far away.
static cover_t *AddNumber( cover_t *to, const cover_t *end, const btlNum_t *num, s32 offset )
{
    const btlObj_t  *obj = &btlObjs[num->objId];
    s32             left = 0, right = 0, scale, i;

    if ( num->state == 0 || num->kind < BTLNUM_DAMAGE || num->kind > BTLNUM_MISS || num->count == 0 || obj->depth <= 0 ) {
        return to;
    }
    for ( i = 0; i < num->count; i++ ) {
        left = i == 0 || num->x[i] < left ? num->x[i] : left;
        right = i == 0 || num->x[i] + num->rects[i].w > right ? num->x[i] + num->rects[i].w : right;
    }
    scale = 0x4000 / obj->depth;
    scale = ( scale < 0x40 ? 0x40 : scale > 0x80 ? 0x80 : scale ) * num->grow / 16;
    return AddCover( to, end, obj->screen.xy.vx + left * scale / 64 - 1, obj->screen.xy.vy + num->y[0] * scale / 64 + offset - 1,
                     ( right - left ) * scale / 64 + 2, num->rects[0].h * scale / 64 + 2 );
}

// The arrows at the enemies that the player points at (Btl_DrawTargetCursor): 9 dots wide, in the middle of a sprite of 16.
static cover_t *AddArrows( cover_t *to, const cover_t *end )
{
    const SPRT *sprite;

    for ( sprite = nextSprt - sprtCount; sprite < nextSprt; sprite++ ) {
        if ( sprite->clut == GetClut( 0x3D0, 0x109 ) && sprite->v0 == 0xA0 && sprite->u0 >= 0xA0 && sprite->w == 16 ) {
            to = AddCover( to, end, sprite->x0 + 3, sprite->y0, 11, 16 );
        }
    }
    return to;
}

int Enemies_Covers( cover_t to[COVERS_MOST], int beside )
{
    const cover_t   *end = to + COVERS_MOST;
    cover_t         *next = to;
    s32             i;

    for ( i = 0; i < windowCount; i++ ) {
        const menuPanel_t *panel = &windowList[i]->panel;

        if ( ( windowList[i]->flags & WINF_SHOWN ) && panel->state != PANEL_CLOSED && !( lowerTakes & TAKES_BATTLE ) ) {
            next = AddWindow( next, end, &panel->rect, Windows_ShiftOf( panel, -beside, PICTURE_W + beside ) );
        }
    }
    for ( i = 0; i < spriteCount && !( lowerTakes & TAKES_BATTLE ); i++ ) {       // the ring of commands
        const menuSprite_t *sprite = spriteList[i];

        if ( sprite && ( sprite->flags & SPRF_SHOWN ) && !( sprite->flags & SPRF_NO_ICON ) ) {
            next = AddCover( next, end, gameSettings.screenX + sprite->x, gameSettings.screenY + sprite->y, sprite->w, sprite->h );
        }
    }
    for ( i = 0; i < 11; i++ ) {
        next = AddNumber( next, end, &btlCtx->nums[i], numOffsets[i] );
    }
    next = AddArrows( next, end );
    if ( btlMsgBox.state ) {
        next = AddWindow( next, end, &btlMsgBox.panel.rect, 0 );
    }
    if ( btlStatusBox.state && !( lowerTakes & TAKES_BATTLE ) ) {
        next = AddWindow( next, end, &btlStatusBox.panel.rect, 0 );
    }
    return next - to;
}

// The game's own tile over the picture (Gfx_RunFades): a Guardian's white flash, or a scene that goes dark.
void Enemies_Fade( fade_t *to )
{
    to->how = screenFade.mode && ( screenFade.abr == 1 || screenFade.abr == 2 ) ? screenFade.abr : 0;
    to->colour[0] = screenFade.r;
    to->colour[1] = screenFade.g;
    to->colour[2] = screenFade.b;
}

/* ===== The spell Analyze ===== */

#define ANALYZE         20              // in spellNames
#define ANALYZE_TOLD    37              // Btl_RunAnalyzeSpell (src/cdef08): its message with the HP is there from this step on,
#define ANALYZE_ALL     39              // and the last one, with the weakness, from this one

// Of a boss the spell tells nothing: "HP ?????/?????", "Weakness: ????".
int Enemies_Analyzed( void )
{
    const btlGroup_t    *party = &btlCtx->groups.group[GROUP_PARTY];
    s32                 j;

    for ( j = 0; IsFighting() && j < party->count; j++ ) {
        const btlUnit_t *unit = &party->unit[party->ids[j]];

        if ( unit->handler == UNITH_RUN_SKILL && unit->slot == CHAR_CECILIA && unit->cmd->kind == CMD_SKILL && unit->cmd->action == ANALYZE
             && unit->step >= ANALYZE_TOLD && unit->step < ANALYZE_ALL ) {
            const btlMonster_t *target = btlCtx->groups.group[unit->cmd->targetGroup].unit[unit->cmd->targetSlot].def;

            return target->flags & MONF_BOSS ? -1 : target->name;
        }
    }
    return -1;
}

void Enemies_Forget( void )
{
    memset( shapes, 0, sizeof( shapes ) );
}
