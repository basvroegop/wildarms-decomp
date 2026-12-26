// setmenu.c -- the settings menu: a screen of the port's own, in the look of the game's windows
//
// It opens over whatever the game shows, at the one moment that is always safe: the game has done its work for a frame
// and waits for the screen (VSync, port/psyq/libetc.c). Nothing of the game runs until it is closed, and nothing of the
// game is touched. Its clock is held, so afterwards it goes on with the same frame as if no time had passed; the disc's
// sound waits with it, and only the music of the sound chip plays on. While a film plays or a save is on its way to the
// memory card it does not open.
//
// What it opens by: both sticks pressed or F1 (input.c), entries of the game's own Options window (port/game/option.c), and icons of its main
// menu (port/game/mainmenu.c). The first two give everything, in parts under headings; an entry or icon gives what belongs to it, a page.
// What is in it: the table in settings.c.
//
// The letters, the window's frame and the cursor are the game's, read from the player's disc (SY0.BIN) when it first
// opens. In the game the frame is the one the player has made of it with the "Window" editor. Everything is drawn in 320 x 240
// dots, each a block of dots where the game's picture is finer than that.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "../include/controller.h"
#include "../include/option.h"
#include "mods.h"
#include "setmenu.h"
#include "touch.h"

#define WIDTH           320                     // of the drawing
#define HEIGHT          240

/* ===== The game's pictures ===== */

#define ART_FILE        "\\SYS\\SY0.BIN;1"
#define ART_ADDR        0x80164000u             // where the game loads it: it begins with addresses in there
#define LZ_RING         4096
#define LZ_START        0xFEE

enum { ART_COLOURS, ART_FONT, ART_WINDOW, ART_FACES = 4, ART_CURSOR };

// where in ART_COLOURS: tables of 16 colours
#define COLOURS_FONT    0x000                   // 16 of them, a letter's colour is the row 15 - n
#define COLOURS_WINDOW  0x200
#define COLOURS_BUTTONS 0x380
#define COLOURS_FACES   0xA00                   // four
#define COLOURS_CURSOR  0xC00

// the frame as the "Window" editor changes it, in video memory
#define FRAME_X         898
#define FRAME_Y         264
#define FRAME_COLOURS_X 976
#define FRAME_COLOURS_Y 256
#define FRAME_SIDE      32                      // dots, 8 of them border on each side

typedef unsigned char   colourIndex_t;

static int              artLoaded, artMissing;
static colourIndex_t    font[256][256], cursorCells[32][256];
static colourIndex_t    faces[2 * FACE_H][256];         // two by two; of each the first of three
static colourIndex_t    frameDots[FRAME_SIDE][FRAME_SIDE], discFrame[FRAME_SIDE][FRAME_SIDE];
static colourIndex_t    buttonDots[256][256];           // the window's sheet: it has the button symbols too (buttons.c)
static unsigned short   buttonColours[16];
static unsigned short   fontColours[16][16], faceColours[4][16], cursorColours[16], frameColours[16], discFrameColours[16];

// The game's packing: flag bytes, each bit for a byte as it is or for a repetition of what went before.
static int Unpack( const unsigned char *from, const unsigned char *end, unsigned char *to, int size )
{
    unsigned char   ring[LZ_RING] = { 0 };
    int             at = LZ_START, done = 0, flags = 0;

    for ( from += 4; done < size; ) {
        if ( !( ( flags >>= 1 ) & 0x100 ) ) {
            if ( from >= end ) {
                return 0;
            }
            flags = *from++ | 0xFF00;
        }
        if ( from + 2 > end ) {
            return 0;
        }
        if ( flags & 1 ) {
            to[done++] = ring[at++ % LZ_RING] = *from++;
        } else {
            int place = from[0] | ( from[1] & 0xF0 ) << 4, length = ( from[1] & 0xF ) + 3;

            for ( from += 2; length-- && done < size; place++ ) {
                to[done++] = ring[at++ % LZ_RING] = ring[place % LZ_RING];
            }
        }
    }
    return 1;
}

// A picture of 16 colours, at most 256 dots wide.
static int UnpackPicture( const unsigned char *file, int size, int number, colourIndex_t (*to)[256], int width, int rows )
{
    static unsigned char    packed[128 * 256];
    unsigned                at = ( (const unsigned *)file )[number] - ART_ADDR;
    int                     x, y;

    if ( at >= size || !Unpack( file + at, file + size, packed, width / 2 * rows ) ) {
        return 0;
    }
    for ( y = 0; y < rows; y++ ) {
        for ( x = 0; x < width; x++ ) {
            to[y][x] = packed[y * width / 2 + x / 2] >> x % 2 * 4 & 15;
        }
    }
    return 1;
}

static int LoadArt( void )
{
    int                     sector, size, i, done;
    unsigned char           *file;
    unsigned                colours;

    if ( artLoaded || artMissing ) {
        return artLoaded;
    }
    artMissing = 1;
    if ( !Disc_FindFile( ART_FILE, &sector, &size ) || size < 64 ) {
        Log_Always( "settings: %s is not on the disc", ART_FILE );
        return 0;
    }
    file = malloc( size + SECTOR_BYTES );
    for ( i = 0; i * SECTOR_BYTES < size; i++ ) {
        Disc_ReadSector( sector + i, file + i * SECTOR_BYTES );
    }
    colours = ( (const unsigned *)file )[ART_COLOURS] - ART_ADDR;
    done = colours + 0x1000 <= size && UnpackPicture( file, size, ART_FONT, font, 256, 256 )
           && UnpackPicture( file, size, ART_WINDOW, buttonDots, 256, 256 )
           && UnpackPicture( file, size, ART_CURSOR, cursorCells, 256, 32 )
           && UnpackPicture( file, size, ART_FACES, faces, 6 * FACE_W, 2 * FACE_H );
    if ( done ) {
        memcpy( fontColours, file + colours + COLOURS_FONT, sizeof( fontColours ) );
        memcpy( faceColours, file + colours + COLOURS_FACES, sizeof( faceColours ) );
        memcpy( cursorColours, file + colours + COLOURS_CURSOR, sizeof( cursorColours ) );
        memcpy( buttonColours, file + colours + COLOURS_BUTTONS, sizeof( buttonColours ) );
        memcpy( discFrameColours, file + colours + COLOURS_WINDOW, sizeof( discFrameColours ) );
        for ( i = 0; i < FRAME_SIDE; i++ ) {
            memcpy( discFrame[i], &buttonDots[8 + i][8], FRAME_SIDE );
        }
    } else {
        Log_Always( "settings: %s is not what was expected", ART_FILE );
    }
    free( file );
    artLoaded = done;
    artMissing = !done;
    return done;
}

