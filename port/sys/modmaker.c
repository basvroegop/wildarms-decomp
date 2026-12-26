// modmaker.c -- for who makes a mod: --check-mods, --new-mod and --mod-music (port/MODDING.md)
//
//     wildarms --check-mods               what every mod in the folder is, and every mistake in its mod.txt with its line
//     wildarms --new-mod="My mod"         a new mod that works: a mod.txt that says how it goes on, and a sound of a few notes
//     wildarms --mod-music=MOD:FOLDER     all pieces that a mod.txt names, as WAV files, to listen to
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "port.h"
#include "loudness.h"
#include "modfiles.h"
#include "modmade.h"
#include "disc.h"
#include "mods.h"
#include "modwords.h"
#include "../include/state.h"

#define SCRIPT_TEXT     6                       // the command of a script that says something (reports/mapdata.md)
#define BOX_LINES       3                       // that the text box of the field shows
#define LONGEST_NAME    15                      // letters: "Pleasing Garden"
#define NEW_TUNE        "disc-M00-0"            // the title's: one hears it at once

/* ===== --check-mods ===== */

// The values that are not chosen may bring something that cannot be used too. How many cannot.
static int CheckValues( int number, const char *path )
{
    const mod_t *of = Mods_Get( number );
    const char  *leaf = strrchr( path, '/' ) + 1;
    int         wrong = 0, i, k;

    for ( i = 0; of->text && i < of->text->optionCount; i++ ) {
        const modOption_t *option = &of->text->options[i];

        for ( k = 0; k < option->count && !Content_IsAtOnce( of->text, i ); k++ ) {
            short       chosen[MOST_OPTIONS];
            content_t   *with;

            if ( k == of->chosen[i] ) {
                continue;
            }
            memcpy( chosen, of->chosen, sizeof( chosen ) );
            chosen[i] = k;
            with = Content_Load( path, leaf, of->text, chosen );
            if ( *with->wrong && strcmp( with->wrong, of->content->wrong ) ) {
                printf( "  with \"%s\" as \"%s\": %s\n", option->name, option->values[k], with->wrong );
                wrong++;
            }
            Content_Drop( with );
        }
    }
    return wrong;
}

// Everything on the disc that may have texts in it, with a 0 between the files. scripts: where the maps' begin and end
static unsigned char *ReadTexts( int *size, int scripts[2] )
{
    const discList_t    *list = Disc_Original();
    unsigned char       *all = NULL, *more;
    int                 at = 0, i, k;

    for ( i = 0; i < list->count; i++ ) {
        const discFile_t    *file = &list->files[i];
        int                 sectors = ( file->size + SECTOR_BYTES - 1 ) / SECTOR_BYTES;

        if ( strstr( file->name, ".STR" ) || strstr( file->name, ".IXA" ) || !( more = realloc( all, at + sectors * SECTOR_BYTES + 1 ) ) ) {
            continue;                           // films and speech
        }
        all = more;
        for ( k = 0; k < sectors; k++ ) {
            Disc_ReadOriginal( file->sector + k, all + at + k * SECTOR_BYTES );
        }
        if ( strstr( file->name, "CDSTG.BIN" ) ) {
            scripts[0] = at;
            scripts[1] = at + file->size;
        }
        at += file->size;
        all[at++] = 0;
    }
    *size = at;
    return all;
}

static int EightLetters( int code, int digit )
{
    return 8;                                   // the longest name that a player can give
}

// How often the game says the words of a mod, also those of what is not chosen: a number for each, for Words_CountOf. NULL: it has none.
static int *CountWords( const modText_t *of, unsigned char **all, int *size, int scripts[2] )
{
    content_t   every = { .words = calloc( of->lineCount + 1, sizeof( modWord_t ) ) }, *list = &every;
    int         *counts = NULL, i;

    for ( i = 0; every.words && i < of->lineCount; i++ ) {
        if ( of->lines[i].kind == MOD_WORD ) {
            every.words[every.wordCount++] = (modWord_t){ .from = (char *)of->lines[i].what, .to = (char *)of->lines[i].with };
        }
    }
    if ( every.wordCount && ( *all = ReadTexts( size, scripts ) ) ) {
        Words_SetForce( &list, 1 );
        counts = malloc( every.wordCount * sizeof( *counts ) );
        if ( counts ) {
            Words_Count( *all, *size - 1, counts );
        }
    }
    free( every.words );
    return counts;
}

