// modcontent.c -- what is in a mod: from a patch, a file or a folder to a list of the bytes of the disc that are others
//
// Whatever a mod is made of, in the end it is a layer over the raw disc image (layer.h). The readers of the patches give theirs by places in what the
// patch is for: the image, or one file of the disc. That is then spread over the file's sectors here.
//
// Everything is compared with the disc once, and only bytes that are really others are kept. So two mods that each bring the whole of a large file
// can be used together as long as they change other parts of it. What a patch does to a sector's first 16 bytes and to its check bytes at the end is
// left out: nothing here reads them. But they say something: a patch that writes check bytes that do not belong to the data was not made for this disc.
#define _GNU_SOURCE
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "port.h"
#include "achieve.h"
#include "disc.h"
#include "modfiles.h"
#include "modimage.h"
#include "mods.h"

#define MOST_COMPARED       200000000           // bytes that a mod brings: more are taken as they are
#define MANY_PIECES         ( MOST_PIECES / 2 ) // from then on a sector's bytes are not told apart any more
#define DEEPEST             3                   // folders in a folder that is a mod
#define FORM_AT             18                  // in a raw sector: what kind it is
#define FORM_2              0x20                // with more data, and no check bytes but four
#define DATA_END            2072                // of an ordinary sector
#define DATA_END_2          2348

static const unsigned char  syncBytes[12] = { 0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0 };

int Content_Refuse( content_t *of, const char *format, ... )
{
    va_list args;

    if ( !*of->wrong ) {
        va_start( args, format );
        vsnprintf( of->wrong, sizeof( of->wrong ), format, args );
        va_end( args );
    }
    return 0;
}

static int NoRoom( content_t *of )
{
    return Content_Refuse( of, "It changes too much: there is no room for all of it in memory." );
}

static int NoRead( content_t *of )
{
    return Content_Refuse( of, "It cannot be read: %s", *ModFile_Why() ? ModFile_Why() : errno ? strerror( errno ) : "the file ends too early" );
}

// How much more of it may be in memory.
static unsigned RoomLeft( const content_t *of )
{
    unsigned    used = 0;
    int         i;

    for ( i = 0; i < of->layer.storeCount; i++ ) {
        used += of->layer.stores[i].fd < 0 ? of->layer.stores[i].size : 0;
    }
    return used < MOST_UNPACKED ? MOST_UNPACKED - used : 0;
}

/* ===== What a file is ===== */

// "CDSTG.BIN" of "\\BIN\\CDSTG.BIN;1"
static const char *LeafOf( const char *file )
{
    static char leaf[64];

    snprintf( leaf, sizeof( leaf ), "%s", strrchr( file, '\\' ) + 1 );
    leaf[strcspn( leaf, ";" )] = 0;
    return leaf;
}

// The number of the disc's file with this name, or -1.
static int DiscFile( const char *name )
{
    const discList_t    *disc = Disc_Original();
    char                plain[256];
    int                 i;

    snprintf( plain, sizeof( plain ), "%s", name );
    plain[strcspn( plain, ";" )] = 0;
    for ( i = 0; i < disc->count && strcasecmp( LeafOf( disc->files[i].name ), plain ); i++ ) {
    }
    return i < disc->count ? i : -1;
}

typedef enum { FILE_OTHER, FILE_PPF, FILE_IPS, FILE_VCDIFF, FILE_PACKED, FILE_UNKNOWN_PATCH } fileKind_t;

static fileKind_t FileKind( const store_t *file, const char *name )
{
    static const struct { const char *mark; int length; fileKind_t kind; } marks[] = {
        { "PPF", 3, FILE_PPF }, { "PATCH", 5, FILE_IPS }, { "\xD6\xC3\xC4", 3, FILE_VCDIFF }, { "PK\3\4", 4, FILE_PACKED },
        { "7z\xBC\xAF\x27\x1C", 6, FILE_PACKED }, { "Rar!", 4, FILE_PACKED }, { "%XDELTA%", 8, FILE_UNKNOWN_PATCH }, { "%XDZ", 4, FILE_UNKNOWN_PATCH },
        { "BSDIFF4", 7, FILE_UNKNOWN_PATCH }, { "BPS1", 4, FILE_UNKNOWN_PATCH }, { "UPS1", 4, FILE_UNKNOWN_PATCH }
    };
    static const struct { const char *end; fileKind_t kind; } ends[] = {
        { ".ppf", FILE_PPF }, { ".ips", FILE_IPS }, { ".xdelta", FILE_VCDIFF }, { ".xdelta3", FILE_VCDIFF }, { ".xd3", FILE_VCDIFF },
        { ".vcdiff", FILE_VCDIFF }, { ".zip", FILE_PACKED }, { ".7z", FILE_PACKED }, { ".rar", FILE_PACKED }, { ".bps", FILE_UNKNOWN_PATCH },
        { ".ups", FILE_UNKNOWN_PATCH }, { ".bsdiff", FILE_UNKNOWN_PATCH }
    };
    char        head[8] = "";
    const char  *end = strrchr( name, '.' );
    unsigned    i;

    Store_Read( file, 0, head, file->size < sizeof( head ) ? file->size : sizeof( head ) );
    for ( i = 0; i < sizeof( marks ) / sizeof( marks[0] ); i++ ) {
        if ( !memcmp( head, marks[i].mark, marks[i].length ) ) {
            return marks[i].kind;
        }
    }
    for ( i = 0; end && i < sizeof( ends ) / sizeof( ends[0] ); i++ ) {
        if ( !strcasecmp( end, ends[i].end ) ) {
            return ends[i].kind;
        }
    }
    return FILE_OTHER;
}

