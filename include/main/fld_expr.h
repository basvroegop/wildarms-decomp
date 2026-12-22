// fld_expr.h -- what fld_expr.c defines: the expressions of the field script and the flag bits

#ifndef MAIN_FLD_EXPR_H
#define MAIN_FLD_EXPR_H

#include "common.h"

// a script operator (the table exprOps, indexed by the opcode byte): reads its operands at
// *cursor; set > 0 makes a variable take the value of the expression after it
typedef s32 (*exprOp_t)( u8 **cursor, s32 set );

extern exprOp_t    exprOps[];       // .data (still asm): the script operators

//
// fld_expr.c
//

/* ===== Script: map offsets, expressions, variables and flags ===== */
u8   *Fld_MapPtr( u8 *p );
u8   *Fld_ScrTarget( u8 *p );
u8   *Fld_ScrBranch( u8 *p, s32 cond );
s32  Fld_ScrEval( u8 **cursor );      // runs the script opcode at *cursor (exprOps)
s32  Fld_ExprConst( u8 **cursor, s32 set );
s32  Fld_ExprResult( u8 **cursor, s32 set );
s32  Fld_ExprRand( u8 **cursor, s32 set );
s32  Fld_ExprVar( u8 **cursor, s32 set );
void Game_SetFlag( s32 i );
void Game_ClearFlag( s32 i );
s32  Game_TestFlag( s32 i );                    // flag i of gameFlags: -1 when set
s32  Fld_ExprFlag( u8 **cursor, s32 set );
s32  Fld_ExprAddr( u8 **cursor, s32 set );
s16  Fld_ExprPartySize( void );
s32  Fld_ExprGella( u8 **cursor, s32 set );
s32  Fld_ExprParty( u8 **cursor, s32 set );
s32  Fld_ExprLevel( u8 **cursor, s32 set );
s32  Fld_ExprExp( u8 **cursor, s32 set );
s32  Fld_ExprCharFlags( u8 **cursor, s32 set );
s32  Game_ChangeItem( s32 id, s32 n );
s32  Fld_ExprItem( u8 **cursor, s32 set );
s32  Fld_ExprSpell( u8 **cursor, s32 set );
s32  Fld_ExprArm( u8 **cursor, s32 set );
s32  Fld_ExprFastDraw( u8 **cursor, s32 set );
s32  Fld_ExprEq( u8 **cursor, s32 set );
s32  Fld_ExprNe( u8 **cursor, s32 set );
s32  Fld_ExprGt( u8 **cursor, s32 set );
s32  Fld_ExprGe( u8 **cursor, s32 set );
s32  Fld_ExprLt( u8 **cursor, s32 set );
s32  Fld_ExprLe( u8 **cursor, s32 set );
s32  Fld_ExprAnd( u8 **cursor, s32 set );
s32  Fld_ExprOr( u8 **cursor, s32 set );
s32  Fld_ExprXor( u8 **cursor, s32 set );
s32  Fld_ExprNot( u8 **cursor, s32 set );
s32  Fld_ExprAdd( u8 **cursor, s32 set );
s32  Fld_ExprSub( u8 **cursor, s32 set );
s32  Fld_ExprMul( u8 **cursor, s32 set );
s32  Fld_ExprDiv( u8 **cursor, s32 set );
s32  Fld_ExprMod( u8 **cursor, s32 set );
s32  Fld_ScrEvalSet( u8 **cursor, s32 set );

#endif /* MAIN_FLD_EXPR_H */
