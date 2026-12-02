/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 4
	Due: Nov 25th, 2026 (with extension)

	Declarations of functions for playing the music track.

	sound/music.h
*/

#ifndef MUSIC_H
#define MUSIC_H

#include "../types.h"

/* ==== Function: music_init ====
Purpose: Setup variables for music playback.

Input: load_track(UINT8 *) Pointer to track to play

Output: None
*/
void music_init(const UINT8 *load_track);

/* ==== Function: music_update ====
Purpose: Perform a track frame action for every vblank passed.

Input: N/A

Output: None
*/
void music_update();

/* ==== Function: stop_music ====
Purpose: Stop all sound playback (Wrapper for stop_sound in Super mode()).

Input: None

Output: None
*/
void stop_music();

#endif