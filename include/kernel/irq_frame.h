#ifndef IRQ_FRAME_H
#define IRQ_FRAME_H

// IRQ stack frame layout (51 x 16-byte slots)
#define IRQ_FRAME_SIZE (16 * 51)

// General-purpose registers and exception state
#define IRQ_OFF_X0_X1 (16 * 0)
#define IRQ_OFF_X2_X3 (16 * 1)
#define IRQ_OFF_X4_X5 (16 * 2)
#define IRQ_OFF_X6_X7 (16 * 3)
#define IRQ_OFF_X8_X9 (16 * 4)
#define IRQ_OFF_X10_X11 (16 * 5)
#define IRQ_OFF_X12_X13 (16 * 6)
#define IRQ_OFF_X14_X15 (16 * 7)
#define IRQ_OFF_X16_X17 (16 * 8)
#define IRQ_OFF_X18_X19 (16 * 9)
#define IRQ_OFF_X20_X21 (16 * 10)
#define IRQ_OFF_X22_X23 (16 * 11)
#define IRQ_OFF_X24_X25 (16 * 12)
#define IRQ_OFF_X26_X27 (16 * 13)
#define IRQ_OFF_X28_X29 (16 * 14)
#define IRQ_OFF_X30 (16 * 15)
#define IRQ_OFF_ELR_SPSR (16 * 16)
#define IRQ_OFF_USER_SP (16 * 17) // 8 bytes

// NEON and floating-point state
#define IRQ_OFF_Q0_Q1 (16 * 18)
#define IRQ_OFF_Q2_Q3 (16 * 20)
#define IRQ_OFF_Q4_Q5 (16 * 22)
#define IRQ_OFF_Q6_Q7 (16 * 24)
#define IRQ_OFF_Q8_Q9 (16 * 26)
#define IRQ_OFF_Q10_Q11 (16 * 28)
#define IRQ_OFF_Q12_Q13 (16 * 30)
#define IRQ_OFF_Q14_Q15 (16 * 32)
#define IRQ_OFF_Q16_Q17 (16 * 34)
#define IRQ_OFF_Q18_Q19 (16 * 36)
#define IRQ_OFF_Q20_Q21 (16 * 38)
#define IRQ_OFF_Q22_Q23 (16 * 40)
#define IRQ_OFF_Q24_Q25 (16 * 42)
#define IRQ_OFF_Q26_Q27 (16 * 44)
#define IRQ_OFF_Q28_Q29 (16 * 46)
#define IRQ_OFF_Q30_Q31 (16 * 48)
#define IRQ_OFF_FPSR (16 * 50)
#define IRQ_OFF_FPCR (16 * 50 + 8)

#define SPSR_EL0 0x0
#define SPSR_EL1H 0x5

#ifndef __ASSEMBLER__
#include <stdint.h>

typedef struct irq_frame {
  uint64_t x[31];
  uint64_t _pad_x30;
  uint64_t elr_el1;
  uint64_t spsr_el1;
  uint64_t sp_el0;
  uint64_t _pad_sp;
  uint8_t q[32][16];
  uint64_t fpsr;
  uint64_t fpcr;
} trapframe;

#endif
#endif
