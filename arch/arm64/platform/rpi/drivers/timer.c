/**
 * @file
 * @brief Provides physical timer interrupts for the scheduler.
 *
 * Uses CNTPCT_EL0 as the counter, CNTP_CVAL_EL0 to set absolute deadlines,
 * and CNTP_CTL_EL0 to enable the timer.
 */

#include "timer.h"

#include <stdint.h>

#include "kernel/irq.h"
#include "kernel/scheduler/scheduler.h"

/** Number of hardware counter counts between scheduler ticks. */
static uint64_t timer_interval_ticks;
/** Hardware counter value for the next absolute deadline. */
static uint64_t next_deadline;

/**
 * @brief Read the current hardware counter.
 * @return Current counter value.
 */
static uint64_t timer_read_counter(void) {
  uint64_t counter;

  __asm__ volatile(
      "isb\n"
      "mrs %0, CNTPCT_EL0"
      : "=r"(counter)
      :
      : "memory");
  return counter;
}

/**
 * @brief Set the counter value when the timer should fire.
 * @param deadline Absolute counter value for the next interrupt.
 */
static void timer_set_deadline(uint64_t deadline) {
  __asm__ volatile(
      "msr CNTP_CVAL_EL0, %0\n"
      "isb"
      :
      : "r"(deadline)
      : "memory");
}

void timer_init(void) {
  // Read the hardware counter frequency
  uint64_t cntfrq;
  __asm__ volatile("mrs %0, CNTFRQ_EL0" : "=r"(cntfrq));

  // Round up to prevent 0 tick interval
  timer_interval_ticks = (cntfrq + TIMER_HZ - 1) / TIMER_HZ;
  if (timer_interval_ticks == 0) {
    timer_interval_ticks = 1;
  }

  register_irq(TIMER_IRQ, timer_interrupt);

  // Set the first tick one interval from now
  next_deadline = timer_read_counter() + timer_interval_ticks;
  timer_set_deadline(next_deadline);

  // Enable the timer
  __asm__ volatile(
      "msr CNTP_CTL_EL0, %0\n"
      "isb"
      :
      : "r"((uint64_t)1)
      : "memory");
}

void timer_interrupt(void* unused) {
  (void)unused;

  uint64_t now = timer_read_counter();

  if ((int64_t)(now - next_deadline) < 0) {
    return;
  }

  // Count the expired deadline and any additional tick deadlines passed
  uint64_t elapsed = 1 + (now - next_deadline) / timer_interval_ticks;

  next_deadline += elapsed * timer_interval_ticks;
  timer_set_deadline(next_deadline);

  // Update system_tick and scheduler for each elapsed tick
  for (uint64_t tick = 0; tick < elapsed; tick++) {
    system_tick++;
    scheduler_tick();
  }
}
