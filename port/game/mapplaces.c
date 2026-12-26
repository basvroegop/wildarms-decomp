// mapplaces.c -- the treasures of the maps that the party is not in, and what their people offer, off the player's disc, and which maps make
// up a place of the world
//
// The disc has the 128 maps one behind the other in a file (Fld_SeekMap). The first part of a map is not packed: its kinds of actors,
// their scripts, its houses. Where the actors stand is in the part behind it. So a map is read as the game would load it, and then the
// same rules go over it as over the one the party is in (treasure.c, mapscript.c, mapview.c). It takes a moment for all of them: mapworld.c
// has it done while its page is open, some maps in each frame. What was found is kept, but not how much of it the player has: that is
// in the flags of the game, and is looked up each time.
//
// A place of the world is its mark there, and all that is behind that: the map that its door leads to, the maps that have a door in
// there, and so on, up to a door that has a mark of its own. So a castle belongs to its town and a library to its abbey. Some doors
// lead to one of several maps, the same place at different times of the story. They are asked where they lead now, as the flags are,
// and that map counts: it is the one that the player would find. Most of those have the same treasures anyway, behind the same flags.
//
// The other way round, the six Elw Pyramids are one map: each has a mark, and rooms of its own. What is in them is counted for each. Their
// teleporters now and then bring the party to the Abyss, whichever it steps on: so that one belongs to none of them.
//
// Some maps are behind no door: only a scene brings the party there. Those that have treasures are places without a mark
// (MapView_CountUnmarked). One of the same name, or with a treasure in common, is the same place.
#include "common.h"
#include "main/main.h"
#include "../include/mapview.h"
#include "mapscript.h"
#include "mapplaces.h"
#include "services.h"
#include "treasure.h"

#define MAPS_FILE       "\\BIN\\CDSTG.BIN;1"
#define MAPS            128
#define MAP_BYTES       0x91000
#define MAP_DATA_BYTES  0x15000                     // of them the data; the game loads what follows elsewhere,
#define PARTS_ADDRESS   0x80164000u                 // and that begins with addresses as well (mapImagesBuffer):
#define PART_SPAWNS     4                           // where the actors stand, resource 0xCC
#define PART_KINDS      5                           // and how large they are, 0xCD
#define PARTS           6
#define SPAWNS          320
#define KINDS           256
#define OFFERS          24                          // of one map: none has as many
#define WORLDS          2                           // the first two maps

typedef u32 maps_t[MAPS / 32];                      // a bit for each

typedef struct {
    s32         isRead;
    s32         changes;                            // later in the story a door of it leads to another map, or a chest comes
    treasures_t treasures;
    maps_t      leadsTo, everLeadsTo;               // now, and at any time
    s32         hasOffers, offersChange;            // whether they have been read, and hang on the story
    s32         offerCount;
    viewService_t offers[OFFERS];                   // by whom is there now
} mapFacts_t;

static mapFacts_t   facts[MAPS];
static s32          wantsOffers;                    // the maps are read for what their people offer as well

#define PYRAMIDS        18                          // their map
#define PYRAMID_COUNT   6
#define PYRAMID_WIDE    512                         // dots; the rooms with their doors to the world lie side by side
#define BETWEEN         ( PYRAMID_COUNT + 1 )       // the room that is shown while a teleporter works

// Of each room of the map, by the doors between them.
static const u8     pyramidOf[] = { 1, 1, 1, 2, 2, 2, 2, 2, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 5, 6, 6, 6, BETWEEN };
static treasures_t  pyramids[PYRAMID_COUNT];        // read with the map

static s32 Has( const maps_t maps, s32 map )
{
    return maps[map / 32] >> map % 32 & 1;
}

static void Add( maps_t maps, s32 map )
{
    maps[map / 32] |= 1u << map % 32;
}

