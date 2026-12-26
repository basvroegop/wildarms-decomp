// maplabels.c -- words beside marks on a map: what is in the chests on the large map, what the towns are called on that of the world
//
// Chests often stand side by side, a few dots from each other, and a name is ten times as wide. So a label goes to the free place that is
// nearest to its mark, and a thin line joins the two. A place is free when it covers no other label, no chest and not the leader; one
// whose line runs through another label, mark or line counts as farther away. When all have a place, two that are still in each
// other's way look for places again, the later one first. All of it is worked out once, when the map opens, in places of the map: when
// the map moves the labels move along.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "maplabels.h"
#include "mapshops.h"

#define LETTERS         24
#define BORDER          2                       // of the console's dots, around the text
#define GRID            3                       // between two places that are tried
#define FARTHEST        110                     // from the mark of a chest
#define CROSSING        30                      // a line through something counts as so much farther
#define ROUNDS          2                       // each label is placed again when the others have their places

#define BOX_COLOUR      0x101018
#define LINE_COLOUR     0xD8D8E0

typedef struct {
    int x0, z0, x1, z1;
} box_t;

typedef struct {
    char    text[LETTERS + 1];
    int     x, z;                               // the middle of its mark
    markKind_t kind;                            // the mark's
    int     letters;                            // their colour
    int     nameLength;                         // the letters that are always shown
    unsigned services;                          // a bit for each that has its symbol under the text
    int     isPlaced, isShown;
    box_t   box;
    int     cost;                               // how far from its mark, and what is in the way
} label_t;

static label_t      labels[VIEW_MARKS];
static int          labelCount;
static box_t        taken[VIEW_MARKS + 1];      // the leader and the marks
static int          takenCount;
static int          drawnX, drawnZ;             // where the map began in the last picture
static int          detail, markSize, lineSize, reach;
static int          hasNumbers;

static int Overlap( const box_t *a, const box_t *b )
{
    return a->x0 < b->x1 && b->x0 < a->x1 && a->z0 < b->z1 && b->z0 < a->z1;
}

static box_t Around( int x, int z, int half )
{
    return (box_t){ x - half, z - half, x + half, z + half };
}

// The place of a box that is nearest to x.
static int Nearest( int x, int from, int to )
{
    return x < from ? from : x > to - 1 ? to - 1 : x;
}

static int IsIn( const box_t *box, int x, int z )
{
    return x >= box->x0 && x < box->x1 && z >= box->z0 && z < box->z1;
}

// Whether the line between a mark and its label's box goes through another box.
static int Crosses( const label_t *label, const box_t *own, const box_t *box )
{
    int toX = Nearest( label->x, own->x0, own->x1 ), toZ = Nearest( label->z, own->z0, own->z1 ), step;

    if ( ( toX < box->x0 && label->x < box->x0 ) || ( toX >= box->x1 && label->x >= box->x1 )
         || ( toZ < box->z0 && label->z < box->z0 ) || ( toZ >= box->z1 && label->z >= box->z1 ) ) {
        return 0;                               // all of it lies on one side
    }
    for ( step = 1; step < 32; step++ ) {
        if ( IsIn( box, label->x + ( toX - label->x ) * step / 32, label->z + ( toZ - label->z ) * step / 32 ) ) {
            return 1;
        }
    }
    return 0;
}

// Whether a box can be the label's: it covers nothing.
static int IsFree( const label_t *label, const box_t *box )
{
    box_t   wider = { box->x0 - detail, box->z0 - detail, box->x1 + detail, box->z1 + detail };     // two of them do not touch
    int     i;

    for ( i = 0; i < takenCount; i++ ) {
        if ( Overlap( box, &taken[i] ) ) {
            return 0;
        }
    }
    for ( i = 0; i < labelCount; i++ ) {
        if ( &labels[i] != label && labels[i].isPlaced && Overlap( &wider, &labels[i].box ) ) {
            return 0;
        }
    }
    return 1;
}

// On which side of the line from a to b the place p is.
static int Side( int aX, int aZ, int bX, int bZ, int pX, int pZ )
{
    int product = ( bX - aX ) * ( pZ - aZ ) - ( bZ - aZ ) * ( pX - aX );

    return product < 0 ? -1 : product > 0;
}

