// buttons.c -- which button symbols the game shows: the option "Button symbols"
//
// The game has pictures of the PlayStation's buttons in two places, "Controller Config." and the line with START in the title.
// With another set the port's own drawings (buttonart.c) take their place in video memory at the moment the game draws with
// them. They are textures like any other then, so they get the light, the colours, the resolution and the shape of the rest.
//
// The game must not notice, for it can read video memory, and tests compare it. So while such a symbol is on the screen there
// are two video memories: "vram", which is shown, and "keptVram", which has what the console's would have. Everything the game
// loads, clears, copies or draws goes into both, and it reads only the second (port/psyq/libgpu.c). When the symbols have gone
// and the two are the same again, the second one ends. With the PlayStation's symbols there is never a second one.
//
// "Automatic" goes by the controller that was used last; window.c says which.
#include <string.h>
#include "port.h"

int             buttonSymbols;                      // the setting
unsigned short  (*keptVram)[VRAM_W];

/* ===== The set ===== */

static int      padSet = SYMBOLS_KEYBOARD;          // of the controller that plays; the window's thread sets it
static char     keyLetters[BUTTON_SYMBOLS];         // the letters on the player's keys, where they are others than ours
static int      keysChanged;                        // counts that

int Buttons_Set( void )
{
    int pad = __atomic_load_n( &padSet, __ATOMIC_RELAXED );

    return buttonSymbols == SYMBOLS_AUTOMATIC || ( buttonSymbols == SYMBOLS_NINTENDO && pad == SYMBOLS_NINTENDO_OWN ) ? pad : buttonSymbols;
}

void Buttons_SetPad( int set )
{
    static const char *const names[] = {
        [SYMBOLS_PLAYSTATION] = "PlayStation", [SYMBOLS_PS5] = "PlayStation 5", [SYMBOLS_XBOX] = "Xbox", [SYMBOLS_DECK] = "Steam Deck", [SYMBOLS_NINTENDO_OWN] = "Nintendo",
        [SYMBOLS_NINTENDO] = "Nintendo, by the places",
        [SYMBOLS_KEYBOARD] = "keyboard"
    };

    if ( __atomic_exchange_n( &padSet, set, __ATOMIC_RELAXED ) != set ) {
        Log_Print( LOG_PAD, "button symbols that suit: %s", names[set] );
    }
}

// In the order of BUTTON_SYMBOLS.
static const unsigned symbolButtons[BUTTON_SYMBOLS] = {
    BUTTON_L2, BUTTON_R2, BUTTON_L1, BUTTON_R1, BUTTON_TRIANGLE, BUTTON_CIRCLE, BUTTON_CROSS, BUTTON_SQUARE, BUTTON_SELECT,
    BUTTON_START
};

void Buttons_SetKey( unsigned button, char letter )
{
    int i;

    for ( i = 0; i < BUTTON_SYMBOLS; i++ ) {
        if ( symbolButtons[i] == button && keyLetters[i] != letter ) {
            __atomic_store_n( &keyLetters[i], letter, __ATOMIC_RELAXED );
            __atomic_fetch_add( &keysChanged, 1, __ATOMIC_RELAXED );
        }
    }
}

void Buttons_Draw( int set, int symbol, buttonPicture_t picture )
{
    ButtonArt_Draw( set, symbol, set == SYMBOLS_KEYBOARD ? __atomic_load_n( &keyLetters[symbol], __ATOMIC_RELAXED ) : 0, picture );
}

// For port/game/controller.c. With the PlayStation's symbols too, as the disc has none of these.
int Buttons_DrawExtra( int number, buttonPicture_t picture )
{
    return ButtonArt_DrawExtra( Buttons_Set(), number, picture );
}

/* ===== The game's pictures in video memory ===== */

typedef struct {
    short   x, y, w, h;                             // in words, four dots each
} place_t;

#define PLACES          4
#define MOST_WORDS      1024                        // of one sheet's places together
#define FADES           2                           // frames without a symbol before the game's pictures come back

typedef struct {
    place_t         places[PLACES];
    unsigned        sum;                            // of what the game's own pictures have there: anything else is not touched
    void            (*draw)( int set );
    int             looked;                         // in this frame
    int             unused;                         // frames since it was drawn with
    int             shownSet, shownKeys;            // what is in vram; 0 the game's
    unsigned short  shown[MOST_WORDS];
} sheet_t;

#define SHEET_X         896                         // SY0.BIN's second sheet, 256 x 256 dots
#define SHEET_Y         256

// where the symbols are in that sheet, in dots
static const struct { unsigned char x, y; } symbolPlaces[BUTTON_SYMBOLS] = {
    { 192, 132 }, { 224, 132 }, { 192, 120 }, { 224, 120 }, { 192, 80 }, { 160, 80 }, { 176, 80 }, { 208, 80 }, { 200, 92 },
    { 160, 92 }
};

void Buttons_Place( int symbol, int *x, int *y )
{
    *x = symbolPlaces[symbol].x;
    *y = symbolPlaces[symbol].y;
}

static void PutDot( int x, int y, int value )
{
    unsigned short *word = &vram[y][x / 4];

    *word = ( *word & ~( 15 << x % 4 * 4 ) ) | value << x % 4 * 4;
}

