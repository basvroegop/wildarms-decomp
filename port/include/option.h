// option.h -- the pages of the port's settings menu, by the entries of the game's Options window they belong to: for that window
// (port/game/option.c), the main menu (port/game/mainmenu.c), the menu (port/sys/setmenu.c) and the table of options (port/sys/settings.c)
#ifndef PORT_OPTION_H
#define PORT_OPTION_H

// In the order of the whole menu.
enum {
    PAGE_ALL,                           // the whole menu; an option with this one has no line in it
    PAGE_SCREEN,
    PAGE_SECOND,                        // the second screen: only where there is one (port/sys/lower.c)
    PAGE_SOUND,
    PAGE_CONTROLLER,
    PAGE_MAP,
    PAGE_SETTINGS,
    PAGE_STATES,                        // the save states: no options, but a list of its own (port/sys/statemenu.c)
    PAGE_ACHIEVEMENTS,                  // the same: the list of them (achievemenu.c)
    PAGE_ACCOUNT,                       // RetroAchievements on and off, and who is logged in there (achievemenu.c)
    PAGE_MODS,                          // the same (modmenu.c)
    PAGES
};

void SetMenu_AskPage( int page );       // opens it at the next moment the game waits for the screen
int  SetMenu_TakeOriginal( void );      // the page on which the line for the game's own one was chosen, once; else 0

int  MainMenu_HasDrawn( const unsigned long *word );    // is this of an icon of the port's in the main menu (port/game/mainmenu.c)
void MainMenu_PutOn( int place );                       // the cursor of the main menu
int  MainMenu_Place( void );                            // where it is

#endif