static int DoLinesCross( const label_t *a, const box_t *aBox, const label_t *b )
{
    int aX = Nearest( a->x, aBox->x0, aBox->x1 ), aZ = Nearest( a->z, aBox->z0, aBox->z1 );
    int bX = Nearest( b->x, b->box.x0, b->box.x1 ), bZ = Nearest( b->z, b->box.z0, b->box.z1 );

    return Side( a->x, a->z, aX, aZ, b->x, b->z ) * Side( a->x, a->z, aX, aZ, bX, bZ ) < 0
           && Side( b->x, b->z, bX, bZ, a->x, a->z ) * Side( b->x, b->z, bX, bZ, aX, aZ ) < 0;
}

// How often the label's line would go through something, or the box lie on the line of another one.
static int Crossings( const label_t *label, const box_t *box )
{
    int count = 0, i;

    for ( i = 0; i < takenCount; i++ ) {
        count += !IsIn( &taken[i], label->x, label->z ) && Crosses( label, box, &taken[i] );
    }
    for ( i = 0; i < labelCount; i++ ) {
        if ( &labels[i] != label && labels[i].isPlaced ) {
            count += Crosses( label, box, &labels[i].box ) + Crosses( &labels[i], &labels[i].box, box )
                     + DoLinesCross( label, box, &labels[i] );
        }
    }
    return count;
}

static int WidthOf( const label_t *label, int letters )
{
    int text = letters * MENU_LETTER_STEP + 1, symbols = __builtin_popcount( label->services ) * SYMBOL_STEP + 1;

    return ( ( text > symbols ? text : symbols ) + 2 * BORDER ) * detail;
}

static int Width( const label_t *label )
{
    return WidthOf( label, strlen( label->text ) );
}

// What is drawn of its box: without the numbers the side that is nearer to the mark.
static box_t ShownBox( const label_t *label )
{
    box_t   box = label->box;
    int     w = WidthOf( label, label->nameLength ), x;

    if ( !hasNumbers ) {
        x = label->x - w / 2;
        box.x0 = x < box.x0 ? box.x0 : x > box.x1 - w ? box.x1 - w : x;
        box.x1 = box.x0 + w;
    }
    return box;
}

static int Height( const label_t *label )
{
    return ( MENU_LETTER_H + 1 + ( label->services ? SHOP_SYMBOL + 1 : 0 ) ) * detail;
}

static int Costs( label_t *label )
{
    if ( label->isPlaced ) {
        label->cost = abs( Nearest( label->x, label->box.x0, label->box.x1 ) - label->x )
                      + abs( Nearest( label->z, label->box.z0, label->box.z1 ) - label->z ) + Crossings( label, &label->box ) * CROSSING * detail;
    }
    return label->cost;
}

static void Place( label_t *label, const labelSpace_t *space )
{
    int w = Width( label ), h = Height( label );
    int far = reach * detail, step = GRID * detail, best = far, x, z;

    // Where it was, if it can stay there: only a better place is looked for then, and most of them are passed over at once.
    label->isPlaced = label->box.x1 > label->box.x0 && IsFree( label, &label->box );
    label->cost = 2 * far;                      // of none
    if ( Costs( label ) < best ) {
        best = label->cost;
    }
    for ( z = label->z - h / 2 - far / step * step; z <= label->z + far; z += step ) {
        for ( x = label->x - w - far / step * step; x <= label->x + far; x += step ) {
            box_t   box = { x, z, x + w, z + h };
            int     cost = abs( Nearest( label->x, box.x0, box.x1 ) - label->x ) + abs( Nearest( label->z, box.z0, box.z1 ) - label->z );

            if ( cost >= best || box.x0 < space->x0 || box.z0 < space->z0 || box.x1 > space->x1 || box.z1 > space->z1
                 || !IsFree( label, &box ) ) {
                continue;
            }
            cost += Crossings( label, &box ) * CROSSING * detail;
            if ( cost < best ) {
                best = label->cost = cost;
                label->box = box;
                label->isPlaced = 1;
            }
        }
    }
}

// Whether they can be in each other's way.
static int AreNear( const label_t *a, const label_t *b )
{
    int x = abs( a->x - b->x ), z = abs( a->z - b->z );

    return x < 2 * reach * detail + Width( a ) + Width( b ) && z < 2 * reach * detail + Height( a ) + Height( b );
}

static void PlaceAgain( label_t *first, label_t *second, const labelSpace_t *space )
{
    label_t oldFirst = *first, oldSecond = *second;
    int     cost;

    if ( !AreNear( first, second ) ) {
        return;
    }
    cost = Costs( first ) + Costs( second );

    if ( cost < CROSSING * detail ) {
        return;                                 // nothing is in the way of either
    }
    first->isPlaced = 0;
    Place( second, space );
    Place( first, space );
    if ( Costs( first ) + Costs( second ) >= cost ) {
        *first = oldFirst;
        *second = oldSecond;
    }
}

