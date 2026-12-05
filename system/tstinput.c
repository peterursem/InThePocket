/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 2
	Due: Oct 19, 2026

	Test driver for the input module.
	input/tstinput.c
*/

#include <stdio.h>
#include <osbind.h>
#include "input.h"

int main(void)
{
	input_init();

	while(!has_input())
    {
		INT16 x, y;
		mse_pos(&x, &y);
		printf("Mse X: %3d, Y: %3d \r", x, y);
		fflush(stdout);
		Vsync();
	}
    printf("\nInput scan: %d\n", get_input());

	input_clean();
    return 0;
}