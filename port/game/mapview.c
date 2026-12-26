// mapview.c -- what a map can be drawn from: the room the party is in, its tiles, its doors, and the leader's place
//
// It only reads. Everything is in the console's memory already: the tables that the game itself walks by.
//
// A room is one of the map's rectangles: the game's camera stops at its edges, so it is what the player takes for a room.
// A house in a town is an "area", tiles at the side of the map: when the party goes in, the game puts them over the town's, with all that
// is in the house, and takes them away again when the party goes out. Here each house stays where its tiles are: what is over the town
// is told as if it were there, and the town as it is without the house (see "Houses" below).
//
// Doors are not marked as such. Most are actors without a picture that lie on the ground, and the script that starts when
// the leader steps on one has a "GoTo" somewhere. So the scripts are read here, without running them (reports/mapdata.md has
// the commands). Whether a door is locked, or leads elsewhere later in the story, only running them would tell.
#include "common.h"
#include "main/main.h"
#include "../include/mapview.h"
#include "mapscript.h"
#include "mapplaces.h"
#include "services.h"
#include "treasure.h"
#include "../sys/modwords.h"
#include "state.h"

#define MIN( a, b )     ( ( a ) < ( b ) ? ( a ) : ( b ) )
#define MOST_TILES      0x1000                      // no map is as wide
#define ACTORS          328                         // that the game has room for

/* ===== The map ===== */

// The first byte of a GoTo: a map, or one of these. The first two have the area as their last byte, -1: out of it. The third one leads nowhere: it
// puts an area's tiles into the map for good.
#define GOTO_MAPS       0x80
#define GOTO_AREA       0xFD
#define GOTO_AREA_2     0xFE
#define GOTO_COPY       0xFC

static s32 IsGoTo( s32 op, u8 *operands, void *place )
{
    *(u8 **)place = operands;
    return op == OP_GOTO && operands[0] != GOTO_COPY;
}

// The place that the first GoTo of a script names, on any way the script can take. NULL when there is none.
static u8 *FindGoTo( s32 offset )
{
    u8 *place;

    return offset && Script_Look( offset, IsGoTo, &place ) ? place : NULL;
}

/* ===== Rooms ===== */

static void ReadRoom( viewRoom_t *to, const mapRect_t *from )
{
    to->x0 = from->x0;
    to->z0 = from->z0;
    to->x1 = from->x1 & 0xF000 ? ( from->x1 & 0xFFF ) + from->x0 : from->x1;
    to->z1 = from->z1 & 0xF000 ? ( from->z1 & 0xFFF ) + from->z0 : from->z1;
}

// The tables of the map that is looked at (Script_Use): the party's nearly always.
static const mapRect_t *Rects( void )
{
    return Script_Table( MAP_RECTS );
}

static const mapArea_t *Areas( void )
{
    return Script_Table( MAP_AREAS );
}

// The game looks through 64 records, but a map has fewer, and nothing says how many. What lies behind them, read as a room, can be
// thousands of tiles wide.
static s32 CountRooms( void )
{
    return Script_CountTable( MAP_RECTS, sizeof( mapRect_t ), VIEW_RECTS );
}

// Whether it lies on the map: only then anything is drawn or looked up in it. How large a map on the disc is, is among its packed tiles.
static s32 IsOnMap( const viewRoom_t *room )
{
    s32 cols = Script_IsOther() ? MOST_TILES : fldLayers[0].cols, rows = Script_IsOther() ? MOST_TILES : fldLayers[0].rows;

    return room->x0 >= 0 && room->z0 >= 0 && room->x1 > room->x0 && room->z1 > room->z0 && room->x1 <= cols
           && room->z1 <= rows && room->x1 - room->x0 <= VIEW_TILES && room->z1 - room->z0 <= VIEW_TILES;
}

static s32 AreApart( const viewRoom_t *a, const viewRoom_t *b )
{
    return a->x1 <= b->x0 || b->x1 <= a->x0 || a->z1 <= b->z0 || b->z1 <= a->z0;
}

/* ===== Houses ===== */

// Not every area is a house. Some are another look of the same room, which only a scene or a tool brings: map 40 has a dark one with eight,
// for the lamps that are lit. A house has a door that leads into it, and one of its own that leads out or to its other floor.
#define LEADS_TO_AREA   0x80000000u