// The file of the disc that a patch is for, by its own name ("WILDARMS.EXE.ips") or by what it says; -1: the whole disc.
static int PatchedFile( const store_t *file, fileKind_t kind, const char *name )
{
    char    of[256];
    int     number;

    snprintf( of, sizeof( of ), "%s", name );
    if ( strrchr( of, '.' ) ) {
        *strrchr( of, '.' ) = 0;
    }
    number = DiscFile( of );
    return number < 0 && kind == FILE_VCDIFF && Vcdiff_Names( file, of, sizeof( of ) ) ? DiscFile( of ) : number;
}

/* ===== Folders ===== */

// By its name and its first bytes: a packed one is not unpacked for this.
static int KindOfFile( const char *path, const char *name )
{
    unsigned char   head[4096];
    store_t         start = { .fd = -1, .bytes = head };
    fileKind_t      is;

    if ( DiscFile( name ) >= 0 ) {
        return MOD_FILE;
    }
    start.size = ModFile_Head( path, head, sizeof( head ) );
    is = FileKind( &start, name );
    return is == FILE_OTHER ? NO_MOD : is == FILE_PACKED || is == FILE_UNKNOWN_PATCH ? MOD_UNREADABLE
           : PatchedFile( &start, is, name ) >= 0 ? MOD_FOR_FILE : MOD_FOR_DISC;
}

static int FolderHasParts( const char *path, int depth )
{
    found_t *list;
    int     count, i, has = Music_IsFolder( strrchr( path, '/' ) ? strrchr( path, '/' ) + 1 : path ) && Music_FolderHasAny( path );

    if ( has ) {
        return 1;
    }
    count = Folder_List( path, &list );
    for ( i = 0; i < count && !has; i++ ) {
        int kind = list[i].isFolder ? NO_MOD : KindOfFile( list[i].path, list[i].name );

        has = list[i].isFolder ? depth < DEEPEST && FolderHasParts( list[i].path, depth + 1 ) : kind == MOD_FILE || kind == MOD_FOR_FILE;
    }
    free( list );
    return has;
}

int Content_KindOf( const char *path, const char *name )
{
    char    root[PATH_MAX], text[PATH_MAX + 16];
    int     is = ModPath_Is( path );

    if ( is == PATH_FILE ) {
        return KindOfFile( path, name );
    }
    if ( is == PATH_NOTHING ) {
        return NO_MOD;
    }
    ModPath_Root( path, root );
    snprintf( text, sizeof( text ), "%s/" MOD_TEXT, root );
    if ( ModPath_Is( text ) == PATH_FILE || FolderHasParts( root, 1 ) ) {
        return MOD_FOLDER;
    }
    // a zip is listed whatever is in it, or the player would look for it in vain; but not the image of a disc that another one wants
    return is == PATH_ZIP && !ModImage_IsIn( path ) ? MOD_FOLDER : NO_MOD;
}

/* ===== From a part to the whole ===== */

// Takes over what a part has: its pieces, by places in the raw image, win over those that are there.
static int TakeOver( content_t *to, layer_t *part )
{
    store_t     *more = realloc( to->layer.stores, ( to->layer.storeCount + part->storeCount + 1 ) * sizeof( *more ) );
    unsigned    i;

    if ( !more || to->layer.storeCount + part->storeCount > 0xFFFF ) {
        to->layer.stores = more ? more : to->layer.stores;
        return NoRoom( to );
    }
    memcpy( &more[to->layer.storeCount], part->stores, part->storeCount * sizeof( *more ) );
    for ( i = 0; i < part->pieces.count; i++ ) {
        part->pieces.list[i].store += to->layer.storeCount;
    }
    to->layer.stores = more;
    to->layer.storeCount += part->storeCount;
    part->storeCount = 0;
    Pieces_Overlay( &to->layer.pieces, &part->pieces );
    Layer_Free( part );
    return !to->layer.pieces.isFull || NoRoom( to );
}

static unsigned Sectors( unsigned bytes )
{
    return ( bytes + DATA_BYTES - 1 ) / DATA_BYTES;
}

// The sector where a file with this size now begins; it is noted when something of it is new.
static int PlaceFor( content_t *of, int file, unsigned size )
{
    const discFile_t    *old = &Disc_Original()->files[file];
    int                 isLonger = Sectors( size ) > Sectors( old->size );
    unsigned            end = Disc_ImageSize() / RAW_BYTES;
    moved_t             *more, *to;

    if ( size == (unsigned)old->size ) {
        return old->sector;
    }
    if ( isLonger && ( of->added + Sectors( size ) ) > 0x7FFF0000 / RAW_BYTES - end ) {
        NoRoom( of );
        return -1;
    }
    more = realloc( of->moved, ( of->movedCount + 1 ) * sizeof( *more ) );
    if ( !more ) {
        NoRoom( of );
        return -1;
    }
    of->moved = more;
    to = &more[of->movedCount++];
    to->file = file;
    to->size = size;
    to->sector = isLonger ? (int)of->added : -1;
    of->added += isLonger ? Sectors( size ) : 0;
    return isLonger ? (int)end + to->sector : old->sector;
}

