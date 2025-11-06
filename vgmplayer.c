//VGMlib for NGPC
//NGPC C library for z80 driver that supports 
//playback of VGM files for background music and sound effects
//coded by winteriscoming
//special thanks to sodthor, mic_, and Ivan Mackintosh

#include "ngpc.h"
#include "library.h"
#include "vgmdriver.c"
#include "vgmplayer.h"

volatile bool VGMInstalled;


const unsigned char SOUND_OFF[] =
{
	0x50,0x9F,0x50,0xBF,0x50,0xDF,0x50,0xFF,0x50,0x9F,
	0x30,0x9F,0x30,0xBF,0x30,0xDF,0x30,0xFF,0x30,0x9F,
	0x61,0x9D,0x08,0x66,
};


volatile u8 controls[]={
	0x91,
	0x81,
	0x6e
};



const unsigned char zeros[17] =
{
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
};


volatile u32 bgm_loop_offset=0;
volatile u32 vgm_readpos_start=0;
volatile u32 vgm_readpos_end=0;
volatile u16 vgm_bgm_pause_timer=0;
volatile u16 vgm_readpos_start_sfx=0;
volatile u16 vgm_readpos_end_sfx=0;
volatile u16 vgm_sfx_pause_timer=0;
volatile u8 * currentSong;
volatile u8 * currentSFX;
volatile u8 play_sfx=0;
volatile u8 play_bgm=0;
volatile u8 bgm_header_offset=0;
volatile u8 sfx_header_offset=0;
volatile bgm_play_count=0;
volatile bgm_limited_play=0;
volatile bgm_play_counter=0;



volatile driver_start_pos=0;
volatile driver_transfer_count=0;

volatile driver_restored=0;

// volatile u8 * currentWav;
// volatile u8 play_wav=0;
// volatile u8 wav_phase=0;
// volatile u8 wav_readpos;
// volatile u8 wav_len=0;


// SysPlayWave
// u8 wave[];
// void SysPlayWave(u8 *wave)
// {
 // __asm(" extern large WAVE_OUT");
 // __asm(" ld xwa,(XSP+0x4)");
 // __asm(" ld xhl3,xwa");
 // //__asm(" ldl xhl3,_wave");
 // __asm(" ldb ra3,1");
 // __asm(" calr WAVE_OUT");
// }



// void LoadWav(u8*Wav_Data){
	// //BlockCopy(WAV_DATA_BUFFER, Wav_Data, Len);
	// //WAV_DATA_LEN=Len;
	// currentWav=Wav_Data;
	// //wav_len=Len;
    // play_wav=1;
	// //wav_readpos=0;
	// // restart z80
    // //SOUNDCPU_CTRL = 0x5555;
// }

/****************************************************
 * waitTime(u16 InputTimer)
 * 
 * Not used, pauses for the specified number of ticks
 * 
 ****************************************************/
void waitTime(u16 inputTimer){
	u16 timer=inputTimer;
	
	while(timer){
		timer--;
	}
	
}

/****************************************************
 * VGM_SendData()
 * 
 * Called every vblank to stream BGM and SFX data
 * to the Z80 buffer
 * 
 * Do not call this directly
 * 
 ****************************************************/
