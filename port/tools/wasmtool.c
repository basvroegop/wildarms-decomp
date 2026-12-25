// wasmtool.c -- the same as modtool.c for the 64-bit program, which goes by way of wasm (port/README.md, "64 bits")
//
// clang writes its assembly for wasm32; this makes of it what the port needs, and at the end the pieces that hold everything together.
//
//   wasmtool ir <psyq names> <module> < in.ll > out.ll     the game's C before clang optimises it
//   wasmtool asm game <psyq names> <wrapped> <module> <in.s> <out.s> <out.calls>
//   wasmtool asm psyq <psyq names> - - <in.s> <out.s> <out.calls>
//   wasmtool asm own - - - <in.s> <out.s> <out.calls>
//   wasmtool link <psyq names> <module>... < list of .calls    assembly: bridges, functions that are missing, the table of the modules
//   wasmtool layout < game.map                         stops when the game's variables or its stack do not lie below 16 MB
//
// For the game's C ("game", port/game/ too, as a part of main):
// - a global of the module becomes the number that is its address on the console, and its definition goes away;
// - a function's address as a value becomes its address on the console, where the disc layer puts a jump to ours (port/sys/modules.c). A call
//   to such an address is a call through a pointer, which port/wasm/outside/calls.h follows;
// - functions get the names that modtool gives them: an overlay's its module in front, the libraries' "psx_".
//
// In wasm a call and the function have to agree on the number of arguments and whether something comes back. The game's old C does not always. So a call
// goes to "name$ii_i", where ii_i says how it is called: two arguments, one result. Each function has such a second name for how it really is, and
// where the two differ "link" writes a bridge, which leaves out what is too much and gives 0 for what is missing.
//
// "ir" does six things that are easier there:
// - what will lie on the console is a variable of somewhere else, for clang too. Else it takes an address of its own choice for granted, a multiple of
//   16 for a large table, and leaves out bits of it that are not 0 on the console;
// - the game's static variables stay as they are written, in one piece each, for they are parts of a save state;
// - in wasm a caller has to give a small number (u16) with all 32 bits right, and a caller without a prototype does not know that: so the function
//   no longer counts on it, as the PlayStation's compiler had it;
// - within one file, clang takes a function without a prototype to be as one of its calls is: here each call gets the name for how it calls already;
// - some functions of the game's give nothing back as they are written (Btl_PartyWindow and the other windows' own), but the caller takes what is in
//   the register for results: that of the last call. So a void function that ends with a call puts its result in lastResult (port/wasm/inside/stack.c),
//   and a bridge from such a function gives that;
// - a local table with values gets them at every call. Btl_PartyAttack keeps a pointer to its own table, and reads it at a later call.
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbols.h"

#define NAME_MOST       256

typedef struct {
    char    *name, *shape;                          // "Btl_Frame", "(i32, i32) -> (i32)"
    int     isHere;                                 // it is defined in this file
    int     isStatic;
} function_t;

static enum { KIND_GAME, KIND_PSYQ, KIND_OWN } kind;
static module_t     module;
static char         **wrapped;                      // functions that port/wasm/inside/before.c comes before
static int          wrappedCount;

static function_t   *functions;
static int          functionCount;

static char *Copy( const char *text )
{
    char *copy = malloc( strlen( text ) + 1 );

    return strcpy( copy, text );
}

/* ===== Shapes ===== */

static const struct { const char *type; char letter; } types[] = {
    { "i32", 'i' }, { "i64", 'l' }, { "f32", 'f' }, { "f64", 'd' }, { "v128", 'v' }
};

// "(i32, i32) -> (i32)" as "ii_i"
static const char *ShortShape( const char *shape )
{
    static char to[64];
    int         n = 0;
    unsigned    i;

    while ( *shape && n < 62 ) {
        if ( !strncmp( shape, "->", 2 ) ) {
            to[n++] = '_';
            shape += 2;
            continue;
        }
        for ( i = 0; i < 5 && strncmp( shape, types[i].type, strlen( types[i].type ) ); i++ ) {
        }
        if ( i < 5 ) {
            to[n++] = types[i].letter;
            shape += strlen( types[i].type );
        } else {
            shape++;
        }
    }
    to[n] = 0;
    return to;
}

/* ===== Before clang optimises ===== */

static symbol_t *InModule( const char *name );

typedef struct {
    char    *name, *result;
} unknown_t;

static unknown_t    *unknown;                       // functions without a prototype
static int          unknownCount;

static int StartsWith( const char *text, const char *with )
{
    return !strncmp( text, with, strlen( with ) );
}

