// roomplan.c -- where each room of a map goes when all of them are shown beside each other (maprooms.c)
//
// The rooms of a dungeon do not fit together as they join: a door on the right can lead into a room from below, and a way of three rooms
// can come back where it began. So this is no map of the place but a plan of it: each room is put down where the ways to its neighbours
// are the shortest, without covering another one. A door in the upper wall then has its room above it, wherever that can be.
//
// The room with the most doors comes first, then always the one that has the most ways to those that are there already. When all of them
// have a place, each looks for a better one a few times, for the first ones could not know what would come. The places
// that are tried are those where a way is straight, and those beside another room: the best one is always one of them.
//
// It depends on the map only, not on what has been seen: the plan of a place stays the same while it fills. Rooms without a door are the
// exception: they come in once the party has been there, after all others.
#include <stdlib.h>
#include <string.h>
#include "roomplan.h"

#define TILE            16
#define GAP             4                       // tiles between two rooms, for the ways
#define THROUGH         14                      // a way through another room counts as so many tiles more
#define ROUNDS          4
#define SAME_DOOR       56                      // dots: a door so near to where one arrives is the way back
#define SPREAD          3                       // a plan that gets wider or higher by so many tiles counts as one tile of way

typedef struct {
    int x0, z0, x1, z1;
} area_t;

static const mapView_t  *view;
static roomPlan_t       *plan;
static int              isPlaced[VIEW_ROOMS];

static int Width( int room )
{
    return view->rooms[room].x1 - view->rooms[room].x0;
}

static int Height( int room )
{
    return view->rooms[room].z1 - view->rooms[room].z0;
}

// The first one that has the place: so the game finds it too (Fld_FindRect).
static int RoomAt( int x, int z )
{
    int i;

    for ( i = 0; i < VIEW_ROOMS; i++ ) {
        const viewRoom_t *room = &view->rooms[i];

        if ( x >= room->x0 * TILE && x < room->x1 * TILE && z >= room->z0 * TILE && z < room->z1 * TILE ) {
            return i;
        }
    }
    return -1;
}

/* ===== The ways ===== */

static int AreNear( int x0, int z0, int x1, int z1 )
{
    return abs( x0 - x1 ) < SAME_DOOR && abs( z0 - z1 ) < SAME_DOOR;
}

static void FindLinks( void )
{
    int i, j;

    plan->linkCount = 0;
    for ( i = 0; i < view->doorCount; i++ ) {
        const viewDoor_t    *door = &view->doors[i];
        roomLink_t          link = { .fromX = door->x, .fromZ = door->z, .toX = door->toX, .toZ = door->toZ };

        if ( door->map >= 0 || ( door->toX == 0 && door->toZ == 0 ) ) {
            continue;
        }
        link.from = RoomAt( link.fromX, link.fromZ );
        link.to = RoomAt( link.toX, link.toZ );
        if ( link.from < 0 || link.to < 0 || link.from == link.to ) {
            continue;
        }
        for ( j = 0; j < plan->linkCount; j++ ) {
            roomLink_t *other = &plan->links[j];

            if ( other->from == link.from && other->to == link.to && AreNear( other->fromX, other->fromZ, link.fromX, link.fromZ ) ) {
                break;                          // two halves of one door
            }
            if ( other->from == link.to && other->to == link.from && AreNear( other->fromX, other->fromZ, link.toX, link.toZ )
                 && AreNear( other->toX, other->toZ, link.fromX, link.fromZ ) ) {
                if ( !other->isBoth ) {
                    other->isBoth = 1;
                    other->toX = link.fromX;
                    other->toZ = link.fromZ;
                }
                break;
            }
        }
        if ( j == plan->linkCount ) {
            plan->links[plan->linkCount++] = link;
        }
    }
}

/* ===== The places ===== */

static area_t AreaOf( int room, int x, int z )
{
    return (area_t){ x, z, x + Width( room ), z + Height( room ) };
}

// Where one end of a link is in the plan, in tiles.
static int PlanX( int room, int x )
{
    return plan->x[room] + x / TILE - view->rooms[room].x0;
}

static int PlanZ( int room, int z )
{
    return plan->z[room] + z / TILE - view->rooms[room].z0;
}

// Whether a straight way goes through an area.
static int GoesThrough( const area_t *area, int x0, int z0, int x1, int z1 )
{
    double  from = 0, to = 1;
    int     way[2] = { x1 - x0, z1 - z0 }, low[2] = { area->x0 - x0, area->z0 - z0 }, high[2] = { area->x1 - x0, area->z1 - z0 }, i;

    for ( i = 0; i < 2; i++ ) {
        double enters, leaves;

        if ( way[i] == 0 ) {
            if ( low[i] > 0 || high[i] < 0 ) {
                return 0;
            }
            continue;
        }
        enters = (double)( way[i] > 0 ? low[i] : high[i] ) / way[i];
        leaves = (double)( way[i] > 0 ? high[i] : low[i] ) / way[i];
        from = enters > from ? enters : from;
        to = leaves < to ? leaves : to;
    }
    return from < to;
}

