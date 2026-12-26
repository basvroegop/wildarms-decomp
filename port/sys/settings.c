// settings.c -- what a player can set: the table of options, the file they are kept in, and their place on the command line
//
// THE TABLE BELOW IS ALL THERE IS TO AN OPTION. A new one is a variable with its default, wherever the option does its work,
// and an entry here. The screen (setmenu.c), the file, the command line and "All defaults" follow the table.
//
// The command line wins over the file, and the file over the defaults, which are what the variables hold when the program
// starts. The file is settings.txt beside the memory cards, a line for each option that differs or has been changed:
//
//     volume = 7               # 0 to 10
//
// Only the lines of options that have changed are written again; everything else in it, also what this version does not
// know, stays as it is. A run without a window (a test) has no file unless --settings=FILE names one.
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>
#include "port.h"
#include "touch.h"
#include "../include/controller.h"
#include "../include/option.h"

/* ===== The options ===== */

int                     quickWipe, itemFix, sixty, idleInMenus;

// Each list of choices is in the order of the variable's values: 0, 1, ...
static const choice_t screens[] = {
    { "window", "Window", "--no-fullscreen" }, { "full", "Full screen", "--fullscreen" }, {}
};
static const choice_t sizes[] = {
    { "fill", "Fill the screen", "--scale=fit" }, { "whole", "Integer scale", "--scale=whole" }, {}
};
static const choice_t seconds[] = {
    { "off", "Off", "--no-second-screen" }, { "on", "On", "--second-screen" }, {}
};
static const choice_t battleMenus[] = {
    { "ingame", "In-game", "--battle-menus=ingame" }, { "second", "Second screen", "--battle-menus=second" }, {}
};
static const choice_t mainMenus[] = {
    { "ingame", "In-game", "--main-menu=ingame" }, { "second", "Second screen", "--main-menu=second" }, {}
};
static const choice_t secondRows[] = {
    { "off", "Off", "--no-second-buttons" }, { "on", "On", "--second-buttons" }, {}
};
static const choice_t aspects[] = {
    { "4:3", "4:3", "--aspect=4:3" }, { "16:10", "16:10", "--aspect=16:10" }, { "16:9", "16:9", "--aspect=16:9" },
    { "screen", "Screen Size", "--aspect=screen" }, {}
};
static const choice_t resolutions[] = {
    { "1", "Original", "--resolution=1" }, { "2", "2 x", "--resolution=2" }, { "3", "3 x", "--resolution=3" },
    { "4", "4 x", "--resolution=4" }, {}
};
static const choice_t zooms[] = {
    { "1/2", "1/2 x", "--field-zoom=1/2" }, { "2/3", "2/3 x", "--field-zoom=2/3" }, { "original", "Original", "--field-zoom=original" },
    { "4/3", "4/3 x", "--field-zoom=4/3" }, { "3/2", "3/2 x", "--field-zoom=3/2" }, { "2", "2 x", "--field-zoom=2" }, {}
};
static const choice_t worldZooms[] = {
    { "1/2", "1/2 x", "--world-zoom=1/2" }, { "2/3", "2/3 x", "--world-zoom=2/3" }, { "original", "Original", "--world-zoom=original" },
    { "4/3", "4/3 x", "--world-zoom=4/3" }, { "3/2", "3/2 x", "--world-zoom=3/2" }, { "2", "2 x", "--world-zoom=2" }, {}
};
static const choice_t strips[] = {
    { "original", "Original", "--no-fill-strips" }, { "filled", "Filled", "--fill-strips" }, {}
};
static const choice_t corners[] = {
    { "on", "On", "--smooth" }, { "off", "Off", "--no-smooth" }, {}
};
static const choice_t ditherings[] = {
    { "on", "On", "--dither" }, { "off", "Off", "--no-dither" }, {}
};
static const choice_t rates[] = {
    { "off", "Off", "--no-sixty" }, { "on", "On", "--sixty" }, {}
};
static const choice_t symbols[] = {
    { "playstation", "PlayStation", "--buttons=playstation" }, { "ps5", "PlayStation 5", "--buttons=ps5" },
    { "xbox", "Xbox", "--buttons=xbox" }, { "deck", "Steam Deck", "--buttons=deck" },
    { "nintendo", "Nintendo", "--buttons=nintendo" }, { "keyboard", "Keyboard", "--buttons=keyboard" },
    { "auto", "Automatic", "--buttons=auto" }, {}
};
static const choice_t touches[] = {
    { "alone", "No controller", "--touch=alone" }, { "always", "Always", "--touch=always" }, { "never", "Never", "--touch=never" }, {}
};
static const choice_t touchSizes[] = {
    { "small", "Small", "--touch-size=small" }, { "normal", "Normal", "--touch-size=normal" }, { "large", "Large", "--touch-size=large" }, {}
};
static const choice_t touchGlasses[] = {
    { "low", "Low", "--touch-transparency=low" }, { "normal", "Normal", "--touch-transparency=normal" }, { "high", "High", "--touch-transparency=high" }, {}
};
static const choice_t wipes[] = {
    { "original", "Original", "--no-quick-battle" }, { "quick", "Fast", "--quick-battle" }, {}
};
static const choice_t hpBars[] = {
    { "off", "Off", "--enemy-hp=off" }, { "analyzed", "After Analyze", "--enemy-hp=analyzed" }, { "always", "Always", "--enemy-hp=always" }, {}
};
static const choice_t partyHpBars[] = {
    { "off", "Off", "--no-party-hp" }, { "on", "On", "--party-hp" }, {}
};
static const choice_t weaknesses[] = {
    { "off", "Off", "--enemy-weakness=off" }, { "analyzed", "After Analyze", "--enemy-weakness=analyzed" },
    { "always", "Always", "--enemy-weakness=always" }, {}
};
static const choice_t idles[] = {
    { "off", "Off", "--no-idle-in-menus" }, { "on", "On", "--idle-in-menus" }, {}
};
static const choice_t itemFixes[] = {
    { "off", "Off", "--no-item-fix" }, { "on", "On", "--item-fix" }, {}
};
static const choice_t battleSpeeds[] = {
    { "1", "1 x", "--battle-speed=1" }, { "2", "2 x", "--battle-speed=2" }, { "3", "3 x", "--battle-speed=3" },
    { "4", "4 x", "--battle-speed=4" }, {}
};
static const choice_t speeds[] = {
    { "off", "Off", "--fast-forward=off" }, { "2", "2 x", "--fast-forward=2" }, { "3", "3 x", "--fast-forward=3" },
    { "4", "4 x", "--fast-forward=4" }, {}
};
// by their numbers (Input_ButtonOf), with the names that input.c has for them
static const choice_t buttonNames[] = {
    { "none" }, { "l2" }, { "r2" }, { "l1" }, { "r1" }, { "triangle" }, { "circle" }, { "cross" }, { "square" }, { "select" }, { "l3" },
    { "r3" }, { "start" }, { "rstick" }, { "back1" }, { "back2" }, { "back3" }, { "back4" }, { "misc" }, { "touchpad" }, { "tab" },
    { "f" }, { "rctrl" }, { "f5" }, { "f9" }, {}
};
static const choice_t owns[] = {
    { "off", "Off", "--no-own-buttons" }, { "on", "On", "--own-buttons" }, {}
};
static const choice_t smallMaps[] = {
    { "off", "Off", "--small-map=off" }, { "upperright", "Upper right", "--small-map=upperright" },
    { "upperleft", "Upper left", "--small-map=upperleft" }, { "lowerright", "Lower right", "--small-map=lowerright" },
    { "lowerleft", "Lower left", "--small-map=lowerleft" }, {}
};
static const choice_t largeMaps[] = {
    { "off", "Off", "--large-map=off" }, { "on", "On", "--large-map=on", "select", "--large-map=select" }, {}     // it had no other button
};
static const choice_t worldMaps[] = {
    { "off", "Off", "--no-early-world-map" }, { "on", "On", "--early-world-map" }, {}
};
static const choice_t worldParts[] = {
    { "whole", "Whole", "--world-on-map=whole" }, { "explored", "Explored", "--world-on-map=explored" }, {}
};
static const choice_t mapLooks[] = {
    { "tiles", "Game tiles", "--map-look=tiles", "dark", "--map-look=dark" }, { "flat", "Silhouette", "--map-look=flat" }, {}  // "dark": there was a third
};
static const choice_t mapRoomKinds[] = {
    { "seen", "Explored areas", "--map-rooms=seen" }, { "whole", "Entire map", "--map-rooms=whole" }, {}
};
static const choice_t chestMarks[] = {
    { "off", "Off", "--no-map-chests" }, { "on", "Chests", "--map-chests" }, { "hidden", "Chests + Items", "--map-chests=hidden" }, {}
};
static const choice_t chestCounts[] = {
    { "off", "Off", "--no-map-count" }, { "on", "On", "--map-count" }, {}
};
static const choice_t placeCounts[] = {
    { "off", "Off", "--no-map-places" }, { "on", "On", "--map-places" }, {}
};
static const choice_t chestContents[] = {
    { "off", "Off", "--no-map-contents" }, { "on", "On", "--map-contents" }, {}
};
static const choice_t peopleMarks[] = {
    { "off", "Off", "--no-map-people" }, { "on", "On", "--map-people" }, {}
};
static const choice_t shopMarks[] = {
    { "off", "Off", "--no-map-shops" }, { "visited", "Visited", "--map-shops=visited" }, { "all", "All", "--map-shops=all" }, {}
};
static const choice_t trails[] = {
    { "off", "Off", "--no-map-trail" }, { "on", "On", "--map-trail" }, {}
};
static const choice_t mapsInDark[] = {
    { "off", "Off", "--no-map-dark" }, { "on", "On", "--map-dark" }, {}
};
static const choice_t achieves[] = {
    { "off", "Off", "--no-achievements" }, { "on", "On", "--achievements" }, {}
};
static const choice_t starts[] = {
    { "intro", "Original", "--intro" }, { "saves", "Skip intro", "--skip-intro" }, {}
};
static const choice_t keyboards[] = {
    { "alone", "Alone", "--no-keyboard" }, { "beside", "Beside controller", "--keyboard" }, {}
};