static void FindUnknown( const char *text )
{
    const char *line;

    unknown = malloc( 10000 * sizeof( *unknown ) );
    for ( line = text; line; line = strchr( line, '\n' ) ) {
        const char *at, *open;

        line += *line == '\n';
        if ( !StartsWith( line, "declare " ) || !( at = strchr( line, '@' ) ) || !( open = strchr( at, '(' ) ) || !StartsWith( open, "(...)" ) ) {
            continue;
        }
        if ( unknownCount == 10000 ) {
            Die( "too many functions without a prototype" );
        }
        unknown[unknownCount].name = malloc( open - at );
        sprintf( unknown[unknownCount].name, "%.*s", (int)( open - at - 1 ), at + 1 );
        unknown[unknownCount].result = malloc( at - line );
        sprintf( unknown[unknownCount++].result, "%.*s", (int)( at - line - 9 ), line + 8 );
    }
}

// The types of a call's arguments, from behind its "(": "i32, ptr". letters: the same as "ii".
static void ReadArguments( const char *p, char *typesTo, char *letters )
{
    int depth = 0, isStart = 1;

    for ( *typesTo = *letters = 0; *p && ( depth || *p != ')' ); p++ ) {
        if ( isStart && *p != ' ' ) {
            int     n = strcspn( p, " ,)" );
            char    type[32];

            snprintf( type, sizeof( type ), "%.*s", n, p );
            strcat( strcat( typesTo, *typesTo ? ", " : "" ), type );
            strcat( letters, !strcmp( type, "double" ) ? "d" : !strcmp( type, "float" ) ? "f" : !strcmp( type, "i64" ) ? "l" : "i" );
            isStart = 0;
        }
        depth += ( *p == '(' ) - ( *p == ')' );
        if ( *p == ',' && !depth ) {
            isStart = 1;
        }
    }
}

// Whether a function without a result ends behind this place: what comes first may only say that its variables are done with.
static int IsAtTheEnd( const char *next )
{
    while ( StartsWith( next, "  call void @llvm.lifetime.end" ) ) {
        next = strchr( next, '\n' ) + 1;
    }
    return StartsWith( next, "  ret void" );
}

// Writes the call at the end of a function without a result so that what it gives goes to lastResult. Returns whether it was such a call.
static int WriteLastCall( const char *line )
{
    const char *call = strstr( line, "call void %" );           // through a pointer: what it gives is not known, so it is taken for a number

    if ( call ) {
        printf( "  %%lastResult = call i32 %s\n  store i32 %%lastResult, ptr @lastResult\n", call + 10 );
    } else if ( StartsWith( line, "  %" ) && strstr( line, " = call i32 @" ) ) {
        printf( "%s\n  store i32 %.*s, ptr @lastResult\n", line, (int)strcspn( line + 2, " " ), line + 2 );
    } else {
        return 0;
    }
    return 1;
}

// "@name = internal global [4 x i32] zeroinitializer, align 16" of a variable that lies on the console: "@name = external global [4 x i32], align 1".
static int WriteVariable( const char *line )
{
    static const char *const kinds[] = { " global ", " constant " };
    char        name[NAME_MOST];
    int         i, n, depth = 0, length = strcspn( line, " " ) - 1;
    const char  *type = NULL;
    symbol_t    *s;

    if ( *line != '@' || length >= NAME_MOST ) {
        return 0;
    }
    sprintf( name, "%.*s", length, line + 1 );
    s = InModule( name );
    if ( !s || s->isFunc ) {
        return 0;
    }
    for ( i = 0; i < 2 && !type; i++ ) {
        type = strstr( line, kinds[i] );
        type += type ? strlen( kinds[i] ) : 0;
    }
    if ( !type ) {
        return 0;
    }
    for ( n = 0; type[n] && ( depth || ( type[n] != ' ' && type[n] != ',' ) ); n++ ) {
        depth += ( strchr( "[{<(", type[n] ) != NULL ) - ( strchr( "]}>)", type[n] ) != NULL );
    }
    printf( "@%s = external global %.*s, align 1\n", name, n, type );
    return 1;
}

