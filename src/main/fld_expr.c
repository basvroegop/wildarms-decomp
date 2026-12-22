// fld_expr.c -- the field script's expressions: map offsets, the operators and the variables they
// read and set, the flag bits
// Starts at file offset 0x3FFB4 of WILDARMS.EXE; split from fld_script.c (formerly 33EE8.c) in lane
// 136. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#include "common.h"
#include "main/main.h"

#include <rand.h>

s16 partySize;                      // .sbss common: this unit reaches it through $gp

/* ===== Script: map offsets, expressions, variables and flags ===== */

/* The expression evaluator: an operator byte (exprOps) and its operands; the operands that
   name a variable take a new value with set > 0. The flag bits gameFlags */

/*
================
Fld_MapPtr

p, moved up 64 KiB when it lies below the buffer of resource -4
================
*/
u8 *Fld_MapPtr( u8 *p )
{
    if ( p < (u8 *)Sys_GetResource( -4 ) ) {
        p += 0x10000;
    }
    return p;
}

/*
================
Fld_ScrTarget

The map data at the 16-bit offset at p (low byte first)
================
*/
u8 *Fld_ScrTarget( u8 *p )
{
    return Fld_MapPtr( (u8 *)fldMap.base + ( p[0] | ( p[1] << 8 ) ) );
}

/*
================
Fld_ScrBranch

Past the 16-bit offset at p when cond is 0, else its target
================
*/
u8 *Fld_ScrBranch( u8 *p, s32 cond )
{
    if ( cond != 0 ) {
        return Fld_ScrTarget( p );
    }
    return p + 2;
}

/*
================
Fld_ScrEval

Evaluates the script expression at *cursor: runs the operator its first byte names
(exprOps), which reads its operands past it
================
*/
s32 Fld_ScrEval( u8 **cursor )
{
    return exprOps[*( *cursor )++]( cursor, 0 );
}

/*
================
Fld_ExprConst

Script operand: a 16-bit signed constant (low byte first)
================
*/
s32 Fld_ExprConst( u8 **cursor, s32 set )
{
    u8 *p;

    p = *cursor;
    *cursor = p + 2;
    return (s16)( p[0] | ( p[1] << 8 ) );
}

/*
================
Fld_ExprResult

Script variable scriptResult: set from the next expression when set > 0
================
*/
s32 Fld_ExprResult( u8 **cursor, s32 set )
{
    if ( set > 0 ) {
        scriptResult = Fld_ScrEval( cursor );
    }
    return scriptResult;
}

/*
================
Fld_ExprRand

Script operand: a random number
================
*/
s32 Fld_ExprRand( u8 **cursor, s32 set )
{
    return rand();
}

/*
================
Fld_ExprVar

Script operand: a variable of scriptBlock (a negative number n is variable n + 20); with set > 0
it first takes the value of the expression after it
================
*/
s32 Fld_ExprVar( u8 **cursor, s32 set )
{
    s32 i;

    i = Fld_ScrEval( cursor );
    if ( i < 0 ) {
        i += 20;
    }
    if ( set > 0 ) {
        scriptBlock.vars[i].n = Fld_ScrEval( cursor );
    }
    return scriptBlock.vars[i].n;
}

/*
================
Game_SetFlag

Sets flag i of gameFlags
================
*/
void Game_SetFlag( s32 i )
{
    gameFlags[i / 32] |= 1 << ( i % 32 );
}

/*
================
Game_ClearFlag

Clears flag i of gameFlags
================
*/
void Game_ClearFlag( s32 i )
{
    gameFlags[i / 32] &= ~( 1 << ( i % 32 ) );
}