static const setting_t settings[] = {
    { .name = "screen", .page = PAGE_SCREEN, .label = "Screen", .value = &windowFull, .choices = screens,
      .help = { "Fullscreen or windowed. F11 does the", "same." } },
    { .name = "size", .page = PAGE_SCREEN, .label = "Picture size", .value = &windowWhole, .choices = sizes,
      .help = { "Fully stretched or integer scale. F10", "toggles as well." } },
    { .name = "aspect", .page = PAGE_SCREEN, .label = "Aspect ratio", .value = &aspect, .choices = aspects,
      .help = { "Wider than 4:3 shows more at the", "sides of maps and battles." } },
    { .name = "strips", .page = PAGE_SCREEN, .label = "Black strips", .value = &stripsFilled, .choices = strips,
      .help = { "Original game cropped the top and", "bottom, this removes those strips." } },
    { .name = "fieldzoom", .page = PAGE_SCREEN, .label = "Location zoom", .value = &fieldZoom, .choices = zooms,
      .help = { "Towns and dungeons from farther off or", "nearer. Small rooms do not go farther." } },
    { .name = "worldzoom", .page = PAGE_SCREEN, .label = "World map zoom", .value = &worldZoom, .choices = worldZooms,
      .help = { "The world from farther off or nearer,", "on foot, in vehicles and in the air." } },
    { .name = "resolution", .page = PAGE_SCREEN, .label = "Resolution", .value = &resolution, .choices = resolutions,
      .help = { "Sharper models and battles. Mostly", "affects battles." } },
    { .name = "smooth", .page = PAGE_SCREEN, .label = "Smooth movement", .value = &coarseCorners, .choices = corners,
      .help = { "Models no longer tremble when they", "move. From resolution 2 x on." } },
    { .name = "dithering", .page = PAGE_SCREEN, .label = "Dithering", .value = &noDither, .choices = ditherings,
      .help = { "The console's fine dot pattern in", "smooth colours, as in battles." } },
    { .name = "sixty", .page = PAGE_SCREEN, .label = "60 fps", .value = &sixty, .choices = rates,
      .help = { "Renders battles at 60 fps, using", "interpolation." } },
    // This page is there only where there is a second screen: on some devices with Android (setmenu.c).
    { .name = "secondscreen", .page = PAGE_SECOND, .label = "Second screen", .value = &secondScreen, .choices = seconds,
      .help = { "The map on the lower screen, and in a", "battle the enemies and the party." } },
    { .name = "battlemenus", .page = PAGE_SECOND, .label = "Battle menus", .value = &secondBattles, .choices = battleMenus,
      .help = { "The menus of a battle: the game's own", "above, or large ones to touch below." } },
    { .name = "mainmenu", .page = PAGE_SECOND, .label = "Main menu", .value = &secondMenus, .choices = mainMenus,
      .help = { "The main menu: the game's own above,", "or a large one to touch below." } },
    { .name = "secondbuttons", .page = PAGE_SECOND, .label = "Extra buttons", .value = &secondButtons, .choices = secondRows,
      .help = { "Speed, save states, quick save and the", "menus as buttons on the lower screen." } },
    { .name = "volume", .page = PAGE_SOUND, .label = "Volume", .value = &soundVolume, .most = VOLUME_FULL, .option = "--volume=",
      .help = { "The loudness of everything together.", "" } },
    { .name = "buttons", .page = PAGE_CONTROLLER, .label = "Button symbols", .value = &buttonSymbols, .choices = symbols,
      .help = { "The buttons the game shows. Automatic", "goes by the controller you use." } },
    { .name = "keyboard", .page = PAGE_CONTROLLER, .label = "Keyboard", .value = &windowKeyboard, .choices = keyboards,
      .help = { "Whether the keyboard still plays", "while a controller is connected." } },
    { .name = "touch", .page = PAGE_CONTROLLER, .label = "Touch buttons", .value = &touchMode, .choices = touches,
      .help = { "Buttons on the screen: when there is", "no controller, always or never." } },
    { .name = "touchsize", .page = PAGE_CONTROLLER, .label = "Touch button size", .value = &touchSize, .choices = touchSizes,
      .help = { "How large the buttons on the screen", "are. They shrink when it is too low." } },
    { .name = "touchtransparency", .page = PAGE_CONTROLLER, .label = "Touch transparency", .value = &touchGlass, .choices = touchGlasses,
      .help = { "How much of the game shows through the", "buttons on the screen." } },
    { .name = "smallmap", .page = PAGE_MAP, .heading = "Location Map", .label = "Minimap", .value = &smallMap, .choices = smallMaps,
      .help = { "Shows a small minimap in the corner of", "the screen." } },
    { .name = "maplook", .page = PAGE_MAP, .label = "Map style", .value = &mapLook, .choices = mapLooks,
      .help = { "Either a silhouette or a miniaturized", "version of the game tiles." } },
    { .name = "maprooms", .page = PAGE_MAP, .label = "Minimap locations", .value = &mapRooms, .choices = mapRoomKinds,
      .help = { "Toggle between seeing entire location", "map or only explored areas." } },
    { .name = "mapchests", .page = PAGE_MAP, .label = "Chests on maps", .value = &mapChests, .choices = chestMarks,
      .help = { "See chest and/or item locations on", "location map." } },
    { .name = "mapcount", .page = PAGE_MAP, .label = "Chest counter", .value = &mapCount, .choices = chestCounts,
      .help = { "Show a counter with remaining items on", "each location map." } },
    { .name = "mapcontents", .page = PAGE_MAP, .label = "Chest contents", .value = &mapContents, .choices = chestContents,
      .help = { "The large map tells what is in each", "marked chest. It gives secrets away!" } },
    { .name = "mappeople", .page = PAGE_MAP, .label = "People on maps", .value = &mapPeople, .choices = peopleMarks,
      .help = { "A green dot for a person or an animal.", "" } },
    { .name = "mapshops", .page = PAGE_MAP, .label = "Shops and inns", .value = &mapShops, .choices = shopMarks,
      .help = { "Inns, shops, guilds, places to save,", "and who reloads or improves your ARMs." } },
    { .name = "maptrail", .page = PAGE_MAP, .label = "Trail on maps", .value = &mapTrail, .choices = trails,
      .help = { "Dots for your last steps in this room:", "the fainter, the longer ago." } },
    { .name = "mapdark", .page = PAGE_MAP, .label = "Maps in the dark", .value = &mapDark, .choices = mapsInDark,
      .help = { "Enabling this allows you to see the", "location map in completely dark rooms." } },
    { .name = "largemap", .page = PAGE_MAP, .heading = "World Map", .label = "Better World Map", .value = &largeMap, .choices = largeMaps,
      .help = { "Replaces native world-map with a", "bigger, more interactive alternative." } },
    { .name = "earlyworldmap", .page = PAGE_MAP, .label = "Early World Map", .value = &worldMapEarly, .choices = worldMaps,
      .help = { "Have access to world map before", "acquiring Magic Map." } },
    { .name = "worldonmap", .page = PAGE_MAP, .label = "Locations on map", .value = &mapWorldSeen, .choices = worldParts,
      .help = { "Toggle between seeing entire map or", "only explored locations." } },
    { .name = "mapplaces", .page = PAGE_MAP, .label = "Items on world map", .value = &mapPlaces, .choices = placeCounts,
      .help = { "Show remaining items at each location", "on world map, along with the legend." } },
    { .name = "battle", .page = PAGE_SETTINGS, .label = "Battle transition", .value = &quickWipe, .choices = wipes,
      .help = { "Fast: the field fades into the battle,", "where everybody is ready." } },
    { .name = "battlespeed", .page = PAGE_SETTINGS, .label = "Battle Speed", .value = &battleSpeed, .choices = battleSpeeds,
      .help = { "Fights go faster, menus and messages", "do not. R3 in a battle changes it." } },
    { .name = "enemyhp", .page = PAGE_SETTINGS, .label = "Enemy HP bars", .value = &enemyBars, .choices = hpBars,
      .help = { "A bar at each enemy with what is left.", "Or only once Analyze has told its HP." } },
    { .name = "partyhp", .page = PAGE_SETTINGS, .label = "Party HP bars", .value = &partyBars, .choices = partyHpBars,
      .help = { "The same bar at each of your own.", "" } },
    { .name = "enemyweakness", .page = PAGE_SETTINGS, .label = "Enemy weakness", .value = &enemyWeakness, .choices = weaknesses,
      .help = { "The element that hits an enemy double.", "Or only once Analyze has told it." } },
    { .name = "idleinmenus", .page = PAGE_SETTINGS, .label = "Idle in menus", .value = &idleInMenus, .choices = idles,
      .help = { "In a battle, those who stand and wait", "keep moving while a menu is open." } },
    { .name = "itemfix", .page = PAGE_SETTINGS, .label = "255 item fix", .value = &itemFix, .choices = itemFixes,
      .help = { "On: swapping items in a battle no", "longer turns one item into 255." } },
    { .name = "forward", .page = PAGE_SETTINGS, .label = "Fast forward", .value = &forwardSpeed, .choices = speeds,
      .help = { "R3 switches it on and off, but not in", "a battle. The music keeps its pace." } },
    { .name = "start", .page = PAGE_SETTINGS, .label = "Boot", .value = &skipIntro, .choices = starts,
      .help = { "Logos, film and title, or straight to", "your saves. From the next start." } },
    // From here on none has a line in the menu. The first one is on a page of its own (achievemenu.c), the others are rows of the game's
    // "Controller Config." (port/game/controller.c).
    { .name = "achievements", .value = &achievements, .choices = achieves },
    { .name = "mapbutton", .value = &mapButtons[0], .choices = buttonNames, .option = "--map-button=",
      .oldName = "largemapbutton", .oldOption = "--large-map-button=" },
    { .name = "mapbutton2", .value = &mapButtons[1], .choices = buttonNames, .option = "--map-button2=",
      .oldName = "largemapbutton2", .oldOption = "--large-map-button2=" },
    { .name = "speedbutton", .value = &speedButtons[0], .choices = buttonNames, .option = "--speed-button=" },
    { .name = "speedbutton2", .value = &speedButtons[1], .choices = buttonNames, .option = "--speed-button2=" },
    { .name = "quicksavebutton", .value = &quickSaveButtons[0], .choices = buttonNames, .option = "--quick-save-button=" },
    { .name = "quicksavebutton2", .value = &quickSaveButtons[1], .choices = buttonNames, .option = "--quick-save-button2=" },
    { .name = "quickloadbutton", .value = &quickLoadButtons[0], .choices = buttonNames, .option = "--quick-load-button=" },
    { .name = "quickloadbutton2", .value = &quickLoadButtons[1], .choices = buttonNames, .option = "--quick-load-button2=" },
    // the game's own six rows: only with the first one on do they count (actions.c)
    { .name = "ownbuttons", .value = &ownActions, .choices = owns },
#define ACTION( which, word ) \
    { .name = word "button", .value = &actionButtons[which][0], .choices = buttonNames, .option = "--" word "-button=" }, \
    { .name = word "button2", .value = &actionButtons[which][1], .choices = buttonNames, .option = "--" word "-button2=" }
    ACTION( ACTION_MENU, "menu" ),
    ACTION( ACTION_TOOLS, "tools" ),
    ACTION( ACTION_ACCEPT, "accept" ),
    ACTION( ACTION_CANCEL, "cancel" ),
    ACTION( ACTION_ROLE, "role" ),
    ACTION( ACTION_DASH, "dash" ),
};