// A piece of a file, over the sectors that the file has now. From the disc: from the sectors that it had.
static void Spread( pieces_t *to, int sector, unsigned at, unsigned size, const piece_t *of, unsigned from, int oldSector )
{
    while ( size ) {
        unsigned n = size < DATA_BYTES - at % DATA_BYTES ? size : DATA_BYTES - at % DATA_BYTES, place = from;

        if ( of->kind == FROM_DISC ) {
            n = n < DATA_BYTES - from % DATA_BYTES ? n : DATA_BYTES - from % DATA_BYTES;
            place = ( oldSector + from / DATA_BYTES ) * RAW_BYTES + RAW_HEAD + from % DATA_BYTES;
        }
        Pieces_Add( to, ( sector + at / DATA_BYTES ) * RAW_BYTES + RAW_HEAD + at % DATA_BYTES, n, of->kind, of->store, place );
        at += n;
        size -= n;
        from += of->kind == FROM_BYTE ? 0 : n;
    }
}

// From places in a file to places in the image. size: the file's new one.
static int OnDisc( content_t *of, int file, layer_t *part, unsigned size )
{
    const discFile_t    *old = &Disc_Original()->files[file];
    int                 sector = PlaceFor( of, file, size );
    pieces_t            spread = {};
    unsigned            i, at = 0, isMoved = sector != old->sector, kept = size < (unsigned)old->size ? size : (unsigned)old->size;
    piece_t             same = { .kind = FROM_DISC };

    if ( sector < 0 ) {
        return 0;
    }
    for ( i = 0; i <= part->pieces.count && at < size; i++ ) {
        const piece_t   *p = i < part->pieces.count ? &part->pieces.list[i] : NULL;
        unsigned        next = p && p->at < size ? p->at : size, n;

        if ( isMoved && at < next && at < kept ) {
            Spread( &spread, sector, at, ( next < kept ? next : kept ) - at, &same, at, old->sector );
        }
        at = next;
        if ( p && at < size ) {
            n = p->size < size - at ? p->size : size - at;
            Spread( &spread, sector, at, n, p, p->from, old->sector );
            at += n;
        }
    }
    Pieces_Free( &part->pieces );
    part->pieces = spread;
    return !spread.isFull || NoRoom( of );
}

/* ===== Patches ===== */

static void Tidy( char *to, int size, const char *text )
{
    char    letters[400], *from = letters, *end = to;

    Achieve_Letters( letters, sizeof( letters ), text );
    for ( ; *from && end - to < size - 1; from++ ) {
        if ( *from != ' ' || ( end > to && end[-1] != ' ' ) ) {
            *end++ = *from;
        }
    }
    while ( end > to && end[-1] == ' ' ) {
        end--;
    }
    *end = 0;
}

static int LoadPatch( content_t *to, const char *path, const char *name )
{
    patch_t     *patch = calloc( 1, sizeof( *patch ) );
    fileKind_t  kind;
    int         file, done = 0;

    if ( !patch ) {
        return NoRoom( to );
    }
    patch->store = ModFile_AddTo( &patch->layer, path, RoomLeft( to ) );
    if ( patch->store < 0 ) {
        NoRead( to );
        free( patch );
        return 0;
    }
    kind = FileKind( patch->layer.stores, name );
    if ( kind == FILE_PACKED ) {
        Content_Refuse( to, "It is packed in a way that cannot be read here. Unpack it, or pack it as a .zip." );
    } else if ( kind == FILE_UNKNOWN_PATCH || kind == FILE_OTHER ) {
        Content_Refuse( to, "This kind of patch cannot be read here. PPF, IPS and xdelta (version 3) can." );
    } else {
        file = PatchedFile( patch->layer.stores, kind, name );
        patch->space.sector = file < 0 ? -1 : Disc_Original()->files[file].sector;
        patch->space.size = file < 0 ? Disc_ImageSize() : (unsigned)Disc_Original()->files[file].size;
        errno = 0;
        done = kind == FILE_PPF ? Ppf_Read( patch ) : kind == FILE_IPS ? Ips_Read( patch ) : Vcdiff_Read( patch );
        if ( !done ) {
            Content_Refuse( to, "%s", patch->wrong );
        }
        if ( done ) {
            Pieces_Settle( &patch->layer.pieces );
            done = !patch->layer.pieces.isFull || NoRoom( to );
        }
        if ( done && file >= 0 ) {
            done = OnDisc( to, file, &patch->layer, patch->newSize ? patch->newSize : patch->space.size );
        }
        done = done && TakeOver( to, &patch->layer );
        if ( !*to->about ) {
            Tidy( to->about, sizeof( to->about ), patch->about );
        }
        if ( !*to->kind ) {
            snprintf( to->kind, sizeof( to->kind ), "%s", kind == FILE_IPS ? "IPS" : kind == FILE_VCDIFF ? "xdelta" : "PPF" );
        }
    }
    Layer_Free( &patch->layer );
    free( patch );
    return done;
}

/* ===== Whole files ===== */

// Whether a file of the disc has sectors with more than 2048 bytes: sound or film.
static int IsStream( const discFile_t *file )
{
    unsigned char   form = 0;
    unsigned        i;

    for ( i = 0; i < 32 && i < Sectors( file->size ) && !( form & FORM_2 ); i++ ) {
        Disc_ReadImage( ( file->sector + i ) * RAW_BYTES + FORM_AT, &form, 1 );
    }
    return form & FORM_2;
}

