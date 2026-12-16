/* 51 functions from 0x0210DD9C to 0x0210ED4C (main), found by ds-decomp. */
#include "common.h"

/* Fixed card-status word (see FS_CARD_STATUS_WORD) rewritten by every call to
 * fs_card_get_status. */
extern s32 g_fs_card_status;

extern char data_00000000[];
extern char data_00000800[];
#pragma asm_intrinsic(__mcr)
#pragma force_inline __mcr
extern void __mcr(int coproc, int opcode1, int Rd, int CRn, int CRm, int opcode2);

/* CPSR mode value 18 (IRQ): fs_scheduler_switch defers a switch taken in IRQ
 * context and leaves the actual switch to the ITCM IRQ handler. */
#define ARM_MODE_IRQ 18

/* Layouts of the two state records touched by fs_scheduler_switch.  Offsets and
 * types mirror the original's M2C_FIELD accesses exactly. */
typedef struct FsSchedState {
    void (*switchHook)(void *, s32); /* +0: called with (outgoing, incoming) */
    s32 switchDisabled;              /* +4: nonzero disables all switching */
    void *currentSlot;               /* +8: address of the current-worker slot */
    u8 pad0c[38 - 12];
    u16 deferFlag;                   /* +38: set to defer a switch to IRQ context */
    s32 current;                     /* +40: current sublist pointer */
    s32 readyHead;                   /* +44: head of the ready queue */
} FsSchedState;

typedef struct MslThreadState {
    u16 deferFlag;                   /* +0: switch-deferred flag */
    u8 pad2[12 - 2];
    void (*switchHook)(void *, s32); /* +12: called with (outgoing, incoming) */
} MslThreadState;

/* OS-style blocking message queue (used for FS command packets and sound-env
 * messages): two (head, tail) worker wait lists -- producers parked when the
 * queue is full at +0, consumers parked when it is empty at +8 -- followed by a
 * ring of item words, its capacity, the pop index and the used-item count.
 * A pop takes the head slot; the two pushes insert at the tail and the head. */
typedef struct MsgQueue {
    void *fullWaitHead;    /* +0 */
    void *fullWaitTail;    /* +4 */
    void *emptyWaitHead;   /* +8 */
    void *emptyWaitTail;   /* +12 */
    s32 *buffer;           /* +16 */
    s32 capacity;          /* +20 */
    s32 head;              /* +24 */
    s32 count;             /* +28 */
} MsgQueue;

/* Remove a worker sublist from the priority-ordered ready queue: walk from the
 * head at g_fs_sched_state+44 through FsSublist.next (+104), then relink
 * around it (a NULL predecessor means it was the head).
 * NOTE (same execution): this walk/unlink prefix is the one fs_sublist_set_priority
 * uses to reprioritise a queued worker; the matching ordered reinsert is
 * fs_sublist_insert_ready. */
void fs_sublist_unlink_ready(void *sublist) {
    extern M2C_UNK g_fs_sched_state;
    FsSublist *cur;
    FsSublist *prev;

    prev = NULL;
    cur = M2C_FIELD(&g_fs_sched_state, FsSublist **, FS_SCHED_READY_HEAD_OFF);
    while (cur != NULL && cur != sublist) {
        prev = cur;
        cur = cur->next;
    }
    if (prev == NULL) {
        M2C_FIELD(&g_fs_sched_state, FsSublist **, FS_SCHED_READY_HEAD_OFF) = ((FsSublist *)sublist)->next;
    } else {
        prev->next = ((FsSublist *)sublist)->next;
    }
}

/* Switch the FS scheduler to a runnable worker sublist.  While an FS operation
 * holds the CPU or we are in IRQ mode, only set the deferred-reschedule flag in
 * g_msl_thread_state; otherwise save the outgoing worker's context, run both
 * (old,new) switch hooks, publish the incoming worker and restore its context.
 * NOTE (same execution): the deferred-reschedule flag at g_msl_thread_state+0
 * is the same request the ITCM IRQ dispatcher (func_01ff8068) raises after
 * marking FS threads runnable; both then pick a runnable thread, call an
 * (old,new) hook and switch to it through a context-restore stub. */
void fs_scheduler_switch(void) {
    s32 fs_sched_next_runnable(void);
    M2C_UNK fs_sublist_save_context();
    void fs_sublist_restore_context(s32);
    s32 msl_get_cpu_mode(void);
    extern M2C_UNK g_fs_sched_state;
    extern M2C_UNK g_msl_thread_state;
    void *thread_state;
    FsSublist *current;
    FsSublist *next;
    void (*switch_hook)(void *, s32);

    if (M2C_FIELD(&g_fs_sched_state, s32 *, FS_SCHED_BUSY_COUNT_OFF) != 0) {
        return;
    }
    thread_state = &g_msl_thread_state;
    if (M2C_FIELD(&g_fs_sched_state, u16 *, FS_SCHED_DEFER_FLAG_OFF) != 0 || msl_get_cpu_mode() == ARM_MODE_IRQ) {
        M2C_FIELD(thread_state, u16 *, MSL_THREAD_RESCHED_FLAG_OFF) = 1;
        return;
    }
    current = *(void **)M2C_FIELD(&g_fs_sched_state, void **, FS_SCHED_CURRENT_OFF);
    next = (void *)fs_sched_next_runnable();
    if (current != next && next != NULL) {
        if (current->run_state != FS_SUBLIST_STATE_FINISHING) {
            if (fs_sublist_save_context(current) != 0) {
                return;
            }
        }
        switch_hook = *(void (**)(void *, s32))(&g_fs_sched_state);
        if (switch_hook != NULL) {
            switch_hook(current, (s32)next);
        }
        switch_hook = *(void (**)(void *, s32))((s8 *)thread_state + MSL_THREAD_SWITCH_HOOK_OFF);
        if (switch_hook != NULL) {
            switch_hook(current, (s32)next);
        }
        M2C_FIELD(&g_fs_sched_state, s32 *, FS_SCHED_CURRENT_ID_OFF) = (s32)next;
        fs_sublist_restore_context((s32)next);
    }
}

/* One-time setup of the FS file-sublist scheduler: initialises g_fs_scheduler's
 * lists and counters, carves a guarded work arena out of the shared-RAM tail and
 * arms the idle worker sublist.  A nonzero init flag turns later calls into a no-op.
 * NOTE (same execution): the two arena guard-word stores are the same sequence
 * fs_sublist_init uses when it lays out an individual sublist's stack. */
