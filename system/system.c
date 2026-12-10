/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 3
	Due: Nov 13, 2026

	TOS System display and timer calls. These functions will eventually be replaced when TOS is
	thrown out in favour of a custom ROM.

	system/system.c
*/

#include "system.h"

#define SUPER_MODE 0x20

static UINT32 buffer[8064]; /* Extra 64 longs for 256 byte alignment */

extern long _trap_1_wl(short arg, long fn);

/* ==== Function: super ====

PURPOSE: Set the super stack pointer and enter or exit supervisor mode.

INPUT:  ssp(long) New super stack pointer location

OUTPUT: (long) Old super stack pointer location
*/
long Super(long ssp)
{
    /* Returns previous SSP (or 0/-1 depending on _do_super branch) */
    return _trap_1_wl(SUPER_MODE, ssp);
}

/* ==== Function: get_pbase ====

PURPOSE: Get the physical base address of the current screen buffer

INPUT: N/A

OUTPUT: (UINT32 *) Pointer to the screen buffer base
*/
UINT32 *get_pbase()
{
	long exit_ssp;
	UINT32 *pbase;

	exit_ssp = Super(0);
	pbase = asm_physbase();
	Super(exit_ssp);

	return pbase;
}

/* ==== Function: buff_256 ====

PURPOSE: Get the 256 byte aligned base address of the second framebuffer.

INPUT: N/A

OUTPUT: (UINT32 *) Pointer to the second framebuffer base
*/
UINT32 *buff_256()
{
	return (UINT32 *)(((UINT32)buffer + 255) & ~255); /* 256 byte align */

}

/* ==== Function: set_screen ====

PURPOSE: Set a new physical base address for the front frame buffer

INPUT: base (UINT32 *) Pointer to the new front buffer base

OUTPUT: N/A
*/
void set_screen(UINT32 *base)
{
	long old_ssp = Super(0);
	asm_set_screen(base);
	Super(old_ssp);
}

/* ==== Function: install_vector ====

PURPOSE: Install a new ISR vector in the table, return the old one for safety.

INPUT:	num (int) The vector number in the table to modify
	vector (Vector) The vector to place in the table

OUTPUT: (Vector) Previous vector at num in the table
*/
Vector install_vector(int num, Vector vector)
{
    Vector *vectp = (Vector *)((long)num << 2);

    long old_ssp = Super(0);

    Vector orig = *vectp;	/* Save original vector */
    *vectp = vector; /* Write new vector  */

    Super(old_ssp);
    return orig;
}