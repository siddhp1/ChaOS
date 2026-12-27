#include "kernel/irq_frame.h"

.arch_extension fp

.section .text
.global vectors
.align 11

vectors:
    // EL1t
    b sync_el1t
    .space 0x80-4
    b irq_el1t
    .space 0x80-4
    b fiq_el1t
    .space 0x80-4
    b serr_el1t
    .space 0x80-4

    // EL1h
    b sync_el1h
    .space 0x80-4
    b irq_el1h
    .space 0x80-4
    b fiq_el1h
    .space 0x80-4
    b serr_el1h
    .space 0x80-4

    // EL0
    b sync_el0
    .space 0x80-4
    b irq_el0
    .space 0x80-4
    b fiq_el0
    .space 0x80-4
    b serr_el0
    .space 0x80-4

sync_el1t:
    bl panic_sync
    b .

irq_el1t:
    bl panic_irq
    b .

fiq_el1t:
    bl panic_fiq
    b .

serr_el1t:
    bl panic_serr
    b .

sync_el1h:
    mrs x0, ESR_EL1
    lsr x0, x0, #26

    cmp x0, #0x25
    b.eq data_abort_el1h

    cmp x0, #0x21
    b.eq inst_abort_el1h

    bl panic_sync
    b .

irq_el1h:
    sub sp, sp, #IRQ_FRAME_SIZE

    stp x0,  x1,  [sp, #IRQ_OFF_X0_X1]
    stp x2,  x3,  [sp, #IRQ_OFF_X2_X3]
    stp x4,  x5,  [sp, #IRQ_OFF_X4_X5]
    stp x6,  x7,  [sp, #IRQ_OFF_X6_X7]
    stp x8,  x9,  [sp, #IRQ_OFF_X8_X9]
    stp x10, x11, [sp, #IRQ_OFF_X10_X11]
    stp x12, x13, [sp, #IRQ_OFF_X12_X13]
    stp x14, x15, [sp, #IRQ_OFF_X14_X15]
    stp x16, x17, [sp, #IRQ_OFF_X16_X17]
    stp x18, x19, [sp, #IRQ_OFF_X18_X19]
    stp x20, x21, [sp, #IRQ_OFF_X20_X21]
    stp x22, x23, [sp, #IRQ_OFF_X22_X23]
    stp x24, x25, [sp, #IRQ_OFF_X24_X25]
    stp x26, x27, [sp, #IRQ_OFF_X26_X27]
    stp x28, x29, [sp, #IRQ_OFF_X28_X29]
    str x30,      [sp, #IRQ_OFF_X30]

    mrs x0, elr_el1
    mrs x1, spsr_el1
    stp x0, x1, [sp, #IRQ_OFF_ELR_SPSR]

    mrs x0, SP_EL0
    str x0, [sp, #IRQ_OFF_USER_SP]

    stp q0,  q1,  [sp, #IRQ_OFF_Q0_Q1]
    stp q2,  q3,  [sp, #IRQ_OFF_Q2_Q3]
    stp q4,  q5,  [sp, #IRQ_OFF_Q4_Q5]
    stp q6,  q7,  [sp, #IRQ_OFF_Q6_Q7]
    stp q8,  q9,  [sp, #IRQ_OFF_Q8_Q9]
    stp q10, q11, [sp, #IRQ_OFF_Q10_Q11]
    stp q12, q13, [sp, #IRQ_OFF_Q12_Q13]
    stp q14, q15, [sp, #IRQ_OFF_Q14_Q15]
    stp q16, q17, [sp, #IRQ_OFF_Q16_Q17]
    stp q18, q19, [sp, #IRQ_OFF_Q18_Q19]
    stp q20, q21, [sp, #IRQ_OFF_Q20_Q21]
    stp q22, q23, [sp, #IRQ_OFF_Q22_Q23]
    stp q24, q25, [sp, #IRQ_OFF_Q24_Q25]
    stp q26, q27, [sp, #IRQ_OFF_Q26_Q27]
    stp q28, q29, [sp, #IRQ_OFF_Q28_Q29]
    stp q30, q31, [sp, #IRQ_OFF_Q30_Q31]

    mrs x0, FPSR
    str x0, [sp, #IRQ_OFF_FPSR]
    mrs x0, FPCR
    str x0, [sp, #IRQ_OFF_FPCR]

    bl irq_handler
    b interrupt_return

fiq_el1h:
    bl panic_fiq
    b .

serr_el1h:
    bl panic_serr
    b .

data_abort_el1h:
    bl data_abort_handler
    b .

inst_abort_el1h:
    bl prefetch_abort_handler
    b .

sync_el0:
    sub sp, sp, #IRQ_FRAME_SIZE

    stp x0, x1,   [sp, #IRQ_OFF_X0_X1]
    stp x2, x3,   [sp, #IRQ_OFF_X2_X3]
    stp x4, x5,   [sp, #IRQ_OFF_X4_X5]
    stp x6, x7,   [sp, #IRQ_OFF_X6_X7]
    stp x8, x9,   [sp, #IRQ_OFF_X8_X9]
    stp x10, x11, [sp, #IRQ_OFF_X10_X11]
    stp x12, x13, [sp, #IRQ_OFF_X12_X13]
    stp x14, x15, [sp, #IRQ_OFF_X14_X15]
    stp x16, x17, [sp, #IRQ_OFF_X16_X17]
    stp x18, x19, [sp, #IRQ_OFF_X18_X19]
    stp x20, x21, [sp, #IRQ_OFF_X20_X21]
    stp x22, x23, [sp, #IRQ_OFF_X22_X23]
    stp x24, x25, [sp, #IRQ_OFF_X24_X25]
    stp x26, x27, [sp, #IRQ_OFF_X26_X27]
    stp x28, x29, [sp, #IRQ_OFF_X28_X29]
    str x30,      [sp, #IRQ_OFF_X30]

    mrs x0, ELR_EL1
    mrs x1, SPSR_EL1
    stp x0, x1, [sp, #IRQ_OFF_ELR_SPSR]

    mrs x0, SP_EL0
    str x0, [sp, #IRQ_OFF_USER_SP]

    stp q0,  q1,  [sp, #IRQ_OFF_Q0_Q1]
    stp q2,  q3,  [sp, #IRQ_OFF_Q2_Q3]
    stp q4,  q5,  [sp, #IRQ_OFF_Q4_Q5]
    stp q6,  q7,  [sp, #IRQ_OFF_Q6_Q7]
    stp q8,  q9,  [sp, #IRQ_OFF_Q8_Q9]
    stp q10, q11, [sp, #IRQ_OFF_Q10_Q11]
    stp q12, q13, [sp, #IRQ_OFF_Q12_Q13]
    stp q14, q15, [sp, #IRQ_OFF_Q14_Q15]
    stp q16, q17, [sp, #IRQ_OFF_Q16_Q17]
    stp q18, q19, [sp, #IRQ_OFF_Q18_Q19]
    stp q20, q21, [sp, #IRQ_OFF_Q20_Q21]
    stp q22, q23, [sp, #IRQ_OFF_Q22_Q23]
    stp q24, q25, [sp, #IRQ_OFF_Q24_Q25]
    stp q26, q27, [sp, #IRQ_OFF_Q26_Q27]
    stp q28, q29, [sp, #IRQ_OFF_Q28_Q29]
    stp q30, q31, [sp, #IRQ_OFF_Q30_Q31]

    mrs x0, FPSR
    str x0, [sp, #IRQ_OFF_FPSR]
    mrs x0, FPCR
    str x0, [sp, #IRQ_OFF_FPCR]

    mrs x0, ESR_EL1
    lsr x0, x0, #26

    cmp x0, #0x15
    b.eq handle_svc

    cmp x0, #0x24
    b.eq data_abort_el0

    cmp x0, #0x20
    b.eq inst_abort_el0

    bl panic_sync
    b .

handle_svc:
    mov x0, sp
    bl handle_el0_sync
    b interrupt_return

irq_el0:
    b irq_el1h

fiq_el0:
    bl panic_fiq
    b .

serr_el0:
    bl panic_serr
    b .

data_abort_el0:
    bl data_abort_handler
    b interrupt_return

inst_abort_el0:
    bl prefetch_abort_handler
    b interrupt_return

interrupt_return:
    mov x0, sp
    bl schedule
    mov sp, x0

    ldr x0, [sp, #IRQ_OFF_FPCR]
    msr FPCR, x0
    ldr x0, [sp, #IRQ_OFF_FPSR]
    msr FPSR, x0

    ldp q30, q31, [sp, #IRQ_OFF_Q30_Q31]
    ldp q28, q29, [sp, #IRQ_OFF_Q28_Q29]
    ldp q26, q27, [sp, #IRQ_OFF_Q26_Q27]
    ldp q24, q25, [sp, #IRQ_OFF_Q24_Q25]
    ldp q22, q23, [sp, #IRQ_OFF_Q22_Q23]
    ldp q20, q21, [sp, #IRQ_OFF_Q20_Q21]
    ldp q18, q19, [sp, #IRQ_OFF_Q18_Q19]
    ldp q16, q17, [sp, #IRQ_OFF_Q16_Q17]
    ldp q14, q15, [sp, #IRQ_OFF_Q14_Q15]
    ldp q12, q13, [sp, #IRQ_OFF_Q12_Q13]
    ldp q10, q11, [sp, #IRQ_OFF_Q10_Q11]
    ldp q8,  q9,  [sp, #IRQ_OFF_Q8_Q9]
    ldp q6,  q7,  [sp, #IRQ_OFF_Q6_Q7]
    ldp q4,  q5,  [sp, #IRQ_OFF_Q4_Q5]
    ldp q2,  q3,  [sp, #IRQ_OFF_Q2_Q3]
    ldp q0,  q1,  [sp, #IRQ_OFF_Q0_Q1]

    ldr x0, [sp, #IRQ_OFF_USER_SP]
    msr SP_EL0, x0

    ldp x0, x1, [sp, #IRQ_OFF_ELR_SPSR]
    msr elr_el1, x0
    msr spsr_el1, x1

    ldr x30,      [sp, #IRQ_OFF_X30]
    ldp x28, x29, [sp, #IRQ_OFF_X28_X29]
    ldp x26, x27, [sp, #IRQ_OFF_X26_X27]
    ldp x24, x25, [sp, #IRQ_OFF_X24_X25]
    ldp x22, x23, [sp, #IRQ_OFF_X22_X23]
    ldp x20, x21, [sp, #IRQ_OFF_X20_X21]
    ldp x18, x19, [sp, #IRQ_OFF_X18_X19]
    ldp x16, x17, [sp, #IRQ_OFF_X16_X17]
    ldp x14, x15, [sp, #IRQ_OFF_X14_X15]
    ldp x12, x13, [sp, #IRQ_OFF_X12_X13]
    ldp x10, x11, [sp, #IRQ_OFF_X10_X11]
    ldp x8, x9,   [sp, #IRQ_OFF_X8_X9]
    ldp x6, x7,   [sp, #IRQ_OFF_X6_X7]
    ldp x4, x5,   [sp, #IRQ_OFF_X4_X5]
    ldp x2, x3,   [sp, #IRQ_OFF_X2_X3]
    ldp x0, x1,   [sp, #IRQ_OFF_X0_X1]

    add sp, sp, #IRQ_FRAME_SIZE
    eret
