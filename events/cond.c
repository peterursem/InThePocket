/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 2
	Due: Oct 19, 2026

	Implementation file for the cond.c file. Contains function definitions for the functions in cond.h.
	cond.c
*/

#include "cond.h"
#include "../sound/effects.h"

#define SONG_PLAYING evtModel->head < evtModel->note_count /* The head is not at the end of the song */
#define NOTE_PASSED evtModel->game_clock > (evtModel->notes[evtModel->head].time + TRAVEL_TICKS + HIT_WINDOW) /* Game clock passed hit time */

static Model *evtModel;

/* ==== Function cond_init ====
PURPOSE: Bind conditional events to a new model.

INPUT: Pointer to Model

OUTPUT: N/A
*/
void cond_init(Model *newModel) {
	evtModel = newModel;
}

/* ==== Function: cond_misses ====
PURPOSE: Checks to see if index points at a missed note, and if so updates the meter and repeats until head points at an "alive" note

INPUT: N/A

OUTPUT: N/A
*/
void cond_misses()
{
	while (SONG_PLAYING && NOTE_PASSED)
	{																	/*checks that the head is pointed at a note that has passed the hit window*/
		if (!evtModel->notes[evtModel->head].hit)
		{
			meter_apply_miss(&evtModel->meter);
			fx_miss();
		}

		model_advance_head(evtModel);										/*advances index*/
	}
}

/* ==== Function: cond_game_over ====
PURPOSE: Checks if game is over (enjoyment meter has gone to 0, quit key input flag was set)

INPUT: N/A

OUTPUT: N/A
*/
void cond_game_over()
{	
	UINT8 quit_flag = evtModel->quit_request_buff;
	bool no_enjoyment = evtModel->meter.enjoyment <= 0;
	bool song_ended = evtModel->head >= evtModel->note_count;
	evtModel->quit_request_buff = no_enjoyment || song_ended || quit_flag;
}

/* ==== Function: cond_key_buffer ====
PURPOSE: checks key buffer and triggers appropriate events

INPUT: N/A

OUTPUT: N/A
*/
void cond_key_buffer(){
	UINT8 i;
	UINT8 multi = evtModel->meter.multiplier;

	for(i = 0; i<TARGET_COUNT; i++){
		if(evtModel->key_press_buff[i] && SONG_PLAYING){
			model_enable_target(evtModel, i);
			
			if(note_is_hit(&evtModel->notes[evtModel->head], evtModel->game_clock, i))
			{
				meter_apply_hit(&evtModel->meter);
				
				if (evtModel->meter.multiplier > multi)
					fx_multi();

				if(evtModel->notes[evtModel->head].hit)
					model_advance_head(evtModel);
			}
			else
			{
				meter_apply_miss(&evtModel->meter);
				fx_miss();
			}
		}
	}

	model_clear_key_buff(evtModel);
}

