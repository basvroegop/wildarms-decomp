// buttonart.c -- the button symbols that are not the PlayStation's, drawn for the port
//
// Everything is here to be read and changed: rows of characters, a character for a dot. A symbol is a shape with letters on
// it. The shapes have the sizes of the game's pictures (16 x 12, 32 x 12 and 40 x 12 dots) and the letters are as heavy as the
// game's own. Which letters a button gets says the table "sets". buttons.c brings the result to the screen.
#include <string.h>
#include "port.h"

/* ===== Colours ===== */

// The sixteen of a picture, by the character that stands for them below.
static const struct { char sign; unsigned char red, green, blue; } colours[16] = {
    { '.' },                                                    // a hole
    { 'k', 16, 16, 24 }, { 'd', 28, 28, 44 }, { 'b', 44, 44, 64 }, { 'l', 68, 68, 88 }, { 'r', 104, 104, 124 },  // the shapes
    { 'W', 248, 248, 248 }, { 'w', 152, 152, 164 },             // a bright colour, and its shade
    { 'G', 96, 216, 80 }, { 'g', 24, 88, 32 },
    { 'R', 248, 80, 72 }, { 'q', 112, 16, 24 },
    { 'B', 96, 152, 248 }, { 'c', 24, 48, 128 },
    { 'Y', 248, 208, 56 }, { 'y', 120, 80, 8 },
};

static int ColourOf( char sign )
{
    int i;

    for ( i = 15; i > 0 && colours[i].sign != sign; i-- ) {
    }
    return i;
}

void ButtonArt_Colours( unsigned short *to )
{
    int i;

    to[0] = 0;
    for ( i = 1; i < 16; i++ ) {
        to[i] = 0x8000 | colours[i].red >> 3 | colours[i].green >> 3 << 5 | colours[i].blue >> 3 << 10;
    }
}

// 0xRRGGBB, for the buttons on the screen of a phone (touch.c), as the next few below.
unsigned ButtonArt_Rgb( char sign )
{
    int i = ColourOf( sign );

    return colours[i].red << 16 | colours[i].green << 8 | colours[i].blue;
}

/* ===== Letters ===== */

#define LETTER_H        ART_LETTER_H
// ^@*# are the PlayStation's four shapes, <> two arrows. The small letters are narrow ones, for a long word on a button that is not.
#define ALPHABET        "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789+-^@*#acehinoprst<>"
#define LINE            13                      // letters beside each other below; there is a blank between them

