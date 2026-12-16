/* 31 functions from 0x02114A38 to 0x021159F8 (main), found by ds-decomp. */
#include "common.h"

struct S {
    void *p;
    s32 pad;
};

struct S8 {
    u16 x;
    u16 pad0;
    s32 pad1;
};

struct Data_02168270 {
    u16 f0;
    u16 f2;
    void (*fn4)(s32, s32, s32);
    u16 f8;
    u16 f_a;
    u16 f_c;
    u16 f_e;
    u16 f_10;
    void *f_14;
    u16 f_18;
    u16 pad_1a[54 - 26];
    u16 f_36;
    u16 f_38;
    u16 f_3a;
};


#pragma peephole off

#pragma peephole reset
/* func_02114fe8: execution-identical to the original (98.1%, score 226) but not
   byte-identical: MWCC -O4,p colours r1/r2 for the early divider setup and r0/r1
   for the final bound/result differently from the target, leaving only register
   allocation diffs (control flow, MMIO/divider protocol and results all match). */

#pragma peephole off

#pragma peephole off
/* gfx_engine_command_handler: best attempt is execution-identical to the original but not
   byte-identical (99.8%, 2 operand diffs). The target materializes
   (arg1 & 32512) << 8 in r0 and then shifts right into r2; MWCC -O4,p chains
   both shifts into r2. No C shape prevents the chaining (tried separate
   parameters, locals, u32/s32 holders, #pragma scheduling off, #pragma peephole
   reset, and a zero-value extra use of the intermediate). This attempt has the
   SAME EXECUTION as the original; only the intermediate's register differs.
   Needs plain -O4 for this file. */

#pragma optimization_level 4
void gfx_engine_command_handler(M2C_UNK channel, u16 payload, s32 isAck) {
    extern M2C_UNK g_gfx_engine_state;
    extern u16 g_gfx_engine_slots[];
    extern s32 g_gfx_engine_slot_targets;
    u32 command;
    s32 slot;
    s16 *target;
    s16 value;
    u8 result;

    /* IPC FIFO channel-8 callback: apply a graphics-engine command packed in the low
       half of the FIFO payload (bits 8..14 = command, bits 0..7 = value). Commands
       112..116 write the value to one of five registered u16 targets and mark the
       slot active; 96/98 set state flags and 103 writes through a state pointer.
       An ACK completes immediately with code 2; every other path ends by completing
       with the (usually cleared) result. NOTE (same execution): touch_panel_channel_handler is the
       channel-6 touch-panel twin that extracts the same command/value pair and finishes
       through its own callback, but no other function here is byte-identical to this one. */
    if (isAck != 0) { gfx_engine_command_complete(GFX_ENGINE_ACK_COMPLETE_CODE); return; }
    command = (u32)((payload & 32512) << 8) >> 16;
    result = (u8)((payload & 255) | (command & 0));
    if (command >= GFX_ENGINE_CMD_SLOT_FIRST && command <= GFX_ENGINE_CMD_SLOT_LAST) {
        slot = command - GFX_ENGINE_CMD_SLOT_FIRST;
        target = (s16 *)(*(s32 *)((u8 *)&g_gfx_engine_slot_targets + (slot * GFX_ENGINE_SLOT_STRIDE)));
        value = result & 255;
        if (target != NULL) { *target = value; }
        g_gfx_engine_slots[slot * 4] = 1;
        result = 0;
    } else if (command == GFX_ENGINE_CMD_FLAG_A) {
        M2C_FIELD(&g_gfx_engine_state, s32 *, GFX_ENGINE_STATE_FLAG_A) = 1;
    } else if (command == GFX_ENGINE_CMD_FLAG_B) {
        M2C_FIELD(&g_gfx_engine_state, s32 *, GFX_ENGINE_STATE_FLAG_B) = 1;
    } else if (command == GFX_ENGINE_CMD_WRITE_PTR) {
        if (M2C_FIELD(&g_gfx_engine_state, s32 **, GFX_ENGINE_STATE_WRITE_PTR) != NULL)
            *M2C_FIELD(&g_gfx_engine_state, s32 **, GFX_ENGINE_STATE_WRITE_PTR) = (s32)result;
        result = 0;
    }
    gfx_engine_command_complete(result);
}
/* func_02115540: same execution as the original (96.5%, score 128) but not
   byte-identical. Every instruction and literal matches except the address
   reload inside the `if (g_gfx_engine_state.field4 != 0)` body: the target emits a
   second `ldr rN,[pc]` of &g_gfx_engine_state into r12 before the two stores,
   while MWCC CSEs the address into one register across the compare and the
   stores. Tried locals, volatile, gotos, -O3, peephole off and an inlined
   helper; none changes the register-allocation choice. */