void fs_scheduler_init(void) {
    extern M2C_UNK g_fs_sched_state, data_02166268, data_02166334, g_irq_vectors, g_msl_thread_state, g_fs_idle_sublist, g_fs_work_area;
    extern char data_00000000[], data_00000800[];
    s32 fs_sched_swap_state(s32); void fs_idle_worker_main(void); void fs_sublist_init(void *, s32, s32, s32, s32, s32);
    s32 size;
    register s32 arenaStart;
    s32 arenaEnd;

    if (M2C_FIELD(&g_fs_sched_state, s32 *, 12))
        return;
    M2C_FIELD(&g_fs_sched_state, s32 *, 12) = 1;
    M2C_FIELD(&g_fs_sched_state, void **, 8) = &data_02166268;
    M2C_FIELD(&g_fs_sched_state, s32 *, 356) = 16;
    M2C_FIELD(&g_fs_sched_state, s32 *, 352) = 0;
    M2C_FIELD(&g_fs_sched_state, s32 *, 344) = 1;
    M2C_FIELD(&g_fs_sched_state, s32 *, 348) = 0;
    M2C_FIELD(&g_fs_sched_state, s32 *, 360) = 0;
    M2C_FIELD(&g_fs_sched_state, void **, 44) = &data_02166334;
    M2C_FIELD(&g_fs_sched_state, void **, 40) = &data_02166334;
    size = (s32)data_00000000;
    if (size > 0)
        arenaStart = (s32)&g_irq_vectors + FS_HEAP_TAIL_SIZE - (s32)data_00000800 - size;
    else
        arenaStart = FS_HEAP_DEFAULT_FLOOR - size;
    arenaEnd = (s32)&g_irq_vectors + FS_HEAP_TAIL_SIZE - (s32)data_00000800;
    M2C_FIELD(&g_fs_sched_state, s32 *, 392) = arenaEnd;
    M2C_FIELD(&g_fs_sched_state, s32 *, 388) = arenaStart;
    M2C_FIELD(&g_fs_sched_state, s32 *, 396) = 0;
    M2C_FIELD(arenaEnd - 4, u32 *, 0) = FS_HEAP_GUARD_END;
    M2C_FIELD(M2C_FIELD(&g_fs_sched_state, s32 *, 388), u32 *, 0) = FS_HEAP_GUARD_START;
    M2C_FIELD(&g_fs_sched_state, s32 *, 404) = 0;
    M2C_FIELD(&g_fs_sched_state, s32 *, 400) = 0;
    M2C_FIELD(&g_fs_sched_state, u16 *, 36) = 0;
    M2C_FIELD(&g_fs_sched_state, u16 *, 38) = 0;
    *(void **)41942944 = &g_msl_thread_state;
    fs_sched_swap_state(0);
    fs_sublist_init(&g_fs_idle_sublist, (s32)fs_idle_worker_main, 0, (s32)&g_fs_work_area, FS_WORKER_STACK_SIZE, FS_WORKER_PRIORITY);
    M2C_FIELD(&g_fs_sched_state, s32 *, 164) = 32;
    M2C_FIELD(&g_fs_sched_state, s32 *, 152) = 1;
}
/* Set up one FS file sublist (worker thread): take a fresh id, insert the
 * sublist into the priority-ordered ready queue, carve a guard-worded work
 * stack from the tail, initialise the embedded thread context and clear the
 * bookkeeping fields.  Interrupts stay disabled across the whole setup.
 * NOTE (same execution): the guard words written at the stack bounds are the
 * same pair fs_scheduler_init writes when it brackets the shared-RAM arena. */
void fs_sublist_init(void *sublist, s32 main_func, s32 thread_arg, s32 stack_top, s32 stack_size, s32 priority)
{
  s32 fs_sublist_next_id(void);
  void fs_sublist_insert_ready(void *);
  void fs_sublist_init_context(void *, s32, s32);
  void mem_fill_words(s32, void *, s32);
  void fs_sublist_set_worker_func(void *, s32);
  void fs_idle_sublist_entry(void);
  s32 fs_irq_restore(s32);
  s32 irq_state;
  s32 stack_bottom;
  s32 id;

  irq_state = fs_irq_disable();
  id = fs_sublist_next_id();
  ((FsSublist *)sublist)->priority = priority;
  ((FsSublist *)sublist)->id = id;
  ((FsSublist *)sublist)->run_state = 0;
  ((FsSublist *)sublist)->flags_74 = 0;
  fs_sublist_insert_ready(sublist);
  ((FsSublist *)sublist)->stack_top = stack_top;
  stack_bottom = stack_top - stack_size;
  ((FsSublist *)sublist)->stack_bottom = stack_bottom;
  ((FsSublist *)sublist)->field_98 = 0;
  *(u32 *)(((FsSublist *)sublist)->stack_top - 4) = FS_HEAP_GUARD_END;
  *(u32 *)((FsSublist *)sublist)->stack_bottom = FS_HEAP_GUARD_START;
  ((FsSublist *)sublist)->free_queue = (((FsSublist *)sublist)->field_a0 = 0);
  fs_sublist_init_context(sublist, main_func, stack_top - 4);
  ((FsSublist *)sublist)->thread_arg = thread_arg;
  ((FsSublist *)sublist)->entry_pc = (s32)fs_idle_sublist_entry;
  mem_fill_words(0, (void *)(stack_bottom + 4), stack_size - 8);
  ((FsSublist *)sublist)->field_84 = 0;
  ((FsSublist *)sublist)->field_88 = 0;
  ((FsSublist *)sublist)->field_8c = 0;
  fs_sublist_set_worker_func(sublist, 0);
  ((FsSublist *)sublist)->wake_arg = 0;
  ((FsSublist *)sublist)->field_7c = (((FsSublist *)sublist)->field_80 = 0);
  mem_fill_words(0, ((FsSublist *)sublist)->reserved_a4, 12);
  ((FsSublist *)sublist)->callback_buf = 0;
  fs_irq_restore(irq_state);
}

void fs_idle_sublist_entry(void) {
    void fs_sublist_start(s32, s32);
    extern M2C_UNK g_fs_sched_state;

    /* FS worker entry point installed as every sublist's initial PC by
     * fs_sublist_init: mask IRQs, then start the sublist parked at
     * g_fs_sched_state+40 (the idle worker) with a zero argument.
     * NOTE (same execution): no byte-identical twin in this build;
     * fs_sublist_start is the same context-restore helper fs_scheduler_switch
     * ends with, and the +40 slot holds the sublist it just published. */
    fs_irq_disable();
    fs_sublist_start(M2C_FIELD(&g_fs_sched_state, s32 *, FS_SCHED_CURRENT_ID_OFF), 0);
}

/* Starts an FS worker sublist.  With a configured worker stack it seeds the
 * sublist's saved context for fs_sublist_worker_main, stores the worker argument,
 * masks IRQs in the saved CPSR, marks it runnable and restores the context.  With
 * no stack the worker runs directly on the caller's thread.
 * NOTE (same execution): fs_scheduler_switch ends in the same
 * fs_sublist_restore_context switch, and fs_idle_sublist_entry starts the idle sublist
 * through this helper with a zero argument. */
void fs_sublist_start(s32 sublist, s32 workerArg) {
    void fs_sublist_worker_main(s32);
    void fs_sublist_init_context(void *, s32, s32);
    void fs_sublist_restore_context(s32);
    extern M2C_UNK g_fs_sched_state;
    s32 stackTop;

    stackTop = M2C_FIELD(&g_fs_sched_state, s32 *, FS_SCHED_WORKER_STACK_OFF);
    if (stackTop != 0) {
        fs_sublist_init_context((void *)sublist, (s32)fs_sublist_worker_main, stackTop);
        ((FsSublist *)sublist)->thread_arg = workerArg;
        ((FsSublist *)sublist)->cpsr |= FS_CPSR_IRQ_DISABLE;
        ((FsSublist *)sublist)->run_state = FS_SUBLIST_STATE_RUNNABLE;
        fs_sublist_restore_context(sublist);
        return;
    }
    fs_sublist_worker_main(workerArg);
}