static const char *const letters[][LETTER_H] = {
    { ".####. #####. .####. #####. ###### ###### .####. ##..## #### ..#### ##..## ##.... ##...##",
      "##..## ##..## ##..## ##..## ##.... ##.... ##..## ##..## .##. ...##. ##.##. ##.... ###.###",
      "##..## ##..## ##.... ##..## ##.... ##.... ##.... ##..## .##. ...##. ####.. ##.... #######",
      "###### #####. ##.... ##..## #####. #####. ##.### ###### .##. ...##. ###... ##.... ##.#.##",
      "##..## ##..## ##.... ##..## ##.... ##.... ##..## ##..## .##. ##.##. ####.. ##.... ##...##",
      "##..## ##..## ##..## ##..## ##.... ##.... ##..## ##..## .##. ##.##. ##.##. ##.... ##...##",
      "##..## #####. .####. #####. ###### ##.... .##### ##..## #### .###.. ##..## ###### ##...##" },
    { "##..## .####. #####. .####. #####. .##### ###### ##..## ##..## ##...## ##..## ##..## ######",
      "###.## ##..## ##..## ##..## ##..## ##.... ..##.. ##..## ##..## ##...## ##..## ##..## ....##",
      "###### ##..## ##..## ##..## ##..## ##.... ..##.. ##..## ##..## ##...## .####. .####. ...##.",
      "##.### ##..## #####. ##..## #####. .####. ..##.. ##..## ##..## ##.#.## ..##.. ..##.. ..##..",
      "##..## ##..## ##.... ##..## ####.. ....## ..##.. ##..## ##..## ####### .####. ..##.. .##...",
      "##..## ##..## ##.... ##.##. ##.##. ....## ..##.. ##..## .####. ###.### ##..## ..##.. ##....",
      "##..## .####. ##.... .##.## ##..## #####. ..##.. .####. ..##.. ##...## ##..## ..##.. ######" },
    { ".####. .##. .####. .####. ...### ###### .####. ###### .####. .####. ...... ...... ....##....",
      "##..## ###. ##..## ##..## ..#### ##.... ##.... ....## ##..## ##..## ..##.. ...... ...####...",
      "##.### .##. ....## ....## .##.## #####. #####. ...##. ##..## ##..## ..##.. ...... ...#..#...",
      "##.### .##. ...##. ..###. ##..## ....## ##..## ...##. .####. .##### ###### ###### ..##..##..",
      "###.## .##. ..##.. ....## ###### ....## ##..## ..##.. ##..## ....## ###### ###### ..#....#..",
      "##..## .##. .##... ##..## ....## ##..## ##..## ..##.. ##..## ....## ..##.. ...... .##....##.",
      ".####. #### ###### .####. ....## .####. .####. ..##.. .####. .####. ..##.. ...... ##########" },
    { "..####.. ##....## ######## .##. .##. #### #..# ### #..# .##. ###. ###. .###",
      ".##..##. .##..##. ##....## #..# #..# #... #..# .#. ##.# #..# #..# #..# #...",
      "##....## ..####.. ##....## #..# #... #... #..# .#. ##.# #..# #..# #..# #...",
      "##....## ...##... ##....## #### #... ###. #### .#. #.## #..# ###. ###. .##.",
      "##....## ..####.. ##....## #..# #... #... #..# .#. #.## #..# #... ##.. ...#",
      ".##..##. .##..##. ##....## #..# #..# #... #..# .#. #..# #..# #... #.#. ...#",
      "..####.. ##....## ######## #..# .##. #### #..# ### #..# .##. #... #..# ###." },
    { "### ...# #...",
      ".#. ..## ##..",
      ".#. .### ###.",
      ".#. #### ####",
      ".#. .### ###.",
      ".#. ..## ##..",
      ".#. ...# #..." },
};

// Where a letter's first column is in its rows, and how wide it is.
static const char *const *FindLetter( char letter, int *x, int *w )
{
    const char          *found = strchr( ALPHABET, letter );
    int                 number = found && *found ? found - ALPHABET : 0, i;
    const char *const   *rows = letters[number / LINE];

    *x = 0;
    for ( i = number % LINE; i > 0; i-- ) {
        *x += strcspn( rows[0] + *x, " " ) + 1;
    }
    *w = strcspn( rows[0] + *x, " " );
    return rows;
}

int ButtonArt_TextWidth( const char *text )
{
    int x, w, sum = -1;

    for ( ; *text; text++ ) {
        FindLetter( *text, &x, &w );
        sum += w + 1;
    }
    return sum;
}

// Whether a letter has something at this place of the text.
int ButtonArt_HasInk( const char *text, int x, int y )
{
    int from, w;

    for ( ; *text; text++, x -= w + 1 ) {
        const char *const *rows = FindLetter( *text, &from, &w );

        if ( x < w ) {
            return x >= 0 && rows[y][from + x] == '#';
        }
    }
    return 0;
}

/* ===== Shapes ===== */

// The four left and the four right columns of a shape; the one between them is repeated as often as it takes.
#define SIDE            4

typedef enum { BALL, PLATE, PILL, KEY } shape_t;

static const char *const shapes[][BUTTON_H] = {
    [PLATE] = {
        ".rrrrrrr.",
        "rllllllbk",
        "rbbbbbbbk",
        "rbbbbbbbk",
        "rbbbbbbbk",
        "rbbbbbbbk",
        "rbbbbbbbk",
        "rbbbbbbbk",
        "rbbbbbbbk",
        "rbbbbbbdk",
        "ldddddddk",
        ".kkkkkkk.",
    },
    [PILL] = {
        "...rrr...",
        ".rrlllll.",
        ".rlbbblk.",
        "rlbbbbbbk",
        "rbbbbbbbk",
        "rbbbbbbbk",
        "rbbbbbbbk",
        "rbbbbbbbk",
        "lbbbbbbdk",
        ".lbbbbdk.",
        ".kkdddkk.",
        "...kkk...",
    },
    [KEY] = {
        ".WWWWWWW.",
        "WWwwwwwwl",
        "Wwwwwwwwl",
        "Wwwwwwwwl",
        "Wwwwwwwwl",
        "Wwwwwwwwl",
        "Wwwwwwwwl",
        "Wwwwwwwwl",
        "Wwwwwwwwl",
        "wwwwwwwwl",
        "lllllllll",
        ".rrrrrrr.",
    },
};

