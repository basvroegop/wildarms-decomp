// sys_res.h -- what sys_res.c defines: resuming the field, running OPENING.EXE, the resources and
// their buffers

#ifndef MAIN_SYS_RES_H
#define MAIN_SYS_RES_H

#include "common.h"

extern char             ut0FileName[];      // .sdata: "UT0", Menu_EnterOverlayScreen's directory
extern void             **syBuffer;         // .sdata: the fixed buffers of Sys_GetResource
                                            // (named after what it puts in them, R7)
extern u8               *vabBodyBuffer;
extern void             **pcBuffer;
extern u8               *newGameBuffer;
extern u8               *vabHeadBuffer;
extern u8               *seqBuffer;
extern u8               *mapDataBuffer;
extern void             **mapImagesBuffer;
extern u8               *mapSoundsBuffer;
extern u8               *mapCellsBuffer;
extern void             **chBuffer;
extern u8               *utBuffer;
extern void             *lastResource;      // .sbss commons: the last result of Sys_GetResource,
extern s32              mapImagesEnd;       // the entry of mapImagesBuffer after the map's images
                                            // (Fld_LoadMapImages: the images loaded + 6),
extern s32              lastMapResource;    // and the last 400..499 resource and its entry
extern s32              lastMapResourceEntry;

//
// sys_res.c
//

/* ===== Resuming the field, another program and the resources ===== */
void  Fld_ReloadMap( void );
void  Sys_LoadUtBin( s32 flag, s32 which );
void  Fld_Resume( s32 flag );               // flag: RUNF_BATTLE or RUNF_SCREEN
void  Sys_SeekStream( void );
void  Sys_ExecOpening( void );              // starts with ResetGraph and StopRCnt (main,
                                            // fld_script, menu_party)
void  Menu_EnterOverlayScreen( s32 arg0, s32 arg1, s32 arg2 );
void *Sys_GetResource( s32 id );
void *Sys_GetDevBuffer( s32 id );

#endif /* MAIN_SYS_RES_H */