static void RewriteIr( void )
{
    size_t  size = 0, room = 1 << 20;
    char    *text = malloc( room ), *line, *next;
    char    **said = malloc( 10000 * sizeof( char * ) );
    int     i, saidCount = 0, isIn = 0, isVoid = 0, isLastUsed = 0, keptCount = 0;
    char    *kept;
    size_t  keptSize;
    FILE    *keep = open_memstream( &kept, &keptSize );         // the static variables

    while ( ( i = fread( text + size, 1, room - size - 1, stdin ) ) > 0 ) {
        size += i;
        if ( size == room - 1 ) {
            text = realloc( text, room *= 2 );
        }
    }
    text[size] = 0;
    FindUnknown( text );
    for ( line = text; *line; line = next ) {
        char *at, *call = NULL;

        next = strchr( line, '\n' );
        *next++ = 0;
        if ( WriteVariable( line ) ) {
            continue;
        }
        if ( *line == '@' && strstr( line, " = internal global " ) ) {
            fprintf( keep, "%sptr %.*s", keptCount++ ? ", " : "", (int)strcspn( line, " " ), line );
        }
        if ( StartsWith( line, "define " ) ) {
            static const char *const promises[] = { " signext", " zeroext" };
            char *from = strchr( line, '(' );

            for ( i = 0; i < 2; i++ ) {
                while ( ( at = strstr( from, promises[i] ) ) ) {
                    memmove( at, at + 8, strlen( at + 8 ) + 1 );
                }
            }
            isIn = 1;
            isVoid = strstr( line, " void @" ) != NULL && strstr( line, " void @" ) < from;
        } else if ( *line == '}' ) {
            isIn = 0;
        } else if ( isIn && ( at = strstr( line, "call " ) ) && ( at = strchr( at, '@' ) ) ) {
            int length = strcspn( at + 1, "( " );

            for ( i = 0; i < unknownCount && ( strncmp( unknown[i].name, at + 1, length ) || unknown[i].name[length] ); i++ ) {
            }
            call = i < unknownCount && at[length + 1] == '(' ? at : NULL;
        }
        if ( call ) {
            char given[1024], letters[128], declared[2048];
            int  k;

            ReadArguments( strchr( call, '(' ) + 1, given, letters );
            printf( "%.*s@\"%s$%s_%s\"%s\n", (int)( call - line ), line, unknown[i].name, letters, strcmp( unknown[i].result, "void" ) ? "i" : "", strchr( call, '(' ) );
            snprintf( declared, sizeof( declared ), "declare %s @\"%s$%s_%s\"(%s)", unknown[i].result, unknown[i].name, letters,
                      strcmp( unknown[i].result, "void" ) ? "i" : "", given );
            for ( k = 0; k < saidCount && strcmp( said[k], declared ); k++ ) {
            }
            if ( k == saidCount ) {
                said[saidCount++] = Copy( declared );
            }
        } else if ( isIn && strstr( line, "call void @llvm.memcpy" ) && strstr( line, " @__const." ) && ( at = strstr( line, ", i1 false)" ) ) ) {
            printf( "%.*s, i1 true)%s\n", (int)( at - line ), line, at + 11 );         // volatile: it happens whether something reads it or not
        } else if ( isIn && isVoid && IsAtTheEnd( next ) && WriteLastCall( line ) ) {
            isLastUsed = 1;
        } else {
            printf( "%s\n", line );
        }
    }
    if ( isLastUsed ) {
        printf( "@lastResult = external global i32\n" );
    }
    for ( i = 0; i < saidCount; i++ ) {
        printf( "%s\n", said[i] );
    }
    fclose( keep );
    if ( keptCount ) {
        printf( "@llvm.compiler.used = appending global [%d x ptr] [%s], section \"llvm.metadata\"\n", keptCount, kept );
    }
}

/* ===== One file ===== */

static int CompareFunctions( const void *a, const void *b )
{
    return strcmp( ( (const function_t *)a )->name, ( (const function_t *)b )->name );
}

static function_t *FindFunction( const char *name )
{
    function_t key = { .name = (char *)name };

    return bsearch( &key, functions, functionCount, sizeof( function_t ), CompareFunctions );
}

static int IsNameChar( int c )
{
    return isalnum( c ) || c == '_' || c == '.' || c == '$';
}

// takes a name off the text
static const char *TakeName( const char *p, char *name )
{
    int n;

    for ( n = 0; IsNameChar( p[n] ) && n < NAME_MOST - 1; n++ ) {
        name[n] = p[n];
    }
    name[n] = 0;
    return p + n;
}

// clang's own names for a main()
static const char *SourceName( const char *name )
{
    return kind == KIND_GAME && ( !strcmp( name, "__main_void" ) || !strcmp( name, "__main_argc_argv" ) || !strcmp( name, "__original_main" ) ) ? "main" : name;
}

static symbol_t *InModule( const char *name )
{
    return kind == KIND_GAME ? Find( &module, SourceName( name ) ) : NULL;
}

static int IsWrapped( const char *name )
{
    int i;

    if ( strcmp( module.name, "main" ) && !( InModule( name ) && !InModule( name )->isOwn ) ) {
        return 0;                                   // another program's function of that name
    }

    for ( i = 0; i < wrappedCount && strcmp( wrapped[i], name ); i++ ) {
    }
    return i < wrappedCount;
}

// what a function is called in the program
static const char *Named( const char *name )
{
    static char     to[NAME_MOST + 16];
    symbol_t        *s;

    if ( kind == KIND_OWN ) {
        return name;
    }
    name = SourceName( name );
    if ( IsPsyq( name ) ) {
        snprintf( to, sizeof( to ), "psx_%s", name );
        return to;
    }
    s = InModule( name );
    return s && s->isOwn && s->isFunc ? NativeName( &module, s ) : name;
}

