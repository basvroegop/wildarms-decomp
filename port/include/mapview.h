// mapview.h -- what a map of the place the party is in is drawn from (port/game/mapview.c reads it out of the game,
// port/sys/mapdraw.c draws it). Plain numbers only: port/sys/ does not see the game's headers.
#ifndef PORT_MAPVIEW_H
#define PORT_MAPVIEW_H

#define VIEW_DOORS      128
#define VIEW_RECTS      64                  // rooms that are a part of the map as it is
#define VIEW_AREAS      24                  // houses: see viewRoom_t
#define VIEW_ROOMS      ( VIEW_RECTS + VIEW_AREAS )
#define VIEW_MARKS      128
#define VIEW_SERVICES   96
#define VIEW_TILES      256                 // no room is larger, across or down

// one picture of 16 x 16 dots in video memory, as the game has it (fldTile_t)
typedef struct {
    unsigned char   u, v;
    unsigned short  clut, tpage;
    unsigned short  upper;                  // bits 0-11 the picture over it, 0x1000: only that one
} viewPicture_t;

// one of the two layers of tiles. The tile at x, z of the map is cells[( z + shiftZ ) % rows * cols + ( x + shiftX ) % cols]
typedef struct {
    int                     isDrawn;        // this room has it
    int                     order;          // the greater one lies over the other
    int                     moves;          // it does not keep its place against the ground: a sky, a far background
    int                     cols, rows, shiftX, shiftZ;
    const unsigned short    *cells;
    const viewPicture_t     *pictures;
    const unsigned          *attrs;         // a word for each picture, count of them for each height
    int                     count;
    const unsigned short    *under;         // what is under the house the party is in, row by row, or NULL: cells has the house there
    int                     underX, underZ, underCols, underRows;
} viewLayer_t;

// In tiles, the last ones not included. A house in a town has its tiles at the side of the map, and the game puts them over the town's
// while the party is in it. Here it is a room at its own place, all the time: what is in it is there too, and the town is as it is outside.
typedef struct {
    int     x0, z0, x1, z1;
} viewRoom_t;

// a place that leads elsewhere
typedef struct {
    int     x, z, w, h;                     // in dots: its middle and its size
    int     height;                         // the leader's has to be the same
    int     map;                            // where to: a map, or -1 for this one
    int     toX, toZ;                       // the leader's place there, in dots
} viewDoor_t;

// where the leader is
typedef struct {
    int     map, room;                      // as in mapView_t; on the world map the room is -1
    int     x, z;
} viewPlace_t;

// a thing or somebody in the room
typedef enum { MARK_CHEST, MARK_OPEN_CHEST, MARK_HIDDEN, MARK_FASTDRAW, MARK_PERSON, MARK_TOWN, MARK_UNKNOWN_TOWN } markKind_t;
// hidden: an item in a pot, a crate, on a shelf; a town: a place on the world map that has a name

typedef struct {
    int             x, z;                   // in dots, the middle
    int             height;
    markKind_t      kind;
    int             actor;                  // which of the map's
} viewMark_t;

// what somebody has to offer: a night's rest, berries and the like, what is worn (weapons, armour, charms), spells, better ARMs, bullets, a cure,
// and a place to save
typedef enum { SERVICE_INN, SERVICE_ITEMS, SERVICE_GEAR, SERVICE_GUILD, SERVICE_SMITH, SERVICE_RELOAD, SERVICE_HEALER, SERVICE_SAVE, SERVICES } service_t;

typedef struct {
    service_t       service;
    int             map;                    // whoever has it is on this one,
    int             x, z;                   // there, in dots
    int             isDoor;                 // it is told at a door on the way to them:
    int             doorX, doorZ;           // the middle of its upper edge
} viewService_t;

// a place on the world map: a town, a cave, a tower
typedef struct {
    int     x, z;                           // in dots, the middle
    int     map;                            // one that has its name
    int     leadsTo, toX, toZ;              // the one that the party comes to now, and where on it, in dots
    int     part;                           // of that map, when it is several places (port/game/mapplaces.c), or 0
    int     isKnown;                        // to the player (mapworld.c)
} viewTown_t;

// how many there are, and how many of them the player has
typedef struct {
    int     all, found;
} viewCount_t;