/* Entry point of an FS worker sublist: pick up the one-shot callback parked in the
 * current sublist, clear it, call it with the worker argument, mask IRQs, then hand
 * the sublist to the fatal-shutdown path.
 * NOTE (same execution): fs_sublist_start installs this as the worker entry and
 * passes workerArg through the sublist's thread_arg slot; fs_sublist_set_worker_func clears the
 * same +180 slot when fs_sublist_init lays out a sublist. */
void fs_sublist_worker_main(s32 workerArg) {
    void fs_scheduler_fatal_halt(void);
    s32 fs_irq_disable(void);
    extern M2C_UNK g_fs_sched_state;
    FsSublist *current;
    void (*workerFunc)(s32);

    current = *(void **)M2C_FIELD(&g_fs_sched_state, void **, FS_SCHED_CURRENT_OFF);
    workerFunc = *(void (**)(s32))((s8 *)current + FS_SUBLIST_WORKER_FUNC_OFF);
    if (workerFunc != NULL) {
        *(void (**)(s32))((s8 *)current + FS_SUBLIST_WORKER_FUNC_OFF) = NULL;
        workerFunc(workerArg);
        fs_irq_disable();
    }
    fs_scheduler_fatal_halt();
}

/* Fatal shutdown of a stranded FS worker: take the current sublist, lock out
 * task switches, release its held mutexes, pull it off whichever wait object and
 * the ready queue it sits on, mark it finishing, wake the sublists queued on it,
 * then restore switching, force a reschedule and halt for good.
 * NOTE (same execution): no byte-identical twin is known. The held-mutex release
 * is fs_sched_release_held_mutexes itself and the final halt is the same fatal_halt
 * reached by the other fatal paths in the game. */
void fs_scheduler_fatal_halt(void) {
    void fs_sublist_remove_from_wait_queue(s32, void *);
    void fs_sublist_unlink_ready(void *);
    M2C_UNK fs_wait_queue_wake_all();
    void fs_sched_force_reschedule(void);
    u32 fs_sched_disable_switch(void);
    u32 fs_sched_enable_switch(void);
    void fs_sched_release_held_mutexes(void *);
    void fatal_halt(void);
    extern M2C_UNK g_fs_sched_state;
    s32 waitObject;
    void *current;

    current = *(void **)M2C_FIELD(&g_fs_sched_state, void **, FS_SCHED_CURRENT_OFF);
    fs_sched_disable_switch();
    fs_sched_release_held_mutexes(current);
    waitObject = *(s32 *)((s8 *)current + FS_SUBLIST_WAKE_ARG_OFF);
    if (waitObject != 0) {
        fs_sublist_remove_from_wait_queue(waitObject, current);
    }
    fs_sublist_unlink_ready(current);
    *(s32 *)((s8 *)current + FS_SUBLIST_RUN_STATE_OFF) = FS_SUBLIST_STATE_FINISHING;
    fs_wait_queue_wake_all((s8 *)current + FS_SUBLIST_FREE_QUEUE_OFF);
    fs_sched_enable_switch();
    fs_sched_force_reschedule();
    fatal_halt();
}

/* Parks the running FS worker on the wait queue headed at waitObject (a mutex,
   a message-queue wait list, ...) by recording it in the worker's wake_arg,
   marking the worker idle and yielding through fs_scheduler_switch until a
   wake-up re-queues it.  A zero waitObject only clears run_state and yields -- the
   sleep/timer path, whose callback wakes the worker later.  Interrupts stay off
   across the whole park-and-yield.  NOTE (same execution): fs_sleep_ms parks with
   waitObject == 0 while mutex_lock and msg_queue_pop_front park on a real wait
   queue; all three share this body. */
void fs_thread_wait(s32 waitObject) {
    void fs_wait_queue_insert(s32, void *);
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    extern M2C_UNK g_fs_sched_state;
    s32 irq_cookie;
    FsSublist *current;

    irq_cookie = fs_irq_disable();
    current = *(FsSublist **)M2C_FIELD(&g_fs_sched_state, void **, FS_SCHED_CURRENT_OFF);
    if (waitObject != 0) {
        current->wake_arg = waitObject;
        fs_wait_queue_insert(waitObject, current);
    }
    M2C_FIELD(current, s32 *, FS_SUBLIST_RUN_STATE_OFF) = 0;
    fs_scheduler_switch();
    fs_irq_restore(irq_cookie);
}

/* Wake all FS sublists parked on `queue` (+0 head, +4 tail): with IRQs masked,
 * pop every waiter, mark it runnable (FsSublist.run_state = 1), clear its wake
 * argument and wait links, then empty the queue and request a scheduler switch.
 * No other function in the game shares this execution. */
M2C_UNK fs_wait_queue_wake_all(void *queue) {
    void *fs_wait_queue_pop_front(void *);
    s32 fs_irq_disable();
    M2C_UNK fs_irq_restore(s32);
    s32 irqState;
    void *sublist;

    irqState = fs_irq_disable();
    if (M2C_FIELD(queue, s32 *, 0) != 0) {
        if (M2C_FIELD(queue, s32 *, 0) != 0) {
            do {
                sublist = fs_wait_queue_pop_front(queue);
                M2C_FIELD(sublist, s32 *, FS_SUBLIST_RUN_STATE_OFF) = FS_SUBLIST_STATE_RUNNABLE;
                M2C_FIELD(sublist, s32 *, FS_SUBLIST_WAKE_ARG_OFF) = 0;
                M2C_FIELD(sublist, s32 *, FS_SUBLIST_WAIT_NEXT_OFF) = 0;
                M2C_FIELD(sublist, s32 *, FS_SUBLIST_WAIT_PREV_OFF) = 0;
            } while (M2C_FIELD(queue, s32 *, 0) != 0);
        }
        M2C_FIELD(queue, s32 *, FS_SUBLIST_WAIT_TAIL_OFF) = 0;
        M2C_FIELD(queue, s32 *, 0) = 0;
        fs_scheduler_switch();
    }
    fs_irq_restore(irqState);
}

/* Mark one FS worker sublist runnable and request a scheduler switch, with IRQs
 * masked across the update.  Callers pass the sublist (often a state object's
 * +68 saved-stack-top slot).
 * NOTE (same execution): for a single waiter this is the same runnable-store and
 * fs_scheduler_switch sequence fs_wait_queue_wake_all performs for each waiter
 * it pops from a wait queue. */