// Mods may have other pictures (mods.c).
void SetMenu_ForgetArt( void )
{
    artLoaded = artMissing = 0;
}

// The player's own frame if the game has one in video memory, else the one on the disc.
static void ChooseFrame( void )
{
    const unsigned short    *own = &vram[FRAME_COLOURS_Y][FRAME_COLOURS_X];
    int                     x, y, any = 0;

    memcpy( frameDots, discFrame, sizeof( frameDots ) );
    memcpy( frameColours, discFrameColours, sizeof( frameColours ) );
    for ( x = 0; x < 16; x++ ) {
        any |= own[x];
    }
    if ( any && !strcmp( Program_Name(), "main" ) ) {
        memcpy( frameColours, own, sizeof( frameColours ) );
        for ( y = 0; y < FRAME_SIDE; y++ ) {
            for ( x = 0; x < FRAME_SIDE; x++ ) {
                frameDots[y][x] = vram[FRAME_Y + y][FRAME_X + x / 4] >> x % 4 * 4 & 15;
            }
        }
    }
}

/* ===== Drawing ===== */

static unsigned     *canvas, *behind;           // PICTURE_DOTS each
static int          scaleX, scaleY;             // of the drawing's dots on the canvas
static int          beside;                     // columns of the drawing on each side of it, in a wider picture
static int          detail;                     // of the picture behind: so many of its dots for each of the console's

#define CANVAS_W        ( ( WIDTH + 2 * beside ) * scaleX )

void SetMenu_Dot( int x, int y, unsigned colour, blend_t blend )
{
    int i, j;

    if ( x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT ) {
        return;
    }
    for ( j = 0; j < scaleY; j++ ) {
        for ( i = 0; i < scaleX; i++ ) {
            unsigned *to = &canvas[( y * scaleY + j ) * CANVAS_W + ( beside + x ) * scaleX + i];

            if ( blend == PUT ) {
                *to = colour;
            } else if ( blend == MIX ) {
                *to = ( ( *to >> 1 ) & 0x7F7F7F ) + ( ( colour >> 1 ) & 0x7F7F7F );
            } else {
                unsigned    r = *to >> 16 & 255, g = *to >> 8 & 255, b = *to & 255;

                r = r > colour ? r - colour : 0;
                g = g > colour ? g - colour : 0;
                b = b > colour ? b - colour : 0;
                *to = r << 16 | g << 8 | b;
            }
        }
    }
}

static unsigned Colour24( unsigned colour )
{
    unsigned r = colour & 31, g = colour >> 5 & 31, b = colour >> 10 & 31;

    return ( r << 3 | r >> 2 ) << 16 | ( g << 3 | g >> 2 ) << 8 | ( b << 3 | b >> 2 );
}

// The console's 15 bits; a colour of 0 is a hole.
static void ColourDot( int x, int y, unsigned short colour, blend_t blend )
{
    if ( colour ) {
        SetMenu_Dot( x, y, Colour24( colour ), blend );
    }
}

#define LETTER_W        8

static int          cursorY = -1;               // the words on its row, for play.c: a list draws the cursor first and then its rows, from the left
static char         underCursor[48];

const char *SetMenu_UnderCursor( void )
{
    return underCursor;
}

void SetMenu_DrawText( int x, int y, int colour, const char *text )
{
    int i, j;

    if ( y == cursorY + 1 && cursorY >= 0 ) {
        snprintf( underCursor, sizeof( underCursor ), "%s", text );
        cursorY = -1;
    }
    for ( ; *text; text++, x += MENU_LETTER_STEP ) {
        int c = *text & 0x7F;

        for ( j = 0; j < MENU_LETTER_H; j++ ) {
            for ( i = 0; i < LETTER_W; i++ ) {
                ColourDot( x + i, y + j, fontColours[15 - colour][font[c / 32 * 16 + j][c % 32 * 8 + i]], PUT );
            }
        }
    }
}

void SetMenu_DrawFace( int x, int y, int look, int lines )
{
    int i, j;

    for ( j = 0; j < lines; j++ ) {
        for ( i = 0; i < FACE_W; i++ ) {
            ColourDot( x + i, y + j, faceColours[look][faces[look / 2 * FACE_H + j][look % 2 * 3 * FACE_W + i]], PUT );
        }
    }
}

int SetMenu_DrawLines( int x, int y, int lines, int letters, const char *text )
{
    char    part[64];
    int     used = 0;

    for ( ; used < lines && *text; used++, y += 13 ) {
        int all = strlen( text ), length = all;

        if ( all > letters ) {
            for ( length = letters; length > 0 && text[length] != ' '; length-- ) {
            }
            length = length ? length : letters;
        }
        memcpy( part, text, length );
        part[length] = 0;
        if ( used == lines - 1 && length < all ) {
            strcpy( &part[length > letters - 2 ? letters - 2 : length], ".." );        // there is more
        }
        SetMenu_DrawText( x, y, WHITE, part );
        text += length;
        text += *text == ' ';
    }
    return used;
}

void SetMenu_WriteIn( unsigned *dots, int w, int h, int x, int y, int by, int letters, const char *text )
{
    int i, j;

    if ( !LoadArt() ) {
        return;
    }
    for ( ; *text; text++, x += MENU_LETTER_STEP * by ) {
        int c = *text & 0x7F;

        for ( j = 0; j < MENU_LETTER_H * by; j++ ) {
            for ( i = 0; i < LETTER_W * by; i++ ) {
                unsigned colour = fontColours[15 - letters][font[c / 32 * 16 + j / by][c % 32 * 8 + i / by]];

                if ( colour && x + i >= 0 && y + j >= 0 && x + i < w && y + j < h ) {
                    dots[( y + j ) * w + x + i] = Colour24( colour );
                }
            }
        }
    }
}

// Where in the frame's 32 dots a dot of a window comes from: the borders once, the middle again and again.
static int FramePlace( int at, int size )
{
    return at < 8 ? at : at >= size - 8 ? at - size + FRAME_SIDE : 8 + ( at - 8 ) % 16;
}