#define COUNT           ( (int)( sizeof( settings ) / sizeof( settings[0] ) ) )

// For a day the small map had buttons of its own, now it shares the large one's. And fast forward had some to hold and some that switched
// it, and the speed of battles its own. Nobody is told off for them.
static const char *const gone[] = {
    "smallmapbutton", "smallmapbutton2", "forwardbutton", "forwardkey", "forwardway", "forwardhold", "forwardhold2", "forwardswitch",
    "forwardswitch2", "battlespeedbutton", "battlespeedbutton2",
};
#define GONE_OPTION     "--small-map-button"

static int              defaults[COUNT];
static int              filed[COUNT];           // what the file and the command line gave; another value now is to be written
static int              given[COUNT];           // on the command line

int Settings_Count( void )
{
    return COUNT;
}

const setting_t *Settings_Get( int i )
{
    return &settings[i];
}

int Settings_IsGiven( int i )
{
    return given[i];
}

int Settings_Default( const int *value )
{
    int i;

    for ( i = 0; settings[i].value != value; i++ ) {
    }
    return defaults[i];
}

int Settings_Most( int i )
{
    int most = 0;

    if ( !settings[i].choices ) {
        return settings[i].most;
    }
    while ( settings[i].choices[most + 1].word ) {
        most++;
    }
    return most;
}

