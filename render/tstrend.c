/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 2
	Due: Oct 19, 2026

	Test driver for the renderer. A copy of the model test driver (tstmodel.c)
	with the printed output replaced by calls to the master render function.
	After each render the test waits for a keypress, then clears the screen.
	Long tick loops render every RENDER_EVERY ticks instead of every tick.

	render/tstrend.c
*/

#include "render.h"
#include "../sound/psg.h"
#include "../events/events.h"
#include "../raster/raster.h"
#include <osbind.h>
#include <stdio.h>

static const Note test_song[] = {
	{0, 0, 0},
	{5, 1, 1},
	{10, 2, 2},
	{15, 3, 3}};

#define TEST_SONG_LEN (sizeof(test_song) / sizeof(test_song[0]))
#define RENDER_EVERY 5 /* ticks between renders in long loops */

void show(const char *title);
Model *reset_all(void);
void show_frame(Model *model, UINT32 *base);

int main(void)
{
	UINT16 i;
	UINT8 hit;
	long old_ssp;
	UINT32 *base = (UINT32 *)Physbase();
	Model *test_model;

	/* test render_menu and render_credit_splash */
	show("render_menu (selected = 0, 1, 2) & render_credit_splash");
	render_menu(base, 0);
	Cconin();
	render_menu(base, 1);
	Cconin();
	render_menu(base, 2);
	Cconin();
	render_credit_splash(base);
	Cconin();
	clear_screen(base);

	/* test model_init & render_init */
	show("model_init");
	test_model = reset_all();
	show_frame(test_model, base);

	/* synch_clock_tick test
	TEST #	REASON					TEST DATA		EXPECTED RESULT			ACTUAL RESULT
	1		Synch clock should		Model w/ test	Clock advances, 		As expected
			advance clock, move		song			notes position changes
			notes, and move head					and the head moves
			past moved notes.						passed other notes
	*/
	show("synch_clock_tick");
	for (i = 0; i < 4; i++)
	{
		synch_clock_tick();
		show_frame(test_model, base);
	}

	/* advance head test
	TEST #	REASON					TEST DATA		EXPECTED RESULT			ACTUAL RESULT
	2		Need to check that		Model w/		Head advances			Head advances
			advance head works		test song
	*/
	show("model_advance_head");
	show_frame(test_model, base);
	for (i = 0; i < 5; i++)
	{
		model_advance_head(test_model);
		show_frame(test_model, base);
	}

	/* test model_enable_target and model_clear_key_buff */
	show("model_enable_target (lanes 0 & 2 lit)");
	model_enable_target(test_model, 0);
	model_enable_target(test_model, 2);
	test_model->key_press_buff[0] = 1;
	show_frame(test_model, base);
	model_clear_key_buff(test_model);

	/* cond_game_over test */
	show("cond_game_over");
	test_model = reset_all();
	for (i = 0; i < 595; i++)
	{
		synch_clock_tick();
	}
	for (i = 595; i < 615; i++)
	{
		synch_clock_tick();
		old_ssp = Super(0);
		cond_misses();
		Super(old_ssp);
		cond_game_over();
		show_frame(test_model, base);
	}

	/* cond_game_over (enjoyment = 10) test
	TEST #	REASON					TEST DATA		EXPECTED RESULT			ACTUAL RESULT
	3		Checks that cond		Model w/ test	cond_game_over		as expected
			is_game_over returns	song			returns 1 when
			1 when enjoyment						enjoyment goes below
			goes below 1.							0
	*/
	show("cond_game_over (enjoyment = 10)");
	test_model = reset_all();
	test_model->meter.enjoyment = 10;
	for (i = 0; i < 595; i++)
	{
		synch_clock_tick();
	}
	for (i = 595; i < 615; i++)
	{
		synch_clock_tick();
		old_ssp = Super(0);
		cond_misses();
		Super(old_ssp);
		cond_game_over();
		show_frame(test_model, base);
	}

	/* cond_is_song_over test
	TEST #	REASON					TEST DATA		EXPECTED RESULT			ACTUAL RESULT
	4		check is_song_over		see above		is_song_over			is_song_over
			returns 1 when							returns 1 when			returns 1 when
			head advances past						head advances past		head advances past
			or to song length						or to song length		or to song length
	*/
	show("cond_is_song_over (You Win screen)");
	test_model = reset_all();
	for (i = 0; i < 595; i++)
	{
		synch_clock_tick();
	}
	for (i = 595; i < 615; i++)
	{
		synch_clock_tick();
		old_ssp = Super(0);
		cond_misses();
		Super(old_ssp);
		test_model->meter.enjoyment = 64;
		cond_game_over();
		show_frame(test_model, base);
	}

	/* testing asynch_key_hit (pitch 0) */
	show("asynch_key_hit (pitch 0 - 'a')");
	test_model = reset_all();
	for (i = 0; i < 560; i++)
	{
		synch_clock_tick();
	}
	for (i = 560; i < 615; i++)
	{
		test_model->meter.enjoyment = 64;
		synch_clock_tick();
		old_ssp = Super(0);
		cond_misses();
		Super(old_ssp);
		asynch_key_hit(test_model, 'a');
		cond_key_buffer();
		if (i % RENDER_EVERY == 0)
			show_frame(test_model, base);
	}

	/* asynch_key_hit (pitch 1) test
	TEST #	REASON					TEST DATA		EXPECTED RESULT			ACTUAL RESULT
	6		checks that the			as above		's' applies hits		as expected
			matching key hits						inside the hit
			notes and other							window; other keys
			keys apply a miss						apply misses
			in asynch_key_hit
	*/
	show("asynch_key_hit (pitch 1 - 's')");
	test_model = reset_all();
	for (i = 0; i < 560; i++)
	{
		synch_clock_tick();
	}
	for (i = 560; i < 615; i++)
	{
		test_model->meter.enjoyment = 64;
		synch_clock_tick();
		old_ssp = Super(0);
		cond_misses();
		Super(old_ssp);
		asynch_key_hit(test_model, 's');
		cond_key_buffer();
		if (i % RENDER_EVERY == 0)
			show_frame(test_model, base);
	}

	/* asynch_key_hit (pitch 2) test */
	show("asynch_key_hit (pitch 2 - 'd')");
	test_model = reset_all();
	for (i = 0; i < 560; i++)
	{
		synch_clock_tick();
	}
	for (i = 560; i < 615; i++)
	{
		test_model->meter.enjoyment = 64;
		synch_clock_tick();
		old_ssp = Super(0);
		cond_misses();
		Super(old_ssp);
		asynch_key_hit(test_model, 'd');
		cond_key_buffer();
		if (i % RENDER_EVERY == 0)
			show_frame(test_model, base);
	}

	/* asynch_key_hit (pitch 3) test */
	show("asynch_key_hit (pitch 3 - 'f')");
	test_model = reset_all();
	for (i = 0; i < 560; i++)
	{
		synch_clock_tick();
	}
	for (i = 560; i < 615; i++)
	{
		test_model->meter.enjoyment = 64;
		synch_clock_tick();
		old_ssp = Super(0);
		cond_misses();
		Super(old_ssp);
		asynch_key_hit(test_model, 'f');
		cond_key_buffer();
		if (i % RENDER_EVERY == 0)
			show_frame(test_model, base);
	}

	/* asynch_apply_hit test
	TEST #	REASON					TEST DATA		EXPECTED RESULT			ACTUAL RESULT
	7		checks that				as above		it works				it does
			asynch_applies_hit
			works and increases
			enjoyment
	*/
	show("asynch_apply_hit (meter filling & score/multiplier)");
	test_model = reset_all();
	for (i = 0; i < 560; i++)
	{
		synch_clock_tick();
	}
	for (i = 560; i < 615; i++)
	{
		synch_clock_tick();
		old_ssp = Super(0);
		cond_misses();
		Super(old_ssp);
		if (test_model->head < test_model->note_count)
		{
			hit = note_is_hit(&test_model->notes[test_model->head], test_model->game_clock, KEY_F);
			if (hit)
			{
				meter_apply_hit(&test_model->meter);
				model_advance_head(test_model);
				show_frame(test_model, base);
			}
		}
	}

	/* asynch_apply_miss test
	TEST #	REASON					TEST DATA		EXPECTED RESULT			ACTUAL RESULT
	8		checks that				as above		enjoyment goes to 0		as expected
			asynch apply miss
			drains enjoyment
	*/
	show("asynch_apply_miss (meter draining then hitting)");
	test_model = reset_all();
	for (i = 0; i < 560; i++)
	{
		synch_clock_tick();
	}
	for (i = 560; i < 568; i++)
	{
		synch_clock_tick();
		if (test_model->head < test_model->note_count &&
			!note_is_hit(&test_model->notes[test_model->head], test_model->game_clock, KEY_F))
		{
			meter_apply_miss(&test_model->meter);
			show_frame(test_model, base);
		}
	}
	for (i = 568; i < 615; i++)
	{
		synch_clock_tick();
		old_ssp = Super(0);
		cond_misses();
		Super(old_ssp);
		if (test_model->head < test_model->note_count)
		{
			hit = note_is_hit(&test_model->notes[test_model->head], test_model->game_clock, KEY_F);
			if (hit)
			{
				meter_apply_hit(&test_model->meter);
				model_advance_head(test_model);
				show_frame(test_model, base);
			}
		}
	}

	old_ssp = Super(0);
	stop_sound();
	Super(old_ssp);
	return 0;
}

/*------ Function: show ------
PURPOSE: Prints the name of the next test and waits for a keypress to start it.

INPUT: title, the test name to print

OUTPUT: N/A
*/
void show(const char *title)
{
	printf("Press any key to proceed with %s test\n", title);
	fflush(stdout);
	Cconin();
}

/*------ Function: reset_all ------
PURPOSE: Re-initializes the model, event handlers, and renderer static state for a fresh test.

INPUT: None

OUTPUT: Pointer to initialized Model
*/
Model *reset_all(void)
{
	Model *model = model_init(test_song, TEST_SONG_LEN);
	cond_init(model);
	synch_init(model);
	render_init(model);
	return model;
}

/*------ Function: show_frame ------
PURPOSE: Renders the model, waits for a keypress, then clears the screen.

INPUT: pointer to Model to render, UINT32 pointer to frame buffer

OUTPUT: N/A
*/
void show_frame(Model *model, UINT32 *base)
{
	long exit_ssp = Super(0);
	stop_sound();
	Super(exit_ssp);

	model->new_bg = 1;
	model->meter.dirty = 1;
	model->meter.dirty_sco = 1;
	render(base, 0);
	Cconin();
	clear_screen(base);
}