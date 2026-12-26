// mapscript.c -- looks through the scripts of a map, without running them
//
// reports/mapdata.md has the commands. A script goes different ways, which hang on the flags of the game; here all of them are
// gone, each once, or only those that it would go now, or those that the story leaves open. mapview.c looks for where a door leads to,
// treasure.c for what a chest gives, services.c for what somebody has to offer, and mapplaces.c for all of it in the maps that the party is
// not in, off the disc.
#include "common.h"
#include "main/main.h"
#include "mapscript.h"

#define SCRIPT_BRANCHES 32
#define SCRIPT_COMMANDS 600                         // no script of a door or a chest comes near it

enum { OP_RETURN = 0x00, OP_CALL = 0x01, OP_END = 0x02, OP_JUMP = 0x09, OP_BREAK = 0x0A, OP_IF = 0x0B, OP_WHILE = 0x0C, OP_ENDING = 0x24,
       OP_RESTART = 0x27, OP_COUNT = 0x29 };

// What follows each command: digits for so many bytes, o an address in the script, e an expression, t the target of Let and its
// value, s a text, m moves, b bytes up to 0xFF, and x what depends on the bytes before.
static const char *const operands[OP_COUNT] = {
    "", "o", "", "1x", "", "", "s", "", "t", "o", "o", "eo", "eo", "6x", "2x", "2", "2", "92", "5", "2m", "1x", "7", "1x", "1", "4",
    "3x", "1x", "92", "3", "3x", "6", "3x", "82", "3", "3", "2x", "", "5", "", "", "2"
};

static u8 *otherMap;                                // the data of one that the party is not in, or NULL

void Script_Use( u8 *data )
{
    otherMap = data;
}

s32 Script_IsOther( void )
{
    return otherMap != NULL;
}

static u8 *At( u32 address )
{
    return ( otherMap ? otherMap : mapDataBuffer ) + ( address - MAP_ADDRESS );
}

s32 Script_OfKind( s32 kind )
{
    return ( (u16 *)Script_Table( MAP_KIND_SCRIPTS ) )[kind];
}

// An address in the map's data, as Fld_MapPtr gives it: its lower half. That one notes in passing which data were asked for last
// (lastResource), and nothing of the game is to change here.
u8 *Script_At( s32 offset )
{
    return At( MAP_ADDRESS + (u16)( offset - MAP_ADDRESS ) );
}

void *Script_Table( s32 number )
{
    u32 address = ( (u32 *)At( MAP_ADDRESS + MAP_TABLES ) )[number];

    return address ? At( address ) : NULL;
}

s32 Script_CountTable( s32 number, s32 size, s32 most )
{
    const u8    *from = Script_Table( number ), *end = from + most * size;
    s32         i;

    for ( i = 0; i <= MAP_SOUNDS; i++ ) {
        const u8 *other = Script_Table( i );

        if ( other > from && other < end ) {
            end = other;
        }
    }
    return ( end - from ) / size;
}

u8 *Script_SkipExpression( u8 *p, s32 depth )
{
    s32 op = *p++;

    if ( depth > 24 ) {
        return p;
    }
    if ( op == 0x10 || op == 0x15 ) {               // a number, an address
        return p + 2;
    }
    if ( op == 0x11 || op == 0x12 || op == 0x20 || op == 0x21 ) {
        return p;
    }
    if ( op < 0x0F && op != 0x09 ) {
        p = Script_SkipExpression( p, depth + 1 );
    }
    return Script_SkipExpression( p, depth + 1 );
}

static u8 *SkipTarget( u8 *p )
{
    s32 op = *p++;
    s32 number;

    if ( op == 0x11 || op == 0x21 ) {               // the result, the money
        return Script_SkipExpression( p, 0 );
    }
    number = (s16)( p[1] | p[2] << 8 );
    if ( op == 0x22 && !( p[0] == 0x10 && ( number == -1 || number == -2 ) ) ) {
        return Script_SkipExpression( p, 0 );
    }
    return Script_SkipExpression( Script_SkipExpression( p, 0 ), 0 );
}

// The operands that depend on the ones before; p is behind the command's own byte, next behind what has been read.
static u8 *SkipTail( s32 op, u8 *p, u8 *next )
{
    s32 first = (s8)p[0];

    switch ( op ) {
    case 0x03:
        return next + ( first == 3 ? 10 : 0 );
    case OP_GOTO:
        return next + ( first == -4 || first == -3 || first == -2 );
    case 0x0E:
        return next + ( p[1] == 0xFF && ( first == -4 || first == -7 || first == -13 || first == -14 ) ? 2 : 0 );
    case 0x14:
        return next + ( first == -1 ? 8 : first == -3 ? 6 : first == -5 ? 2 : first == -10 || first == -11 ? 3 : first == -12 ? 6
                        : first == -15 ? 5 : 0 );
    case 0x16:
        if ( first == 3 ) {
            while ( *next++ != 0xFF ) {
            }
            return next;
        }
        return next + ( first == 8 || first == 9 ? 1 : first == 2 ? 2 : 0 );
    case 0x19:
    case 0x1D:
        return next + ( (s8)p[2] == -1 ? 3 : 0 );
    case 0x1A:
        if ( first == -1 || first == -2 ) {
            for ( ; next[0] != 0xFF || next[1] != 0xFF; next += first == -1 ? 4 : 18 ) {
            }
            return next + 2;
        }
        while ( *next++ != 0xFF ) {
        }
        return next;
    case 0x1F:
        return next + ( first != 0 ? 10 : 0 );
    case 0x23:
        return next + ( (s8)p[1] >= 0 ? 6 : 0 );
    }
    return next;
}