void Settings_Set( int i, int value )
{
    if ( value != *settings[i].value ) {
        *settings[i].value = value;
        Log_Print( LOG_SYS, "settings: %s is %d now", settings[i].name, value );
        if ( settings[i].apply ) {
            settings[i].apply();
        }
    }
}

// The number a text stands for, or -1.
static int ParseNumber( const char *text, int most )
{
    char *end;
    long number = strtol( text, &end, 10 );

    return *text >= '0' && *text <= '9' && !*end && number <= most ? number : -1;
}

// The value a word of the file stands for, or -1.
static int FindWord( int i, const char *word )
{
    int value;

    if ( !settings[i].choices ) {
        return ParseNumber( word, settings[i].most );
    }
    for ( value = Settings_Most( i ); value >= 0; value-- ) {
        const choice_t *c = &settings[i].choices[value];

        if ( !strcasecmp( c->word, word ) || ( c->oldWord && !strcasecmp( c->oldWord, word ) ) ) {
            break;
        }
    }
    return value;
}

/* ===== The command line ===== */

void Settings_Init( void )
{
    int i;

    for ( i = 0; i < COUNT; i++ ) {
        defaults[i] = filed[i] = *settings[i].value;
    }
}

int Settings_TakeOption( const char *argument )
{
    int i, value;

    for ( i = 0; i < COUNT; i++ ) {
        const setting_t *s = &settings[i];

        value = -1;
        if ( !s->option ) {
            for ( value = Settings_Most( i ); value >= 0; value-- ) {
                const choice_t *c = &s->choices[value];

                if ( !strcmp( argument, c->option ) || ( c->oldOption && !strcmp( argument, c->oldOption ) ) ) {
                    break;
                }
            }
        } else if ( !strncmp( argument, s->option, strlen( s->option ) ) ) {
            value = FindWord( i, argument + strlen( s->option ) );
        } else if ( s->oldOption && !strncmp( argument, s->oldOption, strlen( s->oldOption ) ) ) {
            value = FindWord( i, argument + strlen( s->oldOption ) );
        }
        if ( value >= 0 ) {
            *s->value = filed[i] = value;
            given[i] = 1;
            return 1;
        }
    }
    return !strncmp( argument, GONE_OPTION, strlen( GONE_OPTION ) );
}

