// modfiles.c -- the files of a mod, whether it is a folder or a .zip
//
// A path into a zip looks like one into a folder. It is taken apart here: the first part of it that is a file with the ending ".zip" is one, and the rest is a
// name in its list (zipfile.c). The list is read each time anew. That costs less than a millisecond, and so nothing is shared between the thread that
// decodes music and the rest.
//
// In a zip a file is mostly packed, and such a one can only be read from its beginning. So it is unpacked into memory as a whole, and who asks says how much
// that may be. One that is stored as it is lies in the zip byte for byte, and costs nothing.
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>
#include "port.h"
#include "modfiles.h"
#include "zipfile.h"
#include "../include/state.h"

#define FILES_MOST      512                     // in a folder

/* ===== Paths ===== */

// Cuts "to", a copy of the path, off behind the zip; gives the rest, "" for the zip itself, or NULL: it is in none.
static const char *Split( const char *path, char *to )
{
    struct stat st;
    size_t      i, length = strlen( path );

    if ( length >= PATH_MAX ) {
        return NULL;
    }
    strcpy( to, path );
    for ( i = 5; i <= length; i++ ) {
        if ( ( path[i] == '/' || !path[i] ) && !strncasecmp( path + i - 4, ".zip", 4 ) ) {
            to[i] = 0;
            if ( stat( to, &st ) ) {
                return NULL;
            }
            if ( S_ISREG( st.st_mode ) ) {
                return path[i] ? path + i + 1 : path + i;
            }
            to[i] = path[i];
        }
    }
    return NULL;
}

// The first entry that lies in this folder, or count.
static int FirstIn( const zip_t *zip, const char *folder )
{
    size_t  length = strlen( folder );
    int     i;

    for ( i = 0; i < zip->count && length && ( strncasecmp( zip->entries[i].name, folder, length ) || zip->entries[i].name[length] != '/' ); i++ ) {
    }
    return i;
}

int ModPath_Is( const char *path )
{
    char        zipPath[PATH_MAX], why[8];
    const char  *in = Split( path, zipPath );
    struct stat st;
    zip_t       *zip;
    int         is;

    if ( !in ) {
        return stat( path, &st ) ? PATH_NOTHING : S_ISDIR( st.st_mode ) ? PATH_FOLDER : S_ISREG( st.st_mode ) ? PATH_FILE : PATH_NOTHING;
    }
    if ( !*in ) {
        return PATH_ZIP;
    }
    zip = Zip_Open( zipPath, why, sizeof( why ) );
    if ( !zip ) {
        return PATH_NOTHING;
    }
    is = Zip_Find( zip, in ) ? PATH_FILE : FirstIn( zip, in ) < zip->count ? PATH_FOLDER : PATH_NOTHING;
    Zip_Close( zip );
    return is;
}

const char *ModPath_Wrong( const char *path )
{
    static char why[160];
    STATE_OUT( "words for the page of the mods", why );
    char        zipPath[PATH_MAX];
    zip_t       *zip;

    if ( !Split( path, zipPath ) ) {
        return NULL;
    }
    zip = Zip_Open( zipPath, why, sizeof( why ) );
    if ( !zip ) {
        return why;
    }
    Zip_Close( zip );
    return NULL;
}

/* ===== Folders ===== */

static int Small( int letter )
{
    return letter >= 'A' && letter <= 'Z' ? letter + 'a' - 'A' : letter;
}

static int CompareFound( const void *a, const void *b )
{
    const unsigned char *one = (const unsigned char *)( (const found_t *)a )->name, *other = (const unsigned char *)( (const found_t *)b )->name;

    // the same on every system, whatever that one thinks of letters that are not English
    while ( *one && Small( *one ) == Small( *other ) ) {
        one++;
        other++;
    }
    return Small( *one ) - Small( *other );
}

static int IsHidden( const char *name )
{
    return *name == '.' || !strcmp( name, "__MACOSX" );
}

// Room for one more, or NULL.
static found_t *OneMore( found_t **list, int count )
{
    found_t *more = count % 16 ? *list : realloc( *list, ( count + 16 ) * sizeof( *more ) );

    if ( !more || count >= FILES_MOST ) {
        *list = more ? more : *list;
        return NULL;
    }
    *list = more;
    return &more[count];
}

