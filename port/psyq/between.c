// between.c -- which corner of a battle's picture is which one of the picture before
//
// A battle shows 30 pictures a second. For one between two of them the port has to know, for every shape, where it was
// before. The primitives do not tell: the game has two sets of them, gives most out anew for every picture, and leaves out
// what turns its back. But nearly every corner comes out of the geometry unit, and that is where it is noted: the vector's
// address names it, together with the thing it belongs to, which is the last record whose rotation the game made into a
// matrix. Kept is where the corner stands before the eye, so the middle can be taken before the projection.
//
// - Corners of faces that are left out are noted as well, so a face that has just turned to the eye has its place too.
// - A sprite's vectors stand on the stack for a moment and change when its picture does. So of a thing with such vectors the matrix
//   is kept, and where they were follows from that: the shape is always the new one, only its place is in the middle.
// - A thing that turns over from one picture to the next is the new one as well, with only its place in the middle.
// - What jumps has no middle. The camera and the things have moves with a known step in the game; what goes much further than
//   that, and than in the picture before, was put there.
#include <string.h>
#include "port.h"
#include "gte.h"
#include "between.h"
#include "corners.h"
#include "../game/scene.h"
#include "../game/idle.h"

#define CORNERS         ( 1 << 15 )
#define STORED          ( RAM_SIZE / 4 )        // every word a place can be stored in
#define THINGS          512
#define SHAPES          6000
#define SHAPE_WORDS     12

int             betweenOn;
#ifndef __wasm__
unsigned        besideStack[BESIDE_WORDS] __attribute__(( aligned( 16 ) )), *besideGame;
#endif

typedef struct {
    const unsigned long *word;
    unsigned long   words[SHAPE_WORDS];         // as it was: the game reuses it
    int             length, corners;
    vertex_t        *corner[4];                 // all of them, or none
} shape_t;

static vertex_t     *corners;
static unsigned short *stored;                  // which corner stands in a word, counted from 1
static scene_t      things[THINGS];
static shape_t      *shapes[2];                 // of this list and the one before
static int          shapeCount[2];
static int          picture = 1;                // the one that is being put together
static scene_t      *thing;
static scene_t      *ground;
static int          vectors;                    // of this thing, that were not in the console's memory
static int          cornerCount, thingCount;
static int          fresh;                      // everything known is to be forgotten


#define MOST_ALONG      100                     // dots a number goes along with a fighter in a picture
static struct { short now[2], before[2]; } onScreen[FIGHTERS];     // where the game has the fighters

/* ===== The things ===== */

void Between_NoteThing( const void *turn )
{
    unsigned at;

    if ( !Mem_IsRam( turn, 8 ) ) {
        turn = Idle_Home( turn );
    }
    if ( !Mem_IsRam( turn, 8 ) || ( thing && thing->turn == turn && thing->picture == picture ) ) {
        return;
    }
    for ( at = (unsigned)turn * 0x9E3779B1u >> 20;; at++ ) {
        thing = &things[at % THINGS];
        if ( thing->turn == turn ) {
            break;
        }
        if ( !thing->turn ) {
            if ( thingCount++ > THINGS * 3 / 4 ) {
                fresh = 1;
            }
            thing->turn = turn;
            break;
        }
    }
    vectors = 0;
    if ( thing->picture != picture ) {
        thing->seenBefore = thing->picture;
        thing->picture = picture;
        thing->kind = -1;                       // no vector yet
    }
}

// How far a point went, all three ways together.
static int Went( const int now[3], int place[3] )
{
    int i, went = 0;

    for ( i = 0; i < 3; i++ ) {
        went += now[i] < place[i] ? place[i] - now[i] : now[i] - place[i];
        place[i] = now[i];
    }
    return went;
}

// Whether a thing has turned so far that the straight way back for its corners goes through its middle: more than some 75 degrees
// about one of its axes, or turned inside out.
static int TurnsOver( const scene_t *t )
{
    int i, j;

    for ( i = 0; i < 3; i++ ) {
        double both = 0, now = 0, before = 0;

        for ( j = 0; j < 3; j++ ) {
            both += (double)t->rot[j][i] * t->rotBefore[j][i];
            now += (double)t->rot[j][i] * t->rot[j][i];
            before += (double)t->rotBefore[j][i] * t->rotBefore[j][i];
        }
        if ( now > 0 && before > 0 && ( both < 0 || both * both < now * before / 16 ) ) {
            return 1;
        }
    }
    return 0;
}