static int LoadFile( content_t *to, const char *path, int file )
{
    const discFile_t    *old = &Disc_Original()->files[file];
    layer_t             part = {};
    unsigned char       head[12] = { 1 };
    unsigned            size, count, i;
    int                 sector, done = 0;

    if ( ModFile_AddTo( &part, path, RoomLeft( to ) ) < 0 ) {
        return NoRead( to );
    }
    size = part.stores->size;
    if ( size >= RAW_BYTES ) {
        Store_Read( part.stores, 0, head, sizeof( head ) );
    }
    if ( !size ) {
        Content_Refuse( to, "%s is empty.", LeafOf( old->name ) );
    } else if ( size % RAW_BYTES == 0 && !memcmp( head, syncBytes, sizeof( syncBytes ) ) ) {
        sector = PlaceFor( to, file, size / RAW_BYTES * DATA_BYTES );
        done = sector >= 0;
        if ( done ) {
            Pieces_Add( &part.pieces, sector * RAW_BYTES, size, FROM_STORE, 0, 0 );
        }
    } else if ( IsStream( old ) ) {
        count = size / ( RAW_BYTES - 16 );
        if ( size % ( RAW_BYTES - 16 ) ) {
            Content_Refuse( to, "%s has sound or film in it: that has to be a copy with 2352 or 2336 bytes a sector.", LeafOf( old->name ) );
        } else {
            sector = PlaceFor( to, file, count * DATA_BYTES );
            done = sector >= 0;
            for ( i = 0; i < count && done; i++ ) {
                Pieces_Add( &part.pieces, ( sector + i ) * RAW_BYTES + 16, RAW_BYTES - 16, FROM_STORE, 0, i * ( RAW_BYTES - 16 ) );
            }
        }
    } else {
        Pieces_Add( &part.pieces, 0, size, FROM_STORE, 0, 0 );
        done = OnDisc( to, file, &part, size );
    }
    done = done && TakeOver( to, &part );
    Layer_Free( &part );
    return done;
}

/* ===== A folder, or a .zip ===== */

static void DropAtOnce( content_t *of )
{
    while ( of->musicCount ) {
        free( of->music[--of->musicCount].path );
    }
    free( of->music );
    of->music = NULL;
    while ( of->wordCount ) {
        free( of->words[--of->wordCount].from );
        free( of->words[of->wordCount].to );
    }
    free( of->words );
    of->words = NULL;
}

// The later of two lines about the same word wins.
static void AddWord( content_t *to, const modLine_t *line )
{
    modWord_t   *more = realloc( to->words, ( to->wordCount + 1 ) * sizeof( *more ) );
    int         i;

    if ( !more ) {
        return;
    }
    to->words = more;
    for ( i = 0; i < to->wordCount && strcasecmp( more[i].from, line->what ); i++ ) {
    }
    if ( i < to->wordCount ) {
        free( more[i].from );
        free( more[i].to );
    } else {
        to->wordCount++;
    }
    more[i].from = strdup( line->what );
    more[i].to = strdup( line->with );
    if ( !more[i].from || !more[i].to ) {
        Port_Stop( "no memory for a mod" );
    }
}

typedef struct {
    content_t       *to;
    const char      *root;                      // where the mod begins
    const modText_t *text;                      // or NULL
    const char      *within;                    // the folder of a "use", from the root
    int             wholeCount;                 // patches for the whole disc that lie about
    char            whole[PATH_MAX];            // the first of them
} walk_t;

// What mod.txt names counts only where it does so.
static int IsNamed( const walk_t *w, const char *path )
{
    size_t length = strlen( w->root );

    return w->text && strlen( path ) > length && ModText_NamesFile( w->text, path + length + 1, w->within );
}

static int LoadParts( walk_t *w, const char *path, int depth )
{
    found_t *list;
    int     count = Folder_List( path, &list ), i, done = count >= 0 || NoRead( w->to );

    for ( i = 0; i < count && done; i++ ) {
        int kind = list[i].isFolder ? MOD_FOLDER : KindOfFile( list[i].path, list[i].name );

        if ( IsNamed( w, list[i].path ) ) {
            continue;
        }
        if ( kind == MOD_FOLDER && depth < DEEPEST ) {
            done = LoadParts( w, list[i].path, depth + 1 );
        } else if ( kind == MOD_FILE ) {
            done = LoadFile( w->to, list[i].path, DiscFile( list[i].name ) );
        } else if ( kind == MOD_FOR_FILE ) {
            done = LoadPatch( w->to, list[i].path, list[i].name );
        } else if ( kind == MOD_FOR_DISC && !w->wholeCount++ ) {
            strcpy( w->whole, list[i].path );
        }
    }
    free( list );
    return done;
}

static void LoadSounds( walk_t *w, const char *path, int depth )
{
    found_t *list;
    int     count, i;

    if ( Music_IsFolder( strrchr( path, '/' ) ? strrchr( path, '/' ) + 1 : path ) ) {
        Music_LoadFolder( w->to, path, w->text, w->root, w->within );
        return;
    }
    count = depth < DEEPEST ? Folder_List( path, &list ) : -1;
    for ( i = 0; i < count; i++ ) {
        if ( list[i].isFolder && !IsNamed( w, list[i].path ) ) {
            LoadSounds( w, list[i].path, depth + 1 );
        }
    }
    if ( count >= 0 ) {
        free( list );
    }
}

