/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 2
	Due: Oct 19, 2026

	Implementation file for the model.c file. Contains function definitions for the functions in model.h.

	model/model.c
*/

#include "model.h"
#include "../system/system.h"

static Model gameModel;

/* ==== Function: model_init ====
PURPOSE: Initializes Model.  Assumes that notes are ordered by spawn time. Songs over 512 notes are truncated.

INPUT: Takes the song array, and the amount of notes as parameters.

OUTPUT: Model (Model *) Pointer to the new game model.
*/
Model *model_init(const Note *arr, UINT16 notes_amt)
{
	UINT16 i;

	gameModel.new_bg = 2; /* Render background on both framebuffers */

	/* Clip note amount down to max if it is larger */
	gameModel.note_count = (notes_amt > MAX_NOTES) ? MAX_NOTES : notes_amt;

	gameModel.head = 0; /* Start at note 0 */
	gameModel.quit_request_buff=0;
	
	model_clear_key_buff(&gameModel);

	/* Initialize all notes */
	for (i = 0; i < gameModel.note_count; i++)
	{
		Note *next_neighbour = 0;
		if ((i < (gameModel.note_count - 1)) && (arr[i].time == arr[i+1].time))
			next_neighbour = &gameModel.notes[i+1];
		
		note_init(&gameModel.notes[i], arr[i].time, arr[i].pitch, arr[i].duration, next_neighbour);
	}

	/* Initialize targets */
	for (i = 0; i < TARGET_COUNT; i++)
		gameModel.targets[i] = false;

	/* Initialize clocks */
	gameModel.game_clock = 0; /* Game clock */

	/* Initialize meter */
	meter_init(&gameModel.meter);

	return &gameModel;
}

/* ==== Function: model_next_disp_note ====
PURPOSE: Calculates the index of the last note on screen. This gives the bounds for the array which is functional. Assumes the array is non empty.

INPUT: pointer to Model

OUTPUT: Returns index of the last note which is on screen (Unsigned Integer, length word).
*/
UINT16 model_next_disp_note(const Model *model)
{
	UINT16 last_note = model->head;

	while (last_note < model->note_count && model->notes[last_note].time <= model->game_clock)
		/*loop runs until note time is strictly LARGER than game clock*/
		last_note++;

	return last_note;
}

/* ==== Function: model_advance_head ====
PURPOSE: Advances the model head.

INPUT: pointer to Model

OUTPUT: N/A
*/
void model_advance_head(Model *model)
{
	if (model->head < model->note_count)
		do 
			model->head++; /* Advance and skip head over already played notes */
		while (model->head < model->note_count && model->notes[model->head].hit);
}

/* ==== Function: model_clear_key_buff ====
PURPOSE: clears keyboard input buffer.

INPUT: pointer to Model

OUTPUT: N/A
*/

void model_clear_key_buff(Model *model){
	UINT16 i;
	for(i=0; i<TARGET_COUNT; i++){
		model->key_press_buff[i]=0;
	}
}

/* ==== Function: model_enable_target ====
PURPOSE: Enable one of the targets in a model object.

INPUT: Pointer to Model

OUTPUT: N/A
*/

void model_enable_target(Model *model, UINT8 target)
{
	model->targets[target] = 1;
}