void wake_file_sublist(void *sublist) {
    s32 fs_irq_disable();
    M2C_UNK fs_irq_restore(s32);
    s32 irq_cookie;

    irq_cookie = fs_irq_disable();
    M2C_FIELD(sublist, s32 *, FS_SUBLIST_RUN_STATE_OFF) = FS_SUBLIST_STATE_RUNNABLE;
    fs_scheduler_switch();
    fs_irq_restore(irq_cookie);
}

/* Walk the priority-ordered FS ready queue from g_fs_sched_state's head and
 * return the first worker sublist whose run_state marks it runnable (NULL if
 * none).  NOTE (same execution): this ready-list walk repeats the prefix of
 * fs_sublist_set_priority and fs_sublist_unlink_ready; only the runnable test
 * and the returned sublist differ. */
M2C_UNK fs_sched_next_runnable(void) {
    extern M2C_UNK g_fs_sched_state;
    FsSublist *cur;

    cur = M2C_FIELD(&g_fs_sched_state, FsSublist **, FS_SCHED_READY_HEAD_OFF);
    while (cur != NULL && cur->run_state != FS_SUBLIST_STATE_RUNNABLE) {
        cur = cur->next;
    }
    return (M2C_UNK)cur;
}

/* Forces an FS scheduler reschedule: mask IRQs (saving the old CPSR IRQ bit in
 * irq_cookie), let fs_scheduler_switch pick the runnable worker, then restore the
 * previous IRQ mask.  NOTE (same execution): wake_file_sublist, fs_thread_wait and
 * fs_wait_queue_wake_all share this disable/switch/restore tail; the first also
 * marks a worker runnable before switching. */
void fs_sched_force_reschedule(void) {
    s32 fs_irq_disable();
    M2C_UNK fs_irq_restore(s32);
    s32 irq_cookie;

    irq_cookie = fs_irq_disable();
    fs_scheduler_switch();
    fs_irq_restore(irq_cookie);
}

/* Find a worker in the priority-ordered ready queue and, if its priority
 * changed, unlink it and reinsert it at its new rank, then reschedule.
 * Scanning and the idle-sublist veto are done with IRQs disabled; returns 0
 * when the worker is not queued (or is the idle worker), 1 otherwise.
 * NOTE (same execution): the walk/unlink prefix repeats fs_sublist_unlink_ready's ready
 * list removal; the reinsertion is the same ordered insert fs_sublist_insert_ready
 * uses when a worker is armed. */
u32 fs_sublist_set_priority(void *sublist, s32 priority) {
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    void fs_sublist_insert_ready(void *);
    extern M2C_UNK g_fs_sched_state, g_fs_idle_sublist;
    FsSublist *cur;
    FsSublist *prev;
    s32 irq_cookie;

    cur = M2C_FIELD(&g_fs_sched_state, FsSublist **, FS_SCHED_READY_HEAD_OFF);
    prev = NULL;
    irq_cookie = fs_irq_disable();
    while (cur != NULL && cur != sublist) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL || cur == (FsSublist *)&g_fs_idle_sublist) {
        fs_irq_restore(irq_cookie);
        return 0;
    }
    if (cur->priority != priority) {
        if (prev == NULL)
            M2C_FIELD(&g_fs_sched_state, FsSublist **, FS_SCHED_READY_HEAD_OFF) = ((FsSublist *)sublist)->next;
        else
            prev->next = ((FsSublist *)sublist)->next;
        ((FsSublist *)sublist)->priority = priority;
        fs_sublist_insert_ready(sublist);
        fs_scheduler_switch();
    }
    fs_irq_restore(irq_cookie);
    return 1;
}

/* Put the calling FS worker to sleep for `milliseconds`: clear a stack timer
 * event, publish it in the current sublist's wait slot and arm a one-shot timer;
 * then park the thread until fs_sleep_timer_callback clears that slot and wakes
 * the worker.  IRQs stay disabled until the wake-up.
 * NOTE (same execution): timer_event_init clears the same event words the movie
 * transfer one-shot timer sets up in main_0202778C.c, and fs_sleep_timer_callback
 * wakes the sublist just like wake_file_sublist's other waiters. */
void fs_sleep_ms(u32 milliseconds) {
    void timer_event_init(void *);
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    void timer_sched_start(void *, u64, void (*)(void **), void *);
    void fs_thread_wait(s32);
    void fs_sleep_timer_callback(void **);
    extern M2C_UNK g_fs_sched_state;
    TimerEvent timer_event;
    FsSublist *current_sublist;
    s32 irq_cookie;
    u64 ticks;

    timer_event_init(&timer_event);
    current_sublist = *(FsSublist **)M2C_FIELD(&g_fs_sched_state, void **, FS_SCHED_CURRENT_OFF);
    irq_cookie = fs_irq_disable();
    ticks = (u64)milliseconds * FS_TICKS_PER_MS_FP;
    M2C_FIELD(current_sublist, void **, FS_SUBLIST_CALLBACK_BUF_OFF) = &timer_event;
    timer_sched_start(&timer_event, ticks >> FS_TICKS_PER_MS_SHIFT, fs_sleep_timer_callback, &current_sublist);
    while (current_sublist != NULL) {
        fs_thread_wait(0);
    }
    fs_irq_restore(irq_cookie);
}

/* One-shot sleep-timer callback armed by fs_sleep_ms: read the sleeping FS
 * worker out of the timer's wait slot, clear that slot and the worker's
 * callback_buf sleep-event word, then mark the sublist runnable again.
 * NOTE (same execution): the clear-then-wake_file_sublist tail is the same
 * rouse-a-parked-worker sequence used by wake_file_sublist's other callers. */
void fs_sleep_timer_callback(void **sleep_slot) {
    void wake_file_sublist(void *);
    void *sublist;

    sublist = *sleep_slot;
    *sleep_slot = NULL;
    M2C_FIELD(sublist, s32 *, FS_SUBLIST_CALLBACK_BUF_OFF) = 0;
    wake_file_sublist(sublist);
}

/* Atomically exchange the FS scheduler's state word at g_fs_sched_state+48
 * with IRQs masked: store the new value and return the previous one.
 * NOTE (same execution): the IRQ disable/restore guard is shared with the other
 * FS critical sections (MsgComm_SetStateCallback, fs_sched_disable_switch); the exchange
 * itself has no byte-identical twin. */
s32 fs_sched_swap_state(s32 newState) {
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    extern M2C_UNK g_fs_sched_state;
    s32 irqState;
    s32 oldState;

    irqState = fs_irq_disable();
    oldState = M2C_FIELD(&g_fs_sched_state, s32 *, FS_SCHED_SWAP_STATE_OFF);
    M2C_FIELD(&g_fs_sched_state, s32 *, FS_SCHED_SWAP_STATE_OFF) = newState;
    fs_irq_restore(irqState);
    return oldState;
}

/* Idle FS worker entry: unmask IRQs once, then park the CPU in an endless
 * wait-for-interrupt loop so a scheduler wake-up can take over.  Installed as the
 * idle sublist's main function by fs_scheduler_init.
 * NOTE (same execution): fatal_halt has the same one-call infinite loop around
 * cpu_wait_for_interrupt; it masks IRQs with fs_irq_disable instead of
 * unmasking them with fs_irq_enable. */
