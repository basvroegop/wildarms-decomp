// mapscript.c -- looks through the scripts of the map the party is in, without running them
//
// reports/mapdata.md has the commands. A script goes different ways, which hang on the flags of the game; here all of them are
// gone, each once. mapview.c looks for where a door leads to, treasure.c for what a chest gives.
#include "common.h"
#include "main/main.h"
#include "mapscript.h"

#define SCRIPT_BRANCHES 32
#define SCRIPT_COMMANDS 600                         // no script of a door or a chest comes near it

enum { OP_RETURN = 0x00, OP_CALL = 0x01, OP_END = 0x02, OP_JUMP = 0x09, OP_BREAK = 0x0A, OP_ENDING = 0x24, OP_RESTART = 0x27, OP_COUNT = 0x29 };

// What follows each command: digits for so many bytes, o an address in the script, e an expression, t the target of Let and its
// value, s a text, m moves, b bytes up to 0xFF, and x what depends on the bytes before.
static const char *const operands[OP_COUNT] = {
    "", "o", "", "1x", "", "", "s", "", "t", "o", "o", "eo", "eo", "6x", "2x", "2", "2", "92", "5", "2m", "1x", "7", "1x", "1", "4",
    "3x", "1x", "92", "3", "3x", "6", "3x", "82", "3", "3", "2x", "", "5", "", "", "2"
};

// An address in the map's data, as Fld_MapPtr gives it. That one notes in passing which data were asked for last (lastResource),
// and nothing of the game is to change here.
u8 *Script_At( s32 offset )
{
    u8 *p = (u8 *)fldMap.base + offset;

    return p < mapDataBuffer ? p + 0x10000 : p;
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

s32 Script_Look( s32 offset, scriptLook_t look, void *more )
{
    static u8   *branches[SCRIPT_BRANCHES];
    static u8   *known[SCRIPT_BRANCHES * 4];
    s32         count = 0, knownCount = 0, commands = 0, i;
    u8          *p;

    branches[count++] = Script_At( offset );
    while ( count > 0 ) {
        p = branches[--count];
        while ( commands++ < SCRIPT_COMMANDS ) {
            s32         op = *p;
            u8          *from = p + 1, *to = NULL;
            const char  *f;

            if ( op >= OP_COUNT ) {
                return 0;                           // no script: rather nothing than something wrong
            }
            if ( look( op, from, more ) ) {
                return 1;
            }
            p = from;
            for ( f = operands[op]; *f; f++ ) {
                switch ( *f ) {
                case 'o':
                    if ( op != OP_CALL || p[0] != 0xFE || p[1] != 0xFF ) {
                        to = Script_At( p[0] | p[1] << 8 );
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
