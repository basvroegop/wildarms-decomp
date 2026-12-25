// modcheck.c -- whether a mod can work here: what of the disc does it change?
//
// On the console the game is machine code and data, and both come off the disc. Here the code is the port's, compiled from C (port/README.md). So
//
// - a change of data works: texts, tables, maps with their scripts, pictures, music, films. All of that is read from the disc;
// - a change of machine code does nothing at all: over every function the port writes a jump to its own (modules.c). The tables of a switch
//   are a part of the code, and so is the head of a program, which says where it lies and begins. A place in the data that has a function's
//   address may get another function's, but not that of something new;
// - some few texts and numbers the compiler has put between the functions, and the data of Sony's libraries: the port has its own of those.
//
// A mod that needs other code cannot be switched on, also when it changes data as well: half of a mod is worse than none. Where the functions are
// is known to the byte (port/tools/modtool.c takes it from the matching build).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "disc.h"
#include "modules.h"
#include "mods.h"

#define HEAD_BYTES      2048                    // of a program's file
#define HEAD_FROM       0x10                    // in it: where it begins, where it lies, how long it is, its variables, its stack
#define HEAD_TO         0x38

typedef struct {
    content_t       *of;
    joined_t        joined;                     // this mod alone
    discList_t      files;                      // with it
    unsigned        code, fixed;                // bytes
    char            codeIn[24], fixedIn[24];    // the first file with some
    char            near[80];                   // for the log
} check_t;

static const discFile_t *FindIn( const discList_t *in, const char *name )
{
    int i;

    for ( i = 0; i < in->count && strcmp( in->files[i].name, name ); i++ ) {
    }
    return i < in->count ? &in->files[i] : NULL;
}

static void NameIt( char *to, unsigned size, const char *file )
{
    snprintf( to, size, "%s", strrchr( file, '\\' ) + 1 );
    to[strcspn( to, ";" )] = 0;
}

static void NoteCode( check_t *c, const modulePlace_t *in, int number, unsigned addr, unsigned bytes )
{
    if ( !c->code ) {
        const char *name = addr ? Module_FunctionNear( number, addr ) : NULL;

        NameIt( c->codeIn, sizeof( c->codeIn ), in->file );
        snprintf( c->near, sizeof( c->near ), "%s, 0x%08X%s%s", in->name, addr, name ? ", at or after " : "", name ? name : "" );
    }
    c->code += bytes;
}

static unsigned Word( const unsigned char *from )
{
    return from[0] | from[1] << 8 | from[2] << 16 | (unsigned)from[3] << 24;
}

// A sector of a module: from the address "base" on.
static void CheckSector( check_t *c, const modulePlace_t *in, int number, unsigned base, const unsigned char *old, const unsigned char *new,
                         const moduleRange_t **range )
{
    unsigned i;

    for ( i = 0; i < SECTOR_BYTES && base + i < in->end; i++ ) {
        unsigned addr = base + i;

        if ( old[i] == new[i] ) {
            continue;
        }
        while ( ( *range )->kind && ( *range )->to <= addr ) {
            ( *range )++;
        }
        if ( ( *range )->kind && addr >= ( *range )->from ) {
            if ( ( *range )->kind != RANGE_FIXED ) {
                NoteCode( c, in, number, addr, 1 );
            } else if ( !c->fixed++ ) {
                NameIt( c->fixedIn, sizeof( c->fixedIn ), in->file );
            }
        } else if ( Module_IsStart( number, Word( old + ( i & ~3 ) ) ) ) {
            unsigned now = Word( new + ( i & ~3 ) );

            if ( now && !Module_IsStart( number, now ) ) {
                NoteCode( c, in, number, addr, 4 );
            }
            i |= 3;
        }
    }
}

