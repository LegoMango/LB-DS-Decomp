/* 31 functions from 0x0211A5CC to 0x0211B3A0 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    s32 (*fn0)(void *);
    s32 (*fn1)(void *);
    s32 result;
    s32 pad[6];
} UnkJob0211a910;

typedef struct {
    u32 handle;
    struct {
        u32 open_mode : 2;
        u32 io_mode : 3;
        u32 buffer_mode : 2;
        u32 file_kind : 3;
        u32 file_orientation : 2;
        u32 binary_io : 1;
    } mode;
    struct {
        u32 io_state : 3;
        u32 free_buffer : 1;
        u32 eof : 1;
        u32 error : 1;
    } state;
    u8 char_buffer;
    u8 char_buffer_overflow;
    u8 filler[2];
    u32 position;
    u8 *buffer;
    u32 buffer_size;
    u8 *buffer_ptr;
    u32 buffer_len;
    u32 buffer_alignment;
    u32 buffer_pos;
} MslFile;

#pragma peephole off

#pragma peephole on

#pragma scheduling off
/* Same execution as target (96.0%, score 235): r6/r7 register-home swap (stack buffer vs cookie) under DS/2.0/sp2p2; control flow, calls, stack frame, copies, and data accesses are identical.
 * Tried: pointer-to-job local (worse, 94.8%), declaration reorder, arg0 local copy, register asm in-func (compiles once split to first-in-file but MWCC ignores the binding), file-scope register asm (illegal storage class). */
