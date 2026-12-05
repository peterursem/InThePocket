;	Peter Ursem
;	purse327@mtroyal.ca

;	Logan Campbell
;	lcamp702@mtroyal.ca

;	COMP2659-001
;	Steve Kalmar

;	In the Pocket - Checkpoint 5
;	Due: Dec 9, 2026
;	system/isr/vbl.s

;	Status:
;	  Not Tested:
;
;	  Tested:
;		_isr_vbl
;       _isr_vbreq

;	Purpose:
;	Define VBL ISR routines

; ==== void isr_vbl() ====
; PURPOSE: Run routines for game VBL
; INPUT: None
; OUTPUT: None
		xref	_music_step
		xref	_fx_update

		xref	_synch_clock_tick
		xref	_cond_key_buffer
		xref	_cond_misses
		xref	_cond_game_over

		xref	_has_input

		xdef	_isr_vbl
		xdef	_request_rend
_isr_vbl:
		movem.l	d0-2/a0-2,-(sp)
	; Update sound (Always 1 tick between)
		jsr	_music_step
		jsr	_fx_update
	; Update events
		jsr	_synch_clock_tick
		jsr	_cond_key_buffer
		jsr	_cond_misses
		jsr	_cond_game_over
	; Render Req = 1
		move.b	#1,_request_rend
		movem.l	(sp)+,d0-2/a0-2
		rte

; ==== void isr_vbreq() ====
; PURPOSE: Request a frame render for every VBL
; INPUT: None
; OUTPUT: None
		xdef	_isr_vbreq
_isr_vbreq:
		move.b	#1,_request_rend
		rte

_request_rend:	dc.b	0