INCLUDE_ASM("asm/main/nonmatchings/fld_expr", Game_TestFlag);
#ifdef NON_MATCHING
/*
================
Game_TestFlag

Flag i of gameFlags: -1 when set, else 0

NON_MATCHING (exact, parked): byte-exact only with the single-use locals word and bit, which
keep GCC from folding the test into (word >> r) & 1; its siblings Game_SetFlag and
Game_ClearFlag match only without them. A temp that steers codegen (Section F), so open
Sweep 2 (2026-12-02): an if with return -1 / return 0, a ?:, the plain -( ( ... ) != 0 ), and a word
or a bit local alone all fold into the shift (850..1190 against 0); only both locals keep the and
Reviewed 2026-12-12: still parked; EU@cdk is 1 word off with these locals (counterpart ratio 0.70)
Lane 79: the EU counterpart is right (neighbours map 1:1, DC0/E04/E90 exact; the 0.70 is cdk's
branch for the != 0). EU's one word: it sets up gameFlags's address before the sll; the same with
?:, a bit = *word & mask local or gameFlags + i / 32 (an if/return: EU 19 words), so still parked
Lane 106: word = gameFlags then word += i / 32 (US 8, EU 7), word as a value local (US 3, EU 5),
bit declared first, u32 bit: none better than EU 1 word, so still parked
================
*/
s32 Game_TestFlag( s32 i )
{
    s32 *word;
    s32 bit;

    word = &gameFlags[i / 32];
    bit = 1 << ( i % 32 );
    return -( ( *word & bit ) != 0 );
}
#endif

/*
================
Fld_ExprFlag

Script variable: flag n of gameFlags (-1 and -2: the current actor's two flag ids), set or
cleared from the next expression when set > 0; flags from 0x500 on read as 0
================
*/
s32 Fld_ExprFlag( u8 **cursor, s32 set )
{
    s32 n;
    s32 value;

    n = Fld_ScrEval( cursor );
    if ( n == -1 ) {
        n = Fld_GetActor( Fld_ScrGetActor() )->def->showFlag;
    } else if ( n == -2 ) {
        n = Fld_GetActor( Fld_ScrGetActor() )->def->hideFlag;
    }
    if ( set > 0 ) {
        value = Fld_ScrEval( cursor );
    }
    if ( (u32)n < 0x500 ) {
        if ( set > 0 ) {
            if ( value != 0 ) {
                Game_SetFlag( n );
            } else {
                Game_ClearFlag( n );
            }
        }
        return Game_TestFlag( n );
    }
    return 0;
}

/*
================
Fld_ExprAddr

Script operand: the address of the map data at a 16-bit offset
================
*/
s32 Fld_ExprAddr( u8 **cursor, s32 set )
{
    u8 *p;

    p = *cursor;
    *cursor = p + 2;
    return (s32)Fld_MapPtr( (u8 *)fldMap.base + ( p[0] | ( p[1] << 8 ) ) );
}

/*
================
Fld_ExprPartySize

The party size partySize
================
*/
s16 Fld_ExprPartySize( void )
{
    return partySize;
}

/*
================
Fld_ExprGella

Script variable gameState.gella: set from the next expression when set > 0
================
*/
s32 Fld_ExprGella( u8 **cursor, s32 set )
{
    if ( set > 0 ) {
        gameState.gella = Fld_ScrEval( cursor );
    }
    return gameState.gella;
}

/*
================
Fld_ExprParty

Script variable: party slot n (set <= 0). With set > 0, n = -1 adds the character of the next
expression to the party at the leader's place (-1 when the party is full or has it), and
n = -2 takes it out (-1 when it was not in the party); the leader's record and
Fld_SetLeader follow the new first slot
================
*/
s32 Fld_ExprParty( u8 **cursor, s32 set )
{
    s32 id;
    s32 x;
    s32 z;
    s32 dir;
    s32 i;
    s32 j;
    s32 ch;

    id = Fld_ScrEval( cursor );
    if ( set > 0 ) {
        if ( id == -1 ) {
            id = Fld_ScrEval( cursor );
            if ( partySize == 3 ) {
                id = -1;
            } else {
                x = gameState.leader->body.x;
                z = gameState.leader->body.z;
                dir = gameState.leader->body.dir;
                for ( i = 0; i < partySize; i++ ) {
                    if ( gameState.party.ids[i] == id ) {
                        id = -1;
                        break;
                    }
                }
                if ( i >= partySize ) {
                    gameState.party.ids[partySize++] = id;
                    gameState.places[id].body.x = x;
                    gameState.places[id].body.z = z;
                    gameState.places[id].body.dir = dir;
                    if ( partySize >= 2 ) {
                        for ( j = 0; j < partySize; j++ ) {
                            gameState.partyRoles[gameState.party.ids[j]] = 1;
                        }
                        for ( ch = 0; ch < 3; ch++ ) {
                            if ( Game_FindInParty( ch ) == 0 && gameState.partyRoles[ch] != 0 ) {
                                gameState.party.ids[partySize++] = ch;
                                gameState.places[ch].body.x = x;
                                gameState.places[ch].body.z = z;
                                gameState.places[ch].body.dir = dir;
                            }
                        }
                        gameState.partyRoles[gameState.party.ids[0]] = 2;
                    }
                }
            }
        } else if ( id == -2 ) {
            id = Fld_ScrEval( cursor );
            for ( i = 0; i < partySize; i++ ) {
                if ( gameState.party.ids[i] == id ) {
                    for ( j = i; j < partySize - 1; j++ ) {
                        gameState.party.ids[j] = gameState.party.ids[j + 1];
                    }
                    gameState.party.ids[j] = -1;
                    gameState.partyRoles[id] = 0;
                    if ( --partySize == 1 ) {
                        gameState.partyRoles[gameState.party.ids[0]] = 0;
                    }
                    break;
                }
            }
            if ( i >= partySize ) {
                id = -1;
            }
        }
    } else {
        id = gameState.party.ids[id];
    }
    if ( gameState.party.ids[0] != -1 ) {
        gameState.leader = &gameState.places[gameState.party.ids[0]];
        Fld_SetLeader( gameState.party.ids[0] );
    }
    return id;
}