static void DrawSymbols( int set )
{
    buttonPicture_t picture;
    int             i, x, y;

    for ( i = 0; i < BUTTON_SYMBOLS; i++ ) {
        Buttons_Draw( set, i, picture );
        for ( y = 0; y < BUTTON_H; y++ ) {
            for ( x = 0; x < ButtonArt_Width( i ); x++ ) {
                PutDot( SHEET_X * 4 + symbolPlaces[i].x + x, SHEET_Y + symbolPlaces[i].y + y, picture[y][x] );
            }
        }
    }
    ButtonArt_Colours( &vram[268][976] );
}

#define TITLE_X         896
#define TITLE_Y         0

static void DrawTitle( int set )
{
    titlePicture_t  game, own;
    int             x, y;

    for ( y = 0; y < TITLE_ROWS; y++ ) {
        for ( x = 0; x < TITLE_W; x++ ) {
            game[y][x] = keptVram[TITLE_Y + y][TITLE_X + x / 4] >> x % 4 * 4 & 15;
        }
    }
    ButtonArt_DrawTitle( set, game, own );
    for ( y = 0; y < TITLE_ROWS; y++ ) {
        for ( x = 0; x < TITLE_W; x++ ) {
            PutDot( TITLE_X * 4 + x, TITLE_Y + y, own[y][x] );
        }
    }
}

static sheet_t sheets[] = {
    // the faces; START and SELECT; L1 to R2; their colours
    { { { 936, 336, 16, 12 }, { 936, 348, 20, 12 }, { 944, 376, 16, 24 }, { 976, 268, 16, 1 } }, 0xB489C1C0, DrawSymbols },
    { { { TITLE_X, TITLE_Y, TITLE_W / 4, TITLE_ROWS } }, 0x81BAA287, DrawTitle },
};

#define SHEETS          ( (int)( sizeof( sheets ) / sizeof( sheets[0] ) ) )

// Takes a sheet's places together: a copy of them, or back.
static int Gather( const sheet_t *s, unsigned short (*from)[VRAM_W], unsigned short *to )
{
    int i, y, count = 0;

    for ( i = 0; i < PLACES; i++ ) {
        const place_t *p = &s->places[i];

        for ( y = 0; y < p->h; y++, count += p->w ) {
            memcpy( &to[count], &from[p->y + y][p->x], p->w * sizeof( *to ) );
        }
    }
    return count;
}

static unsigned Sum( const unsigned short *word, int count )
{
    unsigned sum = 2166136261u;

    while ( count-- ) {
        sum = ( sum ^ *word++ ) * 16777619u;
    }
    return sum;
}

static void BringBack( sheet_t *s )
{
    int i, y;

    if ( s->shownSet ) {
        Laid_Settle();
    }
    for ( i = 0; i < PLACES && s->shownSet; i++ ) {
        const place_t *p = &s->places[i];

        for ( y = p->y; y < p->y + p->h; y++ ) {
            memcpy( &vram[y][p->x], &keptVram[y][p->x], p->w * sizeof( **vram ) );
        }
    }
    s->shownSet = 0;
}

// The game draws with this sheet.
static void Use( sheet_t *s )
{
    static unsigned short   kept[VRAM_H][VRAM_W], now[MOST_WORDS];
    int                     set = Buttons_Set(), keys = __atomic_load_n( &keysChanged, __ATOMIC_RELAXED ), count, i;

    s->looked = 1;
    count = Gather( s, vram, now );
    if ( s->shownSet && memcmp( now, s->shown, count * sizeof( *now ) ) ) {
        s->shownSet = 0;                            // the game has loaded something there since, into both
    }
    if ( set == SYMBOLS_PLAYSTATION ) {
        BringBack( s );
        return;
    }
    if ( s->shownSet != set || s->shownKeys != keys ) {
        BringBack( s );
        Gather( s, vram, now );
        if ( Sum( now, count ) != s->sum ) {
            return;
        }
        Laid_Settle();
        if ( !keptVram ) {
            memcpy( kept, vram, sizeof( kept ) );
            keptVram = kept;
        }
        s->draw( set );
        Gather( s, vram, s->shown );
        s->shownSet = set;
        s->shownKeys = keys;
        for ( i = 0; i < PLACES; i++ ) {
            const place_t *p = &s->places[i];

            if ( p->w ) {
                Fine_Coarse( p->x, p->y, p->x + p->w - 1, p->y + p->h - 1 );
            }
        }
    }
    s->unused = 0;
}

void Buttons_LookAt( int x0, int y0, int x1, int y1 )
{
    int i, j;

    for ( i = 0; i < SHEETS; i++ ) {
        for ( j = 0; j < PLACES && !sheets[i].looked; j++ ) {
            const place_t *p = &sheets[i].places[j];

            if ( x0 < p->x + p->w && x1 >= p->x && y0 < p->y + p->h && y1 >= p->y ) {
                Use( &sheets[i] );
            }
        }
    }
}

// A save state is taken up (state.c), and with it the console's video memory. The symbols come back when the game draws with them.
void Buttons_TakenUp( void )
{
    int i;

    for ( i = 0; i < SHEETS; i++ ) {
        sheets[i].shownSet = sheets[i].unused = 0;
    }
    keptVram = NULL;
}

void Buttons_BeginFrame( void )
{
    int i, used = 0;

    for ( i = 0; i < SHEETS; i++ ) {
        sheets[i].looked = 0;
        if ( keptVram && sheets[i].shownSet && ++sheets[i].unused > FADES ) {
            BringBack( &sheets[i] );
        }
        used |= sheets[i].shownSet;
    }
    if ( keptVram && !used && !memcmp( vram, keptVram, VRAM_H * sizeof( *vram ) ) ) {
        keptVram = NULL;
    }
}
