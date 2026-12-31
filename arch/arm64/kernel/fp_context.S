#include "kernel/fp_context.h"

.arch_extension fp

.section .text
.global fp_save, fp_restore

fp_save:
    stp q0,  q1,  [x0, #FP_OFF_Q0_Q1]
    stp q2,  q3,  [x0, #FP_OFF_Q2_Q3]
    stp q4,  q5,  [x0, #FP_OFF_Q4_Q5]
    stp q6,  q7,  [x0, #FP_OFF_Q6_Q7]
    stp q8,  q9,  [x0, #FP_OFF_Q8_Q9]
    stp q10, q11, [x0, #FP_OFF_Q10_Q11]
    stp q12, q13, [x0, #FP_OFF_Q12_Q13]
    stp q14, q15, [x0, #FP_OFF_Q14_Q15]
    stp q16, q17, [x0, #FP_OFF_Q16_Q17]
    stp q18, q19, [x0, #FP_OFF_Q18_Q19]
    stp q20, q21, [x0, #FP_OFF_Q20_Q21]
    stp q22, q23, [x0, #FP_OFF_Q22_Q23]
    stp q24, q25, [x0, #FP_OFF_Q24_Q25]
    stp q26, q27, [x0, #FP_OFF_Q26_Q27]
    stp q28, q29, [x0, #FP_OFF_Q28_Q29]
    stp q30, q31, [x0, #FP_OFF_Q30_Q31]

    mrs x1, FPSR
    str x1, [x0, #FP_OFF_FPSR]
    mrs x1, FPCR
    str x1, [x0, #FP_OFF_FPCR]

    ret

// Only call from kernel code compiled with -mgeneral-regs-only.
// Restoring the task also replaces the normally callee-saved d8-d15.
fp_restore:
    ldr x1, [x0, #FP_OFF_FPCR]
    msr FPCR, x1
    ldr x1, [x0, #FP_OFF_FPSR]
    msr FPSR, x1

    ldp q30, q31, [x0, #FP_OFF_Q30_Q31]
    ldp q28, q29, [x0, #FP_OFF_Q28_Q29]
    ldp q26, q27, [x0, #FP_OFF_Q26_Q27]
    ldp q24, q25, [x0, #FP_OFF_Q24_Q25]
    ldp q22, q23, [x0, #FP_OFF_Q22_Q23]
    ldp q20, q21, [x0, #FP_OFF_Q20_Q21]
    ldp q18, q19, [x0, #FP_OFF_Q18_Q19]
    ldp q16, q17, [x0, #FP_OFF_Q16_Q17]
    ldp q14, q15, [x0, #FP_OFF_Q14_Q15]
    ldp q12, q13, [x0, #FP_OFF_Q12_Q13]
    ldp q10, q11, [x0, #FP_OFF_Q10_Q11]
    ldp q8,  q9,  [x0, #FP_OFF_Q8_Q9]
    ldp q6,  q7,  [x0, #FP_OFF_Q6_Q7]
    ldp q4,  q5,  [x0, #FP_OFF_Q4_Q5]
    ldp q2,  q3,  [x0, #FP_OFF_Q2_Q3]
    ldp q0,  q1,  [x0, #FP_OFF_Q0_Q1]

    ret
