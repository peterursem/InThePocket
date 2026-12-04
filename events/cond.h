/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 2
	Due: Oct 19, 2026

	Header file for the cond.c file. Contains function prototypes for the functions in cond.c.

	cond.h
*/

#ifndef COND_H
#define COND_H

#include "../model/model.h"

/* ==== Function cond_init ====
PURPOSE: Bind conditional events to a new model.

INPUT: Pointer to Model

OUTPUT: N/A
*/
void cond_init(Model *newModel);

/* ==== Function: cond_misses ====
PURPOSE: Checks to see if index points at a missed note, and if so updates the meter and repeats until head points at an "alive" note

INPUT: N/A

OUTPUT: N/A
*/
void cond_misses();

/* ==== Function: cond_game_over ====
PURPOSE: Checks if game is over (enjoyment meter has gone to 0, quit key input flag was set)

INPUT: N/A

OUTPUT: N/A
*/
void cond_game_over();

/* ==== Function: cond_key_buffer ====
PURPOSE: checks key buffer and triggers appropriate events

INPUT: N/A

OUTPUT: N/A
*/
void cond_key_buffer();


#endif