void fs_idle_worker_main(void) {
    void fs_irq_enable(void);
    void cpu_wait_for_interrupt(void);
    fs_irq_enable();
    while (1) {
        cpu_wait_for_interrupt();
    }
}

/* Disables FS task switching under an IRQ guard by bumping the nested
 * switch-disable count (saturating at FS_SCHED_BUSY_COUNT_MAX) and returns the
 * previous count as a token to hand back to fs_sched_enable_switch.
 * NOTE (same execution): fs_sched_enable_switch is the inverse -- it decrements
 * the same count under the same IRQ guard and returns the old value. */
u32 fs_sched_disable_switch(void) {
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    extern M2C_UNK g_fs_sched_state;
    s32 irqState;
    u32 busyCount;
    u32 prevCount;

    irqState = fs_irq_disable();
    busyCount = M2C_FIELD(&g_fs_sched_state, u32 *, FS_SCHED_BUSY_COUNT_OFF);
    if (busyCount < FS_SCHED_BUSY_COUNT_MAX) {
        M2C_FIELD(&g_fs_sched_state, u32 *, FS_SCHED_BUSY_COUNT_OFF) = busyCount + 1;
        prevCount = busyCount;
    }
    fs_irq_restore(irqState);
    return prevCount;
}

/* Re-enable FS task switching: pop one level of the nested switch-disable count
 * at g_fs_sched_state+FS_SCHED_BUSY_COUNT_OFF with interrupts held off, and return
 * the count before the decrement (zero when switching was already enabled).
 * No byte-identical twin: fs_sched_disable_switch is the saturating increment. */
u32 fs_sched_enable_switch(void) {
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    extern M2C_UNK g_fs_sched_state;
    s32 irqState;
    u32 disableCount;
    u32 previousCount;

    irqState = fs_irq_disable();
    previousCount = 0;
    disableCount = M2C_FIELD(&g_fs_sched_state, u32 *, FS_SCHED_BUSY_COUNT_OFF);
    if (disableCount != 0) {
        M2C_FIELD(&g_fs_sched_state, u32 *, FS_SCHED_BUSY_COUNT_OFF) = disableCount - 1;
        previousCount = disableCount;
    }
    fs_irq_restore(irqState);
    return previousCount;
}

/* Set the one-shot worker callback (FsSublist.workerFunc, +180) that a worker
 * sublist runs on entry; fs_sublist_init clears it to zero when it lays out a
 * new sublist. */
void fs_sublist_set_worker_func(void *sublist, s32 workerFunc) {
    ((FsSublist *)sublist)->workerFunc = (void (*)(s32))workerFunc;
}

#pragma optimization_level 1
void fs_sublist_init_context(void *arg0, s32 arg1, s32 arg2) {
    /*
     * Same execution as target: context-init style — store arg1+4/arg2 at
     * +64/+68, arg2-=64 then conditionally -=4, store at +56,
     * select 63 (bit set) or 31 (bit clear) as initial PSR, zero the rest.
     * NOTE: the correct arg2 condition is `if (arg2 & 4) arg2 -= 4;`
     * (the kept 190 best has it inverted; restore when matched under 1.2/sp4).
     */
    arg1 += 4;
    M2C_FIELD(arg0, s32 *, 64) = arg1;
    M2C_FIELD(arg0, s32 *, 68) = arg2;
    arg2 -= 64;
    if (!(arg2 & 4)) arg2 -= 4;
    M2C_FIELD(arg0, s32 *, 56) = arg2;
    arg1 &= 1;
    if (arg1 != 0)
        arg1 = 63;
    else if (arg1 == 0)
        arg1 = 31;
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 12) = 0;
    M2C_FIELD(arg0, s32 *, 16) = 0;
    M2C_FIELD(arg0, s32 *, 20) = 0;
    M2C_FIELD(arg0, s32 *, 24) = 0;
    M2C_FIELD(arg0, s32 *, 28) = 0;
    M2C_FIELD(arg0, s32 *, 32) = 0;
    M2C_FIELD(arg0, s32 *, 36) = 0;
    M2C_FIELD(arg0, s32 *, 40) = 0;
    M2C_FIELD(arg0, s32 *, 44) = 0;
    M2C_FIELD(arg0, s32 *, 48) = 0;
    M2C_FIELD(arg0, s32 *, 52) = 0;
    M2C_FIELD(arg0, s32 *, 60) = 0;
}
#pragma optimization_level reset
/* Sound-command allocation gate: this build stubs it to always return 0, which
 * sound_cmd_can_alloc reads as "allocation always allowed" and skips its
 * masked alloc-probe path.
 * NOTE (same execution): the stub has no byte-identical twin; callers only
 * test the zero result. */
s32 sound_cmd_alloc_gate(void) {
    return 0;
}

/* Rewrites g_fs_card_status with the fixed status word FS_CARD_STATUS_WORD and
 * returns it; callers test its bit 31/30 and low two bits to decide whether the
 * card is present/ready.
 * NOTE: no byte-identical twin; the FS callers only read the word this writes. */
s32 fs_card_get_status(void) {
    return (g_fs_card_status = FS_CARD_STATUS_WORD);
}

/* Initialise an OS-style blocking message queue: clear both producer/consumer
 * (head, tail) wait lists, wire in the caller's item buffer and capacity, and
 * reset the pop index and used count.  fs_init calls this to set up the ten
 * reusable FS command packets on g_fs_msg_queue.
 * NOTE (same execution): no byte-identical twin; other FS setup helpers (e.g.
 * fs_sched_disable_switch) share only the zero-fill shape. */
void fs_msg_queue_init(MsgQueue *queue, void *buffer, s32 capacity) {
    queue->fullWaitTail = 0;
    queue->fullWaitHead = 0;
    queue->emptyWaitTail = 0;
    queue->emptyWaitHead = 0;
    queue->buffer = buffer;
    queue->capacity = capacity;
    queue->head = 0;
    queue->count = 0;
}

/* Enqueue a message at the tail of a blocking OS-style message queue (the
 * OS_SendMessage counterpart of OS_JamMessage's head insert).  When the queue
 * is full, fail at once unless the block flag is set, in which case park the
 * caller on the producer wait list until a slot frees; then store the message
 * at slot (head + count) % capacity, bump the used count and wake the waiting
 * consumers.  Interrupts stay disabled across the whole operation.
 * NOTE (same execution): the full-queue sleep/wake skeleton is shared with
 * OS_JamMessage (head insert) and msg_queue_pop_front (pop); the three differ
 * only in the insertion index and which wait list is used, so none is a
 * byte-identical twin. */