static const char *LeafOfPath( const char *path )
{
    return strrchr( path, '/' ) ? strrchr( path, '/' ) + 1 : path;
}

// Whether a line of mod.txt counts now.
static int Counts( const modLine_t *line, const short *chosen )
{
    return line->option < 0 || chosen[line->option] == line->value;
}

int Content_IsAtOnce( const modText_t *text, int option )
{
    int i;

    for ( i = 0; i < text->lineCount && ( text->lines[i].option != option || text->lines[i].kind != MOD_USE ); i++ ) {
    }
    return i == text->lineCount;
}

static int LoadUsed( walk_t *w, modText_t *text, const modLine_t *line )
{
    char    path[PATH_MAX];
    int     is = ModPath_In( w->root, line->what, path ), kind;

    if ( is == PATH_FOLDER ) {
        w->within = path + strlen( w->root ) + 1;
        return LoadParts( w, path, 1 );
    }
    kind = is == PATH_FILE ? KindOfFile( path, LeafOfPath( path ) ) : NO_MOD;
    if ( kind == MOD_FILE ) {
        return LoadFile( w->to, path, DiscFile( LeafOfPath( path ) ) );
    }
    if ( kind == MOD_FOR_FILE || kind == MOD_FOR_DISC || kind == MOD_UNREADABLE ) {
        return LoadPatch( w->to, path, LeafOfPath( path ) );
    }
    ModText_Fault( text, line->line, 1, "\"%.40s\" is neither a folder nor a patch, and the disc has no file of this name", line->what );
    return 0;
}

static int RefuseByText( content_t *of, const modText_t *text )
{
    const modFault_t *fault = ModText_FirstFault( text, 1 );

    return fault ? Content_Refuse( of, MOD_TEXT ", line %d: %s", fault->line, fault->text ) : 1;
}

static int LoadFolder( content_t *to, const char *path, modText_t *text, const short *chosen )
{
    walk_t  w = { .to = to, .root = path, .text = text, .within = "" };
    char    found[PATH_MAX];
    int     i, done;

    for ( i = 0; text && i < text->lineCount; i++ ) {       // of the ones that are not chosen as well: a mistake there is one too
        if ( text->lines[i].kind == MOD_USE && !ModPath_In( path, text->lines[i].what, found ) ) {
            ModText_Fault( text, text->lines[i].line, 1, "there is no \"%.60s\" in the mod", text->lines[i].what );
        }
    }
    if ( text && !RefuseByText( to, text ) ) {
        return 0;
    }
    done = LoadParts( &w, path, 1 );
    if ( done && w.wholeCount == 1 ) {
        done = LoadPatch( to, w.whole, LeafOfPath( w.whole ) );
    } else if ( done && w.wholeCount ) {
        done = Content_Refuse( to, "There are %d patches for the whole disc in it, and nothing says which one is meant. Unpack them here: then each is a mod of its own.",
                               w.wholeCount );
    }
    for ( i = 0; text && i < text->lineCount && done; i++ ) {
        if ( text->lines[i].kind == MOD_USE && Counts( &text->lines[i], chosen ) ) {
            done = LoadUsed( &w, text, &text->lines[i] );
        }
    }
    return done || ( text && RefuseByText( to, text ) );
}

void Content_LoadAtOnce( content_t *of, const char *path, modText_t *text, const short *chosen )
{
    walk_t  w = { .to = of, .text = text, .within = "" };
    char    root[PATH_MAX], found[PATH_MAX];
    int     i;

    ModPath_Root( path, root );
    w.root = root;
    DropAtOnce( of );
    of->musicSum = 0;
    *of->musicNote = 0;
    LoadSounds( &w, root, 1 );
    for ( i = 0; text && i < text->discCount; i++ ) {
        modDisc_t *disc = &text->discs[i];

        free( disc->image );
        disc->image = ModImage_Find( disc->boot, path, found ) ? strdup( found ) : NULL;
        if ( !disc->image ) {
            snprintf( of->musicNote, sizeof( of->musicNote ), "It needs your own disc of another game: %.60s (%.20s). Put its image beside it, into the folder of the mods. "
                      "Until then the game's own music plays.", disc->title, disc->boot );
        }
    }
    for ( i = 0; text && i < text->lineCount; i++ ) {
        const modLine_t *line = &text->lines[i];

        if ( line->kind == MOD_MUSIC ) {        // of those that are not chosen it only looks whether they could be
            Music_LoadLine( of, text, line, root, Counts( line, chosen ) );
        } else if ( line->kind == MOD_WORD ) {
            if ( Counts( line, chosen ) ) {
                AddWord( of, line );
            }
        } else if ( Counts( line, chosen ) && ModPath_In( root, line->what, found ) == PATH_FOLDER ) {
            w.within = found + strlen( root ) + 1;
            LoadSounds( &w, found, 1 );
        }
    }
    for ( i = 0; i < of->musicCount; i++ ) {
        of->musicSum = Port_Sum( of->musicSum, &of->music[i].sum, sizeof( of->music[i].sum ) );
    }
    if ( text && !*of->musicNote && ModText_FirstFault( text, 0 ) ) {
        snprintf( of->musicNote, sizeof( of->musicNote ), MOD_TEXT ", line %d: %s", ModText_FirstFault( text, 0 )->line, ModText_FirstFault( text, 0 )->text );
    }
}

