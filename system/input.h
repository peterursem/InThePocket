/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 3
	Due: Nov 13, 2026

	Header file for the input.c file. Contains function prototypes for the functions in input.c.
	These functions will eventually be replaced when TOS is thrown out in favour of a custom ROM.

	system/input.h
*/

#ifndef INPUT_H
#define INPUT_H

#include "../types.h"

#define SCAN_ESC	1

#define SCAN_A		30
#define SCAN_S		31
#define SCAN_D		32
#define SCAN_F		33

#define SCAN_LEFT	75
#define SCAN_RIGHT	77

#define SCAN_RETURN	28
#define SCAN_SPACE	57
#define SCAN_ENTER	114

/* ==== Function: input_init ====

PURPOSE: Add IKBD ISR and disable MIDI

INPUT: N/A

OUTPUT: N/A
*/
void input_init();

/* ==== Function: input_clean ====

PURPOSE: Remove IKBD ISR and enable MIDI

INPUT: N/A

OUTPUT: N/A
*/
void input_clean();

/* ==== Function: process_byte(UINT8 byte) ====

PURPOSE: Take raw input bytes and decode them as mouse and keyboard inputs to set flags.

INPUT: Input byte

OUTPUT: N/A
*/
void process_byte(UINT8 byte);

/* ==== Function: has_input ====

PURPOSE: Check wether an input is waiting in the buffer.

INPUT: N/A

OUTPUT: (bool) Is there an input waiting in the buffer?
*/
bool has_input();

/* ==== Function: get_input ====

PURPOSE: Read an input from the input buffer.

INPUT: N/A

OUTPUT: (UINT8) Scancode for input from buffer.
*/
UINT8 get_input();

/* ==== Function: mse_pos ====

PURPOSE: Write the mouse position to a set of ints at the pointers

INPUT: Column and row pointers

OUTPUT: N/A
*/
void mse_pos(INT16 *c, INT16 *r);

/* ==== Function: mse_btn ====

PURPOSE: Returns the mouse button state

INPUT: N/A

OUTPUT: Current mouse buttons
*/
UINT8 mse_btn();

#endif