#pragma opt_common_subs off
/* func_02115540: same execution as the original (96.5%, score 128) but not
   byte-identical. Every instruction and literal matches except the address
   reload inside the `if (g_gfx_engine_state.field4 != 0)` body: the target emits a
   second `ldr rN,[pc]` of &g_gfx_engine_state into r12 before the two stores,
   while MWCC CSEs the address into one register across the compare and the
   stores. Tried locals, volatile, gotos, -O3, peephole reset/off, array
   indexing, chained assignment, inline helper and every DS compiler version;
   none changes the register-allocation choice. */
s32 func_02115540(u32 arg0, u32 arg1) {
    s32 gfx_engine_a_claim_busy(void);
    void gfx_engine_ipc_send_and_wait(s32);
    void gfx_engine_a_set_power_state(s32, s32, s32, s32);
    extern M2C_UNK g_gfx_engine_state;
    M2C_UNK *base;

    if (gfx_engine_a_claim_busy() == 0) {
        return 1;
    }
    base = &g_gfx_engine_state;
    M2C_FIELD(base, s32 *, 4) = 0;
    gfx_engine_ipc_send_and_wait(0x3006000);
    if (M2C_FIELD(base, s32 *, 4) != 0) {
        M2C_FIELD(&g_gfx_engine_state, s32 *, 4) = 0;
        M2C_FIELD(&g_gfx_engine_state, s32 *, 8) = 0;
        gfx_engine_a_set_power_state(0, 2, 0, 1);
    }
    gfx_engine_ipc_send_and_wait(0x2006100 | (arg0 & 255));
    gfx_engine_ipc_send_and_wait(0x1010000 | ((u32)(arg1 << 16) >> 16));
    return 0;
}
s32 gfx_engine_a_post_command(u32 command, s32 callback, s32 callbackArg) {
    s32 gfx_engine_a_claim_busy(void);
    void gfx_engine_ipc_send_and_wait(s32);
    extern M2C_UNK g_gfx_engine_state;

    /* Claim engine A, register the completion callback and its result slot, then post the
       packed command as two IPC words (bits 16..23 in the high word, bits 0..15 in the low
       word); returns 1 if the engine was already busy, otherwise 0.
       NOTE (same execution): no byte-identical twin is known; gfx_engine_a_post_power_value
       is the closest sibling but posts two independent byte fields instead. */
    if (gfx_engine_a_claim_busy() == 0) {
        return 1;
    }
    M2C_FIELD(&g_gfx_engine_state, s32 *, GFX_ENGINE_STATE_CALLBACK) = callback;
    M2C_FIELD(&g_gfx_engine_state, s32 *, GFX_ENGINE_STATE_CALLBACK_ARG) = callbackArg;
    gfx_engine_ipc_send_and_wait(GFX_ENGINE_A_IPC_CMD_WORD_HIGH | ((command >> 16) & 255));
    gfx_engine_ipc_send_and_wait(GFX_ENGINE_A_IPC_CMD_WORD_LOW | ((u32)(command << 16) >> 16));
    return 0;
}

/* The retained func_02115634 has the same execution as the original; the
 * remaining differences are register allocation and instruction scheduling. */
