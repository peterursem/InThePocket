;	Peter Ursem
;	purse327@mtroyal.ca

;	Logan Campbell
;	lcamp702@mtroyal.ca

;	COMP2659-001
;	Steve Kalmar

;	In the Pocket - Checkpoint 5
;	Due: Dec 8, 2026
;	system/isr/ipl.s

;	Status:
;	  Not Tested:
;
;	  Tested:
;		_set_ipl

;	Purpose:
;	Define IPL routine

; ==== UINT8 set_ipl(UINT8 level) ====
; PURPOSE: Request a frame render for every VBL
; INPUT: level (UINT8) The interrupt mask level
; OUTPUT: The last interrupt mask level
		xdef	_set_ipl

ipl_new		equ		4
_set_ipl:
		move.w		sr,d0		; d0 = old SR
		movea.w		d0,a0		; Save old SR in a0

		andi.w		#$F8FF,d0	; Clear copy IPL bits (8-10)
		move.w		ipl_new(sp),d1	; Read new IPL mask #
		lsl.w		#8,d1		; Shift mask # into bits 8-10
		andi.w		#$0700,d1	; Clamp to bits 8-10
		or.w		d1,d0		; Apply mask to copy
		move.w		d0,sr		; Update SR

		move.w		a0,d0		; restore old SR into d0
		lsr.w		#8,d0		; Shift to bits 0-2
		andi.w		#$0007,d0	; return old IPL (0-7)
		rts