// Whether the game says the words of a mod at all, and how the new ones fit.
static void CheckWords( const mod_t *mod )
{
    static wordsText_t  changed;
    STATE_OUT( "used at once", changed );
    content_t           *of = mod->content;
    unsigned char       *all = NULL;
    int                 size = 0, scripts[2] = { 0, 0 }, lines = 0, broken = 0, names = 0, i, next;
    int                 *counts = CountWords( mod->text, &all, &size, scripts );

    for ( i = 0; i < mod->text->lineCount; i++ ) {
        const modLine_t *line = &mod->text->lines[i];
        int             count;

        if ( line->kind != MOD_WORD || !counts ) {
            continue;
        }
        count = Words_CountOf( line->what, counts );
        if ( count ) {
            printf( "  \"%s\" becomes \"%s\": in %d place%s\n", line->what, line->with, count, count == 1 ? "" : "s" );
        } else {
            ModText_Fault( mod->text, line->line, 0, "the game never says \"%.60s\"", line->what );
        }
    }
    free( counts );
    if ( !all || !of->wordCount ) {
        Words_SetForce( NULL, 0 );
        free( all );
        return;
    }
    Words_SetForce( &of, 1 );
    for ( i = 0; i < size; i = next + 1 ) {
        int isScript = i >= scripts[0] && i < scripts[1];

        for ( next = i; all[next] && all[next] < 0xFD; next++ ) {
            if ( isScript && all[next] == SCRIPT_TEXT && ( all[next + 1] < '0' || all[next + 1] > '9' ) ) {
                i = next + 1;                   // the text begins here: as a code of a text it has a digit behind it
            }
        }
        if ( next - i < 2 || !Words_Change( all + i, isScript ? WORDS_ROOM : 0, BOX_LINES, EightLetters, NULL, &changed ) ) {
            continue;
        }
        lines += changed.moreLines > 0;
        broken += changed.broken;
        names += !isScript && next - i <= LONGEST_NAME + 1 && changed.length > LONGEST_NAME + 1;
    }
    Words_SetForce( NULL, 0 );
    free( all );
    if ( lines ) {
        printf( "  %d text%s one line more or several, and the game waits for the button there once more\n", lines, lines == 1 ? " gets" : "s get" );
    }
    if ( broken ) {
        printf( "  a word is longer than a line of the text box, which has room for %d letters: it is broken in the middle\n", WORDS_ROOM );
    }
    if ( names ) {
        printf( "  %d name%s longer than %d letters, the most that the game's own have: in a menu it may run into what stands beside it\n", names,
                names == 1 ? " gets" : "s get", LONGEST_NAME );
    }
}

static void PrintPiece( const musicPiece_t *of )
{
    printf( "  %s: ", of->name );
    if ( of->path ) {
        printf( "%s, %.1f s", strrchr( of->path, '/' ) + 1, (double)of->frames / of->rate );
        if ( of->repeats ) {
            printf( ", repeats from %.3f to %.3f", (double)of->from / of->rate, (double)of->to / of->rate );
        }
    } else {
        printf( "made of another disc" );
    }
    printf( of->made ? ", loudness %d of what makes it as loud as this game's\n" : ", loudness %d\n", of->loudness );
}

