// hpbars_test.c -- the drawing of the bars and of the marks of weaknesses without the game (port/tests/hpbars.py builds it): one enemy,
// and at the end one of the party, is where this test says
//
// The pictures come as they do in the program: HpBars_Frame when the game has put one together, HpBars_NextPicture when the one before goes on
// the screen. Each check draws a whole picture and looks where it has dots.
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../sys/hpbars.c"
#include "../sys/weakmarks.c"

#define H       240
#define MOST    ( 640 * 4 )
#define NOTHING 0x123456

int                 wideBy, middleLate;
static fighter_t    enemy, member;
static cover_t      cover;
static fade_t       fade;
static int          coverCount, isFighting = 1, analyzedNow = -1, hasTold;
static unsigned     dots[H * 4][MOST];

/* ===== What hpbars.c wants of the port ===== */

void Port_Apart( void (*function)( void ) )
{
    function();
}

int Program_IsPlayed( void )
{
    return 1;
}

int Lower_IsOn( void )
{
    return 0;
}

void Log_Print( logKind_t kind, const char *format, ... )
{
}

int Enemies_Read( fighter_t to[FIGHTERS_MOST] )
{
    memset( to, 0, FIGHTERS_MOST * sizeof( *to ) );
    to[0] = member;
    to[3] = enemy;
    return isFighting;
}

int Enemies_Covers( cover_t to[COVERS_MOST], int beside )
{
    to[0] = cover;
    return coverCount;
}

void Enemies_Fade( fade_t *to )
{
    *to = fade;
}

int Enemies_Analyzed( void )
{
    return analyzedNow;
}

void Enemies_Forget( void )
{
}

int Seen_HasAnalyzed( int kind )
{
    return kind == enemy.kind && hasTold;
}

void Seen_NoteAnalyzed( int kind )
{
    hasTold = 1;
}

/* ===== Looking ===== */

static int failed;

#define CHECK( what, ... )  do { if ( !( what ) ) { failed++; printf( "line %d: " #what ": ", __LINE__ ); printf( __VA_ARGS__ ); printf( "\n" ); } } while ( 0 )

typedef struct {
    int x0, y0, x1, y1;                         // of all that is drawn, in the finer picture's dots; x1 < x0: nothing
    int filled;                                 // columns of the bar's colour
} look_t;

static look_t Look( int by, int more, int isBetween )
{
    look_t  look = { MOST, H * 4, -1, -1, 0 };
    int     w = 320 + more, x, y;

    for ( y = 0; y < H * by; y++ ) {
        for ( x = 0; x < MOST; x++ ) {
            dots[y][x] = NOTHING;
        }
        HpBars_Draw( dots[y], y, w, H, more, by, isBetween );
        for ( x = 0; x < MOST; x++ ) {
            if ( dots[y][x] != NOTHING ) {
                look.x0 = x < look.x0 ? x : look.x0;
                look.y0 = y < look.y0 ? y : look.y0;
                look.x1 = x > look.x1 ? x : look.x1;
                look.y1 = y > look.y1 ? y : look.y1;
            }
        }
    }
    for ( x = 0; look.x1 >= 0 && x < MOST; x++ ) {
        unsigned dot = dots[look.y0 + by][x];

        look.filled += dot != NOTHING && dot != EDGE && dot != EMPTY;
    }
    return look;
}

static void Picture( void )
{
    HpBars_NextPicture();
    HpBars_Frame();
}

// The game puts its next picture together; on the screen is the one of two calls before.
// The enemy as it is now, on the screen and at rest.
static void Settle( void )
{
    int i;

    for ( i = 0; i < 100; i++ ) {
        Picture();
    }
}

/* ===== The checks ===== */

