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
/* Same execution as target (98.2%, score 222): prologue loads the IME value into r0 instead of r1 (init store emitted before the ldrh), and the literal pool is in first-use order rather than the target's order; control flow, calls, stack frame and data accesses are identical. */
void func_0211a5cc(void) {
    extern M2C_UNK g_card_fs_state;
    extern M2C_UNK g_card_lock_scratch;
    extern M2C_UNK data_021697c0;
    extern M2C_UNK data_021697c4;
    M2C_UNK irq_set_enable_mask(M2C_UNK, M2C_UNK);
    void card_lock_acquire_wait(u16, void *);
    void exmem_rom_settings_save(void *);
    void func_0210eabc(void *, u32);
    void gfx_dma_copy_halfwords(u32, void *, void *, u32);
    void exmem_rom_settings_restore(void *);
    void card_lock_release(u16, void *);
    s32 func_0211a278(void);
    void func_0211052c(void *, void *, u32);
    void func_0210ea88(void);
    void WaitByLoop(u32);
    u32 sp0[2];
    u32 sp8[2];
    u32 alloc;
    u16 oldReg;
    u16 oldDisplay;
    s32 savedBit;
    s32 i;
    volatile u8 *q;
    u8 *p;
    u8 *flag;
    u32 v;
    u16 ime;
    u8 *base;
    u32 one;
    if (M2C_FIELD(&g_card_fs_state, u32 *, 0) != 0)
        return;
    M2C_FIELD(&g_card_fs_state, volatile u32 *, 0) = 1;
    ime = *(volatile u16 *)0x4000300;
    if ((ime & 1) == 0)
        return;
    alloc = (u32)((M2C_UNK (*)(M2C_UNK))irq_set_enable_mask)(262144);
    oldReg = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 1;
    card_lock_acquire_wait(*(volatile u16 *)((u8 *)&g_card_lock_scratch + 2), sp0);
    savedBit = (*(volatile u16 *)0x4000204 & 32768) >> 15;
    exmem_rom_settings_save(sp8);
    *(volatile u16 *)0x4000204 &= ~32768;
    base = (u8 *)0x027ffc30;
    func_0210eabc(base + 128, 64);
    gfx_dma_copy_halfwords(1, (void *)0x027fff9b, base + 128, 64);
    *(volatile u16 *)0x4000204 = (*(volatile u16 *)0x4000204 & ~32768) | (savedBit << 15);
    exmem_rom_settings_restore(sp8);
    card_lock_release(*(volatile u16 *)((u8 *)&g_card_lock_scratch + 2), sp0);
    flag = (u8 *)&data_021697c0;
    if (flag[0] != 0) goto docopy;
    if (flag[-1] != 0) goto skipcopy;
docopy:
    {
        p = (u8 *)&data_021697c4;
        q = base;
        *(u16 *)p = *(volatile u16 *)(q + 190);
        i = 0;
        goto enter;
    loop:
        p[i + 2] = q[i + 181];
        i++;
    enter:
        if (i < 3)
            goto loop;
        *(u16 *)(p + 6) = *(volatile u16 *)(q + 176);
        *(u32 *)(p + 8) = *(volatile u32 *)(q + 172);
        v = func_0211a278();
        flag = (u8 *)&data_021697c0;
        flag[0] = v != 0;
        flag[-1] = 1;
    }
skipcopy:
    func_0211052c((void *)0x8000080, (void *)0xffff0020, 156);
    func_0210ea88();
    card_fs_ipc_send_and_wait((((u32)base + 0xfe000000) >> 5) << 6 | 1);
    one = 1;
    goto test;
body:
    WaitByLoop(one);
test:
    if (M2C_FIELD(&g_card_lock_scratch, u16 *, 0) != 1)
        goto body;
    oldDisplay = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = oldReg;
    irq_set_enable_mask(alloc, oldDisplay);
}
/* Card/FS handshake ack callback: accept a message whose 6-bit tag (bits 0..5)
 * equals CARD_LOCK_HANDSHAKE_ACK_TAG and set the card lock handshake done flag;
 * any other tag is a fatal handshake error. NOTE (same execution):
 * ipc_handshake_ack_handler (func_0210fb94) is the matching single-tag ack
 * handler on the boot handshake channel - same guard/flag-set/halt shape, but a
 * 7-bit tag taken from message bits 8..14. */
void card_fs_handshake_handler(s32 channel, s32 message) {
    M2C_UNK fatal_halt();
    extern M2C_UNK g_card_lock_scratch;

    if ((message & CARD_LOCK_HANDSHAKE_TAG_MASK) == CARD_LOCK_HANDSHAKE_ACK_TAG) {
        M2C_FIELD(&g_card_lock_scratch, u16 *, CARD_LOCK_SCRATCH_DONE_OFF) = 1;
        return;
    }
    fatal_halt();
}

/* Handles the card/FS IPC command word: only the reset command is accepted,
 * anything else halts. A reset runs the optional completion callback, asks for
 * a card/FS reset + halt when it returns nonzero, and marks the command done.
 * NOTE (no same execution): channel14_reset_handler decodes the same command
 * id on the graphics channel but sets its guard before calling the callback,
 * so the two functions do not run the same sequence. */