static void PutBlock( unsigned *dots, int w, int h, int x, int y, int by, unsigned colour )
{
    int i, j;

    for ( j = y < 0 ? -y : 0; j < by && y + j < h; j++ ) {
        for ( i = x < 0 ? -x : 0; i < by && x + i < w; i++ ) {
            dots[( y + j ) * w + x + i] = colour;
        }
    }
}

void SetMenu_WriteFace( unsigned *dots, int w, int h, int x, int y, int by, int look )
{
    int i, j;

    for ( j = 0; j < FACE_H && LoadArt(); j++ ) {
        for ( i = 0; i < FACE_W; i++ ) {
            unsigned colour = faceColours[look][faces[look / 2 * FACE_H + j][look % 2 * 3 * FACE_W + i]];

            if ( colour ) {
                PutBlock( dots, w, h, x + i * by, y + j * by, by, Colour24( colour ) );
            }
        }
    }
}

void SetMenu_WriteWindow( unsigned *dots, int w, int h, int x, int y, int by, int wide, int high )
{
    int i, j;

    if ( !LoadArt() ) {
        return;
    }
    ChooseFrame();
    for ( j = 0; j < high; j++ ) {
        for ( i = 0; i < wide; i++ ) {
            unsigned colour = frameColours[frameDots[FramePlace( j, high )][FramePlace( i, wide )]];

            if ( colour ) {
                PutBlock( dots, w, h, x + i * by, y + j * by, by, Colour24( colour ) );
            }
        }
    }
}

void SetMenu_Write( unsigned *dots, int w, int h, int x, int y, int by, const char *text )
{
    SetMenu_WriteIn( dots, w, h, x, y, by, LETTERS_WHITE, text );
}

// A button symbol of the set in force (buttons.c).
static void ReadSymbol( int symbol, buttonPicture_t picture, unsigned short colours[16] )
{
    int set = Buttons_Set(), fromX, fromY, j;

    if ( set != SYMBOLS_PLAYSTATION ) {
        Buttons_Draw( set, symbol, picture );
        ButtonArt_Colours( colours );
        return;
    }
    Buttons_Place( symbol, &fromX, &fromY );
    for ( j = 0; j < BUTTON_H; j++ ) {
        memcpy( picture[j], &buttonDots[fromY + j][fromX], ButtonArt_Width( symbol ) );
    }
    memcpy( colours, buttonColours, 16 * sizeof( *colours ) );
}

// The game's L1, R1, L2 and R2 are dark on dark, and its SELECT is a word across a key that is too small for it. Its own menu has them on a
// lighter ground. Here the first four are the port's, and of the last one only the word is taken.
static void ReadClearSymbol( int symbol, buttonPicture_t picture, unsigned short colours[16] )
{
    int i;

    ReadSymbol( symbol, picture, colours );
    if ( Buttons_Set() != SYMBOLS_PLAYSTATION ) {
        return;
    }
    if ( symbol < SYMBOL_FACES ) {
        Buttons_Draw( SYMBOLS_DECK, symbol, picture );
        ButtonArt_Colours( colours );
    } else if ( symbol == SYMBOL_SELECT ) {
        for ( i = 0; i < 16; i++ ) {
            colours[i] = ( colours[i] & 31 ) >= 20 ? colours[i] : 0;
        }
    }
}

// Of one of the game's own buttons, whatever it is for.
static void DrawOwnSymbol( int x, int y, int symbol )
{
    buttonPicture_t picture;
    unsigned short  colours[16];
    int             i, j;

    ReadClearSymbol( symbol, picture, colours );
    for ( j = 0; j < BUTTON_H; j++ ) {
        for ( i = 0; i < ButtonArt_Width( symbol ); i++ ) {
            ColourDot( x + i, y + j, colours[picture[j][i]], PUT );
        }
    }
}

int SetMenu_SymbolWidth( int symbol )
{
    int number = Actions_Number( symbol );

    return number ? ButtonArt_Width( number == NUMBER_START ? SYMBOL_START : number - 1 ) : 0;
}

int SetMenu_DrawSymbol( int x, int y, int symbol )
{
    int number = Actions_Number( symbol );

    if ( number ) {
        DrawOwnSymbol( x, y, number == NUMBER_START ? SYMBOL_START : number - 1 );
    }
    return SetMenu_SymbolWidth( symbol );
}

int SetMenu_WriteButton( unsigned *dots, int w, int h, int x, int y, int by, int number )
{
    buttonPicture_t picture;
    unsigned short  colours[16];
    int             symbol = number == NUMBER_START ? SYMBOL_START : number - 1, width, i, j;

    if ( !LoadArt() ) {
        return 0;
    }
    if ( symbol < BUTTON_SYMBOLS ) {
        ReadClearSymbol( symbol, picture, colours );
        width = ButtonArt_Width( symbol );
    } else {
        width = Buttons_DrawExtra( number, picture );
        ButtonArt_Colours( colours );
    }
    for ( j = 0; j < BUTTON_H * by; j++ ) {
        for ( i = 0; i < width * by; i++ ) {
            unsigned colour = colours[picture[j / by][i / by]];

            if ( colour && x + i >= 0 && y + j >= 0 && x + i < w && y + j < h ) {
                dots[( y + j ) * w + x + i] = Colour24( colour );
            }
        }
    }
    return width * by;
}

#define SHADOW          8

void SetMenu_DrawWindow( int x, int y, int w, int h )
{
    int i, j;

    for ( j = 0; j < h; j++ ) {
        for ( i = 0; i < w; i++ ) {
            ColourDot( x + i, y + j, frameColours[frameDots[FramePlace( j, h )][FramePlace( i, w )]], PUT );
        }
    }
    for ( j = SHADOW; j < h + SHADOW; j++ ) {
        for ( i = j < h ? w : SHADOW; i < w + SHADOW; i++ ) {
            int away = i - w > j - h ? i - w : j - h;

            SetMenu_Dot( x + i, y + j, 0x80 * ( SHADOW - away ) / SHADOW, DARKEN );
        }
    }
}

// Where the cursor and the arrows stand on the page that is drawn now, for a finger (Tap).
static struct { int x, y, w; } cursor;
static struct { int x, y; } arrows[2];                  // [1]: the one that points up; y 0: there is none