static int ListZip( const char *path, const char *zipPath, const char *folder, found_t **list )
{
    char    why[8];
    zip_t   *zip = Zip_Open( zipPath, why, sizeof( why ) );
    int     count = 0, i, skip = *folder ? strlen( folder ) + 1 : 0;

    if ( !zip ) {
        return -1;
    }
    for ( i = FirstIn( zip, folder ); i < zip->count; i++ ) {
        const char  *name = zip->entries[i].name + skip;
        int         length = strcspn( name, "/" );
        found_t     *to;

        if ( skip && ( strncasecmp( zip->entries[i].name, folder, skip - 1 ) || zip->entries[i].name[skip - 1] != '/' ) ) {
            break;                              // by their names, so all in a folder are together
        }
        if ( count && ( *list )[count - 1].isFolder && !strncasecmp( ( *list )[count - 1].name, name, length ) && !( *list )[count - 1].name[length] ) {
            continue;                           // another file in the folder that was the last one
        }
        if ( !( to = OneMore( list, count ) ) ) {
            break;
        }
        snprintf( to->name, sizeof( to->name ), "%.*s", length, name );
        if ( IsHidden( to->name ) || snprintf( to->path, sizeof( to->path ), "%s/%s", path, to->name ) >= (int)sizeof( to->path ) ) {
            continue;
        }
        to->isFolder = name[length] == '/';
        count++;
    }
    Zip_Close( zip );
    return count;
}

int Folder_List( const char *path, found_t **list )
{
    char            zipPath[PATH_MAX];
    const char      *in = Split( path, zipPath );
    DIR             *dir;
    struct dirent   *entry;
    int             count = 0, i, n;

    *list = NULL;
    if ( in ) {
        count = ListZip( path, zipPath, in, list );
    } else {
        dir = opendir( path );
        if ( !dir ) {
            return -1;
        }
        while ( ( entry = readdir( dir ) ) ) {
            found_t     *to;
            struct stat st;

            if ( IsHidden( entry->d_name ) ) {
                continue;
            }
            if ( !( to = OneMore( list, count ) ) ) {
                break;
            }
            if ( snprintf( to->path, sizeof( to->path ), "%s/%s", path, entry->d_name ) >= (int)sizeof( to->path )
                 || snprintf( to->name, sizeof( to->name ), "%s", entry->d_name ) >= (int)sizeof( to->name ) || stat( to->path, &st )
                 || ( !S_ISDIR( st.st_mode ) && !S_ISREG( st.st_mode ) ) ) {
                continue;
            }
            to->isFolder = S_ISDIR( st.st_mode );
            count++;
        }
        closedir( dir );
    }
    if ( count > 0 ) {
        qsort( *list, count, sizeof( **list ), CompareFound );
        // a folder whose files were not all together, as "a/b" and "a.b" and "a/c" are not
        for ( i = n = 1; i < count; i++ ) {
            if ( !( *list )[i].isFolder || !( *list )[n - 1].isFolder || strcasecmp( ( *list )[i].name, ( *list )[n - 1].name ) || !in ) {
                if ( n != i ) {
                    ( *list )[n] = ( *list )[i];
                }
                n++;
            }
        }
        count = n;
    }
    return count;
}

void ModPath_Root( const char *path, char *to )
{
    found_t *list;
    int     depth, count, goesOn = 1;

    snprintf( to, PATH_MAX, "%s", path );
    for ( depth = 0; depth < 3 && goesOn; depth++ ) {
        count = Folder_List( to, &list );
        goesOn = count == 1 && list[0].isFolder && strcasecmp( list[0].name, "music" );
        if ( goesOn ) {
            snprintf( to, PATH_MAX, "%s", list[0].path );
        }
        free( list );
    }
}

