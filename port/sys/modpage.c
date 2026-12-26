// modpage.c -- the page of a mod that has options (port/MODDING.md): on or off, what can be chosen, and its place in the order
//
// The page is made of what mod.txt says. It scrolls, and headings stand between the options as on the page of all settings. Left and right change a value. Music and
// words are others at once, also in the game that goes on behind the menu; what changes the disc works when the game begins anew, and the page says which it is.
//
// The player can listen: a changed value plays the music that it stands for, a press on the option plays it or stops it, and as long the game is silent (music.c).
// Whoever holds a direction runs through the values, so nothing is loaded, played or kept before the cursor has rested for a moment.
#include <stdio.h>
#include <string.h>
#include "port.h"
#include "achieve.h"
#include "modmade.h"
#include "modpage.h"
#include "mods.h"
#include "setmenu.h"

#define VISIBLE         8
#define LETTERS         37                      // in a row of the list
#define HELP_LINE       38
#define FIRST_VALUE     20                      // letters: where values stand on the other pages
#define HELP_Y          ( LIST_Y + VISIBLE * ROW_H + 16 + 4 )
#define REST            12                      // frames without a change
#define MOST_ROWS       ( 2 * MOST_OPTIONS + 8 )

typedef enum { ROW_ON, ROW_OPTION, ROW_HEADING, ROW_ABOUT, ROW_UP, ROW_DOWN, ROW_ANEW, ROW_BACK } rowKind_t;

static struct { rowKind_t kind; int of; } rows[MOST_ROWS];      // of: the option, also of a heading
static int      rowCount, row, top;
static int      number;                         // of the mod
static int      column;                         // letters: where all values begin; 0: each ends at the right
static int      restIn;                         // frames until a choice is taken; 0: there is nothing to take
static int      wantsToHear;                    // and then its music plays
static int      sure;                           // "Begin anew" has been asked once
static char     said[200];                      // instead of the help, until the next press

/* ===== The rows ===== */

static void AddRow( rowKind_t kind, int of )
{
    rows[rowCount].kind = kind;
    rows[rowCount++].of = of;
}

static int Length( const char *text )
{
    char letters[100];

    Achieve_Letters( letters, sizeof( letters ), text );
    return strlen( letters );
}

static void MakeRows( void )
{
    const modText_t *text = Mods_Get( number )->text;
    int             name = 0, value = 0, hasHeading = 0, i, k;

    rowCount = 0;
    AddRow( ROW_ON, 0 );
    for ( i = 0; i < text->optionCount; i++ ) {
        if ( text->options[i].heading ) {
            AddRow( ROW_HEADING, i );
            hasHeading = 1;
        }
        AddRow( ROW_OPTION, i );
        name = Length( text->options[i].name ) > name ? Length( text->options[i].name ) : name;
        for ( k = 0; k < text->options[i].count; k++ ) {
            value = Length( text->options[i].values[k] ) > value ? Length( text->options[i].values[k] ) : value;
        }
    }
    if ( hasHeading ) {
        AddRow( ROW_HEADING, -1 );
    }
    AddRow( ROW_ABOUT, 0 );
    if ( number > 0 ) {
        AddRow( ROW_UP, 0 );
    }
    if ( number < Mods_Count() - 1 ) {
        AddRow( ROW_DOWN, 0 );
    }
    if ( Mods_AreOthers() ) {
        AddRow( ROW_ANEW, 0 );
    }
    AddRow( ROW_BACK, 0 );
    column = name + 2 > FIRST_VALUE ? name + 2 : FIRST_VALUE;
    column = column + value + 1 > LETTERS ? name + 2 : column;
    column = column + value + 1 > LETTERS ? 0 : column;
}

static void GoTo( int to )
{
    int from;

    row = to;
    from = row > 0 && rows[row - 1].kind == ROW_HEADING ? row - 1 : row;            // its heading is to be seen too
    top = from < top ? from : row >= top + VISIBLE ? row - VISIBLE + 1 : top;
    top = top > rowCount - VISIBLE ? rowCount - VISIBLE : top;
    top = top < 0 ? 0 : top;
}