#define LEAST_JUMP      40              // of the world's units; a fighter is some 100 high and runs up to 200 a picture
#define LEAST_LEAP      250

static void BeginThing( void )
{
    int place[3], before = thing->went, least = LEAST_JUMP, step;

    thing->kind = Scene_KindOf( thing->turn, &thing->number );
    memcpy( thing->rotBefore, thing->rot, sizeof( thing->rot ) );
    memcpy( thing->transBefore, thing->trans, sizeof( thing->trans ) );
    memcpy( thing->rot, gte.rot, sizeof( thing->rot ) );
    memcpy( thing->trans, gte.trans, sizeof( thing->trans ) );
    Scene_Place( thing->turn, place );
    if ( thing->kind == THING_FIELD ) {
        ground = thing;
    }
    if ( thing->kind == THING_FIGHTER && ( step = Scene_FighterStep( thing->number ) ) >= 0 ) {
        least += step * 3 / 2;
    } else if ( thing->kind == THING_FIGHTER || thing->kind == THING_FIELD ) {
        least = LEAST_LEAP;
    }
    thing->went = Went( place, thing->place );
    if ( thing->seenBefore != picture - 1 ) {
        thing->went = 0;
    }
    thing->turnsOver = thing->seenBefore == picture - 1 && TurnsOver( thing );
    thing->jumps = thing->went > 2 * before + least;
    if ( thing->jumps ) {
        Log_Print( LOG_MID, "thing %d %d jumps by %d, after %d", thing->kind, thing->number, thing->went, before );
    }
}

/* ===== The corners ===== */

static int          isKnown;                    // Between_IsKnown
static int          isRemembered;               // there are corners of the picture before

static struct { int twice, full; } trouble;

// The geometry unit's setting for the picture: the middle of the screen, which shakes with the camera, and the distance to it.
static struct { int x, y, h; } screen, screenBefore;

vertex_t *Between_NoteCorner( int vectorNumber )
{
    const void  *vector = gteNotes.from[vectorNumber];
    const short *v = gte.v[vectorNumber];
    unsigned    at;
    vertex_t    *c;
    int         onStack, i;

    if ( !thing ) {
        return 0;
    }
    if ( thing->kind < 0 ) {
        BeginThing();
    }
    if ( !Mem_IsRam( vector, 8 ) ) {
        vector = Idle_Home( vector );
    }
    onStack = !Mem_IsRam( vector, 8 );
    if ( onStack ) {
        vector = (const void *)++vectors;
    }
    screen.x = gte.ofx;
    screen.y = gte.ofy;
    screen.h = gte.h;
    at = ( (unsigned)vector * 0x9E3779B1u ^ (unsigned)thing * 0x85EBCA6Bu ) >> 7;
    for ( ;; at++ ) {
        c = &corners[at % CORNERS];
        if ( c->picture == 0 ) {
            if ( cornerCount > CORNERS * 3 / 4 ) {
                trouble.full++;
                fresh = 1;
                return 0;
            }
            cornerCount++;
            c->thing = thing;
            c->vector = vector;
            break;
        }
        if ( c->thing == thing && c->vector == vector ) {
            break;
        }
    }
    if ( c->picture != picture ) {
        c->seenBefore = c->picture;
        c->picture = picture;
        memcpy( c->before, c->now, sizeof( c->now ) );
        if ( onStack ) {
            c->seenBefore = thing->seenBefore;
            for ( i = 0; i < 3; i++ ) {
                c->before[i] = thing->transBefore[i] + ( ( thing->rotBefore[i][0] * v[0] + thing->rotBefore[i][1] * v[1]
                                                           + thing->rotBefore[i][2] * v[2] ) >> 12 );
            }
        }
    } else if ( memcmp( c->now, gte.mac, sizeof( c->now ) ) ) {
        trouble.twice++;
    }
    memcpy( c->now, gte.mac, sizeof( c->now ) );
    memcpy( c->place, gte.sxy[2], sizeof( c->place ) );
    return c;
}

