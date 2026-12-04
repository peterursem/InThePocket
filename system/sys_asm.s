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
;		_asm_physbase
;		_asm_setscreen

;	Purpose:
;	Define system assembly routines

vid_base_hi	equ		$FFFF8201
vid_base_mid	equ		$FFFF8203

; ==== UINT32 *get_video_base(); ====
; PURPOSE: Gets memory address of buffer for monitor
; INPUT: N/A
; OUTPUT: Pointer to memory location of screen
		xdef		_asm_physbase

_asm_physbase:
		clr.l		d0
		lea		vid_base_hi,a0		; Load physbase address into a0
		movep.w		0(a0),d0		; d0.w = (vid_base_hi:vid_base_mid)
		lsl.l		#8,d0			; shift into bits 23-8
		rts

; ==== Function: asm_set_screen ====
; PURPOSE: Set a new physical base address for the front frame buffer
; INPUT: base (UINT32 *) Pointer to the new front buffer base
; OUTPUT: N/A
		xdef		_asm_set_screen

scrn_ptr	equ		4
_asm_set_screen:
		move.l		scrn_ptr(sp),d0	; d0 = 32-bit base address
		lsr.l		#8,d0		; Shift bits 23-8 down into d0.w (vid_base_hi:vid_base_mid)
		lea		vid_base_hi,a0	; Load physbase address into a0

		move.w		sr,d1		; Save current SR before changing IPL
		ori.w		#$0700,sr	; Mask all interrupts (IPL = 7)

		; Movep writes every other byte
		movep.w		d0,0(a0)	; Write high byte to $FFFF8201, mid byte to $FFFF8203

		move.w		d1,sr		; Restore previous SR
		rts