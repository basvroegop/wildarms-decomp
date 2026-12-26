// mainmenu.c -- the main menu's column of icons with two of the port's in it: "Achievements" and "Save states"
//
// They stand between "Auto Battle" and "Options". The game's menu (src/main/menu_main.c) goes on knowing its own six: as long as the cursor
// is on one of those it does all by itself, and what it keeps is as it was. While the cursor is on one of ours the game's own stands on
// "Options", and what the game does with an icon is done here in the same way: its light, its size, the sounds, the line of help. (The linker
// leads the calls here: WRAPPED in port/Makefile.) So a state with this menu open is good for a port that does not have these icons, and
// one from such a port for this.
//
// Eight icons just fit above the line of help. "Options" moves down for them; that is done while it is drawn, and the game's record keeps its place.
//
// When the main menu is on the second screen alone (lowermain.c), the icons stand there three below each other, and then the next three: so left and right
// go three on. There is a ninth then, "Settings", for the port's settings as a whole; above they are found in "Options".
//
// The pictures are the game's: the pocket watch of the tools as it is, and the goblet of the small ones for lists on the ground of a tool's icon.
#include "common.h"
#include "main/main.h"
#include "lower.h"
#include "option.h"
#include "state.h"

#define STEP            20                      // from one icon to the next, as in the original
#define ICONS           8
#define OWN             2
#define SETTINGS        ICONS                   // the place of the one that is only below
#define IN_COLUMN       3                       // below
#define FIRST_OWN       5                       // the place of our first one
#define ICON_OPTIONS    5                       // the game's number of its last one, which is the last here too

#define PAD_UP          0x4000                  // what the pad's buttons are for a menu
#define PAD_DOWN        0x8000
#define PAD_LEFT        0x10000
#define PAD_RIGHT       0x20000
#define PAD_HELP        0x10
#define PAD_SHOW_HELP   0x40000
#define PAD_CANCEL      0x80000
#define PAD_PICK        0x200000

typedef struct {
    u8      x, y, w, h;                         // where in the icon
    u8      u, v;
    u16     tpage, clut;
} part_t;

#define PARTS           5

#define TOOLS           0x1E                    // GetTPage( 0, 0, 896, 256 )
#define LISTS           0x1D                    // GetTPage( 0, 0, 832, 256 )
#define TOOL_CLUT( n )  ( ( 256 + ( n ) ) << 6 | 1008 >> 4 )
#define LIST_CLUT( n )  ( 499 << 6 | ( n ) )

static const struct {
    s32     page;
    char    *help;                              // 30 letters at most, and the colours: \021 and a number
    part_t  parts[PARTS];                       // from the back to the front
} own[OWN] = {
    { PAGE_ACHIEVEMENTS, "\0213Achievements:\0211 See your list", {
        { 0, 0, 16, 16, 128, 104, TOOLS, TOOL_CLUT( 8 ) },          // the Tear Drop's icon
        { 4, 2, 3, 11, 139, 106, TOOLS, TOOL_CLUT( 8 ) },           // what is ground in it, over the drop
        { 7, 2, 3, 11, 129, 106, TOOLS, TOOL_CLUT( 8 ) },
        { 10, 2, 1, 11, 139, 106, TOOLS, TOOL_CLUT( 8 ) },
        { 2, 2, 12, 12, 13 * 12, 4 * 12, LISTS, LIST_CLUT( 1 ) },
    } },
    { PAGE_STATES, "\0213Save states:\0211 Load or save one", { { 0, 0, 16, 16, 144, 104, TOOLS, TOOL_CLUT( 9 ) } } },
};

// These are in the console's memory, where its BIOS had its own and nothing is now: a state has them as the game has its own (option.c has
// its lines of help before them).
typedef struct {
    DR_MODE     shadowMode;
    POLY_F4     shadow;
    POLY_FT4    parts[PARTS];
} iconPrims_t;

#define HELP_AT         ( (char *)0x8000F280 )
#define HELP_SIZE       40
#define PRIMS           ( (iconPrims_t (*)[OWN])0x8000F400 )        // [buffer][icon]

static s32  cursorOn = 0;                       // which of ours the cursor is on, from 1; it stays when the menu closes, for "Cursor: Memory"
static s32  isOnSettings;                       // the same for the ninth, and cursorOn is 0
static s32  bright[OWN] = { 0x80, 0x80 };
static s32  size[OWN] = { 16, 16 };

extern s32  __real_Menu_RunMainMenu( s32 pad );
extern void __real_Menu_StepSprites( void );
extern void __real_Menu_DrawSprites( u_long *ot, s32 buf );

int MainMenu_HasDrawn( const unsigned long *word )
{
    return (u32)word - (u32)PRIMS < 2 * sizeof( PRIMS[0] );
}

static s32 IsShown( void )
{
    return mainMenuSprites[0].flags & SPRF_SHOWN;
}

/* ===== The cursor ===== */

