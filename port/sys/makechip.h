// makechip.h -- a second sound chip (makechip.c), as the game may be playing on the first: whoever includes this file has the functions of the chip (port.h)
// from that one
#ifndef SYS_MAKECHIP_H
#define SYS_MAKECHIP_H

#include "port.h"
#define Spu_Init            MakeChip_Init
#define Spu_Set             MakeChip_Set
#define Spu_Get             MakeChip_Get
#define Spu_Write           MakeChip_Write
#define Spu_Leave           MakeChip_Leave
#define Spu_Render          MakeChip_Render

void Spu_Init( void );
void Spu_Set( int reg, int value );
int  Spu_Get( int reg );
void Spu_Write( int addr, const void *data, int size );
void Spu_Leave( unsigned voices );
void Spu_Render( short *out, const short *stream, const int *instead, int count );

#endif