/* ===== The file ===== */

#define MOST_BYTES      65536                   // more is no file of settings

static char             path[PATH_MAX];         // empty: nothing is kept
static int              pathChosen;             // --settings was given
static pthread_mutex_t  lock = PTHREAD_MUTEX_INITIALIZER;       // the game's thread and the one that ends the program

typedef struct {
    char    *text;                              // ends with a 0
    int     length;
    int     damaged;                            // no text, or too long
    int     missing;                            // there is no file
} fileText_t;

int Settings_ChooseFile( const char *file )
{
    if ( !*file || strlen( file ) >= PATH_MAX - 40 ) {
        return 0;
    }
    pathChosen = 1;
    strcpy( path, strcmp( file, "none" ) ? file : "" );
    return 1;
}

// The path of another file in the folder of the settings; 0 when this run keeps nothing.
int Settings_Beside( const char *name, char *to )
{
    const char *p, *end = path;

    for ( p = path; *p; p++ ) {
#ifdef _WIN32
        end = *p == '\\' ? p + 1 : end;
#endif
        end = *p == '/' ? p + 1 : end;
    }
    if ( !*path || end - path + strlen( name ) >= PATH_MAX - 40 ) {
        return 0;
    }
    sprintf( to, "%.*s%s", (int)( end - path ), path, name );
    return 1;
}