static void Places( void )
{
    int by, more;

    for ( more = 0; more <= 252; more += 126 ) {
        for ( by = 1; by <= 4; by++ ) {
            look_t look;

            wideBy = more / 2;
            Settle();
            look = Look( by, more, 0 );
            CHECK( look.x1 - look.x0 + 1 == 26 * by && look.y1 - look.y0 + 1 == 4 * by, "%d x, %d more: %d wide, %d high", by, more,
                   look.x1 - look.x0 + 1, look.y1 - look.y0 + 1 );
            CHECK( look.x0 == ( 160 - 13 + more / 2 ) * by && look.y1 + 1 == ( 100 - 2 ) * by, "%d x, %d more: at %d, %d", by, more, look.x0, look.y0 );
            CHECK( look.filled == 24 * by, "%d x: %d columns are filled", by, look.filled );
        }
    }
    // at the sides it stays whole, and it goes when the enemy stands beside the picture
    enemy.x = 80 - wideBy * 1.0f - 75;
    Settle();
    CHECK( Look( 1, 252, 0 ).x0 == 4, "at %d", Look( 1, 252, 0 ).x0 );
    enemy.x = 321 + wideBy;
    Settle();
    CHECK( Look( 1, 252, 0 ).x1 < 0, "beside the picture there is one" );
    wideBy = 0;
    enemy.x = 160;
    enemy.y = -50;                              // its head is above the picture, its body in it
    Settle();
    CHECK( Look( 1, 0, 0 ).y0 == 18, "row %d", Look( 1, 0, 0 ).y0 );
    enemy.y = 100;
    enemy.isSeen = 0;
    Settle();
    CHECK( Look( 1, 0, 0 ).x1 < 0, "one that is out of sight has a bar" );
    enemy.isSeen = 1;
}

static void Parts( void )
{
    static const struct { int hp, least, most; unsigned colour; } parts[] = {
        { 65535, 24, 24, 0x60E868 }, { 65534, 23, 23, 0x60E868 }, { 40000, 14, 15, 0x60E868 }, { 32000, 11, 12, 0xF8E060 },
        { 16000, 5, 6, 0xF87858 }, { 1, 1, 1, 0xF87858 }, { 0, 0, 0, EMPTY } };
    int i;

    enemy.maxHp = 65535;
    for ( i = 0; i < 7; i++ ) {
        look_t look;

        enemy.hp = parts[i].hp;
        Settle();
        look = Look( 1, 0, 0 );
        CHECK( look.filled >= parts[i].least && look.filled <= parts[i].most, "%d HP: %d columns", enemy.hp, look.filled );
        CHECK( dots[look.y0 + 1][look.x0 + 1] == parts[i].colour, "%d HP: colour %06X", enemy.hp, dots[look.y0 + 1][look.x0 + 1] );
    }
    enemy.maxHp = enemy.hp = 1000;
}

// The HP goes off in picture 0, one after the number begins. The number is whole after 8 pictures at most.
static void Blow( int first, int hp )
{
    int before, last, i, starts = -1, ends = -1;

    enemy.hp = first;
    Settle();
    before = last = Look( 4, 0, 0 ).filled;
    enemy.hp = hp;
    for ( i = 0; i < 60; i++ ) {
        int now;

        Picture();                              // i - 2 is on the screen
        now = Look( 4, 0, 0 ).filled;
        if ( now != before && starts < 0 ) {
            starts = i - 2;
        }
        CHECK( ( now - last ) * ( hp - first ) >= 0, "picture %d: it goes the other way", i );
        if ( now != last ) {
            ends = i - 2;
        }
        last = now;
    }
    CHECK( starts == 8, "%d to %d: it begins at picture %d", first, hp, starts );
    CHECK( ends > starts && ends <= 32, "%d to %d: it ends at picture %d; the number goes at 32", first, hp, ends );
    CHECK( last == ( hp == 1 ? 4 : Round( hp * 96 / 1000.0f ) ), "it ends at %d of 96", last );
    enemy.hp = 1000;
}

// It goes 10 dots to the right in one picture; the bar of the picture between is halfway.
static void Between( void )
{
    look_t first, between, late, second;

    enemy.x = 100;
    Settle();
    enemy.x = 110;
    Picture();
    Picture();
    first = Look( 2, 0, 0 );
    between = Look( 2, 0, 1 );
    Picture();
    second = Look( 2, 0, 0 );
    middleLate = 1;                             // it comes after the later of its two
    late = Look( 2, 0, 1 );
    middleLate = 0;
    CHECK( second.x0 - first.x0 == 20 && between.x0 - first.x0 == 10 && late.x0 == between.x0, "%d, %d (late %d), %d", first.x0, between.x0, late.x0,
           second.x0 );
    enemy.x = 160;
}