/*
================
Fld_ExprLevel

Script variable: level of character n (level), set from the next expression when set > 0
================
*/
s32 Fld_ExprLevel( u8 **cursor, s32 set )
{
    s32 n;

    n = Fld_ScrEval( cursor );
    if ( set > 0 ) {
        gameState.chars[n].level = Fld_ScrEval( cursor );
    }
    return gameState.chars[n].level;
}

/*
================
Fld_ExprExp

Script variable: exp of character n, set from the next expression when set > 0
================
*/
s32 Fld_ExprExp( u8 **cursor, s32 set )
{
    s32 n;

    n = Fld_ScrEval( cursor );
    if ( set > 0 ) {
        gameState.chars[n].exp = Fld_ScrEval( cursor );
    }
    return gameState.chars[n].exp;
}

/*
================
Fld_ExprCharFlags

Script variable: states of character n, set from the next expression when set > 0
================
*/
s32 Fld_ExprCharFlags( u8 **cursor, s32 set )
{
    s32 n;

    n = Fld_ScrEval( cursor );
    if ( set > 0 ) {
        gameState.chars[n].states = Fld_ScrEval( cursor );
    }
    return gameState.chars[n].states;
}

/*
================
Game_ChangeItem

The entry list gameState.items for the scripts: n 0 asks whether entry id is held (-1 when
it is, else 0); n > 0 adds one (up to 99 with the ones equipped, or into a free slot), n < 0
takes one away. 0 when that was done, else -1
================
*/
s32 Game_ChangeItem( s32 id, s32 n )
{
    s32 result;
    s32 full;
    s32 i;

    if ( n != 0 ) {
        full = 0;
        result = -1;
        for ( i = 0; i < 0x100; i++ ) {
            if ( gameState.items[i] == id && gameState.itemCounts[i] != 0 ) {
                if ( n > 0 ) {
                    if ( gameState.itemCounts[i] + Game_CountEquipped( id ) < 99 ) {
                        gameState.itemCounts[i]++;
                        result = 0;
                    } else {
                        full = 1;
                    }
                } else {
                    gameState.itemCounts[i]--;
                    result = 0;
                }
                break;
            }
        }
        if ( result != 0 && n > 0 && !full ) {
            for ( i = 0; i < 0x100; i++ ) {
                if ( gameState.itemCounts[i] == 0 ) {
                    gameState.items[i] = id;
                    gameState.itemCounts[i] = 1;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 0x100; i++ ) {
            if ( gameState.itemCounts[i] != 0 && id == gameState.items[i] ) {
                result = -1;
                break;
            }
        }
    }
    return result;
}

/*
================
Fld_ExprItem

Script variable: whether the entry named by the next expression is held (Game_ChangeItem). With
set, that expression is followed by an entry id: one of it is added, or taken away when the
first value was -2
================
*/
s32 Fld_ExprItem( u8 **cursor, s32 set )
{
    s32 value;

    value = Fld_ScrEval( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        return Game_ChangeItem( Fld_ScrEval( cursor ), set );
    }
    return Game_ChangeItem( value, 0 );
}

/*
================
Fld_ExprSpell

Script variable: whether character 2's list gameState.spells holds the entry named by the
next expression (-1 when it does). With set, that expression is followed by an entry id: it
is added into a free place (0xFF), or taken out when the first value was -2
================
*/
s32 Fld_ExprSpell( u8 **cursor, s32 set )
{
    s32 result;
    s32 value;
    s32 i;

    value = Fld_ScrEval( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        // RULE-EXCEPTION: R30, retail keeps the first value and the entry id in one register
        // (a2)
        value = Fld_ScrEval( cursor );
        result = -1;
        for ( i = 0; i < 64; i++ ) {
            if ( gameState.spells[i] == value ) {
                result = 0;
                if ( set <= 0 ) {
                    gameState.spells[i] = 0xFF;
                }
                break;
            }
        }
        if ( result != 0 && set > 0 ) {
            for ( i = 0; i < 64; i++ ) {
                if ( gameState.spells[i] == 0xFF ) {
                    gameState.spells[i] = value;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 64; i++ ) {
            if ( gameState.spells[i] == 0xFF ) {
                break;
            }
            if ( value == gameState.spells[i] ) {
                result = -1;
                break;
            }
        }
    }
    return result;
}

/*
================
Fld_ExprArm

Script variable: whether character 0's list gameState.arms holds the entry named by the
next expression (-1 when it does). With set, that expression is followed by an entry id: it
is added into a free place (0xFF), its bullets from armDefs, or taken out when the first
value was -2
================
*/
s32 Fld_ExprArm( u8 **cursor, s32 set )
{
    s32 result;
    s32 value;
    s32 i;

    value = Fld_ScrEval( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        // RULE-EXCEPTION: R30, retail keeps the first value and the entry id in one register
        // (a2), as in Fld_ExprSpell
        value = Fld_ScrEval( cursor );
        result = -1;
        for ( i = 0; i < 8; i++ ) {
            if ( gameState.arms[i].id == value ) {
                result = 0;
                if ( set <= 0 ) {
                    gameState.arms[i].id = 0xFF;
                }
                break;
            }
        }
        if ( result != 0 && set > 0 ) {
            for ( i = 0; i < 8; i++ ) {
                if ( gameState.arms[i].id == 0xFF ) {
                    gameState.arms[i].id = value;
                    gameState.arms[i].bullets =
                        armDefs[gameState.arms[i].id].bullets;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 8; i++ ) {
            if ( gameState.arms[i].id == 0xFF ) {
                break;
            }
            if ( value == gameState.arms[i].id ) {
                result = -1;
                break;
            }
        }
    }
    return result;
}

/*
================
Fld_ExprFastDraw

Script variable: whether character 1's list gameState.fastDraws holds the entry named by the
next expression (-1 when it does). With set, that expression is followed by an entry id: it
is added into a free place (0xFF) with its fastDrawDefs count, or taken out when the first value
was -2
================
*/
s32 Fld_ExprFastDraw( u8 **cursor, s32 set )
{
    s32 value;
    s32 result;
    s32 i;

    value = Fld_ScrEval( cursor );
    if ( set != 0 ) {
        if ( value == -2 ) {
            set = -set;
        }
        // RULE-EXCEPTION: R30, retail keeps the first value and the entry id in one register
        // (a1); a separate id local moves 18 words
        value = Fld_ScrEval( cursor );
        result = -1;
        for ( i = 0; i < 16; i++ ) {
            if ( gameState.fastDraws[i].id == value ) {
                result = 0;
                if ( set <= 0 ) {
                    gameState.fastDraws[i].id = 0xFF;
                }
                break;
            }
        }
        if ( result != 0 && set > 0 ) {
            for ( i = 0; i < 16; i++ ) {
                if ( gameState.fastDraws[i].id == 0xFF ) {
                    gameState.fastDraws[i].id = value;
                    gameState.fastDraws[i].cost = fastDrawDefs[value & 0xF].cost;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 16; i++ ) {
            if ( gameState.fastDraws[i].id == 0xFF ) {
                break;
            }
            if ( value == gameState.fastDraws[i].id ) {
                result = -1;
                break;
            }
        }
    }
    return result;
}

/*
================
Fld_ExprTool

Script variable: whether a character holds tool id (the next expression; tools, 0xFF for an
empty place), -1 when one does. With set, that expression is followed by the tool: it is given
to its owner (character id / 4) in a free place, or taken away when the first value was -2
(the others move up, and tool with them); 0 once done, else -1
================
*/
s32 Fld_ExprTool( u8 **cursor, s32 set )
{
    gameChar_t *ch;
    s32 id;
    s32 result;
    s32 i;
    s32 j;
    s32 k;

    id = Fld_ScrEval( cursor );
    if ( set != 0 ) {
        if ( id == -2 ) {
            set = -set;
        }
        id = Fld_ScrEval( cursor );
        result = -1;
        for ( i = 0; i < 3; i++ ) {
            ch = &gameState.chars[i];
            for ( j = 0; j < 4; j++ ) {
                if ( ch->tools[j] == id ) {
                    if ( set <= 0 ) {
                        for ( k = j; k < 3; k++ ) {
                            ch->tools[k] = ch->tools[k + 1];
                            if ( ch->tool == k && k != 0 ) {
                                ch->tool--;
                            }
                        }
                        ch->tools[k] = 0xFF;
                        if ( ch->tool == k && k != 0 ) {
                            ch->tool--;
                        }
                    }
                    result = 0;
                    break;
                }
            }
        }
        if ( result != 0 && set > 0 ) {
            i = id / 4;
            ch = &gameState.chars[i];
            for ( j = 0; j < 4; j++ ) {
                if ( ch->tools[j] == 0xFF ) {
                    ch->tools[j] = id;
                    result = 0;
                    break;
                }
            }
        }
    } else {
        result = 0;
        for ( i = 0; i < 3; i++ ) {
            ch = &gameState.chars[i];
            for ( j = 0; j < 4; j++ ) {
                if ( ch->tools[j] == 0xFF ) {
                    break;
                }
                if ( id == ch->tools[j] ) {
                    result = -1;
                    break;
                }
            }
        }
    }
    return result;
}

/*
================
Fld_ExprEq

Script operator: a == b (-1 for true)
================
*/
s32 Fld_ExprEq( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return -( a == b );
}

/*
================
Fld_ExprNe

Script operator: a != b (-1 for true)
================
*/
s32 Fld_ExprNe( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return -( a != b );
}

/*
================
Fld_ExprGt

Script operator: a > b (-1 for true)
================
*/
s32 Fld_ExprGt( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return -( a > b );
}

/*
================
Fld_ExprGe

Script operator: a >= b (-1 for true)
================
*/
s32 Fld_ExprGe( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return -( a >= b );
}

/*
================
Fld_ExprLt

Script operator: a < b (-1 for true)
================
*/
s32 Fld_ExprLt( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return -( a < b );
}

/*
================
Fld_ExprLe

Script operator: a <= b (-1 for true)
================
*/
s32 Fld_ExprLe( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return -( a <= b );
}

/*
================
Fld_ExprAnd

Script operator: a & b
================
*/
s32 Fld_ExprAnd( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a & b;
}

/*
================
Fld_ExprOr

Script operator: a | b
================
*/
s32 Fld_ExprOr( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a | b;
}

/*
================
Fld_ExprXor

Script operator: a ^ b
================
*/
s32 Fld_ExprXor( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a ^ b;
}

/*
================
Fld_ExprNot

Script operator: !a (1 for true, unlike the comparisons)
================
*/
s32 Fld_ExprNot( u8 **cursor, s32 set )
{
    return Fld_ScrEval( cursor ) == 0;
}

/*
================
Fld_ExprAdd

Script operator: a + b
================
*/
s32 Fld_ExprAdd( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a + b;
}

/*
================
Fld_ExprSub

Script operator: a - b
================
*/
s32 Fld_ExprSub( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a - b;
}

/*
================
Fld_ExprMul

Script operator: a * b
================
*/
s32 Fld_ExprMul( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a * b;
}

/*
================
Fld_ExprDiv

Script operator: a / b
================
*/
s32 Fld_ExprDiv( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a / b;
}

/*
================
Fld_ExprMod

Script operator: a % b
================
*/
s32 Fld_ExprMod( u8 **cursor, s32 set )
{
    s32 a;
    s32 b;

    a = Fld_ScrEval( cursor );
    b = Fld_ScrEval( cursor );
    return a % b;
}

/*
================
Fld_ScrEvalSet

Evaluates the script expression at *cursor like Fld_ScrEval, passing set to its operator
================
*/
s32 Fld_ScrEvalSet( u8 **cursor, s32 set )
{
    return exprOps[*( *cursor )++]( cursor, set );
}
