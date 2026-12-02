/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 5
	Due: Dec 8, 2026

	Header file for the ISR vector functions. The functions are defined in isr.s.

	system/isr.h
*/

#include "../types.h"

extern bool request_rend;

/* ==== Function: isr_vbl ====

PURPOSE: Run VBL interrupt handlers.

INPUT: N/A

OUTPUT: N/A
*/
void isr_vbl();

/* ==== Function: isr_vbl ====

PURPOSE: Request render for each VBL, used in menus.

INPUT: N/A

OUTPUT: N/A
*/
void isr_vbreq();