// Finds all functions that the file names, and which of them it has.
static void ReadFunctions( const char *text )
{
    const char  *line;
    char        name[NAME_MOST];
    int         i, n = 0, room = 0;

    for ( line = text; line; line = strchr( line, '\n' ) ) {
        line += *line == '\n';
        if ( !strncmp( line, "\t.functype\t", 11 ) ) {
            const char *p = TakeName( line + 11, name );

            for ( i = 0; i < n && strcmp( functions[i].name, name ); i++ ) {
            }
            if ( i == n ) {
                if ( n == room ) {
                    functions = realloc( functions, ( room += 1000 ) * sizeof( *functions ) );
                }
                p++;
                functions[n].name = Copy( name );
                functions[n].shape = malloc( strcspn( p, "\n" ) + 1 );
                sprintf( functions[n].shape, "%.*s", (int)strcspn( p, "\n" ), p );
                functions[n].isHere = 0;
                functions[n++].isStatic = 1;
            }
        }
    }
    qsort( functions, n, sizeof( *functions ), CompareFunctions );
    functionCount = n;
    for ( line = text; line; line = strchr( line, '\n' ) ) {
        function_t *f;

        line += *line == '\n';
        if ( !strncmp( line, "\t.type\t", 7 ) && !strncmp( TakeName( line + 7, name ), ",@function", 10 ) && ( f = FindFunction( name ) ) ) {
            f->isHere = 1;
        } else if ( !strncmp( line, "\t.globl\t", 8 ) && ( TakeName( line + 8, name ), f = FindFunction( name ) ) ) {
            f->isStatic = 0;
        }
    }
}

// A call. calls: where it is noted how a function of another file is called.
static void WriteCall( FILE *f, FILE *types, FILE *calls, char *name, int isInMain )
{
    function_t  *to = FindFunction( name );
    symbol_t    *s;
    const char  *native;

    if ( !to ) {
        Die( "a call of %s, which has no shape", name );
    }
    if ( kind == KIND_GAME ) {
        name[strcspn( name, "$" )] = 0;                 // how it is called: from "ir"
    }
    s = InModule( name );
    if ( s && !s->isFunc ) {                            // in memory: a function of another overlay
        fprintf( f, "\ti32.const\t%d\n\tcall_indirect\t__indirect_function_table, %s\n", (int)s->addr, to->shape );
        return;
    }
    if ( kind != KIND_GAME || to->isHere ) {
        fprintf( f, "\tcall\t%s\n", Named( name ) );
        return;
    }
    if ( !strcmp( name, "setjmp" ) || !strcmp( name, "longjmp" ) ) {
        native = strcmp( name, "setjmp" ) ? "Host_LongJump" : "Host_SetJump";      // port/wasm/outside/jumps.h
        fprintf( types, "\t.functype\t%s %s\n\t.import_module\t%s, env\n\t.import_name\t%s, %s\n", native, to->shape, native, native, native );
        fprintf( f, "\tcall\t%s\n", native );
        return;
    }
    if ( isInMain && !strcmp( name, "VSync" ) ) {       // port/sys/program.c wants to know when it is the main loop that waits
        fprintf( types, "\t.functype\tProgram_CallsVSync () -> ()\n" );
        fprintf( f, "\tcall\tProgram_CallsVSync\n" );
    }
    native = strncmp( name, "__real_", 7 ) ? Named( name ) : name + 7;
    fprintf( types, "\t.functype\t%s%s$%s %s\n", IsWrapped( name ) ? "__wrap_" : "", native, ShortShape( to->shape ), to->shape );
    fprintf( f, "\tcall\t%s%s$%s\n", IsWrapped( name ) ? "__wrap_" : "", native, ShortShape( to->shape ) );
    fprintf( calls, "calls %s%s %s\n", IsWrapped( name ) ? "__wrap_" : "", native, to->shape );
}

// What an instruction works on, or a word of a table: names of the game become numbers. A constant is signed, the place that an access adds to its
// address is not.
static void WriteOperands( FILE *f, const char *line, int isSigned )
{
    char name[NAME_MOST];

    while ( *line ) {
        const char  *p = line;
        symbol_t    *s;

        if ( *p == '#' || *p == '"' ) {
            fputs( p, f );
            break;
        }
        if ( !IsNameChar( *p ) || isdigit( *p ) || *p == '.' ) {
            // a number, or a label of the compiler's: as it is
            do {
                fputc( *p++, f );
            } while ( IsNameChar( p[-1] ) && IsNameChar( *p ) );
            line = p;
            continue;
        }
        p = TakeName( p, name );
        s = InModule( name );
        if ( s ) {
            unsigned addr = s->addr + ( *p == '+' || *p == '-' ? strtol( p, (char **)&p, 10 ) : 0 );

            fprintf( f, isSigned ? "%d" : "%u", addr );
        } else {
            fputs( FindFunction( name ) ? Named( name ) : name, f );
        }
        line = p;
    }
    fputc( '\n', f );
}

