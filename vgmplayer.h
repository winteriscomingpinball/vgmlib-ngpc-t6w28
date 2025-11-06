//VGMlib for NGPC
//NGPC C library for z80 driver that supports 
//playback of VGM files for background music and sound effects
//coded by winteriscoming
//special thanks to sodthor, mic_, and Ivan Mackintosh

#ifndef _VGMPLAYER
#define _VGMPLAYER

#define VGM_PULSE                     (*(u8*)0x00BC)
#define VGM_DATA_BUFFER               (u8*)0x74D0
#define VGM_DATA_BUFFER_1ST_BYTE      (*(u8*)0x74D0)
#define VGM_DATA_BUFFER_SFX           (u8*)0x7550
#define VGM_DATA_BUFFER_SFX_1ST_BYTE  (*(u8*)0x7550)

/*
VGM HEADER
==========
ADDRESS 0x00            0x04            0x08            0x0C
------- --------------- --------------- --------------- ---------------
0x0000  "Vgm " ident    EoF offset  	Version	        SN76489 clock
0x0010	YM2413 clock	GD3 offset	    Total # samples Loop offset
0x0020	Loop # samples	Rate	        SN+FB+SNW+SF	YM2612 clock
0x0030	YM2151 clock	VGM data offset	Sega PCM clock	SPCM Interface
0x0040	RF5C68 clock	YM2203 clock	YM2608 clock	YM2610/B clock
0x0050	YM3812 clock	YM3526 clock	Y8950 clock     YMF262 clock
0x0060	YMF278B clock	YMF271 clock	YMZ280B clock	RF5C164 clock
0x0070	PWM clock	    AY8910 clock	AYT	AY Flags	VM+***+LB+LM
0x0080	GB DMG clock	NES APU clock	MultiPCM clock	uPD7759 clock
0x0090	OKIM6258 clock	OF+KF+CF+** 	OKIM6295 clock	K051649 clock
0x00A0	K054539 clock	HuC6280 clock	C140 clock	    K053260 clock
0x00B0	Pokey clock	    QSound clock	SCSP clock	    Extra Hdr ofs 
0x00C0	WSwan clock 	VSU clock	    SAA1099 clock	ES5503 clock
0x00D0	ES5506 clock	ES+chns+CD+**	X1-010 clock	C352 clock
0x00E0	GA20 clock	    Mikey clock	    UNUSED          UNUSED
0x00F0  UNUSED          UNUSED          UNUSED          UNUSED
VGM EXTRA HEADER
================
ADDRESS 0x00            0x04            0x08            0x0C
------- --------------- --------------- --------------- ---------------
0x0100 Header Size	    ChpClock Offset	ChpVol Offset				
*/

#define VGM_HEADER_INDICATOR 0x56
#define VGM_HEADER_SN76489_CLOCK 0x0C
#define VGM_HEADER_LOOP_OFFSET 0x1C
#define VGM_HEADER_DATA_OFFSET 0x34
#define VGM_EXTRA_HEADER_OFFSET 0xBC
#define VGM_HEADER_SAMPLE_COUNT 0x18
#define VGM_HEADER_GD3_OFFSET 0x14

/*
VGM COMMANDS
============
*/

#define VGM_COMMAND_NGPC_DATA 0x30
#define VGM_COMMAND_MUSIC_DATA 0x50
#define VGM_COMMAND_WAIT 0x61
#define VGM_COMMAND_WAIT_NTSC 0x62
#define VGM_COMMAND_WAIT_PAL 0x63
#define VGM_COMMAND_END 0x66

void VGM_SendData();

void VGM_PlaySFX(u8*SFX_Data, bool givePriority);

void VGM_PlayBGM();

void VGM_PlayBGM_Once(u8*BGM_Data);

void VGM_PlayBGM_X_Times(u8*BGM_Data, u32 loop_point, u8 num);

void VGM_PlayBGM_Loop(u8*BGM_Data, u32 loop_point);

void VGM_StopBGM();

void VGM_ResumeBGM();

void VGM_InstallSoundDriver(void);

void VGM_RestoreSoundDriver(void);

bool VGM_IsInstalled();

bool VGM_IsPlaying();

#endif