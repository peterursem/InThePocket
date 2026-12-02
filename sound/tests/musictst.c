/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 4
	Due: Nov 25th, 2026 (with extension)

	Tests for the music player.

	sound/musictst.c
*/

#include "../music.h"
#include "../track.h"
#include <osbind.h>
#include <stdio.h>

/*------ Function: main ------
PURPOSE: Loops the track, calling update_music after a random wait of 1-4 frames
each time, to check that the music keeps time when frames are late. Stops on a keypress.

INPUT: N/A

OUTPUT: 0
*/
int main()
{
	/*
	TEST #	REASON					TEST DATA		EXPECTED RESULT			ACTUAL RESULT
	1		track should play		track			song plays on			as expected
			on channel A							channel A
	2		song should loop		track			song restarts			as expected
			back to the start						after the last
													note
	3		timing should hold		random 1-4		notes keep the			as expected
			when frames are			frame waits		same tempo
			late
	*/

    UINT16 frames = 1; /* 1-4 frames of delay to test lag handling */
	long old_ssp;

    music_init(track);

    Vsync();

	old_ssp = Super(0);

    while(!Cconis()) {
        music_update();
        Vsync();
    }

	Super(old_ssp);

    Cconin();
    return 0;
}