// The game's own static variables are parts of a save state (modtool.c, WriteStateParts). Those that nothing reads are not in the 32-bit
// program, for GCC leaves them out: then the list of all parts (port/stateparts.txt) does not have them, and they are none here either.
static void WriteStatePart( FILE *f, const char *in, const char *symbol, unsigned size )
{
    static char *list;
    const char  *unit = strrchr( in, '/' ) + 1;
    char        line[NAME_MOST];

    list = list ? list : ReadFile( "port/stateparts.txt", NULL );
    if ( snprintf( line, sizeof( line ), "\n%s/%.*s:%s 1 %u\n", module.name, (int)strcspn( unit, "." ), unit, symbol, size ) >= (int)sizeof( line )
         || !strstr( list, line ) ) {
        return;
    }

    fprintf( f, "\t.section\t.rodata.%s.partName,\"S\",@\n\t.type\t%s.partName,@object\n%s.partName:\n\t.asciz\t\"%s/%.*s:%s\"\n\t.size\t%s.partName, . - %s.partName\n",
             symbol, symbol, symbol, module.name, (int)strcspn( unit, "." ), unit, symbol, symbol, symbol );
    fprintf( f, "\t.section\tstate_parts,\"R\",@\n\t.p2align\t2, 0x0\n\t.type\t%s.part,@object\n%s.part:\n\t.int32\t%s.partName\n\t.int32\t%s\n\t.int32\t%u\n\t.int32\t1\n\t.int32\t1\n"
             "\t.size\t%s.part, 20\n\t.no_dead_strip\t%s.part\n", symbol, symbol, symbol, symbol, size, symbol, symbol );
}

// Whether a line begins something of a variable: ".type x,@object", ".hidden x", ".globl x" in front of it. Its name goes to name.
static int IsAboutVariable( const char *line, char *name )
{
    static const char *directives[] = { "\t.type\t", "\t.hidden\t", "\t.globl\t", "\t.weak\t" };
    unsigned i;

    for ( i = 0; i < sizeof( directives ) / sizeof( directives[0] ); i++ ) {
        if ( !strncmp( line, directives[i], strlen( directives[i] ) ) ) {
            TakeName( line + strlen( directives[i] ), name );
            return !FindFunction( name );
        }
    }
    return 0;
}

static void RewriteAsm( const char *in, const char *out, const char *callsPath )
{
    char        *text = ReadFile( in, NULL ), *line, *next;
    char        name[NAME_MOST], leavingOut[NAME_MOST] = "", label[NAME_MOST] = "";
    char        *body, *typesText;
    size_t      bodySize, typesSize;
    FILE        *file = fopen( out, "w" ), *calls = fopen( callsPath, "w" ), *f = open_memstream( &body, &bodySize );
    FILE        *types = open_memstream( &typesText, &typesSize );      // of the functions called: they have to come first
    int         isGameFile = kind == KIND_GAME && strstr( in, "/src/" ) != NULL, changes = 0, isInMain = 0, i;

    if ( !file || !calls ) {
        Die( "cannot write %s", out );
    }
    ReadFunctions( text );
    for ( line = text; *line; line = next ) {
        next = strchr( line, '\n' );
        if ( next ) {
            *next++ = 0;
        } else {
            next = line + strlen( line );
        }
        // the definition of a variable that the game's program has: up to the line with its size
        if ( *leavingOut ) {
            if ( !strncmp( line, "\t.size\t", 7 ) && ( TakeName( line + 7, name ), !strcmp( name, leavingOut ) ) ) {
                *leavingOut = 0;
            }
            continue;
        }
        if ( IsAboutVariable( line, name ) ) {
            symbol_t *s = InModule( name );

            if ( s && !s->isFunc ) {
                strcpy( leavingOut, name );
                continue;
            }
        }
        if ( !strncmp( line, "\t.section\t", 10 ) ) {
            changes = !strncmp( line + 10, ".data", 5 ) || !strncmp( line + 10, ".bss", 4 );
            // the variables of the game's C and of the libraries, which port/sys/program.c makes new when a program starts
            if ( kind != KIND_OWN && !strncmp( line + 10, ".data", 5 ) ) {
                fprintf( f, "\t.section\tprogram_data,\"\",@\n" );
                continue;
            }
            if ( kind != KIND_OWN && !strncmp( line + 10, ".bss", 4 ) && strncmp( line + 10, ".bss.program_", 13 ) ) {
                fprintf( f, "\t.section\t.bss.program_bss,\"\",@\n" );
                continue;
            }
            fprintf( f, "%s\n", line );
            continue;
        }
        if ( !strncmp( line, "\tcall\t", 6 ) ) {
            TakeName( line + 6, name );
            WriteCall( f, types, calls, name, isInMain );
            continue;
        }
        if ( !strncmp( line, "\t.functype\t", 11 ) ) {
            const char  *p = TakeName( line + 11, name );
            symbol_t    *s = InModule( name );

            if ( ( !s || s->isFunc ) && ( kind != KIND_GAME || !strchr( name, '$' ) ) ) {
                fprintf( f, "\t.functype\t%s%s\n", Named( name ), p );
            }
            continue;
        }
        if ( !strncmp( line, "\t.globl\t", 8 ) || !strncmp( line, "\t.hidden\t", 9 ) || !strncmp( line, "\t.type\t", 7 ) || !strncmp( line, "\t.weak\t", 7 )
             || !strncmp( line, "\t.size\t", 7 ) ) {
            char        *at = strchr( line + 1, '\t' ) + 1;
            const char  *p = TakeName( at, name );
            symbol_t    *s = InModule( name );

            if ( s && !s->isFunc ) {
                continue;                           // the size of one that the file only uses
            }
            fprintf( f, "%.*s%s%s\n", (int)( at - line ), line, FindFunction( name ) ? Named( name ) : name, p );
            if ( !strncmp( line, "\t.size\t", 7 ) && isGameFile && !FindFunction( name ) && changes && !strcmp( name, label ) ) {
                WriteStatePart( f, in, name, strtoul( p + 1, NULL, 0 ) );
            }
            continue;
        }
        if ( !strncmp( line, "\t.asci", 6 ) || !strncmp( line, "\t.file", 6 ) || !strncmp( line, "\t.ident", 7 ) || *line == '#' ) {
            fprintf( f, "%s\n", line );
            continue;
        }
        if ( IsNameChar( *line ) ) {                    // a label
            const char *p = TakeName( line, name );

            if ( *p == ':' ) {
                strcpy( label, name );
                isInMain = FindFunction( name ) ? !strcmp( Named( name ), "main_main" ) : isInMain;
                fprintf( f, "%s%s\n", FindFunction( name ) ? Named( name ) : name, p );
                continue;
            }
        }
        if ( *line == '\t' ) {                          // the operation, then what it works on
            int n = 1 + strcspn( line + 1, "\t" );

            if ( line[n] ) {
                fprintf( f, "%.*s", n + 1, line );
                WriteOperands( f, line + n + 1, n > 6 && !strncmp( line + n - 6, ".const", 6 ) );
                continue;
            }
        }
        fprintf( f, "%s\n", line );
    }
    for ( i = 0; i < functionCount; i++ ) {
        const function_t *to = &functions[i];

        if ( to->isHere && !to->isStatic ) {
            const char *native = Named( to->name ), *shape = ShortShape( to->shape );

            fprintf( f, "\t.globl\t%s$%s\n\t.type\t%s$%s,@function\n\t.set\t%s$%s, %s\n", native, shape, native, shape, native, shape, native );
            fprintf( calls, "has %s %s\n", native, to->shape );
        }
    }
    fclose( f );
    fclose( types );
    fwrite( typesText, 1, typesSize, file );
    fwrite( body, 1, bodySize, file );
    if ( fclose( file ) || fclose( calls ) ) {
        Die( "cannot write %s", out );
    }
}