// Which word of the console's memory it is: of a fighter that moves on in a menu the primitive is a copy.
static unsigned AtHome( const void *word )
{
    unsigned at = (unsigned)word - RAM_BASE;

    return at < RAM_SIZE ? at : (unsigned)Idle_Home( word ) - RAM_BASE;
}

void Between_NoteStore( const void *word, vertex_t *corner )
{
    unsigned at = AtHome( word );

    if ( at < RAM_SIZE ) {
        stored[at / 4] = corner ? corner - corners + 1 : 0;
    }
}

// The corner in a word, if it is one of this picture and the game has not moved it since.
static vertex_t *CornerIn( const unsigned long *word )
{
    unsigned at = AtHome( word );
    vertex_t *c = at < RAM_SIZE && stored[at / 4] ? &corners[stored[at / 4] - 1] : 0;

    return c && c->picture == picture && *(const unsigned *)c->place == *word ? c : 0;
}

/* ===== The middle ===== */

// From where a point is before the eye now to where the camera of the picture before would have seen it: for what was not there yet,
// or was put elsewhere. So it stands still in the world, whatever the camera does. The ground tells: nothing but the camera moves it.
static struct {
    int     isKnown;
    double  turn[3][3], move[3];
} back;

static void FindBack( void )
{
    double  m[3][3], inverse[3][3], size = 0;
    int     i, j, k;

    back.isKnown = ground && ground->picture == picture && ground->seenBefore == picture - 1;
    if ( !back.isKnown ) {
        return;
    }
    for ( i = 0; i < 3; i++ ) {
        for ( j = 0; j < 3; j++ ) {
            m[i][j] = ground->rot[i][j];
        }
    }
    for ( i = 0; i < 3; i++ ) {
        for ( j = 0; j < 3; j++ ) {
            inverse[j][i] = m[( i + 1 ) % 3][( j + 1 ) % 3] * m[( i + 2 ) % 3][( j + 2 ) % 3]
                            - m[( i + 1 ) % 3][( j + 2 ) % 3] * m[( i + 2 ) % 3][( j + 1 ) % 3];
        }
    }
    for ( i = 0; i < 3; i++ ) {
        size += m[0][i] * inverse[i][0];
    }
    if ( size == 0 ) {
        back.isKnown = 0;
        return;
    }
    for ( i = 0; i < 3; i++ ) {
        back.move[i] = ground->transBefore[i];
        for ( j = 0; j < 3; j++ ) {
            back.turn[i][j] = 0;
            for ( k = 0; k < 3; k++ ) {
                back.turn[i][j] += ground->rotBefore[i][k] * inverse[k][j] / size;
            }
        }
        for ( j = 0; j < 3; j++ ) {
            back.move[i] -= back.turn[i][j] * ground->trans[j];
        }
    }
}

// A whole dot and its fraction, as Gte_StorePlace has them.
static int PutWay( double place, unsigned short *fraction )
{
    int fixed = ( place < -1024 ? 0 : place > 1023 ? 2047 : place + 1024 ) * 65536;

    *fraction = fixed;
    return ( fixed >> 16 ) - 1024;
}

// least: nothing is nearer than that; the console's unit has half the distance to the screen.
static void PutPlace( const double eye[3], double least, middle_t *to )
{
    double  h = ( screen.h + screenBefore.h ) / 2.0, z = eye[2] > least ? eye[2] : least > 1 ? least : 1;
    int     x = PutWay( ( screen.x + screenBefore.x ) / 131072.0 + eye[0] * h / z, &to->x );
    int     y = PutWay( ( screen.y + screenBefore.y ) / 131072.0 + eye[1] * h / z, &to->y );

    to->word = ( y & 0xFFFF ) << 16 | ( x & 0xFFFF );
}

// Where a corner was before the eye, one way of the three.
static double Before( const vertex_t *c, int way, int isNew )
{
    const scene_t *t = c->thing;

    if ( isNew ) {
        return back.move[way] + back.turn[way][0] * c->now[0] + back.turn[way][1] * c->now[1] + back.turn[way][2] * c->now[2];
    }
    return t->turnsOver ? c->now[way] + t->transBefore[way] - t->trans[way] : c->before[way];
}