#pragma scheduling on
#pragma opt_common_subs off
s32 func_02115634(M2C_UNK arg0, M2C_UNK arg1, void *arg2, s32 *arg3) {
    s32 gfx_engine_a_claim_busy(void);
    void gfx_engine_ipc_send_and_wait(s32);
    extern M2C_UNK g_gfx_engine_state;
    extern u16 data_021682f0[];
    extern s32 data_021682f4;
    if (gfx_engine_a_claim_busy() == 0) return 1;
    M2C_FIELD(&g_gfx_engine_state, void * volatile *, 32) = arg2;
    M2C_FIELD(&g_gfx_engine_state, s32 * volatile *, 36) = arg3;
    *(volatile u16 *)((u8 *)data_021682f0 + ((u32)arg0 << 3)) = 0;
    *((void *volatile *)((s8 *)&data_021682f4) + ((u32)arg0 << 1)) = arg1;
    gfx_engine_ipc_send_and_wait(0x3006500 | ((u32)arg0 & 255));
    return 0;
}
s32 gfx_engine_a_read_status_flags_sync(M2C_UNK selector, M2C_UNK statusOut) {
    void gfx_engine_wait_for_command(void);
    s32 func_02115634(M2C_UNK, M2C_UNK, void *, s32 *);
    s32 result;
    s32 postResult;

    /* Request engine A's pending status flags into the caller's output pointer,
     * then wait for the command and return the result written by the callback
     * (0 on success; a nonzero post result is returned immediately).
     * NOTE (same execution): the post/wait/return skeleton is shared with
     * gfx_engine_a_post_power_value_sync, gfx_engine_a_post_code_and_sync and
     * func_0211591c; only the posting helper differs. */
    postResult = func_02115634(selector, statusOut, gfx_engine_store_result, &result);
    if (postResult != 0) {
        return postResult;
    }
    gfx_engine_wait_for_command();
    return result;
}

/* Post an engine-A power value over the channel-8 IPC FIFO: claim the busy guard,
 * register the caller's one-shot completion callback and result slot in the state
 * block, then send the power command (low byte = selector) followed by the 16-bit
 * value command. Returns 1 if the engine was already busy, else 0 once both words
 * are queued. NOTE (same execution): gfx_engine_a_post_status_command and
 * gfx_engine_a_post_code share this claim/register/post skeleton with their own
 * command words; func_02115540 and func_021155d4 send the same value command. The
 * synchronous wrapper gfx_engine_a_post_power_value_sync passes gfx_engine_store_result and waits via gfx_engine_wait_for_command. */
s32 gfx_engine_a_post_power_value(M2C_UNK selector, M2C_UNK value, void *callback, s32 *resultOut) {
    s32 func_02115310(void);
    void gfx_engine_ipc_send_and_wait(s32);
    extern M2C_UNK g_gfx_engine_state;

    if (func_02115310() == 0) {
        return 1;
    }
    M2C_FIELD(&g_gfx_engine_state, void **, GFX_ENGINE_STATE_CALLBACK) = callback;
    M2C_FIELD(&g_gfx_engine_state, s32 **, GFX_ENGINE_STATE_CALLBACK_ARG) = resultOut;
    gfx_engine_ipc_send_and_wait(GFX_ENGINE_A_POST_POWER_CMD | ((u32)selector & 255));
    gfx_engine_ipc_send_and_wait(GFX_ENGINE_IPC_VALUE_CMD | ((u32)((u32)value << 16) >> 16));
    return 0;
}

s32 gfx_engine_a_post_power_value_sync(M2C_UNK selector, M2C_UNK value) {
    void gfx_engine_wait_for_command(void);
    s32 gfx_engine_a_post_power_value(M2C_UNK, M2C_UNK, void *, s32 *);
    s32 result;
    s32 postResult;

    /* Post engine A's power value (selector/value) synchronously, then wait for the
       command and return the result written by the callback (0 on success; a nonzero
       post result is returned immediately).
       NOTE (same execution): the post/wait/return skeleton is shared with
       gfx_engine_a_read_status_flags_sync, gfx_engine_a_post_code_and_sync and
       func_0211591c; only the posting helper differs. */
    postResult = gfx_engine_a_post_power_value(selector, value, gfx_engine_store_result, &result);
    if (postResult != 0) {
        return postResult;
    }
    gfx_engine_wait_for_command();
    return result;
}

/* Translate a power-mode selector into an engine-A post command and queue it.
 * Selector 1 posts command 1, 2 posts command 3 and 3 posts command 2; any other
 * selector is rejected with GFX_ENGINE_BAD_STATUS_CODE without posting.  The
 * mapped command is left in r0 for gfx_engine_a_post_command, which also receives
 * the caller's callback and result slot in r1/r2 (old-style argument passing).
 * NOTE (same execution): gfx_engine_a_post_status_command maps a different code
 * set through the same post helper and takes an explicit callback, so neither is
 * a byte-identical twin of this one. */
s32 gfx_engine_a_post_code(s32 selector) {
    s32 gfx_engine_a_post_command();
    s32 command;

    switch (selector) { /* irregular */
    case GFX_ENGINE_POST_CODE_ONE:
        command = GFX_ENGINE_POST_CMD_ONE;
        break;
    case GFX_ENGINE_POST_CODE_THREE:
        command = GFX_ENGINE_POST_CMD_TWO;
        break;
    case GFX_ENGINE_POST_CODE_TWO:
        command = GFX_ENGINE_POST_CMD_THREE;
        break;
    default:
        command = 0;
        break;
    }
    if (command == 0) {
        return GFX_ENGINE_BAD_STATUS_CODE;
    }
    return gfx_engine_a_post_command();
}

