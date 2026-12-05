;	Peter Ursem
;	purse327@mtroyal.ca

;	Logan Campbell
;	lcamp702@mtroyal.ca

;	COMP2659-001
;	Steve Kalmar

;	In the Pocket - Checkpoint 5
;	Due: Dec 9, 2026
;	system/isr/ikbd.s

;	Status:
;	  Not Tested:
;
;	  Tested:
;		_ikbd_isr
;		_mask_ikbd_irq
;		_unmask_ikbd_irq

;	Purpose:
;	Define IKBD ISR routines

IKBD_CTRL	equ     	$FFFC00			; IKBD 6850 status/control register
IKBD_DATA	equ     	$FFFC02			; IKBD 6850 data register
MFP_ISRB	equ		$FFFA11			; MFP In-Service Register B
MFP_IMRB	equ		$FFFA15			; MFP Interrupt Mask Register B

; ==== void ikbd_isr() ====
; PURPOSE: Run routines for IKBD IRQs.
; INPUT: None
; OUTPUT: None
		xdef		_ikbd_isr
		xref		_process_byte
_ikbd_isr:
		movem.l		d0-d2/a0-a2,-(sp)	; Save C scratch registers
		move.b		IKBD_CTRL,d0		; Read IKBD 6850 status
		btst		#7,d0			; Did IKBD actually assert IRQ?
		beq.s		ikbd_end		; Ignore spurious or MIDI interrupts

		clr.w		-(sp)
		move.b		IKBD_DATA,1(sp)		; Read byte (clears RDRF & overrun)
		jsr		_process_byte		; Decode byte in C state machine
		addq.l		#2,sp			; Super pop

ikbd_end:	movem.l		(sp)+,d0-d2/a0-a2	; Restore registers
		bclr.b		#6,MFP_ISRB		; Acknowledge IKBD interrupt in MFP
		rte

; ==== void mask_ikbd_irq() ====
; PURPOSE: Masks IKBD interrupts on the MFP.
; INPUT: None
; OUTPUT: None
		xdef		_mask_ikbd_irq
_mask_ikbd_irq:
		bclr		#6,MFP_IMRB
		rts

; ==== void unmask_ikbd_irq() ====
; PURPOSE: Unmasks IKBD interrupts on the MFP.
; INPUT: None
; OUTPUT: None
		xdef		_unmask_ikbd_irq
_unmask_ikbd_irq:
		bset		#6,MFP_IMRB
		rts