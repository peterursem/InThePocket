;	Peter Ursem
;	purse327@mtroyal.ca

;	Logan Campbell
;	lcamp702@mtroyal.ca

;	COMP2659-001
;	Steve Kalmar

;	In the Pocket - Checkpoint 5
;	Due: Dec 9, 2026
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

MIDI_CTRL	equ     	$FFFC04			; MIDI 6850 status/control register
; ==== void disable_midi() ====
; PURPOSE: Run disable MIDI IRQs
; INPUT: None
; OUTPUT: None
		xdef		_disable_midi
_disable_midi:
		bclr.b		#7,MIDI_CTRL		; Disable MIDI IRQ 
		rts

; ==== void enable_midi() ====
; PURPOSE: Run enable MIDI IRQs
; INPUT: None
; OUTPUT: None
		xdef		_enable_midi
_enable_midi:
		bset.b		#7,MIDI_CTRL		; Disable MIDI IRQ 
		rts