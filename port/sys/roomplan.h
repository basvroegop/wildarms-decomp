// roomplan.h -- where each room of a map goes when all of them are shown beside each other (roomplan.c)
#ifndef ROOMPLAN_H
#define ROOMPLAN_H

#include "../include/mapview.h"

// a way from one room to another: from a door to where one stands behind it, or to the door there that leads back
typedef struct {
    int     from, to;                       // rooms
    int     fromX, fromZ, toX, toZ;         // in dots of the map
    int     isBoth;                         // there is a door at the other end too
} roomLink_t;

typedef struct {
    int         count;
    int         rooms[VIEW_ROOMS];          // their numbers
    int         x[VIEW_ROOMS], z[VIEW_ROOMS];           // by the room's number: where its upper left corner goes, in tiles
    int         linkCount;
    roomLink_t  links[VIEW_DOORS];
} roomPlan_t;

int  RoomPlan_HasDoor( const mapView_t *view, int room );       // or a door leads to it
// All rooms that have a door or that a door leads to, and those of which isKnown says that the party has been there.
// Making the plan can take longer than a frame may: it goes on with every RoomPlan_Step, for as long as that gives 1.
void RoomPlan_Begin( roomPlan_t *plan, const mapView_t *view, const int *isKnown );
int  RoomPlan_Step( void );

#endif