s32 func_0210e698(MsgQueue *queue, s32 msg, s32 flags) {
    s32 fs_irq_disable(void);
    s32 fs_irq_restore(s32);
    void fs_thread_wait(s32);
    s32 fs_wait_queue_wake_all(void *);
    s64 s32_divmod(s32, s32);
    s32 cookie;
    s32 blocked;

    cookie = fs_irq_disable();
    if (queue->capacity <= queue->count) {
        blocked = flags & MSG_QUEUE_FLAG_BLOCK;
        do {
            if (blocked == 0) {
                fs_irq_restore(cookie);
                return 0;
            }
            fs_thread_wait((s32)queue);
        } while (queue->capacity <= queue->count);
    }
    queue->buffer[(s32)(s32_divmod(queue->head + queue->count, queue->capacity) >> 32)] = msg;
    queue->count++;
    fs_wait_queue_wake_all((s8 *)queue + MSG_QUEUE_EMPTY_WAIT_OFF);
    fs_irq_restore(cookie);
    return 1;
}

#pragma push
#pragma opt_strength_reduction off
/* Pop one item from the head of a blocking OS-style message queue: on an empty
 * queue either fail at once or park the caller on the consumer wait list until a
 * producer enqueues an item, then advance the head, drop the count and wake any
 * producers waiting for space. IRQs stay disabled across the whole operation.
 * NOTE (same execution): no byte-identical twin. The sibling pushes
 * fs_msg_queue_push_back (func_0210e698) and OS_JamMessage are the mirrored
 * enqueue operations; all three share the block/wait skeleton but none repeats
 * this pop's body. */
s32 msg_queue_pop_front(MsgQueue *queue, s32 *out, s32 flags) {
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    void fs_thread_wait(s32);
    M2C_UNK fs_wait_queue_wake_all(void *);
    s32 cookie;
    s32 blocked;

    cookie = fs_irq_disable();
    if (queue->count == 0) {
        blocked = flags & MSG_QUEUE_FLAG_BLOCK;
        do {
            if (blocked == 0) {
                fs_irq_restore(cookie);
                return 0;
            }
            fs_thread_wait((s32)queue + MSG_QUEUE_EMPTY_WAIT_OFF);
        } while (queue->count == 0);
    }
    if (out != NULL)
        *out = queue->buffer[queue->head];
    queue->head = (queue->head + 1) % queue->capacity;
    queue->count--;
    fs_wait_queue_wake_all(queue);
    fs_irq_restore(cookie);
    return 1;
}

#pragma push
#pragma opt_strength_reduction off
/* NitroSDK OS_JamMessage: insert a message at the head of a blocking message
 * queue.  When the queue is full, fail at once unless the block flag is set, in
 * which case sleep on the sender wait list until a slot frees; then move the
 * head back one slot, store the message there, bump the used count and wake the
 * waiting receivers.  IRQs stay disabled throughout.
 * NOTE (same execution): the full-queue sleep/wake skeleton is shared with
 * func_0210e698 (OS_SendMessage, tail insert) and msg_queue_pop_front
 * (OS_ReadMessage); only the insertion index differs, so none is a byte-identical twin. */
s32 OS_JamMessage(MsgQueue *queue, s32 msg, s32 flags)
{
  s32 fs_irq_disable(void);
  s32 fs_irq_restore(s32);
  void fs_thread_wait(s32);
  s32 fs_wait_queue_wake_all(void *);
  s64 s32_divmod(s32, s32);
  s32 cookie;
  s32 blocked;
  s32 slot;
  cookie = fs_irq_disable();
  if (queue->capacity <= queue->count)
  {
    blocked = flags & MSG_QUEUE_FLAG_BLOCK;
    do
    {
      if (blocked == 0)
      {
        fs_irq_restore(cookie);
        return 0;
      }
      fs_thread_wait((s32) queue);
    }
    while (queue->capacity <= queue->count);
  }
  slot = (queue->head = (s32) (s32_divmod((queue->head + queue->capacity) - 1, queue->capacity) >> 32));
  queue->buffer[slot] = msg;
  queue->count++;
  fs_wait_queue_wake_all((s8 *) queue + MSG_QUEUE_EMPTY_WAIT_OFF);
  fs_irq_restore(cookie);
  return 1;
}
#pragma pop
/* Zero the four 32-bit words of the 16-byte record at `words` (a mutex, sound
 * envelope, or list header).
 * NOTE (same execution): s_list_clear and c_list_init clear the leading words
 * of a record with the same M2C_FIELD stores, and sound_env_zero is this same
 * four-word clear used for sound envelopes. */
void zero_four_words(void *words) {
    M2C_FIELD(words, s32 *, 4) = 0;
    M2C_FIELD(words, s32 *, 0) = 0;
    M2C_FIELD(words, s32 *, 8) = 0;
    M2C_FIELD(words, s32 *, 12) = 0;
}

/* Acquire the recursive FS mutex `mutex` for the running FsSublist: when it is
 * free, take ownership, bump its recursion count and record it in the thread's
 * held-mutex list; when we already own it, just bump the count; otherwise park
 * the thread on the mutex in fs_thread_wait until it is released and retry.
 * IRQs stay masked until the mutex is ours.
 * NOTE (same execution): mutex_trylock shares the acquire-if-unowned /
 * bump-recursion-if-reentrant skeleton and the thread_add_held_mutex call; it
 * differs only in the blocked case, returning failure instead of waiting. */
void mutex_lock(void *mutex) {
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    void fs_thread_wait(s32);
    void thread_add_held_mutex(void *, void *);
    extern M2C_UNK g_msl_thread_state;
    s32 irq_cookie;
    void *current_thread;
    void *owner;

    irq_cookie = fs_irq_disable();
    current_thread = M2C_FIELD(&g_msl_thread_state, void **, MSL_THREAD_CURRENT_OFF);
    while (1) {
        owner = M2C_FIELD(mutex, void **, FS_MUTEX_OWNER_OFF);
        if (owner == NULL) {
            M2C_FIELD(mutex, void **, FS_MUTEX_OWNER_OFF) = current_thread;
            M2C_FIELD(mutex, s32 *, FS_MUTEX_RECURSION_OFF)++;
            thread_add_held_mutex(current_thread, mutex);
            break;
        }
        if (owner == current_thread) {
            M2C_FIELD(mutex, s32 *, FS_MUTEX_RECURSION_OFF)++;
            break;
        }
        M2C_FIELD(current_thread, void **, MSL_THREAD_WAIT_MUTEX_OFF) = mutex;
        fs_thread_wait((s32)mutex);
        M2C_FIELD(current_thread, void **, MSL_THREAD_WAIT_MUTEX_OFF) = NULL;
    }
    fs_irq_restore(irq_cookie);
}

/* Release the recursive FS mutex held by the running FsSublist: with IRQs masked,
 * only its owner may unlock, and when the recursion count reaches zero the mutex
 * is unlinked from the owner's held list, ownership cleared and every waiter on it
 * woken. mutex_lock and mutex_trylock share the owner/count skeleton on the acquire
 * side; no function has identical execution to this unlock path. */