static s32 IsBelow( void )
{
    return LowerMenu_Now() == MENU_OF_FIELD;
}

static s32 Place( void )
{
    return isOnSettings && IsBelow() ? SETTINGS : cursorOn != 0 ? FIRST_OWN + cursorOn - 1 : mainMenuRing.icon == ICON_OPTIONS ? ICONS - 1 : mainMenuRing.icon;
}

static void SetPlace( s32 place )
{
    isOnSettings = place == SETTINGS;
    cursorOn = place >= FIRST_OWN && place < FIRST_OWN + OWN ? place - FIRST_OWN + 1 : 0;
    mainMenuRing.icon = place < FIRST_OWN ? place : ICON_OPTIONS;
    mainMenuRing.blink = 0;
    Snd_Play( 0 );
}

int MainMenu_Place( void )
{
    return Place();
}

void MainMenu_PutOn( int place )
{
    if ( place != Place() && place >= 0 && place <= ( IsBelow() ? SETTINGS : ICONS - 1 ) ) {
        SetPlace( place );
    }
}

static char *Help( void )
{
    if ( cursorOn == 0 ) {
        return menuCaptions[mainMenuSprites[mainMenuRing.icon].help];
    }
    strcpy( HELP_AT + ( cursorOn - 1 ) * HELP_SIZE, own[cursorOn - 1].help );
    return HELP_AT + ( cursorOn - 1 ) * HELP_SIZE;
}

// The icon under the cursor lights up and grows, every 32 pictures.
static void Blink( void )
{
    menuSprite_t *sprite = &mainMenuSprites[mainMenuRing.icon];

    mainMenuRing.blink = ( mainMenuRing.blink + 1 ) & 0x1F;
    if ( cursorOn == 0 ) {
        sprite->flags |= SPRF_GROW_H | SPRF_GROW_W | SPRF_FADE | SPRF_RAISE;
    }
    if ( mainMenuRing.blink >= 0x10 ) {
        return;
    }
    if ( cursorOn != 0 ) {
        bright[cursorOn - 1] = 0xFF;
        size[cursorOn - 1] = frameStep + 18;
    } else {
        Menu_SetSpriteBright( sprite, 0xFF, 0 );
        Menu_SetSpriteSize( sprite, frameStep + 18, frameStep + 18 );
    }
}

// The menu's turn when the cursor is on one of ours, or gets there or leaves it: the order is Menu_RunMainMenu's.
static s32 Step( s32 pad )
{
    s32 before = Place(), last = IsBelow() ? SETTINGS : ICONS - 1;

    menuRing = &mainMenuRing;
    menuState = &mainMenuState;
    Blink();
    menuState->icon = mainMenuRing.icon;
    if ( ( pad & PAD_UP ) && Place() > 0 ) {
        SetPlace( Place() - 1 );
    }
    if ( ( pad & PAD_DOWN ) && Place() < last ) {
        SetPlace( Place() + 1 );
    }
    if ( ( pad & PAD_LEFT ) && IsBelow() && Place() >= IN_COLUMN ) {
        SetPlace( Place() - IN_COLUMN );
    }
    if ( ( pad & PAD_RIGHT ) && IsBelow() && Place() + IN_COLUMN <= last ) {
        SetPlace( Place() + IN_COLUMN );
    }
    if ( ( pad & PAD_PICK ) && ( cursorOn != 0 || Place() == SETTINGS ) ) {
        Menu_CloseHelp();
        Snd_Play( 1 );
        SetMenu_AskPage( cursorOn != 0 ? own[cursorOn - 1].page : PAGE_ALL );
    } else if ( pad & ( PAD_PICK | PAD_CANCEL ) ) {         // to one of the game's windows, or out of the menu
        mainMenuRing.blink--;
        return __real_Menu_RunMainMenu( pad & ~( PAD_UP | PAD_DOWN ) );
    } else {
        if ( pad & PAD_SHOW_HELP ) {
            menuHelp->shown = 0;
        }
        if ( menuHelp->shown >= 0 ) {
            if ( pad & PAD_HELP ) {
                Menu_OpenHelp( Help(), Place() != before || menuHelp->shown == 0, 24, 190, 272, 32, PANELF_INSTANT );
            } else {
                Menu_CloseHelp();
            }
        }
    }
    runFlags |= RUNF_KEY_REPEAT;
    return pad;
}

static s32 Run( s32 pad )
{
    s32 state = mainMenuRing.state, i;

    if ( state == 1 && !( runFlags & RUNF_SCREEN )
         && ( IsBelow() || cursorOn != 0 || ( mainMenuRing.icon == FIRST_OWN - 1 && ( pad & ( PAD_UP | PAD_DOWN ) ) == PAD_DOWN )
              || ( mainMenuRing.icon == ICON_OPTIONS && ( pad & PAD_UP ) ) ) ) {
        return Step( pad );
    }
    pad = __real_Menu_RunMainMenu( pad );
    if ( state == 0 && mainMenuRing.state == 1 ) {          // the menu has opened
        if ( mainMenuRing.icon != ICON_OPTIONS ) {          // the cursor's place is not remembered, or was another
            cursorOn = 0;
        }
        isOnSettings &= cursorOn == 0 && mainMenuRing.icon == ICON_OPTIONS;
        for ( i = 0; i < OWN; i++ ) {
            bright[i] = 0xFF;
        }
    }
    return pad;
}