s32 MapPlaces_PartAt( s32 map, s32 x, s32 z )
{
    s32 room = map == PYRAMIDS ? MapView_RoomAt( x, z ) : -1;

    return room >= 0 && room < sizeof( pyramidOf ) ? pyramidOf[room] : 0;
}

s32 MapPlaces_PartBehind( s32 map, s32 toX )
{
    return map == PYRAMIDS && toX < PYRAMID_COUNT * PYRAMID_WIDE ? toX / PYRAMID_WIDE + 1 : 0;
}

/* ===== One map ===== */

// Its data as the game would have them in memory, and its actors. 0: there is none (entry 25), or it cannot be read.
static s32 LoadMap( s32 map, u8 *data, actorSpawn_t *spawns, actorKind_t *kinds )
{
    const u32   *tables = (u32 *)( data + MAP_TABLES );
    u32         parts[PARTS];
    s32         start = map * MAP_BYTES, i;

    if ( !Disc_ReadPart( MAPS_FILE, start, data, MAP_DATA_BYTES )
         || !Disc_ReadPart( MAPS_FILE, start + MAP_DATA_BYTES, parts, sizeof( parts ) ) ) {
        return 0;
    }
    for ( i = 0; i <= MAP_SOUNDS; i++ ) {
        if ( tables[i] && ( tables[i] < MAP_ADDRESS || tables[i] >= MAP_ADDRESS + MAP_DATA_BYTES ) ) {
            return 0;
        }
    }
    start += MAP_DATA_BYTES - PARTS_ADDRESS;
    return tables[MAP_ACTOR_DEFS] && tables[MAP_KIND_SCRIPTS]
           && Disc_ReadPart( MAPS_FILE, start + parts[PART_SPAWNS], spawns, SPAWNS * sizeof( *spawns ) )
           && Disc_ReadPart( MAPS_FILE, start + parts[PART_KINDS], kinds, KINDS * sizeof( *kinds ) );
}

static s32 NoteMap( s32 op, u8 *operands, void *maps )
{
    if ( op == OP_GOTO && operands[0] < MAPS ) {
        Add( maps, operands[0] );
    }
    return 0;
}

// Where an actor's script leads: a door, a ladder, a shelf that moves, or somebody who takes the party along.
static void AddWays( mapFacts_t *of, s32 script )
{
    maps_t  ever = { 0 }, now = { 0 };
    s32     count = 0, isSomewhere = 0, i;

    Script_Look( script, NoteMap, ever );
    for ( i = 0; i < MAPS; i++ ) {
        count += Has( ever, i );
    }
    if ( count > 1 ) {
        Script_LookNow( script, NoteMap, now );
        of->changes = 1;
    }
    for ( i = 0; i < MAPS / 32; i++ ) {
        isSomewhere |= now[i] != 0;
    }
    for ( i = 0; i < MAPS / 32; i++ ) {
        of->leadsTo[i] |= isSomewhere ? now[i] : ever[i];
        of->everLeadsTo[i] |= ever[i];
    }
}

static void AddOffers( mapFacts_t *of, s32 map, const actorDef_t *def, s32 x, s32 z )
{
    u32 offers = Services_IsAway( def ) ? 0 : Services_Of( map, def );
    s32 i;

    of->offersChange |= Services_HasAtAnyTime( map, def );
    for ( i = 0; i < SERVICES; i++ ) {
        if ( ( offers >> i & 1 ) && of->offerCount < OFFERS ) {
            of->offers[of->offerCount++] = (viewService_t){ .service = i, .map = map, .x = x, .z = z };
        }
    }
}