int Mods_Print( void )
{
    int count = Mods_Scan(), i, k, wrong = 0;

    for ( i = 0; i < count; i++ ) {
        const mod_t         *mod = Mods_Get( i );
        const content_t     *of;
        const modText_t     *text;
        char                path[PATH_MAX];
        int                 cannot;

        Mods_Look( i );
        of = mod->content;
        text = mod->text;
        cannot = *of->wrong != 0;
        printf( "%s\n", mod->name );
        if ( text ) {
            printf( "  \"%s\"%s%s%s%s, %d option%s\n", *text->name ? text->name : mod->name, *text->version ? " " : "", text->version, *text->author ? " by " : "",
                    text->author, text->optionCount, text->optionCount == 1 ? "" : "s" );
        }
        printf( "  %s, %u bytes, sum %08X%s\n", *of->kind ? of->kind : "not a mod", of->changed, of->sum, of->isWhole ? ", works only alone" : "" );
        for ( k = 0; k < of->musicCount; k++ ) {
            PrintPiece( &of->music[k] );
        }
        snprintf( path, sizeof( path ), "%s/%s", Mods_Folder(), mod->name );
        if ( text && *of->wrong ) {
            Content_LoadAtOnce( mod->content, path, mod->text, mod->chosen );        // for its mistakes, which nobody has looked for then
        }
        if ( text && !ModText_FirstFault( text, 1 ) ) {
            cannot |= CheckValues( i, path ) > 0;
        }
        if ( text ) {
            CheckWords( mod );
        }
        for ( k = 0; text && k < text->faultCount; k++ ) {
            printf( "  " MOD_TEXT ", line %d: %s%s\n", text->faults[k].line, text->faults[k].text, text->faults[k].isFatal ? "" : " (the rest works)" );
        }
        for ( k = 0; text && k < text->discCount; k++ ) {
            if ( text->discs[k].image ) {
                printf( "  %s: %s\n", text->discs[k].title, text->discs[k].image );
            } else {
                printf( "  %s is not there: a disc image that starts %s\n", text->discs[k].title, text->discs[k].boot );
            }
        }
        if ( !*of->wrong && *of->musicNote && !text ) {
            printf( "  %s\n", of->musicNote );
        }
        if ( *of->about ) {
            printf( "  \"%s\"\n", of->about );
        }
        if ( *of->wrong || *of->note ) {
            printf( "  %s%s\n", *of->wrong ? "cannot be used: " : "", *of->wrong ? of->wrong : of->note );
        }
        wrong += cannot;
    }
    printf( "%d mods in %s, %d of them cannot be used\n", count, *Mods_Folder() ? Mods_Folder() : "no folder", wrong );
    return wrong;
}

/* ===== --new-mod ===== */

static char newName[100];
static char musicOf[200], musicTo[PATH_MAX - 200];
STATE_OUT( "of the command line", newName, musicOf, musicTo );

int ModMaker_ChooseNew( const char *name )
{
    if ( !*name || *name == '.' || strlen( name ) >= sizeof( newName ) || strpbrk( name, "/\\:*?\"<>|\r\n;=" ) ) {
        return 0;
    }
    strcpy( newName, name );
    return 1;
}

static const char newText[] =
    "# This is a mod for " GAME_TITLE ", and it works as it is: start the game, and at the title you hear a few notes in place of the game's own music.\n"
    "# Everything that can stand here is in MODDING.md. Lines that begin with # are for you alone. wildarms --check-mods says what is wrong in here.\n"
    "\n"
    "name    %s\n"
    "author  \n"
    "version 1.0\n"
    "about   What this mod does, in a line or two.\n"
    "\n"
    "# Something to choose on the page of the mod: music for one piece of the game. wildarms --list-music tells the names of all pieces.\n"
    "option  Title music\n"
    "help    A few notes, made by a small program.\n"
    "for     " NEW_TUNE "\n"
    "value   This game's\n"
    "value   A few notes = music/notes.wav ; from 0 ; loudness auto\n"
    "default A few notes\n"
    "\n"
    "# More that a mod can have. Take the # away, and put the files where the line says.\n"
    "#\n"
    "# Another word in the game's texts:\n"
    "# text    \"Heal Berry\" = \"Healing Berry\"\n"
    "#\n"
    "# Files of the disc, or patches for them, that always count: put them beside this file, under their names on the disc, such as CDSTG.BIN or CDSTG.BIN.ips.\n"
    "#\n"
    "# The same, as something to switch on and off: the files are in the folder \"harder\".\n"
    "# switch  Harder battles\n"
    "#   use   harder\n"
    "#\n"
    "# The same with more than on and off, under a title of its own:\n"
    "# heading Monsters\n"
    "# option  Their strength\n"
    "# value   As ever\n"
    "# value   Strong\n"
    "#   use   strong\n"
    "# value   Very strong\n"
    "#   use   very strong\n";

