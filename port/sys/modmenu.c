// modmenu.c -- the page "Mods" of the settings menu: which mods there are, which are on, and in which order
//
// The list has everything that lies in the folder (mods.c). Left and right switch one on or off, L1 and R1 go a page up or down; a press opens it,
// with what it says of itself, why it cannot be used, and its place in the order. One that has something to choose has a page of its own (modpage.c). The game has read much of the disc long ago, so other mods work when it begins anew: with a
// line of this page, or at the next start. The page says so as long as the ones that are on are not those the game runs with.
//
// A large mod takes a moment to be looked at. That is done one by one while the page is open, so the list is there at once.
#include <stdio.h>
#include <string.h>
#include "port.h"
#include "achieve.h"
#include "modpage.h"
#include "mods.h"
#include "setmenu.h"

#define VISIBLE         8
#define LETTERS         38                      // in a line
#define NAME_LETTERS    32                      // in the list, before "Off"
#define VALUE_X         ( LIST_X + LIST_W - 14 - 3 * MENU_LETTER_STEP )
#define HELP_Y          ( LIST_Y + VISIBLE * ROW_H + 16 + 4 )
#define WINDOW_H        ( HELP_Y + 40 - LIST_Y )            // of the opened one, down to where the help ends
#define LINE_H          13

static int          count;                      // of mods
static int          row, top;                   // the mods, "Begin anew" when it is there, and "Back"
static int          isOpen;                     // the mod under the cursor is, with these:
static int          isOnPage;                   // or on a page of its own, from which "isOpen" only shows the text
static enum { SWITCH, MOVE_UP, MOVE_DOWN, CLOSE, CHOICES } choices[CHOICES];
static int          choiceCount, choice;
static int          sure;                       // "Begin anew" has been asked once
static int          overlaps;                   // of the opened one, with this one; -1: with none
static char         said[200];                  // instead of the help, until the next press

static int HasAnew( void )
{
    return Mods_AreOthers();
}

static int RowCount( void )
{
    return count + HasAnew() + 1;
}

static int IsWrong( int number )
{
    const content_t *of = Mods_Get( number )->content;

    return of && *of->wrong;
}

static void GoTo( int to )
{
    int all = RowCount();

    row = to < all ? to : all - 1;
    top = row < top ? row : row >= top + VISIBLE ? row - VISIBLE + 1 : top;
    top = top > all - VISIBLE ? all - VISIBLE : top;
    top = top < 0 ? 0 : top;
}

void ModMenu_Open( void )
{
    Mods_MakeFolder();
    count = Mods_Scan();
    row = top = isOpen = isOnPage = sure = 0;
    *said = 0;
}

static void MakeChoices( void )
{
    const mod_t *of = Mods_Get( row );

    choiceCount = 0;
    overlaps = Mods_OverlapsWith( row );
    if ( isOnPage ) {
        choices[choiceCount++] = CLOSE;
        return;
    }
    if ( of->isOn || !IsWrong( row ) ) {
        choices[choiceCount++] = SWITCH;
    }
    if ( !IsWrong( row ) && row > 0 ) {
        choices[choiceCount++] = MOVE_UP;
    }
    if ( !IsWrong( row ) && row < count - 1 ) {
        choices[choiceCount++] = MOVE_DOWN;
    }
    choices[choiceCount++] = CLOSE;
}

static void Keep( void )
{
    const char *wrong = Mods_Save();

    if ( wrong ) {
        snprintf( said, sizeof( said ), "This cannot be kept for the next time: %s", wrong );
    }
}

static void Switch( void )
{
    mod_t       *of = Mods_Get( row );
    const char  *wrong = Mods_SetOn( row, !of->isOn );

    if ( wrong ) {
        snprintf( said, sizeof( said ), "%s", wrong );
        Sound_Blip( TONE_NO );
        return;
    }
    Log_Always( "mods: %s is switched %s", of->name, of->isOn ? "on" : "off" );
    Sound_Blip( TONE_CHANGE );
    Keep();
}

static int PressChoice( void )
{
    int by = choices[choice] == MOVE_UP ? -1 : 1, was = choices[choice], i;

    if ( was == CLOSE ) {
        isOpen = 0;
        Sound_Blip( TONE_CHANGE );
    } else if ( was == SWITCH ) {
        Switch();
        MakeChoices();
    } else {
        Mods_Move( row, by );
        Log_Always( "mods: %s is number %d now", Mods_Get( row + by )->name, row + by + 1 );
        GoTo( row + by );
        Sound_Blip( TONE_CHANGE );
        Keep();
        MakeChoices();
        for ( i = choice = 0; i < choiceCount; i++ ) {          // the cursor stays on it as long as it can go on that way
            choice = choices[i] == was ? i : choice;
        }
    }
    return STATES_STAY;
}