void func_0211a910(void *arg0) {
    struct Job { s32 (*fn0)(void *); s32 (*fn1)(void *); s32 result; s32 pad[6]; };
    s32 var_r4;
    s32 var_r5;
    s32 var_r9;
    s32 var_r10;
    s32 var_r11;
    s32 temp_r7;
    M2C_UNK func_0211069c(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK func_0210faa8();
    M2C_UNK func_0210e200(M2C_UNK);
    M2C_UNK func_0210fabc(M2C_UNK);
    M2C_UNK fs_idle_sublist_entry();
    extern M2C_UNK data_02169968;
    s32 (*temp_fn1)(void *);
    M2C_UNK sp0[9];

    var_r4 = 0;
    var_r10 = var_r4;
    var_r9 = var_r4;
    var_r5 = var_r4;
    var_r11 = 36;
    while (1) {
        func_0211069c((M2C_UNK)sp0, var_r5, var_r11);
        temp_r7 = func_0210faa8();
        while (M2C_FIELD(arg0, s32 *, 192) == 0) {
            func_0210e200(var_r4);
        }
        *(struct Job *)sp0 = *(struct Job *)M2C_FIELD(arg0, void **, 192);
        func_0210fabc(temp_r7);
        if (((struct Job *)sp0)->fn0 != NULL) {
            ((struct Job *)sp0)->result = ((struct Job *)sp0)->fn0(sp0);
        }
        temp_r7 = func_0210faa8();
        temp_fn1 = ((struct Job *)sp0)->fn1;
        M2C_FIELD(&data_02169968, u8 *, 38) = var_r10;
        if (temp_fn1 != NULL) {
            temp_fn1(sp0);
        }
        if (M2C_FIELD(&data_02169968, s32 *, 0) == 0) {
            break;
        }
        M2C_FIELD(arg0, s32 *, 192) = var_r9;
        func_0210fabc(temp_r7);
    }
    fs_idle_sublist_entry();
}
#pragma scheduling on
/* Return the number of set bits (population count) in a 32-bit value using the
 * SWAR add/shift cascade: sum adjacent bits, then 2-bit fields, then nibbles,
 * then bytes, leaving the total in the low byte.
 * NOTE (same execution): u64_popcount (src/auto/main_0211DACC.c) is this same
 * cascade widened to 64 bits; the two are not byte-identical twins. */
u8 u32_popcount(u32 value) {
    u32 pair_bits;
    u32 nibble_bits;
    u32 byte_bits;
    u32 halfword_bits;

    pair_bits = value - (SWAR_ALT_BITS32 & (value >> 1));
    nibble_bits = (pair_bits & SWAR_PAIR_BITS32) + (SWAR_PAIR_BITS32 & (pair_bits >> 2));
    byte_bits = (nibble_bits + (nibble_bits >> 4)) & SWAR_NIBBLE_BITS32;
    halfword_bits = byte_bits + (byte_bits >> 8);
    return (u8)(halfword_bits + (halfword_bits >> 16));
}

/* Returns 1 when a wireless transfer item is a message record: nonzero type, zero
 * scan id, and the 8-byte signature at +80 has one of the two magic words and kind 4.
 * NOTE (same execution): no byte-identical twin; the companion scan-result path in
 * func_020f34dc handles the records this predicate rejects. */
s32 msg_comm_item_is_message(void *item) {
    u16 signature[4];
    M2C_UNK clean_dcache_range(void *, M2C_UNK);
    M2C_UNK msl_memcpy(void *, void *, M2C_UNK);

    if (item == NULL) {
        return 0;
    }
    if (M2C_FIELD(item, u16 *, MSG_COMM_ITEM_TYPE_OFF) == 0) {
        return 0;
    }
    msl_memcpy(item + MSG_COMM_ITEM_SIGNATURE_OFF, signature, MSG_COMM_ITEM_SIGNATURE_SIZE);
    clean_dcache_range(signature, MSG_COMM_ITEM_SIGNATURE_SIZE);
    if (M2C_FIELD(item, s32 *, MSG_COMM_ITEM_SCAN_ID_OFF) == 0) {
        if (M2C_FIELD(signature, u16 *, 0) == MSG_COMM_ITEM_SIGNATURE_MAGIC_A || *(volatile u16 *)((s8 *)signature + 0) == MSG_COMM_ITEM_SIGNATURE_MAGIC_B) {
            if (M2C_FIELD(signature, u16 *, MSG_COMM_ITEM_SIGNATURE_KIND) == MSG_COMM_ITEM_KIND_MESSAGE) {
                return 1;
            }
        }
    }
    return 0;
}

/* MSL abort: raise SIGABRT (whose default disposition deliberately does nothing
 * here), set the atexit abort flag so msl_signal_exit skips global cleanup, then
 * exit with status 1.
 * NOTE (same execution): msl_signal_exit and msl_exit share this fatal-exit tail;
 * abort differs only by raising the signal and setting the abort flag first. */
void msl_abort(void) {
    void msl_signal_exit(s32 status);
    void msl_raise(s32 signal);
    extern M2C_UNK g_atexit_state;
    msl_raise(MSL_SIG_ABORT);
    M2C_FIELD(&g_atexit_state, s32 *, MSL_ATEXIT_ABORT_FLAG_OFF) = 1;
    msl_signal_exit(MSL_SIG_ABORT);
}

void msl_signal_exit(M2C_UNK exit_status) {
    M2C_UNK msl_exit(M2C_UNK);
    void msl_run_cleanup_handlers(void);
    extern M2C_UNK g_atexit_state;
    /* Default signal-action exit: unless an abort is already in progress, destroy
     * all registered global objects and run the one-shot signal callback, then exit.
     * Same execution as the other MSL fatal-exit paths (msl_raise / abort / terminate):
     * the cleanup+callback+exit sequence is shared, only the exit status differs. */
    if (M2C_FIELD(&g_atexit_state, s32 *, MSL_ATEXIT_ABORT_FLAG_OFF) == 0) {
        msl_run_cleanup_handlers();
        if (M2C_FIELD(&g_atexit_state, M2C_UNK(**)(), MSL_ATEXIT_SIGNAL_CALLBACK_OFF) != NULL) {
            M2C_FIELD(&g_atexit_state, M2C_UNK(**)(), MSL_ATEXIT_SIGNAL_CALLBACK_OFF)();
            M2C_FIELD(&g_atexit_state, M2C_UNK(**)(), MSL_ATEXIT_SIGNAL_CALLBACK_OFF) = NULL;
        }
    }
    msl_exit(exit_status);
}

/* C-level program exit: drain the atexit callback list under the recursive exit
 * mutex, close all stdio streams and hand off to the low-level process exit.
 * The acquire/owner/reentrancy/release sequence is the same execution skeleton
 * as msl_raise and msl_printf (printf lock); only the guarded payload differs. */
M2C_UNK msl_exit(M2C_UNK exit_status) {
    s32 mutex_trylock(void *);
    void mutex_lock(void *);
    void mutex_unlock(void *);
    s32 msl_fclose();
    M2C_UNK msl_process_exit(void);
    extern M2C_UNK g_exit_mutex;
    extern M2C_UNK g_msl_thread_state;
    extern M2C_UNK g_mutex_owners;
    extern M2C_UNK g_mutex_recursion_counts;
    extern M2C_UNK g_atexit_state;
    extern M2C_UNK g_atexit_callbacks;
    s32 count;
    void (*callback)(void);
    if (mutex_trylock(&g_exit_mutex) == 0) {
        M2C_FIELD(&g_mutex_owners, s32 *, MSL_EXIT_MUTEX_STATE_SLOT) = M2C_FIELD(M2C_FIELD(&g_msl_thread_state, void **, 4), s32 *, MSL_THREAD_ID_OFF);
        M2C_FIELD(&g_mutex_recursion_counts, s32 *, MSL_EXIT_MUTEX_STATE_SLOT) = 1;
    } else if (M2C_FIELD(&g_mutex_owners, s32 *, MSL_EXIT_MUTEX_STATE_SLOT) == M2C_FIELD(M2C_FIELD(&g_msl_thread_state, void **, 4), s32 *, MSL_THREAD_ID_OFF)) {
        count = M2C_FIELD(&g_mutex_recursion_counts, volatile s32 *, MSL_EXIT_MUTEX_STATE_SLOT) + 1;
        M2C_FIELD(&g_mutex_recursion_counts, volatile s32 *, MSL_EXIT_MUTEX_STATE_SLOT) = count;
    } else {
        mutex_lock(&g_exit_mutex);
        M2C_FIELD(&g_mutex_owners, s32 *, MSL_EXIT_MUTEX_STATE_SLOT) = M2C_FIELD(M2C_FIELD(&g_msl_thread_state, void **, 4), s32 *, MSL_THREAD_ID_OFF);
        M2C_FIELD(&g_mutex_recursion_counts, s32 *, MSL_EXIT_MUTEX_STATE_SLOT) = 1;
    }
    while (M2C_FIELD(&g_atexit_state, s32 *, MSL_ATEXIT_PENDING_COUNT_OFF) > 0) {
        count = M2C_FIELD(&g_atexit_state, volatile s32 *, MSL_ATEXIT_PENDING_COUNT_OFF) - 1;
        callback = M2C_FIELD(&g_atexit_callbacks, void (**)(), count * 4);
        M2C_FIELD(&g_atexit_state, s32 *, MSL_ATEXIT_PENDING_COUNT_OFF) = count;
        callback();
    }
    count = M2C_FIELD(&g_mutex_recursion_counts, s32 *, MSL_EXIT_MUTEX_STATE_SLOT) - 1;
    M2C_FIELD(&g_mutex_recursion_counts, s32 *, MSL_EXIT_MUTEX_STATE_SLOT) = count;
    if (count == 0) {
        mutex_unlock(&g_exit_mutex);
    }
    if (M2C_FIELD(&g_atexit_state, void (**)(), MSL_ATEXIT_FINAL_CALLBACK_OFF) != NULL) {
        M2C_FIELD(&g_atexit_state, void (**)(), MSL_ATEXIT_FINAL_CALLBACK_OFF)();
        M2C_FIELD(&g_atexit_state, s32 *, MSL_ATEXIT_FINAL_CALLBACK_OFF) = 0;
    }
    msl_fclose(0);
    return msl_process_exit();
}

#pragma opt_strength_reduction off
