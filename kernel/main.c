#include <stdint.h>

#include "drivers/uart.h"
#include "fs/device.h"
#include "fs/vfs.h"
#include "kernel/cpu.h"
#include "kernel/initramfs.h"
#include "kernel/irq.h"
#include "kernel/kthread.h"
#include "kernel/panic.h"
#include "kernel/printk.h"
#include "kernel/scheduler/scheduler.h"
#include "kernel/scheduler/sleep.h"
#include "kernel/scheduler/wait.h"
#include "kernel/task.h"
#include "kernel/user_thread.h"
#include "mm/heap.h"
#include "mm/kmap.h"
#include "mm/memory.h"
#include "mm/mmu.h"
#include "mm/page.h"
#include "mm/pgtable.h"

#define DELAY_CYCLES 1000000
#define SLEEP_TICKS 500

void thread_a(void* arg) {
  (void)arg;
  uint32_t n = 0;
  while (1) {
    for (volatile int i = 0; i < DELAY_CYCLES; i++);
    if ((n++ % 1000) == 0) printk("A\n");
    yield();
  }
}

void thread_b(void* arg) {
  (void)arg;
  uint32_t n = 0;
  while (1) {
    for (volatile int i = 0; i < DELAY_CYCLES; i++);
    if ((n++ % 1000) == 0) printk("B\n");
    yield();
  }
}

void thread_sleep_test(void* arg) {
  (void)arg;
  while (1) {
    task_sleep(SLEEP_TICKS, current_task);
    printk("[sleep_test]\n");
  }
}

void kernel_entry(void) {
  uart_init();
  printk("UART initialized\n");

  exception_init();
  printk("Exceptions initialized\n");

  irq_init();
  printk("IRQ initialized\n");

  uart_irq_init();
  printk("UART IRQ initialized\n");

  memory_init();
  printk("Memory initialized\n");

  if (vfs_init() < 0) panic("Failed to initialize VFS");
  if (devices_init() < 0) panic("Failed to initialize devices");
  printk("VFS initialized\n");

  printk("Testing L3 page allocation...\n");

  // 16 byte allocations
  int* p1 = kmalloc(sizeof(int) * 4);
  int* p2 = kmalloc(sizeof(int) * 4);
  int* p3 = kmalloc(sizeof(int) * 4);

  // 128 byte allocations
  int* p4 = kmalloc(sizeof(int) * 32);
  int* p5 = kmalloc(sizeof(int) * 32);
  int* p6 = kmalloc(sizeof(int) * 32);

  printk("Allocated p1=%lx\n", (uint64_t)p1);
  printk("Allocated p2=%lx\n", (uint64_t)p2);
  printk("Allocated p3=%lx\n", (uint64_t)p3);
  printk("Allocated p4=%lx\n", (uint64_t)p4);
  printk("Allocated p5=%lx\n", (uint64_t)p5);
  printk("Allocated p6=%lx\n", (uint64_t)p6);

  for (int i = 0; i < 32; ++i) {
    p4[i] = i;
  }

  kfree(p4);
  kmalloc(128);

  // Starting at i = 2 since the first 8 bytes are overwritten on free()
  for (int i = 2; i < 32; ++i) {
    if (p4[i] != i) printk("Write test failed\n");
  }
  printk("Write test passed\n");

  scheduler_init();
  printk("Scheduler initialized\n");

  struct task* t1 = kthread_create(thread_a, NULL);
  struct task* t2 = kthread_create(thread_b, NULL);
  struct task* t3 = kthread_create(thread_sleep_test, NULL);

  initramfs_init();
  printk("Initramfs initialized\n");

  load_init();

  irq_enable();
  yield();

  while (1) {
    __asm__ volatile("WFI");
  }
}