// Somebody who makes a mod on Windows need not know that "Music" is not "music" elsewhere. It never leads out of the mod.
int ModPath_In( const char *root, const char *way, char *to )
{
    int is = PATH_FOLDER;

    snprintf( to, PATH_MAX, "%s", root );
    while ( *way ) {
        int     length = strcspn( way, "/" ), count, i, pass, found = 0;
        found_t *list;

        if ( !length ) {
            way++;
            continue;
        }
        count = Folder_List( to, &list );
        for ( pass = 0; pass < 2 && !found; pass++ ) {
            for ( i = 0; i < count && !found; i++ ) {
                found = strlen( list[i].name ) == (size_t)length && !( pass ? strncasecmp( list[i].name, way, length ) : strncmp( list[i].name, way, length ) );
                if ( found ) {
                    snprintf( to, PATH_MAX, "%s", list[i].path );
                    is = list[i].isFolder ? PATH_FOLDER : PATH_FILE;
                }
            }
        }
        free( list );
        way += length;
        if ( !found || ( is == PATH_FILE && *way ) ) {
            return PATH_NOTHING;
        }
    }
    return is;
}

/* ===== Files ===== */

static int Fail( modFile_t *of, const char *why )
{
    snprintf( of->why, sizeof( of->why ), "%s", why );
    return 0;
}

static int UnpackAll( const zip_t *zip, const zipEntry_t *entry, unsigned most, modFile_t *to )
{
    zipStream_t *from;
    unsigned    done = 0;
    int         n;

    if ( entry->size > most ) {
        snprintf( to->why, sizeof( to->why ), "it has %u MB unpacked, and a packed file may have %u: store it in the zip without packing", entry->size >> 20, most >> 20 );
        return 0;
    }
    to->bytes = malloc( entry->size + 1 );
    from = to->bytes ? Zip_Begin( zip, entry ) : NULL;
    if ( !from ) {
        return Fail( to, to->bytes ? "the zip is damaged there" : "there is no memory" );
    }
    while ( done < entry->size && ( n = Zip_More( from, to->bytes + done, entry->size - done < 0x100000 ? entry->size - done : 0x100000 ) ) > 0 ) {
        done += n;
    }
    Zip_End( from );
    to->size = done;
    return done == entry->size || Fail( to, "the zip is damaged there" );
}

int ModFile_Open( const char *path, unsigned most, modFile_t *to )
{
    char                zipPath[PATH_MAX];
    const char          *in = Split( path, zipPath );
    const zipEntry_t    *entry;
    zip_t               *zip;
    struct stat         st;
    int                 done;

    memset( to, 0, sizeof( *to ) );
    if ( !in ) {
        to->file = fopen( path, "rb" );
        if ( !to->file ) {
            return Fail( to, "it cannot be opened" );
        }
        if ( fstat( fileno( to->file ), &st ) || !S_ISREG( st.st_mode ) || st.st_size > 0x7FFFFFFF ) {
            ModFile_Close( to );
            return Fail( to, "it is too large" );
        }
        to->size = st.st_size;
        return 1;
    }
    zip = Zip_Open( zipPath, to->why, sizeof( to->why ) );
    if ( !zip ) {
        return 0;
    }
    entry = Zip_Find( zip, in );
    if ( !entry ) {
        done = Fail( to, "it is not in the zip" );
    } else if ( entry->method ) {
        done = UnpackAll( zip, entry, most, to );
    } else {
        done = Zip_DataAt( zip, entry, &to->from ) || Fail( to, "the zip is damaged there" );
        to->size = entry->size;
        to->file = zip->file;
        zip->file = NULL;                       // it stays open
    }
    Zip_Close( zip );
    if ( !done ) {
        ModFile_Close( to );
    }
    return done;
}

void ModFile_Close( modFile_t *of )
{
    if ( of->file ) {
        fclose( of->file );
    }
    free( of->bytes );
    of->file = NULL;
    of->bytes = NULL;
}

zip_t *ModFile_OpenZip( const char *path, const zipEntry_t **entry )
{
    char        zipPath[PATH_MAX], why[8];
    const char  *in = Split( path, zipPath );
    zip_t       *zip = in ? Zip_Open( zipPath, why, sizeof( why ) ) : NULL;

    *entry = zip ? Zip_Find( zip, in ) : NULL;
    if ( zip && !*entry ) {
        Zip_Close( zip );
        zip = NULL;
    }
    return zip;
}

unsigned ModFile_Size( const char *path )
{
    const zipEntry_t    *entry;
    zip_t               *zip = ModFile_OpenZip( path, &entry );
    struct stat         st;
    unsigned            size;

    if ( !zip ) {
        return stat( path, &st ) || !S_ISREG( st.st_mode ) || st.st_size > 0x7FFFFFFF ? 0 : st.st_size;
    }
    size = entry->size;
    Zip_Close( zip );
    return size;
}

