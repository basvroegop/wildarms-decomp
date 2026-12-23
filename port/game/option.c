// option.c -- the way from the game's own Options window to the port's settings menu: an entry behind the original ones
//
// The list of entries is in the console's memory with one place more than it shows: "Map", which only the developers'
// version has. The port's entry goes there each time the window opens (src/main/menu_status.c).
#include "common.h"
#include "main/main.h"
#include "option.h"

#define WINDOW_Y        24              // 16 higher than it was, or the line of help would cover the entry

static struct {
    u8      col, row, palette;          // the icon, a cog wheel
    char    text[12];
} portEntry = { 3, 13, 1, "Settings" };

// Returns the number of entries.
s32 Option_AddEntry( menuWindow_t *win, s32 entries )
{
    if ( entries != OPTION_MAP ) {
        return entries;                 // the developers' version has its own there
    }
    optionEntries[OPTION_MAP] = (menuEntry_t *)&portEntry;
    optionHelp[OPTION_MAP] = "Full screen, volume and more.";
    win->panel.rect.y = WINDOW_Y;
    return entries + 1;
}

// Whether the entry that was picked is the port's; then its menu opens over this window.
s32 Option_Pick( s32 entry )
{
    if ( entry != OPTION_MAP || optionEntries[entry] != (menuEntry_t *)&portEntry ) {
        return 0;
    }
    SetMenu_Ask();
    return 1;
}