static void Over( void )
{
    look_t look;

    coverCount = 1;
    cover = (cover_t){ 100, 80, 160, 120 };
    Settle();
    look = Look( 2, 0, 0 );
    CHECK( look.x0 == 320 && look.x1 == 345, "under a window it is from %d to %d", look.x0, look.x1 );
    coverCount = 0;
    fade = (fade_t){ 1, { 255, 255, 255 } };
    Settle();
    look = Look( 1, 0, 0 );
    CHECK( dots[look.y0][look.x0] == 0xFFFFFF && dots[look.y0 + 1][look.x0 + 1] == 0xFFFFFF, "in a white flash it is %06X", dots[look.y0][look.x0] );
    fade = (fade_t){ 2, { 255, 255, 255 } };
    Settle();
    Look( 1, 0, 0 );
    CHECK( dots[look.y0][look.x0] == 0 && dots[look.y0 + 1][look.x0 + 1] == 0, "in the dark it is %06X", dots[look.y0 + 1][look.x0 + 1] );
    fade.how = 0;
}

static void When( void )
{
    enemyBars = BARS_OFF;
    Settle();
    CHECK( Look( 1, 0, 0 ).x1 < 0, "off" );
    analyzedNow = enemy.kind;                   // it is noted all the same
    Picture();
    analyzedNow = -1;
    CHECK( hasTold, "it is not noted" );
    hasTold = 0;
    enemyBars = BARS_ANALYZED;
    Settle();
    CHECK( Look( 1, 0, 0 ).x1 < 0, "not analyzed yet" );
    hasTold = 1;
    Settle();
    CHECK( Look( 1, 0, 0 ).x1 >= 0, "analyzed" );
    enemyBars = BARS_ALWAYS;
    HpBars_TakenUp();
    CHECK( Look( 1, 0, 0 ).x1 < 0, "from the game before the state" );
    isFighting = 0;
    Settle();
    CHECK( Look( 1, 0, 0 ).x1 < 0, "without a battle" );
}

/* ===== The marks ===== */

// Whether the mark of that number is on the screen with its corner at (x, y), dot for dot as it was drawn by hand.
static int IsMark( int mark, int x, int y )
{
    int i, j;

    Look( 1, 0, 0 );
    for ( j = 0; j < MARK_SIDE; j++ ) {
        for ( i = 0; i < MARK_SIDE; i++ ) {
            char        sign = small[mark][j][i];
            unsigned    wanted = sign == '.' ? NOTHING : sign == 'k' ? PLATE : colours[mark][sign == 'a'];

            if ( dots[y + j][x + i] != wanted ) {
                return 0;
            }
        }
    }
    return 1;
}