int Between_IsKnown( void )
{
    return isKnown;
}

static int CornerWords( const unsigned long *word, int *at );

// A sprite of the interface that goes along with a fighter: half as far as that one has moved.
static int Along( const unsigned long *word, int count, const int *at, middle_t *to )
{
    int fighter = Scene_Follows( word ), i, x, y;

    if ( fighter < 0 ) {
        return 0;
    }
    x = onScreen[fighter].before[0] - onScreen[fighter].now[0];
    y = onScreen[fighter].before[1] - onScreen[fighter].now[1];
    if ( ( x == 0 && y == 0 ) || x > MOST_ALONG || x < -MOST_ALONG || y > MOST_ALONG || y < -MOST_ALONG ) {
        return 0;
    }
    for ( i = 0; i < count; i++ ) {
        to[i].at = at[i];
        to[i].word = ( ( ( word[at[i]] >> 16 ) + ( y >> 1 ) ) & 0xFFFF ) << 16 | ( ( word[at[i]] + ( x >> 1 ) ) & 0xFFFF );
        to[i].x = to[i].y = 0;
    }
    return count;
}

// Pieces of the ground, of the port's own making (port/game/ground.c): they stand still in the world. One after the other in memory.
#define PIECES          1200

static struct {
    const unsigned long *word;
    double              eye[3][3];
} pieces[PIECES];
static int pieceCount;

void Between_NotePiece( const unsigned long *word, const double eye[3][3] )
{
    if ( pieceCount < PIECES ) {
        pieces[pieceCount].word = word;
        memcpy( pieces[pieceCount++].eye, eye, sizeof( pieces[0].eye ) );
    }
}

static int PieceMiddle( const unsigned long *word, int count, const int *at, middle_t *to )
{
    int first = 0, last = pieceCount - 1, i, j;

    while ( first < last ) {
        int middle = ( first + last ) / 2;

        if ( pieces[middle].word < word ) {
            first = middle + 1;
        } else {
            last = middle;
        }
    }
    if ( first >= pieceCount || pieces[first].word != word || !back.isKnown ) {
        return 0;
    }
    for ( i = 0; i < count; i++ ) {
        const double    *now = pieces[first].eye[i];
        double          eye[3];

        for ( j = 0; j < 3; j++ ) {
            eye[j] = ( now[j] + back.move[j] + back.turn[j][0] * now[0] + back.turn[j][1] * now[1] + back.turn[j][2] * now[2] ) / 2;
        }
        to[i].at = at[i];
        PutPlace( eye, 1, &to[i] );
    }
    return count;
}

int Between_Middle( const unsigned long *word, middle_t *to )
{
    int             at[PLACES], count = CornerWords( word, at ), i, j, isNew = 0, moves;
    const vertex_t  *c[PLACES];

    if ( count == 0 ) {
        return 0;
    }
    if ( AtHome( word ) >= RAM_SIZE ) {
        return count == 3 ? PieceMiddle( word, count, at, to ) : 0;
    }
    for ( i = 0; i < count; i++ ) {
        c[i] = CornerIn( &word[at[i]] );
        if ( !c[i] ) {
            return Along( word, count, at, to );
        }
        isNew |= c[i]->seenBefore != picture - 1;
    }
    isNew |= c[0]->thing->jumps;
    if ( isNew && ( !back.isKnown || Scene_IsOnScreen( c[0]->thing->turn ) ) ) {
        return 0;
    }
    moves = screen.x != screenBefore.x || screen.y != screenBefore.y || screen.h != screenBefore.h;
    for ( i = 0; i < count; i++ ) {
        double eye[3];

        for ( j = 0; j < 3; j++ ) {
            double before = Before( c[i], j, isNew );

            eye[j] = ( c[i]->now[j] + before ) / 2;
            moves |= before - c[i]->now[j] > 0.5 || before - c[i]->now[j] < -0.5;
        }
        to[i].at = at[i];
        PutPlace( eye, ( screen.h + screenBefore.h ) / 4.0, &to[i] );
    }
    return moves ? count : 0;                   // what stands still stays on its dots
}