#define CURSOR_H        13
#define CURSOR_CELLS    16                      // its pattern moves: pictures of 32 x 16 dots, eight in a row

void SetMenu_DrawCursor( int x, int y, int w, int frame )
{
    int i, j, cell = frame / 2 % CURSOR_CELLS;

    cursor.x = x;
    cursor.y = y;
    cursor.w = w;
    cursorY = y;
    for ( j = 0; j < CURSOR_H; j++ ) {
        for ( i = 0; i < w; i++ ) {
            if ( i == 0 || j == 0 ) {
                SetMenu_Dot( x + i, y + j, 0x808080, MIX );
            } else if ( i == w - 1 || j == CURSOR_H - 1 ) {
                SetMenu_Dot( x + i, y + j, 0x101010, MIX );
            } else {
                ColourDot( x + i, y + j, cursorColours[cursorCells[cell / 8 * 16 + j][cell % 8 * 32 + i % 32]], MIX );
            }
        }
    }
}

// There is more above (up) or below.
void SetMenu_DrawArrow( int x, int y, int up )
{
    int i, j;

    arrows[up].x = x;
    arrows[up].y = y;
    for ( j = 0; j < 4; j++ ) {
        for ( i = -j; i <= j; i++ ) {
            SetMenu_Dot( x + i, up ? y + j : y + 3 - j, 0xF8F8F8, PUT );
        }
    }
}

// The game's picture at the place it has on the screen: over the whole width, its lines in the middle.
static int TakePicture( void )
{
    static unsigned *picture;
    int             w, h, more, x, y, top;

    if ( !picture ) {
        picture = malloc( PICTURE_DOTS * sizeof( *picture ) );
        behind = malloc( PICTURE_DOTS * sizeof( *behind ) );
        canvas = malloc( PICTURE_DOTS * sizeof( *canvas ) );
    }
    if ( !picture || !behind || !canvas || !Screen_Read( picture, &w, &h, &more, &detail ) ) {
        return 0;
    }
    scaleX = ( w - more > WIDTH ? 2 : 1 ) * detail;
    beside = more / 2;
    scaleY = ( h > 256 ? 2 : 1 ) * detail;
    w *= detail;
    h *= detail;
    memset( behind, 0, PICTURE_DOTS * sizeof( *behind ) );
    top = ( HEIGHT * scaleY - h ) / 2;
    for ( y = 0; y < HEIGHT * scaleY; y++ ) {
        for ( x = 0; x < CANVAS_W && y >= top && y < top + h; x++ ) {
            behind[y * CANVAS_W + x] = picture[( y - top ) * w + x * w / CANVAS_W];
        }
    }
    return 1;
}

// The game's picture in w x h dots, three bytes each, without what a wider one has at its sides.
void SetMenu_ReadPicture( unsigned char *to, int w, int h )
{
    SetMenu_Shrink( to, w, h, behind + beside * scaleX, CANVAS_W, WIDTH * scaleX, HEIGHT * scaleY );
}

// The same of any picture of fullW x fullH, whose rows are stride dots apart.
void SetMenu_Shrink( unsigned char *to, int w, int h, const unsigned *from, int stride, int fullW, int fullH )
{
    int x, y, i, j;

    for ( y = 0; y < h; y++ ) {
        for ( x = 0; x < w; x++, to += 3 ) {
            int x0 = x * fullW / w, x1 = ( x + 1 ) * fullW / w, y0 = y * fullH / h, y1 = ( y + 1 ) * fullH / h;
            int sum[3] = { 0 }, count = ( x1 - x0 ) * ( y1 - y0 );

            for ( j = y0; j < y1; j++ ) {
                for ( i = x0; i < x1; i++ ) {
                    unsigned dot = from[j * stride + i];

                    sum[0] += dot >> 16 & 255;
                    sum[1] += dot >> 8 & 255;
                    sum[2] += dot & 255;
                }
            }
            for ( i = 0; i < 3; i++ ) {
                to[i] = sum[i] / count;
            }
        }
    }
}

// Such a picture at a place of the drawing, wide x high of its dots.
void SetMenu_DrawPicture( int x, int y, int wide, int high, const unsigned char *from, int w, int h )
{
    int i, j;

    for ( j = 0; j < high * scaleY; j++ ) {
        for ( i = 0; i < wide * scaleX; i++ ) {
            const unsigned char *dot = from + ( j * h / ( high * scaleY ) * w + i * w / ( wide * scaleX ) ) * 3;

            canvas[( y * scaleY + j ) * CANVAS_W + ( beside + x ) * scaleX + i] = dot[0] << 16 | dot[1] << 8 | dot[2];
        }
    }
}

/* ===== The menu ===== */

int SetMenu_PageJump( int at, int by, int rows, int page )
{
    at += by * page;
    return at < 0 ? 0 : at >= rows ? rows - 1 : at;
}

#define VISIBLE         8                       // rows at most; more than that move along with the cursor
#define VALUE_X         152
#define REPEAT_AFTER    20                      // frames a direction is held before it repeats
#define REPEAT_EVERY    4

typedef enum {
    ROW_OPTION,                                 // of: its number in settings.c's table
    ROW_HEADING,                                // of: a page
    ROW_SUBHEADING,                             // of: the first option under it, which has its text
    ROW_ORIGINAL,                               // the page the game has itself; of: the port's page it is on
    ROW_STATES,                                 // the page of the save states
    ROW_ACHIEVEMENTS,                           // that of the achievements
    ROW_ACCOUNT,                                // that of who is logged in for them
    ROW_MODS,                                   // that of the mods
    ROW_FILES,                                  // the app's own page, on Android
    ROW_SECOND,                                 // the page of the second screen, from that of the screen
    ROW_DEFAULTS,
    ROW_QUIT,
    ROW_BACK
} rowKind_t;

static const struct {
    const char  *title;
    const char  *original;                      // the line for the game's own page, if there is one
    int         first;                          // that line comes first
    const char  *help[2];
} pages[PAGES] = {
    [PAGE_ALL] = { "Settings" },
    [PAGE_SCREEN] = { "Screen", "Position", 0, { "The original's: moves the picture and", "the small windows of the field." } },
    [PAGE_SECOND] = { "Second screen" },
    [PAGE_SOUND] = { "Sound", "Stereo or mono", 0, { "The original's: how the game mixes", "its sound." } },
    [PAGE_CONTROLLER] = { "Controller", "Controller Config.", 1, { "The original's: what the buttons do,", "those of fast forward too." } },
    [PAGE_MAP] = { "Map" },
    [PAGE_SETTINGS] = { "Settings" },
    [PAGE_STATES] = { "Save states" },
    [PAGE_ACHIEVEMENTS] = { "Achievements" },
    [PAGE_ACCOUNT] = { "RetroAchievements" },
    [PAGE_MODS] = { "Mods" },
};

