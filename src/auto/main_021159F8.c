/* 33 functions from 0x021159F8 to 0x021169F4 (main), found by ds-decomp. */
#include "common.h"

extern M2C_UNK g_file_io_state;
extern M2C_UNK data_02168380;
extern M2C_UNK data_02168a00;
void fs_file_io_worker(void);
void fs_ack_ipc_handler(void);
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
#pragma scheduling off
void gfx_engine_power_cycle(u32 arg0, u16 arg1, u16 arg2) {
    s32 sp14;
    s32 sp10;
    volatile s32 sp0c;
    volatile s32 sp08;
    volatile s32 sp04;
    volatile s32 sp00;
    s32 flag;
    u32 saved_dispcnt;
    u32 saved_db_dispcnt;
    u32 temp_r7;
    u16 combined;
    u16 saved_ime;

    flag = 0;
    gfx_engine_invoke_callback_list(M2C_FIELD(&g_gfx_engine_state, void **, 12));
    saved_ime = *(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = 0;
    sp08 = func_0210faa8();
    sp04 = irq_disable_lines(0x3FFFFF);
    irq_set_enable_mask((timer0_is_initialized() != 0 ? 8 : 0) | 0x40000);
    func_0210fabc(sp08);
    (void)*(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = 1;
    if (arg0 & 8) {
        if (*(volatile u16 *)0x027FFC40 == 2) arg0 &= ~8;
    }
    if (arg0 & 16) {
        if (card_firmware_validate() == 0) arg0 &= ~16;
    }
    saved_dispcnt = *(volatile u32 *)0x04000000;
    saved_db_dispcnt = *(volatile u32 *)0x04001000;
    sp00 = func_02115d50();
    func_02115970(&sp14, &sp10);
    func_02115848(2, 0);
    sp0c = *(volatile s32 *)0x027FFC3C;
    while (*(volatile s32 *)0x027FFC3C == sp0c) {}
    sp0c = *(volatile s32 *)0x027FFC3C;
    *(volatile u32 *)0x04000000 &= ~0x30000;
    *(volatile u32 *)0x04001000 &= ~0x10000;
    while (*(volatile s32 *)0x027FFC3C == sp0c) {}
    sp0c = *(volatile s32 *)0x027FFC3C;
    while (*(volatile s32 *)0x027FFC3C == sp0c) {}
    temp_r7 = (u16)(arg0 | (sp14 << 5) | (sp10 << 6));
    combined = (u16)(arg1 | arg2);
    do {} while (func_02115540(temp_r7, combined) != 0);
    cpu_wait_for_interrupt();
    if ((arg0 & 8) && (*(volatile u32 *)0x04000214 & 0x100000)) flag = 1;
    if (flag == 0) {
        if (sp00 == 1) gfx_engine_a_set_power_state(1, 1, 1, 1);
        else gfx_engine_a_post_code_and_sync(1);
        *(volatile u32 *)0x04000000 = saved_dispcnt;
        *(volatile u32 *)0x04001000 = saved_db_dispcnt;
    }
    busy_wait_cycles(0x708100);
    func_0210faa8();
    irq_set_enable_mask(sp04);
    func_0210fabc(sp08);
    (void)*(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = saved_ime;
    if (flag != 0) func_0211591c();
    gfx_engine_invoke_callback_list(M2C_FIELD(&g_gfx_engine_state, void **, 24));
}
#pragma scheduling on
/* Powers engine A down (mode 0, stamping the current tick and clearing
 * POWCNT1's engine-A bit) or back up (mode 1, restoring the saved power value
 * unless re-enabled within the cooldown window), optionally posting a command
 * first.  Returns 0 only when a power-up is refused, otherwise 1.
 * NOTE (same execution): no sibling was found (find_similar). */
s32 gfx_engine_a_set_power_state(s32 mode, s32 command, s32 forcePowerUp, s32 syncCommand) {
    s32 gfx_engine_a_post_code(s32);
    s32 gfx_engine_a_post_code_and_sync(s32);
    s32 gfx_engine_a_apply_power_value(s32);

    if (mode == 0)
        goto power_down;
    if (mode != 1)
        goto done;
    if (forcePowerUp == 0) {
        if ((u32)(*(s32 *)GFX_ENGINE_A_TICK_COUNTER - M2C_FIELD(&g_gfx_engine_state, s32 *, GFX_ENGINE_STATE_LAST_OFF_TICK)) <= GFX_ENGINE_A_REENABLE_DELAY) {
            return 0;
        }
    }
    if (command != 0) {
        if (syncCommand != 0) {
            gfx_engine_a_post_code_and_sync(command);
        } else {
            ((s32 (*)(s32, s32, s32))gfx_engine_a_post_code)(command, 0, 0);
        }
    }
    *(u16 *)GFX_POWCNT1_REG |= GFX_POWCNT1_ENGINE_A;
    gfx_engine_a_apply_power_value(M2C_FIELD(&g_gfx_engine_state, s32 *, GFX_ENGINE_STATE_SAVED_POWER));
    goto done;

power_down:
    gfx_engine_a_apply_power_value(0);
    *(u16 *)GFX_POWCNT1_REG &= ~GFX_POWCNT1_ENGINE_A;
    M2C_FIELD(&g_gfx_engine_state, s32 *, GFX_ENGINE_STATE_LAST_OFF_TICK) = *(s32 *)GFX_ENGINE_A_TICK_COUNTER;
    if (command != 0) {
        if (syncCommand != 0) {
            gfx_engine_a_post_code_and_sync(command);
        } else {
            ((s32 (*)(s32, s32, s32))gfx_engine_a_post_code)(command, 0, 0);
        }
    }
done:
    return 1;
}

/* Request an engine-A power transition: normalise `powerOn` to the 0/1 mode
 * gfx_engine_a_set_power_state expects (1 = power up, any other value = power down)
 * and call it with no command, no forced power-up and synchronous posting.  The tail
 * call passes gfx_engine_a_set_power_state's result back to the caller (0 if a
 * power-up is refused inside the re-enable cooldown, otherwise 1).
 * NOTE (same execution): this is gfx_engine_a_try_power_up, the boolean front-end of
 * gfx_engine_a_set_power_state; the other one-line wrappers in this build share the
 * same tail-call shape but pass different fixed arguments. */
void func_02115d30(s32 powerOn) {
    M2C_UNK gfx_engine_a_set_power_state(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 mode;

    mode = powerOn;
    if (mode != 1) {
        mode = 0;
    }
    gfx_engine_a_set_power_state(mode, 0, 0, 1);
}

s32 func_02115d50(void) {
    /* gfx_engine_a_is_powered: reports whether engine A is currently powered by
     * reading POWCNT1's engine-A bit and normalising it to 0/1; the power-state
     * helpers use it to decide whether a power-value command can be posted.
     * NOTE (same execution): no byte-identical twin was found (find_similar);
     * fs_check_init, touch_panel_wait_pending_clear and entity_info_has_target
     * share the same test-and-normalise shape but test different bits. */
    if (*(u16 *)GFX_POWCNT1_REG & GFX_POWCNT1_ENGINE_A) {
        return 1;
    }
    return 0;
}

/* Push the intrusive sound-link `node` onto the head of the singly-linked list
 * whose head pointer lives in *list: store the old head in node's next slot
 * (SOUND_LINK_NODE_NEXT) and then make node the new head.  A NULL head is ignored.
 * NOTE (same execution): this is the push-front sibling of sound_link_list_push_back
 * and sound_link_list_remove, which share the same node layout (next link at +8). */
void sound_link_list_push_front(void **list, void *node) {
    if (list != NULL) {
        M2C_FIELD(node, void **, SOUND_LINK_NODE_NEXT) = (void *)*list;
        *list = node;
    }
}

/* Appends the intrusive sound-link node `node` to the tail of the singly-linked
 * list whose head pointer lives in `*list` (each node's next link is at +8).
 * Walks to the last node, then links it to `node` and terminates `node` with a
 * NULL next pointer; an empty list simply becomes `node`.
 * NOTE (same execution): no byte-identical twin was found (find_similar);
 * sound_link_list_push_front is the push-front sibling on the same node layout but with a
 * different body. */
void sound_link_list_push_back(M2C_UNK *list, M2C_UNK node) {
    void *tail;
    void *nextNode;

    if (list == NULL)
        return;
    tail = *(void **)list;
    if (tail == NULL) {
        M2C_FIELD(node, void **, SOUND_LINK_NODE_NEXT) = NULL;
        *(void **)list = (void *)node;
        return;
    }
    nextNode = M2C_FIELD(tail, void **, SOUND_LINK_NODE_NEXT);
    if (nextNode != NULL) {
        do {
            tail = nextNode;
            nextNode = M2C_FIELD(nextNode, void **, SOUND_LINK_NODE_NEXT);
        } while (nextNode != NULL);
    }
    M2C_FIELD(node, void **, SOUND_LINK_NODE_NEXT) = nextNode;
    M2C_FIELD(tail, void **, SOUND_LINK_NODE_NEXT) = (void *)node;
}

/* Unlink `node` from the intrusive sound-link list whose head pointer is *list
 * (each node's next link is at +8): walk the chain keeping the previous node,
 * then splice out the match, advancing the head if it was the first node.
 * Returns the (possibly unchanged) head pointer.
 * NOTE (same execution): no byte-identical twin was found; the front/back push
 * siblings sound_link_list_push_front and sound_link_list_push_back use the same node layout. */
M2C_UNK sound_link_list_remove(M2C_UNK *list, M2C_UNK node) {
    void *cur;
    void *prev;

    if (list != NULL) {
        cur = *(void **)list;
        prev = cur;
        if (cur != NULL) {
            do {
                if (cur == (void *)node) {
                    if (cur == prev) {
                        *(void **)list = *(void *volatile *)((u8 *)cur + SOUND_LINK_NODE_NEXT);
                    } else {
                        list = (M2C_UNK *)*(void *volatile *)((u8 *)cur + SOUND_LINK_NODE_NEXT);
                        *(void *volatile *)((u8 *)prev + SOUND_LINK_NODE_NEXT) = (void *)list;
                    }
                    return (M2C_UNK)list;
                }
                prev = cur;
                cur = *(void *volatile *)((u8 *)cur + SOUND_LINK_NODE_NEXT);
            } while (cur != NULL);
        }
    }
    return (M2C_UNK)list;
}

void gfx_engine_invoke_callback_list(void *arg0) {
    GfxEngineCallbackNode *node;

    /* Walks the singly-linked list of (callback, arg) records starting at arg0
     * and invokes each callback with its stored argument until the +8 next link
     * is NULL.  The engine-A power cycle runs this on its pre-power (+12) and
     * post-power (+24) lists.
     * NOTE (same execution): no byte-identical twin; generic_effects_scene_on_all
     * and generic_effects_scene_off_all use the same head-test/next-link loop. */
    node = arg0;
    if (node == NULL) {
        return;
    }
    do {
        node->callback(node->arg);
        node = node->next;
    } while (node != NULL);
}

void sound_link_append_front(M2C_UNK node) {
    void sound_link_list_push_back(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_sound_link_front_head;

    /* Register a play/front callback node by appending it to the tail of the front
     * sound-link list; the back/stop list is served by sound_link_push_back.
     * NOTE (same execution): sound_link_push_back is the byte-identical one-call
     * twin - the same sound_link_list_push_back wrapper with the other list head. */
    sound_link_list_push_back(&g_sound_link_front_head, node);
}

M2C_UNK sound_link_push_front(M2C_UNK node) {
    /* Push an intrusive [callback, arg, next] node onto the head of the front
     * sound-link list: hand the list head and the node to the helper, which
     * stores the old head in the node's SOUND_LINK_NODE_NEXT slot (+8) and then
     * makes the node the new head.
     * NOTE (same execution): sound_link_push_back and sound_link_append_front are
     * the same one-call tail wrapper, differing only in the head and helper. */
    void sound_link_list_push_front(void **, void *);
    extern M2C_UNK g_sound_link_front_head;
    sound_link_list_push_front((void **)&g_sound_link_front_head, (void *)node);
}

void sound_link_push_back(M2C_UNK node) {
    /* Register `node` at the tail of the intrusive sound-link "back" list whose
     * head pointer is g_sound_link_back_head (HUD sound init registers its env
     * work buffer here). Each node keeps its next link at +8.
     * NOTE (same execution): this tail-call wrapper has the same shape as
     * sound_link_push_front, func_02115e3c, sound_link_remove_front and sound_link_remove_back in
     * this file, and movie_xfer_deferred_functor_release; they differ only in
     * the head global and the list helper they call. */
    extern M2C_UNK g_sound_link_back_head;
    sound_link_list_push_back(&g_sound_link_back_head, node);
}

/* Unlink a sound-link node from the front list: remove `node` from the intrusive
 * chain whose head pointer is g_sound_link_front_head (each node's next link is
 * at +8). NOTE (same execution): func_02115e9c is byte-identical, removing from
 * g_sound_link_back_head instead; sound_link_push_front/sound_link_push_back are
 * the matching guarded push wrappers over the same node layout. */
void sound_link_remove_front(M2C_UNK node) {
    M2C_UNK sound_link_list_remove(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_sound_link_front_head;
    sound_link_list_remove(&g_sound_link_front_head, node);
}

/* Unlink `node` from the intrusive sound-link "back" list headed by
 * g_sound_link_back_head (each node's next link is at +8).
 * NOTE (same execution): sound_link_remove_front is the byte-identical twin -
 * the same sound_link_list_remove tail call with the other list head. */
void sound_link_remove_back(M2C_UNK node) {
    M2C_UNK sound_link_list_remove(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_sound_link_back_head;
    sound_link_list_remove(&g_sound_link_back_head, node);
}

/* One-time boot setup for the interactive RTC date/time entry: guards on the
 * g_dateTimeInput init flag, clears the callback/output fields, initialises the
 * IPC FIFO, waits for channel 5 to become ready and installs HandleDateTimeInput
 * as its handler. Near-twin gfx_engine_ipc_init runs the same skeleton for the
 * gfx-engine state on channel 8; no byte-identical twin was found. */
void date_time_input_init(void) {
    void ipc_fifo_init_thunk(void);
    s32 ipc_fifo_channel_ready(s32, s32);
    void ipc_fifo_set_channel_handler(s32, void *);
    extern M2C_UNK g_dateTimeInput;
    extern M2C_UNK HandleDateTimeInput;

    if (M2C_FIELD(&g_dateTimeInput, u16 *, DATE_TIME_INPUT_INITIALIZED) != 0) {
        return;
    }
    M2C_FIELD(&g_dateTimeInput, u16 *, DATE_TIME_INPUT_INITIALIZED) = 1;
    M2C_FIELD(&g_dateTimeInput, s32 *, DATE_TIME_INPUT_ACTIVE) = 0;
    M2C_FIELD(&g_dateTimeInput, s32 *, DATE_TIME_INPUT_DONE_CB) = 0;
    M2C_FIELD(&g_dateTimeInput, s32 *, DATE_TIME_INPUT_CANCEL_CB) = 0;
    M2C_FIELD(&g_dateTimeInput, s32 *, DATE_TIME_INPUT_OUT) = 0;
    M2C_FIELD(&g_dateTimeInput, s32 *, DATE_TIME_INPUT_TIME_OUT) = 0;
    ipc_fifo_init_thunk();
    while (ipc_fifo_channel_ready(DATE_TIME_INPUT_IPC_CHANNEL, 1) == 0) {
    }
    ipc_fifo_set_channel_handler(DATE_TIME_INPUT_IPC_CHANNEL, &HandleDateTimeInput);
}

/* Starts an interactive RTC date entry: claims the g_dateTimeInput state under
 * an IRQ lock, records the output buffer and completion callback, switches the
 * mode to date, and posts the 17 request on channel 5. Returns 1 if an entry
 * is already active, 0 if the request could not be posted, otherwise 3.
 * NOTE (same execution): near-twin date_time_input_start_time runs this exact
 * body but sets DATE_TIME_MODE_TIME and posts command 18; no other twin. */
s32 date_time_input_start_date(s32 out, void *doneCallback, s32 callbackArg) {
    s32 fs_irq_disable(void);
    void fs_irq_restore(s32);
    void date_time_input_request_date(void);
    extern M2C_UNK g_dateTimeInput;
    s32 irqState;

    irqState = fs_irq_disable();
    if (M2C_FIELD(&g_dateTimeInput, s32 *, DATE_TIME_INPUT_ACTIVE) != 0) {
        fs_irq_restore(irqState);
        return 1;
    }
    M2C_FIELD(&g_dateTimeInput, s32 *, DATE_TIME_INPUT_ACTIVE) = 1;
    fs_irq_restore(irqState);
    M2C_FIELD(&g_dateTimeInput, s32 *, DATE_TIME_INPUT_MODE) = DATE_TIME_MODE_DATE;
    M2C_FIELD(&g_dateTimeInput, s32 *, DATE_TIME_INPUT_CONFIRM) = 0;
    M2C_FIELD(&g_dateTimeInput, void **, DATE_TIME_INPUT_OUT) = (void *)out;
    M2C_FIELD(&g_dateTimeInput, void **, DATE_TIME_INPUT_DONE_CB) = doneCallback;
    M2C_FIELD(&g_dateTimeInput, void **, DATE_TIME_INPUT_CALLBACK_ARG) = (void *)callbackArg;
    if (((s32 (*)(void))date_time_input_request_date)() != 0)
        return 0;
    return 3;
}

/* Starts an interactive RTC date entry with `out` as the decoded-date buffer and
 * returns the start request's result: 1 if an entry is already active, 0 if the
 * IPC request failed, else 3. The completion callback stores the eventual result
 * in g_dateTimeInput's RESULT slot; a failed post first spins on the busy flag.
 * NOTE (same execution): date_time_input_read_time is the byte-identical twin,
 * with DATE_TIME_MODE_TIME / command 18 in place of the date variants. */
s32 date_time_input_read_date(s32 out) {
    s32 date_time_input_start_date(s32, void *, s32);
    s32 date_time_input_wait_not_busy(void);
    extern M2C_UNK g_dateTimeInput;
    extern M2C_UNK date_time_input_result_set;
    s32 result;

    result = date_time_input_start_date(out, &date_time_input_result_set, 0);
    M2C_FIELD(&g_dateTimeInput, s32 *, DATE_TIME_INPUT_RESULT) = result;
    if (result == 0) {
        date_time_input_wait_not_busy();
    }
    return M2C_FIELD(&g_dateTimeInput, s32 *, DATE_TIME_INPUT_RESULT);
}

/* Starts an interactive RTC time entry: claims the g_dateTimeInput state under
 * an IRQ lock, records the output buffer and completion callback, switches the
 * mode to time, and posts the 18 request on channel 5. Returns 1 if an entry
 * is already active, 0 if the request could not be posted, otherwise 3.
 * NOTE (same execution): near-twin date_time_input_start_date runs this exact
 * body but sets DATE_TIME_MODE_DATE and posts command 17; no other twin. */
s32 date_time_input_start_time(s32 out, void *doneCallback, s32 callbackArg) {
    s32 fs_irq_disable(void);
    void fs_irq_restore(s32);
    void date_time_input_request_time(void);
    extern M2C_UNK g_dateTimeInput;
    s32 irqState;

    irqState = fs_irq_disable();
    if (M2C_FIELD(&g_dateTimeInput, s32 *, DATE_TIME_INPUT_ACTIVE) != 0) {
        fs_irq_restore(irqState);
        return 1;
    }
    M2C_FIELD(&g_dateTimeInput, s32 *, DATE_TIME_INPUT_ACTIVE) = 1;
    fs_irq_restore(irqState);
    M2C_FIELD(&g_dateTimeInput, s32 *, DATE_TIME_INPUT_MODE) = DATE_TIME_MODE_TIME;
    M2C_FIELD(&g_dateTimeInput, s32 *, DATE_TIME_INPUT_CONFIRM) = 0;
    M2C_FIELD(&g_dateTimeInput, void **, DATE_TIME_INPUT_OUT) = (void *)out;
    M2C_FIELD(&g_dateTimeInput, void **, DATE_TIME_INPUT_DONE_CB) = doneCallback;
    M2C_FIELD(&g_dateTimeInput, void **, DATE_TIME_INPUT_CALLBACK_ARG) = (void *)callbackArg;
    if (((s32 (*)(void))date_time_input_request_time)() != 0)
        return 0;
    return 3;
}

/* Starts an interactive RTC time entry with `out` as the three-word time buffer
 * and waits for its result. If the request could not be posted, spin on the busy
 * flag first. Returns the stored request result. NOTE (same execution):
 * date_time_input_read_date runs the same start-and-wait skeleton for a date
 * entry instead. */
s32 date_time_input_read_time(s32 out) {
    s32 date_time_input_start_time(s32, void *, s32);
    s32 date_time_input_wait_not_busy(void);
    extern M2C_UNK g_dateTimeInput;
    extern M2C_UNK date_time_input_result_set;
    s32 result;

    result = date_time_input_start_time(out, &date_time_input_result_set, 0);
    M2C_FIELD(&g_dateTimeInput, s32 *, DATE_TIME_INPUT_RESULT) = result;
    if (result == 0) {
        date_time_input_wait_not_busy();
    }
    return M2C_FIELD(&g_dateTimeInput, s32 *, DATE_TIME_INPUT_RESULT);
}

/* Handles one input event for the date/time entry screen (registered as the
 * channel-5 callback by date_time_input_init). A cancel request aborts the entry and
 * reports result 6 through the completion callback; a 48 high byte invokes
 * the separate cancel callback. With no key, the current RTC date/time is read
 * from 0x027FFDE8/0x027FFDEC, decoded from BCD, checked and (for the date modes)
 * turned into a weekday; the outcome is returned to the completion callback.
 * With a key, the key byte is mapped to a result code. Cases 9 and 10 share the
 * same execution: they toggle a status bit and report result 3 when the
 * confirmation step fails.
 */
void HandleDateTimeInput(void *context, u32 inputCode, s32 cancel, s32 unused) {
    extern M2C_UNK g_dateTimeInput;
    s32 DecodeBcd(u32);
    s32 CalcDayOfWeek(void *);
    s32 date_time_input_request_commit(void);
    void (*doneCallback)(s32, s32);
    s32 result;
    s32 *out;
    u8 key;

    if (cancel) {
        if (M2C_FIELD(&g_dateTimeInput, s32 *, 36))
            M2C_FIELD(&g_dateTimeInput, s32 *, 36) = 0;
        if (M2C_FIELD(&g_dateTimeInput, s32 *, 12))
            M2C_FIELD(&g_dateTimeInput, s32 *, 12) = 0;
        doneCallback = (void (*)(s32, s32))M2C_FIELD(&g_dateTimeInput, void **, 16);
        if (doneCallback) {
            M2C_FIELD(&g_dateTimeInput, void **, 16) = 0;
            doneCallback(6, M2C_FIELD(&g_dateTimeInput, s32 *, 28));
        }
        return;
    }
    key = inputCode;
    if ((u8)((inputCode & 32512) >> 8) == 48) {
        doneCallback = (void (*)(s32, s32))M2C_FIELD(&g_dateTimeInput, void **, 40);
        if (doneCallback)
            ((void (*)(void))doneCallback)();
        return;
    }
    if (key == 0) {
        result = 0;
        switch (M2C_FIELD(&g_dateTimeInput, u32 *, 32)) {
        case 0:
            out = M2C_FIELD(&g_dateTimeInput, s32 **, 20);
            out[0] = DecodeBcd((RTC_DATE_REG << 24) >> 24);
            out[1] = DecodeBcd((RTC_DATE_REG << 19) >> 27);
            out[2] = DecodeBcd((RTC_DATE_REG << 10) >> 26);
            out[3] = CalcDayOfWeek(out);
            break;
        case 1:
            out = M2C_FIELD(&g_dateTimeInput, s32 **, 20);
            out[0] = DecodeBcd((RTC_TIME_REG << 26) >> 26);
            out[1] = DecodeBcd((RTC_TIME_REG << 17) >> 25);
            out[2] = DecodeBcd((RTC_TIME_REG << 9) >> 25);
            break;
        case 2:
            out = M2C_FIELD(&g_dateTimeInput, s32 **, 20);
            out[0] = DecodeBcd(RTC_DATE_REG & 255);
            out[1] = DecodeBcd((RTC_DATE_REG << 19) >> 27);
            out[2] = DecodeBcd((RTC_DATE_REG << 10) >> 26);
            out[3] = CalcDayOfWeek(out);
            out = M2C_FIELD(&g_dateTimeInput, s32 **, 24);
            out[0] = DecodeBcd((RTC_TIME_REG << 26) >> 26);
            out[1] = DecodeBcd((RTC_TIME_REG << 17) >> 25);
            out[2] = DecodeBcd((RTC_TIME_REG << 9) >> 25);
            break;
        case 6:
            out = M2C_FIELD(&g_dateTimeInput, s32 **, 20);
            switch (RTC_STATUS_BITS->dayNibble) {
            case 4:
                *out = 1;
                break;
            default:
                *out = 0;
                break;
            }
            break;
        case 7:
            out = M2C_FIELD(&g_dateTimeInput, s32 **, 20);
            if (((u32)RTC_STATUS_REG << 25) >> 31)
                *out = 1;
            else
                *out = 0;
            break;
        case 8:
            out = M2C_FIELD(&g_dateTimeInput, s32 **, 20);
            out[0] = (RTC_TIME_REG << 29) >> 29;
            out[1] = DecodeBcd((RTC_TIME_REG << 18) >> 26);
            out[2] = DecodeBcd((RTC_TIME_REG << 9) >> 25);
            out[3] = 0;
            if ((RTC_TIME_REG << 24) >> 31)
                out[3] += 1;
            if ((RTC_TIME_REG << 16) >> 31)
                out[3] += 2;
            if ((RTC_TIME_REG << 8) >> 31)
                out[3] += 4;
            break;
        case 9:
            if (!M2C_FIELD(&g_dateTimeInput, s32 *, 36)) {
                out = M2C_FIELD(&g_dateTimeInput, s32 **, 20);
                if (*out == 1) {
                    if (RTC_STATUS_BITS->dayNibble != 4) {
                        M2C_FIELD(&g_dateTimeInput, s32 *, 36)++;
                        RTC_STATUS_REG = (RTC_STATUS_REG & ~15) | 4;
                        if (!date_time_input_request_commit()) {
                            M2C_FIELD(&g_dateTimeInput, s32 *, 36) = 0;
                            result = 3;
                        }
                    }
                } else if (RTC_STATUS_BITS->dayNibble) {
                    M2C_FIELD(&g_dateTimeInput, s32 *, 36)++;
                    RTC_STATUS_REG &= ~15;
                    if (!date_time_input_request_commit()) {
                        M2C_FIELD(&g_dateTimeInput, s32 *, 36) = 0;
                        result = 3;
                    }
                }
            } else
                M2C_FIELD(&g_dateTimeInput, s32 *, 36) = 0;
            break;
        case 10:
            if (!M2C_FIELD(&g_dateTimeInput, s32 *, 36)) {
                out = M2C_FIELD(&g_dateTimeInput, s32 **, 20);
                if (*out == 1) {
                    if (!RTC_STATUS_BITS->flagBit6) {
                        M2C_FIELD(&g_dateTimeInput, s32 *, 36)++;
                        RTC_STATUS_REG |= 64;
                        if (!date_time_input_request_commit()) {
                            M2C_FIELD(&g_dateTimeInput, s32 *, 36) = 0;
                            result = 3;
                        }
                    }
                } else if (RTC_STATUS_BITS->flagBit6) {
                    M2C_FIELD(&g_dateTimeInput, s32 *, 36)++;
                    RTC_STATUS_REG &= ~64;
                    if (!date_time_input_request_commit()) {
                        M2C_FIELD(&g_dateTimeInput, s32 *, 36) = 0;
                        result = 3;
                    }
                }
            } else
                M2C_FIELD(&g_dateTimeInput, s32 *, 36) = 0;
            break;
        case 3:
        case 4:
        case 5:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            M2C_FIELD(&g_dateTimeInput, s32 *, 36) = 0;
            result = 4;
            break;
        }
    } else {
        M2C_FIELD(&g_dateTimeInput, s32 *, 36) = 0;
        switch (key) {
        case 1:
            result = 4;
            break;
        case 2:
            result = 5;
            break;
        case 3:
            result = 1;
            break;
        case 0:
        case 4:
        default:
            result = 6;
            break;
        }
    }
    if (M2C_FIELD(&g_dateTimeInput, s32 *, 36))
        return;
    if (M2C_FIELD(&g_dateTimeInput, s32 *, 12))
        M2C_FIELD(&g_dateTimeInput, s32 *, 12) = 0;
    doneCallback = (void (*)(s32, s32))M2C_FIELD(&g_dateTimeInput, void **, 16);
    if (doneCallback) {
        M2C_FIELD(&g_dateTimeInput, void **, 16) = 0;
        doneCallback(result, M2C_FIELD(&g_dateTimeInput, s32 *, 28));
    }
}

/* Decodes a packed 32-bit binary-coded decimal value into a plain integer:
 * each 4-bit nibble must be a digit 0-9 (otherwise 0 is returned), then the
 * eight nibbles are summed as decimal digits weighted by 1, 10, 100, ...
 * NOTE (same execution): no sibling was found (find_similar). */
s32 DecodeBcd(u32 packedBcd) {
    s32 result;
    s32 placeValue;
    s32 nibbleCount;
    s32 validationShift;
    s32 conversionShift;
    s32 digitIndex;

    result = 0;
    nibbleCount = 0;
    validationShift = 0;
loop_1:
    if ((u32)((packedBcd >> validationShift) & 15) >= 10U) {
        return 0;
    }
    nibbleCount += 1;
    validationShift += 4;
    if (nibbleCount >= 8) {
        digitIndex = 0;
        conversionShift = 0;
        placeValue = 1;
        do {
            result += placeValue * ((packedBcd >> conversionShift) & 15);
            digitIndex += 1;
            placeValue *= 10;
            conversionShift += 4;
        } while (digitIndex < 8);
        return result;
    }
    goto loop_1;
}

/* Completion callback passed by date_time_input_read_date/time to
 * date_time_input_start_date/time: HandleDateTimeInput calls it with the final
 * entry result code, which it stores in g_dateTimeInput's RESULT slot.
 * NOTE (same execution): fs_set_initialized, preset_gfx_widget_set and
 * gx_emit_flags_set are the same one-s32-store ldr/str/bx idiom on other globals. */
void date_time_input_result_set(s32 result) {
    extern M2C_UNK g_dateTimeInput;
    M2C_FIELD(&g_dateTimeInput, s32 *, DATE_TIME_INPUT_RESULT) = result;
}

#pragma optimization_level 3

#include "common.h"

#include "common.h"

struct S_021683e0 {
    u8 pad_00[64];
    u32 f40;
    u32 f44;
    u8 pad_48[188];
    u32 f104;
    u32 f108;
    u32 f10c;
    u32 f110;
    u32 f114;
};

#pragma scheduling on

#pragma scheduling on