int Between_Corners( const unsigned long *word, middle_t *to )
{
    int at[PLACES], count = CornerWords( word, at ), i, x, y;

    for ( i = 0; i < count; i++ ) {
        x = y = 0;
        Corner_Find( &word[at[i]], &x, &y );
        to[i].at = at[i];
        to[i].word = word[at[i]];
        to[i].x = x;
        to[i].y = y;
    }
    return count;
}

/* ===== The shapes of a list ===== */

// The words of a primitive that hold a corner; how many there are.
static int CornerWords( const unsigned long *word, int *at )
{
    int code = *word >> 24, count, step, i;

    if ( code >= 0x20 && code < 0x40 ) {
        count = code & 8 ? 4 : 3;
        step = 1 + ( code >> 2 & 1 ) + ( code >> 4 & 1 );
    } else if ( code >= 0x40 && code < 0x60 && !( code & 8 ) ) {
        count = 2;
        step = 1 + ( code >> 4 & 1 );
    } else if ( code >= 0x60 && code < 0x80 ) {
        count = 1;
        step = 1;
    } else {
        return 0;
    }
    for ( i = 0; i < count; i++ ) {
        at[i] = 1 + i * step;
    }
    return count;
}

static void Take( const unsigned long *word, int length )
{
    int         at[4], count = CornerWords( word, at ), i;
    shape_t     *s = &shapes[0][shapeCount[0]];

    if ( count == 0 || shapeCount[0] == SHAPES ) {
        return;
    }
    shapeCount[0]++;
    s->word = word;
    s->length = length;
    memcpy( s->words, word, 4 * ( length < SHAPE_WORDS ? length : SHAPE_WORDS ) );
    s->corners = count;
    memset( s->corner, 0, sizeof( s->corner ) );
    for ( i = 0; i < count; i++ ) {
        s->corner[i] = CornerIn( &word[at[i]] );
        if ( !s->corner[i] ) {
            s->corner[0] = 0;
            break;
        }
    }
}

/* ===== How much is found again (--log=mid) ===== */

static struct {
    int         shapes, middle, first, jump;    // it has a middle; its thing is new; its thing jumps
    int         turned, away;                   // of the middle ones: not in the last list; and in that one, but not in this
    long long   area[3];                        // in dots, of the middle ones, the turned and those away
    int         bent;                           // the middle on the screen is more than a dot from the one before the projection
    int         far[9];                         // how far the corner that moves most went: up to 1, 2, 4 .. dots
} kinds[THING_KINDS];

static struct { const char *name; int count; } others[8];
static int pictures, cuts;

#define TABLE   16384
static short table[TABLE];                      // the shapes of one list, by their corners

// The shape with the same corners in a list, that is put in the table when there is none and put is set.
static const shape_t *Find( const shape_t *in, const shape_t *s, int put )
{
    unsigned at = ( (unsigned)s->corner[0] * 0x9E3779B1u ^ (unsigned)s->corner[1] * 0x85EBCA6Bu ^ (unsigned)s->corner[2] * 77 ) >> 5;

    for ( ; table[at % TABLE]; at++ ) {
        const shape_t *other = &in[table[at % TABLE] - 1];

        if ( other->corners == s->corners && !memcmp( other->corner, s->corner, s->corners * sizeof( s->corner[0] ) ) ) {
            return other;
        }
    }
    if ( put ) {
        table[at % TABLE] = s - in + 1;
    }
    return 0;
}

static void FillTable( const shape_t *in, int count )
{
    int i;

    memset( table, 0, sizeof( table ) );
    for ( i = 0; i < count; i++ ) {
        if ( in[i].corner[0] ) {
            Find( in, &in[i], 1 );
        }
    }
}

static int Area( const shape_t *s )
{
    const short *p[3];
    int         at[4], area, i;

    if ( CornerWords( s->words, at ) < 3 ) {
        return 0;
    }
    for ( i = 0; i < 3; i++ ) {
        p[i] = (const short *)&s->words[at[i]];
    }
    area = ( p[1][0] - p[0][0] ) * ( p[2][1] - p[0][1] ) - ( p[2][0] - p[0][0] ) * ( p[1][1] - p[0][1] );
    area = ( area < 0 ? -area : area ) / ( s->corners == 4 ? 1 : 2 );
    return area < 76800 ? area : 76800;
}