/* ===== What is really another byte ===== */

static unsigned CheckSum( const unsigned char *data, int size )
{
    static unsigned table[256];
    unsigned        sum = 0;
    int             i, k;

    if ( !table[1] ) {
        for ( i = 0; i < 256; i++ ) {
            unsigned value = i;

            for ( k = 0; k < 8; k++ ) {
                value = value >> 1 ^ ( value & 1 ? 0xD8018001 : 0 );
            }
            table[i] = value;
        }
    }
    while ( size-- ) {
        sum = sum >> 8 ^ table[( sum ^ *data++ ) & 255];
    }
    return sum;
}

typedef struct {
    const layer_t   *from;
    pieces_t        kept;
    int             otherHeads, goodSums, badSums;
} compare_t;

// Keeps the bytes from "first" to "last" of what the layer has there.
static void KeepBytes( compare_t *c, unsigned first, unsigned last )
{
    const pieces_t  *in = &c->from->pieces;
    unsigned        i;

    for ( i = Pieces_Find( in, first ); i < in->count && in->list[i].at < last; i++ ) {
        const piece_t   *p = &in->list[i];
        unsigned        from = p->at > first ? p->at : first, to = p->at + p->size < last ? p->at + p->size : last;

        Pieces_Add( &c->kept, from, to - from, p->kind, p->store, p->kind == FROM_BYTE ? p->from : p->from + ( from - p->at ) );
    }
}

static void CompareSector( compare_t *c, unsigned at, const unsigned char *old, const unsigned char *new )
{
    int end = old[FORM_AT] & FORM_2 ? DATA_END_2 : DATA_END, i, first;

    if ( !memcmp( old, new, RAW_BYTES ) ) {
        return;
    }
    c->otherHeads += memcmp( old, new, sizeof( syncBytes ) ) != 0;
    if ( memcmp( old + end, new + end, 4 ) ) {
        unsigned sum = new[end] | new[end + 1] << 8 | new[end + 2] << 16 | (unsigned)new[end + 3] << 24;

        if ( sum == CheckSum( new + 16, end - 16 ) || ( !sum && end == DATA_END_2 ) ) {
            c->goodSums++;
        } else {
            c->badSums++;
        }
    }
    if ( c->kept.count > MANY_PIECES ) {
        KeepBytes( c, at + 16, at + end );
        return;
    }
    for ( i = 16; i < end; i++ ) {
        if ( old[i] == new[i] ) {
            continue;
        }
        for ( first = i; i < end && old[i] != new[i]; i++ ) {
        }
        KeepBytes( c, at + first, at + i );
    }
}

#define BATCH               32                  // sectors read at once

static int KeepDifferences( content_t *of )
{
    unsigned char   *old, *new;
    pieces_t        *in = &of->layer.pieces;
    compare_t       c = { .from = &of->layer };
    unsigned        i, k, bytes = 0, image = Disc_ImageSize() / RAW_BYTES, sector = 0, count;
    int             done = 1;

    for ( i = 0; i < in->count; i++ ) {
        bytes += in->list[i].at / RAW_BYTES < image ? in->list[i].size : 0;
    }
    if ( bytes > MOST_COMPARED ) {
        return 1;
    }
    old = malloc( BATCH * RAW_BYTES );
    new = malloc( BATCH * RAW_BYTES );
    done = old && new ? 1 : NoRoom( of );
    for ( i = 0; i < in->count && done; ) {
        const piece_t *p = &in->list[i];

        sector = p->at / RAW_BYTES > sector ? p->at / RAW_BYTES : sector;
        if ( sector >= image ) {
            break;
        }
        for ( count = 1, k = i; count < BATCH && sector + count < image; count++ ) {    // as long as every sector has something
            while ( k < in->count && in->list[k].at + in->list[k].size <= ( sector + count ) * RAW_BYTES ) {
                k++;
            }
            if ( k == in->count || in->list[k].at >= ( sector + count + 1 ) * RAW_BYTES ) {
                break;
            }
        }
        if ( !Disc_ReadImage( sector * RAW_BYTES, old, count * RAW_BYTES ) || !Layer_Read( &of->layer, sector * RAW_BYTES, new, count * RAW_BYTES ) ) {
            done = NoRead( of );
        }
        for ( k = 0; k < count && done; k++ ) {
            CompareSector( &c, ( sector + k ) * RAW_BYTES, old + k * RAW_BYTES, new + k * RAW_BYTES );
        }
        sector += count;
        while ( i < in->count && in->list[i].at + in->list[i].size <= sector * RAW_BYTES ) {
            i++;
        }
    }
    free( old );
    free( new );
    if ( done && c.otherHeads ) {
        done = Content_Refuse( of, "It was made for another kind of disc image, or for another disc: nothing would be in its place." );
    }
    if ( done && c.badSums && !c.goodSums ) {
        done = Content_Refuse( of, "It was made for another disc: with what this one has, its check sums come out wrong." );
    }
    if ( done ) {
        KeepBytes( &c, image * RAW_BYTES, 0x7FFFFFFF );
        Pieces_Free( in );
        *in = c.kept;
        done = !in->isFull || NoRoom( of );
    } else {
        Pieces_Free( &c.kept );
    }
    return done;
}

