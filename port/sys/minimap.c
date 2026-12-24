// minimap.c -- study
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "mapdraw.h"

static mapView_t    view;

static struct { const char *name; int size; } wanted;

static void Write( void )
{
    static const char *const looks[LOOKS] = { "tiles", "flat", "mixed" };
    static mapView_t other;
    char    path[300];
    FILE    *file;
    int     i, look;
    unsigned written = 0;

    MapView_Read( &view );
    snprintf( path, sizeof( path ), "%s.txt", wanted.name );
    file = fopen( path, "w" );
    fprintf( file, "map %d room %d area %d world %d leader %d %d %d height %d shown %d\n", view.map, view.room, view.area,
             view.world, view.leaderX, view.leaderZ, view.direction, view.height, MapView_IsShown() );
    for ( i = 0; i < view.doorCount; i++ ) {
        viewDoor_t *d = &view.doors[i];

        fprintf( file, "door %d %d %d %d height %d to %d %d %d area %d\n", d->x, d->z, d->w, d->h, d->height, d->map, d->toX,
                 d->toZ, d->area );
    }
    other = view;
    for ( i = 0; i < VIEW_ROOMS; i++ ) {
        viewRoom_t *r = &view.rooms[i];

        if ( r->x1 <= r->x0 || r->z1 <= r->z0 ) {
            continue;
        }
        MapView_ReadLayers( &other, i );
        fprintf( file, "room %d %d %d %d %d layer %d %d %d moves %d order %d %d\n", i, r->x0, r->z0, r->x1, r->z1, other.layers[1].isDrawn,
                 other.layers[1].shiftX, other.layers[1].shiftZ, other.layers[1].moves, other.layers[0].order, other.layers[1].order );
        for ( look = 0; look < LOOKS; look++ ) {
            int             tiles = ( r->x1 - r->x0 ) * ( r->z1 - r->z0 );
            int             size = tiles * wanted.size * wanted.size <= 1024 * 1024 ? wanted.size : tiles * 25 <= 1024 * 1024 ? 5 : 3;
            int             w = ( r->x1 - r->x0 ) * size, h = ( r->z1 - r->z0 ) * size;
            const int       most = 1024 * 1024;         // dots of one picture
            mapDrawing_t    to = { NULL, w, h, size, 0, 0, size > 5 ? size * 2 / 3 : 3, size > 8 ? size / 8 : 1, look, NULL };

            if ( w <= 0 || h <= 0 || w > most / h ) {
                Port_Stop( "map: room %d of map %d cannot be %d x %d dots", i, view.map, w, h );
            }
            to.dots = calloc( w * h, 4 );
            if ( !to.dots ) {
                Port_Stop( "map: no memory" );
            }
            MapDraw( &to, &other, r );
            snprintf( path, sizeof( path ), "%s-r%02d-%s.png", wanted.name, i, looks[look] );
            written += Screen_WritePicture( path, to.dots, w, h );
            if ( written > 40 << 20 ) {
                Port_Stop( "map: the pictures of map %d are more than 40 MB", view.map );
            }
            free( to.dots );
        }
    }
    fclose( file );
}

void MiniMap_Write( const char *name, int size )
{
    wanted.name = name;
    wanted.size = size;
    Port_Apart( Write );
}
