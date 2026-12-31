#ifndef TIMER_H
#define TIMER_H

// TODO: Increase frequency
#define TIMER_HZ 10
#define TIMER_IRQ 27

/**
 * @brief Set up the timer and enable periodic interrupts.
 */
void timer_init(void);
/**
 * @brief Handle a timer interrupt and account for elapsed ticks.
 * @param unused Unused argument.
 */
void timer_interrupt(void* unused);

#endif
