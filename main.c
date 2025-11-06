//NGPC VGM demo of z80 driver that supports playback of VGM files for
//background music and sound effects
//demo coded by winteriscoming
//special thanks to sodthor, mic_, and Ivan Mackintosh

#include "ngpc.h"
#include "carthdr.h"
#include "library.h"

#include "bgm1.c"
#include "bgm2.c"
#include "explode.c"
#include "shoot.c"
#include "music/bb_intro.c"

void __interrupt myVBL()
{
    WATCHDOG = WATCHDOG_CLEAR;
    if (USR_SHUTDOWN) { SysShutdown(); while (1); }
    VGM_SendData();
}


void main()
{  
   u8 pausephase=0;
   u8 bgmphase=0;
   u8 sfxphase=0;
   u8 PlayCount;
   u8 prevJOYPAD;
   
   InitNGPC();
   SysSetSystemFont();
   
   VGM_InstallSoundDriver();
   //LoadWav((u8*)sndsample);
   
   //VGM_PlayBGM_Loop((u8*)test3_tuned, test3_tuned_loop_point);
   
   __asm("di");
		VBL_INT = myVBL;
   __asm("ei");
   
   ClearScreen(SCR_1_PLANE);
   ClearScreen(SCR_2_PLANE);
   SetBackgroundColour(RGB(255, 255, 255));
   
   //showImage(123,(SOD_IMG*)&images[0],CENTER,CENTER);
   SysSetSystemFont();
   
   //SetPalette(SCR_1_PLANE, 0, 0, 0, 0, RGB(15,15,15));
   PrintString(SCR_1_PLANE, 0, 6, 1, "VGM DEMO");
   
   PrintString(SCR_1_PLANE, 0, 3, 4, "A - CHANGE BGM");
   PrintString(SCR_1_PLANE, 0, 2, 6, "OPT - PAUSE BGM");
   PrintString(SCR_1_PLANE, 0, 3, 8, "B - PLAY SFX");
   PrintString(SCR_1_PLANE, 0, 3, 10, "PLAY ...    ");
   
   PrintString(SCR_1_PLANE, 0, 7, 14, "SFX: ");
   PrintString(SCR_1_PLANE, 0, 7, 12, "BGM: ");
   
   PlayCount=0;

   while(1){
	  
	  
	  PrintDecimal(SCR_1_PLANE, 0, 13, 12, bgmphase, 2);
	  
	  
	  PrintDecimal(SCR_1_PLANE, 0, 13, 14, !sfxphase, 2);

	  switch(PlayCount)
	  {
		case 0:
			PrintString(SCR_1_PLANE, 0, 3, 10, "PLAY ONCE   ");
			break;
		case 1:
			PrintString(SCR_1_PLANE, 0, 3, 10, "PLAY 2 TIMES");
			break;
		case 2:
			PrintString(SCR_1_PLANE, 0, 3, 10, "PLAY ON LOOP");
			break;
	  }
	  
	   
	   if (JOYPAD & J_OPTION  && !(prevJOYPAD & J_OPTION)){
		   
		   pausephase=!pausephase;
		   
		   if (pausephase)VGM_StopBGM();
		   else VGM_ResumeBGM();
		  
	   }
	   
	   if (JOYPAD & J_B && !(prevJOYPAD & J_B)){
		   
		   sfxphase=!sfxphase;
		   if (sfxphase)VGM_PlaySFX((u8*)explode,0);
		   else VGM_PlaySFX((u8*)shoot,1);
		   

	   }

	   	if (JOYPAD & J_LEFT && !(prevJOYPAD & J_LEFT)){
		   
			if(PlayCount==0)
			{
				PlayCount=2;
			}
			else
			{
				PlayCount--;
			}

	   }


	   	if (JOYPAD & J_RIGHT && !(prevJOYPAD & J_RIGHT)){
		   
			if(PlayCount==2)
			{
				PlayCount=0;
			}
			else
			{
				PlayCount++;
			}

	   }

	   if (JOYPAD & J_A && !(prevJOYPAD & J_A)){
		   //stop the z80
			//SOUNDCPU_CTRL = 0xAAAA;
			//VGM_InstallSoundDriver();
			//LoadWav((u8*)sndsample);
					// restart z80
				//SOUNDCPU_CTRL = 0x5555;
		   if(bgmphase<1){
			    bgmphase++;
		   }else{
			   bgmphase=0;
		   }
		   
		   switch(bgmphase)
		   {
				case 0:
					switch(PlayCount)
					{
						case 0:
							VGM_PlayBGM_Once((u8*)bb_intro);
							break;
						case 1:
							VGM_PlayBGM_X_Times((u8*)bb_intro,(u32)99,2);
							break;
						case 2:
							VGM_PlayBGM_Loop((u8*)bb_intro,(u32)99);
							break;
					}
					break;
				case 1:
					switch(PlayCount)
					{
						case 0:
							VGM_PlayBGM_Once((u8*)bgm2);
							break;
						case 1:
							VGM_PlayBGM_X_Times((u8*)bgm2,(u32)99,2);
							break;
						case 2:
							VGM_PlayBGM_Loop((u8*)bgm2,(u32)99);
							break;
					}
					break;
				default:
					break;
		   }
	   }
	   prevJOYPAD=JOYPAD;
	   

   }	   // never fall out of main!!!
}