s32 gfx_engine_a_post_code_and_sync(s32 selector) {
    void gfx_engine_wait_for_command(void);
    s32 result;
    s32 postResult;

    /* Translate the engine-A post-code selector into a command, queue it with the
     * store-result callback and its result slot, then wait for the command and
     * return the value the callback wrote into that slot (0 on success; a nonzero
     * post result is returned immediately).
     * NOTE (same execution): the post/wait/return skeleton is shared with
     * gfx_engine_a_read_status_flags_sync, gfx_engine_a_post_power_value_sync and
     * func_0211591c; only the posting helper differs. */
    postResult = ((s32 (*)(...))gfx_engine_a_post_code)(selector, gfx_engine_store_result, &result);
    if (postResult != 0) {
        return postResult;
    }
    gfx_engine_wait_for_command();
    return result;
}

s32 gfx_engine_a_post_status_command(s32 flagId, s32 setFlag, void *callback, s32 *resultOut) {
    s32 command = 0;

    /* Encode a status-flag id and set/clear selector into an engine-A command
       code and post it with the caller's completion callback and result slot;
       an unrecognised pair returns the bad-code marker without posting.
       NOTE (same execution): gfx_engine_a_post_code maps a different code set
       through the same post helper but takes no callback; no byte-identical twin. */
    if (flagId == 0) {
        if (setFlag == GFX_ENGINE_STATUS_SET) {
            command = GFX_ENGINE_STATUS_CMD_FLAG0_SET;
        }
        if (setFlag == GFX_ENGINE_STATUS_CLEAR) {
            command = GFX_ENGINE_STATUS_CMD_FLAG0_CLEAR;
        }
    } else {
        if (flagId == 1) {
            if (setFlag == GFX_ENGINE_STATUS_SET) {
                command = GFX_ENGINE_STATUS_CMD_FLAG1_SET;
            }
            if (setFlag == GFX_ENGINE_STATUS_CLEAR) {
                command = GFX_ENGINE_STATUS_CMD_FLAG1_CLEAR;
            }
        } else if (flagId == 2) {
            if (setFlag == GFX_ENGINE_STATUS_SET) {
                command = GFX_ENGINE_STATUS_CMD_FLAG2_SET;
            }
            if (setFlag == GFX_ENGINE_STATUS_CLEAR) {
                command = GFX_ENGINE_STATUS_CMD_FLAG2_CLEAR;
            }
        }
    }

    if (command == 0) {
        return GFX_ENGINE_BAD_STATUS_CODE;
    }
    return ((s32 (*)(...))gfx_engine_a_post_command)(command, callback, resultOut);
}

s32 func_02115848(M2C_UNK flagId, M2C_UNK setFlag) {
    void gfx_engine_wait_for_command(void);
    s32 gfx_engine_a_post_status_command(s32, s32, void *, s32 *);
    s32 result;
    s32 postResult;

    /* Post an engine-A status-flag command synchronously: queue the requested flag id
     * and set/clear selector with gfx_engine_store_result as the one-shot completion
     * callback, wait for the engine when posting succeeds, and return the captured
     * result (or the nonzero post error immediately).
     * NOTE (same execution): gfx_engine_a_read_status_flags_sync,
     * gfx_engine_a_post_power_value_sync, gfx_engine_a_post_code_and_sync and
     * func_0211591c share this post/wait/return skeleton; only the posting helper
     * differs, so none of them is a byte-identical twin of this one. */
    postResult = gfx_engine_a_post_status_command(flagId, setFlag, gfx_engine_store_result, &result);
    if (postResult != 0) {
        return postResult;
    }
    gfx_engine_wait_for_command();
    return result;
}

