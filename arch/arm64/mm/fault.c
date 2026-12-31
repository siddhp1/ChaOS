#include "fault.h"

#include <stdint.h>

#include "kernel/fp_context.h"
#include "kernel/initramfs.h"
#include "kernel/irq_frame.h"
#include "kernel/panic.h"
#include "kernel/printk.h"
#include "kernel/scheduler/scheduler.h"
#include "kernel/task.h"

static bool from_el0(uint64_t spsr) { return (spsr & 0xF) == SPSR_EL0; }

static const char* access_type_from_esr(uint64_t esr) {
  return (esr & (1ULL << 6)) ? "write" : "read";
}

static const char* reason_from_esr(uint64_t esr) {
  uint64_t dfsc = esr & 0x3F;
  if ((dfsc & 0x3C) == 0x04) return "translation fault";
  if ((dfsc & 0x3C) == 0x0C) return "permission fault";
  return "fault";
}

static void kill_user_task(const char* reason, uint64_t pc, uint64_t far,
                           const char* access_type) {
  if (!current_task) {
    panic("User fault with no current task");
  }

  printk("Segmentation fault: pid=%d pc=%lx far=%lx %s %s\n", current_task->pid,
         pc, far, access_type, reason);

  task_exit(current_task, 1);
}

// TODO: Move to a more appropriate location.
void fp_trap_handler(trapframe* frame) {
  if (!current_task || !from_el0(frame->spsr_el1) || current_task == fp_owner) {
    panic("Unexpected FP/NEON trap");
  }

  // If there is an owner, save the current register file state to its context.
  if (fp_owner) {
    fp_save(&fp_owner->fp);
  }

  fp_restore(&current_task->fp);

  fp_owner = current_task;
  fp_enable_user();
}

void data_abort_handler(void) {
  uint64_t elr, esr, far, spsr;

  __asm__ volatile("mrs %0, ELR_EL1" : "=r"(elr));
  __asm__ volatile("mrs %0, ESR_EL1" : "=r"(esr));
  __asm__ volatile("mrs %0, FAR_EL1" : "=r"(far));
  __asm__ volatile("mrs %0, SPSR_EL1" : "=r"(spsr));

  if (from_el0(spsr)) {
    kill_user_task(reason_from_esr(esr), elr, far, access_type_from_esr(esr));
    return;
  }

  printk("DATA ABORT!\nELR_EL1=%lx\nESR_EL1=%lx\nFAR_EL1=%lx\nSPSR_EL1=%lx",
         elr, esr, far, spsr);
  panic("Kernel page fault detected");
}

void prefetch_abort_handler(void) {
  uint64_t elr, esr, far, spsr;

  __asm__ volatile("mrs %0, ELR_EL1" : "=r"(elr));
  __asm__ volatile("mrs %0, ESR_EL1" : "=r"(esr));
  __asm__ volatile("mrs %0, FAR_EL1" : "=r"(far));
  __asm__ volatile("mrs %0, SPSR_EL1" : "=r"(spsr));

  if (from_el0(spsr)) {
    kill_user_task(reason_from_esr(esr), elr, far, "exec");
    return;
  }

  printk("PREFETCH ABORT!\nELR_EL1=%lx\nESR_EL1=%lx\nFAR_EL1=%lx\nSPSR_EL1=%lx",
         elr, esr, far, spsr);
  panic("Kernel instruction fetch fault detected");
}