// The way that an If takes, worked out as the game does (Fld_ScrIf): only looking, nothing is set.
static s32 IsTrue( u8 *expression )
{
    return Fld_ScrEval( &expression ) != 0;
}

// The command behind the one at p, and in *to where else that one can go on, or NULL. Only for a byte below OP_COUNT.
static u8 *Behind( u8 *p, u8 **to )
{
    s32         op = *p;
    u8          *from = ++p;
    const char  *f;

    *to = NULL;
    for ( f = operands[op]; *f; f++ ) {
        switch ( *f ) {
        case 'o':
            if ( op != OP_CALL || p[0] != 0xFE || p[1] != 0xFF ) {
                *to = Script_At( p[0] | p[1] << 8 );
            }
            p += 2;
            break;
        case 'e':
            p = Script_SkipExpression( p, 0 );
            break;
        case 't':
            p = SkipTarget( p );
            break;
        case 's':
            while ( *p != 0 && *p < 0xFD ) {
                p += ( *p >= 0x81 && *p <= 0x9F ) || *p >= 0xE0 ? 2 : 1;
            }
            p++;
            break;
        case 'm':
            while ( *p != 0xFE && *p != 0xFF ) {
                p++;
            }
            p++;
            break;
        case 'x':
            p = SkipTail( op, from, p );
            break;
        default:
            p += *f - '0';
            break;
        }
    }
    return p;
}

static s32 Look( s32 offset, scriptLook_t look, void *more, s32 isNow )
{
    static u8   *branches[SCRIPT_BRANCHES];
    static u8   *known[SCRIPT_BRANCHES * 4];
    s32         count = 0, knownCount = 0, commands = 0, i;
    u8          *p;

    branches[count++] = Script_At( offset );
    while ( count > 0 ) {
        p = branches[--count];
        while ( commands++ < SCRIPT_COMMANDS ) {
            s32 op = *p;
            u8  *from = p + 1, *to;

            if ( op >= OP_COUNT ) {
                return 0;                           // no script: rather nothing than something wrong
            }
            if ( look( op, from, more ) ) {
                return 1;
            }
            if ( isNow && ( op == OP_IF || op == OP_WHILE ) ) {
                p = Script_SkipExpression( from, 0 );
                p = IsTrue( from ) ? p + 2 : Script_At( p[0] | p[1] << 8 );
                continue;
            }
            p = Behind( p, &to );
            if ( to != NULL ) {
                for ( i = 0; i < knownCount && known[i] != to; i++ ) {
                }
                if ( i == knownCount && knownCount < SCRIPT_BRANCHES * 4 && count < SCRIPT_BRANCHES ) {
                    known[knownCount++] = to;
                    branches[count++] = to;
                }
            }
            if ( op == OP_RETURN || op == OP_END || op == OP_JUMP || op == OP_BREAK || op == OP_ENDING || op == OP_RESTART ) {
                break;
            }
        }
    }
    return 0;
}

s32 Script_Look( s32 offset, scriptLook_t look, void *more )
{
    return Look( offset, look, more, 0 );
}

s32 Script_LookNow( s32 offset, scriptLook_t look, void *more )
{
    return Look( offset, look, more, 1 );
}

/* ===== The ways that the story leaves open ===== */

// The people of a town share their scripts: each one puts a number into variable 0 and calls the same piece, which opens this shop or that by
// it. So here calls return to where they came from, and variable 0 is followed. Of what a condition asks, only the flags of the game and the
// numbers in the script are known; whatever else it asks, for the player's answer, his money, who is in the party, both ways are gone.
#define CALLS           8
#define NOT_KNOWN       0x7FFFFFFF
#define PLACES          4096                        // twice of what the longest script needs
#define FLAGS           ( (s32)sizeof( gameFlags ) * 8 )

enum { EX_EQ, EX_NE, EX_GT, EX_GE, EX_LT, EX_LE, EX_AND, EX_OR, EX_XOR, EX_NOT, EX_ADD, EX_SUB, EX_MUL, EX_CONST = 0x10, EX_VAR = 0x13,
       EX_FLAG };

typedef struct {
    u8  *p;
    s32 variable;                                   // the first one, or NOT_KNOWN
    u8  *back[CALLS];                               // to where the calls return
    s32 calls;
    s32 isSure;                                     // no condition before it was open
} way_t;

