/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 3
	Due: Nov 13, 2026

	The main game module for In the Pocket.
	This module will orchestrate the main game loop using submodule functions.
	pocket.c
*/

#include "types.h"
#include "model/model.h"
#include "render/render.h"
#include "system/system.h"
#include "system/input.h"
#include "system/isr/vbl.h"
#include "events/events.h"
#include "song/song.h"
#include "sound/music.h"
#include "sound/track.h"

#define CREDIT_SCREEN_TIME 3 /* Credit screen linger time in seconds */
#define END_SCREEN_TIME 3 /* End screen linger time in seconds */

#define VBL_VEC 28

void main_init_buffers(UINT32 *buffers[2]);
void play_game(UINT32 *buffers[2], UINT8 *buffer);
bool display_menu(UINT32 *buffers[2], UINT8 *buffer);

/* ==== Function: main ====
PURPOSE: Main game setup and loop

INPUT: N/A

OUTPUT: N/A
*/
int main()
{
	UINT32 *buffers[2];
	UINT8 buffer = 0;
	Vector sys_vbl = install_vector(VBL_VEC, isr_vbreq);

	long old_ssp = Super(0);
	mfp_kbd_init();
	mask_hbl_interrupts();
	Super(old_ssp);

	input_init();

	main_init_buffers(buffers);

	while(display_menu(buffers, &buffer)) /* Allow for replay after the game */
		play_game(buffers, &buffer);
	
	set_screen(buffers[0]);

	install_vector(VBL_VEC, sys_vbl);
	input_clean();

	return 0;
}

/* ==== Function: main_init_buffers ====
PURPOSE: Initialize the buffer pointer array and disable cursor flash

INPUT: (UINT32 *[2]) Pointer to array of 2 buffer pointers

OUTPUT: N/A
*/
void main_init_buffers(UINT32 *buffers[2])
{	/* Initialize buffer pointers */
	buffers[0] = get_pbase();
	buffers[1] = buff_256();
}

/* ==== Function: wait_secs ====
PURPOSE: Busy wait for some # of seconds, based on timing of VBLs

INPUT: time (UINT16) # of seconds to wait.

OUTPUT: N/A
*/
void wait_secs(UINT16 time)
{
	UINT32 frames = 0;
	while(frames < (time * 70))
		if (request_rend)
		{
			frames++;
			request_rend = false;
		}
	return;
}

/* ==== Function: play_game ====
PURPOSE: Plays In the Pocket.

INPUT: N/A

OUTPUT: N/A
*/
void play_game(UINT32 *buffers[2], UINT8 *buffer)
{
	Vector old_vbl;
	Model *model = model_init(song, SONG_NOTES);

	music_init(track);
	cond_init(model);
	synch_init(model);
	render_init(model);

	old_vbl = install_vector(VBL_VEC, isr_vbl);

	while (!model->quit_request_buff)
	{
		if (has_input())
			asynch_key_hit(model, get_input());
			
		if (request_rend)
		{
			render(buffers[*buffer], *buffer); /* Render to back buffer */
			set_screen(buffers[*buffer]); /* Show previous back buffer */
			*buffer = 1 - *buffer; /* Swap back buffer index */
			
			request_rend = false;
		}
	}

	install_vector(VBL_VEC, old_vbl); /* Remove game ISRs and reinstall menu ISR */

	stop_music();	/* Stop all sound */

	render(buffers[*buffer], *buffer);
	set_screen(buffers[*buffer]);
	*buffer = 1 - *buffer;

	wait_secs(END_SCREEN_TIME);
}

/* ==== Function: display_menu ====
PURPOSE: Displays main menu.

INPUT: N/A

OUTPUT: N/A
*/
bool display_menu(UINT32 *buffers[2], UINT8 *buffer)
{
	INT16 mouse_col;
	INT16 mouse_row;
	UINT32 frame = 0;
	UINT8 shown = 0;
	UINT8 button = 1;
	bool play = true;
	bool selected = false;
	bool key_sel = false;

    while (!selected)
    {
		mse_pos(&mouse_col, &mouse_row);

		if (has_input())
		{	/* Process keyboard inputs*/
			char key = get_input();
			key_sel = (key == SCAN_ENTER || key == SCAN_RETURN || key == SCAN_SPACE);

			/* Quit on esc hit */
			if (key == SCAN_ESC)
				return false;

			/* Keyboard button select */
			if (key == SCAN_A || key == SCAN_LEFT)
				button = 1;
			if (key == SCAN_D || key == SCAN_RIGHT)
				button = 2;
		}

		if(318 <= mouse_row && mouse_row <= 367)
		{	/* Process mouse inputs when in button y space */
			if(55 <= mouse_col && mouse_col <= 344)
			{	/* Button 1 hover */
				button = 1;
				selected = (mse_btn()&2); /* Check for right click */
			}
			else if (380 <= mouse_col && mouse_col <= 569)
			{	/* Button 2 hover */
				button = 2;
				selected = (mse_btn()&2); /* Check for right click */
			}
		}

		/* Play condition */
		if (button == 1)
			play = true;
		if (button == 2)
			play = false;

		/* Combine mouse clicks / kbd enters */
		selected |= key_sel;
		
        if (frame >= 18)
        {	/* Flash button at 1/4s interval */
            if (shown == 0)
                shown = button;
            else
                shown = 0;
            
			frame = 0;
        }

		if (request_rend)
		{	/* Draw menu and mouse every VBL */
            render_menu(buffers[*buffer], shown);
			render_mouse(buffers[*buffer], mouse_col, mouse_row);
            set_screen(buffers[*buffer]);
            *buffer = 1 - *buffer;

			frame++;
			request_rend = false;
		}
    }

	if (play)
	{	/* Show pre-game credits */
		render_credit_splash(buffers[*buffer]);
		set_screen(buffers[*buffer]);
		*buffer = 1 - *buffer; /* Swap back buffer index */

		wait_secs(CREDIT_SCREEN_TIME);
	}
	
    return play;
}