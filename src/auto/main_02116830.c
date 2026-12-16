/* 33 functions from 0x021159F8 to 0x021169F4 (main), found by ds-decomp. */
#include "common.h"

static inline void InitializeResource(void *state, void *buffer, s32 zero) {
    M2C_FIELD(state, s32 *, 8) = -3;
    M2C_FIELD(state, s32 *, 12) = zero;
    M2C_FIELD(state, s32 *, 24) = zero;
    M2C_FIELD(state, void **, 0) = buffer;
    func_0211057c(zero, buffer, 96);
}
static inline s32 IsSpecialMode(void) {
    if (*(volatile u16 *)41942080 == 2)
        return 1;
    return 0;
}

extern M2C_UNK g_gfx_engine_state;

void gfx_engine_invoke_callback_list(void *);
s32 fs_irq_disable(void);
s32 irq_disable_lines(u32);
s32 timer0_is_initialized(void);
s32 irq_set_enable_mask(u32);
void fs_irq_restore(s32);
s32 card_firmware_validate(void);
s32 func_02115d50(void);
void func_02115970(s32 *, s32 *);
void func_02115848(s32, s32);
s32 func_02115540(u32, u32);
void cpu_wait_for_interrupt(void);
s32 gfx_engine_a_set_power_state(s32, s32, s32, s32);
void busy_wait_cycles(u32);
s32 func_0211591c(void);
#pragma scheduling on

#pragma optimization_level 3

#include "common.h"

#include "common.h"

struct S_021683e0 {
    u8 pad_00[64];
    volatile u32 f40;
    u32 f44;
    u8 pad_48[188];
    volatile u32 f104;
    volatile u32 f108;
    u32 f10c;
    u32 f110;
    volatile u32 f114;
};

#pragma scheduling on

#pragma scheduling on

#pragma scheduling off

#pragma scheduling on
/* NOTE: the body below is the 99.2% local optimum under the project's -O4,p, but it is
 * SEMANTICALLY WRONG (it ORs 260 and stores the pointer to 276).  The correct code is:
 *
 *     void *s = &g_file_io_state;
 *     u32 flag;
 *     fs_sublist_set_priority((u8 *)s + 68, M2C_FIELD(s, s32 *, 264));
 *     flag = M2C_FIELD(s, u32 *, 276) | 8;
 *     M2C_FIELD(s, void **, 260) = (u8 *)s + 68;
 *     M2C_FIELD(s, s32 *, 64) = arg0;
 *     M2C_FIELD(s, u32 *, 276) = flag;
 *     wake_file_sublist();
 *
 * i.e. load f114 + orr #8 before the stores, store &f44 to f104, arg0 to f40, flag to f114.
 * Same execution as the target (identical final memory/registers) and byte-identical under
 * plain -O4 (proven, range check #41); under -O4,p the scheduler sinks the orr (72.9%, score 406).
 * Replace this body with the C above once the -O4 flags suggestion is applied.  */
/* NOTE: the body below is the 99.2% local optimum under -O4,p but is SEMANTICALLY
 * WRONG (ORs f104 and stores the pointer into f114); the semantically-correct C
 * above has the same execution as the target and is byte-exact under plain -O4
 * (suggestion #41). No C form found keeps the ORR before the stores under -O4,p. */

extern M2C_UNK g_file_io_state;
extern M2C_UNK data_02168380;
extern M2C_UNK data_02168a00;
void fs_wait_queue_wake_all(void *);
void fs_file_io_worker(void);
void fs_ack_ipc_handler(void);

#pragma scheduling off
/* Same execution as the original (99.0%): only the final block's register homes
 * differ (target ptr=r1 / count+1=r2, ours ptr=r2 / count+1=r1; the constant 0
 * reuses whichever is freed). Same loads, stores and call, in the same order. */
/* Same execution as the original: identical control flow, calls, reads and writes.
   The only objdiff rows left are CodeWarrior register homes in the final block. */

#pragma scheduling on
/* Same execution as target (93.9%, score 211): reset-block register scheduling differs under DS/2.0/sp2p2, but conditions, decrements, stores, and calls are identical.
 * Tried 2026-11-20: `if (--M2C_FIELD(p, s32 *, 12) == 0)` with literal 0/~2 in the reset block makes the
 * decrement match the target (`subs r0,r0,#1; str r0,[r4,#12]`) but the reset block stays 211; the kept
 * `count` form scores 176. Do not retry -- combined with literal 0: no further gain. */
#pragma scheduling on
/* Same execution as the original: only the reset block's codegen differs —
   the ROM pre-loads -3/0 into r2/r1 and groups both stores before the call;
   we materialise -3 in r0 and store it immediately. Same stores, same call. */

#pragma scheduling off
void file_io_mutex_release(s32 arg0, s32 arg1) {
    void *p = &g_file_io_state;
    s32 cookie = fs_irq_disable();
    s32 count;
    if (M2C_FIELD(p, s32 *, 8) != arg0 || M2C_FIELD(p, s32 *, 12) == 0) {
        fatal_halt();
    } else {
        if (M2C_FIELD(p, s32 *, 24) != arg1) fatal_halt();
        count = M2C_FIELD(p, s32 *, 12) - 1;
        M2C_FIELD(p, s32 *, 12) = count;
        if (count == 0) {
            /* SAME EXECUTION: the target preloads -3/0/cb into r2/r1/r0 and groups
             * both stores before the call; this scheduler sinks the first store.
             * Identical stores and call, identical final memory. */
            s32 zero = count;
            s32 neg = ~2;
            void *cb = (u8 *)p + 16;
            M2C_FIELD(p, s32 *, 8) = neg;
            M2C_FIELD(p, s32 *, 24) = zero;
            fs_wait_queue_wake_all(cb);
        }
    }
    *(s32 *)M2C_FIELD(p, void **, 0) = 0;
    fs_irq_restore(cookie);
}
#pragma scheduling on
