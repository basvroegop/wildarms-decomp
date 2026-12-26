// typing.c -- a line of text from the player, on a page of the settings menu: with a real keyboard, or on a drawn one with a controller
//
// The drawn one: the directions go over it, cross takes the letter, square takes the last one back, L1 and R1 change between small letters,
// capitals and signs, START goes on, circle goes back; or the player's own buttons for these (actions.c). With a real keyboard the letters are
// typed (window.c), Backspace takes one back, and Enter goes on: it is the cross in the menu, and typing puts the cursor on the key that goes on.
//
// The line may be a password. It is only in the caller's memory, which wipes it, and is never drawn or logged.
#include <string.h>
#include "port.h"
#include "setmenu.h"
#include "typing.h"

#define COLUMNS         12
#define LETTER_ROWS     4
#define KEY_W           22
#define KEYS_X          ( LIST_X + 12 )
#define KEYS_Y          ( LIST_Y + 44 )
#define SHOWN           36                              // letters of the line at most

static const char pages[3][LETTER_ROWS][COLUMNS + 1] = {
    { "1234567890-_", "qwertyuiop.@", "asdfghjkl'!?", "zxcvbnm,:/+=" },
    { "1234567890-_", "QWERTYUIOP.@", "ASDFGHJKL'!?", "ZXCVBNM,:/+=" },
    { "!\"#$%&'()*+,", "-./:;<=>?@[\\", "]^_`{|}~    ", "            " },
};

enum { KEY_PAGE, KEY_SPACE, KEY_ERASE, KEY_DONE, WIDE_KEYS };       // the row below them, each three columns wide

static const char   *label, *doneWord;
static char         *line;
static int          room, isSecret;
static int          page, column, row;

void Typing_Open( const char *what, char *to, int size, int secret, const char *done )
{
    label = what;
    line = to;
    room = size;
    isSecret = secret;
    doneWord = done;
    page = column = row = 0;
    Window_TakeText( 1 );
}

void Typing_Close( void )
{
    Window_TakeText( 0 );
}

static char LetterAt( int c, int r )
{
    char letter = r < LETTER_ROWS ? pages[page][r][c] : 0;

    return letter == ' ' ? 0 : letter;
}

static int Put( char letter )
{
    int length = strlen( line );

    if ( length + 1 >= room || ( letter & 0x80 && !isSecret ) ) {
        return 0;
    }
    line[length] = letter;
    line[length + 1] = 0;
    return 1;
}

static int Erase( void )
{
    int length = strlen( line );

    if ( !length ) {
        return 0;
    }
    while ( length > 1 && ( line[length - 1] & 0xC0 ) == 0x80 ) {       // all of a letter of more bytes
        line[--length] = 0;
    }
    line[length - 1] = 0;
    return 1;
}

// To the next key that is one.
static void Move( int across, int down )
{
    do {
        if ( row == LETTER_ROWS && across ) {
            column = ( column / 3 + across + WIDE_KEYS ) % WIDE_KEYS * 3 + 1;
            return;
        }
        column = ( column + across + COLUMNS ) % COLUMNS;
        row = ( row + down + LETTER_ROWS + 1 ) % ( LETTER_ROWS + 1 );
    } while ( row < LETTER_ROWS && !LetterAt( column, row ) );
}

static void Turn( int by )
{
    page = ( page + by + 3 ) % 3;
    while ( row < LETTER_ROWS && !LetterAt( column, row ) ) {
        row = row ? row - 1 : LETTER_ROWS;
    }
}

static int GoOn( void )
{
    if ( !*line ) {
        Sound_Blip( TONE_NO );
        return TYPING_GOES_ON;
    }
    Sound_Blip( TONE_CHANGE );
    return TYPING_DONE;
}

int Typing_Press( unsigned pressed )
{
    int letter, did = 1;

    while ( ( letter = Window_NextLetter() ) ) {
        if ( letter == '\b' ) {
            Erase();
        } else if ( letter >= ' ' ) {
            Put( letter );
        }
        row = LETTER_ROWS;
        column = KEY_DONE * 3 + 1;
    }
    if ( pressed & BUTTON_CIRCLE ) {
        return TYPING_BACK;
    }
    if ( pressed & BUTTON_START ) {
        return GoOn();
    }
    if ( pressed & ( BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT ) ) {
        Move( pressed & BUTTON_LEFT ? -1 : pressed & BUTTON_RIGHT ? 1 : 0, pressed & BUTTON_UP ? -1 : pressed & BUTTON_DOWN ? 1 : 0 );
        Sound_Blip( TONE_MOVE );
        return TYPING_GOES_ON;
    }
    if ( pressed & ( BUTTON_L1 | BUTTON_R1 ) ) {
        Turn( pressed & BUTTON_L1 ? -1 : 1 );
    } else if ( pressed & BUTTON_SQUARE ) {
        did = Erase();
    } else if ( !( pressed & BUTTON_CROSS ) ) {
        return TYPING_GOES_ON;
    } else if ( row < LETTER_ROWS ) {
        did = Put( LetterAt( column, row ) );
    } else if ( column / 3 == KEY_DONE ) {
        return GoOn();
    } else if ( column / 3 == KEY_PAGE ) {
        Turn( 1 );
    } else {
        did = column / 3 == KEY_SPACE ? Put( ' ' ) : Erase();
    }
    Sound_Blip( did ? TONE_CHANGE : TONE_NO );
    return TYPING_GOES_ON;
}

