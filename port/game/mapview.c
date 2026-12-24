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

#define MIN( a, b )     ( ( a ) < ( b ) ? ( a ) : ( b ) )
#define ACTION_SELECT   8                           // of padActionMasks: read by menus and the tools for finding faults only
#define PAD_SELECT      0x100

/* ===== Reading scripts ===== */

#define SCRIPT_BRANCHES 32
#define SCRIPT_COMMANDS 600                         // no script of a door comes near it

enum {
    OP_RETURN = 0x00, OP_CALL = 0x01, OP_END = 0x02, OP_JUMP = 0x09, OP_BREAK = 0x0A, OP_GOTO = 0x0D, OP_ENDING = 0x24,
    OP_RESTART = 0x27, OP_COUNT = 0x29
};

// What follows each command: digits for so many bytes, o an address in the script, e an expression, t the target of Let and its
// value, s a text, m moves, b bytes up to 0xFF, and x what depends on the bytes before.
static const char *const operands[OP_COUNT] = {
    "", "o", "", "1x", "", "", "s", "", "t", "o", "o", "eo", "eo", "6x", "2x", "2", "2", "92", "5", "2m", "1x", "7", "1x", "1", "4",
    "3x", "1x", "92", "3", "3x", "6", "3x", "82", "3", "3", "2x", "", "5", "", "", "2"
};

// An address in the map's data, as Fld_MapPtr gives it. That one notes in passing which data were asked for last (lastResource),
// and nothing of the game is to change here.
static u8 *At( s32 offset )
{
    u8 *p = (u8 *)fldMap.base + offset;

    return p < mapDataBuffer ? p + 0x10000 : p;
}

static u8 *SkipExpression( u8 *p, s32 depth )
{
    s32 op = *p++;

    if ( depth > 24 ) {
        return p;
    }
    if ( op == 0x10 || op == 0x15 ) {               // a number, an address
        return p + 2;
    }
    if ( op == 0x11 || op == 0x12 || op == 0x20 || op == 0x21 ) {
        return p;
    }
    if ( op < 0x0F && op != 0x09 ) {
        p = SkipExpression( p, depth + 1 );
    }
    return SkipExpression( p, depth + 1 );
}

static u8 *SkipTarget( u8 *p )
{
    s32 op = *p++;
    s32 number;

    if ( op == 0x11 || op == 0x21 ) {               // the result, the money
        return SkipExpression( p, 0 );
    }
    number = (s16)( p[1] | p[2] << 8 );
    if ( op == 0x22 && !( p[0] == 0x10 && ( number == -1 || number == -2 ) ) ) {
        return SkipExpression( p, 0 );
    }
    return SkipExpression( SkipExpression( p, 0 ), 0 );
}

// The operands that depend on the ones before; p is behind the command's own byte, next behind what has been read.
static u8 *SkipTail( s32 op, u8 *p, u8 *next )
{
    s32 first = (s8)p[0];

    switch ( op ) {
    case 0x03:
        return next + ( first == 3 ? 10 : 0 );
    case OP_GOTO:
        return next + ( first == -4 || first == -3 || first == -2 );
    case 0x0E:
        return next + ( p[1] == 0xFF && ( first == -4 || first == -7 || first == -13 || first == -14 ) ? 2 : 0 );
    case 0x14:
        return next + ( first == -1 ? 8 : first == -3 ? 6 : first == -5 ? 2 : first == -10 || first == -11 ? 3 : first == -12 ? 6
                        : first == -15 ? 5 : 0 );
    case 0x16:
        if ( first == 3 ) {
            while ( *next++ != 0xFF ) {
            }
            return next;
        }
        return next + ( first == 8 || first == 9 ? 1 : first == 2 ? 2 : 0 );
    case 0x19:
    case 0x1D:
        return next + ( (s8)p[2] == -1 ? 3 : 0 );
    case 0x1A:
        if ( first == -1 || first == -2 ) {
            for ( ; next[0] != 0xFF || next[1] != 0xFF; next += first == -1 ? 4 : 18 ) {
            }
            return next + 2;
        }
        while ( *next++ != 0xFF ) {
        }
        return next;
    case 0x1F:
        return next + ( first != 0 ? 10 : 0 );
    case 0x23:
        return next + ( (s8)p[1] >= 0 ? 6 : 0 );
    }
    return next;
}

