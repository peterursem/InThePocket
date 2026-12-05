#ifndef IKBD_H
#define IKBD_H

/* ==== void ikbd_isr() ====

PURPOSE: Run routines for IKBD IRQs.

INPUT: None

OUTPUT: None
*/
void ikbd_isr();    /* IKBD ISR Vector*/

void mask_ikbd_irq();
void unmask_ikbd_irq();

#endif