static s32 MarkArea( s32 op, u8 *operands, void *areas )
{
    s32 area = (s8)operands[6];

    if ( op == OP_GOTO && ( operands[0] == GOTO_AREA || operands[0] == GOTO_AREA_2 ) ) {
        *(u32 *)areas |= LEADS_TO_AREA | ( area >= 0 && area < VIEW_AREAS ? 1u << area : 0 );
    }
    return 0;
}

static viewRoom_t HouseRoom( s32 area )
{
    const mapArea_t *of = &Areas()[area];

    return (viewRoom_t){ of->x0, of->z0, of->x1 + 1, of->z1 + 1 };
}

static s32 IsIn( viewRoom_t room, s32 x, s32 z )
{
    return x >= room.x0 * 16 && x < room.x1 * 16 && z >= room.z0 * 16 && z < room.z1 * 16;
}

// From a place in an area as it lies over the town to the one where its tiles are, in dots.
static s32 HomeX( s32 area )
{
    return area < 0 ? 0 : ( Areas()[area].x0 - Areas()[area].toX ) * 16;
}

static s32 HomeZ( s32 area )
{
    return area < 0 ? 0 : ( Areas()[area].z0 - Areas()[area].toZ ) * 16;
}

// The one that counts from the moment on that it begins to come into view.
static s32 AreaNow( void )
{
    return areaGlow > 0 && nextArea >= 0 ? nextArea : currentArea;
}

// The area in which an actor is that lies over the town now, or -1. One that the party leaves has the other flag for a moment.
static s32 AreaOver( const fldBody_t *body )
{
    return body->flags & BODYF_IN_AREA ? AreaNow() : body->flags & BODYF_LEAVING_AREA ? leavingArea : -1;
}

// Of a door at home in one of the areas that among has a bit for: which. The door out of a house lies at the lower edge of its tiles or just
// below, and there the next house can begin.
static s32 AreaOfDoor( s32 x, s32 z, u32 among )
{
    s32 up, i;

    for ( up = 16; up >= 0; up -= 16 ) {
        for ( i = 0; i < VIEW_AREAS; i++ ) {
            if ( ( among >> i & 1 ) && IsIn( HouseRoom( i ), x, z - up ) ) {
                return i;
            }
        }
    }
    return -1;
}

// It is none when its tiles are a part of a room, or not on the map.
static s32 CanBeShown( s32 area )
{
    viewRoom_t  house = HouseRoom( area ), room;
    s32         count = CountRooms(), i;

    for ( i = 0; i < count; i++ ) {
        ReadRoom( &room, &Rects()[i] );
        if ( IsOnMap( &room ) && !AreApart( &house, &room ) ) {
            return 0;
        }
    }
    return IsOnMap( &house );
}

// An actor that brings the leader elsewhere when he touches it.
static s32 IsDoor( const fldActor_t *actor )
{
    return ( actor->flags & ACTF_ON_TOUCH ) && !( actor->flags & ACTF_LOOSE ) && ( actor->body.flags & BODYF_SHOWN )
           && !( actor->body.flags & ( BODYF_CARRIED | BODYF_FALLING | BODYF_SCRIPTED ) ) && actor->def != NULL;
}

// The first room that has this place, or -1.
s32 MapView_RoomAt( s32 x, s32 z )
{
    s32 count = CountRooms(), i;

    for ( i = 0; i < count; i++ ) {
        viewRoom_t room;

        ReadRoom( &room, &Rects()[i] );
        if ( IsOnMap( &room ) && IsIn( room, x, z ) ) {
            return i;
        }
    }
    return -1;
}

// The room it is placed in: the town.
static s32 TownOf( s32 area )
{
    return MapView_RoomAt( Areas()[area].toX * 16, Areas()[area].toZ * 16 );
}

// The door into a house is in a room or in another house that can be entered. In map 4 (and its later looks) three have theirs in an area
// that is another look of a quarter of the town, and no script puts that into the map: they are left over, with what lies in them.
static u32 leftOver;

u32 MapView_AreasBehind( s32 kind )
{
    u32 areas = 0;

    if ( Script_OfKind( kind ) ) {
        Script_Look( Script_OfKind( kind ), MarkArea, &areas );
    }
    return areas;
}

