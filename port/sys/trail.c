// trail.c -- the last steps of the party in the room it is in, for a dotted line on the maps of minimap.c
//
// A step is noted where the leader is a tile away from the one before. A place that is walked over again has the newer step only:
// going to and fro makes no blot, and a few steps back and forth do not use up the way that led there. TRAIL_LONG steps are kept.
//
// Battles, menus and talks do not move the leader, so the line goes on after them; where a script lets them walk, it goes along. A jump
// leaves a gap: only places where the party has been have a dot. In another room, or in and out of a house, it begins anew, at the door
// that they came through. On the world map, where a tile is a much longer way and the map much smaller, all distances are WORLD_STEP times
// as long.
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "trail.h"
#include "../include/state.h"

#define STEP            16                      // dots of the game
#define SAME            13                      // so near is the same place
#define APART           28                      // of two steps that are marked on the small map
#define TO_AND_FRO      8                       // a step over one of so many last ones makes the others no older
#define JUMP            40                      // more than that in one picture is not walking
#define WORLD_STEP      4
#define AT_DOOR         24                      // so near to a door has gone through it,
#define FROM_DOOR       56                      // and so far from one, at most, the party stands after it

static trail_t          trail;
static viewPlace_t      before;                 // where the leader was in the last picture
static int              hasBefore;
static int              cameByDoor;             // and the door of this side is still to be found

const trail_t *Trail_Get( void )
{
    return &trail;
}

void Trail_Forget( void )
{
    memset( &trail, 0, sizeof( trail ) );
    hasBefore = cameByDoor = 0;
}

static int IsNear( int dx, int dz, int far )
{
    return dx * dx + dz * dz < far * far;
}

static void Remove( int at )
{
    memmove( &trail.steps[at], &trail.steps[at + 1], ( --trail.count - at ) * sizeof( trail.steps[0] ) );
}

// longer: how many times as far apart the steps are
static void Add( int x, int z, int longer )
{
    trailStep_t step = { x, z, trail.last + 1, 1 };
    int         found = 0, i;

    for ( i = trail.count - 1; i >= 0; i-- ) {
        if ( trail.steps[i].isMain ) {          // the last one keeps its mark, the others of this place lose theirs
            if ( IsNear( trail.steps[i].x - x, trail.steps[i].z - z, APART * longer ) ) {
                step.isMain &= found;
                trail.steps[i].isMain = !found;
            }
            found = 1;
        }
        if ( IsNear( trail.steps[i].x - x, trail.steps[i].z - z, SAME * longer ) ) {
            step.isMain |= trail.steps[i].isMain;
            if ( trail.last - trail.steps[i].number < TO_AND_FRO ) {
                step.number = trail.last;
            }
            Remove( i );
        }
    }
    trail.last = step.number;
    while ( trail.count && ( trail.count == TRAIL_LONG || trail.steps[0].number <= trail.last - TRAIL_LONG ) ) {
        Remove( 0 );
    }
    trail.steps[trail.count++] = step;
}

// The nearest door to a place that is no farther than that from its edge, or NULL.
static const viewDoor_t *DoorAt( const mapView_t *view, int x, int z, int far )
{
    const viewDoor_t    *found = NULL;
    int                 i;

    for ( i = 0; i < view->doorCount; i++ ) {
        const viewDoor_t    *door = &view->doors[i];
        int                 dx = abs( door->x - x ) - door->w / 2, dz = abs( door->z - z ) - door->h / 2;
        int                 away = dx > dz ? dx : dz;

        if ( away < far ) {
            far = away;
            found = door;
        }
    }
    return found;
}

// seen: as the map was read last, so of the room the party leaves
void Trail_Follow( const viewPlace_t *place, const mapView_t *seen )
{
    const trailStep_t *last = trail.count ? &trail.steps[trail.count - 1] : NULL;
    int longer = place->room < 0 ? WORLD_STEP : 1;

    if ( !hasBefore || place->map != before.map || place->room != before.room ) {
        int byDoor = hasBefore && ( before.room < 0 || ( seen->map == before.map && DoorAt( seen, before.x, before.z, AT_DOOR ) ) );

        Trail_Forget();
        cameByDoor = byDoor;
        last = NULL;
    } else if ( trail.count == 1 && !IsNear( place->x - before.x, place->z - before.z, JUMP ) ) {
        trail.count = 0;                        // the room was the new one before the place was
        last = NULL;
    }
    before = *place;
    hasBefore = 1;
    if ( !last || !IsNear( place->x - last->x, place->z - last->z, STEP * longer ) ) {
        Add( place->x, place->z, longer );
    }
}

void Trail_BeginAtDoor( const mapView_t *view )
{
    const viewDoor_t *door;

    if ( !cameByDoor || !trail.count ) {
        return;
    }
    cameByDoor = 0;
    door = DoorAt( view, trail.steps[0].x, trail.steps[0].z, FROM_DOOR );
    if ( door && trail.count < TRAIL_LONG ) {
        memmove( &trail.steps[1], &trail.steps[0], trail.count++ * sizeof( trail.steps[0] ) );
        trail.steps[0] = (trailStep_t){ door->x, door->z, trail.steps[1].number - 1, 1 };
    }
}

/* ===== Save states (state.h) ===== */

STATE_PART( 1, trail, before, hasBefore, cameByDoor );
