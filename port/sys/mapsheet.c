// mapsheet.c -- a tool: the maps of all rooms of the map the party is in, as pictures, in each of the looks (mapdraw.h)
//
// The command "map SIZE NAME" of a play (play.c) writes NAME.txt, what mapview.c has read, and NAME-rNN-LOOK.png for each room NN,
// with SIZE dots for a tile; SIZE 0: only the text. port/tests/mapsheet.py goes to every map with it. A disk has an end: a picture has at most
// a million dots, and more than 40 MB for one map stop the program.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "mapdraw.h"

#define MOST_DOTS       ( 1024 * 1024 )
#define MOST_WRITTEN    ( 40 << 20 )

static mapView_t    view;

static struct { const char *name; int size; } wanted;

static void Write( void )
{
    static const char *const looks[LOOKS + 1] = { "tiles", "flat", "mixed", "plain" };   // the last: as dark as it is, without marks
    static const char *const marks[] = { "chest", "open", "hidden", "fastdraw", "person", "town", "unknown" };     // markKind_t
    static mapView_t other;
    char    path[300], contents[40];
    FILE    *file;
    int     i, look;
    unsigned written = 0;
    viewCount_t chests, hidden;

    MapView_Read( &view );
    snprintf( path, sizeof( path ), "%s.txt", wanted.name );
    file = fopen( path, "w" );
    if ( !file ) {
        Port_Stop( "map: %s cannot be written", path );
    }
    fprintf( file, "map %d room %d area %d world %d leader %d %d %d height %d shown %d\n", view.map, view.room, view.area,
             view.world, view.leaderX, view.leaderZ, view.direction, view.height, MapView_IsShown() );
    for ( i = 0; i < view.doorCount; i++ ) {
        viewDoor_t *d = &view.doors[i];

        fprintf( file, "door %d %d %d %d height %d to %d %d %d area %d\n", d->x, d->z, d->w, d->h, d->height, d->map, d->toX,
                 d->toZ, d->area );
    }
    for ( i = 0; i < view.markCount; i++ ) {
        MapView_ReadContents( &view.marks[i], contents, sizeof( contents ) );
        fprintf( file, "%s %d %d height %d actor %d: %s\n", marks[view.marks[i].kind], view.marks[i].x, view.marks[i].z,
                 view.marks[i].height, view.marks[i].actor, contents );
    }
    MapView_Count( &chests, &hidden );
    fprintf( file, "count chests %d of %d hidden %d of %d\n", chests.found, chests.all, hidden.found, hidden.all );
    other = view;
    for ( i = 0; i < VIEW_ROOMS && wanted.size; i++ ) {
        viewRoom_t *r = &view.rooms[i];

        if ( r->x1 <= r->x0 || r->z1 <= r->z0 ) {
            continue;
        }
        MapView_ReadLayers( &other, i );
        fprintf( file, "room %d %d %d %d %d layer %d %d %d moves %d order %d %d\n", i, r->x0, r->z0, r->x1, r->z1, other.layers[1].isDrawn,
                 other.layers[1].shiftX, other.layers[1].shiftZ, other.layers[1].moves, other.layers[0].order, other.layers[1].order );
        for ( look = 0; look <= LOOKS; look++ ) {
            int             tiles = ( r->x1 - r->x0 ) * ( r->z1 - r->z0 ), plain = look == LOOKS;
            int             size = tiles * wanted.size * wanted.size <= MOST_DOTS ? wanted.size : tiles * 25 <= MOST_DOTS ? 5 : 3;
            int             w = ( r->x1 - r->x0 ) * size, h = ( r->z1 - r->z0 ) * size;
            mapDrawing_t    to = {
                .w = w, .h = h, .size = size, .mark = plain ? 0 : size > 5 ? size * 2 / 3 : 3, .line = size > 8 ? size / 8 : 1,
                .look = plain ? LOOK_TILES : look, .plain = plain, .chests = 1, .hidden = 1, .people = 1
            };

            if ( w <= 0 || h <= 0 || w > MOST_DOTS / h ) {
                Port_Stop( "map: room %d of map %d cannot be %d x %d dots", i, view.map, w, h );
            }
            to.dots = calloc( w * h, 4 );
            if ( !to.dots ) {
                Port_Stop( "map: no memory" );
            }
            other.room = i;
            MapDraw_Forget();
            MapDraw( &to, &other, r );
            snprintf( path, sizeof( path ), "%s-r%02d-%s.png", wanted.name, i, looks[look] );
            written += Screen_WritePicture( path, to.dots, w, h );
            if ( written > MOST_WRITTEN ) {
                Port_Stop( "map: the pictures of map %d are more than 40 MB", view.map );
            }
            free( to.dots );
        }
    }
    fclose( file );
}

void MapSheet_Write( const char *name, int size )
{
    wanted.name = name;
    wanted.size = size;
    Port_Apart( Write );
}
