// mapscript.h -- looking through a map's scripts (mapscript.c)
#ifndef PORT_MAPSCRIPT_H
#define PORT_MAPSCRIPT_H

enum { OP_LET = 0x08, OP_GOTO = 0x0D };             // the commands that somebody looks for

// Gets a command and the place of its operands; 1: it has found what it was looking for.
typedef s32 (*scriptLook_t)( s32 op, u8 *operands, void *more );

s32 Script_Look( s32 offset, scriptLook_t look, void *more );   // at every command, until look gives 1: then it gives 1 too
u8  *Script_At( s32 offset );                       // an address in the map's data
u8  *Script_SkipExpression( u8 *p, s32 depth );     // depth: 0

#endif