void VGM_SendData()
{
	u8 dataByte=0;
	u8 checkingData=1;
	bool EndLoopReached=0;
	
	if(!VGM_PULSE){  //Enable this to enforce no updates unless Z80 is ready - this does not seem necessary
		// if(play_wav){
			// SysPlayWave(currentWav);
			// play_wav=0;
			// waitTime(10000);
		// }
		if(play_bgm){
			if (vgm_bgm_pause_timer){
				vgm_bgm_pause_timer--;
				
			}
			else
			{
				// Loop until 0x61, 0x62, 0x63 or 0x66
				while(checkingData){
					// Read "start" for "end"-"start"+1 bytes
					// by default when start and end are the same, this will read one byte at a time, apart from
					// for 0x30/0x50 (music data?) blocks which will read two bytes, and 0x61 (wait) which will read three bytes
					dataByte=currentSong[vgm_readpos_end];
					switch(dataByte){
						case(VGM_COMMAND_NGPC_DATA)://0x30 vgm psg write command for NGPC has 1 data byte
						case(VGM_COMMAND_MUSIC_DATA)://0x50 vgm psg write command has 1 data byte
							vgm_readpos_end+=1;
							break;
						case(VGM_COMMAND_WAIT)://vgm wait command has 2 data bytes
							vgm_readpos_end+=2;
							checkingData=0;
							vgm_bgm_pause_timer=((currentSong[vgm_readpos_end] *0x100) + currentSong[vgm_readpos_end-1]);
							vgm_bgm_pause_timer=vgm_bgm_pause_timer/735;
							if (vgm_bgm_pause_timer) vgm_bgm_pause_timer--;
							break;
						case(VGM_COMMAND_WAIT_NTSC)://wait ntsc
						case(VGM_COMMAND_WAIT_PAL)://wait pal
							checkingData=0;
							vgm_bgm_pause_timer=0;
							break;
						case(VGM_COMMAND_END)://end of vgm data has 0 data bytes
							// here, we loop back to the loop offset and carry on
							EndLoopReached=1;
							checkingData=0;
							break;
						default:
							vgm_readpos_end++;
					}
				}
				
				if(play_bgm)
				{
					BlockCopy(VGM_DATA_BUFFER, currentSong+vgm_readpos_start, vgm_readpos_end-vgm_readpos_start+1);
					if(EndLoopReached)
					{
						if (bgm_limited_play){
							if(++bgm_play_counter<bgm_play_count)
							{
								vgm_readpos_start=bgm_loop_offset;
								vgm_readpos_end=vgm_readpos_start;
							}
							else
							{
								VGM_StopBGM();
							}
						} 
						else
						{
							vgm_readpos_start=bgm_loop_offset;
							vgm_readpos_end=vgm_readpos_start;
						}
					}
					else
					{
						vgm_readpos_start=vgm_readpos_end+1;
						vgm_readpos_end=vgm_readpos_start;
					}
				}
			
			}
		}

		
		if(play_sfx){
			if (vgm_sfx_pause_timer){
				vgm_sfx_pause_timer--;
				
			}
			else
			{
				checkingData=1;
				
				vgm_readpos_end_sfx=vgm_readpos_start_sfx;
				
				while(checkingData){
					dataByte=currentSFX[vgm_readpos_end_sfx];
					switch(dataByte){
						case(VGM_COMMAND_MUSIC_DATA)://0x50 vgm psg write command has 1 data byte
							vgm_readpos_end_sfx+=1;
							break;
						case(VGM_COMMAND_WAIT)://vgm wait command has 2 data bytes
							vgm_readpos_end_sfx+=2;
							checkingData=0;
							vgm_sfx_pause_timer=(((currentSFX[vgm_readpos_end_sfx] *0x100) + currentSFX[vgm_readpos_end_sfx-1])/735);
							if (vgm_sfx_pause_timer>2) vgm_sfx_pause_timer--;
							break;
						case(VGM_COMMAND_WAIT_NTSC)://wait ntsc
						case(VGM_COMMAND_WAIT_PAL)://wait pal
							checkingData=0;
							vgm_sfx_pause_timer=0;
							break;
						case(VGM_COMMAND_END)://end of vgm data has 0 data bytes
							vgm_readpos_end_sfx=sfx_header_offset;
							vgm_readpos_start_sfx=sfx_header_offset;
							checkingData=0;
							play_sfx=0;
							VGM_DATA_BUFFER_SFX_1ST_BYTE=0;
							break;
						default:
							vgm_readpos_end_sfx++;
					}
				}
				
				if(play_sfx)
				{
					BlockCopy(VGM_DATA_BUFFER_SFX, currentSFX+vgm_readpos_start_sfx, vgm_readpos_end_sfx-vgm_readpos_start_sfx+1);
					vgm_readpos_start_sfx=vgm_readpos_end_sfx+1;
				}
				
				
			}
		}
		
		VGM_PULSE++;
	}
	
}

