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

#include "system.h"
#include <osbind.h>
#include <stdio.h>

int main()
{
	long old_ssp;

	UINT32 *pb;
	UINT32 *pb1;
	UINT32 *pb2;

	printf("asm_physbase and get_pbase match Physbase: ");
	fflush(stdout);

	pb = Physbase();
	pb1 = get_pbase();

	old_ssp = Super(0);
	pb2 = asm_physbase();
	Super(old_ssp);

	if(pb==pb1 && pb1==pb2) printf("Passed\n");
	else printf("FAILED\n");
	fflush(stdout);
	
	printf("Testing asm_set_screen: ");
	fflush(stdout);

	pb2 = buff_256();

	if(pb==pb2) printf("Error, Physbase already at back buffer\n");

	old_ssp = Super(0);
	asm_set_screen(pb2);
	Super(old_ssp);
	pb1 = get_pbase();

	if(pb1==pb2) printf("Passed\n");
	else printf("FAILED\n");
	fflush(stdout);

	printf("Testing set_screen: ");
	fflush(stdout);

	set_screen(pb);
	pb1 = get_pbase();

	if(pb1==pb) printf("Passed\n");
	else printf("FAILED\n");
	fflush(stdout);

	Cnecin();
	return 0;
}