u32 MapView_FindHouses( const houseDoor_t *doors, s32 doorCount, u32 *left )
{
    s32 count = Script_CountTable( MAP_AREAS, sizeof( mapArea_t ), VIEW_AREAS ), i;
    u32 leadsTo[VIEW_AREAS] = { 0 }, ledTo = 0, hasDoor = 0, all = 0, found = 0, before;

    for ( i = 0; i < count; i++ ) {
        all |= CanBeShown( i ) << i;
    }
    for ( i = 0; i < doorCount && all; i++ ) {
        const houseDoor_t   *door = &doors[i];
        s32                 at = AreaOfDoor( door->x, door->z, all );

        ledTo |= door->areas;
        if ( door->areas && at >= 0 ) {
            hasDoor |= 1u << at;
            leadsTo[at] |= door->areas;
        } else if ( MapView_RoomAt( door->x, door->z ) >= 0 ) {
            found |= door->areas;
        }
    }
    do {
        before = found;
        for ( i = 0; i < count; i++ ) {
            found |= found >> i & 1 ? leadsTo[i] : 0;
        }
    } while ( found != before );
    *left = all & ledTo & hasDoor & ~found;
    return all & found & hasDoor;
}

s32 MapView_IsInAreas( s32 x, s32 z, u32 areas )
{
    return areas && AreaOfDoor( x, z, areas ) >= 0;
}

static u32 FindHouses( void )
{
    static houseDoor_t  doors[ACTORS];
    STATE_OUT( "used at once", doors );
    s32                 count = 0, i;

    for ( i = 0; i < actorCount && i < ACTORS; i++ ) {
        const fldActor_t    *actor = &fldActors[i];
        const fldBody_t     *body = &actor->body;
        s32                 over = AreaOver( body );

        if ( IsDoor( actor ) ) {
            doors[count].x = body->x + body->centreX + HomeX( over );
            doors[count].z = body->z + body->centreZ + HomeZ( over );
            doors[count++].areas = MapView_AreasBehind( actor->def->kind );
        }
    }
    return MapView_FindHouses( doors, count, &leftOver );
}

// Changes when the map does, and when a door comes, goes or gets another place.
static u32 DoorsNow( void )
{
    u32 sum = gameState.map * 31 + actorCount;
    s32 i;

    for ( i = 0; i < actorCount; i++ ) {
        const fldBody_t *body = &fldActors[i].body;
        s32             over = AreaOver( body );

        if ( IsDoor( &fldActors[i] ) ) {
            sum = sum * 31 + body->x + HomeX( over );
            sum = sum * 31 + body->z + HomeZ( over );
        }
    }
    return sum;
}

// A bit for each area of the map that is a house. They are asked for many times in a frame, and seldom change.
static u32 Houses( void )
{
    static u32  houses, doors, frame;
    STATE_PART( 1, houses, doors, frame );
    static void *base;
    STATE_CONSOLE( 1, base );
    u32         now;

    if ( frame == frameTimer.vsyncs && base == fldMap.base ) {
        return houses;
    }
    frame = frameTimer.vsyncs;
    now = fldMap.areas != NULL ? DoorsNow() : 0;
    if ( doors != now || base != fldMap.base ) {
        doors = now;
        base = fldMap.base;
        houses = fldMap.areas != NULL ? FindHouses() : 0;
    }
    return houses;
}

s32 MapView_IsLeftOver( const fldActor_t *actor )
{
    const fldBody_t *body = &actor->body;

    return Houses() && MapView_IsInAreas( body->x + body->centreX, body->z + body->centreZ, leftOver );
}

static s32 IsHouse( s32 area )
{
    return area >= 0 && area < VIEW_AREAS && ( Houses() >> area & 1 );
}

// The house whose tiles lie over the town's, or -1.
static s32 HouseLaid( void )
{
    return IsHouse( AreaNow() ) ? AreaNow() : -1;
}

// The house the party is in, or -1. When it goes down into the cellar, which is a room, the house stays where it is.
static s32 HouseNow( void )
{
    return HouseLaid() >= 0 && TownOf( HouseLaid() ) == currentRect ? HouseLaid() : -1;
}