/****************************************************
 * VGM_PlaySFX(*SFX_Data, bool givePriority)
 * 
 * Plays a VGM stream as a sound effect
 *
 * Plays the stream once and once only without
 * affecting the BGM. SFX will have priority over
 * BGM
 * 
 * Optionally proivde the givePriority flag to
 * interrupt any other running SFX and replace with
 * this one. If not set, then SFX will not trigger
 * if the driver is already playing a SFX stream
 * 
 * SFX data seems to work better with the header
 * stripped. Not sure whether this is my imagination
 * though :/
 * 
 ****************************************************/
void VGM_PlaySFX(u8*SFX_Data, bool givePriority)
{
	if(!play_sfx || givePriority){
		currentSFX=SFX_Data;
		play_sfx=1;
		//variables for start and end position
		//these are set according to offsets for vgm header data
		//The loop point indicator is ignored for SFX
		if(currentSFX[0]==VGM_HEADER_INDICATOR){
			//data has header, so set offset to 0x40
			sfx_header_offset=VGM_HEADER_DATA_OFFSET+currentSFX[VGM_HEADER_DATA_OFFSET];
		}else{
			//data has no header, so set offset to zero
			sfx_header_offset=0x00;
		}

		vgm_readpos_start_sfx=sfx_header_offset;
		vgm_readpos_end_sfx=sfx_header_offset;

		vgm_sfx_pause_timer=0;
	}
   
}

/****************************************************
 * VGM_PlayBGM()
 * 
 * Starts the currently loaded BGM stream
 * 
 * Not to be called directly use VGM_PlayBGM_Once(),
 * VGM_PlayBGM_X_Times() and VGM_PlayBGM_Loop()
 * instead
 * 
 ****************************************************/
void VGM_PlayBGM(){
	//check if data has VGM header -is first byte V (0x56)?
	// Should probably check the first four bytes (which should be "Vgm " - including the space) for completeness
	if(currentSong[0]==VGM_HEADER_INDICATOR){
		// data has header, so set music start offset to the position specified at
		// VGM_HEADER_DATA_OFFSET
		bgm_header_offset=(u32)VGM_HEADER_DATA_OFFSET+currentSong[VGM_HEADER_DATA_OFFSET];
		// The loop position is specified by the value in VGM_HEADER_LOOP_OFFSET
		bgm_loop_offset=VGM_HEADER_LOOP_OFFSET+currentSong[VGM_HEADER_LOOP_OFFSET];
   	}else{
		//data has no header, so set offset to zero
		bgm_header_offset=0x00;
		bgm_loop_offset=0x00;
   	}
   
	vgm_readpos_start=bgm_header_offset;
	vgm_readpos_end=bgm_header_offset;
	
	vgm_bgm_pause_timer=0;
	
	play_bgm=1;
   
   
}

/****************************************************
 * VGM_PlayBGM_Once(*BGM_Data)
 * 
 * Starts a VGM stream as background music
 * 
 * Will play the stream once
 * 
 ****************************************************/
void VGM_PlayBGM_Once(u8*BGM_Data)
{

	bgm_play_counter=0;
	bgm_limited_play=1;
	bgm_play_count=1;
	currentSong=BGM_Data;
	VGM_PlayBGM();
	
}


/****************************************************
 * 
 * VGM_PlayBGM_X_Times(*BGM_Data, loop_point, num_times)
 * 
 * Starts a VGM stream as backgound music
 * 
 * Call this to play BGM a set number of times
 * 
 * THe loop_point paramater is ignored but kept in
 * for compatibility with legacy code
 * 
 ****************************************************/
void VGM_PlayBGM_X_Times(u8*BGM_Data, u32 loop_point, u8 num)
{
	bgm_play_count=num;
	bgm_play_counter=0;
	currentSong=BGM_Data;
	bgm_limited_play=1;
	VGM_PlayBGM();
}


