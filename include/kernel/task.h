#ifndef TASK_H
#define TASK_H

#include <stdint.h>

#include "kernel/scheduler/wait.h"

// Number of hardware timer interrupts before scheduling
#define DEFAULT_TIME_SLICE 1

#define KSTACK_SIZE 4096

enum task_mode { TASK_MODE_KERNEL, TASK_MODE_USER };

enum task_state {
  TASK_READY,
  TASK_RUNNING,
  TASK_BLOCKED,
  TASK_ZOMBIE,
  TASK_SLEEPING,
};

struct fp_context {
  uint8_t q[32][16];
  uint64_t fpsr;
  uint64_t fpcr;
};

struct task {
  enum task_state state;
  int32_t pid;

  void (*fn)(void*);
  void* arg;

  uintptr_t stack;
  uintptr_t irq_sp;

  int32_t time_slice;
  uint64_t wakeup_tick;

  enum task_mode mode;
  uintptr_t ttbr0;

  bool fp_used;
  // TODO: Either align the FP context to 16 bytes or allocate it dynamically.
  struct fp_context fp;

  int32_t exit_status;

  struct task* parent;
  struct task* first_child;
  struct task* sibling_next;

  struct task* next;
  struct wait_queue wait_child_queue;
};

void* alloc_stack(void);
struct task* alloc_task(void);
void create_irq_frame(struct task* task, uintptr_t stack_top,
                      uintptr_t entry_fn, uintptr_t user_stack_top);
void destroy_task(struct task* task);
void task_exit(struct task* task, int32_t exit_status);

void add_child(struct task* parent, struct task* child);
void remove_child(struct task* parent, struct task* child);
struct task* find_child_by_pid(struct task* parent, int32_t pid);

#endif