static void GoToKind( rowKind_t kind )
{
    int i;

    for ( i = 0; i < rowCount && rows[i].kind != kind; i++ ) {
    }
    GoTo( i < rowCount ? i : rowCount - 1 );
}

static void Move( int by )
{
    int to = row;

    do {
        to = ( to + by + rowCount ) % rowCount;
    } while ( rows[to].kind == ROW_HEADING );
    GoTo( to );
}

// To the next or the last part, or a page further where there are none.
static void MovePart( int by )
{
    int i;

    for ( i = row + ( by < 0 ? -2 : 1 ); i >= 0 && i < rowCount && rows[i].kind != ROW_HEADING; i += by ) {
    }
    if ( i >= 0 && i < rowCount ) {
        GoTo( i + 1 );
    } else {
        i = SetMenu_PageJump( row, by, rowCount, VISIBLE );
        GoTo( rows[i].kind == ROW_HEADING ? i + 1 : i );
    }
}

/* ===== What an option stands for ===== */

// The line about music that counts for this value, or NULL.
static const modLine_t *MusicOf( int option, int value )
{
    const modText_t *text = Mods_Get( number )->text;
    int             i;

    for ( i = 0; i < text->lineCount; i++ ) {
        if ( text->lines[i].kind == MOD_MUSIC && text->lines[i].option == option && ( value < 0 || text->lines[i].value == value ) ) {
            return &text->lines[i];
        }
    }
    return NULL;
}

// The piece that is heard when it is chosen, or NULL: the game's own.
static const musicPiece_t *PieceOf( int option )
{
    const mod_t     *of = Mods_Get( number );
    const modLine_t *line = MusicOf( option, of->chosen[option] );
    char            one[MUSIC_NAME], name[MUSIC_NAME];
    int             i;

    if ( !line || !of->content ) {
        return NULL;
    }
    snprintf( one, sizeof( one ), "%.*s", (int)strcspn( line->tunes, " ,\t" ), line->tunes );
    if ( !Music_ReadName( one, name ) ) {
        return NULL;
    }
    for ( i = 0; i < of->content->musicCount; i++ ) {
        if ( !strcmp( of->content->music[i].name, name ) ) {
            return &of->content->music[i];
        }
    }
    return NULL;
}

// For a value whose music cannot be there: why. 0: it can.
static int SayMissing( int option, char *to, int size )
{
    const mod_t         *of = Mods_Get( number );
    const modLine_t     *line = MusicOf( option, of->chosen[option] );
    int                 piece = line ? ModText_Piece( of->text, line->what ) : -1;
    const modDisc_t     *disc = piece >= 0 && of->text->pieces[piece].disc >= 0 ? &of->text->discs[of->text->pieces[piece].disc] : NULL;

    if ( !disc || disc->image ) {
        return 0;
    }
    snprintf( to, size, "Put your image of %.30s (%.12s) into the folder \"mods\".", disc->title, disc->boot );
    return 1;
}

static int Preview( const musicPiece_t *of )
{
    int state;

    Sound_Lock();
    if ( of || Music_PreviewState() != PREVIEW_OFF ) {
        Music_Preview( of );
    }
    state = Music_PreviewState();
    Sound_Unlock();
    return state;
}

static int PreviewState( void )
{
    int state;

    Sound_Lock();
    state = Music_PreviewState();
    Sound_Unlock();
    return state;
}

/* ===== Presses ===== */

static void Keep( void )
{
    const char *wrong = Mods_Save();

    if ( wrong ) {
        snprintf( said, sizeof( said ), "This cannot be kept for the next time: %s", wrong );
    }
}

static void Take( void )
{
    int kind = rows[row].kind;

    restIn = 0;
    Mods_TakeChoices( number );
    Keep();
    MakeRows();                                 // "Begin anew" comes and goes
    if ( rows[row].kind != kind ) {
        GoToKind( kind );
    }
}

void ModPage_Open( int which )
{
    number = which;
    row = top = restIn = wantsToHear = sure = 0;
    *said = 0;
    MakeRows();
}