/* ===== All of it ===== */

#define MOST_SUMMED         0x1000000           // bytes: enough to tell a new edition of a mod from the old one

// The same for the same change, in whatever kind of file it came: it goes by which bytes are others, not by the pieces that they come in.
static void SumUp( content_t *of )
{
    const pieces_t  *in = &of->layer.pieces;
    unsigned char   bytes[4096];
    unsigned        i, k, summed = 0;

    for ( i = 0; i < in->count; i = k ) {
        unsigned about[2] = { in->list[i].at, 0 };

        for ( k = i; k < in->count && in->list[k].at == about[0] + about[1]; k++ ) {
            about[1] += in->list[k].size;
        }
        of->changed += about[1];
        of->sum = Port_Sum( of->sum, about, sizeof( about ) );
        while ( about[1] && summed < MOST_SUMMED ) {
            unsigned n = about[1] < sizeof( bytes ) ? about[1] : sizeof( bytes );

            if ( !Layer_Read( &of->layer, about[0], bytes, n ) ) {
                break;
            }
            of->sum = Port_Sum( of->sum, bytes, n );
            about[0] += n;
            about[1] -= n;
            summed += n;
        }
    }
    for ( i = 0; i < (unsigned)of->movedCount; i++ ) {
        of->sum = Port_Sum( of->sum, &of->moved[i], sizeof( of->moved[i] ) );
    }
}

int Content_ChangesDisc( const content_t *of )
{
    return of->changed || of->movedCount;
}

int Content_HasOthers( const content_t *of )
{
    return of->musicCount || of->wordCount;
}

int Content_ChangesProgram( const content_t *of )
{
    int                 file = DiscFile( "SCUS_946.08" ), i;
    const discFile_t    *disc = file < 0 ? NULL : &Disc_Original()->files[file];
    unsigned            at = disc ? disc->sector * RAW_BYTES : 0, n;

    for ( i = 0; i < of->movedCount; i++ ) {
        if ( of->moved[i].file == file ) {
            return 1;
        }
    }
    n = Pieces_Find( &of->layer.pieces, at );
    return disc && n < of->layer.pieces.count && of->layer.pieces.list[n].at < at + Sectors( disc->size ) * RAW_BYTES;
}

content_t *Content_Load( const char *path, const char *name, modText_t *text, const short *chosen )
{
    content_t   *of = calloc( 1, sizeof( *of ) );
    char        root[PATH_MAX];
    int         done, file, is = ModPath_Is( path ), isFolder = is == PATH_FOLDER || is == PATH_ZIP;

    if ( !of ) {
        Port_Stop( "no memory for a mod" );
    }
    of->users = 1;
    if ( ModPath_Wrong( path ) ) {
        done = Content_Refuse( of, "%s", ModPath_Wrong( path ) );
    } else if ( isFolder ) {
        strcpy( of->kind, is == PATH_ZIP ? "Zip" : "Folder" );
        ModPath_Root( path, root );
        if ( text && *text->about ) {
            Tidy( of->about, sizeof( of->about ), text->about );
        }
        done = LoadFolder( of, root, text, chosen );
    } else if ( ( file = DiscFile( name ) ) >= 0 ) {
        strcpy( of->kind, "File" );
        done = LoadFile( of, path, file );
    } else {
        done = LoadPatch( of, path, name );
    }
    if ( done && isFolder ) {
        Content_LoadAtOnce( of, path, text, chosen );
    }
    done = done && KeepDifferences( of );
    if ( done ) {
        SumUp( of );
        if ( Content_ChangesDisc( of ) ) {
            Content_Check( of );
        } else if ( Content_HasOthers( of ) ) {
            strcpy( of->kind, !of->wordCount ? "Music" : of->musicCount ? "Music and texts" : "Texts" );
        } else if ( text && ( text->optionCount || text->lineCount ) ) {
            strcpy( of->kind, "Nothing chosen" );
        } else if ( *of->musicNote ) {
            Content_Refuse( of, "%s", of->musicNote );
        } else {
            Content_Refuse( of, isFolder ? "Nothing in it is different from the disc. Files go by their names on it, as CDSTG.BIN."
                                         : "It changes nothing of this disc." );
        }
    }
    if ( *of->wrong ) {
        Layer_Free( &of->layer );
        free( of->moved );
        of->moved = NULL;
        of->movedCount = 0;
        DropAtOnce( of );
    }
    return of;
}

void Content_Drop( content_t *of )
{
    if ( of && !--of->users ) {
        Layer_Free( &of->layer );
        free( of->moved );
        DropAtOnce( of );
        free( of );
    }
}

/* ===== Several ===== */

static void PutNumber( unsigned char *to, unsigned number )     // as a directory has it: both ways round
{
    int i;

    for ( i = 0; i < 4; i++ ) {
        to[i] = to[7 - i] = number >> i * 8;
    }
}

void Joined_Free( joined_t *of )
{
    free( of->layer.stores );                                   // the files are the contents'
    Pieces_Free( &of->layer.pieces );
    free( of->entries );
    memset( of, 0, sizeof( *of ) );
}

