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

MFP_IERA		equ		$FFFA07			; MFP Interrupt Enable Register A
MFP_IERB		equ		$FFFA09			; MFP Interrupt Enable Register B
MFP_IPRA		equ		$FFFA0B			; MFP Interrupt Pending Register A
MFP_IPRB		equ		$FFFA0D			; MFP Interrupt Pending Register B
MFP_ISRA		equ		$FFFA0F			; MFP In-Service Register A
MFP_ISRB		equ		$FFFA11			; MFP In-Service Register B
MFP_IMRA		equ		$FFFA13			; MFP Interrupt Mask Register A
MFP_IMRB		equ		$FFFA15			; MFP Interrupt Mask Register B
MFP_VR			equ		$FFFA17			; MFP Vector Register
MFP_TBCR		equ		$FFFA1B			; MFP Timer B Control Register

KBD_CTRL		equ		$FFFC00			; Keyboard 6850 ACIA control register
KBD_DATA		equ		$FFFC02			; Keyboard 6850 ACIA data register

MFP_ACIA_BIT	equ		$40				; Bit 6: Keyboard/MIDI ACIA interrupt

; ==== void mfp_kbd_init() ====
; PURPOSE: Configure MFP and keyboard ACIA for keyboard interrupts only
; INPUT:   None
; OUTPUT:  None
		xdef		_mfp_kbd_init
_mfp_kbd_init:
		move.b		#$00,MFP_IERA		; Disable all MFP A interrupts
		move.b		#$00,MFP_IERB		; Disable all MFP B interrupts
		move.b		#$00,MFP_IMRA		; Mask all MFP A interrupts
		move.b		#$00,MFP_IMRB		; Mask all MFP B interrupts
		move.b		#$00,MFP_TBCR		; Stop Timer B

		move.b		#$00,MFP_IPRA		; Clear pending MFP A interrupts
		move.b		#$00,MFP_IPRB		; Clear pending MFP B interrupts
		move.b		#$00,MFP_ISRA		; Clear in-service MFP A interrupts
		move.b		#$00,MFP_ISRB		; Clear in-service MFP B interrupts

		move.b		#$48,MFP_VR			; Base vector $40 (ACIA -> vector $46 / $000118)

		move.b		KBD_DATA,d0			; Flush any unread keyboard byte
		move.b		#$03,KBD_CTRL		; Master reset keyboard ACIA
		move.b		#$96,KBD_CTRL		; Enable RX IRQ, /64 clock, 8N1

		move.b		#MFP_ACIA_BIT,MFP_IERB	; Enable ACIA interrupt in MFP
		move.b		#MFP_ACIA_BIT,MFP_IMRB	; Unmask ACIA interrupt in MFP
		rts

; ==== void mask_hbl_interrupts() ====
; PURPOSE: Mask Level 2 HBL interrupts and stop Timer B
; INPUT:   None
; OUTPUT:  None
		xdef		_mask_hbl_interrupts
_mask_hbl_interrupts:
		move.b		#$00,MFP_TBCR		; Stop Timer B
		move.b		MFP_IERA,d0			; Read IERA
		and.b		#$FE,d0				; Clear bit 0 (Timer B enable)
		move.b		d0,MFP_IERA			; Write back IERA

		move.b		MFP_IMRA,d0			; Read IMRA
		and.b		#$FE,d0				; Clear bit 0 (Timer B mask)
		move.b		d0,MFP_IMRA			; Write back IMRA

		move.w		sr,d0				; Read current Status Register
		and.w		#$F8FF,d0			; Clear IPL mask bits (bits 10..8)
		or.w		#$0300,d0			; Set IPL mask to 3 (masks Level 2 HBL, keeps Level 6 MFP)
		move.w		d0,sr				; Apply updated Status Register
		rts