static void ReadMap( s32 map )
{
    static u8           *data;
    static actorSpawn_t spawns[SPAWNS];
    static actorKind_t  kinds[KINDS];
    static houseDoor_t  doors[SPAWNS];
    mapFacts_t          *of = &facts[map];
    const actorDef_t    *defs;
    u32                 left = 0;
    s32                 count = 0, i, pass;

    if ( !data ) {
        data = Program_Memory( MAP_DATA_BYTES );
    }
    memset( of, 0, sizeof( *of ) );
    of->isRead = 1;
    if ( !LoadMap( map, data, spawns, kinds ) ) {
        return;
    }
    Script_Use( data );
    of->hasOffers = wantsOffers;
    if ( wantsOffers ) {
        Services_BeginMap();
    }
    defs = Script_Table( MAP_ACTOR_DEFS );
    for ( pass = 0; pass < 2; pass++ ) {            // the doors, and then what is not in a house without one
        for ( i = 0; i < SPAWNS && spawns[i].set != 0xFF; i++ ) {
            const actorKind_t   *kind = &kinds[spawns[i].kind];
            const actorDef_t    *def = &defs[spawns[i].kind];
            u32                 flags = def->flagsLo | def->flagsHi << 16;
            s32                 x = spawns[i].x * 16 + 8 + kind->dx + kind->centreX, z = spawns[i].z * 16 + 16 + kind->dz + kind->centreZ;

            if ( spawns[i].set != 0 ) {             // as Fld_PlaceActors
                continue;
            }
            if ( pass == 0 && ( flags & ACTF_ON_TOUCH ) && !( flags & ACTF_LOOSE ) ) {
                doors[count++] = (houseDoor_t){ x, z, MapView_AreasBehind( def->kind ) };
            }
            if ( pass == 1 ) {
                s32 part = MapPlaces_PartAt( map, x, z );

                of->changes |= Treasure_IsLost( map, def );
                if ( !MapView_IsInAreas( x, z, left ) && !Treasure_IsLost( map, def ) ) {
                    Treasure_Add( &of->treasures, def );
                    if ( wantsOffers ) {
                        AddOffers( of, map, def, x, z );
                    }
                    if ( part >= 1 && part <= PYRAMID_COUNT ) {
                        Treasure_Add( &pyramids[part - 1], def );
                    }
                }
                if ( Script_OfKind( def->kind ) && map != PYRAMIDS ) {
                    AddWays( of, Script_OfKind( def->kind ) );
                }
            }
        }
        if ( pass == 0 && Script_Table( MAP_AREAS ) ) {
            MapView_FindHouses( doors, count, &left );
        }
    }
    Treasure_AddDraws( &of->treasures, map );
    Script_Use( NULL );
}

const treasures_t *MapPlaces_Treasures( s32 map )
{
    if ( !facts[map].isRead ) {
        ReadMap( map );
    }
    return &facts[map].treasures;
}

int MapView_ReadServicesOf( int map, viewService_t *services, int most )
{
    s32 i;

    wantsOffers = 1;
    ReadMap( map );
    for ( i = 0; i < facts[map].offerCount && i < most; i++ ) {
        services[i] = facts[map].offers[i];
    }
    return i;
}

/* ===== The places ===== */

// All that is behind a door, with the map it leads to. Another mark's door is where that one's place begins.
static void Follow( maps_t place, s32 map, s32 isEver )
{
    u8  next[MAPS];
    s32 count = 0, i;

    next[count++] = map;
    Add( place, map );
    while ( count > 0 ) {
        const mapFacts_t *of = &facts[next[--count]];

        for ( i = WORLDS; i < MAPS; i++ ) {
            if ( Has( isEver ? of->everLeadsTo : of->leadsTo, i ) && !Has( place, i ) && !Has( facts[0].everLeadsTo, i )
                 && !Has( facts[1].everLeadsTo, i ) ) {
                Add( place, i );
                next[count++] = i;
            }
        }
    }
}

static void Collect( treasures_t *to, const maps_t place )
{
    s32 i;

    for ( i = 0; i < MAPS; i++ ) {
        if ( Has( place, i ) ) {
            Treasure_Join( to, &facts[i].treasures );
        }
    }
}