// 0 when it is there but cannot be read; errno says why.
static int ReadText( const char *from, fileText_t *file )
{
    int     fd = open( from, O_RDONLY | O_NONBLOCK | O_CLOEXEC ), wrong = 0;
    ssize_t n = 1;

    memset( file, 0, sizeof( *file ) );
    file->text = calloc( 1, MOST_BYTES + 2 );
    if ( fd < 0 ) {
        file->missing = errno == ENOENT;
        return file->missing;
    }
    while ( n && file->length <= MOST_BYTES ) {
        n = read( fd, file->text + file->length, MOST_BYTES + 1 - file->length );
        if ( n < 0 ) {
            if ( errno != EINTR ) {
                wrong = errno;
                break;
            }
            n = 1;
        } else {
            file->length += n;
        }
    }
    close( fd );
    file->damaged = file->length > MOST_BYTES || memchr( file->text, 0, file->length );
    errno = wrong;
    return !wrong;
}

static int IsSpace( char c )
{
    return c == ' ' || c == '\t' || c == '\r';
}

// Takes "name = word   # remark" apart. 0 for an empty line or a remark; a line without = has a name only.
static int SplitLine( const char *line, int length, char *name, char *word, int size )
{
    char        *to[2] = { name, word };
    int         part, n;
    const char  *end = memchr( line, '#', length );

    if ( !end ) {
        end = line + length;
    }
    for ( part = 0; part < 2; part++ ) {
        const char *stop = part ? end : memchr( line, '=', end - line ), *last;

        if ( !stop ) {
            stop = end;
        }
        for ( last = stop; line < stop && IsSpace( *line ); line++ ) {
        }
        for ( ; last > line && IsSpace( last[-1] ); last-- ) {
        }
        n = last - line < size - 1 ? last - line : size - 1;
        memcpy( to[part], line, n );
        to[part][n] = 0;
        line = stop < end ? stop + 1 : end;
    }
    return *name || *word;
}

