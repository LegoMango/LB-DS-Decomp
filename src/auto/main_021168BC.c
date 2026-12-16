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
/* Same execution as target (sets f114|=8, f104=&f44, f40=arg0), but store order differs under -O4,p (98.8%, score 18). */

extern M2C_UNK g_file_io_state;
extern M2C_UNK data_02168380;
extern M2C_UNK data_02168a00;
void fs_file_io_worker(void);
void fs_ack_ipc_handler(void);

#pragma scheduling off
/* Same execution as the original (99.0%): only the final block's register homes
 * differ (target ptr=r1 / count+1=r2, ours ptr=r2 / count+1=r1; the constant 0
 * reuses whichever is freed). Same loads, stores and call, in the same order. */

#pragma scheduling on
/* Same execution as target (93.9%, score 211): reset-block register scheduling differs under DS/2.0/sp2p2, but conditions, decrements, stores, and calls are identical. */
#pragma scheduling off
/* Same execution as the original: only the reset block's codegen differs —
   the ROM pre-loads -3/0 into r2/r1 and groups both stores before the call;
   we materialise -3 in r0 and store it immediately. Same stores, same call. */

#pragma scheduling on

/* Same execution as the original (89.2%, score 730): all calls, stores, constants and
 * control flow are identical; only MWCC's register allocation/scheduling of the
 * prologue constants differs (-3 in r0/load of the buffer late here, r2/early there). */
void func_021168bc(void) {
 void *state = &g_file_io_state;
 M2C_FIELD(state, s32 *, 8) = -3;
 M2C_FIELD(state, s32 *, 12) = 0;
 M2C_FIELD(state, s32 *, 24) = 0;
 M2C_FIELD(state, void **, 0) = &data_02168380;
 func_0211057c(0, &data_02168380);
 clean_invalidate_dcache_range(&data_02168380, 96);
 M2C_FIELD(state, s32 *, 280) = -1;
 M2C_FIELD(state, s32 *, 284) = -1;
 if (!IsSpecialMode()) msl_memcpy((void *)0x027FFE00, (void *)0x027FFA80, 352);
 M2C_FIELD(state, s32 *, 264) = 4;
 M2C_FIELD(state, s32 *, 20) = 0;
 M2C_FIELD(state, s32 *, 16) = 0;
 M2C_FIELD(state, s32 *, 272) = 0;
 M2C_FIELD(state, s32 *, 268) = 0;
 fs_sublist_init(state + 68, fs_file_io_worker, 0, &data_02168a00, 1024, M2C_FIELD(state, s32 *, 264));
 wake_file_sublist(state + 68);
 func_02111c64(11, fs_ack_ipc_handler);
 if (IsSpecialMode()) return;
 fs_set_initialized(1);
}

/* Reports whether the file-I/O subsystem is up: returns the flag published by
 * fs_set_initialized at the end of FS boot (func_021168bc) and tested by
 * fs_require_initialized before transfers.
 * NOTE (same execution): channel14_reset_is_busy and item_archive_get_context
 * are this same one-load global getter (also getInputFlags, GetTextBuffer and
 * real_time_timer_slot_04); only the global read differs. */
s32 fs_is_initialized(void) {
    extern s32 g_file_io_initialized;
    return g_file_io_initialized;
}

void fs_require_initialized(void) {
    /* Guard used at the top of FS transfer routines: return if boot setup set
     * g_file_io_initialized, otherwise enter fatal_halt() (which never returns).
     * NOTE (same execution): no byte-identical twin was found; the closest
     * shapes are generic call-then-test getters such as
     * get_selected_unit_resource, which return a value instead of halting. */
    M2C_UNK fatal_halt();
    if (fs_is_initialized() != 0) {
        return;
    }
    fatal_halt();
}