static s32 anyTime;                                 // the flags are not known either
static u32 places[PLACES];                          // where a way has been, each with its variable and its calls

// The value of an expression, or NOT_KNOWN.
static s32 Worth( u8 *p, s32 variable, s32 depth )
{
    s32 op = *p++, a, b;

    if ( op == EX_CONST ) {
        return (s16)( p[0] | p[1] << 8 );
    }
    if ( depth > 24 || ( op > EX_MUL && op != EX_VAR && op != EX_FLAG ) ) {
        return NOT_KNOWN;
    }
    a = Worth( p, variable, depth + 1 );
    if ( op == EX_VAR ) {
        return a == 0 || a == -20 ? variable : NOT_KNOWN;
    }
    if ( op == EX_FLAG ) {                          // below 0: one of the script's own actor
        return a >= 0 && a < FLAGS && !anyTime ? Game_TestFlag( a ) : NOT_KNOWN;
    }
    if ( op == EX_NOT ) {
        return a == NOT_KNOWN ? a : !a;
    }
    b = Worth( Script_SkipExpression( p, 0 ), variable, depth + 1 );
    if ( op == EX_AND && ( a == 0 || b == 0 ) ) {   // whatever the other one is
        return 0;
    }
    if ( op == EX_OR && ( a == -1 || b == -1 ) ) {
        return -1;
    }
    if ( a == NOT_KNOWN || b == NOT_KNOWN ) {
        return NOT_KNOWN;
    }
    switch ( op ) {
    case EX_EQ:
        return -( a == b );
    case EX_NE:
        return -( a != b );
    case EX_GT:
        return -( a > b );
    case EX_GE:
        return -( a >= b );
    case EX_LT:
        return -( a < b );
    case EX_LE:
        return -( a <= b );
    case EX_AND:
        return a & b;
    case EX_OR:
        return a | b;
    case EX_XOR:
        return a ^ b;
    case EX_ADD:
        return a + b;
    case EX_SUB:
        return a - b;
    }
    return a * b;
}

// Whether a way has been here with the same variable and the same calls; notes it. 1 as well when there is no more room.
static s32 HasBeen( const way_t *way )
{
    u32 key = (u32)way->p * 31 + way->variable, i, at;

    for ( i = 0; i < way->calls; i++ ) {
        key = key * 0x01000193 + (u32)way->back[i];
    }
    key = key * 2 + way->isSure;
    key += key == 0;
    for ( i = 0, at = key * 0x9E3779B1u >> 20; i < PLACES && places[at]; i++, at = ( at + 1 ) % PLACES ) {
        if ( places[at] == key ) {
            return 1;
        }
    }
    if ( i < PLACES ) {
        places[at] = key;
    }
    return i == PLACES;
}

// let, behind the command: "variable 0 = ..."
static void FollowLet( way_t *way, u8 *let )
{
    if ( let[0] == EX_VAR ) {
        s32 number = Worth( let + 1, NOT_KNOWN, 0 );

        if ( number == 0 || number == -20 ) {
            way->variable = Worth( Script_SkipExpression( let + 1, 0 ), way->variable, 0 );
        }
    }
}

s32 Script_LookInStory( s32 offset, storyLook_t look, void *more, s32 isAnyTime )
{
    static way_t    ways[SCRIPT_BRANCHES];
    s32             count = 1, commands = 0;

    anyTime = isAnyTime;
    memset( places, 0, sizeof( places ) );
    ways[0] = (way_t){ .p = Script_At( offset ), .variable = NOT_KNOWN, .isSure = 1 };
    while ( count > 0 ) {
        way_t way = ways[--count];

        while ( way.p != NULL && commands++ < PLACES && !HasBeen( &way ) ) {
            u8  *from = way.p + 1, *to;
            s32 op = *way.p, worth;

            if ( op >= OP_COUNT ) {
                return 0;
            }
            if ( look( op, from, way.isSure, more ) ) {
                return 1;
            }
            way.p = Behind( way.p, &to );
            switch ( op ) {
            case OP_LET:
                FollowLet( &way, from );
                break;
            case OP_RETURN:
                way.p = way.calls > 0 ? way.back[--way.calls] : NULL;
                break;
            case OP_CALL:
                if ( to != NULL && way.calls < CALLS ) {
                    way.back[way.calls++] = way.p;
                    way.p = to;
                }
                break;
            case OP_IF:
            case OP_WHILE:
                worth = Worth( from, way.variable, 0 );
                if ( worth == NOT_KNOWN ) {
                    way.isSure = 0;
                    if ( count < SCRIPT_BRANCHES ) {
                        ways[count] = way;
                        ways[count++].p = to;
                    }
                } else if ( worth == 0 ) {
                    way.p = to;
                }
                break;
            case OP_JUMP:
            case OP_BREAK:
                way.p = to;
                break;
            case OP_END:
            case OP_ENDING:
            case OP_RESTART:
                way.p = NULL;
                break;
            }
        }
    }
    return 0;
}
