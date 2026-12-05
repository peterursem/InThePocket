/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 3
	Due: Nov 13, 2026

	System keyboard input calls. These functions will eventually be replaced when TOS is
	thrown out in favour of a custom ROM.

	system/input.c
*/

#include <osbind.h>
#include "input.h"
#include "isr/ikbd.h"
#include "system.h"

#define IKBD_VEC 70

#define KEY_BUF_LEN	32	/* Keep as powers of 2 */
#define MSE_MAX_C	639
#define MSE_MAX_R	399

#define STATE_IDLE	0
#define STATE_MSE_C	1
#define STATE_MSE_R 2

/* Circular key input buffer */
static UINT8 key_buf[KEY_BUF_LEN];
static volatile UINT8 buf_head = 0;
static volatile UINT8 buf_tail = 0;
static volatile UINT8 buf_count = 0;

/* Input state */
static volatile UINT8 ikbd_state = STATE_IDLE;

/* Mouse state */
static volatile INT16 mse_c = 320;
static volatile INT16 mse_r = 200;
static volatile UINT8 mse_btn_state = 0;

static Vector old_ikbd;

static void queue_key(UINT8 scancode)
{
	if (buf_count < KEY_BUF_LEN)
	{
		key_buf[buf_tail] = scancode;
		buf_tail = (buf_tail + 1) & (KEY_BUF_LEN - 1);
		buf_count++;
	}
}

static int clamp(int val, int max)
{
	if (val < 0) return 0;
	if (val > max) return max;
	return val;
}

/* ==== Function: input_init ====

PURPOSE: Add IKBD ISR and disable MIDI

INPUT: N/A

OUTPUT: N/A
*/
void input_init()
{
	long exit_ssp;
    buf_head = 0;
	buf_tail = 0;
	buf_count = 0;
    ikbd_state = STATE_IDLE;
	old_ikbd = install_vector(IKBD_VEC, ikbd_isr);
	exit_ssp = Super(0);
	disable_midi();
	Super(exit_ssp);
}

/* ==== Function: input_clean ====

PURPOSE: Remove IKBD ISR and enable MIDI

INPUT: N/A

OUTPUT: N/A
*/
void input_clean()
{
	long exit_ssp;
	install_vector(IKBD_VEC,  old_ikbd);
	exit_ssp = Super(0);
	enable_midi();
	Super(exit_ssp);
}

/* ==== Function: process_byte(UINT8 byte) ====

PURPOSE: Take raw input bytes and decode them as mouse and keyboard inputs to set flags.

INPUT: Input byte

OUTPUT: N/A
*/
void process_byte(UINT8 byte)
{
	if (ikbd_state == STATE_IDLE)
	{
		if (byte >= 0xF8 && byte <= 0xFB)
		{ /* Mouse header */
			mse_btn_state = byte & 0x03;
			ikbd_state = STATE_MSE_C;
		}
		else
		{ /* Key header*/
			queue_key(byte);
		}
	}
	else if (ikbd_state == STATE_MSE_C)
	{ /* Column delta byte */
		mse_c = clamp(mse_c + (INT16)(INT8)byte, MSE_MAX_C);
		ikbd_state = STATE_MSE_R;
	}
	else if (ikbd_state == STATE_MSE_R)
	{ /* Row delta byte */
		mse_r = clamp(mse_r + (INT16)(INT8)byte, MSE_MAX_R);
		ikbd_state = STATE_IDLE;
	}
}

/* ==== Function: has_input ====

PURPOSE: Check wether an input is waiting in the buffer.

INPUT: N/A

OUTPUT: (bool) Is there an input waiting in the buffer?
*/
bool has_input()
{
	return (buf_count > 0);
}

/* ==== Function: get_input ====

PURPOSE: Read an input from the input buffer.

INPUT: N/A

OUTPUT: (UINT8) Scancode for input from buffer.
*/
UINT8 get_input()
{
	UINT8 code = 0;

	long exit_ssp = Super(0);
	mask_ikbd_irq();
	if (has_input())
	{
		code = key_buf[buf_head];
		buf_head = (buf_head + 1) & (KEY_BUF_LEN - 1);
		buf_count--;
	}
	unmask_ikbd_irq();
	Super(exit_ssp);

	return code;
}

/* ==== Function: mse_pos ====

PURPOSE: Write the mouse position to a set of ints at the pointers

INPUT: Column and row pointers

OUTPUT: N/A
*/
void mse_pos(INT16 *c, INT16 *r)
{
	long exit_ssp = Super(0);
    mask_ikbd_irq();
    *c = mse_c;
    *r = mse_r;
    unmask_ikbd_irq();
	Super(exit_ssp);
}

/* ==== Function: mse_btn ====

PURPOSE: Returns the mouse button state

INPUT: N/A

OUTPUT: Current mouse buttons
*/
UINT8 mse_btn()
{
	return mse_btn_state;
}