;	Peter Ursem
;	purse327@mtroyal.ca

;	Logan Campbell
;	lcamp702@mtroyal.ca

;	COMP2659-001
;	Steve Kalmar

;	In the Pocket - Checkpoint 5
;	Due: Dec 8, 2026
;	system/sys_asm.s

;	Status:
;	  Not Tested:
;
;	  Tested:
;

;	Purpose:
;	Define system assembly routines

; ==== Function: asm_set_screen ====
; PURPOSE: Set a new physical base address for the front frame buffer
; INPUT: base (UINT32 *) Pointer to the new front buffer base
; OUTPUT: N/A
		xdef		_asm_set_screen

scrn_ptr	equ		4
_asm_set_screen:
		move.l		scrn_ptr(sp),d0	; d0 = 32-bit base address
		lsr.l		#8,d0		; Shift bits 23-8 down into d0.w (high:mid)
		lea		$FFFF8201,a0	; Shifter video base high byte register

		move.w		sr,d1		; Save current status register before changing IPL
		ori.w		#$0700,sr	; Mask all interrupts (IPL = 7)

		; Movep writes every other byte
		movep.w		d0,0(a0)	; Write high byte to $FFFF8201, mid byte to $FFFF8203

		move.w		d1,sr		; Restore previous IPL mask
		rts