// the treasures of a place that the party is not in
typedef struct {
    int         map;                        // one that has its name
    viewCount_t chests, hidden;
} viewTreasure_t;

typedef struct {
    int             map, room;              // a number of rooms[], also when it is a house
    int             world;                  // the world map
    viewRoom_t      bounds;                 // of the room
    viewRoom_t      seen;                   // the tiles that are on the screen now; in the dark the lit ones
    int             dark;                   // only a part around the leader is lit
    int             leaderX, leaderZ;       // in dots, the middle of the leader
    int             direction;              // 0 to 7, from north with the clock
    int             height;                 // / 2 the layer that is walked on, % 2 which of its attributes count
    int             leaderStands;           // not in the middle of a jump or a fall
    viewLayer_t     layers[2];
    viewRoom_t      rooms[VIEW_ROOMS];      // all of the map, the houses from VIEW_RECTS on; where there is none, x0 == x1
    int             doorCount;
    viewDoor_t      doors[VIEW_DOORS];      // all of the map
    int             markCount;
    viewMark_t      marks[VIEW_MARKS];      // all of the map: the chests, what is hidden, and the people
    int             serviceCount;           // of MapView_ReadServices; 0 when nobody has asked
    viewService_t   services[VIEW_SERVICES];
} mapView_t;

int  MapView_IsLeaderSliding( void );       // it does, and the leader dashes or has not come to a stand after it
int  MapView_IsShown( void );               // whether the party walks about, and nothing hides the field
int  MapView_IsDark( void );                // but only a part around the leader is lit
// Whether a new game or a loaded save is on its way; the data of that save, at the first moment of it, or NULL
const unsigned char *MapView_StartedWith( int *isStarting );
int  MapView_IsSaveOfNow( const unsigned char *data );      // a save as on the card, without its header: is it of this moment?
// Where between two dots somebody is who walks, an actor of the map or, -1, the leader: in 4096ths, less than one dot to either side
void MapView_ReadPart( int actor, int *x, int *z );
int  MapView_LeaderDirection( void );       // as in mapView_t, also in a scene
int  MapView_ReadPlace( viewPlace_t *place );   // also in a talk or a menu; 0 in a battle and between two maps
void MapView_Read( mapView_t *view );       // only while it does
void MapView_ReadServices( mapView_t *view );       // then what the people here have to offer, and the doors to them
void MapView_Count( viewCount_t *chests, viewCount_t *hidden );     // of the place the party is in: port/game/treasure.c
void MapView_ReadContents( const viewMark_t *mark, char *text, int size );  // what is in a chest or hidden, "" when nothing says it
int  MapView_HasMagicMap( void );            // the item that opens the game's own map of the world
int  MapView_ReadTowns( viewTown_t *towns, int most );      // of the world the party is on, not whether they are known; how many
int  MapView_ReadKnown( int *maps, int most );              // the places that the game shows on its map of the world
const char *MapView_PlaceName( int map );   // "" for some
// What there is in the other maps comes off the disc, a map at a time (port/game/mapplaces.c), and is kept.
void MapView_BeginPlaces( int withServices );       // for a look at the world of now: a few maps are read again, as the story has them
int  MapView_ReadPlaces( void );            // the next map; 1 when there are no more
void MapView_CountPlace( const viewTown_t *town, viewTreasure_t *of );      // what its door leads to, with all that is behind it
int  MapView_CountUnmarked( viewTreasure_t *places, int most );     // those that no door of the worlds leads to; how many
int  MapView_ReadTownServices( const viewTown_t *town, viewService_t *services, int most );     // of all that is behind its door; how many
int  MapView_ReadServicesOf( int map, viewService_t *services, int most );  // as the story is now, off the disc; how many
void MapView_ReadLayers( mapView_t *view, int room );   // the layers as another room of the map has them

// for port/game/, from port/sys/disc.c: a part of a file of the disc; 0 when it does not have that
int  Disc_ReadPart( const char *file, int offset, void *to, int size );
int  Module_IsMapFunction( int map, unsigned address, const char *name );   // port/sys/modules.c: whether that of the map's program is there
void *Program_Memory( unsigned size );       // port/sys/program.c: for a large buffer; it is not asked for twice

#endif
