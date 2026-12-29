#include <stdio.h>
#include <stdlib.h>
#include <gccore.h>
#include <wiiuse/wpad.h>
#include "buttons.h"

static void *xfb = NULL;
static GXRModeObj *rmode = NULL;

//---------------------------------------------------------------------------------
int main(int argc, char **argv) {
//---------------------------------------------------------------------------------
	VIDEO_Init();
	WPAD_Init();

	rmode = VIDEO_GetPreferredMode(NULL);
	xfb = MEM_K0_TO_K1(SYS_AllocateFramebuffer(rmode));

	console_init(xfb, 20, 20, rmode->fbWidth, rmode->xfbHeight,
	              rmode->fbWidth * VI_DISPLAY_PIX_SZ);

	VIDEO_Configure(rmode);
	VIDEO_SetNextFramebuffer(xfb);
	VIDEO_SetBlack(false);
	VIDEO_Flush();

	VIDEO_WaitVSync();
	if (rmode->viTVMode & VI_NON_INTERLACE)
		VIDEO_WaitVSync();

	printf("\x1b[2J");
	printf("\x1b[2;2H");
	// code starts here
	printf("\t\t========Wii Button Checker=======\n\n");
	printf("\tBuilt by Nxtro7\n");

	int started = 0;
	int finished = 0;
	int button_index = 0;
	uint16_t curr_button = 1;
	int timer = 0;
	int start_timer = 180;

	while(SYS_MainLoop()){
		WPAD_ScanPads();
		u32 pressed = WPAD_ButtonsDown(0);

		if(pressed & WPAD_BUTTON_HOME && finished){
			return 0;
		}

		if(started == 0){
			printf("\x1b[2J");
			printf("\x1b[2;2H");
			printf("\t\t========Wii Button Checker=======\n\n");
			printf("\tBuilt by Nxtro7\n");
			printf("\x1b[6;2HStarting in %d...   ", (start_timer + 59) / 60);

			if (start_timer > 0) {
				start_timer--;
			} else {
				started = 1;
				button_index = 0;
				timer = 300;

				printf("\x1b[2J");
				printf("\x1b[2;2H");
				printf("Button Test\n\n");
				printf("Press the %s button\n", remote_button_names[button_index]);
			}
		} else if (!finished) {
			if(timer > 0){
				timer--;
			}

			printf("\x1b[8;2HTime: %d   ", (timer + 59) / 60);

			if(pressed == curr_button){
				printf("\x1b[10;2H%s button: WORKING\n",remote_button_names[button_index]);
				curr_button <<= 1;
				if(curr_button == 0x20) curr_button = 0x80;
				button_index++;
				timer = 300;

				if(button_index < REMOTE_BUTTON_COUNT){
					printf("\x1b[12;2HNext: Press %s\n", remote_button_names[button_index]);
				} else{
					finished = 1;
					printf("\x1b[12;2HAll buttons checked!\n");
					printf("Press HOME to exit.\n");
				}
			} else if(timer == 0){
				printf("\x1b[10;2H%s button: NOT WORKING\n", remote_button_names[button_index]);
				button_index++;
				timer = 300;

				if(button_index < REMOTE_BUTTON_COUNT){
					printf("\x1b[12;2HNext: Press %s \n",remote_button_names[button_index]);
				} else{
					finished = 1;
					printf("\x1b[12;2HAll buttons checked!\n");
					printf("Press HOME to exit.\n");
				}
			}
		}

		VIDEO_WaitVSync();
	}

	return 0;
}