static const char *const ball[BUTTON_H] = {
    ".....rrrrrr.....",
    "...rrllllllrr...",
    "..rllbbbbbbblr..",
    ".rllbbbbbbbbblk.",
    ".rlbbbbbbbbbbbk.",
    ".rlbbbbbbbbbbdk.",
    ".rbbbbbbbbbbbdk.",
    ".lbbbbbbbbbbbdk.",
    ".lbbbbbbbbbbddk.",
    "..kbbbbbbbbddk..",
    "...kkddddddkk...",
    ".....kkkkkk.....",
};

static char ShapeSign( shape_t shape, int x, int y, int w )
{
    if ( shape == BALL ) {
        x -= ( w - 16 ) / 2;
        return x < 0 || x >= 16 ? '.' : ball[y][x];
    }
    return shapes[shape][y][x < SIDE ? x : x >= w - SIDE ? x - w + 2 * SIDE + 1 : SIDE];
}

/* ===== The sets ===== */

int ButtonArt_Width( int symbol )
{
    return symbol < 4 ? 32 : symbol < 8 ? 16 : 40;
}

typedef struct {
    shape_t     shape;
    const char  *text;
    const char  *ink;                           // the letters' colour, and the one of their shade
} symbolArt_t;

#define PAD_WORD        "Wk"

// In the order of BUTTON_SYMBOLS (port.h). Which place a button has: port/sys/window.c, padButtons and ByLetter.
static const symbolArt_t sets[][BUTTON_SYMBOLS] = {
    [SYMBOLS_PS5] = {                           // no colours any more, and new names for SELECT and START
        { PLATE, "L2", PAD_WORD }, { PLATE, "R2", PAD_WORD }, { PLATE, "L1", PAD_WORD }, { PLATE, "R1", PAD_WORD },
        { BALL, "^", "Wk" }, { BALL, "@", "Wk" }, { BALL, "*", "Wk" }, { BALL, "#", "Wk" },
        { PILL, "create", PAD_WORD }, { PILL, "options", PAD_WORD }
    },
    [SYMBOLS_XBOX] = {
        { PLATE, "LT", PAD_WORD }, { PLATE, "RT", PAD_WORD }, { PLATE, "LB", PAD_WORD }, { PLATE, "RB", PAD_WORD },
        { BALL, "Y", "Yy" }, { BALL, "B", "Rq" }, { BALL, "A", "Gg" }, { BALL, "X", "Bc" },
        { PILL, "VIEW", PAD_WORD }, { PILL, "MENU", PAD_WORD }
    },
    [SYMBOLS_DECK] = {
        { PLATE, "L2", PAD_WORD }, { PLATE, "R2", PAD_WORD }, { PLATE, "L1", PAD_WORD }, { PLATE, "R1", PAD_WORD },
        { BALL, "Y", "Wk" }, { BALL, "B", "Wk" }, { BALL, "A", "Wk" }, { BALL, "X", "Wk" },
        { PILL, "VIEW", PAD_WORD }, { PILL, "MENU", PAD_WORD }
    },
    [SYMBOLS_NINTENDO] = {                      // by the places, for a controller of another make
        { PLATE, "ZL", PAD_WORD }, { PLATE, "ZR", PAD_WORD }, { PLATE, "L", PAD_WORD }, { PLATE, "R", PAD_WORD },
        { BALL, "X", "Wk" }, { BALL, "A", "Wk" }, { BALL, "B", "Wk" }, { BALL, "Y", "Wk" },
        { BALL, "-", PAD_WORD }, { BALL, "+", PAD_WORD }
    },
    [SYMBOLS_NINTENDO_OWN] = {                  // A says yes, as on their own console
        { PLATE, "ZL", PAD_WORD }, { PLATE, "ZR", PAD_WORD }, { PLATE, "L", PAD_WORD }, { PLATE, "R", PAD_WORD },
        { BALL, "Y", "Wk" }, { BALL, "B", "Wk" }, { BALL, "A", "Wk" }, { BALL, "X", "Wk" },
        { BALL, "-", PAD_WORD }, { BALL, "+", PAD_WORD }
    },
    [SYMBOLS_KEYBOARD] = {
        { KEY, "1", "k" }, { KEY, "2", "k" }, { KEY, "Q", "k" }, { KEY, "W", "k" },
        { KEY, "S", "k" }, { KEY, "X", "k" }, { KEY, "Z", "k" }, { KEY, "A", "k" },
        { KEY, "BKSP", "k" }, { KEY, "SPACE", "k" }
    },
};

