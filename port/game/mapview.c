// mapview.c -- what a map can be drawn from: the room the party is in, its tiles, its doors, and the leader's place
//
// It only reads. Everything is in the console's memory already: the tables that the game itself walks by.
//
// A room is one of the map's rectangles: the game's camera stops at its edges, so it is what the player takes for a room.
// A house in a town is an "area": when the party goes in, the game puts its tiles over the town's. Then the house is the room.
//
// Doors are not marked as such. Most are actors without a picture that lie on the ground, and the script that starts when
// the leader steps on one has a "GoTo" somewhere. So the scripts are read here, without running them (reports/mapdata.md has
// the commands). Whether a door is locked, or leads elsewhere later in the story, only running them would tell.
#include "common.h"
#include "main/main.h"
#include "../include/mapview.h"
#include "mapscript.h"
#include "treasure.h"

#define MIN( a, b )     ( ( a ) < ( b ) ? ( a ) : ( b ) )
#define ACTION_SELECT   8                           // of padActionMasks: read by menus and the tools for finding faults only
#define PAD_SELECT      0x100

/* ===== The map ===== */

static s32 IsGoTo( s32 op, u8 *operands, void *place )
{
    *(u8 **)place = operands;
    return op == OP_GOTO;
}

// The place that the first GoTo of a script names, on any way the script can take. NULL when there is none.
static u8 *FindGoTo( s32 offset )
{
    u8 *place;

    return offset && Script_Look( offset, IsGoTo, &place ) ? place : NULL;
}

static void AddDoors( mapView_t *view )
{
    s32 i;

    view->doorCount = 0;
    for ( i = 0; i < actorCount && view->doorCount < VIEW_DOORS; i++ ) {
        fldActor_t  *actor = &fldActors[i];
        fldBody_t   *body = &actor->body;
        viewDoor_t  *door = &view->doors[view->doorCount];
        u8          *place;

        if ( !( actor->flags & ACTF_ON_TOUCH ) || ( actor->flags & ACTF_LOOSE ) || !( body->flags & BODYF_SHOWN )
             || ( body->flags & BODYF_NO_TOUCH ) || actor->def == NULL ) {
            continue;
        }
        place = FindGoTo( fldMap.kindScripts[actor->def->kind] );
        if ( place == NULL ) {
            continue;
        }
        door->x = body->x + body->centreX;
        door->z = body->z + body->centreZ;
        door->w = body->width;
        door->h = body->depth;
        door->height = body->layer;
        door->map = place[0] < 0x80 ? place[0] : -1;
        door->toX = place[1] | place[2] << 8;
        door->toZ = place[3] | place[4] << 8;
        door->area = place[0] == 0xFD || place[0] == 0xFE ? (s8)place[6] : -1;
        view->doorCount++;
    }
}

// Nothing says "this is a person". But only people and animals turn to where they go or to whom they talk with. Those who always
// look the same way (a guard, a king on his throne) have their picture among the people's (100 to 199), and stand on ground
// of a person's size; signs, wagons and machines among them do not. Looked through for all actors of all maps (port/README.md).
#define NO_PERSON   ( ACTF_PASSABLE | ACTF_PUSHABLE | ACTF_LIFTABLE | ACTF_PROJECTED | ACTF_PLACE | ACTF_VEHICLE | ACTF_CHEST | ACTF_LOOSE )

static s32 IsPerson( const fldActor_t *actor )
{
    const fldBody_t *body = &actor->body;

    if ( ( actor->flags & NO_PERSON ) || body->width <= 0 ) {
        return 0;
    }
    if ( body->dir >= 0 && body->facing >= 0 ) {
        return 1;
    }
    return actor->def->anim >= 100 && actor->def->anim < 200 && body->depth >= 16 && !( actor->flags & ACTF_NO_TURN )
           && ( ( actor->flags & ACTF_STOPS_AT_ACTORS ) || body->width == 16 );
}

