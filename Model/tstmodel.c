/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 2
	Due: Oct 19, 2026

	Test driver for the game model. Sets up model states, calls the event handlers, and prints every model property after each call.
	model/tst_model.c
*/

#include "../events/events.h"
#include "../sound/psg.h"
#include "model.h"

#include <osbind.h>
#include <stdio.h>

static const Note test_song[] = {
	{0, 0, 0},
	{5, 1, 1},
	{10, 2, 2},
	{15, 3, 3}};

#define TEST_SONG_LEN (sizeof(test_song) / sizeof(test_song[0]))

void print_model(const Model *model);
void print_note(const Note *note);
void print_meter(const Meter *meter);

int main(void)
{
	UINT16 i;
	UINT8 hit;
	Model *test_model;
	long old_ssp;

	test_model = model_init(test_song, TEST_SONG_LEN);
	cond_init(test_model);
	synch_init(test_model);

	/*test model_init*/
	cond_init(test_model);
	synch_init(test_model);

	/* test model_init */
	printf("Press any key to proceed with model_init test\n");
	fflush(stdout);
	Cconin();

	test_model = model_init(test_song, TEST_SONG_LEN);
	cond_init(test_model);
	synch_init(test_model);
	print_model(test_model);

	/* synch_clock_tick test
	TEST #	REASON					TEST DATA		EXPECTED RESULT			ACTUAL RESULT
	1		Synch clock should		Model w/ test	Clock advances, 		As expected
			advance clock, move		song			notes position changes
			notes, and move head					and the head moves
			past moved notes.						passed other notes
	*/
	printf("Press any key to proceed with synch_clock_tick test\n");
	fflush(stdout);
	Cconin();
	for (i = 0; i < 4; i++)
	{
		synch_clock_tick();
		printf("-- TICK -- \n");
		print_model(test_model);
	}

	/* advance head test
	TEST #	REASON					TEST DATA		EXPECTED RESULT			ACTUAL RESULT
	2		Need to check that		Model w/		Head advances			Head advances
			advance head works		test song
	*/
	printf("Press any key to proceed with model_advance_head test\n");
	fflush(stdout);
	Cconin();

	print_model(test_model);
	for (i = 0; i < 5; i++)
	{
		model_advance_head(test_model);
		printf("--ADVANCE HEAD--\n");
		print_model(test_model);
	}

	/* test model_enable_target and model_clear_key_buff */
	printf("Press any key to proceed with target & key buffer test\n");
	fflush(stdout);
	Cconin();

	model_enable_target(test_model, 0);
	model_enable_target(test_model, 2);
	test_model->key_press_buff[0] = 1;
	printf("Targets enabled: [%d, %d, %d, %d], key_press_buff[0] before clear: %d\n",
		   test_model->targets[0], test_model->targets[1],
		   test_model->targets[2], test_model->targets[3],
		   test_model->key_press_buff[0]);
	model_clear_key_buff(test_model);
	printf("key_press_buff[0] after clear: %d\n", test_model->key_press_buff[0]);

	test_model = model_init(test_song, TEST_SONG_LEN);
	cond_init(test_model);
	synch_init(test_model);

	/* cond_game_over test */
	printf("Press any key to proceed with cond_game_over test\n");
	fflush(stdout);
	Cconin();

	for (i = 0; i < 600; i++)
	{
		synch_clock_tick();
	}
	for (i = 600; i < 630; i++)
	{
		synch_clock_tick();
		old_ssp = Super(0);
		cond_misses();
		Super(old_ssp);
		printf("-- TICK -- \n");
		print_model(test_model);
		cond_game_over();
		printf("game over = %d \n", test_model->quit_request_buff);
	}

	/* cond_game_over (enjoyment = 10) test
	TEST #	REASON					TEST DATA		EXPECTED RESULT			ACTUAL RESULT
	3		Checks that cond		Model w/ test	cond_game_over		as expected
			is_game_over returns	song			returns 1 when
			1 when enjoyment						enjoyment goes below
			goes below 1.							0
	*/
	printf("Press any key to proceed with cond_game_over (enjoyment = 10) test\n");
	fflush(stdout);
	Cconin();

	test_model = model_init(test_song, TEST_SONG_LEN);
	cond_init(test_model);
	synch_init(test_model);
	test_model->meter.enjoyment = 10;
	for (i = 0; i < 600; i++)
	{
		synch_clock_tick();
	}
	for (i = 600; i < 630; i++)
	{
		synch_clock_tick();
		old_ssp = Super(0);
		cond_misses();
		Super(old_ssp);
		printf("-- TICK -- \n");
		print_model(test_model);
		cond_game_over();
		printf("game over = %d \n", test_model->quit_request_buff);
	}

	/* cond_is_song_over test
	TEST #	REASON					TEST DATA		EXPECTED RESULT			ACTUAL RESULT
	4		check is_song_over		see above		is_song_over			is_song_over
			returns 1 when							returns 1 when			returns 1 when
			head advances past						head advances past		head advances past
			or to song length						or to song length		or to song length
	*/
	printf("Press any key to proceed with cond_is_song_over test\n");
	fflush(stdout);
	Cconin();

	test_model = model_init(test_song, TEST_SONG_LEN);
	cond_init(test_model);
	synch_init(test_model);
	for (i = 0; i < 600; i++)
	{
		synch_clock_tick();
	}
	for (i = 600; i < 630; i++)
	{
		synch_clock_tick();
		old_ssp = Super(0);
		cond_misses();
		Super(old_ssp);
		test_model->meter.enjoyment = 64;
		printf("-- TICK -- \n");
		print_model(test_model);
		cond_game_over();
		printf("game over = %d \n", test_model->quit_request_buff);
	}

	/* Test that key inputs yield correct pitch values
	TEST #	REASON					TEST DATA		EXPECTED RESULT			ACTUAL RESULT
	5		check that key value	model w/ test	correct translation		as expected
			results in correct		_song			from char to int value
			number being returned
			from
			asynch_key_to_pitch
	*/
	printf("Press any key to proceed with asynch_key_to_pitch test\n");
	fflush(stdout);
	Cconin();

	printf("inputing a yields pitch value %d \n", asynch_key_to_pitch('a'));
	printf("inputing s yields pitch value %d \n", asynch_key_to_pitch('s'));
	printf("inputing d yields pitch value %d \n", asynch_key_to_pitch('d'));
	printf("inputing f yields pitch value %d \n", asynch_key_to_pitch('f'));
	printf("inputing A(caps) yields pitch value %d \n", asynch_key_to_pitch('A'));
	printf("inputing S(caps) yields pitch value %d \n", asynch_key_to_pitch('S'));
	printf("inputing D(caps) yields pitch value %d \n", asynch_key_to_pitch('D'));
	printf("inputing F(caps) yields pitch value %d \n", asynch_key_to_pitch('F'));
	printf("inputing c yields pitch value %d \n", asynch_key_to_pitch('c'));

	/* testing async_is_hit (pitch 0) */
	printf("Press any key to proceed with asynch_key_hit (pitch 0) test\n");
	fflush(stdout);
	Cconin();

	test_model = model_init(test_song, TEST_SONG_LEN);
	cond_init(test_model);
	synch_init(test_model);
	for (i = 0; i < 560; i++)
	{
		synch_clock_tick();
	}
	for (i = 560; i < 630; i++)
	{
		test_model->meter.enjoyment = 64;
		synch_clock_tick();
		old_ssp = Super(0);
		cond_misses();
		Super(old_ssp);
		printf("-- TICK -- \n");
		asynch_key_hit(test_model, 'a');
		cond_key_buffer();
		printf("hitting a gives ");
		print_meter(&test_model->meter);
		if (test_model->head < test_model->note_count)
			print_note(&test_model->notes[test_model->head]);
	}

	/* asynch_key_hit (pitch 1) test
	TEST #	REASON					TEST DATA		EXPECTED RESULT			ACTUAL RESULT
	6		checks that the			as above		's' applies hits		as expected
			matching key hits						inside the hit
			notes and other							window; other keys
			keys apply a miss						apply misses
			in asynch_key_hit
	*/
	printf("Press any key to proceed with asynch_key_hit (pitch 1) test\n");
	fflush(stdout);
	Cconin();

	test_model = model_init(test_song, TEST_SONG_LEN);
	cond_init(test_model);
	synch_init(test_model);
	for (i = 0; i < 560; i++)
	{
		synch_clock_tick();
	}
	for (i = 560; i < 630; i++)
	{
		test_model->meter.enjoyment = 64;
		synch_clock_tick();
		old_ssp = Super(0);
		cond_misses();
		Super(old_ssp);
		printf("-- TICK -- \n");
		asynch_key_hit(test_model, 's');
		cond_key_buffer();
		printf("hitting s gives ");
		print_meter(&test_model->meter);
		if (test_model->head < test_model->note_count)
			print_note(&test_model->notes[test_model->head]);
	}

	/* asynch_key_hit (pitch 2) test */
	printf("Press any key to proceed with asynch_key_hit (pitch 2) test\n");
	fflush(stdout);
	Cconin();

	test_model = model_init(test_song, TEST_SONG_LEN);
	cond_init(test_model);
	synch_init(test_model);
	for (i = 0; i < 560; i++)
	{
		synch_clock_tick();
	}
	for (i = 560; i < 630; i++)
	{
		test_model->meter.enjoyment = 64;
		synch_clock_tick();
		old_ssp = Super(0);
		cond_misses();
		Super(old_ssp);
		printf("-- TICK -- \n");
		asynch_key_hit(test_model, 'd');
		cond_key_buffer();
		printf("hitting d gives ");
		print_meter(&test_model->meter);
		if (test_model->head < test_model->note_count)
			print_note(&test_model->notes[test_model->head]);
	}

	/* asynch_key_hit (pitch 3) test */
	printf("Press any key to proceed with asynch_key_hit (pitch 3) test\n");
	fflush(stdout);
	Cconin();

	test_model = model_init(test_song, TEST_SONG_LEN);
	cond_init(test_model);
	synch_init(test_model);
	for (i = 0; i < 560; i++)
	{
		synch_clock_tick();
	}
	for (i = 560; i < 630; i++)
	{
		test_model->meter.enjoyment = 64;
		synch_clock_tick();
		old_ssp = Super(0);
		cond_misses();
		Super(old_ssp);
		printf("-- TICK -- \n");
		asynch_key_hit(test_model, 'f');
		cond_key_buffer();
		printf("hitting f gives ");
		print_meter(&test_model->meter);
		if (test_model->head < test_model->note_count)
			print_note(&test_model->notes[test_model->head]);
	}

	/* asynch_apply_hit test
	TEST #	REASON					TEST DATA		EXPECTED RESULT			ACTUAL RESULT
	7		checks that				as above		it works				it does
			asynch_applies_hit
			works and increases
			enjoyment
	*/
	printf("Press any key to proceed with asynch_apply_hit test\n");
	fflush(stdout);
	Cconin();

	test_model = model_init(test_song, TEST_SONG_LEN);
	cond_init(test_model);
	synch_init(test_model);
	for (i = 0; i < 560; i++)
	{
		synch_clock_tick();
	}
	for (i = 560; i < 630; i++)
	{
		synch_clock_tick();
		old_ssp = Super(0);
		cond_misses();
		Super(old_ssp);
		printf("-- TICK -- \n");
		if (test_model->head < test_model->note_count)
		{
			hit = note_is_hit(&test_model->notes[test_model->head], test_model->game_clock, KEY_F);
			if (hit)
			{
				meter_apply_hit(&test_model->meter);
				model_advance_head(test_model);
				printf("hit applied, meter now gives ");
				print_meter(&test_model->meter);
			}
		}
	}

	/* asynch_apply_miss test
	TEST #	REASON					TEST DATA		EXPECTED RESULT			ACTUAL RESULT
	8		checks that				as above		enjoyment goes to 0		as expected
			asynch apply miss
			drains enjoyment
	*/
	printf("Press any key to proceed with asynch_apply_miss test\n");
	fflush(stdout);
	Cconin();

	test_model = model_init(test_song, TEST_SONG_LEN);
	cond_init(test_model);
	synch_init(test_model);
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
			printf("applying miss, meter now gives ");
			print_meter(&test_model->meter);
			meter_apply_miss(&test_model->meter);
		}
	}
	for (i = 568; i < 630; i++)
	{
		synch_clock_tick();
		old_ssp = Super(0);
		cond_misses();
		Super(old_ssp);
		printf("-- TICK -- \n");
		if (test_model->head < test_model->note_count)
		{
			hit = note_is_hit(&test_model->notes[test_model->head], test_model->game_clock, KEY_F);
			if (hit)
			{
				meter_apply_hit(&test_model->meter);
				model_advance_head(test_model);
				printf("hit applied, meter now gives ");
				print_meter(&test_model->meter);
			}
		}
	}

	return 0;
}

void print_note(const Note *note)
{
	long exit_ssp = Super(0);
	stop_sound();
	Super(exit_ssp);
	printf("time = %lu, pitch = %d \n", note->time, note->pitch);
}

void print_meter(const Meter *meter)
{
	long exit_ssp = Super(0);
	stop_sound();
	Super(exit_ssp);
	printf("enjoyment =  %d, multiplier = %d, score = %lu \n", meter->enjoyment, meter->multiplier, meter->score);
}

void print_model(const Model *model)
{
	long exit_ssp;
	UINT16 i;

	printf("clock = %lu, note count = %d, head = %d , last on screen = %d \n",
		   model->game_clock,
		   model->note_count,
		   model->head,
		   model_next_disp_note(model));

	print_meter(&model->meter);
	for (i = 0; i < model->note_count; i++)
	{
		printf("note %d : ", i);
		print_note(&model->notes[i]);
	}

	exit_ssp = Super(0);
	stop_sound();
	Super(exit_ssp);
}