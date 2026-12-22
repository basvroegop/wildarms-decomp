// fld_load.h -- what fld_load.c defines: loading the common files, the leader's look and the map's
// block

#ifndef MAIN_FLD_LOAD_H
#define MAIN_FLD_LOAD_H

#include "common.h"

// The block of a map in CDSTG.BIN, its three parts one after the other: resource -4 (the map's data
// and program), resource -5 (its images) and resource -11 (its sounds) (invented names, R7)
#define MAPDATA_SIZE        0x15000
#define MAPIMAGES_SIZE      0x44000
#define MAPSOUNDS_SIZE      0x38000
#define MAPBLOCK_SIZE       ( MAPDATA_SIZE + MAPIMAGES_SIZE + MAPSOUNDS_SIZE )

//
// fld_load.c
//

// the common files
void Sys_LoadSyBin( void );
void Sys_LoadSyImages( void );
void Sys_LoadPcBin( void );
void Sys_LoadPcImages( void );

// the leader's look
void Sys_LoadChBin( void );
void Fld_ClearLeaderImage( void );
void Fld_ResetLeaderImage( void );

// the map's block
void Fld_SeekMap( void );
void Fld_ReadMap( void );
void Fld_SeekMapImages( void );
void Fld_ReadMapImages( void );
void Fld_MoveMap( void );
void Fld_LoadMapImages( s32 imagesOnly );
void Fld_RequestReload( void );

#endif /* MAIN_FLD_LOAD_H */
