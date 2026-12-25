// option.c -- the game's Options window with the port's settings in it
//
// The window's handlers are src/main/menu_status.c's, and do what they do there. Three of them are written again here (the linker leads the
// calls here: WRAPPED in port/Makefile), for four entries more: "Map", "Achievements", "Save states" and "Settings". So the lines are closer
// together. The developers' version of the window, with its list of all maps, is left as it is.
//
// An entry the port has options for opens a page of the port's settings menu over this window. Where the original has a page or a screen
// of its own as well, that is a line of the port's page.
//
// Everything outside knows the entries by the original's numbers, so while the window is at work its cursor is a line, and what it hands on is an entry.
#include "common.h"
#include "main/main.h"
#include "option.h"
#include "state.h"

#define LINE_H          13                      // 16 in the original
#define WINDOW_Y        9                       // 40: the last line stays clear of the line of help
#define WINDOW_W        118                     // 112, and the cursor 96: for "Achievements"
#define LINES           13

typedef struct {
    u8      col, row, palette;                  // the icon
    char    text[13];
} entry_t;

enum { ENTRY_MAP = OPTION_TELEPORT + 1, ENTRY_ACHIEVEMENTS, ENTRY_STATES, ENTRY_SETTINGS };       // behind the original's

static const struct {
    s32             entry;
    s32             page;                       // of the port's menu, or 0
    const entry_t   *own;                       // not in the original's lists
    char            *help;                      // another line of help: 30 letters at most
} lines[LINES] = {
    { OPTION_CONTROLLER, PAGE_CONTROLLER, NULL, "Buttons and fast forward." },
    { OPTION_MVS },
    { OPTION_SOUND, PAGE_SOUND, NULL, "Volume, stereo or mono." },
    { OPTION_SAVER },
    { OPTION_CURSOR },
    { OPTION_SCREEN, PAGE_SCREEN, NULL, "Shape, resolution, position." },
    { ENTRY_MAP, PAGE_MAP, &(const entry_t) { 0, 1, 4, "Map" }, "Maps of rooms and the world." },
    { OPTION_ICON },
    { OPTION_WINDOW },
    { OPTION_LOAD },
    { ENTRY_ACHIEVEMENTS, PAGE_ACHIEVEMENTS, &(const entry_t) { 13, 4, 1, "Achievements" }, "RetroAchievements: your list." },
    { ENTRY_STATES, PAGE_STATES, &(const entry_t) { 11, 12, 4, "Save states" }, "Load a state, or save one." },
    { ENTRY_SETTINGS, PAGE_SETTINGS, &(const entry_t) { 3, 13, 1, "Settings" }, "Fast forward, battles, mods." },
};

static s32  handedOn = 0;                       // the cursor's line + 1 while the cursor is an entry

static void TakeCursorBack( menuWindow_t *win )
{
    if ( handedOn != 0 ) {
        win->cursor[0] = handedOn - 1;
        handedOn = 0;
    }
}

extern void __real_Menu_OptionsWinOpen( menuWindow_t *win );
extern s32  __real_Menu_OptionsWinUpdate( menuWindow_t *win );
extern void __real_Menu_OptionsWinDraw( menuWindow_t *win, u_long *ot );

void __wrap_Menu_OptionsWinOpen( menuWindow_t *win )
{
    __real_Menu_OptionsWinOpen( win );
    handedOn = 0;
    if ( !( sysFlags & SYSF_DEBUG ) ) {
        optionCount = LINES;
        win->panel.rect.y = WINDOW_Y;
        win->panel.rect.w = WINDOW_W;
        win->panel.rect.h = LINES * LINE_H + 16;
    }
}

// The game keeps the address of a line of help, and an address of ours would not survive in a save state (port/sys/state.c). So ours go
// into the console's memory first, to where its BIOS had its own and nothing is now.
#define HELP_AT         ( (char *)0x8000F000 )
#define HELP_SIZE       40

static char *HelpOf( s32 line )
{
    if ( lines[line].help == NULL ) {
        return optionHelp[lines[line].entry];
    }
    strcpy( HELP_AT + line * HELP_SIZE, lines[line].help );
    return HELP_AT + line * HELP_SIZE;
}