s32 __wrap_Menu_RunMainMenu( s32 pad )
{
    return LowerMenu_End( Run( LowerMenu_Begin( MENU_OF_FIELD, pad ) ) );
}

/* ===== The icons ===== */

// As the second screen draws one of the port's own, and what is said of it.
const char *MainMenu_ReadOwn( int place, lowerIcon_t *to )
{
    const part_t    *part;
    s32             n = place - FIRST_OWN, i;

    if ( n < 0 || n >= OWN ) {
        return NULL;
    }
    to->side = 16;
    for ( i = 0, part = own[n].parts; i < PARTS && part->w != 0; i++, part++ ) {
        lowerSprite_t sprite = { ( part->tpage & 0xF ) * 64, part->u, part->v, part->w, part->h, ( part->clut & 0x3F ) * 16, part->clut >> 6 };

        to->pieces[i].sprite = sprite;
        to->pieces[i].x = part->x;
        to->pieces[i].y = part->y;
    }
    return own[n].help;
}

static s32 Toward( s32 value, s32 aim, s32 by )
{
    return value > aim ? ( value - by < aim ? aim : value - by ) : value + by > aim ? aim : value + by;
}

void __wrap_Menu_StepSprites( void )
{
    s32 i;

    if ( !( runFlags & RUNF_SCREEN ) ) {
        for ( i = 0; i < OWN; i++ ) {
            bright[i] = Toward( bright[i], mainMenuSprites[0].bright[1], frameStep * 8 );   // darker while a window is open, as the others
            size[i] = Toward( size[i], 16, frameStep );
        }
    }
    __real_Menu_StepSprites();
}

static void DrawIcon( u_long *ot, iconPrims_t *prims, const part_t *parts, s32 x, s32 y, s32 size, s32 bright )
{
    s32         i, x0, y0, x1, y1, less;
    POLY_FT4    *poly;

    x += gameSettings.screenX - ( size - 16 ) / 2;
    y += gameSettings.screenY - ( size - 16 ) / 2;
    for ( i = PARTS - 1; i >= 0; i-- ) {                    // what is put into the list last is drawn first
        if ( parts[i].w == 0 ) {
            continue;
        }
        x0 = x + parts[i].x * size / 16;
        y0 = y + parts[i].y * size / 16;
        x1 = x + ( parts[i].x + parts[i].w ) * size / 16;
        y1 = y + ( parts[i].y + parts[i].h ) * size / 16;
        less = size > 17 && parts[i].w == 16;               // as the game does it: a larger one takes one dot less of its picture
        poly = &prims->parts[i];
        SetPolyFT4( poly );
        setRGB0( poly, bright, bright, bright );
        setXY4( poly, x0, y0, x1, y0, x0, y1, x1, y1 );
        setUVWH( poly, parts[i].u, parts[i].v, parts[i].w - less, parts[i].h - less );
        poly->tpage = parts[i].tpage;
        poly->clut = parts[i].clut;
        AddPrim( ot, poly );
    }
    SetPolyF4( &prims->shadow );
    SetSemiTrans( &prims->shadow, 1 );
    setRGB0( &prims->shadow, 0x20, 0x20, 0x20 );
    setXYWH( &prims->shadow, x + 3, y + 2, size, size );
    AddPrim( &ot[1], &prims->shadow );
    SetDrawMode( &prims->shadowMode, 1, 0, GetTPage( 0, 0, 0, 0 ), NULL );
    AddPrim( &ot[1], &prims->shadowMode );
}

void __wrap_Menu_DrawSprites( u_long *ot, s32 buf )
{
    menuSprite_t    *options = &mainMenuSprites[ICON_OPTIONS];
    s16             y = options->y;
    s32             i;

    if ( !IsShown() || ( runFlags & RUNF_NO_WINDOWS ) ) {
        __real_Menu_DrawSprites( ot, buf );
        return;
    }
    // Before the game's: in the list they then come after what sets the texture window for all of them.
    for ( i = 0; i < OWN; i++ ) {
        DrawIcon( ot, &PRIMS[buf][i], own[i].parts, options->x, y + i * STEP, size[i], bright[i] );
    }
    options->y = y + OWN * STEP;
    __real_Menu_DrawSprites( ot, buf );
    options->y = y;
}

/* ===== Save states (state.h) ===== */

STATE_PART( 1, cursorOn, bright, size );
STATE_OUT( "only where a finger or the cursor was last", isOnSettings );