/* ===== What holds the files together ===== */

typedef struct {
    char    *name, *shape;
} shaped_t;

static shaped_t *has, *calls;
static int      hasCount, callCount;

static int CompareShaped( const void *a, const void *b )
{
    const shaped_t  *x = a, *y = b;
    int             order = strcmp( x->name, y->name );

    return order ? order : strcmp( x->shape, y->shape );
}

static int CompareByName( const void *a, const void *b )
{
    return strcmp( ( (const shaped_t *)a )->name, ( (const shaped_t *)b )->name );
}

static const char *ShapeOf( const char *name )
{
    shaped_t    key = { .name = (char *)name };
    shaped_t    *found = bsearch( &key, has, hasCount, sizeof( shaped_t ), CompareByName );

    return found ? found->shape : NULL;
}

static void ReadCalls( void )
{
    char path[1024];

    has = malloc( 100000 * sizeof( *has ) );
    calls = malloc( 1000000 * sizeof( *calls ) );
    while ( scanf( "%1023s", path ) == 1 ) {
        char *line, *text = ReadFile( path, NULL );

        for ( line = strtok( text, "\n" ); line; line = strtok( NULL, "\n" ) ) {
            char        *name = strchr( line, ' ' ) + 1, *shape = strchr( name, ' ' ) + 1;
            shaped_t    *to = *line == 'h' ? &has[hasCount++] : &calls[callCount++];

            shape[-1] = 0;
            to->name = name;
            to->shape = shape;
        }
        if ( hasCount > 90000 || callCount > 900000 ) {
            Die( "too many functions" );
        }
    }
    qsort( has, hasCount, sizeof( *has ), CompareShaped );
    qsort( calls, callCount, sizeof( *calls ), CompareShaped );
}

static void WriteText( const char *label, const char *text )
{
    printf( "\t.section\t.rodata.%s,\"S\",@\n\t.type\t%s,@object\n%s:\n\t.asciz\t\"%s\"\n\t.size\t%s, . - %s\n", label, label, label, text, label, label );
}

static void BeginFunction( const char *name, const char *shape )
{
    printf( "\t.section\t.text.%s,\"\",@\n\t.globl\t%s\n\t.type\t%s,@function\n%s:\n\t.functype\t%s %s\n", name, name, name, name, name, shape );
}