int ModPage_Number( void )
{
    return number;
}

void ModPage_Rest( void )
{
    if ( restIn ) {
        Take();
    }
    wantsToHear = 0;
    Preview( NULL );
}

static void Change( int by )
{
    mod_t   *of = Mods_Get( number );
    int     option = rows[row].of, count = of->text->options[option].count;

    Mods_Choose( number, option, ( of->chosen[option] + by + count ) % count );
    Sound_Blip( TONE_CHANGE );
    restIn = REST;
    wantsToHear = MusicOf( option, -1 ) != NULL;
}

static void Switch( void )
{
    mod_t       *of = Mods_Get( number );
    const char  *wrong = Mods_SetOn( number, !of->isOn );

    if ( wrong ) {
        snprintf( said, sizeof( said ), "%s", wrong );
        Sound_Blip( TONE_NO );
        return;
    }
    Log_Always( "mods: %s is switched %s", of->name, of->isOn ? "on" : "off" );
    Sound_Blip( TONE_CHANGE );
    Take();
}

static void Shift( int by )
{
    int kind = rows[row].kind;

    Mods_Move( number, by );
    number += by;
    Log_Always( "mods: %s is number %d now", Mods_Get( number )->name, number + 1 );
    Sound_Blip( TONE_CHANGE );
    Keep();
    MakeRows();
    GoToKind( kind );
    if ( rows[row].kind != kind ) {             // it cannot go further that way
        GoToKind( kind == ROW_UP ? ROW_DOWN : ROW_UP );
    }
}

// Plays what is chosen, or stops it.
static void Listen( void )
{
    const musicPiece_t *of = PieceOf( rows[row].of );

    wantsToHear = 0;
    if ( PreviewState() != PREVIEW_OFF ) {
        Preview( NULL );
    } else if ( of ) {
        Preview( of );
    } else {
        if ( !SayMissing( rows[row].of, said, sizeof( said ) ) ) {
            snprintf( said, sizeof( said ), "This one is the game's own, which you hear in the game." );
        }
        Sound_Blip( TONE_NO );
    }
}

static int Press( void )
{
    switch ( rows[row].kind ) {
    case ROW_ON:
        Switch();
        break;
    case ROW_OPTION:
        if ( MusicOf( rows[row].of, -1 ) ) {
            if ( restIn ) {
                Take();
            }
            Listen();
        } else {
            Change( 1 );
        }
        break;
    case ROW_ABOUT:
        Sound_Blip( TONE_CHANGE );
        ModPage_Rest();
        return MODPAGE_ABOUT;
    case ROW_UP:
    case ROW_DOWN:
        Shift( rows[row].kind == ROW_UP ? -1 : 1 );
        break;
    case ROW_ANEW:
        Sound_Blip( TONE_CHANGE );
        if ( sure ) {
            return MODPAGE_ANEW;
        }
        sure = 1;
        break;
    default:
        return MODPAGE_BACK;
    }
    return MODPAGE_STAYS;
}

int ModPage_Press( unsigned pressed )
{
    if ( !pressed ) {
        if ( restIn && !--restIn ) {
            Take();
            if ( wantsToHear ) {
                Preview( PieceOf( rows[row].of ) );
                wantsToHear = 0;
            }
        }
        return MODPAGE_STAYS;
    }
    *said = 0;
    if ( pressed & BUTTON_CIRCLE ) {
        return MODPAGE_BACK;
    }
    if ( pressed & ( BUTTON_UP | BUTTON_DOWN | BUTTON_L1 | BUTTON_R1 ) ) {
        ModPage_Rest();
        sure = 0;
        if ( pressed & ( BUTTON_UP | BUTTON_DOWN ) ) {
            Move( pressed & BUTTON_UP ? -1 : 1 );
        } else {
            MovePart( pressed & BUTTON_L1 ? -1 : 1 );
        }
        Sound_Blip( TONE_MOVE );
    } else if ( pressed & BUTTON_CROSS ) {
        return Press();
    } else if ( pressed & ( BUTTON_LEFT | BUTTON_RIGHT ) && rows[row].kind == ROW_ON ) {
        Switch();
    } else if ( pressed & ( BUTTON_LEFT | BUTTON_RIGHT ) && rows[row].kind == ROW_OPTION ) {
        Change( pressed & BUTTON_LEFT ? -1 : 1 );
    }
    return MODPAGE_STAYS;
}