void card_fs_command_handler(s32 channel, s32 commandWord) {
    M2C_UNK fatal_halt();
    void card_fs_reset_and_halt(void);
    extern M2C_UNK g_card_fs_state;
    typedef s32 (*Callback)(void);
    s32 callbackResult;

    if ((commandWord & IPC_COMMAND_ID_MASK) == IPC_COMMAND_RESET) {
        if (M2C_FIELD(&g_card_fs_state, s32 *, CARD_FS_COMMAND_DONE_OFF) != 0) {
            return;
        }
        callbackResult = 0;
        if (M2C_FIELD(&g_card_fs_state, s32 *, CARD_FS_COMPLETION_CALLBACK_OFF) != 0) {
            callbackResult = ((Callback)M2C_FIELD(&g_card_fs_state, s32 *, CARD_FS_COMPLETION_CALLBACK_OFF))();
        }
        if (callbackResult != 0) {
            card_fs_reset_and_halt();
        }
        M2C_FIELD(&g_card_fs_state, s32 *, CARD_FS_COMMAND_DONE_OFF) = 1;
        return;
    }
    fatal_halt();
}

void card_fs_reset_and_halt(void) {
    M2C_UNK fatal_halt();
    M2C_UNK card_fs_ipc_send_and_wait(M2C_UNK);
    /* Ask the card/FS service to shut down, then halt the console forever.
     * No same-execution twin: the 91% call-shape matches (gx_dma_reset_all,
     * heap_context_release, ...) all do unrelated work. */
    card_fs_ipc_send_and_wait(CARD_FS_IPC_HALT_CMD);
    fatal_halt();
}

/* Channel-17 card/FS ack handler: clear the ack flag in g_card_fs_state so the
 * next IPC acknowledgement can be accepted.
 * NOTE (same execution): movie_xfer_timer_tick_notify has the same
 * one-global-field-store shape (it sets MOVIE_XFER_TIMER_TICK to 1, here we clear
 * CARD_FS_ACK_FLAG_OFF); irq_wait_queue_reset and sound_env_state_reset use the
 * same reset-a-state-word idiom on other globals. */
void card_fs_ack_handler(void) {
    extern M2C_UNK g_card_fs_state;
    M2C_FIELD(&g_card_fs_state, s32 *, CARD_FS_ACK_FLAG_OFF) = 0;
}

/* card_file_sublist_init (the alias used by its callers): start the 232-byte
   card/FS worker sublist once. With IRQs off, publish the sublist in
   g_card_fs_worker_state, zero both 36-byte job records, clear the pending-job
   pointer, start the job worker and wake the sublist; later calls are no-ops.
   NOTE (same execution): item_file_sublist_init sets up its sublist the same
   way - clear the job record, reset the job pointer, start a 1024-byte worker
   and wake it; zero_nine_words is the same fixed-size mem_fill_bytes wrapper as
   c_list_init / zero_four_words. */
void func_0211a870(void *sublist) {
    M2C_UNK fs_sublist_init(void *, M2C_UNK, void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK wake_file_sublist(void *);
    M2C_UNK fs_irq_disable();
    M2C_UNK fs_irq_restore(M2C_UNK);
    void zero_nine_words(M2C_UNK);
    void func_0211a910();
    extern M2C_UNK g_card_fs_worker_state;
    extern M2C_UNK g_card_fs_job;
    extern M2C_UNK g_atexit_state;
    M2C_UNK irqCookie;

    irqCookie = fs_irq_disable();
    if (M2C_FIELD(&g_card_fs_worker_state, s32 *, 0) == 0) {
        M2C_FIELD(&g_card_fs_worker_state, void **, 0) = sublist;
        zero_nine_words(sublist + CARD_FS_JOB_OFF);
        zero_nine_words(&g_card_fs_job);
        M2C_FIELD(sublist, s32 *, CARD_FS_JOB_PTR_OFF) = 0;
        fs_sublist_init(sublist, (M2C_UNK)&func_0211a910, sublist, (M2C_UNK)&g_atexit_state, CARD_FS_WORKER_STACK_SIZE, CARD_FS_WORKER_PRIORITY);
        wake_file_sublist(sublist);
    }
    fs_irq_restore(irqCookie);
}

/* Zero the fixed 36-byte (nine-word) record at dst; used to clear both card/FS
 * job records when a file sublist is started.
 * NOTE (same execution): c_list_init and zero_four_words are the same fixed-size
 * mem_fill_bytes wrapper with a different byte count; card_file_sublist_init calls
 * this wrapper twice, once for the sublist's embedded job record and once for
 * g_card_fs_job. */
void mem_zero_nine_words(M2C_UNK dst) {
    M2C_UNK mem_fill_bytes(M2C_UNK dst, M2C_UNK value, M2C_UNK size);
    mem_fill_bytes(dst, 0, 36);
}

#pragma scheduling off
/* Same execution as target (96.0%, score 235): r6/r7 register-home swap (stack buffer vs cookie) under DS/2.0/sp2p2; control flow, calls, stack frame, copies, and data accesses are identical. */