static void AddMark( mapView_t *view, s32 actor, markKind_t kind )
{
    const fldBody_t *body = &fldActors[actor].body;
    viewMark_t      *mark = &view->marks[view->markCount];

    if ( view->markCount < VIEW_MARKS ) {
        mark->x = body->x + body->centreX;
        mark->z = body->z + body->centreZ;
        mark->height = body->layer;
        mark->kind = kind;
        mark->actor = actor;
        view->markCount++;
    }
}

static void AddMarks( mapView_t *view )
{
    s32 i;

    view->markCount = 0;
    for ( i = 0; i < actorCount; i++ ) {
        const fldActor_t *actor = &fldActors[i];

        if ( !( actor->body.flags & BODYF_SHOWN ) || ( actor->body.flags & ( BODYF_UNDER_AREA | BODYF_LEAVING_AREA | BODYF_FALLING ) )
             || actor->def == NULL ) {
            continue;
        }
        if ( Treasure_IsHidden( actor ) ) {         // most have no picture: they lie in a pot or on a shelf that has one
            AddMark( view, i, MARK_HIDDEN );
        }
        if ( Treasure_HasFastDraw( actor ) ) {
            AddMark( view, i, MARK_FASTDRAW );
            continue;
        }
        if ( actor->def->anim < 0 ) {
            continue;                               // a place that starts a script
        }
        if ( IsPerson( actor ) ) {
            AddMark( view, i, MARK_PERSON );
        } else if ( Treasure_IsChest( actor ) ) {
            AddMark( view, i, Treasure_IsOpen( actor ) ? MARK_OPEN_CHEST : MARK_CHEST );
        }
    }
}

// Layer i as the room has it: the second one may show another part of the map over the first (Fld_SetupLayer).
static void ReadLayer( viewLayer_t *to, s32 i, const mapRect_t *room )
{
    const fldLayer_t    *from = &fldLayers[i];
    s32                 place = room->setup >> i * 4 & 0xF;

    to->isDrawn = i < fldLayerCount && place != 0;
    to->order = place - 1;
    to->moves = from != gameState.player->layer
                && ( room->parallax != 0 || room->driftX != 0 || room->driftY != 0 || room->wrapX != 0 || room->wrapY != 0 );
    to->cols = from->cols;
    to->rows = from->rows;
    to->shiftX = i ? room->partX - room->x0 : 0;
    to->shiftZ = i ? room->partZ - room->z0 : 0;
    to->cells = from->cells;
    to->pictures = (const viewPicture_t *)from->tiles;
    to->attrs = (const unsigned *)from->attrs;
    to->count = from->tileCount;
}

static void ReadRoom( viewRoom_t *to, const mapRect_t *from )
{
    to->x0 = from->x0;
    to->z0 = from->z0;
    to->x1 = from->x1 & 0xF000 ? ( from->x1 & 0xFFF ) + from->x0 : from->x1;
    to->z1 = from->z1 & 0xF000 ? ( from->z1 & 0xFFF ) + from->z0 : from->z1;
}

// The game looks through 64 records, but a map has fewer, and nothing says how many: behind them comes the next of the map's tables.
// What lies there, read as a room, can be thousands of tiles wide.
static s32 CountRooms( void )
{
    const u8    *from = (const u8 *)fldMap.rects, *end = from + VIEW_ROOMS * sizeof( mapRect_t );
    const void  *const others[] = { fldMap.areas, fldMap.tileAnims, fldMap.images, fldMap.actorDefs, fldMap.kindScripts,
                                    fldMap.rectScripts, fldMap.scripts, fldMap.soundBanks, fldMap.sounds, fldMap.header };
    s32         i;

    for ( i = 0; i < sizeof( others ) / sizeof( *others ); i++ ) {
        const u8 *other = others[i];

        if ( other > from && other < end ) {
            end = other;
        }
    }
    return ( end - from ) / sizeof( mapRect_t );
}