/* ===== Drawing ===== */

static void DrawValue( int y, const char *text, int isChosen )
{
    char    letters[LETTERS + 1];
    int     at;

    Achieve_Letters( letters, sizeof( letters ), text );
    at = LIST_X + 14 + ( column ? column : LETTERS - 1 - (int)strlen( letters ) ) * MENU_LETTER_STEP;
    SetMenu_DrawText( at, y, WHITE, letters );
    if ( isChosen ) {
        SetMenu_DrawText( at - 10, y, WHITE, "<" );
        SetMenu_DrawText( at + strlen( letters ) * MENU_LETTER_STEP + 3, y, WHITE, ">" );
    }
}

static void DrawRow( int i, int y )
{
    static const char *const    names[] = { [ROW_ON] = "This mod", [ROW_ABOUT] = "About it", [ROW_UP] = "Move up in the list", [ROW_DOWN] = "Move down in the list",
                                            [ROW_ANEW] = "Begin anew with this choice", [ROW_BACK] = "Back to the list" };
    const mod_t                 *of = Mods_Get( number );
    char                        letters[LETTERS + 1];

    if ( rows[i].kind == ROW_HEADING ) {
        Achieve_Letters( letters, sizeof( letters ), rows[i].of < 0 ? "The mod" : of->text->options[rows[i].of].heading );
        SetMenu_DrawHeading( letters, y );
        return;
    }
    Achieve_Letters( letters, sizeof( letters ), rows[i].kind == ROW_OPTION ? of->text->options[rows[i].of].name : names[rows[i].kind] );
    SetMenu_DrawText( LIST_X + 14, y, WHITE, rows[i].kind == ROW_ANEW && sure ? "Press again" : letters );
    if ( rows[i].kind == ROW_ON ) {
        DrawValue( y, of->isOn ? "On" : "Off", i == row );
    } else if ( rows[i].kind == ROW_OPTION ) {
        DrawValue( y, of->text->options[rows[i].of].values[of->chosen[rows[i].of]], i == row );
    }
}

static void HelpOfMod( char *to, int size )
{
    const mod_t *of = Mods_Get( number );
    const char  *disc = ModText_MissingDisc( of->text );

    if ( *of->content->wrong ) {
        snprintf( to, size, "It cannot be used: %s", of->content->wrong );
    } else if ( disc ) {
        snprintf( to, size, "It needs your own disc image of %.40s. See \"About it\".", disc );
    } else if ( Mods_AreGiven() ) {
        snprintf( to, size, "The command line sets these. A change here lasts until the next start." );
    } else if ( *of->content->note || *of->content->musicNote ) {
        snprintf( to, size, "%s", *of->content->note ? of->content->note : of->content->musicNote );
    } else if ( Mods_OverlapsWith( number ) >= 0 ) {
        snprintf( to, size, "It changes the same as another one that is on. See \"About it\"." );
    } else if ( of->isOn ) {
        snprintf( to, size, "Off: the game is as it is without it. What you chose here stays." );
    } else {
        snprintf( to, size, "It is off, and changes nothing. You can choose all the same." );
    }
}

static void HelpOfOption( char *to, int size )
{
    const mod_t         *of = Mods_Get( number );
    const modOption_t   *option = &of->text->options[rows[row].of];

    if ( *of->content->wrong && !restIn ) {
        snprintf( to, size, "With this choice it cannot be used: %s", of->content->wrong );
    } else if ( !SayMissing( rows[row].of, to, size ) ) {
        const char *when = !Content_IsAtOnce( of->text, rows[row].of ) ? "It works when the game begins anew."
                         : MusicOf( rows[row].of, -1 ) ? "You hear it at once." : "It counts from the next text on.";

        // the second line, where the maker has left it free, for when it works
        snprintf( to, size, "%s%s%s", option->help, *option->help && strlen( option->help ) <= HELP_LINE ? "\n" : "",
                  strlen( option->help ) > HELP_LINE ? "" : when );
    }
}