// a function that is called as "shape" says and is as "real" says. Only for those with numbers of 32 bits, as all of the game's are.
static void WriteBridge( const char *name, const char *shape, const char *real )
{
    char    from[64], to[64], bridge[NAME_MOST + 64];
    int     i, takes, gives;

    strcpy( from, ShortShape( shape ) );
    strcpy( to, ShortShape( real ) );
    if ( strspn( from, "i_" ) != strlen( from ) || strspn( to, "i_" ) != strlen( to ) ) {
        Die( "%s is %s and called as %s", name, real, shape );
    }
    snprintf( bridge, sizeof( bridge ), "%s$%s", name, from );
    printf( "\t.functype\t%s %s\n", name, real );
    BeginFunction( bridge, shape );
    takes = strcspn( to, "_" );
    gives = strcspn( from, "_" );
    if ( !to[takes + 1] && from[gives + 1] ) {
        printf( "\ti32.const\t0\n\ti32.const\t0\n\ti32.store\tlastResult\n" );
    }
    for ( i = 0; i < takes; i++ ) {
        printf( i < gives ? "\tlocal.get\t%d\n" : "\ti32.const\t0\n", i );
    }
    printf( "\tcall\t%s\n", name );
    if ( to[takes + 1] && !from[gives + 1] ) {
        printf( "\tdrop\n" );
    } else if ( !to[takes + 1] && from[gives + 1] ) {
        printf( "\ti32.const\t0\n\ti32.load\tlastResult\n" );
    }
    printf( "\tend_function\n" );
    fprintf( stderr, "%s is %s and called as %s\n", name, to, from );
}

static void WriteBridges( void )
{
    int i;

    printf( "\t.functype\tPort_MissingFunction (i32) -> ()\n" );
    for ( i = 0; i < callCount; i++ ) {
        const char *real;

        if ( i && !CompareShaped( &calls[i], &calls[i - 1] ) ) {
            continue;
        }
        real = ShapeOf( calls[i].name );
        if ( real && strcmp( real, calls[i].shape ) ) {
            WriteBridge( calls[i].name, calls[i].shape, real );
        } else if ( !real && !strncmp( calls[i].name, "psx_", 4 ) ) {
            char name[NAME_MOST + 64];

            snprintf( name, sizeof( name ), "%s$%s", calls[i].name, ShortShape( calls[i].shape ) );
            WriteText( calls[i].name, calls[i].name + 4 );
            BeginFunction( name, calls[i].shape );
            printf( "\ti32.const\t%s\n\tcall\tPort_MissingFunction\n\tunreachable\n\tend_function\n", calls[i].name );
            fprintf( stderr, "the library function %s is missing\n", calls[i].name + 4 );
        } else if ( !real ) {                           // of the C library
            WriteBridge( calls[i].name, calls[i].shape, calls[i].shape );
        }
    }
}