static int CheckModule( check_t *c, int number, const modulePlace_t *in )
{
    const discFile_t        *was = FindIn( Disc_Original(), in->file ), *is = FindIn( &c->files, in->file );
    const moduleRange_t     *range = in->ranges;
    unsigned char           old[SECTOR_BYTES], new[SECTOR_BYTES];
    unsigned                size = in->end - in->base, done, i;

    if ( !was || !is || in->offset + size > (unsigned)is->size ) {
        char name[64];

        NameIt( name, sizeof( name ), in->file );
        return Content_Refuse( c->of, "It leaves out a part of %s that the game needs.", name );
    }
    // the modules begin at the start of a sector
    for ( done = in->isProgram ? 0 : HEAD_BYTES; done < size + HEAD_BYTES; done += SECTOR_BYTES ) {
        unsigned    within = in->offset + done - HEAD_BYTES;
        unsigned    wasAt = ( was->sector + within / SECTOR_BYTES ) * RAW_BYTES + RAW_HEAD, isAt = ( is->sector + within / SECTOR_BYTES ) * RAW_BYTES + RAW_HEAD;
        unsigned    next = Pieces_Find( &c->joined.layer.pieces, isAt );

        if ( wasAt == isAt && ( next == c->joined.layer.pieces.count || c->joined.layer.pieces.list[next].at >= isAt + SECTOR_BYTES ) ) {
            continue;
        }
        if ( !Disc_ReadImage( wasAt, old, sizeof( old ) ) || !Layer_Read( &c->joined.layer, isAt, new, sizeof( new ) ) ) {
            return Content_Refuse( c->of, "The disc cannot be read." );
        }
        if ( done >= HEAD_BYTES ) {
            CheckSector( c, in, number, in->base + done - HEAD_BYTES, old, new, &range );
            continue;
        }
        for ( i = 0; i < HEAD_TO; i++ ) {
            if ( old[i] != new[i] && ( i < 8 || i >= HEAD_FROM ) ) {
                NoteCode( c, in, number, 0, 1 );
            }
        }
    }
    return 1;
}

// Whether the disc still has every file. One at another place that this mod has not moved itself means that somebody has built the disc anew.
static int CheckFiles( check_t *c )
{
    const discList_t    *was = Disc_Original();
    int                 i, k;

    if ( !Disc_List( &c->joined.layer, c->joined.sectors, &c->files ) ) {
        return Content_Refuse( c->of, "With it the list of the files on the disc would make no sense. It may be for another disc." );
    }
    for ( i = 0; i < was->count; i++ ) {
        const discFile_t *is = FindIn( &c->files, was->files[i].name );

        if ( !is ) {
            char name[64];

            NameIt( name, sizeof( name ), was->files[i].name );
            return Content_Refuse( c->of, "With it %s would be gone from the disc. It may be for another disc.", name );
        }
        for ( k = 0; k < c->of->movedCount && c->of->moved[k].file != i; k++ ) {
        }
        c->of->isWhole |= is->sector != was->files[i].sector && k == c->of->movedCount;
    }
    return 1;
}

void Content_Check( content_t *of )
{
    check_t         *c = calloc( 1, sizeof( *c ) );
    modulePlace_t   in;
    int             i, done;

    if ( !c || !Content_Join( &of, 1, &c->joined ) ) {
        Content_Refuse( of, "It changes too much: there is no room for all of it in memory." );
        free( c );
        return;
    }
    c->of = of;
    done = CheckFiles( c );
    for ( i = 0; done && Module_Place( i, &in ); i++ ) {
        done = CheckModule( c, i, &in );
    }
    if ( c->code ) {
        Log_Print( LOG_SYS, "mods: other machine code: %u bytes, the first in %s", c->code, c->near );
    }
    if ( done && c->code && c->code + c->fixed < of->changed ) {
        Content_Refuse( of, "A part of it is machine code (in %s). This port has its own and never runs the disc's, so only half of the mod would work.",
                        c->codeIn );
    } else if ( done && c->code ) {
        Content_Refuse( of, "It changes machine code (in %s). This port has its own and never runs the disc's, so nothing would happen.", c->codeIn );
    } else if ( done && c->fixed && c->fixed >= of->changed && !of->movedCount ) {
        Content_Refuse( of, "What it changes in %s this port has in itself and does not read from the disc. So nothing would happen.", c->fixedIn );
    } else if ( done && c->fixed ) {
        snprintf( of->note, sizeof( of->note ), "A few of its changes (%u bytes) do nothing: the port has those texts or numbers in itself.", c->fixed );
    }
    Joined_Free( &c->joined );
    free( c );
}