// How long a room's ways are with it at its place in the plan.
static int LengthOf( int room )
{
    int length = 0, i;

    for ( i = 0; i < plan->linkCount; i++ ) {
        const roomLink_t *link = &plan->links[i];

        if ( ( link->from == room && isPlaced[link->to] ) || ( link->to == room && isPlaced[link->from] ) ) {
            length += abs( PlanX( link->from, link->fromX ) - PlanX( link->to, link->toX ) )
                      + abs( PlanZ( link->from, link->fromZ ) - PlanZ( link->to, link->toZ ) );
        }
    }
    return length;
}

// What it costs that ways lead through other rooms; not worked out further than it takes to be too much.
static int CrossingsOf( int room, int most )
{
    area_t  area = AreaOf( room, plan->x[room], plan->z[room] );
    int     cost = 0, i, j;

    for ( i = 0; i < plan->linkCount && cost < most; i++ ) {
        const roomLink_t    *link = &plan->links[i];
        int                 isOwn = link->from == room || link->to == room;
        int                 x0, z0, x1, z1;

        if ( ( link->from != room && !isPlaced[link->from] ) || ( link->to != room && !isPlaced[link->to] ) ) {
            continue;
        }
        x0 = PlanX( link->from, link->fromX );
        z0 = PlanZ( link->from, link->fromZ );
        x1 = PlanX( link->to, link->toX );
        z1 = PlanZ( link->to, link->toZ );
        if ( !isOwn ) {
            cost += GoesThrough( &area, x0, z0, x1, z1 ) * THROUGH;
            continue;
        }
        for ( j = 0; j < plan->count; j++ ) {
            int other = plan->rooms[j];

            if ( isPlaced[other] && other != link->from && other != link->to ) {
                area_t there = AreaOf( other, plan->x[other], plan->z[other] );

                cost += GoesThrough( &there, x0, z0, x1, z1 ) * THROUGH;
            }
        }
    }
    return cost;
}

static int IsFree( int room )
{
    area_t  area = AreaOf( room, plan->x[room] - GAP, plan->z[room] - GAP );
    int     i;

    area.x1 += 2 * GAP;
    area.z1 += 2 * GAP;
    for ( i = 0; i < plan->count; i++ ) {
        int     other = plan->rooms[i];
        area_t  there = AreaOf( other, plan->x[other], plan->z[other] );

        if ( other != room && isPlaced[other] && area.x0 < there.x1 && there.x0 < area.x1 && area.z0 < there.z1 && there.z0 < area.z1 ) {
            return 0;
        }
    }
    return 1;
}

static area_t AreaOfAll( int but )
{
    area_t  all = { 1 << 20, 1 << 20, -( 1 << 20 ), -( 1 << 20 ) };
    int     i;

    for ( i = 0; i < plan->count; i++ ) {
        int     room = plan->rooms[i];
        area_t  area = AreaOf( room, plan->x[room], plan->z[room] );

        if ( isPlaced[room] && room != but ) {
            all.x0 = area.x0 < all.x0 ? area.x0 : all.x0;
            all.z0 = area.z0 < all.z0 ? area.z0 : all.z0;
            all.x1 = area.x1 > all.x1 ? area.x1 : all.x1;
            all.z1 = area.z1 > all.z1 ? area.z1 : all.z1;
        }
    }
    return all;
}

// How far beyond the others it lies. The screen is wider than high, so below and above count more.
static int Beyond( const area_t *all, int room )
{
    area_t  area = AreaOf( room, plan->x[room], plan->z[room] );
    int     wider = ( area.x0 < all->x0 ? all->x0 - area.x0 : 0 ) + ( area.x1 > all->x1 ? area.x1 - all->x1 : 0 );
    int     higher = ( area.z0 < all->z0 ? all->z0 - area.z0 : 0 ) + ( area.z1 > all->z1 ? area.z1 - all->z1 : 0 );

    return ( wider + higher * 8 / 5 ) / SPREAD;
}