#define MOST_ROWS       64

static struct {
    rowKind_t   kind;
    int         of;
} rows[MOST_ROWS];
static int          rowCount, visible;

static int          page;                       // PAGE_ALL or one of them
static int          isWithin;                   // the page of a row has been opened from here, and goes back:
static int          pageBefore, rowBefore, topBefore;
static int          row, top;                   // under the cursor; the first one that is shown
static int          sure;                       // "All defaults" or "Quit game" has been picked once
static const char   *problem;                   // why the settings could not be kept
static int          wanted, wantedAt;           // SetMenu_Ask
static int          wantedPage;
static int          withoutStates;              // SetMenu_AskWithoutStates
static int          original;                   // for SetMenu_TakeOriginal
static int          atOnce;                     // SetMenu_AskNow

static void AddRow( rowKind_t kind, int of )
{
    rows[rowCount].kind = kind;
    rows[rowCount++].of = of;
}

static int IsHeading( int i )
{
    return rows[i].kind == ROW_HEADING || rows[i].kind == ROW_SUBHEADING;
}

// Whether the first option of a page has a heading of its own: among all options those stand in the place of the page's.
static int HasSubheadings( int part )
{
    int i;

    for ( i = 0; Settings_Get( i )->page != part; i++ ) {
    }
    return Settings_Get( i )->heading != NULL;
}

static void MakeRows( void )
{
    int part, i;

    rowCount = 0;
    if ( page == PAGE_ALL ) {                   // what a player looks for on the title too: before all options, under no heading
        AddRow( ROW_ACHIEVEMENTS, 0 );
        if ( !withoutStates ) {
            AddRow( ROW_STATES, 0 );
        }
    }
    for ( part = PAGE_ALL + 1; part < PAGE_STATES; part++ ) {
        if ( ( page != PAGE_ALL && page != part ) || ( part == PAGE_SECOND && !Lower_IsPossible() ) ) {
            continue;
        }
        if ( page == PAGE_ALL && !HasSubheadings( part ) ) {
            AddRow( ROW_HEADING, part );
        } else if ( page != PAGE_ALL && pages[part].original && pages[part].first ) {
            AddRow( ROW_ORIGINAL, part );
        }
        for ( i = 0; i < Settings_Count(); i++ ) {
            const setting_t *setting = Settings_Get( i );

            if ( setting->page == part && !( Port_OnAndroid() && setting->value == &windowFull )
                 && !( !Touch_IsPossible() && ( setting->value == &touchMode || setting->value == &touchSize || setting->value == &touchGlass ) ) ) {
                if ( Settings_Get( i )->heading ) {
                    AddRow( ROW_SUBHEADING, i );
                }
                AddRow( ROW_OPTION, i );
            }
        }
        if ( page == PAGE_SCREEN && Lower_IsPossible() ) {
            AddRow( ROW_SECOND, part );
        }
        if ( part == PAGE_SETTINGS ) {
            AddRow( ROW_ACCOUNT, part );
            AddRow( ROW_MODS, part );
            if ( Port_OnAndroid() ) {
                AddRow( ROW_FILES, part );
            }
        }
        if ( page != PAGE_ALL && pages[part].original && !pages[part].first ) {
            AddRow( ROW_ORIGINAL, part );
        }
    }
    if ( page == PAGE_ALL || page == PAGE_SETTINGS ) {
        AddRow( ROW_DEFAULTS, 0 );
        AddRow( ROW_QUIT, 0 );
    }
    AddRow( ROW_BACK, 0 );
    visible = rowCount < VISIBLE ? rowCount : VISIBLE;
    top = 0;
    row = IsHeading( 0 );
}

// The option on a row, or NULL.
static const setting_t *OptionOn( int i )
{
    return rows[i].kind == ROW_OPTION ? Settings_Get( rows[i].of ) : NULL;
}

static void GoTo( int to )
{
    int from;

    row = to;
    from = row > 0 && IsHeading( row - 1 ) ? row - 1 : row;        // its heading is to be seen too
    top = from < top ? from : row >= top + visible ? row - visible + 1 : top;
    sure = 0;
    Sound_Blip( TONE_MOVE );
}

static void Move( int by )
{
    int to = row;

    do {
        to = ( to + by + rowCount ) % rowCount;
    } while ( IsHeading( to ) );
    GoTo( to );
}

// To the first line of the next or the last part; from the last part to the first and back. A part begins with its heading, and the first has none.
static void MovePart( int by )
{
    int to = row;

    if ( page != PAGE_ALL ) {
        return;
    }
    while ( by < 0 && to > 0 && !IsHeading( to ) ) {
        to--;
    }
    do {
        to = ( to + by + rowCount ) % rowCount;
    } while ( to > 0 && !IsHeading( to ) );
    GoTo( to + ( to > 0 ) );
    top = to < rowCount - visible ? to : rowCount - visible;
}

// round: after the last choice comes the first one. A number has an end.
static void Change( int by, int round )
{
    int most, value;

    if ( !OptionOn( row ) ) {
        return;
    }
    most = Settings_Most( rows[row].of );
    value = *OptionOn( row )->value + by;
    if ( round ) {
        value = ( value + most + 1 ) % ( most + 1 );
    }
    if ( value < 0 || value > most ) {
        Sound_Blip( TONE_NO );
        return;
    }
    Settings_Set( rows[row].of, value );
    Sound_Blip( TONE_CHANGE );
}

static void OpenPage( void )
{
    if ( page == PAGE_STATES ) {
        StateMenu_Open();
    } else if ( page == PAGE_ACHIEVEMENTS || page == PAGE_ACCOUNT ) {
        AchieveMenu_Open( page == PAGE_ACHIEVEMENTS );
    } else if ( page == PAGE_MODS ) {
        ModMenu_Open();
    } else {
        MakeRows();
    }
}