static s32 HouseOver( const fldBody_t *body )
{
    return IsHouse( AreaOver( body ) ) ? AreaOver( body ) : -1;
}

// The middle of a body, in the town or at home in its house.
static s32 PlaceX( const fldBody_t *body )
{
    return body->x + body->centreX + HomeX( HouseOver( body ) );
}

static s32 PlaceZ( const fldBody_t *body )
{
    return body->z + body->centreZ + HomeZ( HouseOver( body ) );
}

/* ===== Doors and marks ===== */

// Where a door leads that goes into a house, out of it or to its other floor: when it does not say so the leader stays where he is, and
// the other tiles come under him. The door of a house is a part of it.
static void SetHouseDoor( viewDoor_t *door, s32 to )
{
    s32 from = AreaOfDoor( door->x, door->z, Houses() );

    if ( door->toX == 0 && door->toZ == 0 ) {
        door->toX = door->x - HomeX( from );
        door->toZ = door->z - HomeZ( from );
    }
    if ( IsHouse( to ) ) {
        door->toX += HomeX( to );
        door->toZ += HomeZ( to );
    }
    if ( from >= 0 ) {
        door->z = MIN( door->z, HouseRoom( from ).z1 * 16 - door->h / 2 - 1 );
    }
}

// From a cellar the stairs lead to a place in the town. But there the house still lies from which the party went down.
static void SetStairs( const mapView_t *view, viewDoor_t *door )
{
    s32 from = MapView_RoomAt( door->x, door->z ), i;

    if ( from < 0 || door->map >= 0 ) {
        return;
    }
    for ( i = 0; i < view->doorCount; i++ ) {
        const viewDoor_t    *down = &view->doors[i];
        s32                 house = down->map < 0 && MapView_RoomAt( down->toX, down->toZ ) == from ? AreaOfDoor( down->x, down->z, Houses() ) : -1;

        if ( house >= 0 && TownOf( house ) != from
             && AreaOfDoor( door->toX + HomeX( house ), door->toZ + HomeZ( house ), 1u << house ) == house ) {
            door->toX += HomeX( house );
            door->toZ += HomeZ( house );
            return;
        }
    }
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

        place = IsDoor( actor ) ? FindGoTo( Script_OfKind( actor->def->kind ) ) : NULL;
        if ( place == NULL ) {
            continue;
        }
        door->x = PlaceX( body );
        door->z = PlaceZ( body );
        door->w = body->width;
        door->h = body->depth;
        door->height = body->layer;
        door->map = place[0] < GOTO_MAPS ? place[0] : -1;
        door->toX = place[1] | place[2] << 8;
        door->toZ = place[3] | place[4] << 8;
        if ( place[0] == GOTO_AREA || place[0] == GOTO_AREA_2 ) {
            SetHouseDoor( door, (s8)place[6] );
        }
        view->doorCount++;
    }
    for ( i = 0; i < view->doorCount; i++ ) {
        SetStairs( view, &view->doors[i] );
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
        mark->x = PlaceX( body );
        mark->z = PlaceZ( body );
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

        if ( !( actor->body.flags & BODYF_SHOWN ) || ( actor->body.flags & BODYF_FALLING ) || actor->def == NULL
             || MapView_IsLeftOver( actor ) ) {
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

// Layer i as the room has it: the second one may show another part of the map over the first (Fld_SetupLayer). In a house, that is the part it
// shows over the house's place in the town.
static void ReadLayer( viewLayer_t *to, s32 i, const mapRect_t *room, s32 house )
{
    const fldLayer_t    *from = &fldLayers[i];
    s32                 place = room->setup >> i * 4 & 0xF, isWalked = from == gameState.player->layer, now = HouseLaid();

    to->isDrawn = i < fldLayerCount && place != 0;
    to->order = place - 1;
    to->moves = !isWalked
                && ( room->parallax != 0 || room->driftX != 0 || room->driftY != 0 || room->wrapX != 0 || room->wrapY != 0 );
    to->cols = from->cols;
    to->rows = from->rows;
    to->shiftX = i ? room->partX - room->x0 : 0;
    to->shiftZ = i ? room->partZ - room->z0 : 0;
    if ( house >= 0 && !isWalked ) {
        to->shiftX -= HomeX( house ) / 16;
        to->shiftZ -= HomeZ( house ) / 16;
    }
    to->under = NULL;
    if ( now >= 0 && from->cells == gameState.player->layer->cells ) {
        const mapArea_t *area = &Areas()[now];

        to->under = (const u16 *)lzRing;                // where the game keeps them (Fld_SaveAreaTiles)
        to->underX = area->toX;
        to->underZ = area->toZ;
        to->underCols = area->x1 - area->x0 + 1;
        to->underRows = area->z1 - area->z0 + 1;
    }
    to->cells = from->cells;
    to->pictures = (const viewPicture_t *)from->tiles;
    to->attrs = (const unsigned *)from->attrs;
    to->count = from->tileCount;
}

static void ReadRooms( mapView_t *view )
{
    static const viewRoom_t none;
    s32                     count = CountRooms(), i;

    for ( i = 0; i < VIEW_RECTS; i++ ) {
        view->rooms[i] = none;
        if ( i < count ) {
            ReadRoom( &view->rooms[i], &Rects()[i] );
            if ( worldMode ) {                      // its one room is larger than the world
                view->rooms[i].x1 = MIN( view->rooms[i].x1, fldLayers[0].cols );
                view->rooms[i].z1 = MIN( view->rooms[i].z1, fldLayers[0].rows );
            }
            if ( !IsOnMap( &view->rooms[i] ) ) {
                view->rooms[i] = none;
            }
        }
    }
    for ( i = 0; i < VIEW_AREAS; i++ ) {
        view->rooms[VIEW_RECTS + i] = IsHouse( i ) ? HouseRoom( i ) : none;
    }
}

void MapView_ReadLayers( mapView_t *view, int room )
{
    s32 house = room >= VIEW_RECTS ? room - VIEW_RECTS : -1, rect = house < 0 ? room : TownOf( house );

    if ( rect < 0 ) {
        rect = currentRect;
    }
    ReadLayer( &view->layers[0], 0, &Rects()[rect], house );
    ReadLayer( &view->layers[1], 1, &Rects()[rect], house );
}

// Where it is dark, the game draws only the part of the field around the leader that a candle or a lamp lights (Gfx_AddDrawArea).
int MapView_IsDark( void )
{
    return viewClip.state != VIEWCLIP_OFF;
}

// Only while the party walks about: no menu, script, battle, fade or part of a scene, and the picture shows the field, in the dark
// a part of it.
int MapView_IsShown( void )
{
    return !( runFlags & ( RUNF_TEXTBOX | RUNF_SCRIPT | RUNF_MENU | RUNF_FIELD_HELD | RUNF_WIPE | RUNF_SCREEN | RUNF_BATTLE
                           | RUNF_DEBUG_VIEW ) )
           && startState == 0 && mapChange == 0 && gameState.leader != NULL && gameState.player != NULL
           && fldMap.rects != NULL && fldLayers[0].cells != NULL && ( gameState.leader->body.flags & BODYF_IN_VIEW )
           && !Gfx_IsFading();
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

int MapView_ReadPlace( viewPlace_t *place )
{
    const fldBody_t *body;
    s32             house;

    if ( ( runFlags & ( RUNF_WIPE | RUNF_BATTLE | RUNF_SCREEN | RUNF_DEBUG_VIEW ) ) || startState != 0 || mapChange != 0
         || gameState.leader == NULL || gameState.player == NULL || fldMap.rects == NULL ) {
        return 0;
    }
    body = &gameState.leader->body;
    if ( !( body->flags & BODYF_IN_VIEW ) ) {
        return 0;
    }
    house = HouseNow();
    place->map = gameState.map;
    place->room = worldMode ? -1 : house >= 0 ? VIEW_RECTS + house : currentRect;
    place->x = body->x + body->centreX + HomeX( house );
    place->z = body->z + body->centreZ + HomeZ( house );
    return 1;
}

// What the game keeps of a step that is no whole dot (Fld_MoveActor, Fld_MoveLeader); z the other way round.
void MapView_ReadPart( int actor, int *x, int *z )
{
    const fldBody_t *body = actor < 0 ? &gameState.leader->body : &fldActors[actor].body;

    *x = body->fracX % 4096;
    *z = -( body->fracZ % 4096 );
}

int MapView_LeaderDirection( void )
{
    return gameState.player->dir / 3 & 7;
}

// The tiles in the picture. In the dark: the lit ones, as Gfx_AddDrawArea places its window.
static viewRoom_t TilesInPicture( s32 homeX, s32 homeZ )
{
    const fldLayer_t    *layer = gameState.player->layer;
    const SVECTOR       *at = &gameState.player->anim.pos;
    s32                 left = 0, top = 0, w = viewW, h = viewH;
    viewRoom_t          tiles;

    if ( MapView_IsDark() ) {
        w = MIN( viewClip.w, viewW );
        h = MIN( viewClip.h, viewH );
        left = at->vx + ( viewW - w ) / 2;
        top = at->vy - 16 + ( viewH - h ) / 2;
    }
    tiles.x0 = ( layer->scrollX + homeX + left ) >> 4;
    tiles.z0 = ( layer->scrollY + homeZ + top ) >> 4;
    tiles.x1 = ( layer->scrollX + homeX + left + w + 15 ) >> 4;
    tiles.z1 = ( layer->scrollY + homeZ + top + h + 15 ) >> 4;
    return tiles;
}

void MapView_Read( mapView_t *view )
{
    const fldBody_t     *body = &gameState.leader->body;
    s32                 house = HouseNow(), homeX = HomeX( house ), homeZ = HomeZ( house );

    view->map = gameState.map;
    view->world = worldMode;
    ReadRooms( view );
    view->room = house >= 0 ? VIEW_RECTS + house : currentRect;
    view->bounds = view->rooms[view->room];
    view->leaderX = body->x + body->centreX + homeX;
    view->leaderZ = body->z + body->centreZ + homeZ;
    view->dark = MapView_IsDark();
    view->seen = TilesInPicture( homeX, homeZ );
    view->direction = MapView_LeaderDirection();
    view->height = worldMode ? 0 : body->layer;
    view->leaderStands = body->y == 0 && !( body->flags & BODYF_FALLING );
    MapView_ReadLayers( view, view->room );
    AddDoors( view );
    AddMarks( view );
}

/* ===== What the people have to offer ===== */

// Whoever runs a shop is marked where he stands, and so is each door that has to be gone through to get there: that of the house in the town,
// and in the house the one to the next floor. So a door is asked two things: whether the way from outside comes to that person
// only through the room it is in, and whether it leads there without going back. Outside is where the ways to the world are. Every town has that
// in one piece; and what the towns have on another map (Adlehyde's castle) is only a place to save.
typedef struct {
    u32 bits[( VIEW_ROOMS + 31 ) / 32];
} rooms_t;

static s32 HasRoom( const rooms_t *rooms, s32 room )
{
    return rooms->bits[room / 32] >> room % 32 & 1;
}

static void AddRoom( rooms_t *rooms, s32 room )
{
    rooms->bits[room / 32] |= 1u << room % 32;
}

static s32 RoomOf( const mapView_t *view, s32 x, s32 z )
{
    s32 i;

    for ( i = 0; i < VIEW_ROOMS; i++ ) {
        if ( IsIn( view->rooms[i], x, z ) ) {
            return i;
        }
    }
    return -1;
}

typedef struct {
    s32 from, to;                                   // rooms, or -1: to another map
} way_t;

// The rooms that one gets to from those in from, without those in without.
static rooms_t Reach( const way_t *ways, s32 count, rooms_t from, const rooms_t *without )
{
    s32 isMore = 1, i;

    while ( isMore ) {
        isMore = 0;
        for ( i = 0; i < count; i++ ) {
            if ( ways[i].from >= 0 && ways[i].to >= 0 && HasRoom( &from, ways[i].from ) && !HasRoom( &from, ways[i].to )
                 && !HasRoom( without, ways[i].to ) ) {
                AddRoom( &from, ways[i].to );
                isMore = 1;
            }
        }
    }
    return from;
}

static void AddServiceDoors( mapView_t *view )
{
    static way_t    ways[VIEW_DOORS];
    STATE_OUT( "used at once", ways );
    rooms_t         outside = { { 0 } };
    s32             persons = view->serviceCount, hasWorld = 0, isTown = 0, i, k;

    for ( i = 0; i < persons; i++ ) {
        isTown |= view->services[i].service != SERVICE_SAVE;
    }
    if ( !isTown ) {
        return;                                     // in a cave the way to a place to save is the way through the cave
    }
    for ( i = 0; i < view->doorCount; i++ ) {
        const viewDoor_t *door = &view->doors[i];

        ways[i].from = RoomOf( view, door->x, door->z );
        ways[i].to = door->map < 0 ? RoomOf( view, door->toX, door->toZ ) : -1;
        hasWorld |= door->map == 0 || door->map == 1;
    }
    for ( i = 0; i < view->doorCount; i++ ) {
        if ( ways[i].from >= 0 && ( view->doors[i].map == 0 || view->doors[i].map == 1 || ( !hasWorld && view->doors[i].map > 1 ) ) ) {
            AddRoom( &outside, ways[i].from );
        }
    }
    for ( i = 0; i < view->doorCount; i++ ) {
        const viewDoor_t    *door = &view->doors[i];
        rooms_t             behind = { { 0 } }, without = outside, around = { { 0 } }, own = { { 0 } };
        s32                 from = ways[i].from, to = ways[i].to;

        if ( from < 0 || to < 0 || from == to || HasRoom( &outside, to ) ) {
            continue;
        }
        AddRoom( &behind, to );
        AddRoom( &without, from );
        behind = Reach( ways, view->doorCount, behind, &without );
        if ( !HasRoom( &outside, from ) ) {
            AddRoom( &own, from );
            around = Reach( ways, view->doorCount, outside, &own );
        }
        for ( k = 0; k < persons && view->serviceCount < VIEW_SERVICES; k++ ) {
            s32 room = RoomOf( view, view->services[k].x, view->services[k].z );

            if ( room >= 0 && HasRoom( &behind, room ) && !HasRoom( &around, room ) ) {
                viewService_t *service = &view->services[view->serviceCount++];

                *service = view->services[k];
                service->isDoor = 1;
                service->doorX = door->x;
                service->doorZ = door->z - door->h / 2;
            }
        }
    }
}

void MapView_ReadServices( mapView_t *view )
{
    s32 i, k;

    view->serviceCount = 0;
    Services_LookAgain( view->map );
    for ( i = 0; i < actorCount; i++ ) {
        const fldActor_t    *actor = &fldActors[i];
        const fldBody_t     *body = &actor->body;
        u32                 offers;

        if ( !( body->flags & BODYF_SHOWN ) || ( body->flags & BODYF_FALLING ) || actor->def == NULL ) {
            continue;
        }
        offers = Services_Of( view->map, actor->def );
        for ( k = 0; k < SERVICES && offers && !MapView_IsLeftOver( actor ); k++ ) {
            if ( ( offers >> k & 1 ) && view->serviceCount < VIEW_SERVICES ) {
                view->services[view->serviceCount++] = (viewService_t){ .service = k, .map = view->map, .x = PlaceX( body ),
                                                                        .z = PlaceZ( body ) };
            }
        }
    }
    AddServiceDoors( view );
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
    return map >= 0 && map < NAMED_MAPS && placeNames[map] != NULL ? Words_Of( placeNames[map] ) : "";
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

static s32 IsGoToMap( s32 op, u8 *operands, void *more )
{
    viewTown_t *town = more;

    if ( op != OP_GOTO || operands[0] >= GOTO_MAPS ) {
        return 0;
    }
    town->leadsTo = operands[0];
    town->toX = operands[1] | operands[2] << 8;
    town->toZ = operands[3] | operands[4] << 8;
    return 1;
}

// The map that the leader would come to now.
static void LookBehind( const actorDef_t *def, viewTown_t *town )
{
    s32 script = Script_OfKind( def->kind );

    town->leadsTo = def->altAnim;
    town->toX = town->toZ = 0;
    if ( script ) {
        Script_LookNow( script, IsGoToMap, town );
    }
    town->part = MapPlaces_PartBehind( town->leadsTo, town->toX );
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
        LookBehind( actor->def, &towns[count] );
        towns[count++].isKnown = 0;
    }
    return count;
}

/* ===== Save states (state.h) ===== */

STATE_PART( 1, leftOver );
