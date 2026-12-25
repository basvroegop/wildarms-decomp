// scene.c -- what the shapes of a battle's picture belong to, for the picture between two (port/psyq/between.c)
#include "common.h"
#include "main/main.h"
#include "main/btl_local.h"
#include "main/btl_main.h"
#include "scene.h"

#define offsetof( type, member )    __builtin_offsetof( type, member )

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

s32 Scene_IsOnScreen( const void *turn )
{
    s32 i;

    if ( ( i = IndexIn( btlAnimObjs, SPRITES, turn ) ) >= 0 ) {
        return ( btlAnimObjs[i].flags & AOF_SCREEN ) != 0;
    }
    i = IndexIn( btlLineSets, LINE_SETS, turn );
    return i >= 0 && !( btlLineSets[i].flags & LSF_WORLD );
}

/* ===== What goes along with a fighter: the numbers of a hit, the mark over who is chosen ===== */

#define NUMBERS         11

static s8       numberOf[NUMBER_SHAPES];        // the fighter each sprite of btlNumPrims belongs to

// Which number a sprite is of is written nowhere: Btl_DrawNums gives them out one number after the other. It has just run, and
// may have ended some of the numbers it has drawn.
void Scene_NextPicture( void )
{
    static u8   wasLive[NUMBERS];
    s32         i, j, count = 0;

    for ( i = 0; i < NUMBERS; i++ ) {
        const btlNum_t  *num = &btlCtx->nums[i];
        s32             isOne = num->kind >= 4 && num->kind <= 6 && btlObjs[num->objId].depth > 0;

        if ( ( num->state != 0 || wasLive[i] ) && ( num->kind == 0 || isOne ) ) {
            for ( j = 0; j < num->count && count < NUMBER_SHAPES; j++ ) {
                numberOf[count++] = isOne ? num->objId : -1;
            }
        }
        wasLive[i] = num->state != 0;
    }
    while ( count < NUMBER_SHAPES ) {
        numberOf[count++] = -1;
    }
}

// The mark of Btl_DrawTargetCursor, 16 x 16 dots, which lies over a fighter's place.
static s32 MarkFollows( const SPRT *p )
{
    s32 i;

    if ( ( p->code & 0xFC ) == 0x64 && p->w == 16 && p->h == 16 && p->v0 == 0xA0 && p->clut == getClut( 0x3D0, 0x109 ) ) {
        for ( i = 0; i < FIGHTERS; i++ ) {
            if ( p->x0 + 8 == btlObjs[i].screen.xy.vx && p->y0 + 32 == btlObjs[i].screen.xy.vy ) {
                return i;
            }
        }
    }
    return -1;
}

s32 Scene_Follows( const u_long *word )
{
    s32 buf, i;

    for ( buf = 0; buf < 2; buf++ ) {
        if ( ( i = IndexIn( btlNumPrims[buf], NUMBER_SHAPES, word ) ) >= 0 ) {
            return numberOf[i];
        }
    }
    return MarkFollows( (const SPRT *)( word - 1 ) );
}

void Scene_OnScreen( s32 fighter, s16 place[2] )
{
    place[0] = btlObjs[fighter].screen.xy.vx;
    place[1] = btlObjs[fighter].screen.xy.vy;
}

/* ===== Where things are ===== */

// How far a move goes in a picture, all three ways together; the whole way where it is not a steady one.
static s32 StepOf( const btlMove_t *move )
{
    s32 x = move->from.vx - move->to.vx, y = move->from.vy - move->to.vy, z = move->from.vz - move->to.vz;

    x = abs( x ) + abs( y ) + abs( z );
    return move->ease != 0 ? x : move->frames ? x / move->frames : 0;
}

int Scene_FighterStep( int fighter )
{
    const btlGroups_t   *groups = &btlCtx->groups;
    s32                 i, j;

    for ( i = -1; i < groups->count; i++ ) {
        const btlGroup_t *group = &groups->group[i < 0 ? GROUP_PARTY : groups->ids[i]];

        for ( j = 0; j < group->count; j++ ) {
            const btlUnit_t *unit = &group->unit[group->ids[j]];

            if ( unit->objId == fighter ) {
                return StepOf( &unit->move ) / 256;
            }
        }
    }
    return -1;
}

void Scene_Camera( int i, int place[3], int *step )
{
    const btlMove_t *move = &btlCtx->cam.moves[i];

    place[0] = move->pos.vx;
    place[1] = move->pos.vy;
    place[2] = move->pos.vz;
    *step = StepOf( move );
}

void Scene_Place( const void *turn, int place[3] )
{
    const view_t *view = (const view_t *)( (const char *)turn - offsetof( view_t, rot ) );

    place[0] = view->trans.vx;
    place[1] = view->trans.vy;
    place[2] = view->trans.vz;
}
