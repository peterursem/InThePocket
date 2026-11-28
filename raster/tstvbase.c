/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 5
	Due: Dec 9, 2026

	Test driver for get_video_base and set_video_base.

	raster/tstvbase.c
*/

#include "raster.h"
#include <osbind.h>
#include <stdio.h>

int main()
{
	long old_ssp = Super(0);
	UINT32 * pb = Physbase();
	UINT32 * pb1 = get_video_base();

	if(pb==pb1) printf("yay!");
	fflush(stdout);
	

	Super(old_ssp);

	Cnecin();
	return 0;
}
