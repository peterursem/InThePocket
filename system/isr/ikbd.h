/*
	Peter Ursem
	purse327@mtroyal.ca

	Logan Campbell
	lcamp702@mtroyal.ca

	COMP2659-001
	Steve Kalmar

	In the Pocket - Checkpoint 5
	Due: Dec 9, 2026

	Header file for the IKBD ISR vector functions. The functions are defined in ikbd.s.

	system/isr/ikbd.h
*/

#ifndef IKBD_H
#define IKBD_H

/* ==== void ikbd_isr() ====

PURPOSE: Run routines for IKBD IRQs.

INPUT: None

OUTPUT: None
*/
void ikbd_isr();    /* IKBD ISR Vector*/

/*
==== void mask_ikbd_irq() ====

PURPOSE: Masks IKBD interrupts on the MFP.

INPUT: None

OUTPUT: None
*/
void mask_ikbd_irq();

/*
==== void unmask_ikbd_irq() ====

PURPOSE: Unmasks IKBD interrupts on the MFP.

INPUT: None

OUTPUT: None
*/
void unmask_ikbd_irq();

#endif