// The first command behind p that goes to a place, on any way the script can take. NULL when there is none.
static u8 *FindGoTo( u8 *p )
{
    static u8   *branches[SCRIPT_BRANCHES];
    static u8   *known[SCRIPT_BRANCHES * 4];
    s32         count = 0, knownCount = 0, commands = 0, i;

    branches[count++] = p;
    while ( count > 0 ) {
        p = branches[--count];
        while ( commands++ < SCRIPT_COMMANDS ) {
            s32         op = *p;
            u8          *from = p + 1, *to = NULL;
            const char  *f;

            if ( op >= OP_COUNT ) {
                return NULL;                        // no script: rather no door than a wrong one
            }
            if ( op == OP_GOTO ) {
                return from;
            }
            p = from;
            for ( f = operands[op]; *f; f++ ) {
                switch ( *f ) {
                case 'o':
                    if ( op != OP_CALL || p[0] != 0xFE || p[1] != 0xFF ) {
                        to = At( p[0] | p[1] << 8 );
                    }
                    p += 2;
                    break;
                case 'e':
                    p = SkipExpression( p, 0 );
                    break;
                case 't':
                    p = SkipTarget( p );
                    break;
                case 's':
                    while ( *p != 0 && *p < 0xFD ) {
                        p += ( *p >= 0x81 && *p <= 0x9F ) || *p >= 0xE0 ? 2 : 1;
                    }
                    p++;
                    break;
                case 'm':
                    while ( *p != 0xFE && *p != 0xFF ) {
                        p++;
                    }
                    p++;
                    break;
                case 'x':
                    p = SkipTail( op, from, p );
                    break;
                default:
                    p += *f - '0';
                    break;
                }
            }
            if ( to != NULL ) {
                for ( i = 0; i < knownCount && known[i] != to; i++ ) {
                }
                if ( i == knownCount && knownCount < SCRIPT_BRANCHES * 4 && count < SCRIPT_BRANCHES ) {
                    known[knownCount++] = to;
                    branches[count++] = to;
                }
            }
            if ( op == OP_RETURN || op == OP_END || op == OP_JUMP || op == OP_BREAK || op == OP_ENDING || op == OP_RESTART ) {
                break;
            }
        }
    }
    return NULL;
}

/* ===== The map ===== */

static void AddDoors( mapView_t *view )
{
    s32 i;

    view->doorCount = 0;
    for ( i = 0; i < actorCount && view->doorCount < VIEW_DOORS; i++ ) {
        fldActor_t  *actor = &fldActors[i];
        fldBody_t   *body = &actor->body;
        viewDoor_t  *door = &view->doors[view->doorCount];
        s32         offset;
        u8          *place;

        if ( !( actor->flags & ACTF_ON_TOUCH ) || ( actor->flags & ACTF_LOOSE ) || !( body->flags & BODYF_SHOWN )
             || ( body->flags & BODYF_NO_TOUCH ) || actor->def == NULL ) {
            continue;
        }
        offset = fldMap.kindScripts[actor->def->kind];
        place = offset ? FindGoTo( At( offset ) ) : NULL;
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

// What the game calls a chest gives its item once: pots, statues and doors that do nothing of the kind have the flag as well. An
// open one is no mark: it shows on the ground, and a mark says that there is something to fetch.
static s32 IsClosedChest( const fldActor_t *actor )
{
    const actorDef_t *def = actor->def;

    if ( !( actor->flags & ACTF_CHEST ) || ( def->altAnim <= 0 && def->item < 0 ) ) {
        return 0;
    }
    if ( def->showFlag >= 0 ) {
        return !Game_TestFlag( def->showFlag );
    }
    return def->altAnim <= 0 || actor->anim.baseEntry != def->altAnim % 100;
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

static void AddMarks( mapView_t *view )
{
    s32 i;

    view->markCount = 0;
    for ( i = 0; i < actorCount && view->markCount < VIEW_MARKS; i++ ) {
        const fldActor_t    *actor = &fldActors[i];
        const fldBody_t     *body = &actor->body;
        viewMark_t          *mark = &view->marks[view->markCount];
        s32                 isPerson;

        if ( !( body->flags & BODYF_SHOWN ) || ( body->flags & ( BODYF_UNDER_AREA | BODYF_LEAVING_AREA | BODYF_FALLING ) )
             || actor->def == NULL || actor->def->anim < 0 ) {
            continue;                               // hidden, or without a picture: a place that starts a script
        }
        isPerson = IsPerson( actor );
        if ( isPerson || IsClosedChest( actor ) ) {
            mark->x = body->x + body->centreX;
            mark->z = body->z + body->centreZ;
            mark->height = body->layer;
            mark->kind = isPerson ? MARK_PERSON : MARK_CHEST;
            view->markCount++;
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