static void OpenWithin( int which )
{
    pageBefore = page;
    rowBefore = row;
    topBefore = top;
    isWithin = 1;
    page = which;
    OpenPage();
    Sound_Blip( TONE_CHANGE );
}

// What a press does; 0 closes the menu.
static int Press( unsigned pressed )
{
    const setting_t *s = OptionOn( row );
    int             isList = s && s->choices;

    if ( pressed & BUTTON_CIRCLE || ( pressed & BUTTON_CROSS && rows[row].kind == ROW_BACK ) ) {
        return 0;
    }
    if ( pressed & ( BUTTON_UP | BUTTON_DOWN ) ) {
        Move( pressed & BUTTON_UP ? -1 : 1 );
    } else if ( pressed & ( BUTTON_L1 | BUTTON_R1 ) ) {
        MovePart( pressed & BUTTON_L1 ? -1 : 1 );
    } else if ( pressed & ( BUTTON_LEFT | BUTTON_RIGHT ) ) {
        Change( pressed & BUTTON_LEFT ? -1 : 1, isList );
    } else if ( pressed & BUTTON_CROSS && rows[row].kind == ROW_DEFAULTS ) {
        if ( sure ) {
            problem = Settings_Reset();
            Mods_Reset();
        }
        sure = !sure;
        Sound_Blip( TONE_CHANGE );
    } else if ( pressed & BUTTON_CROSS && rows[row].kind == ROW_QUIT ) {
        if ( sure ) {                           // no save is on its way to a card: then the menu would not have opened
            Log_Always( "settings: the player quits" );
            Port_Exit( 0 );
        }
        sure = 1;
        Sound_Blip( TONE_CHANGE );
    } else if ( pressed & BUTTON_CROSS && rows[row].kind == ROW_STATES ) {
        OpenWithin( PAGE_STATES );
    } else if ( pressed & BUTTON_CROSS && rows[row].kind == ROW_ACHIEVEMENTS ) {
        OpenWithin( PAGE_ACHIEVEMENTS );
    } else if ( pressed & BUTTON_CROSS && rows[row].kind == ROW_ACCOUNT ) {
        OpenWithin( PAGE_ACCOUNT );
    } else if ( pressed & BUTTON_CROSS && rows[row].kind == ROW_MODS ) {
        OpenWithin( PAGE_MODS );
    } else if ( pressed & BUTTON_CROSS && rows[row].kind == ROW_SECOND ) {
        OpenWithin( PAGE_SECOND );
    } else if ( pressed & BUTTON_CROSS && rows[row].kind == ROW_FILES ) {
        Package_ShowFiles();                    // over the game, which stands still meanwhile
    } else if ( pressed & BUTTON_CROSS && rows[row].kind == ROW_ORIGINAL ) {
        original = page;
        return 0;
    } else if ( pressed & BUTTON_CROSS && isList ) {
        Change( 1, 1 );
    }
    return 1;
}

// To the page before this one; 0 when there is none.
static int GoBack( void )
{
    if ( !isWithin ) {
        return 0;
    }
    page = pageBefore;
    MakeRows();
    row = rowBefore;
    top = topBefore;
    isWithin = 0;
    Sound_Blip( TONE_CHANGE );
    return 1;
}

// On a page that is no list of options.
static int PressOwn( unsigned pressed )
{
    int does = page == PAGE_STATES ? StateMenu_Press( pressed ) : page == PAGE_MODS ? ModMenu_Press( pressed ) : AchieveMenu_Press( pressed );

    return ( does == STATES_BACK && GoBack() ) || does == STATES_STAY;
}

void SetMenu_DrawHeading( const char *title, int y )
{
    int x = LIST_X + 10 + strlen( title ) * MENU_LETTER_STEP + 6;

    SetMenu_DrawText( LIST_X + 8, y, HEADING_COLOUR, title );
    for ( ; x < LIST_X + LIST_W - 12; x++ ) {
        SetMenu_Dot( x, y + 6, 0x101010, MIX );
        SetMenu_Dot( x, y + 7, 0x808080, MIX );
    }
}

static void DrawRow( int i, int y )
{
    static const char *const    names[] = { [ROW_DEFAULTS] = "All defaults", [ROW_QUIT] = "Quit game", [ROW_BACK] = "Back",
                                              [ROW_STATES] = "Save states", [ROW_ACHIEVEMENTS] = "Achievements", [ROW_ACCOUNT] = "RetroAchievements",
                                              [ROW_MODS] = "Mods", [ROW_FILES] = "Files and saves", [ROW_SECOND] = "Second screen" };
    const setting_t             *s = OptionOn( i );
    char                        number[] = "10";

    if ( IsHeading( i ) ) {
        SetMenu_DrawHeading( rows[i].kind == ROW_HEADING ? pages[rows[i].of].title : Settings_Get( rows[i].of )->heading, y );
        return;
    }
    if ( !s ) {
        SetMenu_DrawText( LIST_X + 14, y, WHITE, rows[i].kind == ROW_ORIGINAL ? pages[rows[i].of].original : names[rows[i].kind] );
        if ( i == row && sure ) {
            SetMenu_DrawText( LIST_X + VALUE_X, y, WHITE, "Press again" );
        }
        return;
    }
    SetMenu_DrawText( LIST_X + 14, y, WHITE, s->label );
    if ( i == row ) {
        int end = s->choices ? strlen( s->choices[*s->value].text ) : s->most + 3;

        SetMenu_DrawText( LIST_X + VALUE_X - 10, y, WHITE, "<" );
        SetMenu_DrawText( LIST_X + VALUE_X + end * MENU_LETTER_STEP + 3, y, WHITE, ">" );
    }
    if ( s->choices ) {
        SetMenu_DrawText( LIST_X + VALUE_X, y, WHITE, s->choices[*s->value].text );
    } else {
        int bar;

        for ( bar = 0; bar < s->most; bar++ ) {
            int x, h;

            for ( x = 0; x < 5; x++ ) {
                for ( h = 0; h < 9; h++ ) {
                    SetMenu_Dot( LIST_X + VALUE_X + bar * 7 + x, y + 1 + h, bar < *s->value ? 0xF8F8F8 : 0x404040,
                         bar < *s->value ? PUT : DARKEN );
                }
            }
        }
        number[0] = *s->value >= 10 ? '0' + *s->value / 10 : ' ';
        number[1] = '0' + *s->value % 10;
        SetMenu_DrawText( LIST_X + VALUE_X + s->most * 7 + 4, y, WHITE, number );
    }
}