// Where a point before the eye comes on the screen, one way, in dots from its middle; and as far as the console can say it.
static double Project( const int eye[3], int way, int h )
{
    double place = (double)eye[way] * h / ( eye[2] > h / 2 ? eye[2] : h / 2 > 0 ? h / 2 : 1 );

    return place < -1024 ? -1024 : place > 1023 ? 1023 : place;
}

static double Away( double from, double to )
{
    return from < to ? to - from : from - to;
}

// How far a corner has moved over the screen, in dots, the larger of both ways, and how far the middle of that way is from the
// place of the middle.
static void Distance( const vertex_t *c, double *far, double *bent )
{
    int middle[3], i;

    for ( i = 0; i < 3; i++ ) {
        middle[i] = ( c->now[i] + c->before[i] ) / 2;
    }
    for ( i = 0; i < 2; i++ ) {
        double now = Project( c->now, i, screen.h ), before = Project( c->before, i, screenBefore.h );
        double went = Away( now, before ), off = Away( ( now + before ) / 2, Project( middle, i, screen.h ) );

        *far = went > *far ? went : *far;
        *bent = off > *bent ? off : *bent;
    }
}

static void CountOther( const char *name )
{
    int i;

    for ( i = 0; i < 8; i++ ) {
        if ( others[i].name == 0 || others[i].name == name ) {
            others[i].name = name;
            others[i].count++;
            break;
        }
    }
}

static void Count( void )
{
    int i, j;

    FillTable( shapes[1], shapeCount[1] );
    for ( i = 0; i < shapeCount[0]; i++ ) {
        const shape_t   *s = &shapes[0][i];
        const scene_t   *t;
        int             known = 0, kind;
        double          far = 0, bent = 0;

        if ( !s->corner[0] ) {
            kinds[THING_NONE].shapes++;
            CountOther( Scene_ShapeName( s->word ) );
            continue;
        }
        t = s->corner[0]->thing;
        kind = t->kind;
        kinds[kind].shapes++;
        for ( j = 0; j < s->corners; j++ ) {
            known += s->corner[j]->seenBefore == picture - 1;
        }
        if ( known != s->corners ) {
            kinds[kind].first++;
        } else if ( t->jumps ) {
            kinds[kind].jump++;
        } else {
            kinds[kind].middle++;
            kinds[kind].area[0] += Area( s );
            if ( !Find( shapes[1], s, 0 ) ) {
                kinds[kind].turned++;
                kinds[kind].area[1] += Area( s );
            }
            for ( j = 0; j < s->corners; j++ ) {
                Distance( s->corner[j], &far, &bent );
            }
            for ( j = 0; j < 8 && far > 1 << j; j++ ) {
            }
            kinds[kind].far[j]++;
            kinds[kind].bent += bent > 1;
        }
    }
    FillTable( shapes[0], shapeCount[0] );
    for ( i = 0; i < shapeCount[1]; i++ ) {
        const shape_t *s = &shapes[1][i];

        if ( s->corner[0] && !Find( shapes[0], s, 0 ) && s->corner[0]->picture == picture ) {
            kinds[s->corner[0]->thing->kind].away++;
            kinds[s->corner[0]->thing->kind].area[2] += Area( s );
        }
    }
}

void Between_Report( void )
{
    static const char *const names[THING_KINDS] = { "none", "field", "fighter", "sprite", "model", "lines", "other" };
    int i, j;

    if ( !Log_On( LOG_MID ) ) {
        return;
    }
    Log_Print( LOG_MID, "pictures %d cuts %d twice %d full %d", pictures, cuts, trouble.twice, trouble.full );
    for ( i = 0; i < THING_KINDS; i++ ) {
        char    text[200];
        int     at = 0;

        for ( j = 0; j < 9; j++ ) {
            at += __builtin_sprintf( text + at, " %d", kinds[i].far[j] );
        }
        Log_Print( LOG_MID, "kind %s %d %d %d %d %d %d %lld %lld %lld %d%s", names[i], kinds[i].shapes, kinds[i].middle, kinds[i].first,
                   kinds[i].jump, kinds[i].turned, kinds[i].away, kinds[i].area[0], kinds[i].area[1], kinds[i].area[2],
                   kinds[i].bent, text );
    }
    for ( i = 0; i < 8 && others[i].name; i++ ) {
        Log_Print( LOG_MID, "other %s: %d", others[i].name, others[i].count );
    }
}

