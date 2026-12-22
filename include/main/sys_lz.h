// sys_lz.h -- what sys_lz.c defines: the LZSS expander

#ifndef MAIN_SYS_LZ_H
#define MAIN_SYS_LZ_H

#include "common.h"

// this unit's .sdata
extern s32  lzStreaming;        // nonzero while Sys_LzStepStream has more to expand

// .sbss commons this unit reaches through $gp: the LZSS stream of Sys_LzStartStream and
// Sys_LzStepStream
extern u8   *lzRingPos;         // the ring buffer position
extern u8   *lzIn;              // the compressed data still to read
extern RECT lzRect;             // the VRAM rect of the next LoadImage
extern u8   *lzOut;             // the position in lzBuf
extern u16  lzFlags;            // the flag bits still to use
extern s32  lzCount;            // bytes in lzBuf
extern s32  lzChunk;            // bytes per LoadImage
extern s32  lzLeft;             // bytes still to expand

// read only by this unit's C so far (owners open)
extern u8   lzBuf[];            // the LZSS stream's output, loaded to VRAM by Sys_LzStepStream

//
// sys_lz.c
//
void Sys_LzLoadImage( RECT *r, u8 *src );
void Sys_LzLoadSmallImage( RECT *rect, u8 *src );
void Sys_LzExpand( s32 *src, u8 *dst, s32 size );
void Sys_LzStartStream( RECT *rect, u8 *src, s32 size );
s32  Sys_LzStepStream( void );

#endif /* MAIN_SYS_LZ_H */