// Whether it lies on the map: only then anything is drawn or looked up in it.
static s32 IsOnMap( const viewRoom_t *room )
{
    return room->x0 >= 0 && room->z0 >= 0 && room->x1 > room->x0 && room->z1 > room->z0 && room->x1 <= fldLayers[0].cols
           && room->z1 <= fldLayers[0].rows && room->x1 - room->x0 <= VIEW_TILES && room->z1 - room->z0 <= VIEW_TILES;
}

static void ReadRooms( mapView_t *view )
{
    static const viewRoom_t none;
    s32                     count = CountRooms(), i;

    for ( i = 0; i < VIEW_ROOMS; i++ ) {
        view->rooms[i] = none;
        if ( i < count ) {
            ReadRoom( &view->rooms[i], &fldMap.rects[i] );
            if ( worldMode ) {                      // its one room is larger than the world
                view->rooms[i].x1 = MIN( view->rooms[i].x1, fldLayers[0].cols );
                view->rooms[i].z1 = MIN( view->rooms[i].z1, fldLayers[0].rows );
            }
            if ( !IsOnMap( &view->rooms[i] ) ) {
                view->rooms[i] = none;
            }
        }
    }
}

void MapView_ReadLayers( mapView_t *view, int room )
{
    ReadLayer( &view->layers[0], 0, &fldMap.rects[room] );
    ReadLayer( &view->layers[1], 1, &fldMap.rects[room] );
}

// Only while the party walks about: no menu, script, battle, fade or part of a scene, and the picture shows the field as it is.
int MapView_IsShown( void )
{
    return !( runFlags & ( RUNF_TEXTBOX | RUNF_SCRIPT | RUNF_MENU | RUNF_FIELD_HELD | RUNF_WIPE | RUNF_SCREEN | RUNF_BATTLE
                           | RUNF_DEBUG_VIEW ) )
           && startState == 0 && mapChange == 0 && gameState.leader != NULL && gameState.player != NULL
           && fldMap.rects != NULL && fldLayers[0].cells != NULL && ( gameState.leader->body.flags & BODYF_IN_VIEW )
           && viewClip.state == VIEWCLIP_OFF && !Gfx_IsFading();
}

// The leader dashes, or slides on: from the momentum the game gives them on slippery ground and to a vehicle that flies.
int MapView_IsLeaderSliding( void )
{
    return MapView_IsShown() && ( gameState.player->dash.state != 0 || Fld_AnyMomentum() );
}

// The step startState has reached when the choice has been made: a menu for loading that the player leaves again does not come to it.
#define START_CHOSEN    3

// The buffer has the save before the game puts it in place (Game_RestoreSave).
const unsigned char *MapView_StartedWith( int *isStarting )
{
    *isStarting = startState >= START_CHOSEN;
    return *isStarting && startChoice == START_LOAD ? (const unsigned char *)workBuffer : NULL;
}

// Where UT0.OVR's Card_Save puts them (saveData_t).
#define SAVED_FLAGS     0x1938
#define SAVED_SCRIPT    0x19D8

int MapView_IsSaveOfNow( const unsigned char *data )
{
    return !memcmp( data + SAVED_FLAGS, gameFlags, sizeof( gameFlags ) )
           && !memcmp( data + SAVED_SCRIPT, &scriptBlock, sizeof( scriptBlock ) );
}

// The field has no use for Select, but "Controller Config." can give it one.
int MapView_IsSelectFree( void )
{
    s32 i;

    for ( i = 0; i < sizeof( padActionMasks ) / sizeof( *padActionMasks ); i++ ) {
        if ( i != ACTION_SELECT && ( ( padActionMasks[i][0] | padActionMasks[i][1] ) & PAD_SELECT ) ) {
            return 0;
        }
    }
    return 1;
}

static s32 AreaNow( void )
{
    return areaGlow > 0 && nextArea >= 0 ? nextArea : currentArea;
}

