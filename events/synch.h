/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 2
	Due: Oct 19, 2026

	Header file for the synch.c file. Contains function prototypes for the functions in synch.c.

	synch.h
*/

#ifndef SYNCH_H
#define SYNCH_H

#include "../model/model.h"

/* ==== Function synch_init ====
PURPOSE: Bind synchronous events to a new model.

INPUT: Pointer to Model

OUTPUT: N/A
*/
void synch_init(Model *model);

/* ==== Function: synch_clock_tick ====
PURPOSE: Updates model clock based on the realtime clock value.

INPUT: N/A

OUTPUT: N/A
*/
void synch_clock_tick();

#endif