// The functions of every module and their native versions: module_t of port/sys/modules.c
static void WriteTable( module_t *main, int count, char **names )
{
    int         i, j;
    unsigned    entry[count], clearFrom[count], clearTo[count];
    char        label[NAME_MOST];

    for ( i = 0; i < count; i++ ) {
        module_t m;

        LoadModule( &m, names[i] );
        entry[i] = clearFrom[i] = clearTo[i] = 0;
        if ( IsProgram( names[i] ) ) {
            entry[i] = m.entry;
            ClearedPart( &m, &clearFrom[i], &clearTo[i] );
        } else {
            MarkMainFunctions( &m, main );
        }
        qsort( m.syms, m.count, sizeof( symbol_t ), CompareAddrs );
        for ( j = 0; j < m.count; j++ ) {
            if ( m.syms[j].isOwn && m.syms[j].isFunc ) {
                snprintf( label, sizeof( label ), ".Lname.%s.%s", names[i], m.syms[j].name );
                WriteText( label, m.syms[j].name );
            }
        }
        printf( "\t.section\t.rodata.%s_functions,\"\",@\n\t.p2align\t2, 0x0\n\t.type\t%s_functions,@object\n%s_functions:\n", names[i], names[i], names[i] );
        for ( j = 0; j < m.count; j++ ) {
            symbol_t    n = m.syms[j];
            const char  *native, *shape;

            if ( !n.isOwn || !n.isFunc ) {
                continue;
            }
            n.name = n.addr == m.entry ? "main" : n.name;       // a program's start-up code becomes its main
            native = NativeName( &m, &n );
            snprintf( label, sizeof( label ), "__wrap_%s", native );
            native = ShapeOf( label ) ? label : native;         // what comes before a function comes before calls through pointers too
            shape = ShapeOf( native );
            if ( shape ) {
                printf( "\t.functype\t%s %s\n", native, shape );
            }
            printf( "\t.int32\t%u\n\t.int32\t%s\n\t.int32\t.Lname.%s.%s\n", n.addr, shape ? native : "0", names[i], m.syms[j].name );
        }
        printf( "\t.int32\t0\n\t.int32\t0\n\t.int32\t0\n\t.size\t%s_functions, . - %s_functions\n", names[i], names[i] );
        printf( "\t.section\t.rodata.%s_ranges,\"\",@\n\t.p2align\t2, 0x0\n\t.type\t%s_ranges,@object\n%s_ranges:\n", names[i], names[i], names[i] );
        FindRanges( &m );
        for ( j = 0; j < rangeCount; j++ ) {
            printf( "\t.int32\t%u\n\t.int32\t%u\n\t.int32\t%d\n", ranges[j].from, ranges[j].to, ranges[j].kind );
        }
        printf( "\t.int32\t%u\n\t.int32\t0\n\t.int32\t0\n\t.size\t%s_ranges, . - %s_ranges\n", moduleEnd, names[i], names[i] );
        free( m.syms );
    }
    for ( i = 0; i < count; i++ ) {
        const char  *file;
        unsigned    offset, base;
        char        whole[64];

        DiscPlace( names[i], &file, &offset, &base );
        snprintf( label, sizeof( label ), ".Lmodule.%s", names[i] );
        WriteText( label, names[i] );
        snprintf( label, sizeof( label ), ".Lfile.%s", names[i] );
        snprintf( whole, sizeof( whole ), "%s;1", file );
        WriteText( label, whole );
    }
    printf( "\t.section\t.rodata.portModules,\"\",@\n\t.p2align\t2, 0x0\n\t.globl\tportModules\n\t.type\tportModules,@object\nportModules:\n" );
    for ( i = 0; i < count; i++ ) {
        const char  *file;
        unsigned    offset, base;

        DiscPlace( names[i], &file, &offset, &base );
        printf( "\t.int32\t.Lmodule.%s\n\t.int32\t.Lfile.%s\n\t.int32\t%u\n\t.int32\t%u\n\t.int32\t%s_functions\n\t.int32\t%u\n\t.int32\t%u\n\t.int32\t%u\n\t.int32\t%s_ranges\n",
                names[i], names[i], offset, base, names[i], entry[i], clearFrom[i], clearTo[i], names[i] );
    }
    printf( "\t.zero\t36\n\t.size\tportModules, . - portModules\n" );
}

/* ===== Where the linker has put it ===== */

static void CheckLayout( void )
{
    char        line[4096], *name;
    unsigned    stackEnd = 0;

    while ( fgets( line, sizeof( line ), stdin ) ) {
        name = line + strlen( line );
        while ( name > line && ( name[-1] == '\n' || name[-1] == ' ' ) ) {
            *--name = 0;
        }
        while ( name > line && name[-1] != ' ' ) {
            name--;
        }
        if ( !strcmp( name, "gameStackEnd" ) ) {
            stackEnd = strtoul( line, NULL, 16 );
        }
    }
    if ( !stackEnd || stackEnd > 0x1000000 ) {
        Die( "what can be in a list of primitives ends at 0x%X: it has to lie below 16 MB (port/README.md, 3)", stackEnd );
    }
    printf( "the game's variables and its stack end at %.1f MB\n", stackEnd / 1048576.0 );
}

static void LoadGameModule( const char *name )
{
    module_t mainModule;

    kind = KIND_GAME;
    LoadModule( &module, name );
    if ( !IsProgram( name ) ) {
        LoadModule( &mainModule, "main" );
        MarkMainFunctions( &module, &mainModule );
    }
}

int main( int argc, char **argv )
{
    module_t mainModule;

    if ( argc == 9 && !strcmp( argv[1], "asm" ) ) {
        kind = !strcmp( argv[2], "game" ) ? KIND_GAME : !strcmp( argv[2], "psyq" ) ? KIND_PSYQ : KIND_OWN;
        if ( kind != KIND_OWN ) {
            LoadPsyqNames( argv[3] );
        }
        if ( kind == KIND_GAME ) {
            char *name;

            wrapped = malloc( ( strlen( argv[4] ) + 1 ) * sizeof( char * ) );
            for ( name = strtok( argv[4], " " ); name; name = strtok( NULL, " " ) ) {
                wrapped[wrappedCount++] = name;
            }
            LoadGameModule( argv[5] );
        }
        RewriteAsm( argv[6], argv[7], argv[8] );
    } else if ( argc >= 4 && !strcmp( argv[1], "link" ) ) {
        LoadPsyqNames( argv[2] );
        LoadModule( &mainModule, "main" );
        ReadCalls();
        WriteBridges();
        WriteTable( &mainModule, argc - 3, argv + 3 );
    } else if ( argc == 4 && !strcmp( argv[1], "ir" ) ) {
        LoadPsyqNames( argv[2] );
        LoadGameModule( argv[3] );
        RewriteIr();
    } else if ( argc == 2 && !strcmp( argv[1], "layout" ) ) {
        CheckLayout();
    } else {
        Die( "usage: wasmtool ir|asm|link|layout ..." );
    }
    return 0;
}
