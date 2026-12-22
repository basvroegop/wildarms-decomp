// snd_driver.h -- what snd_driver.c defines: the sound driver (VABs, sequences, XA tracks, sounds)

#ifndef MAIN_SND_DRIVER_H
#define MAIN_SND_DRIVER_H

#include "common.h"
#include <libcd.h>
#include "main/game_state.h"

// The sound ids of Snd_Request and Snd_PlayMusic: the low 12 bits index a table (the sounds
// through sfxIndex, the tunes), the bits above are requests; in a tune id they are the track's
// flags (TRACKF_*) shifted up 16 (invented names, R7)
#define SND_INDEX               0xFFF       // the sound or tune
#define SND_FULL_VOL            0x2000      // music: the master volume to full
#define SND_FAST_FADE           0x4000      // music: volume steps of 2
#define SND_NONE                0x40FFF     // music: does nothing
#define SND_FADE_OUT            0x10000     // music: fade the track out
#define SND_STOP                0x20000     // stop the sound or track
#define SND_MAP                 0x40000     // the map's sounds (sound bank 2), or its sequence
                                            // (TRACKF_MAP << 16)
#define SND_XA                  0x80000     // a tune on track 1 (sounds) or an XA track
                                            // (TRACKF_XA << 16)
#define SND_HOLD                0x100000    // toggles TRACKF_HOLD of track 1
#define SND_FADE_IN             0x200000    // music: fade the track in

// sndTrack_t.flags (invented names, R7)
#define TRACKF_MAP              0x4         // the sequence is the map's (files -9, -16), not the
                                            // common one in file -8 after the VAB headers
#define TRACKF_XA               0x8         // an XA track on the CD (Snd_StepXa), not a sequence
#define TRACKF_HOLD             0x10        // the XA track waits before it plays (state -1)
#define TRACKF_LOADED           0x40        // the sequence is unpacked already

// sndFlags (sys_main.h), the Sound page's switches "SE OFF ON", "BGM OFF ON" (soundSwitchLabels)
#define SNDF_SE                 0x1         // sound effects
#define SNDF_BGM                0x2         // the sequenced music

#define SND_VOL_MAX             127         // libsnd's full volume
#define SND_VOL_XA              116         // an XA track's full volume
#define SND_VOICES              24          // the SPU's voices
#define SND_VABS                10          // vabIds
#define SND_SEQS                25          // sequences in a sequence file
#define SND_TEST_TUNES          29          // the tunes of the sound test (Snd_StepSoundTest)

// An XA track on the CD (8 bytes; the tables xaTracks and xaTracksAlt, by tune; invented names,
// R7)
typedef struct {
    u8          file;       // the file in streamLocs (cd_file.h): the STR and IXA files
    u8          chan;       // the XA channel
    u8          loop;       // nonzero: loop at the end
    u8          unk_3;
    s32         length;     // the end, in sectors after the start (Snd_StepXa)
} sndXa_t;

// A music track (0x14 bytes; the two at sndTracks: [0] the music, [1] the second track of the
// SND_XA ids). Snd_SetTrack sets it from a tune id (invented names, R7)
typedef struct {
    s16         tune;       // -1 for none
    s16         flags;      // TRACKF_*
    s16         vol;        // the volume (Snd_SetTrackVolume)
    s16         volTarget;  // Snd_Tick moves vol toward it, volStep a frame
    s16         xaState;    // the XA state, -1..8 (Snd_StepXa)
    u8          unk_A[0x2];
    sndXa_t     xa;         // the XA track's file, channel and length (Snd_StartTrack)
} sndTrack_t;

/* snd_driver .sdata */
extern s16  vabCount;               // VABs opened by Snd_OpenVabs
extern s16  mapVabCount;            // and by Snd_OpenMapVabs
extern s16  seqCount;               // sequences in file -8 (Snd_InitTables)
extern s16  mapSeqCount;            // and in the map's (Snd_OpenMapVabs)
extern s16  sfxCount;               // sounds in sfxTable
extern s16  testSfx;                // the sound test's sound (Snd_StepSoundTest)
extern s16  testTune;               // and its tune

// .sbss commons this unit reaches through $gp (defined here). masterVol is the master volume
// pair, [0] now and [1] the target; a common, so [1] is absolute (aspsx 2.6x: no $gp+offset for
// commons)
extern s16  masterVol[2];
extern s16  volStep;                // the fade's step a frame (SND_FAST_FADE: 2)

// read only by this unit's C so far (owners open: .sbss/.bss commons)
extern u8   cdAudio;                // boot's setting byte 4; bit 0: the XA tracks play
extern s16  vabIds[SND_VABS];       // VAB ids, -1 for none: the common banks (Snd_OpenVabs),
                                    // then the map's
extern sndTrack_t sndTracks[2];
extern s16  seqIds[];               // SEQ access numbers, by tune (SsSeqOpen)
// unattributed game tables (0x80011A90-0x8001E50C)
extern sndXa_t xaTracks[];          // the XA track per tune (Snd_StartTrack)
extern sndXa_t xaTracksAlt[];       // the same for track 1 (Snd_StartTrack's alt)
extern u8   sfxIndex[];             // the first record in sfxTable, per sound id
extern sndSfx_t sfxTable[];         // the common sounds
// per voice (Snd_KeyOnSfx): the slot (0xFF for none), the bank, the sound record and its frames
extern u8   voiceSlots[SND_VOICES];
extern u8   voiceBanks[SND_VOICES];
extern sndSfx_t *voiceSfx[SND_VOICES];
extern u16  voiceFrames[SND_VOICES];    // frames left, 0 for no limit (Snd_Tick)
extern char seqAttrTable[];         // the SEQ attribute table (SsSetTableSize: 5 SEQs, 1 each)

//
// snd_driver.c
//
void Snd_Init( void );
void Snd_Quit( void );
void Snd_SetMono( s32 mono );       // SsSetMono or SsSetStereo
void Snd_OpenVabs( void );
void Snd_SetupSfx( s16 vabId, sndSfx_t *sfx, u8 mask, s32 setVol );
void Snd_SetupSfxTables( s32 flags, s32 mask );
void Snd_OpenMapVabs( void );
void Snd_CloseMapVabs( void );
void Snd_InitTables( void );
void Snd_CloseVabs( void );
void Snd_ClearReverb( void );
void Snd_SetTrack( sndTrack_t *track, s32 id );
s32  Snd_GetMusic( void );
void Snd_StartTrack( sndTrack_t *track, s32 alt );
void Snd_StopTrack( sndTrack_t *track, s32 id );
void Snd_SetTrackVolume( sndTrack_t *track, s32 vol, s32 target );
void Snd_FadeOutTrack( sndTrack_t *track );
void Snd_FadeInTrack( sndTrack_t *track );
void Snd_StopXaTracks( void );
s32  Snd_GetXaState( void );
s32  Snd_StepXa( sndTrack_t *track );
void Snd_FadeOutXaTrack( void );
void Snd_Tick( void );
s32  Snd_StepXaTracks( void );
void Snd_PlayMusic( s32 id );
void Snd_KeyOnSfx( sndSfx_t *sfx, s32 bank, s32 slot, s32 left, s32 right );
void Snd_KeyOffSfx( sndSfx_t *sfx, s32 bank, s32 slot );
void Snd_PanSfx( sndSfx_t *sfx, s32 pan, s32 *left, s32 *right );
void Snd_Request( s32 id, s32 pan );
void Snd_PlayPanned( s32 id, s32 pan );
void Snd_Play( s32 id );
void Snd_StepSoundTest( s32 music, s32 step );

#endif /* MAIN_SND_DRIVER_H */