#define NOTE_RATE       22050
#define NOTE_FRAMES     ( NOTE_RATE / 4 )
#define NOTES           16

// Four bars of broken chords, of nobody's.
static int WriteNotes( const char *path )
{
    static const signed char    notes[NOTES] = { 0, 7, 12, 16, 9, 12, 16, 21, 5, 9, 12, 17, 7, 11, 14, 19 };
    short                       *sound = calloc( NOTES * NOTE_FRAMES, 2 * sizeof( *sound ) );
    double                      heard = 0;
    int                         i, done;

    for ( i = 0; sound && i < NOTES * NOTE_FRAMES; i++ ) {
        double  along = (double)( i % NOTE_FRAMES ) / NOTE_FRAMES, hertz = 220 * pow( 2, notes[i / NOTE_FRAMES] / 12.0 );
        double  loud = ( along < 0.02 ? along / 0.02 : 1 ) * exp( -3 * along ) * ( along > 0.95 ? ( 1 - along ) / 0.05 : 1 );

        heard += 2 * M_PI * hertz / NOTE_RATE;
        sound[i * 2] = sound[i * 2 + 1] = 9000 * loud * ( sin( heard ) + sin( 2 * heard ) / 4 );
    }
    done = sound && Made_WriteWav( path, sound, NOTES * NOTE_FRAMES, NOTE_RATE, 0, 0 );
    free( sound );
    return done;
}

int ModMaker_WriteNew( void )
{
    char        path[PATH_MAX], file[PATH_MAX + 20];
    struct stat st;
    FILE        *to;
    int         done;

    snprintf( path, sizeof( path ), "%s/%s", Mods_Folder(), newName );
    if ( !*Mods_Folder() || !stat( path, &st ) ) {
        printf( *Mods_Folder() ? "There is a \"%s\" already in %s\n" : "There is no folder for \"%s\"%s\n", newName, Mods_Folder() );
        return 1;
    }
    snprintf( file, sizeof( file ), "%s/music/notes.wav", path );
    Package_MakeFolders( file );
    done = WriteNotes( file );
    snprintf( file, sizeof( file ), "%s/" MOD_TEXT, path );
    to = done ? fopen( file, "w" ) : NULL;
    if ( to ) {
        fprintf( to, newText, newName );
        done = !fclose( to );
    }
    if ( !to || !done ) {
        printf( "%s cannot be written: %s\n", file, strerror( errno ) );
        return 1;
    }
    printf( "A new mod is in %s\nIts " MOD_TEXT " says how it goes on. It is on when the game starts the next time.\n", path );
    return 0;
}

int ModMaker_WantsNew( void )
{
    return *newName != 0;
}

/* ===== --mod-music ===== */

int ModMusic_Choose( const char *text )
{
    const char *colon = strchr( text, ':' );

    if ( !colon || colon == text || !colon[1] || colon - text >= (int)sizeof( musicOf ) || strlen( colon + 1 ) >= sizeof( musicTo ) ) {
        return 0;
    }
    snprintf( musicOf, sizeof( musicOf ), "%.*s", (int)( colon - text ), text );
    strcpy( musicTo, colon + 1 );
    return 1;
}

int ModMusic_On( void )
{
    return *musicOf != 0;
}

static int CopyWav( const char *from, const char *to )
{
    static char some[65536];
    STATE_OUT( "used at once", some );
    FILE        *in = fopen( from, "rb" ), *out = in ? fopen( to, "wb" ) : NULL;
    size_t      n;
    int         done = out != NULL;

    while ( done && ( n = fread( some, 1, sizeof( some ), in ) ) > 0 ) {
        done = fwrite( some, 1, n, out ) == n;
    }
    done = out && !fclose( out ) && done;
    if ( in ) {
        fclose( in );
    }
    return done;
}