int Content_Join( content_t *const *all, int count, joined_t *to )
{
    unsigned    image = Disc_ImageSize(), added = 0, k;
    int         stores = 1, entries = 0, i, m;

    memset( to, 0, sizeof( *to ) );
    for ( i = 0; i < count; i++ ) {
        stores += all[i]->layer.storeCount;
        entries += all[i]->movedCount;
        added += all[i]->added;
    }
    if ( stores > 0xFFFF || added > ( 0x7FFF0000 - image ) / RAW_BYTES ) {
        return 0;
    }
    to->layer.stores = calloc( stores, sizeof( *to->layer.stores ) );
    to->entries = malloc( entries * 16 + 1 );
    if ( !to->layer.stores || !to->entries ) {
        Joined_Free( to );
        return 0;
    }
    to->layer.stores[0].fd = -1;
    to->layer.stores[0].bytes = to->entries;
    to->layer.stores[0].size = entries * 16;
    to->layer.storeCount = 1;
    for ( i = entries = added = 0; i < count; i++ ) {
        const content_t *of = all[i];
        pieces_t        own = {}, of2 = {};

        for ( k = 0; k < of->layer.pieces.count; k++ ) {
            const piece_t *p = &of->layer.pieces.list[k];

            Pieces_Add( &own, p->at + ( p->at >= image ? added * RAW_BYTES : 0 ), p->size, p->kind, p->store + to->layer.storeCount, p->from );
        }
        for ( m = 0; m < of->movedCount; m++, entries++ ) {
            const moved_t       *moved = &of->moved[m];
            const discFile_t    *file = &Disc_Original()->files[moved->file];

            PutNumber( to->entries + entries * 16, moved->sector < 0 ? (unsigned)file->sector : image / RAW_BYTES + added + moved->sector );
            PutNumber( to->entries + entries * 16 + 8, moved->size );
            Pieces_Add( &of2, file->record + 2, 16, FROM_STORE, 0, entries * 16 );
        }
        Pieces_Settle( &of2 );
        Pieces_Overlay( &own, &of2 );
        Pieces_Overlay( &to->layer.pieces, &own );
        Pieces_Free( &own );
        Pieces_Free( &of2 );
        if ( of->layer.storeCount ) {               // one with music only has none
            memcpy( &to->layer.stores[to->layer.storeCount], of->layer.stores, of->layer.storeCount * sizeof( store_t ) );
        }
        to->layer.storeCount += of->layer.storeCount;
        added += of->added;
    }
    to->sectors = image / RAW_BYTES + added;
    if ( to->layer.pieces.isFull ) {
        Joined_Free( to );
        return 0;
    }
    return 1;
}

// Whether "other" has something in the sectors that a file of "one" has left, or gives the same file another size.
static int MovesApart( const content_t *one, const content_t *other )
{
    int i, k;

    for ( i = 0; i < one->movedCount; i++ ) {
        const discFile_t    *file = &Disc_Original()->files[one->moved[i].file];
        unsigned            at = file->sector * RAW_BYTES, n = Pieces_Find( &other->layer.pieces, at );

        if ( one->moved[i].sector >= 0 && n < other->layer.pieces.count
             && other->layer.pieces.list[n].at < at + Sectors( file->size ) * RAW_BYTES ) {
            return 1;
        }
        for ( k = 0; k < other->movedCount; k++ ) {
            if ( other->moved[k].file == one->moved[i].file && ( other->moved[k].size != one->moved[i].size || one->moved[i].sector >= 0 ) ) {
                return 1;
            }
        }
    }
    return 0;
}

static int ShareAtOnce( const content_t *one, const content_t *other )
{
    int i, k;

    for ( i = 0; i < one->wordCount; i++ ) {
        for ( k = 0; k < other->wordCount; k++ ) {
            if ( !strcasecmp( one->words[i].from, other->words[k].from ) && strcmp( one->words[i].to, other->words[k].to ) ) {
                return 1;
            }
        }
    }
    for ( i = 0; i < one->musicCount; i++ ) {
        for ( k = 0; k < other->musicCount; k++ ) {
            if ( !strcmp( one->music[i].name, other->music[k].name ) ) {
                return 1;
            }
        }
    }
    return 0;
}

int Content_Overlaps( const content_t *one, const content_t *other )
{
    const pieces_t  *a = &one->layer.pieces, *b = &other->layer.pieces;
    unsigned        i = 0, k = 0, image = Disc_ImageSize();
    unsigned char   old[1024], first[1024], second[1024];

    if ( ShareAtOnce( one, other ) ) {
        return 1;
    }
    if ( MovesApart( one, other ) || MovesApart( other, one ) ) {
        return 1;
    }
    while ( i < a->count && k < b->count ) {
        const piece_t   *p = &a->list[i], *q = &b->list[k];
        unsigned        at = p->at > q->at ? p->at : q->at, end = p->at + p->size < q->at + q->size ? p->at + p->size : q->at + q->size;

        for ( ; at < end && at < image; at += sizeof( old ) ) {
            unsigned n = end - at < sizeof( old ) ? end - at : sizeof( old ), x;

            if ( !Disc_ReadImage( at, old, n ) || !Layer_Read( &one->layer, at, first, n ) || !Layer_Read( &other->layer, at, second, n ) ) {
                return 0;
            }
            for ( x = 0; x < n; x++ ) {
                if ( first[x] != second[x] && first[x] != old[x] && second[x] != old[x] ) {
                    return 1;
                }
            }
        }
        if ( p->at + p->size < q->at + q->size ) {
            i++;
        } else {
            k++;
        }
    }
    return 0;
}