/* ===== Drawing ===== */

// Signs that the game's font does not have, or has as something else
static const struct { char letter; unsigned char rows[9]; } signs[] = {
    { ';', { 0x00, 0x00, 0x30, 0x30, 0x00, 0x30, 0x30, 0x10, 0x20 } }, { '[', { 0x38, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x38, 0x00 } },
    { ']', { 0x38, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x38, 0x00 } }, { '\\', { 0x40, 0x40, 0x20, 0x20, 0x10, 0x10, 0x08, 0x08, 0x00 } },
    { '^', { 0x10, 0x28, 0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } }, { '`', { 0x20, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
    { '{', { 0x18, 0x20, 0x20, 0x40, 0x20, 0x20, 0x20, 0x18, 0x00 } }, { '|', { 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00 } },
    { '}', { 0x30, 0x08, 0x08, 0x04, 0x08, 0x08, 0x08, 0x30, 0x00 } }, { '~', { 0x00, 0x00, 0x00, 0x34, 0x58, 0x00, 0x00, 0x00, 0x00 } },
};

static void DrawLetter( int x, int y, char letter )
{
    char    text[2] = { letter };
    int     i, j, k;

    for ( i = 0; i < sizeof( signs ) / sizeof( signs[0] ); i++ ) {
        if ( signs[i].letter == letter ) {
            for ( j = 0; j < 9; j++ ) {
                for ( k = 0; k < 8; k++ ) {
                    if ( signs[i].rows[j] & 0x80 >> k ) {
                        SetMenu_Dot( x + k, y + 1 + j, 0xF8F8F8, PUT );
                    }
                }
            }
            return;
        }
    }
    SetMenu_DrawText( x, y, WHITE, text );
}

static void DrawLine( int frame )
{
    int x = LIST_X + 14, letters = 0, i;

    SetMenu_DrawWindow( LIST_X, LIST_Y, LIST_W, 40 );
    SetMenu_DrawText( x, LIST_Y + 7, HEADING_COLOUR, label );
    for ( i = 0; line[i]; i++ ) {
        letters += ( line[i] & 0xC0 ) != 0x80;
    }
    for ( i = letters > SHOWN ? letters - SHOWN : 0; i < letters; i++, x += MENU_LETTER_STEP ) {       // the end of a long one
        DrawLetter( x, LIST_Y + 21, isSecret ? '*' : line[i] );
    }
    if ( frame / 16 % 2 == 0 ) {
        for ( i = 0; i < 6; i++ ) {
            SetMenu_Dot( x + i, LIST_Y + 31, 0xF8F8F8, PUT );
        }
    }
}

void Typing_Draw( int frame )
{
    static const char *const    pageNames[] = { "ABC", "#+=", "abc" };         // what comes next
    const char                  *names[WIDE_KEYS] = { pageNames[page], "Space", "Erase", doneWord };
    int                         i, j, width = 3 * KEY_W;

    DrawLine( frame );
    SetMenu_DrawWindow( LIST_X, KEYS_Y - 2, LIST_W, ( LETTER_ROWS + 1 ) * ROW_H + 18 );
    if ( row < LETTER_ROWS ) {
        SetMenu_DrawCursor( KEYS_X + column * KEY_W, KEYS_Y + 6 + row * ROW_H, KEY_W, frame );
    } else {
        SetMenu_DrawCursor( KEYS_X + column / 3 * width, KEYS_Y + 8 + row * ROW_H, width, frame );
    }
    for ( j = 0; j < LETTER_ROWS; j++ ) {
        for ( i = 0; i < COLUMNS; i++ ) {
            if ( LetterAt( i, j ) ) {
                DrawLetter( KEYS_X + i * KEY_W + 8, KEYS_Y + 7 + j * ROW_H, LetterAt( i, j ) );
            }
        }
    }
    for ( i = 0; i < WIDE_KEYS; i++ ) {
        SetMenu_DrawText( KEYS_X + i * width + ( width - (int)strlen( names[i] ) * MENU_LETTER_STEP ) / 2, KEYS_Y + 9 + LETTER_ROWS * ROW_H,
                          WHITE, names[i] );
    }
}
