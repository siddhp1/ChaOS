#ifndef FP_CONTEXT_H
#define FP_CONTEXT_H

// NEON and floating-point state in struct fp_context
#define FP_OFF_Q0_Q1 (16 * 0)
#define FP_OFF_Q2_Q3 (16 * 2)
#define FP_OFF_Q4_Q5 (16 * 4)
#define FP_OFF_Q6_Q7 (16 * 6)
#define FP_OFF_Q8_Q9 (16 * 8)
#define FP_OFF_Q10_Q11 (16 * 10)
#define FP_OFF_Q12_Q13 (16 * 12)
#define FP_OFF_Q14_Q15 (16 * 14)
#define FP_OFF_Q16_Q17 (16 * 16)
#define FP_OFF_Q18_Q19 (16 * 18)
#define FP_OFF_Q20_Q21 (16 * 20)
#define FP_OFF_Q22_Q23 (16 * 22)
#define FP_OFF_Q24_Q25 (16 * 24)
#define FP_OFF_Q26_Q27 (16 * 26)
#define FP_OFF_Q28_Q29 (16 * 28)
#define FP_OFF_Q30_Q31 (16 * 30)
#define FP_OFF_FPSR (16 * 32)
#define FP_OFF_FPCR (16 * 32 + 8)

#ifndef __ASSEMBLER__
struct fp_context;

void fp_save(struct fp_context* ctx);
void fp_restore(const struct fp_context* ctx);
void fp_enable_user(void);
void fp_disable_user(void);

#endif
#endif
