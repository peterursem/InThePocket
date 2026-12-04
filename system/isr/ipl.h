/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 5
	Due: Dec 8, 2026

	Header file for the set_ipl function. The function is defined in ipl.s.

	system/isr/ipl.h
*/

#ifndef IPL_H
#define IPL_H

#include "../../types.h"

/*	==== UINT8 set_ipl(UINT8 level) ====

PURPOSE: Request a frame render for every VBL

INPUT: level (UINT8) The interrupt mask level

OUTPUT: The last interrupt mask level
*/
UINT8 set_ipl(UINT8 level);

#endif