/****************************************************
 * 
 * VGM_PlayBGM_Loop(*BGM_Data, loop_point)
 * 
 * Starts a VGM stream as backgound music
 * 
 * Call this to play BGM indefinitely
 * 
 * THe loop_point paramater is ignored but kept in
 * for compatibility with legacy code
 * 
 ****************************************************/
void VGM_PlayBGM_Loop(u8*BGM_Data, u32 loop_point){
	bgm_limited_play=0;
	currentSong=BGM_Data;
	VGM_PlayBGM();
}


/****************************************************
 * 
 * VGM_StopBGM()
 * 
 * Stops the current background music
 * 
 * Will not stop any SFX
 * 
 ****************************************************/
void VGM_StopBGM(){
	play_bgm=0; 
	BlockCopy(VGM_DATA_BUFFER, SOUND_OFF, sizeof(SOUND_OFF));
}


/****************************************************
 * 
 * VGM_ResumeBGM()
 * 
 * Resumes the current background music steam if it
 * has been paused
 * 
 ****************************************************/
void VGM_ResumeBGM(){
	play_bgm=1;
}


/****************************************************
 * 
 * VGM_InstallSoundDriver()
 * 
 * Installs the VGM player driver
 * 
 ****************************************************/
void VGM_InstallSoundDriver(void){
   //stop the z80
   SOUNDCPU_CTRL = 0xAAAA;
   // copy driver
   BlockCopy(Z80_RAM, vgmdriver, sizeof(vgmdriver));
   //initialize variables
   vgm_bgm_pause_timer=0;
   vgm_readpos_start_sfx=0x40;
   vgm_readpos_end_sfx=0x3f;
   vgm_sfx_pause_timer=0;
   vgm_readpos_start=0x40;
   vgm_readpos_end=0x3f;
   play_bgm=0;
   play_sfx=0;
   driver_start_pos=0;
   driver_transfer_count=0;
   driver_restored=0;
   //play_wav=0;
   //wav_phase=0;
   //wav_readpos=0;
   
   // restart z80
   SOUNDCPU_CTRL = 0x5555;

   VGMInstalled = 1;
}


/****************************************************
 * VGM_RestoreSoundDriver()
 * 
 * Restores the sound driver
 * 
 * Doesn't actually appear to do anything much?
 * 
 ****************************************************/
void VGM_RestoreSoundDriver(void){
   //stop the z80
   //SOUNDCPU_CTRL = 0xAAAA;
   // copy driver
   if(!driver_transfer_count){
	   driver_restored=0;
	   driver_start_pos=0;
	   SOUNDCPU_CTRL = 0x5555;
	   
	   
   }
   if (!driver_restored){
	   //driver_start_pos +=0x7F*driver_transfer_count;
	   driver_transfer_count++;
	   
	   //BlockCopy(VGM_DATA_BUFFER, SOUND_OFF, sizeof(SOUND_OFF));
	   //BlockCopy(VGM_DATA_BUFFER_SFX, zeros, sizeof(zeros));
	   
	   //BlockCopy(Z80_RAM+0x310, zeros, sizeof(zeros));
       //BlockCopy(Z80_RAM+driver_start_pos, vgmdriver+driver_start_pos, 0x7F);
	   if (driver_transfer_count>=1){
		   driver_restored=1; 
		   //driver_start_pos=0;
		   driver_transfer_count=0;
		   // restart z80
           
           //SOUNDCPU_CTRL = 0x5555;
		   //SOUNDCPU_CTRL = 0x5555;
	   }
   
   }
   
}

/****************************************************
 * 
 * VGM_IsIntalled()
 * 
 * Exposes the VGMInstalled flag to the calling
 * framework
 * 
 ****************************************************/
bool VGM_IsInstalled()
{
	return VGMInstalled;
}

/****************************************************
 * 
 * VGM_IsPlaying()
 * 
 * Call to determine if background music is currently
 * playing
 * 
 ****************************************************/
bool VGM_IsPlaying()
{
	bool isPlaying;
	
	isPlaying=play_bgm;
	return isPlaying;
}