// For a label that has found no place: it comes before those around it, which look for others then. If one of them finds none, it is all as
// it was, and this one goes farther away.
static void MakeRoom( label_t *label, const labelSpace_t *space )
{
    static label_t  old[VIEW_MARKS];
    int             isWorse = 0, i;

    memcpy( old, labels, sizeof( old ) );
    for ( i = 0; i < labelCount; i++ ) {
        labels[i].isPlaced &= !AreNear( label, &labels[i] );
    }
    Place( label, space );
    for ( i = 0; i < labelCount; i++ ) {
        if ( !labels[i].isPlaced && &labels[i] != label ) {
            Place( &labels[i], space );
            isWorse |= old[i].isPlaced && !labels[i].isPlaced;
        }
    }
    if ( isWorse || !label->isPlaced ) {
        memcpy( labels, old, sizeof( old ) );
        reach *= 2;
        Place( label, space );
        reach /= 2;
    }
}

static int      begun;                          // how often

int MapLabels_Number( void )
{
    return begun;
}

void MapLabels_Begin( int by, int mark, int line, int farthest )
{
    begun++;
    detail = by;
    markSize = mark;
    lineSize = line;
    reach = farthest;
    labelCount = takenCount = 0;
    hasNumbers = 1;
}

void MapLabels_Avoid( int x, int z, int half )
{
    if ( takenCount < VIEW_MARKS + 1 ) {
        taken[takenCount++] = Around( x, z, half );
    }
}

void MapLabels_AddIn( const char *text, int x, int z, markKind_t kind, int letters )
{
    label_t *label = &labels[labelCount];

    MapLabels_Avoid( x, z, markSize / 2 + 2 * lineSize );
    if ( text[0] && labelCount < VIEW_MARKS ) {
        *label = (label_t){ .x = x, .z = z, .kind = kind, .letters = letters, .nameLength = strlen( text ) };
        snprintf( label->text, sizeof( label->text ), "%s", text );
        labelCount++;
    }
}

void MapLabels_Name( int length )
{
    if ( labelCount > 0 && length < labels[labelCount - 1].nameLength ) {
        labels[labelCount - 1].nameLength = length;
    }
}

void MapLabels_ShowNumbers( int areShown )
{
    hasNumbers = areShown;
}

void MapLabels_Services( unsigned services )
{
    if ( labelCount > 0 ) {
        labels[labelCount - 1].services = services;
    }
}

void MapLabels_Add( const char *text, int x, int z, markKind_t kind )
{
    MapLabels_AddIn( text, x, z, kind, LETTERS_WHITE );
}

void MapLabels_Arrange( const labelSpace_t *space )
{
    int i, j;

    for ( i = 0; i < labelCount * ROUNDS; i++ ) {
        Place( &labels[i % labelCount], space );
    }
    for ( i = 0; i < labelCount; i++ ) {
        for ( j = 0; j < labelCount; j++ ) {
            if ( i != j ) {
                PlaceAgain( &labels[i], &labels[j], space );
            }
        }
    }
    for ( i = 0; i < labelCount; i++ ) {
        if ( !labels[i].isPlaced ) {
            MakeRoom( &labels[i], space );
        }
    }
    for ( i = 0; i < labelCount; i++ ) {
        Log_Print( LOG_SYS, labels[i].isPlaced ? "map: %s at %d %d, its mark at %d %d, to %d %d" : "map: no place for %s", labels[i].text,
                   labels[i].box.x0, labels[i].box.z0, labels[i].x, labels[i].z, labels[i].box.x1, labels[i].box.z1 );
    }
}

void MapLabels_Place( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part, const labelSpace_t *space, int by )
{
    char    text[LETTERS + 1];
    int     i, x, z;

    MapLabels_Begin( by, to->mark, to->line, FARTHEST );
    x = ( view->leaderX - part->x0 * 16 ) * to->size / 16;
    z = ( view->leaderZ - part->z0 * 16 ) * to->size / 16;
    MapLabels_Avoid( x, z, to->mark * 3 / 2 );
    for ( i = 0; i < view->markCount; i++ ) {
        const viewMark_t *mark = &view->marks[i];

        if ( mark->kind != MARK_PERSON && MapDraw_MarkPlace( to, part, mark, &x, &z ) ) {
            MapView_ReadContents( mark, text, sizeof( text ) );
            MapLabels_Add( text, x, z, mark->kind );
        }
    }
    MapLabels_Arrange( space );
}