// What the original does with an entry.
static s32 OpenEntry( menuWindow_t *win, s32 entry )
{
    menuSound = 1;
    if ( entry == OPTION_LOAD && Game_TestFlag( 0x1FC ) != 0 ) {
        menuSound = 3;
        return 0;
    }
    if ( entry == OPTION_CONTROLLER || entry == OPTION_ICON || entry == OPTION_WINDOW || entry == OPTION_LOAD ) {
        handedOn = win->cursor[0] + 1;
        win->cursor[0] = entry;
        return entry == OPTION_LOAD ? WINR_ACTION | WINR_EXIT | 0x400000 : WINR_ACTION;
    }
    return ( entry << WINF_PAGE_SHIFT ) | WINR_OPEN | MAINWIN_OPTION_PAGE;
}

s32 __wrap_Menu_OptionsWinUpdate( menuWindow_t *win )
{
    s32     shown, changed, prev, result, page;

    if ( sysFlags & SYSF_DEBUG ) {
        return __real_Menu_OptionsWinUpdate( win );
    }
    TakeCursorBack( win );
    page = SetMenu_TakeOriginal();
    if ( page != 0 ) {
        Menu_CloseHelp();
        return OpenEntry( win, lines[win->cursor[0]].entry );
    }
    shown = -1;
    changed = 0;
    result = 0;
    prev = win->cursor[0];
    switch ( Menu_MoveCursor( win, LINES, LINES, 1, 0 ) ) {
    case CURSOR_HELP:
        shown = win->cursor[0];
        changed = prev != shown || Menu_IsHelpClosed() != 0;
        break;
    case CURSOR_PICK:
        if ( lines[win->cursor[0]].page != 0 ) {
            menuSound = 1;
            SetMenu_AskPage( lines[win->cursor[0]].page );
        } else {
            result = OpenEntry( win, lines[win->cursor[0]].entry );
        }
        break;
    case CURSOR_CANCEL:
        result = WINR_CLOSE;
        break;
    }
    if ( shown >= 0 && !( win->flags & WINF_HOVER ) ) {
        Menu_OpenHelp( HelpOf( shown ), changed, 24, 190, 272, 32, PANELF_INSTANT );
    } else {
        Menu_CloseHelp();
    }
    return result;
}

void __wrap_Menu_OptionsWinDraw( menuWindow_t *win, u_long *ot )
{
    menuPanel_t     *panel;
    const entry_t   *entry;
    s32             i, shade, noLoad;

    if ( sysFlags & SYSF_DEBUG ) {
        __real_Menu_OptionsWinDraw( win, ot );
        return;
    }
    TakeCursorBack( win );
    panel = &win->panel;
    if ( panel->state != PANEL_OPEN ) {
        return;
    }
    Menu_SetDrawTarget( ot, panel );
    shade = panel->bright;
    noLoad = Game_TestFlag( 0x1FC ) != 0;
    for ( i = 0; i < LINES; i++ ) {
        entry = lines[i].own != NULL ? lines[i].own : (entry_t *)optionEntries[lines[i].entry];
        panel->bright = lines[i].entry == OPTION_LOAD && noLoad ? shade / 2 : shade;
        Menu_DrawSprt( 10, i * LINE_H + 10, 12, 12, entry->col * 12, entry->row * 12, entry->palette * 16, 0x1F3 );
    }
    Menu_SetTPage( 0x340, 0x100 );
    panel->bright = shade;
    textSpacing.advance = -7;
    for ( i = 0; i < LINES; i++ ) {
        entry = lines[i].own != NULL ? lines[i].own : (entry_t *)optionEntries[lines[i].entry];
        Menu_Printf( 22, i * LINE_H + 11, lines[i].entry == OPTION_LOAD && noLoad ? 6 : textColour, 0, entry->text );
    }
    Menu_SetTPage( 0x3C0, 0x100 );
    Menu_DrawCursor( 8, win->cursor[0] * LINE_H + 10, WINDOW_W - 16, 13, win->flags & WINF_FOCUS ? 2 : 1 );
}

/* ===== Save states (state.h) ===== */

STATE_PART( 1, handedOn );