static void LookAtOne( void )
{
    int i;

    for ( i = 0; i < count; i++ ) {
        if ( !Mods_Get( i )->content ) {
            Mods_Look( i );
            return;
        }
    }
}

// A mod with options that can be used, or could with another choice.
static int HasPage( int number )
{
    const modText_t *text = Mods_Get( number )->text;

    return text && text->optionCount && !ModText_FirstFault( text, 1 );
}

static int PressOnPage( unsigned pressed )
{
    int does = ModPage_Press( pressed );

    if ( does == MODPAGE_BACK ) {
        ModPage_Rest();
        isOnPage = 0;
        GoTo( ModPage_Number() );
        Sound_Blip( TONE_CHANGE );
    } else if ( does == MODPAGE_ABOUT ) {
        row = ModPage_Number();
        isOpen = 1;
        choice = 0;
        MakeChoices();
    } else if ( does == MODPAGE_ANEW ) {
        Mods_AskAnew();
        return STATES_DONE;
    }
    return STATES_STAY;
}

void ModMenu_Close( void )
{
    if ( isOnPage ) {
        ModPage_Rest();
        isOnPage = isOpen = 0;
    }
}

int ModMenu_Press( unsigned pressed )
{
    int by = pressed & BUTTON_UP ? -1 : pressed & BUTTON_DOWN ? 1 : 0, all = RowCount();

    if ( isOnPage && !isOpen ) {
        return PressOnPage( pressed );
    }
    if ( !pressed ) {
        LookAtOne();
        return STATES_STAY;
    }
    *said = 0;
    if ( pressed & BUTTON_CIRCLE ) {
        if ( !isOpen ) {
            return STATES_BACK;
        }
        isOpen = 0;
        Sound_Blip( TONE_CHANGE );
    } else if ( by && isOpen ) {
        choice = ( choice + by + choiceCount ) % choiceCount;
        Sound_Blip( TONE_MOVE );
    } else if ( by ) {
        GoTo( ( row + by + all ) % all );
        sure = 0;
        Sound_Blip( TONE_MOVE );
    } else if ( pressed & ( BUTTON_L1 | BUTTON_R1 ) && !isOpen ) {
        GoTo( SetMenu_PageJump( row, pressed & BUTTON_L1 ? -1 : 1, all, VISIBLE ) );
        sure = 0;
        Sound_Blip( TONE_MOVE );
    } else if ( pressed & BUTTON_CROSS && isOpen ) {
        return PressChoice();
    } else if ( pressed & BUTTON_CROSS && row < count ) {
        Mods_Look( row );
        isOnPage = HasPage( row );
        isOpen = !isOnPage;
        choice = 0;
        if ( isOnPage ) {
            ModPage_Open( row );
        } else {
            MakeChoices();
        }
        Sound_Blip( TONE_CHANGE );
    } else if ( pressed & BUTTON_CROSS && row == all - 1 ) {
        return STATES_BACK;
    } else if ( pressed & BUTTON_CROSS ) {
        Sound_Blip( TONE_CHANGE );
        if ( sure ) {
            Mods_AskAnew();
            return STATES_DONE;
        }
        sure = 1;
    } else if ( pressed & ( BUTTON_LEFT | BUTTON_RIGHT ) && !isOpen && row < count ) {
        Switch();
    }
    return STATES_STAY;
}

/* ===== Drawing ===== */

static void NameOf( int number, char *to, int letters )
{
    char name[200];

    Mods_NameFor( Mods_Get( number ), name, sizeof( name ) );
    Achieve_Letters( name, sizeof( name ), name );
    snprintf( to, letters + 1, "%.*s", letters, name );
    if ( strlen( name ) > (size_t)letters ) {
        strcpy( &to[letters - 2], ".." );
    }
}