static void Fill( unsigned *dots, int w, int h, int x0, int z0, int x1, int z1, unsigned colour )
{
    int x, z;

    for ( z = z0 < 0 ? 0 : z0; z < z1 && z < h; z++ ) {
        for ( x = x0 < 0 ? 0 : x0; x < x1 && x < w; x++ ) {
            dots[z * w + x] = colour;
        }
    }
}

// As behind a label that says something, but the map can be seen through it.
static void Shade( unsigned *dots, int w, int h, int x0, int z0, int x1, int z1 )
{
    int x, z;

    for ( z = z0 < 0 ? 0 : z0; z < z1 && z < h; z++ ) {
        for ( x = x0 < 0 ? 0 : x0; x < x1 && x < w; x++ ) {
            dots[z * w + x] = dots[z * w + x] >> 1 & 0x7F7F7F;
        }
    }
}

static void DrawLine( unsigned *dots, int w, int h, int x0, int z0, int x1, int z1 )
{
    int most = abs( x1 - x0 ) > abs( z1 - z0 ) ? abs( x1 - x0 ) : abs( z1 - z0 ), i, dark;

    for ( dark = 1; dark >= 0; dark-- ) {       // with a dark edge, as all that lies on the map
        for ( i = 0; i <= most; i++ ) {
            int x = x0 + ( x1 - x0 ) * i / ( most ? most : 1 ), z = z0 + ( z1 - z0 ) * i / ( most ? most : 1 );

            Fill( dots, w, h, x - dark * detail, z - dark * detail, x + detail + dark * detail, z + detail + dark * detail,
                  dark ? BOX_COLOUR : LINE_COLOUR );
        }
    }
}

static void DrawSymbols( unsigned *dots, int w, int h, const label_t *label, int x, int z )
{
    int i;

    for ( i = 0; i < SERVICES; i++ ) {
        if ( label->services >> i & 1 ) {
            MapShops_Symbol( dots, w, h, i, x, z, detail );
            x += SYMBOL_STEP * detail;
        }
    }
}

void MapLabels_Draw( unsigned *dots, int w, int h, int x, int z, const labelSpace_t *shown )
{
    int i;

    drawnX = x;
    drawnZ = z;
    for ( i = 0; i < labelCount; i++ ) {
        label_t *label = &labels[i];

        label->isShown = label->isPlaced && label->x >= shown->x0 && label->z >= shown->z0 && label->x < shown->x1 && label->z < shown->z1;
        if ( label->isShown ) {
            box_t box = ShownBox( label );

            DrawLine( dots, w, h, x + label->x, z + label->z, x + Nearest( label->x, box.x0, box.x1 ), z + Nearest( label->z, box.z0, box.z1 ) );
        }
    }
    for ( i = 0; i < labelCount; i++ ) {        // the marks lie over the lines
        if ( labels[i].isShown ) {
            MapDraw_Mark( dots, w, h, labels[i].kind, x + labels[i].x - markSize / 2,
                          z + labels[i].z - markSize / 2, markSize, lineSize );
        }
    }
    for ( i = 0; i < labelCount; i++ ) {
        const label_t   *label = &labels[i];
        box_t           shownBox = ShownBox( label ), *box = &shownBox;
        char            text[LETTERS + 1];

        if ( label->isShown ) {
            snprintf( text, sizeof( text ), "%.*s", hasNumbers ? LETTERS : label->nameLength, label->text );
            if ( label->kind == MARK_UNKNOWN_TOWN ) {
                Shade( dots, w, h, x + box->x0, z + box->z0, x + box->x1, z + box->z1 );
            } else {
                Fill( dots, w, h, x + box->x0, z + box->z0, x + box->x1, z + box->z1, BOX_COLOUR );
            }
            SetMenu_WriteIn( dots, w, h, x + box->x0 + BORDER * detail, z + box->z0 + detail / 2, detail, hasNumbers ? label->letters : LETTERS_WHITE,
                             text );
            DrawSymbols( dots, w, h, label, x + box->x0 + BORDER * detail, z + box->z0 + ( MENU_LETTER_H + 1 ) * detail );
        }
    }
}

int MapLabels_Covers( int x0, int y0, int x1, int y1 )
{
    box_t   part = { x0 - drawnX, y0 - drawnZ, x1 - drawnX, y1 - drawnZ };
    int     i;

    for ( i = 0; i < labelCount; i++ ) {
        box_t mark = Around( labels[i].x, labels[i].z, markSize / 2 + lineSize );

        if ( labels[i].isShown && ( Overlap( &part, &labels[i].box ) || Overlap( &part, &mark ) ) ) {
            return 1;
        }
    }
    return 0;
}