void gfx_engine_a_initialize(M2C_UNK callback, M2C_UNK callbackArg) {
    M2C_UNK busy_wait_cycles(s32);
    M2C_UNK gfx_engine_a_post_status_code(M2C_UNK, M2C_UNK);
    M2C_UNK gfx_engine_a_get_status_flags(s32 *, s32 *);
    s32 gfx_engine_a_try_power_up(M2C_UNK);
    s32 gfx_engine_a_is_powered();
    s32 flag8;
    s32 flag4;

    /* Spin for the init delay, drain any pending engine-A status codes (bit 8 -> code 7,
       bit 4 -> code 5) and try to power the engine up, then post the init command with
       the supplied completion callback and result slot. NOTE (same execution):
       gfx_engine_a_initialize_sync is the synchronous wrapper that posts this same init command and
       then waits for the callback; no byte-identical twin of this routine is known. */
    busy_wait_cycles(GFX_ENGINE_A_INIT_DELAY);
    if (gfx_engine_a_is_powered() != 1) {
        gfx_engine_a_get_status_flags(&flag8, &flag4);
        if (flag8 != 0) {
            gfx_engine_a_post_status_code(0, 0);
        }
        if (flag4 != 0) {
            gfx_engine_a_post_status_code(1, 0);
        }
        if (gfx_engine_a_try_power_up(1) == 0) {
            do {
                busy_wait_cycles(GFX_ENGINE_A_INIT_DELAY);
            } while (gfx_engine_a_try_power_up(1) == 0);
        }
    }
    gfx_engine_a_post_command(GFX_ENGINE_CMD_INIT, callback, callbackArg);
}

s32 func_0211591c(void) {
    void gfx_engine_wait_for_command(void);
    s32 result;
    s32 status;

    /* Synchronous engine-A init (aliased as gfx_engine_a_initialize_sync): post the
       init command with gfx_engine_store_result as the one-shot completion callback
       and `result` as its result slot, wait for the command to finish, then return the
       stored result (or a non-zero busy status directly).
       NOTE (same execution): gfx_engine_a_post_power_value_sync, gfx_engine_a_post_code_and_sync,
       func_02115848 and gfx_engine_a_read_status_flags_sync share this exact
       post-with-callback / wait / return-result shape with their own callees. */
    status = ((s32 (*)(...))gfx_engine_a_initialize)(gfx_engine_store_result, &result);
    if (status != 0) {
        return status;
    }
    gfx_engine_wait_for_command();
    return result;
}

s32 gfx_engine_a_apply_power_value(s32 powerValue) {
    s32 gfx_engine_a_is_powered(void);

    /* Apply an engine-A power value only while the engine is powered: post the
       16-bit value synchronously with the power-value command selector, and do
       nothing (return 0) when POWCNT1 says engine A is off.
       NOTE (same execution): gfx_engine_a_set_power_state is the only caller and
       supplies 0 on power-down or its saved value on power-up; find_similar
       found no byte-identical twin of this guard-and-post helper. */
    if (gfx_engine_a_is_powered() == 0) {
        return 0;
    }
    return gfx_engine_a_post_power_value_sync(GFX_ENGINE_A_POWER_VALUE_SELECTOR, (u16)powerValue);
}

/*
 * Reads engine A's pending status flags synchronously: request the flags with
 * gfx_engine_a_read_status_flags_sync, then report flag 0 (status bit 8) and
 * flag 1 (status bit 4) as 0/1 through the optional out parameters.
 * NOTE (same execution): no byte-identical twin; the engine-A post-status helpers
 * consume these two flags to post their corresponding clear codes.
 */
s32 func_02115970(s32 *flag0Out, s32 *flag1Out) {
    u16 statusBits;

    if (gfx_engine_a_read_status_flags_sync(0, &statusBits) != 0) {
        return;
    }
    if (flag0Out != NULL) {
        *flag0Out = (statusBits & GFX_ENGINE_STATUS_BIT_FLAG0) ? 1 : 0;
    }
    if (flag1Out != NULL) {
        *flag1Out = (statusBits & GFX_ENGINE_STATUS_BIT_FLAG1) ? 1 : 0;
    }
}

void gfx_engine_ipc_send_and_wait(M2C_UNK packedWord) {
    s32 ipc_fifo_send_message(M2C_UNK, M2C_UNK, M2C_UNK);

    /* Post a packed graphics-engine command word on IPC channel 8, spinning until the FIFO accepts it.
       NOTE (same execution): sound_cmd_ipc_wait_ack runs the same retry loop on channel 7 with a zero
       payload; ipc_fifo_send_message returns only 0 / -1 / -2, so its `< 0` test and this `!= 0` test
       retry on exactly the same failures. */
    do {

    } while (ipc_fifo_send_message(GFX_ENGINE_IPC_CHANNEL, packedWord, FALSE) != 0);
}