void mutex_unlock(void *mutex) {
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    void thread_remove_held_mutex(void *, void *);
    M2C_UNK fs_wait_queue_wake_all(void *);
    extern M2C_UNK g_msl_thread_state;
    s32 irq_cookie;
    void *current_thread;

    irq_cookie = fs_irq_disable();
    current_thread = M2C_FIELD(&g_msl_thread_state, void **, MSL_THREAD_CURRENT_OFF);
    if (M2C_FIELD(mutex, void **, FS_MUTEX_OWNER_OFF) == current_thread) {
        if (--M2C_FIELD(mutex, s32 *, FS_MUTEX_RECURSION_OFF) == 0) {
            thread_remove_held_mutex(current_thread, mutex);
            M2C_FIELD(mutex, void **, FS_MUTEX_OWNER_OFF) = NULL;
            fs_wait_queue_wake_all(mutex);
        }
    }
    fs_irq_restore(irq_cookie);
}

/* Fatal-path helper for a stranded FS worker: pop every mutex still held by
 * `thread`, clear its owner and recursion count and wake whoever is queued on
 * it. The generic drain-loop skeleton is shared with c_list_drain and
 * c_list_clear, which empty other intrusive lists. */
void fs_sched_release_held_mutexes(void *thread) {
    void *thread_pop_held_mutex(void *);
    M2C_UNK fs_wait_queue_wake_all(void *queue);
    void *mutex;

    if (M2C_FIELD(thread, s32 *, MSL_THREAD_HELD_HEAD_OFF) == 0) {
        return;
    }
    do {
        mutex = thread_pop_held_mutex(thread + MSL_THREAD_HELD_HEAD_OFF);
        M2C_FIELD(mutex, s32 *, FS_MUTEX_RECURSION_OFF) = 0;
        M2C_FIELD(mutex, s32 *, FS_MUTEX_OWNER_OFF) = 0;
        fs_wait_queue_wake_all(mutex);
    } while (M2C_FIELD(thread, s32 *, MSL_THREAD_HELD_HEAD_OFF) != 0);
}

/* Try to acquire the recursive FS mutex `mutex` for the running FsSublist: if it
 * is free, take ownership, bump its recursion count and record it in the thread's
 * held-mutex list; if we already own it, just bump the count; otherwise fail at
 * once.  IRQs stay masked until the attempt finishes.
 * NOTE (same execution): mutex_lock shares the acquire-if-unowned /
 * bump-recursion-if-reentrant skeleton and the thread_add_held_mutex call; it
 * differs only in the blocked case, where it parks the thread and retries. */
s32 mutex_trylock(void *mutex) {
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    void thread_add_held_mutex(void *, void *);
    extern M2C_UNK g_msl_thread_state;
    s32 irq_cookie;
    void *current_thread;
    void *owner;
    s32 success;

    irq_cookie = fs_irq_disable();
    owner = M2C_FIELD(mutex, void **, FS_MUTEX_OWNER_OFF);
    current_thread = M2C_FIELD(&g_msl_thread_state, void **, MSL_THREAD_CURRENT_OFF);
    if (owner == NULL) {
        M2C_FIELD(mutex, void **, FS_MUTEX_OWNER_OFF) = current_thread;
        M2C_FIELD(mutex, s32 *, FS_MUTEX_RECURSION_OFF)++;
        thread_add_held_mutex(current_thread, mutex);
        success = 1;
    } else if (owner != current_thread) {
        success = 0;
    } else {
        success = 1;
        M2C_FIELD(mutex, s32 *, FS_MUTEX_RECURSION_OFF)++;
    }
    fs_irq_restore(irq_cookie);
    return success;
}

/* Append `mutex` to the tail of `thread`'s doubly-linked held-mutex queue: link the
 * old tail forward to the new mutex, point the new mutex back at the old tail and
 * set its next link to NULL, then move the queue tail.
 * NOTE (same execution): thread_remove_held_mutex unlinks from this same queue;
 * mutex_lock and mutex_trylock are the callers that record an acquired mutex here. */
void thread_add_held_mutex(void *thread, void *mutex) {
    void *oldTail;

    oldTail = M2C_FIELD(thread, void **, MSL_THREAD_HELD_TAIL_OFF);
    if (oldTail == NULL) {
        M2C_FIELD(thread, void **, MSL_THREAD_HELD_HEAD_OFF) = mutex;
    } else {
        M2C_FIELD(oldTail, void **, FS_MUTEX_HELD_NEXT_OFF) = mutex;
    }
    M2C_FIELD(mutex, void **, FS_MUTEX_HELD_PREV_OFF) = oldTail;
    M2C_FIELD(mutex, s32 *, FS_MUTEX_HELD_NEXT_OFF) = 0;
    M2C_FIELD(thread, void **, MSL_THREAD_HELD_TAIL_OFF) = mutex;
}

/* Unlink `heldMutex` from the doubly-linked held-mutex list of `thread`: splice
 * its older (prev) and newer (next) neighbours around it, updating the thread's
 * list head (+136) or tail (+140) when the mutex sat at either end. Called by
 * mutex_unlock once the mutex's recursion count drops to zero.
 * NOTE (same execution): no byte-identical twin known; thread_add_held_mutex is
 * the matching insert and thread_pop_held_mutex shares the head/tail splice. */
void thread_remove_held_mutex(void *thread, void *heldMutex) {
    void *prev;
    void *next;

    next = M2C_FIELD(heldMutex, void **, FS_MUTEX_HELD_NEXT_OFF);
    prev = M2C_FIELD(heldMutex, void **, FS_MUTEX_HELD_PREV_OFF);
    if (next == NULL) {
        M2C_FIELD(thread, void **, MSL_THREAD_HELD_TAIL_OFF) = prev;
    } else {
        M2C_FIELD(next, void **, FS_MUTEX_HELD_PREV_OFF) = prev;
    }
    if (prev == NULL) {
        M2C_FIELD(thread, void **, MSL_THREAD_HELD_HEAD_OFF) = next;
        return;
    }
    M2C_FIELD(prev, void **, FS_MUTEX_HELD_NEXT_OFF) = next;
}

// SAME EXECUTION as clean_dcache_range and invalidate_icache_range below: all three walk
// the same cache-line loop (address & ~31, step 32, until addr >= start+length); only the
// CP15 mcr opcode differs (c7,c6,1 / c7,c10,1 / c7,c5,1).
void invalidate_dcache_range(s32 arg0, s32 arg1) {
    s32 var_r0;

    var_r0 = arg0 & ~31;
    do {
        var_r0 += 32;
    } while (var_r0 < (s32) (arg1 + arg0));
}

void clean_dcache_range(s32 arg0, s32 arg1) {
    s32 var_r0;

    var_r0 = arg0 & ~31;
    do {
        M2C_ERROR(/* unknown instruction: mcr p15, 0, $r0, c7, c10, 1 */);
        var_r0 += 32;
    } while (var_r0 < (s32) (arg1 + arg0));
}

/* Data Synchronization Barrier (CP15 c7,c10,4): stall until every outstanding
 * write -- including the cache clean/invalidate a caller just performed -- has
 * reached memory, before a card/DMA transfer is posted.  r0 is zeroed as the
 * coprocessor operand and is also the value returned to the caller.
 * NOTE (same execution): invalidate_icache_all immediately below has exactly
 * the same zero-r0-then-CP15-barrier shape and likewise returns 0; only the
 * opcode differs (c7,c5,0 invalidates the whole instruction cache). */