int MapView_ReadPlace( viewPlace_t *place )
{
    const fldBody_t *body;

    if ( ( runFlags & ( RUNF_WIPE | RUNF_BATTLE | RUNF_SCREEN | RUNF_DEBUG_VIEW ) ) || startState != 0 || mapChange != 0
         || gameState.leader == NULL || gameState.player == NULL || fldMap.rects == NULL ) {
        return 0;
    }
    body = &gameState.leader->body;
    if ( !( body->flags & BODYF_IN_VIEW ) ) {
        return 0;
    }
    place->map = gameState.map;
    place->room = worldMode ? -1 : currentRect;
    place->area = AreaNow();
    place->x = body->x + body->centreX;
    place->z = body->z + body->centreZ;
    return 1;
}

void MapView_Read( mapView_t *view )
{
    fldBody_t   *body = &gameState.leader->body;
    s32         i;

    view->map = gameState.map;
    view->room = currentRect;
    view->area = AreaNow();
    view->world = worldMode;
    ReadRooms( view );
    view->bounds = view->rooms[currentRect];
    if ( view->area >= 0 ) {
        const mapArea_t *area = &fldMap.areas[view->area];

        view->bounds.x0 = area->toX;
        view->bounds.z0 = area->toZ;
        view->bounds.x1 = area->toX + area->x1 - area->x0 + 1;
        view->bounds.z1 = area->toZ + area->z1 - area->z0 + 1;
        if ( !IsOnMap( &view->bounds ) ) {
            view->bounds = view->rooms[currentRect];
        }
    }
    view->leaderX = body->x + body->centreX;
    view->leaderZ = body->z + body->centreZ;
    view->seen.x0 = gameState.player->layer->scrollX >> 4;
    view->seen.z0 = gameState.player->layer->scrollY >> 4;
    view->seen.x1 = ( gameState.player->layer->scrollX + viewW + 15 ) >> 4;
    view->seen.z1 = ( gameState.player->layer->scrollY + viewH + 15 ) >> 4;
    view->direction = gameState.player->dir / 3 & 7;
    view->height = worldMode ? 0 : body->layer;
    view->leaderStands = body->y == 0 && !( body->flags & BODYF_FALLING );
    MapView_ReadLayers( view, currentRect );
    AddDoors( view );
    AddMarks( view );
}

/* ===== The world ===== */

#define TELEPORT_PLACES 15
#define NAMED_MAPS      128

int MapView_HasMagicMap( void )
{
    return Game_CountItem( ITEM_MAGIC_MAP ) != 0;
}

const char *MapView_PlaceName( int map )
{
    return map >= 0 && map < NAMED_MAPS && placeNames[map] != NULL ? placeNames[map] : "";
}

// The towns the party has been in: the spell Teleport can bring it there, and the Magic Map has a dot for each.
int MapView_ReadKnown( int *maps, int most )
{
    s32 count = 0, i;

    for ( i = 0; i < TELEPORT_PLACES && count < most; i++ ) {
        if ( Game_TestFlag( FLAG_TELEPORT + i ) ) {
            maps[count++] = teleportPlaces[i].map;
        }
    }
    return count;
}

// The places are actors without a picture of their own. When the leader stands in one, the game shows its name (Fld_DrawPlaceName).
int MapView_ReadTowns( viewTown_t *towns, int most )
{
    s32 count = 0, i;

    for ( i = 0; i < actorCount && count < most; i++ ) {
        const fldActor_t    *actor = &fldActors[i];
        const fldBody_t     *body = &actor->body;

        if ( !( actor->flags & ACTF_PLACE ) || !( body->flags & BODYF_SHOWN ) || actor->def == NULL
             || !MapView_PlaceName( actor->def->altAnim )[0] ) {
            continue;
        }
        towns[count].x = body->x + body->centreX;
        towns[count].z = body->z + body->centreZ;
        towns[count].map = actor->def->altAnim;
        towns[count++].isKnown = 0;
    }
    return count;
}