static void Marks( void )
{
    int     i, k, by;
    look_t  look, before;

    // the drawings by hand have their size, and no two are alike
    for ( i = 0; i < MARKS; i++ ) {
        for ( k = 0; k < MARK_SIDE; k++ ) {
            CHECK( strlen( small[i][k] ) == MARK_SIDE, "mark %d, row %d is %d wide", i, k, (int)strlen( small[i][k] ) );
        }
        for ( k = 0; k < i; k++ ) {
            int x, y, other = 0;

            for ( y = 0; y < MARK_SIDE; y++ ) {
                for ( x = 0; x < MARK_SIDE; x++ ) {
                    other += ( small[i][y][x] == 'k' ) != ( small[k][y][x] == 'k' );       // by its shape, whatever the colours
                }
            }
            CHECK( other >= 12, "marks %d and %d differ in %d dots only", i, k, other );
        }
    }
    // each alone, left of where the arrow comes; and beside the bar, which stays where it is
    enemyWeakness = BARS_ALWAYS;
    for ( i = 0; i < 7; i++ ) {
        enemy.weak = 1 << i;
        enemyBars = BARS_OFF;
        Settle();
        CHECK( IsMark( i, 160 - 6 - 1 - 11, 94 - 4 ), "mark %d is not where it should be alone", i );
        look = Look( 1, 0, 0 );
        CHECK( look.x1 - look.x0 == 10 && look.y1 - look.y0 == 10, "mark %d is not alone", i );
        enemyBars = BARS_ALWAYS;
        Settle();
        CHECK( IsMark( i, 147 - 1 - 11, 94 - 4 ), "mark %d is not beside the bar", i );
        look = Look( 1, 0, 0 );
        CHECK( look.x0 == 135 && look.x1 == 172 && look.y0 == 90 && look.y1 == 100, "with mark %d: %d, %d to %d, %d", i, look.x0, look.y0, look.x1, look.y1 );
    }
    for ( by = 2; by <= 4; by++ ) {
        look = Look( by, 0, 0 );
        CHECK( look.x0 == 135 * by && look.x1 == 173 * by - 1 && look.y0 == 90 * by && look.y1 == 101 * by - 1, "at %d x: %d, %d to %d, %d", by, look.x0,
               look.y0, look.x1, look.y1 );
    }
    // more than one, as a mod could have it: a row
    enemy.weak = 1 << 6 | 1 << 1;
    Settle();
    CHECK( IsMark( 1, 147 - 1 - 22, 90 ) && IsMark( 6, 147 - 1 - 11, 90 ), "two marks" );
    // at the edge the bar makes room, at the top both stay in the picture
    enemy.weak = 1;
    enemy.x = 5;
    enemy.y = -50;
    Settle();
    CHECK( IsMark( 0, 4, 14 ), "at the corner" );
    look = Look( 1, 0, 0 );
    CHECK( look.x1 == 4 + 11 + 1 + 26 - 1, "the bar at the corner ends at %d", look.x1 );
    enemyBars = BARS_OFF;
    enemy.x = 318;
    Settle();
    CHECK( IsMark( 0, 300, 14 ), "at the right edge" );
    enemy.x = 160;
    enemy.y = 100;
    // halfway between two pictures
    Settle();
    before = Look( 2, 0, 0 );
    enemy.x = 170;
    Picture();
    Picture();
    look = Look( 2, 0, 1 );
    CHECK( look.x0 - before.x0 == 10, "between two it is at %d, before at %d", look.x0, before.x0 );
    enemy.x = 160;
    // under a window, in a flash and in the dark
    coverCount = 1;
    cover = (cover_t){ 100, 80, 148, 120 };
    Settle();
    look = Look( 1, 0, 0 );
    CHECK( look.x0 == 148, "under a window it begins at %d", look.x0 );
    coverCount = 0;
    for ( k = 1; k <= 2; k++ ) {
        fade = (fade_t){ k, { 255, 255, 255 } };
        Settle();
        Look( 1, 0, 0 );
        for ( i = 0; i < MARK_SIDE; i++ ) {
            CHECK( dots[95][142 + i] == ( k == 1 ? 0xFFFFFF : 0 ), "in the flash or the dark it is %06X", dots[95][142 + i] );
        }
    }
    fade.how = 0;
    // when: what the spell has told, from its last message on; a boss never. All three settings beside all three of the bars'
    for ( i = 0; i < 9; i++ ) {
        int isBoss;

        enemyBars = i / 3;
        enemyWeakness = i % 3;
        for ( hasTold = 0; hasTold < 2; hasTold++ ) {
            Settle();
            look = Look( 1, 0, 0 );
            CHECK( ( look.x1 >= 0 && look.y1 - look.y0 == 10 ) == ( enemyWeakness == 2 || ( enemyWeakness == 1 && hasTold ) ),
                   "bars %d, marks %d, told %d: a mark is %sthere", i / 3, i % 3, hasTold, look.x1 >= 0 && look.y1 - look.y0 == 10 ? "" : "not " );
            CHECK( ( look.x1 >= 158 ) == ( enemyBars == 2 || ( enemyBars == 1 && hasTold ) ), "bars %d, marks %d, told %d: the bar", i / 3, i % 3, hasTold );
        }
        hasTold = 0;
        weaknessAsks = 1;
        for ( isBoss = 0; isBoss < 2; isBoss++ ) {
            enemy.isBoss = isBoss;
            enemyBars = BARS_OFF;
            Settle();
            CHECK( IsMark( MARK_ASKS, 142, 90 ) == ( enemyWeakness == 1 && !isBoss ), "marks %d, a boss %d: the question mark", i % 3, isBoss );
        }
        enemy.isBoss = weaknessAsks = 0;
    }
    enemyWeakness = BARS_ANALYZED;
    analyzedNow = enemy.kind;                   // the HP is told, the weakness not yet
    Settle();
    CHECK( hasTold && Look( 1, 0, 0 ).x1 < 0, "the mark comes before the spell tells it" );
    analyzedNow = -1;
    Settle();
    CHECK( IsMark( 0, 142, 90 ), "it does not come with the message" );
    enemy.weak = 0;                             // Eraser
    Settle();
    CHECK( Look( 1, 0, 0 ).x1 < 0, "a mark without a weakness" );
    enemyWeakness = BARS_OFF;
    enemyBars = BARS_ALWAYS;
}

