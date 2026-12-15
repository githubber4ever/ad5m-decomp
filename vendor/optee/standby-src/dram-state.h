#ifndef STANDBY_DRAM_STATE_H
#define STANDBY_DRAM_STATE_H
#include <stdint.h>

/* Sizes hold on any ABI (uint32 words): saved SP 4B, DRAM snapshot
 * 110 words / 440B. Linked standby.elf: standby_saved_sp at 0x220d0
 * (4B), standby_dram_state at 0x220d4 (440B) ending at 0x2228c, which
 * places standby_clock_saved_aux and standby_twi_state where stock
 * puts them; a [100]/[106] declaration would shift both by 16B+.
 * Pinning here (not only in dram-state.c) keeps every includer honest. */
extern uint32_t standby_saved_sp;
extern uint32_t standby_dram_state[110];
_Static_assert(sizeof(standby_saved_sp) == 4, "saved SP word");
_Static_assert(sizeof(standby_dram_state) == 440, "DRAM snapshot 110 words");
void standby_dram_restore_lanes(void);
int standby_dram_configure_modulation(uint32_t *parameters, volatile uint32_t *control,
                                     volatile uint32_t *modulation);
unsigned standby_dram_program_pll(unsigned alternate, uint32_t *parameters);
void standby_dram_restore_common_config(void);
void standby_dram_configure_tpr5_6(uint32_t *parameters);
int standby_dram_resume_core(uint32_t *parameters);
int standby_dram_resume(unsigned alternate, uint32_t *parameters);
/* dram.S standby_dram_suspend ends `mov r0,r5` (r5=0) then
 * `pop {r4,r5,r6,pc}`: r0 is a defined 0 on return, so int matches
 * the asm (a void spelling would hide the defined return). */
int standby_dram_suspend(void);
/* resume_default tails to standby_dram_resume (mov r1,r0; mov r0,#0;
 * b standby_dram_resume), so it returns resume's int. */
int standby_dram_resume_default(uint32_t *parameters);
/* suspend_all: bl standby_dram_master_disable then tail-b
 * standby_dram_suspend, so it likewise returns suspend's int (0). */
int standby_dram_suspend_all(void);
/* resume_all forwards its parameters register (r0) to resume_default:
 * entry.S loads r0=params before bl standby_dram_resume_all, and
 * resume_default moves r0->r1 for standby_dram_resume. Returns 0
 * (mov r0,#0 after bl standby_dram_master_enable in dram.S). */
int standby_dram_resume_all(uint32_t *parameters);
#endif