/* ===== From list to list ===== */

#define CUT_LEAST       600             // of the camera's units, 256 to one of the world's

// Whether the camera was put somewhere else: one of its two points went much further than its move goes, and than before. A jump is
// often followed by another one, which is not like the first; a move that is as fast as a jump goes on as it began.
static int IsCut( void )
{
    static int  place[2][3], before[2], wasCut;
    int         i, now[3], step, isCut = 0;

    for ( i = 0; i < 2; i++ ) {
        int went;

        Scene_Camera( i, now, &step );
        went = Went( now, place[i] );
        isCut |= went > step * 3 / 2 + CUT_LEAST && ( went > before[i] * 2 + CUT_LEAST || ( wasCut && went < before[i] / 2 ) );
        before[i] = went;
    }
    wasCut = isCut;
    return isCut;
}

static void Forget( void )
{
    memset( corners, 0, CORNERS * sizeof( *corners ) );
    memset( things, 0, sizeof( things ) );
    cornerCount = thingCount = shapeCount[0] = shapeCount[1] = 0;
    thing = ground = 0;
    fresh = 0;
}

// Another game is taken up: the corners noted so far are not of its last picture. As when a battle begins.
void Between_Forget( void )
{
    betweenOn = isKnown = isRemembered = 0;
    memset( &gteNotes, 0, sizeof( gteNotes ) );
}

void Between_NextList( const unsigned long *list )
{
    extern void List_Copy( const unsigned long *tag, void (*take)( const unsigned long *word, int length ) );
    shape_t *old = shapes[1];
    int     isCut, i;

    isKnown = 0;
    if ( sidesRunning ) {
        return;
    }
    if ( !( sixty || Log_On( LOG_MID ) ) || !Scene_IsBattle() ) {
        betweenOn = 0;
        return;
    }
    if ( !corners ) {
        corners = Program_Memory( CORNERS * sizeof( *corners ) );
        stored = Program_Memory( STORED * sizeof( *stored ) );
        if ( Log_On( LOG_MID ) ) {
            shapes[0] = Program_Memory( SHAPES * sizeof( shape_t ) );
            old = shapes[1] = Program_Memory( SHAPES * sizeof( shape_t ) );
        }
    }
    isCut = IsCut() || ( ground && ground->picture == picture && ground->turnsOver );
    Scene_NextPicture();
    for ( i = 0; i < FIGHTERS; i++ ) {
        memcpy( onScreen[i].before, onScreen[i].now, sizeof( onScreen[i].now ) );
        Scene_OnScreen( i, onScreen[i].now );
    }
    if ( !betweenOn ) {
        betweenOn = 1;                          // from the next picture on
        Forget();
        return;
    }
    FindBack();
    isKnown = isRemembered && !isCut;
    if ( !Log_On( LOG_MID ) ) {
        return;
    }
    shapes[1] = shapes[0];
    shapeCount[1] = shapeCount[0];
    shapes[0] = old;
    shapeCount[0] = 0;
    List_Copy( list, Take );
    if ( shapeCount[1] ) {
        pictures++;
        cuts += isCut;
        if ( !isCut ) {
            Count();
        }
    }
}

void Between_ListDrawn( void )
{
    if ( !betweenOn || sidesRunning ) {
        return;
    }
    if ( fresh ) {
        Forget();                               // at the price of one picture
    }
    if ( pieceCount ) {
        Log_Print( LOG_MID, "ground %d: %d pieces", frameCount, pieceCount );
    }
    isRemembered = cornerCount > 0;
    picture++;
    vectors = pieceCount = 0;
    screenBefore = screen;
}