void ModPage_Draw( int frame )
{
    char    text[400], letters[400], *second;
    int     i;

    SetMenu_DrawWindow( LIST_X, LIST_Y, LIST_W, VISIBLE * ROW_H + 16 );
    SetMenu_DrawCursor( LIST_X + 8, LIST_Y + 10 + ( row - top ) * ROW_H, LIST_W - 16, frame );
    for ( i = top; i < rowCount && i < top + VISIBLE; i++ ) {
        DrawRow( i, LIST_Y + 11 + ( i - top ) * ROW_H );
    }
    if ( top > 0 ) {
        SetMenu_DrawArrow( LIST_X + LIST_W / 2, LIST_Y + 3, 1 );
    }
    if ( top + VISIBLE < rowCount ) {
        SetMenu_DrawArrow( LIST_X + LIST_W / 2, LIST_Y + VISIBLE * ROW_H + 9, 0 );
    }

    if ( *said ) {
        strcpy( text, said );
    } else if ( rows[row].kind == ROW_ON ) {
        HelpOfMod( text, sizeof( text ) );
    } else if ( rows[row].kind == ROW_OPTION ) {
        HelpOfOption( text, sizeof( text ) );
    } else {
        strcpy( text, rows[row].kind == ROW_ABOUT ? "What its maker says of it, and what it changes."
                    : rows[row].kind == ROW_ANEW ? "It goes to the choice of a save. What you have not saved is lost."
                    : rows[row].kind == ROW_BACK ? "To the other mods. What you changed is kept."
                                                 : "Where two mods change the same, the one further down in the list wins." );
    }
    SetMenu_DrawWindow( LIST_X, HELP_Y, LIST_W, 40 );
    second = strchr( text, '\n' );
    if ( second ) {
        *second++ = 0;
        Achieve_Letters( letters, sizeof( letters ), second );
        SetMenu_DrawText( LIST_X + 10, HELP_Y + 21, WHITE, letters );
    }
    Achieve_Letters( letters, sizeof( letters ), text );
    SetMenu_DrawLines( LIST_X + 10, HELP_Y + 8, second ? 1 : 2, HELP_LINE, letters );
}

// What the title bar has at its right. hasButton: with the picture of the one that does it
static void MakeRight( char *text, int size, int *hasButton )
{
    int state = PreviewState();

    *text = 0;
    *hasButton = 0;
    if ( state == PREVIEW_PLAYS || state == PREVIEW_OVER ) {
        snprintf( text, size, "stop" );
        *hasButton = 1;
    } else if ( state == PREVIEW_FAILED ) {
        snprintf( text, size, "It cannot be played" );
    } else if ( Made_Say( text, size ) || state == PREVIEW_WAITS ) {
        if ( !*text ) {
            snprintf( text, size, "One moment" );
        }
    } else if ( rows[row].kind == ROW_OPTION && MusicOf( rows[row].of, -1 ) ) {
        snprintf( text, size, "listen" );
        *hasButton = 1;
    }
}

int ModPage_TitleRoom( void )
{
    char    text[60];
    int     hasButton;

    MakeRight( text, sizeof( text ), &hasButton );
    return LETTERS - 2 - (int)strlen( text ) - ( hasButton ? ( SetMenu_SymbolWidth( SYMBOL_CROSS ) + 5 ) / MENU_LETTER_STEP : 0 );
}

void ModPage_DrawRight( void )
{
    char    text[60];
    int     hasButton, x;

    MakeRight( text, sizeof( text ), &hasButton );
    x = LIST_X + LIST_W - 14 - strlen( text ) * MENU_LETTER_STEP;
    SetMenu_DrawText( x, 12, WHITE, text );
    if ( hasButton ) {
        SetMenu_DrawSymbol( x - 2 - SetMenu_SymbolWidth( SYMBOL_CROSS ), 12, SYMBOL_CROSS );
    }
}