static void Draw( int frame )
{
    static const char *const    defaultsHelp[2] = { "Every option as it was at first. Mods", "and achievements are off then." };
    static const char *const    quitHelp[2] = { "Ends the program. What you have not", "saved is lost." };
    static const char *const    givenHelp[2] = { "The command line sets this. A change", "here lasts until the next start." };
    static const char *const    backHelp[2] = { "On with the game. What you changed", "is kept." };
    static const char *const    statesHelp[2] = { "Load a moment that you have saved, or", "save this one." };
    static const char *const    achievementsHelp[2] = { "What there is to earn, and what you", "have earned." };
    static const char *const    accountHelp[2] = { "Achievements, on the internet: on or", "off, and your name there." };
    static const char *const    modsHelp[2] = { "Changes of the game that others have", "made, from the folder \"mods\"." };
    static const char *const    filesHelp[2] = { "Your saves out of this app or into it,", "the disc image, and the log." };
    static const char *const    secondHelp[2] = { "What is on the lower screen, and which", "menus." };
    const char *const           *help;
    const setting_t             *s = OptionOn( row );
    int                         i, helpY = LIST_Y + visible * ROW_H + 16 + 4;

    memcpy( canvas, behind, CANVAS_W * HEIGHT * scaleY * sizeof( *canvas ) );
    memset( arrows, 0, sizeof( arrows ) );
    cursor.w = 0;
    SetMenu_DrawWindow( LIST_X, 4, LIST_W, 28 );
    SetMenu_DrawText( LIST_X + 14, 12, WHITE, page == PAGE_MODS ? ModMenu_Title() : pages[page].title );
    if ( page == PAGE_STATES ) {
        StateMenu_Draw( frame );
        return;
    }
    if ( page == PAGE_ACHIEVEMENTS || page == PAGE_ACCOUNT ) {
        AchieveMenu_Draw( frame );
        return;
    }
    if ( page == PAGE_MODS ) {
        ModMenu_Draw( frame );
        return;
    }
    if ( s && s->value == &buttonSymbols ) {
        for ( i = 0; i < 5; i++ ) {                         // what they look like: the four faces and START
            DrawOwnSymbol( LIST_X + LIST_W - 130 + i * 18, 12, i == 4 ? SYMBOL_START : SYMBOL_FACES + i );
        }
    } else if ( page == PAGE_ALL ) {                        // from part to part
        SetMenu_DrawSymbol( LIST_X + LIST_W - 84, 12, SYMBOL_L1 );
        SetMenu_DrawSymbol( LIST_X + LIST_W - 46, 12, SYMBOL_R1 );
    }
    SetMenu_DrawWindow( LIST_X, LIST_Y, LIST_W, visible * ROW_H + 16 );
    SetMenu_DrawCursor( LIST_X + 8, LIST_Y + 10 + ( row - top ) * ROW_H, LIST_W - 16, frame );
    for ( i = top; i < rowCount && i < top + visible; i++ ) {
        DrawRow( i, LIST_Y + 11 + ( i - top ) * ROW_H );
    }
    if ( top > 0 ) {
        SetMenu_DrawArrow( LIST_X + LIST_W / 2, LIST_Y + 3, 1 );
    }
    if ( top + visible < rowCount ) {
        SetMenu_DrawArrow( LIST_X + LIST_W / 2, LIST_Y + visible * ROW_H + 9, 0 );
    }
    SetMenu_DrawWindow( LIST_X, helpY, LIST_W, 40 );
    if ( problem ) {
        SetMenu_DrawText( LIST_X + 10, helpY + 8, WHITE, "These settings cannot be saved:" );
        SetMenu_DrawText( LIST_X + 10, helpY + 21, WHITE, problem );
        return;
    }
    switch ( rows[row].kind ) {
    case ROW_ORIGINAL:  help = pages[page].help; break;
    case ROW_STATES:    help = statesHelp; break;
    case ROW_ACHIEVEMENTS: help = achievementsHelp; break;
    case ROW_ACCOUNT:   help = accountHelp; break;
    case ROW_MODS:      help = modsHelp; break;
    case ROW_FILES:     help = filesHelp; break;
    case ROW_SECOND:    help = secondHelp; break;
    case ROW_DEFAULTS:  help = defaultsHelp; break;
    case ROW_QUIT:      help = quitHelp; break;
    case ROW_OPTION:    help = Settings_IsGiven( rows[row].of ) ? givenHelp : s->help; break;
    default:            help = backHelp;
    }
    SetMenu_DrawText( LIST_X + 10, helpY + 8, WHITE, help[0] );
    SetMenu_DrawText( LIST_X + 10, helpY + 21, WHITE, help[1] );
}

// On whichever page is open; 0 closes the menu.
static int PressAny( unsigned pressed )
{
    return page >= PAGE_STATES ? PressOwn( pressed ) : Press( pressed ) || ( !original && GoBack() );
}

/* ===== A finger on the page, on a phone (touch.c) ===== */

// A tap is made of the presses that a controller would give, and so every page has it: they go up or down until the cursor is on the row that was tapped, and
// a tap on the row where it is already picks it. (Not at the first tap: the help belongs to the cursor, and a finger is less sure than a button.) The value of an option goes
// on by one, or back when the "<" is tapped. On the keyboard of typing.c, where the cursor is as small as a key, the first tap counts.

#define KEY_CURSOR      100                     // wider than this it is a row's

static int IsOnRow( int y )
{
    return cursor.w && y >= cursor.y - 1 && y < cursor.y - 1 + ROW_H;
}

// Presses a direction until the cursor is there; 0: it does not get there, and stands where it went last without having gone round.
static int GoWith( unsigned button, unsigned back, int x, int y, int isAcross, int frame )
{
    int i, before;

    for ( i = 0; i < 16; i++ ) {
        if ( isAcross ? x >= cursor.x && x < cursor.x + cursor.w : IsOnRow( y ) ) {
            return 1;
        }
        before = isAcross ? cursor.x : cursor.y;
        if ( isAcross ? button == BUTTON_LEFT ? x > before : x < before : button == BUTTON_UP ? y > before : y < before ) {
            return 0;                           // it has gone past: that row is a heading
        }
        PressAny( button );
        Draw( frame );
        if ( isAcross ? ( button == BUTTON_LEFT ) != ( cursor.x < before ) : ( button == BUTTON_UP ) != ( cursor.y < before ) ) {
            PressAny( back );                   // from the last one to the first, or the other way round
            Draw( frame );
            return 0;
        }
    }
    return 0;
}