static void DrawArt( const symbolArt_t *art, const char *text, int w, buttonPicture_t picture )
{
    int x, y, i, at, from, wide;

    for ( y = 0; y < BUTTON_H; y++ ) {
        for ( x = 0; x < w; x++ ) {
            picture[y][x] = ColourOf( ShapeSign( art->shape, x, y, w ) );
        }
    }
    at = ( w - ButtonArt_TextWidth( text ) ) / 2;
    for ( ; *text; text++, at += wide + 1 ) {
        const char *const *rows = FindLetter( *text, &from, &wide );

        for ( i = art->ink[1] ? 1 : 0; i >= 0; i-- ) {          // the shade, a dot further right and down, then the letter
            for ( y = 0; y < LETTER_H; y++ ) {
                for ( x = 0; x < wide; x++ ) {
                    if ( rows[y][from + x] == '#' ) {
                        picture[2 + y + i][at + x + i] = ColourOf( art->ink[i] );
                    }
                }
            }
        }
    }
}

void ButtonArt_Draw( int set, int symbol, char key, buttonPicture_t picture )
{
    const symbolArt_t   *art = &sets[set][symbol];
    char                single[2] = { key };

    DrawArt( art, key ? single : art->text, ButtonArt_Width( symbol ), picture );
}

// What stands on a button, and in which colour. The PlayStation's own pictures come from the disc and have no entry above.
const char *ButtonArt_Name( int set, int symbol, char *ink )
{
    static const char *const names[BUTTON_SYMBOLS] = { "L2", "R2", "L1", "R1", "^", "@", "*", "#", "SELECT", "START" };

    *ink = set == SYMBOLS_PLAYSTATION ? 'W' : sets[set][symbol].ink[0];
    return set == SYMBOLS_PLAYSTATION ? names[symbol] : sets[set][symbol].text;
}

/* ===== The buttons the console's controller had not ===== */

// The port's rows of "Controller Config." can have these. By their numbers (Input_ButtonOf), the first one is L3. Sticks are round.
// Most have one name on every controller; otherwise the names of a set are below.
#define FIRST_EXTRA     NUMBER_L3
#define EXTRAS          ( NUMBERS - FIRST_EXTRA + 1 )

static const struct {
    symbolArt_t art;
    int         w;
} extras[EXTRAS] = {
    { { PILL, "L3", PAD_WORD }, 24 }, { { PILL, "R3", PAD_WORD }, 24 }, {},                         // the third is START
    { { PILL, "<R>", PAD_WORD }, 32 },
    { { PLATE, "R4", PAD_WORD }, 32 }, { { PLATE, "L4", PAD_WORD }, 32 }, { { PLATE, "R5", PAD_WORD }, 32 }, { { PLATE, "L5", PAD_WORD }, 32 },
    { { PILL, "MISC", PAD_WORD }, 40 }, { { PLATE, "PAD", PAD_WORD }, 40 },
    { { KEY, "TAB", "k" }, 32 }, { { KEY, "F", "k" }, 16 }, { { KEY, "CTRL", "k" }, 40 },
    { { KEY, "F5", "k" }, 24 }, { { KEY, "F9", "k" }, 24 }
};