// How many treasures of a map are among those of a place, and how many are not.
static void Compare( const treasures_t *map, const treasures_t *place, s32 *common, s32 *others )
{
    s32 i;

    *common = __builtin_popcount( map->draws & place->draws );
    *others = __builtin_popcount( map->draws & ~place->draws );
    for ( i = 0; i < TREASURE_FLAGS / 8; i++ ) {
        u8 all = map->chests[i] | map->hidden[i], known = place->chests[i] | place->hidden[i];

        *common += __builtin_popcount( all & known );
        *others += __builtin_popcount( all & ~known );
    }
}

static s32 HaveOneName( s32 a, s32 b )
{
    const char *first = MapView_PlaceName( a ), *second = MapView_PlaceName( b );

    for ( ; *first && *first == *second; first++, second++ ) {
    }
    return *first == *second;
}

void MapView_BeginPlaces( int withServices )
{
    s32 i;

    wantsOffers = withServices;
    for ( i = WORLDS; i < MAPS; i++ ) {
        facts[i].isRead &= !facts[i].changes && ( !withServices || ( facts[i].hasOffers && !facts[i].offersChange ) );
    }
}

int MapView_ReadPlaces( void )
{
    s32 i, isDone = 0;

    for ( i = 0; i < MAPS && facts[i].isRead; i++ ) {
    }
    if ( i < MAPS ) {
        ReadMap( i );
    } else {
        isDone = 1;
    }
    return isDone;
}

void MapView_CountPlace( const viewTown_t *town, viewTreasure_t *of )
{
    static treasures_t  all;
    maps_t              place = { 0 };

    memset( &all, 0, sizeof( all ) );
    if ( town->part ) {
        all = pyramids[town->part - 1];
    } else {
        Follow( place, town->leadsTo, 0 );
        Collect( &all, place );
    }
    of->map = town->leadsTo;
    Treasure_Count( &all, &of->chests, &of->hidden );
}

int MapView_ReadTownServices( const viewTown_t *town, viewService_t *services, int most )
{
    maps_t  place = { 0 };
    s32     count = 0, i, k;

    if ( !town->part ) {                            // the pyramids have nobody
        Follow( place, town->leadsTo, 0 );
    }
    for ( i = 0; i < MAPS; i++ ) {
        for ( k = 0; Has( place, i ) && k < facts[i].offerCount && count < most; k++ ) {
            services[count++] = facts[i].offers[k];
        }
    }
    return count;
}

int MapView_CountUnmarked( viewTreasure_t *places, int most )
{
    static treasures_t  marked, found[8];
    maps_t              behind = { 0 };
    s32                 count = 0, i, k, common, others;

    memset( &marked, 0, sizeof( marked ) );
    memset( found, 0, sizeof( found ) );
    for ( i = WORLDS; i < MAPS; i++ ) {
        if ( Has( facts[0].everLeadsTo, i ) || Has( facts[1].everLeadsTo, i ) ) {
            Follow( behind, i, 1 );
        }
    }
    Add( behind, 0 );                               // what lies about in the worlds themselves is not in a place
    Add( behind, 1 );
    Collect( &marked, behind );
    for ( i = WORLDS; i < MAPS; i++ ) {
        Compare( &facts[i].treasures, &marked, &common, &others );
        if ( Has( behind, i ) || !others ) {
            continue;                               // it has a mark, or is a place that has one, at another time
        }
        for ( k = 0; k < count; k++ ) {
            Compare( &facts[i].treasures, &found[k], &common, &others );
            if ( common || HaveOneName( i, places[k].map ) ) {
                break;
            }
        }
        if ( k == count ) {
            if ( count == most || count == 8 ) {
                break;
            }
            places[count++].map = i;
        }
        Treasure_Join( &found[k], &facts[i].treasures );
    }
    for ( k = 0; k < count; k++ ) {
        Treasure_Count( &found[k], &places[k].chests, &places[k].hidden );
    }
    return count;
}