// What a tap presses once the cursor is right, or 0.
static unsigned Tap( int x, int y, int frame )
{
    const setting_t *s;
    int             i, up;

    if ( page == PAGE_ALL && y < LIST_Y && x >= LIST_X + LIST_W - 90 && x < LIST_X + LIST_W ) {
        return x < LIST_X + LIST_W - 49 ? BUTTON_L1 : BUTTON_R1;        // their pictures in the title
    }
    for ( up = 0; up < 2; up++ ) {
        if ( arrows[up].y && abs( x - arrows[up].x ) < 50 && y >= arrows[up].y - ( up ? 8 : 2 ) && y < arrows[up].y + ( up ? 6 : 14 ) ) {
            for ( i = 0; i < VISIBLE - 1; i++ ) {
                PressAny( up ? BUTTON_UP : BUTTON_DOWN );
                Draw( frame );
                if ( !arrows[up].y ) {
                    break;                      // the end of the list is there
                }
            }
            return 0;
        }
    }
    if ( !cursor.w || ( cursor.w >= KEY_CURSOR && ( x < cursor.x || x >= cursor.x + cursor.w ) ) ) {
        return 0;
    }
    if ( cursor.w < KEY_CURSOR ) {
        return GoWith( y < cursor.y ? BUTTON_UP : BUTTON_DOWN, y < cursor.y ? BUTTON_DOWN : BUTTON_UP, x, y, 0, frame )
            && GoWith( x < cursor.x ? BUTTON_LEFT : BUTTON_RIGHT, x < cursor.x ? BUTTON_RIGHT : BUTTON_LEFT, x, y, 1, frame ) ? BUTTON_CROSS : 0;
    }
    if ( !IsOnRow( y ) ) {
        GoWith( y < cursor.y ? BUTTON_UP : BUTTON_DOWN, y < cursor.y ? BUTTON_DOWN : BUTTON_UP, x, y, 0, frame );
        return 0;
    }
    s = page < PAGE_STATES ? OptionOn( row ) : NULL;
    if ( s && x >= LIST_X + VALUE_X - 24 ) {
        return x < LIST_X + VALUE_X + ( s->choices ? -1 : s->most * 7 / 2 ) ? BUTTON_LEFT : BUTTON_RIGHT;
    }
    return BUTTON_CROSS;
}

static void Run( void )
{
    int         tapX, tapY;
    unsigned    held, last = 0, pressed;
    int         frame, heldFor = 0, open = 1;

    wanted = sure = 0;
    problem = NULL;
    isWithin = 0;
    OpenPage();
    Touch_TakeTap( &tapX, &tapY );                      // one on the large map was not for here
    for ( frame = 0; open; frame++ ) {
        Draw( frame );
        Screen_ShowInstead( canvas, CANVAS_W / detail, HEIGHT * scaleY / detail, 2 * beside, detail );
        Port_FrameDrawn();
        Clock_WaitVBlank();
        Sound_VBlank();
        Achievements_Idle();
        Leave_Frame();
        Lower_Frame();                                  // a second screen has buttons for a finger meanwhile

        held = Actions_Roles( Input_Buttons( 0 ) );     // from here on cross is the player's "Accept"
        pressed = held & ~last;
        heldFor = held == last ? heldFor + 1 : 0;
        if ( heldFor >= REPEAT_AFTER && ( heldFor - REPEAT_AFTER ) % REPEAT_EVERY == 0 ) {
            pressed |= held & ( BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT );
        }
        last = held;
        if ( Touch_TakeTap( &tapX, &tapY ) && !pressed && !problem ) {
            pressed = Tap( tapX, tapY, frame );
        } else if ( problem && tapX ) {
            pressed = BUTTON_CROSS;
        }
        if ( problem && ( pressed || wanted ) ) {
            open = 0;                                   // it has been read
        } else if ( !PressAny( pressed ) || wanted ) {
            problem = Settings_Save();
            open = problem != NULL;
        }
        wanted = 0;
    }
    AchieveMenu_Close();
    ModMenu_Close();
    *underCursor = 0;
}

/* ===== The way in and out ===== */

#define ASKED_LONG_AGO  30                      // vertical blanks: the game did not wait for the screen meanwhile

void SetMenu_AskPage( int which )
{
    wanted = 1;
    wantedAt = Clock_VBlanks();
    wantedPage = which;
    withoutStates = 0;
    original = 0;
}

void SetMenu_Ask( void )
{
    SetMenu_AskPage( PAGE_ALL );
}

void SetMenu_AskWithoutStates( void )
{
    SetMenu_Ask();
    withoutStates = 1;
}

int SetMenu_TakeOriginal( void )
{
    int which = original;

    original = 0;
    return which;
}

int SetMenu_IsAsked( void )
{
    return wanted || original;
}

void SetMenu_AskNow( void )
{
    SetMenu_Ask();
    atOnce = 1;
}

void SetMenu_Look( int safe )
{
    if ( !wanted ) {
        return;
    }
    if ( safe && ( rushing || ( !atOnce && !Pause_IsReady() ) ) ) {
        wantedAt = Clock_VBlanks();
        return;
    }
    wanted = atOnce = 0;
    if ( !safe || Card_IsBusy() || Screen_ShowsFilm() || Clock_VBlanks() - wantedAt > ASKED_LONG_AGO || !LoadArt()
         || !TakePicture() ) {
        Log_Print( LOG_SYS, "settings: not now" );
        return;
    }
    Log_Print( LOG_SYS, "settings: the menu opens%s%s", wantedPage ? ", page " : "", wantedPage ? pages[wantedPage].title : "" );
    ChooseFrame();
    page = wantedPage;
    Pause_Hold( 1 );
    Run();
    Input_IgnoreHeld();                                 // what closed the menu is not for the game
    Screen_ShowInstead( NULL, 0, 0, 0, 1 );
    Pause_Hold( 0 );
    Log_Print( LOG_SYS, "settings: the game goes on" );
}