static const char *const extraNames[][EXTRAS] = {
    [SYMBOLS_PS5] = { [8] = "MIC" },
    [SYMBOLS_XBOX] = { "LS", "RS", [4] = "P1", "P3", "P2", "P4", "SHARE" },     // the ones on the back as on an Elite controller
    [SYMBOLS_NINTENDO] = { "LS", "RS", [8] = "CAPT" },
    [SYMBOLS_NINTENDO_OWN] = { "LS", "RS", [8] = "CAPT" }
};

int ButtonArt_DrawExtra( int set, int number, buttonPicture_t picture )
{
    int         i = number - FIRST_EXTRA;
    const char  *name = extraNames[set][i];

    DrawArt( &extras[i].art, name ? name : extras[i].art.text, extras[i].w, picture );
    return extras[i].w;
}

/* ===== The word in the title ===== */

// Letters like the ones of the title's line: 14 rows, thin and thick strokes with feet. # is full, o is a little less and
// - about half: the numbers 15, 11 and 7 of the picture's colours, which run from dark to bright.
#define TITLE_H         14

typedef struct {
    char        letter;
    const char  *rows[TITLE_H];
} titleLetter_t;

static const titleLetter_t titleLetters[] = {
    { 'M', { "####......####",
             "oo##-....-##oo",
             "..###....###..",
             "..###-..-###..",
             "..####..####..",
             "..##-#..#-##..",
             "..##-####-##..",
             "..##.-##-.##..",
             "..##.-##-.##..",
             "..##..oo..##..",
             "..##......##..",
             "..##......##..",
             "oo##oo..oo##oo",
             "######..######" } },
    { 'E', { "############",
             "oo##oooooo##",
             "..##......##",
             "..##......##",
             "..##...##...",
             "..##...##...",
             "..#######...",
             "..##ooo##...",
             "..##...##...",
             "..##......##",
             "..##......##",
             "..##......##",
             "oo##oooooo##",
             "############" } },
    { 'N', { "#####..######",
             "oo###-.oo##oo",
             "..###o...##..",
             "..####-..##..",
             "..##-#o..##..",
             "..##.##..##..",
             "..##.-#-.##..",
             "..##..#o.##..",
             "..##..-#-##..",
             "..##...#o##..",
             "..##...-###..",
             "..##....###..",
             "oo##oo..-##..",
             "######...##.." } },
    { 'U', { "######.######",
             "oo##oo.oo##oo",
             "..##.....##..",
             "..##.....##..",
             "..##.....##..",
             "..##.....##..",
             "..##.....##..",
             "..##.....##..",
             "..##.....##..",
             "..##.....##..",
             "..##.....##..",
             "..##-...-##..",
             "..-##ooo##-..",
             "...o#####o..." } },
    { 'S', { "..o#####o#",
             ".##o...o##",
             "##-.....##",
             "##......-#",
             "##o.......",
             "-###oo....",
             "..o####o-.",
             "....oo###-",
             ".......o##",
             "#-......##",
             "##......##",
             "##-.....##",
             "##o...o##.",
             "#o#####o.." } },
    { 'P', { "##########..",
             "oo##oooo##o.",
             "..##.....##-",
             "..##.....-##",
             "..##.....-##",
             "..##.....##-",
             "..##oooo##o.",
             "..#######o..",
             "..##........",
             "..##........",
             "..##........",
             "..##........",
             "oo##oo......",
             "######......" } },
    { 'A', { "....#####......",
             "....oo###......",
             "......#-#......",
             ".....-#.#-.....",
             ".....#o.o#.....",
             ".....#-.-#.....",
             "....-#...#-....",
             "....#o...o#....",
             "....#######....",
             "...-#ooooo#-...",
             "...#o.....o#...",
             "...#-.....-#...",
             "oo##oo...oo##oo",
             "######...######" } },
    { 'C', { "...o#####o##",
             ".-##oo.oo###",
             ".##-.....-##",
             "-##.......##",
             "##o.......o#",
             "##..........",
             "##..........",
             "##..........",
             "##..........",
             "##o.........",
             "-##.......o#",
             ".##-.....-##",
             ".-##oo.oo##-",
             "...o#####o.." } },
    { 'O', { "...o###o...",
             ".-##o.o##-.",
             ".##-...-##.",
             "-##.....##-",
             "##o.....o##",
             "##.......##",
             "##.......##",
             "##.......##",
             "##.......##",
             "##o.....o##",
             "-##.....##-",
             ".##-...-##.",
             ".-##o.o##-.",
             "...o###o..." } },
    { 'T', { "##########",
             "##oo##oo##",
             "##..##..##",
             "#-..##..-#",
             "....##....",
             "....##....",
             "....##....",
             "....##....",
             "....##....",
             "....##....",
             "....##....",
             "....##....",
             "..oo##oo..",
             "..######.." } },
    { 'I', { "######",
             "oo##oo",
             "..##..",
             "..##..",
             "..##..",
             "..##..",
             "..##..",
             "..##..",
             "..##..",
             "..##..",
             "..##..",
             "..##..",
             "oo##oo",
             "######" } },
    { '+', { "..............",
             "......##......",
             "......##......",
             "......##......",
             "......##......",
             "......##......",
             "o############o",
             "o############o",
             "......##......",
             "......##......",
             "......##......",
             "......##......",
             "......##......",
             ".............." } },
};

