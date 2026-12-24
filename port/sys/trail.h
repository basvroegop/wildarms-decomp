// trail.h -- the last steps of the party (trail.c)
#ifndef TRAIL_H
#define TRAIL_H

#include "../include/mapview.h"

#define TRAIL_LONG      32                      // steps, each about a tile

typedef struct {
    int x, z;                                   // in dots of the map
    int number;                                 // of the step: how long ago it was
    int isMain;                                 // far enough from the others for a map on which a tile is two dots
} trailStep_t;

typedef struct {
    int         count, last;                    // the number of the last step
    trailStep_t steps[TRAIL_LONG];              // the oldest comes first
} trail_t;

void Trail_Follow( const viewPlace_t *place, const mapView_t *seen );   // at every picture in which there is one
void Trail_BeginAtDoor( const mapView_t *view );                        // of a room that the party has just come into
void Trail_Forget( void );
const trail_t *Trail_Get( void );

#endif