static int FindByName( const char *name )
{
    int i;

    for ( i = 0; i < COUNT; i++ ) {
        if ( !strcasecmp( settings[i].name, name ) || ( settings[i].oldName && !strcasecmp( settings[i].oldName, name ) ) ) {
            return i;
        }
    }
    return -1;
}

// The next line of a text, from *at on; its length without the end of the line.
static const char *NextLine( const char **at, int *length )
{
    const char *line = *at;

    if ( !*line ) {
        return NULL;
    }
    *length = strcspn( line, "\n" );
    *at = line + *length + ( line[*length] == '\n' );
    return line;
}

static int IsGone( const char *name )
{
    int i;

    for ( i = 0; i < (int)( sizeof( gone ) / sizeof( gone[0] ) ); i++ ) {
        if ( !strcasecmp( gone[i], name ) ) {
            return 1;
        }
    }
    return 0;
}

// After the command line. playerFile: the run may use the player's own file.
void Settings_Load( int playerFile )
{
    char        name[40], word[40];
    fileText_t  file;
    const char  *at, *line;
    int         number = 0, length, i, value;

    if ( !pathChosen && playerFile ) {
        Package_DataPath( "settings.txt", path );
    }
    if ( !*path ) {
        return;
    }
    if ( !ReadText( path, &file ) ) {
        Log_Always( "settings: %s cannot be read: %s", path, strerror( errno ) );
    } else if ( file.damaged ) {
        Log_Always( "settings: %s is damaged and not used", path );
    } else {
        at = file.text + ( !strncmp( file.text, "\xEF\xBB\xBF", 3 ) ? 3 : 0 );     // some editors begin a text with that
        while ( ( line = NextLine( &at, &length ) ) ) {
            number++;
            if ( !SplitLine( line, length, name, word, sizeof( name ) ) ) {
                continue;
            }
            i = FindByName( name );
            value = i < 0 ? -1 : FindWord( i, word );
            if ( i < 0 && !IsGone( name ) ) {
                Log_Always( "settings: line %d: there is no option \"%s\"; the line is left alone", number, name );
            } else if ( i >= 0 && value < 0 ) {
                Log_Always( "settings: line %d: \"%s\" cannot be \"%s\"; it stays as it was", number, name, word );
            } else if ( i >= 0 && !given[i] ) {
                *settings[i].value = filed[i] = value;
            }
        }
    }
    free( file.text );
    for ( i = 0; i < COUNT; i++ ) {
        if ( *settings[i].value != defaults[i] ) {
            Log_Print( LOG_SYS, "settings: %s is %d%s", settings[i].name, *settings[i].value,
                       given[i] ? " (command line)" : "" );
        }
    }
}

static void PrintSetting( FILE *to, int i )
{
    const setting_t *s = &settings[i];
    char            text[80];
    int             value;

    if ( s->choices ) {
        snprintf( text, sizeof( text ), "%s = %s", s->name, s->choices[*s->value].word );
    } else {
        snprintf( text, sizeof( text ), "%s = %d", s->name, *s->value );
    }
    fprintf( to, "%-24s # ", text );
    for ( value = 0; s->choices && value <= Settings_Most( i ); value++ ) {
        fprintf( to, "%s%s", value ? ", " : "", s->choices[value].word );
    }
    if ( !s->choices ) {
        fprintf( to, "0 to %d", s->most );
    }
    fputc( '\n', to );
}