// The places of its left or upper side that are worth a try: where a way to another room is straight, and beside each other one.
static int Tries( int room, int isAcross, int *tries )
{
    int count = 0, i;

    for ( i = 0; i < plan->linkCount; i++ ) {
        const roomLink_t    *link = &plan->links[i];
        int                 other = link->from == room ? link->to : link->from, isFrom = link->from == room;

        if ( ( isFrom || link->to == room ) && isPlaced[other] ) {
            tries[count++] = isAcross ? PlanX( other, isFrom ? link->toX : link->fromX ) - ( isFrom ? link->fromX : link->toX ) / TILE + view->rooms[room].x0
                             : PlanZ( other, isFrom ? link->toZ : link->fromZ ) - ( isFrom ? link->fromZ : link->toZ ) / TILE + view->rooms[room].z0;
        }
    }
    for ( i = 0; i < plan->count; i++ ) {
        int other = plan->rooms[i];

        if ( isPlaced[other] && other != room ) {
            tries[count++] = isAcross ? plan->x[other] - GAP - Width( room ) : plan->z[other] - GAP - Height( room );
            tries[count++] = isAcross ? plan->x[other] : plan->z[other];
            tries[count++] = isAcross ? plan->x[other] + Width( other ) + GAP : plan->z[other] + Height( other ) + GAP;
        }
    }
    return count;
}

#define TRIES   ( VIEW_DOORS + 3 * VIEW_ROOMS )

// Puts it where it costs least; one that has a place already only moves when another is better.
static void Place( int room )
{
    static int  across[TRIES], down[TRIES];
    area_t      all;
    int         acrossCount, downCount, best = 1 << 30, bestX = plan->x[room], bestZ = plan->z[room], i, j;

    all = AreaOfAll( room );
    if ( all.x0 > all.x1 ) {                    // the first one
        plan->x[room] = plan->z[room] = 0;
        isPlaced[room] = 1;
        return;
    }
    if ( isPlaced[room] ) {
        best = LengthOf( room ) + CrossingsOf( room, best ) + Beyond( &all, room );
    }
    acrossCount = Tries( room, 1, across );
    downCount = Tries( room, 0, down );
    for ( i = 0; i < acrossCount; i++ ) {
        for ( j = 0; j < downCount; j++ ) {
            int cost;

            plan->x[room] = across[i];
            plan->z[room] = down[j];
            cost = LengthOf( room ) + Beyond( &all, room );
            if ( cost < best && IsFree( room ) ) {
                cost += CrossingsOf( room, best - cost );
                if ( cost < best ) {
                    best = cost;
                    bestX = across[i];
                    bestZ = down[j];
                }
            }
        }
    }
    plan->x[room] = bestX;
    plan->z[room] = bestZ;
    isPlaced[room] = 1;
}

// How many ways it has: to those with a place, or all.
static int WaysOf( int room, int toPlaced )
{
    int count = 0, i;

    for ( i = 0; i < plan->linkCount; i++ ) {
        const roomLink_t *link = &plan->links[i];

        count += ( link->from == room && ( !toPlaced || isPlaced[link->to] ) ) || ( link->to == room && ( !toPlaced || isPlaced[link->from] ) );
    }
    return count;
}

static int NextRoom( void )
{
    int best = -1, most = -1, i;

    for ( i = 0; i < plan->count; i++ ) {
        int room = plan->rooms[i], ways = WaysOf( room, 1 ) * VIEW_DOORS + WaysOf( room, 0 );

        if ( !isPlaced[room] && ways > most ) {
            best = room;
            most = ways;
        }
    }
    return best;
}

int RoomPlan_HasDoor( const mapView_t *of, int room )
{
    int i;

    view = of;
    for ( i = 0; i < view->doorCount; i++ ) {
        const viewDoor_t *door = &view->doors[i];

        if ( RoomAt( door->x, door->z ) == room || ( door->map < 0 && ( door->toX || door->toZ ) && RoomAt( door->toX, door->toZ ) == room ) ) {
            return 1;
        }
    }
    return 0;
}

// Rooms no door tells of come last: the others do not make room for them.
static int  late[VIEW_ROOMS], lateCount, step;

void RoomPlan_Begin( roomPlan_t *to, const mapView_t *of, const int *isKnown )
{
    int i;

    view = of;
    plan = to;
    memset( plan, 0, sizeof( *plan ) );
    memset( isPlaced, 0, sizeof( isPlaced ) );
    lateCount = step = 0;
    FindLinks();
    for ( i = 0; i < VIEW_ROOMS; i++ ) {
        if ( Width( i ) <= 0 ) {
            continue;
        }
        if ( RoomPlan_HasDoor( of, i ) ) {
            plan->rooms[plan->count++] = i;
        } else if ( isKnown[i] ) {
            late[lateCount++] = i;
        }
    }
}

int RoomPlan_Step( void )
{
    int room = NextRoom();

    if ( room >= 0 ) {
        Place( room );
        return 1;
    }
    if ( step < ROUNDS * plan->count ) {
        Place( plan->rooms[step++ % plan->count] );
        return 1;
    }
    if ( lateCount ) {
        plan->rooms[plan->count++] = late[--lateCount];
        step = ROUNDS * plan->count;
        return 1;
    }
    return 0;
}