int ModFile_Head( const char *path, unsigned char *to, int size )
{
    char                zipPath[PATH_MAX], why[8];
    const char          *in = Split( path, zipPath );
    const zipEntry_t    *entry;
    zip_t               *zip;
    zipStream_t         *from;
    FILE                *file;
    int                 got = 0;

    if ( !in ) {
        file = fopen( path, "rb" );
        if ( file ) {
            got = fread( to, 1, size, file );
            fclose( file );
        }
        return got;
    }
    zip = Zip_Open( zipPath, why, sizeof( why ) );
    entry = zip ? Zip_Find( zip, in ) : NULL;
    from = entry ? Zip_Begin( zip, entry ) : NULL;
    got = from ? Zip_More( from, to, size ) : 0;
    Zip_End( from );
    Zip_Close( zip );
    return got < 0 ? 0 : got;
}

char *ModFile_Text( const char *path, unsigned most )
{
    modFile_t   from;
    char        *text = NULL;

    if ( !ModFile_Open( path, most, &from ) ) {
        return NULL;
    }
    text = from.size <= most ? malloc( from.size + 1 ) : NULL;
    if ( text && from.bytes ) {
        memcpy( text, from.bytes, from.size );
    } else if ( text && ( fseek( from.file, from.from, SEEK_SET ) || fread( text, 1, from.size, from.file ) != from.size ) ) {
        free( text );
        text = NULL;
    }
    if ( text ) {
        text[from.size] = 0;
        if ( from.size >= 3 && !memcmp( text, "\xEF\xBB\xBF", 3 ) ) {
            memmove( text, text + 3, from.size - 2 );
        }
    }
    ModFile_Close( &from );
    return text;
}

unsigned ModFile_Stamp( const char *path, unsigned sum, int depth )
{
    char        zipPath[PATH_MAX];
    struct stat st;
    found_t     *list;
    int         found, i;

    if ( stat( path, &st ) && ( !Split( path, zipPath ) || stat( zipPath, &st ) ) ) {       // of a file in a .zip: that of the zip
        return sum;
    }
    if ( !S_ISDIR( st.st_mode ) ) {
        long long about[3] = { st.st_size, st.st_mtim.tv_sec, st.st_mtim.tv_nsec };

        return Port_Sum( sum, about, sizeof( about ) );
    }
    found = depth ? Folder_List( path, &list ) : 0;
    for ( i = 0; i < found; i++ ) {
        sum = Port_Sum( ModFile_Stamp( list[i].path, sum, depth - 1 ), list[i].name, strlen( list[i].name ) );
    }
    if ( found > 0 ) {
        free( list );
    }
    return sum;
}

/* ===== For the layer ===== */

static char whyNot[100];
STATE_OUT( "words for the page of the mods", whyNot );

const char *ModFile_Why( void )
{
    return whyNot;
}

int ModFile_AddTo( layer_t *to, const char *path, unsigned most )
{
    char                zipPath[PATH_MAX];
    const char          *in = Split( path, zipPath );
    modFile_t           file;
    int                 store;

    if ( !in ) {
        errno = 0;
        store = Layer_AddFile( to, path, 0, 0 );
        snprintf( whyNot, sizeof( whyNot ), "%s", store >= 0 ? "" : errno ? strerror( errno ) : "it cannot be opened" );
        return store;
    }
    *whyNot = 0;
    if ( !ModFile_Open( path, most, &file ) ) {
        snprintf( whyNot, sizeof( whyNot ), "%s", file.why );
        return -1;
    }
    if ( !file.size && !file.bytes ) {
        file.bytes = calloc( 1, 1 );
    }
    store = file.bytes ? Layer_AddMemory( to, file.bytes, file.size ) : Layer_AddFile( to, zipPath, file.from, file.size );
    if ( store >= 0 ) {
        file.bytes = NULL;                      // the layer's now
    } else {
        snprintf( whyNot, sizeof( whyNot ), "there is no memory" );
    }
    ModFile_Close( &file );
    return store;
}