// The file's text with the lines of the options in write new. all: without any line of an option.
static void PrintFile( FILE *to, const char *text, const int *write, int all )
{
    int         done[COUNT] = { 0 }, length, i;
    char        name[40], word[40];
    const char  *line, *at = text;

    if ( !*text ) {
        fprintf( to, "# Holmcross: what is set in the port's settings menu. An option that is not here has its default.\n" );
    }
    if ( !strncmp( at, "\xEF\xBB\xBF", 3 ) ) {
        at += 3;
    }
    while ( ( line = NextLine( &at, &length ) ) ) {
        i = SplitLine( line, length, name, word, sizeof( name ) ) ? FindByName( name ) : -1;
        if ( i < 0 || ( !all && !write[i] ) ) {
            fprintf( to, "%.*s\n", length, line );
        } else if ( !all && !done[i] ) {
            PrintSetting( to, i );
            done[i] = 1;
        }
    }
    for ( i = 0; i < COUNT; i++ ) {
        if ( !all && write[i] && !done[i] ) {
            PrintSetting( to, i );
        }
    }
}

static const char *Write( const int *write, int all )
{
    static char problem[100];
    char        target[PATH_MAX], old[PATH_MAX + 8], *text = NULL;
    size_t      size = 0;
    fileText_t  file;
    FILE        *to;
    int         folder, done;

    Package_MakeFolders( path );
    folder = File_OpenFolder( path, target );
    if ( folder >= 0 ) {
        flock( folder, LOCK_EX );
    }
    done = ReadText( target, &file );           // again: somebody may have changed it since the start
    if ( done && file.damaged ) {
        snprintf( old, sizeof( old ), "%s.old", target );
        done = !rename( target, old );
        Log_Always( "settings: the damaged file is %s now", old );
        file.text[0] = 0;
    }
    if ( done ) {
        to = open_memstream( &text, &size );
        PrintFile( to, file.text, write, all );
        fclose( to );
        done = File_Replace( target, folder, text, size );
        free( text );
    }
    if ( !done ) {
        snprintf( problem, sizeof( problem ), "%s", strerror( errno ) );
        Log_Always( "settings: %s cannot be written: %s", target, problem );
    } else {
        Log_Print( LOG_SYS, "settings: written to %s", target );
    }
    free( file.text );
    if ( folder >= 0 ) {
        close( folder );
    }
    return done ? NULL : problem;
}

// Writes what has changed. NULL, or why it cannot be kept.
const char *Settings_Save( void )
{
    const char  *wrong = NULL;
    int         write[COUNT], i, any = 0;

    pthread_mutex_lock( &lock );
    for ( i = 0; i < COUNT; i++ ) {
        write[i] = *settings[i].value != filed[i];
        any |= write[i];
    }
    if ( any && *path ) {
        wrong = Write( write, 0 );
    }
    for ( i = 0; i < COUNT && !wrong; i++ ) {
        filed[i] = *settings[i].value;
    }
    pthread_mutex_unlock( &lock );
    return wrong;
}

// Everything as it is without a file, and the file without a line of these options. The player's buttons are the game's again too, but they stay the
// player's: otherwise the next save would bring back those that are in it.
const char *Settings_Reset( void )
{
    const char  *wrong = NULL;
    int         i;

    pthread_mutex_lock( &lock );
    for ( i = 0; i < COUNT; i++ ) {
        filed[i] = defaults[i];
        Settings_Set( i, settings[i].value == &ownActions ? ownActions : defaults[i] );
    }
    if ( *path && !access( path, F_OK ) ) {
        wrong = Write( NULL, 1 );
    }
    pthread_mutex_unlock( &lock );
    return wrong;
}

// F10 and F11 change options as well, on the window's thread. A second after the last change they are written. (The menu
// saves when it closes; no vertical blank passes here before that.)
void Settings_VBlank( void )
{
    static int  last[COUNT], quiet;
    int         i, changed = 0;

    for ( i = 0; i < COUNT; i++ ) {
        int now = *settings[i].value;

        changed |= now != filed[i];
        if ( now != last[i] ) {
            quiet = 0;
        }
        last[i] = now;
    }
    if ( changed && ++quiet == 60 ) {           // once: a disk that refuses is not asked again until the next change
        Settings_Save();
    }
}