/* ===== The party ===== */

static void Party( void )
{
    look_t  look;
    int     i, starts = -1;

    member = (fighter_t){ .isThere = 1, .isSeen = 1, .isParty = 1, .kind = 0x102, .hp = 500, .maxHp = 1000, .x = 250, .y = 150, .bodyY = 170, .size = 900 };
    Settle();
    look = Look( 1, 0, 0 );
    CHECK( look.x1 < 200, "it has one with the option off" );
    partyBars = 1;
    enemyBars = BARS_OFF;
    Settle();
    look = Look( 1, 0, 0 );
    CHECK( look.x0 == 237 && look.x1 == 262 && look.y0 == 144 && look.y1 == 147 && look.filled == 12, "alone: %d, %d to %d, %d, %d filled", look.x0,
           look.y0, look.x1, look.y1, look.filled );
    enemyWeakness = BARS_ALWAYS;                // these are of the enemies alone
    Settle();
    look = Look( 1, 0, 0 );
    CHECK( look.x0 == 237 && look.y0 == 144, "the marks change it" );
    enemyWeakness = BARS_OFF;
    // where two meet, the party's lies over the enemy's
    enemyBars = BARS_ALWAYS;
    member.x = enemy.x + 13;
    member.y = enemy.y;
    Settle();
    look = Look( 1, 0, 0 );
    CHECK( look.x0 == 147 && look.x1 == 185 && dots[look.y0 + 1][160] == EDGE && dots[look.y0 + 1][161] == 0xF8E060, "at the enemy's: %06X, %06X",
           dots[look.y0 + 1][160], dots[look.y0 + 1][161] );
    enemyBars = BARS_OFF;
    // fallen: none. Revived: an empty one at once, and it fills when the number stands there
    member.hp = 0;
    member.hasFallen = 1;
    Settle();
    CHECK( Look( 1, 0, 0 ).x1 < 0, "who has fallen has a bar" );
    member.hp = 1000;
    member.hasFallen = 0;
    for ( i = 0; i < 60; i++ ) {
        Picture();                              // i - 2 is on the screen
        look = Look( 4, 0, 0 );
        CHECK( ( look.x1 >= 0 ) == ( i >= 2 ), "picture %d after it", i - 2 );
        if ( look.filled && starts < 0 ) {
            starts = i - 2;
        }
    }
    CHECK( starts == 8 && look.filled == 96, "revived it begins at picture %d and ends at %d of 96", starts, look.filled );
    member.isThere = partyBars = 0;
    enemyBars = BARS_ALWAYS;
}

int main( void )
{
    enemyBars = BARS_ALWAYS;
    enemy = (fighter_t){ .isThere = 1, .isSeen = 1, .kind = 7, .hp = 1000, .maxHp = 1000, .x = 160, .y = 100, .bodyY = 130, .size = 200 };
    Places();
    Parts();
    Blow( 1000, 600 );
    Blow( 1000, 1 );
    Blow( 300, 900 );
    Between();
    Over();
    When();
    isFighting = 1;
    Marks();
    Party();
    printf( failed ? "%d wrong\n" : "place and size at 1 to 4 x in three widths, seven parts, three blows, between two pictures, windows, fades, settings; "
            "the marks in the same ways; the party's\n", failed );
    return failed > 0;
}