static void DrawOpened( int frame )
{
    static const char *const    names[CHOICES] = { [MOVE_UP] = "Move up", [MOVE_DOWN] = "Move down", [CLOSE] = "Back to the list" };
    const mod_t                 *of = Mods_Get( row );
    const content_t             *in = of->content;
    int                         rowsY = LIST_Y + WINDOW_H - 8 - choiceCount * ROW_H, y = LIST_Y + 11, i;
    char                        name[LETTERS + 1], text[300];

#define ROOM                    ( ( rowsY - y - 4 ) / LINE_H )

    SetMenu_DrawWindow( LIST_X, LIST_Y, LIST_W, WINDOW_H );
    NameOf( row, name, LETTERS - 1 );
    SetMenu_DrawText( LIST_X + 14, y, HEADING_COLOUR, name );
    y += LINE_H;
    if ( of->text && ( *of->text->author || *of->text->version ) ) {
        snprintf( text, sizeof( text ), "%s%.60s%s%s%.20s", *of->text->author ? "by " : "", of->text->author, *of->text->author && *of->text->version ? ", " : "",
                  *of->text->version ? "version " : "", of->text->version );
        Achieve_Letters( text, LETTERS, text );
        SetMenu_DrawText( LIST_X + 14, y, WHITE, text );
        y += LINE_H;
    }
    if ( !*in->wrong ) {
        if ( !Content_ChangesDisc( in ) && in->wordCount ) {
            i = snprintf( text, sizeof( text ), "%d word%s of the texts", in->wordCount, in->wordCount == 1 ? "" : "s" );
            if ( in->musicCount ) {
                snprintf( text + i, sizeof( text ) - i, ", music: %d", in->musicCount );
            }
        } else if ( !Content_ChangesDisc( in ) && !in->musicCount ) {
            strcpy( text, "With what is chosen it changes nothing" );
        } else if ( !in->musicCount ) {
            snprintf( text, sizeof( text ), "%s, %u bytes changed", in->kind, in->changed );
        } else if ( Content_ChangesDisc( in ) ) {
            snprintf( text, sizeof( text ), "%s, %u bytes, music: %d", in->kind, in->changed, in->musicCount );
        } else {
            snprintf( text, sizeof( text ), "Music for %d piece%s of the game", in->musicCount, in->musicCount == 1 ? "" : "s" );
        }
        SetMenu_DrawText( LIST_X + 14, y, WHITE, text );
        y += LINE_H;
    }
    y += 4;
    if ( *said ) {
        y += LINE_H * SetMenu_DrawLines( LIST_X + 14, y, ROOM, LETTERS - 1, said );
    } else if ( *in->wrong ) {
        y += LINE_H * SetMenu_DrawLines( LIST_X + 14, y, ROOM, LETTERS - 1, "It cannot be used." );
        y += LINE_H * SetMenu_DrawLines( LIST_X + 14, y, ROOM, LETTERS - 1, in->wrong );
    } else {
        if ( overlaps >= 0 ) {
            NameOf( overlaps, name, 20 );
            snprintf( text, sizeof( text ), "It changes the same as \"%s\". The one further down in the list wins.", name );
            y += LINE_H * SetMenu_DrawLines( LIST_X + 14, y, ROOM, LETTERS - 1, text );
        }
        if ( in->isWhole ) {
            y += LINE_H * SetMenu_DrawLines( LIST_X + 14, y, ROOM, LETTERS - 1, "It brings a whole disc of its own, so it only works alone." );
        }
        y += LINE_H * SetMenu_DrawLines( LIST_X + 14, y, ROOM, LETTERS - 1, in->note );
        Achieve_Letters( text, sizeof( text ), in->musicNote );
        y += LINE_H * SetMenu_DrawLines( LIST_X + 14, y, ROOM, LETTERS - 1, text );
    }
    if ( *in->about ) {
        y += 4;
        SetMenu_DrawLines( LIST_X + 14, y, ROOM, LETTERS - 1, in->about );
    }
    SetMenu_DrawCursor( LIST_X + 8, rowsY - 1 + choice * ROW_H, LIST_W - 16, frame );
    for ( i = 0; i < choiceCount; i++ ) {
        SetMenu_DrawText( LIST_X + 14, rowsY + i * ROW_H, WHITE, choices[i] == SWITCH ? of->isOn ? "Switch off" : "Switch on" : isOnPage ? "Back" : names[choices[i]] );
    }
}

