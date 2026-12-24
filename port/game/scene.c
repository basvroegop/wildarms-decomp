// scene.c -- what the shapes of a battle's picture belong to, for the picture between two (port/psyq/between.c)
#include "common.h"
#include "main/main.h"
#include "main/btl_local.h"
#include "main/btl_main.h"
#include "scene.h"

#define offsetof( type, member )    __builtin_offsetof( type, member )

#define FIGHTERS        12
#define SPRITES         72
#define MODELS          72
#define LINE_SETS       16
#define NUMBER_SHAPES   50

s32 Scene_IsBattle( void )
{
    return ( runFlags & RUNF_BATTLE ) && btlLoadState == -1;
}

// Which record of a table a pointer lies in, or -1.
#define IndexIn( table, count, p )                                                                  \
    ( (u32)( p ) - (u32)( table ) < ( count ) * sizeof( *( table ) )                                \
        ? (s32)( ( (u32)( p ) - (u32)( table ) ) / sizeof( *( table ) ) ) : -1 )

thing_t Scene_KindOf( const void *turn, int *number )
{
    *number = 0;
    if ( turn == &btlCtx->fieldView.rot ) {
        return THING_FIELD;
    }
    if ( ( *number = IndexIn( btlObjs, FIGHTERS, turn ) ) >= 0 ) {
        return THING_FIGHTER;
    }
    if ( ( *number = IndexIn( btlAnimObjs, SPRITES, turn ) ) >= 0 ) {
        return THING_SPRITE;
    }
    if ( ( *number = IndexIn( btlModels, MODELS, turn ) ) >= 0 ) {
        return THING_MODEL;
    }
    if ( ( *number = IndexIn( btlLineSets, LINE_SETS, turn ) ) >= 0 ) {
        return THING_LINES;
    }
    *number = 0;
    return THING_OTHER;
}

const char *Scene_ShapeName( const void *word )
{
    if ( IndexIn( &btlBackdrops[0][0], 4, word ) >= 0 ) {
        return "backdrop";
    }
    if ( IndexIn( btlNumPrims[0], NUMBER_SHAPES, word ) >= 0 || IndexIn( btlNumPrims[1], NUMBER_SHAPES, word ) >= 0 ) {
        return "number";
    }
    if ( IndexIn( quadLists[0].quads, 256, word ) >= 0 ) {
        return "sprite, not placed";
    }
    return "interface";
}

void Scene_Camera( int i, int place[3], int *step )
{
    const btlMove_t *move = &btlCtx->cam.moves[i];
    s32             x = move->from.vx - move->to.vx, y = move->from.vy - move->to.vy, z = move->from.vz - move->to.vz;

    place[0] = move->pos.vx;
    place[1] = move->pos.vy;
    place[2] = move->pos.vz;
    x = abs( x ) + abs( y ) + abs( z );
    *step = move->frames ? x / move->frames : 0;
}

void Scene_Place( const void *turn, int place[3] )
{
    const view_t *view = (const view_t *)( (const char *)turn - offsetof( view_t, rot ) );

    place[0] = view->trans.vx;
    place[1] = view->trans.vy;
    place[2] = view->trans.vz;
}