static const titleLetter_t *TitleLetter( char letter )
{
    const titleLetter_t *l = titleLetters;

    while ( l->letter != letter ) {
        l++;
    }
    return l;
}

// The letters' shadow lies to the right and below, two dots deep: 1 and then 2, and 4 where it begins.
static int ShadowAt( const char *const *rows, int w, int x, int y )
{
#define INK( i, j )     ( ( i ) >= 0 && ( i ) < w && ( j ) >= 0 && ( j ) < TITLE_H && rows[j][i] != '.' )
    if ( INK( x - 1, y - 1 ) ) {
        return 1;
    }
    if ( INK( x - 1, y ) || INK( x, y - 1 ) ) {
        return 4;
    }
    if ( INK( x - 2, y - 2 ) ) {
        return 2;
    }
    return INK( x - 2, y - 1 ) || INK( x - 1, y - 2 ) ? 4 : 0;
#undef INK
}

#define TITLE_GAP       10                      // between two words
#define FIRST_W         54                      // the game's picture: the first word, and from where to where the last one goes
#define LAST_FROM       144

// The word's own width, its shadow included.
static int TitleWidth( const char *word )
{
    int w = 0;

    for ( ; *word; word++ ) {
        w += strlen( TitleLetter( *word )->rows[0] ) + 1;
    }
    return w + 1;
}

void ButtonArt_DrawTitle( int set, titlePicture_t game, titlePicture_t to )
{
    static const char *const    words[] = { [SYMBOLS_PS5] = "OPTIONS", [SYMBOLS_XBOX] = "MENU", [SYMBOLS_DECK] = "MENU", [SYMBOLS_NINTENDO] = "+",
                                            [SYMBOLS_NINTENDO_OWN] = "+", [SYMBOLS_KEYBOARD] = "SPACE" };
    const char                  *word = words[set];
    int                         last = TITLE_W - LAST_FROM, wide = TitleWidth( word );
    int                         gap = ( TITLE_W - FIRST_W - wide - last ) / 2, at, x, y;

    gap = gap < TITLE_GAP ? gap : TITLE_GAP;
    at = ( TITLE_W - FIRST_W - wide - last - 2 * gap ) / 2;     // the whole line stays in the middle
    memset( to, 0, sizeof( titlePicture_t ) );
    for ( y = 0; y < TITLE_ROWS; y++ ) {
        memcpy( &to[y][at], &game[y][0], FIRST_W );
        memcpy( &to[y][at + FIRST_W + wide + 2 * gap], &game[y][LAST_FROM], last );
    }
    for ( at += FIRST_W + gap; *word; word++ ) {
        const char *const   *rows = TitleLetter( *word )->rows;
        int                 w = strlen( rows[0] );

        for ( y = 0; y < TITLE_ROWS; y++ ) {
            for ( x = 0; x < w + 2 && at + x < TITLE_W; x++ ) {
                char    sign = x < w && y < TITLE_H ? rows[y][x] : '.';
                int     value = sign == '#' ? 15 : sign == 'o' ? 11 : sign == '-' ? 7 : ShadowAt( rows, w, x, y );

                if ( value ) {
                    to[y][at + x] = value;
                }
            }
        }
        at += w + 1;
    }
}
