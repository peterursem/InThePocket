/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 3
	Due: Nov 13, 2026

	Header file for the system.c file. Contains function prototypes for the functions in system.c.
	These functions will eventually be replaced when TOS is thrown out in favour of a custom ROM.

	system/system.h
*/

#ifndef SYSTEM_H
#define SYSTEM_H

#include "../types.h"

/* ==== Function: get_pbase ====

PURPOSE: Get the physical base address of the current screen buffer

NOTE: RUN IN SUPER

INPUT: N/A

OUTPUT: (UINT32 *) Pointer to the screen buffer base
*/
UINT32 *asm_physbase();

/* ==== Function: get_pbase ====

PURPOSE: Get the physical base address of the current screen buffer

INPUT: N/A

OUTPUT: (UINT32 *) Pointer to the screen buffer base
*/
UINT32 *get_pbase();

/* ==== Function: buff_256 ====

PURPOSE: Get the 256 byte aligned base address of the second framebuffer.

INPUT: N/A

OUTPUT: (UINT32 *) Pointer to the second framebuffer base
*/
UINT32 *buff_256();

/* ==== Function: asm_set_screen ====

PURPOSE: Set a new physical base address for the front frame buffer

NOTE: RUN IN SUPER

INPUT: base (UINT32 *) Pointer to the new front buffer base

OUTPUT: N/A
*/
void asm_set_screen(UINT32 *base);

/* ==== Function: set_screen ====

PURPOSE: Set a new physical base address for the front frame buffer

INPUT: base (UINT32 *) Pointer to the new front buffer base

OUTPUT: N/A
*/
void set_screen(UINT32 *base);

/* ==== Function: install_vector ====

PURPOSE: Install a new ISR vector in the table, return the old one for safety.

INPUT:	num (int) The vector number in the table to modify
	vector (Vector) The vector to place in the table

OUTPUT: (Vector) Previous vector at num in the table
*/
Vector install_vector(int num, Vector vector);

/*	==== UINT8 set_ipl(UINT8 level) ====

PURPOSE: Request a frame render for every VBL

INPUT: level (UINT8) The interrupt mask level

OUTPUT: The last interrupt mask level
*/
UINT8 set_ipl(UINT8 level);

/*	==== UINT8 disable_midi() ====

PURPOSE: Disable MIDI IRQs

INPUT: None

OUTPUT: None
*/
void disable_midi();

/*	==== UINT8 enable_midi() ====

PURPOSE: Enable MIDI IRQs

INPUT: None

OUTPUT: None
*/
void enable_midi();

#endif