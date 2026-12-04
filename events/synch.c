/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 2
	Due: Oct 19, 2026

	Implementation file for the synch.c file. Contains function definitions for the functions in synch.h.
	synch.c
*/

#include "synch.h"

Model *evtModel;

/* ==== Function synch_init ====
PURPOSE: Bind synchronous events to a new model.

INPUT: Pointer to Model

OUTPUT: N/A
*/
void synch_init(Model *model)
{
	evtModel = model;
}

/* ==== Function: synch_clock_tick ====
PURPOSE: Updates model clock based on the realtime clock value.

INPUT: N/A

OUTPUT: N/A
*/
void synch_clock_tick()
{
	evtModel->game_clock++;
}