// The option and value that a piece is chosen by, for the list.
static void SayUses( FILE *list, const modText_t *text, const char *piece )
{
    int i;

    for ( i = 0; i < text->lineCount; i++ ) {
        const modLine_t *line = &text->lines[i];

        if ( line->kind == MOD_MUSIC && !strcasecmp( line->what, piece ) ) {
            fprintf( list, "    for %s", line->tunes );
            if ( line->option >= 0 ) {
                fprintf( list, " (%s: %s)", text->options[line->option].name, text->options[line->option].values[line->value] );
            }
            fprintf( list, "\n" );
        }
    }
}

int ModMusic_Run( void )
{
    char        path[PATH_MAX], name[100], why[200];
    FILE        *list;
    mod_t       *of = NULL;
    int         count = Mods_Scan(), written = 0, i;
    size_t      k;

    for ( i = 0; i < count && !of; i++ ) {
        Mods_Look( i );
        Mods_NameFor( Mods_Get( i ), name, sizeof( name ) );
        of = !strcasecmp( name, musicOf ) || !strcmp( Mods_Get( i )->name, musicOf ) ? Mods_Get( i ) : NULL;
    }
    if ( !of || !of->text || ModText_FirstFault( of->text, 1 ) ) {
        printf( !of ? "There is no mod \"%s\" in %s\n" : "The " MOD_TEXT " of \"%s\" is not there or has mistakes: --check-mods says which (%s)\n", musicOf, Mods_Folder() );
        return 1;
    }
    snprintf( path, sizeof( path ), "%s/list.txt", musicTo );
    Package_MakeFolders( path );
    list = fopen( path, "w" );
    if ( !list ) {
        printf( "%s cannot be written: %s\n", path, strerror( errno ) );
        return 1;
    }
    fprintf( list, "# The pieces of \"%s\": how long, what repeats (seconds), how loud (LUFS, port/sys/loudness.h), and what it plays for\n", musicOf );
    for ( i = 0; i < of->text->pieceCount; i++ ) {
        const modPiece_t    *piece = &of->text->pieces[i];
        made_t              *made = piece->disc < 0 || piece->isWrong ? NULL : Made_Piece( of->text, piece );
        const madeSound_t   *sound;

        if ( piece->disc < 0 ) {
            continue;                           // the maker has that file
        }
        if ( !made ) {
            printf( "%s: %s\n", piece->name, piece->isWrong ? "its line has a mistake" : "its disc image is not there" );
            continue;
        }
        Made_Await( made );
        sound = Made_Sound( made );
        if ( !sound ) {
            Made_Why( made, why, sizeof( why ) );
            printf( "%s\n", why );
            fprintf( list, "\n%s\n    %s\n", piece->name, why );
            continue;
        }
        snprintf( name, sizeof( name ), "%.80s", piece->name );
        for ( k = 0; name[k]; k++ ) {
            name[k] = strchr( "/\\:*?\"<>|", name[k] ) ? '_' : name[k];
        }
        snprintf( path, sizeof( path ), "%s/%s.wav", musicTo, name );
        if ( !CopyWav( sound->file, path ) ) {
            printf( "%s cannot be written: %s\n", path, strerror( errno ) );
            break;
        }
        fprintf( list, "\n%s\n    %.3f s", piece->name, (double)sound->frames / SOUND_RATE );
        if ( sound->to ) {
            fprintf( list, ", repeats from %.3f to %.3f", (double)sound->from / SOUND_RATE, (double)sound->to / SOUND_RATE );
        }
        fprintf( list, ", %.1f LUFS\n", sound->level );
        SayUses( list, of->text, piece->name );
        fflush( list );
        printf( "%s: %.1f s\n", piece->name, (double)sound->frames / SOUND_RATE );
        fflush( stdout );
        written++;
    }
    fclose( list );
    Made_Stop();
    printf( "%d of %d pieces are in %s, and list.txt says what each is\n", written, of->text->pieceCount, musicTo );
    return written == 0;
}