static void DrawHelp( void )
{
    const mod_t *of = row < count ? Mods_Get( row ) : NULL;
    const char  *disc = of ? ModText_MissingDisc( of->text ) : NULL;
    char        text[400];

    if ( *said ) {
        snprintf( text, sizeof( text ), "%s", said );
    } else if ( !of && row == RowCount() - 1 ) {
        snprintf( text, sizeof( text ), HasAnew() ? "Your choice works when the game begins anew, or at the next start." : "Back to the other settings." );
    } else if ( !of ) {
        snprintf( text, sizeof( text ), "It goes to the choice of a save. What you have not saved is lost." );
    } else if ( !of->content ) {
        snprintf( text, sizeof( text ), "It is being looked at." );
    } else if ( *of->content->wrong ) {
        snprintf( text, sizeof( text ), "It cannot be used. Open it to read why." );
    } else if ( disc ) {
        snprintf( text, sizeof( text ), "It needs your own disc image of %.34s in the folder \"mods\".", disc );
    } else if ( Mods_AreGiven() ) {
        snprintf( text, sizeof( text ), "The command line sets these. A change here lasts until the next start." );
    } else if ( HasPage( row ) && *of->content->about ) {
        snprintf( text, sizeof( text ), "%s", of->content->about );
    } else {
        snprintf( text, sizeof( text ), "%s%s%s", of->content->kind, *of->content->about ? ": " : HasPage( row ) ? ". Open it for what you can choose." : ". Open it for its place in the order.",
                  of->content->about );
    }
    SetMenu_DrawWindow( LIST_X, HELP_Y, LIST_W, 40 );
    SetMenu_DrawLines( LIST_X + 10, HELP_Y + 8, 2, LETTERS, text );
}

static void DrawEmpty( void )
{
    char    letters[PATH_MAX];
    int     y = LIST_Y + 11 + ROW_H + 6;

    if ( !*Mods_Folder() ) {
        SetMenu_DrawLines( LIST_X + 14, y, 2, LETTERS - 1, "There is no folder for mods in this run." );
        return;
    }
    y += LINE_H * SetMenu_DrawLines( LIST_X + 14, y, 4, LETTERS - 1,
                                     "There are none yet. A mod is a change of the game that somebody has made, such as a translation. Its file goes here:" );
    Achieve_Letters( letters, sizeof( letters ), Mods_Folder() );
    SetMenu_DrawLines( LIST_X + 14, y + 4, 4, LETTERS - 1, letters );
}

const char *ModMenu_Title( void )
{
    static char title[LETTERS + 1];

    if ( !isOnPage ) {
        return "Mods";
    }
    NameOf( ModPage_Number(), title, isOpen ? LETTERS - 2 : ModPage_TitleRoom() );
    return title;
}

void ModMenu_Draw( int frame )
{
    char    text[LETTERS + 1];
    int     all = RowCount(), on = 0, i;

    for ( i = 0; i < count; i++ ) {
        on += Mods_Get( i )->isOn;
    }
    if ( isOnPage && !isOpen ) {
        ModPage_DrawRight();
    } else if ( count && !isOnPage ) {
        snprintf( text, sizeof( text ), "%d of %d on", on, count );
        SetMenu_DrawText( LIST_X + LIST_W - 14 - strlen( text ) * MENU_LETTER_STEP, 12, WHITE, text );
    }
    if ( isOpen ) {
        DrawOpened( frame );
        return;
    }
    if ( isOnPage ) {
        ModPage_Draw( frame );
        return;
    }
    SetMenu_DrawWindow( LIST_X, LIST_Y, LIST_W, VISIBLE * ROW_H + 16 );
    SetMenu_DrawCursor( LIST_X + 8, LIST_Y + 10 + ( row - top ) * ROW_H, LIST_W - 16, frame );
    for ( i = top; i < all && i < top + VISIBLE; i++ ) {
        int y = LIST_Y + 11 + ( i - top ) * ROW_H;

        if ( i >= count ) {
            SetMenu_DrawText( LIST_X + 14, y, WHITE, i == all - 1 ? "Back" : sure ? "Press again" : "Begin anew with this choice" );
            continue;
        }
        NameOf( i, text, NAME_LETTERS );
        SetMenu_DrawText( LIST_X + 14, y, IsWrong( i ) ? GREY : WHITE, text );
        SetMenu_DrawText( VALUE_X, y, IsWrong( i ) ? GREY : WHITE, Mods_Get( i )->isOn ? "On" : IsWrong( i ) ? " - " : "Off" );
    }
    if ( top > 0 ) {
        SetMenu_DrawArrow( LIST_X + LIST_W / 2, LIST_Y + 3, 1 );
    }
    if ( top + VISIBLE < all ) {
        SetMenu_DrawArrow( LIST_X + LIST_W / 2, LIST_Y + VISIBLE * ROW_H + 9, 0 );
    }
    if ( !count ) {
        DrawEmpty();
    }
    DrawHelp();
}