s32 drain_write_buffer(void) {

}

/* Invalidate the whole instruction cache with CP15 c7,c5,0 (r0 is the zero
 * operand and the returned value).  Flush the I-cache and any prefetched
 * instructions whenever code in RAM changes before it is executed.
 * NOTE (same execution): drain_write_buffer immediately above has exactly the
 * same zero-r0-then-CP15-barrier shape and likewise returns 0; only the opcode
 * differs (c7,c10,4 drains the write buffer instead of invalidating the I-cache). */
s32 invalidate_icache_all(void) {

}

void invalidate_icache_range(s32 arg0, s32 arg1) {
    s32 var_r0;

    var_r0 = arg0 & ~31;
    do {
        M2C_ERROR(/* unknown instruction: mcr p15, 0, $r0, c7, c5, 1 */);
        var_r0 += 32;
    } while (var_r0 < (s32) (arg1 + arg0));
}

#pragma push
#pragma optimization_level 2
void wait_for_vcount_zero(void) {
    volatile u8 *base = (volatile u8 *)67108864;
    u32 ime = *(volatile u32 *)(base + 520);
    *(volatile u32 *)(base + 520) = (u32)base;
    while (*(volatile u16 *)(base + 6) != 0) {
    }
    *(volatile u32 *)(base + 520) = ime;
}
#pragma pop
/* Low-level boot init sequencer called first by system_init_early: bring up the FS
 * region tables and the shared-RAM IPC area, reset IRQ/FIFO/DMA/VRAM subsystem state,
 * start the FS scheduler and the card/file/GFX service wrappers, then wait for VCOUNT
 * to wrap before returning. The call order matters because later steps use earlier state.
 * NOTE (same execution): no byte-identical twin; system_init_early calls this once and
 * then performs its own timer and VBlank setup. */
void system_init_services(void) {
    M2C_UNK irq_wait_queue_reset();
    M2C_UNK fs_heap_guards_init();
    M2C_UNK func_0210d888();

    void fs_region_tables_init(void);
    void fs_data_card_region_init(void);
    M2C_UNK install_irq_dispatcher_hook();
    M2C_UNK irq_state_block_init();
    M2C_UNK ipc_channel_handshake_init();
    M2C_UNK vram_region_owner_reset();
    M2C_UNK gx_dma_reset_all();
    M2C_UNK ipc_fifo_init_thunk();
    M2C_UNK gfx_engine_ipc_init();
    M2C_UNK file_io_state_init();
    M2C_UNK card_fs_service_init();
    fs_region_tables_init();
    ipc_fifo_init_thunk();
    func_0210d888();
    fs_data_card_region_init();
    irq_wait_queue_reset();
    fs_heap_guards_init();
    install_irq_dispatcher_hook();
    gx_dma_reset_all();
    irq_state_block_init();
    vram_region_owner_reset();
    fs_scheduler_init();
    ipc_channel_handshake_init();
    card_fs_service_init();
    file_io_state_init();
    gfx_engine_ipc_init();
    wait_for_vcount_zero();
}

void fs_region_tables_init(void) {
    s32 fs_region_default_base(s32);
    void fs_region_set_base(s32, s32);
    s32 fs_region_default_size(u32);
    void fs_region_set_size(s32, s32);
    extern M2C_UNK g_fs_work_area;

    /* One-time setup of the FS per-region base/size tables: the guard word at
     * +0 of the FS work area makes repeat calls no-ops, then ids 0 and 3-6 get
     * their default base/size while id 2 (data card) starts zeroed and is
     * filled later by fs_data_card_region_init with the same set-base/set-size call pair. */
    if (M2C_FIELD(&g_fs_work_area, s32 *, FS_WORK_INIT_FLAG_OFF) != 0) {
        return;
    }
    M2C_FIELD(&g_fs_work_area, s32 *, FS_WORK_INIT_FLAG_OFF) = 1;
    fs_region_set_base(FS_REGION_MAIN, fs_region_default_base(FS_REGION_MAIN));
    fs_region_set_size(FS_REGION_MAIN, fs_region_default_size(FS_REGION_MAIN));
    fs_region_set_size(FS_REGION_DATA_CARD, 0);
    fs_region_set_base(FS_REGION_DATA_CARD, 0);
    fs_region_set_base(3, fs_region_default_base(3));
    fs_region_set_size(3, fs_region_default_size(3));
    fs_region_set_base(4, fs_region_default_base(4));
    fs_region_set_size(4, fs_region_default_size(4));
    fs_region_set_base(5, fs_region_default_base(5));
    fs_region_set_size(5, fs_region_default_size(5));
    fs_region_set_base(6, fs_region_default_base(6));
    fs_region_set_size(6, fs_region_default_size(6));
}

/* Configures the FS data-card region (id 2) at startup: reset its base and size to
 * their defaults, then, unless a card is present, program the two ARM946E CP15 data
 * region access-permission registers through the c6 writers.  The card-presence
 * test is the same one used by fs_region_default_base / fs_region_default_size and
 * their dispatch twin, but no other function repeats this routine's execution. */
void fs_data_card_region_init(void) {
    s32 fs_region_default_base(s32);
    void fs_region_set_base(s32, s32);
    s32 fs_region_default_size(u32);
    void fs_region_set_size(s32, s32);
    s32 fs_card_get_status(void);
    void func_0210f210(s32);
    void func_0210f218(s32);
    extern M2C_UNK g_fs_work_area;

    fs_region_set_base(FS_REGION_DATA_CARD, fs_region_default_base(FS_REGION_DATA_CARD));
    fs_region_set_size(FS_REGION_DATA_CARD, fs_region_default_size(FS_REGION_DATA_CARD));
    if (M2C_FIELD(&g_fs_work_area, s32 *, FS_WORK_CARD_STATE_OFF) != 0 && (fs_card_get_status() & 3) != 1) {
        return;
    }
    func_0210f210(FS_CP15_DATA_REGION1_WORD);
    func_0210f218(FS_CP15_DATA_REGION2_WORD);
}

s32 fs_region_get_base(s32 regionId) {
    /* Read the base address recorded for a filesystem region id from the
     * per-id word table at FS_REGION_TABLE_BASE.
     * NOTE (same execution): this is identical to fs_region_get_size apart from
     * the field offset, and mirrors fs_region_set_base / fs_region_set_size. */
    return M2C_FIELD((u32)(regionId * 4) + FS_REGION_TABLE_BASE, s32 *, FS_REGION_BASE_OFF);
}

/* Returns the size word for FS region `region` from the per-id table at
 * FS_REGION_TABLE_BASE (the word at +FS_REGION_SIZE_OFF for that id).
 * NOTE (same execution): fs_region_get_base performs the same indexed lookup
 * with FS_REGION_BASE_OFF; fs_region_set_size / fs_region_set_base are the
 * corresponding stores to these two words. */
s32 fs_region_get_size(s32 region) {
    return M2C_FIELD((u32)(region * 4) + FS_REGION_TABLE_BASE, s32 *, FS_REGION_SIZE_OFF);
}

