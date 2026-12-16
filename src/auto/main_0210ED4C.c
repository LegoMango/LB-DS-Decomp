/* 54 functions from 0x0210ED4C to 0x0210FD48 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u16 unk0;
    u8 pad[2];
    s32 unk4;
    s32 unk8;
} Unk021665a8;

#pragma asm_intrinsic(__mcr)
#pragma force_inline __mcr
extern void __mcr(int coproc, int opcode1, int Rd, int CRn, int CRm, int opcode2);

/* Region 4 is the DTCM heap arena: its base is the 0x027E0000 arena start
 * clamped up to FS_HEAP_DEFAULT_FLOOR, optionally shifted by a signed offset. */
static inline u32 fs_region4_heap_base(u32 arena, s32 offset, u32 tail) {
    u32 end = arena + FS_HEAP_TAIL_SIZE;
    u32 result = end - tail;
    if (offset == 0) {
        if (arena < FS_HEAP_DEFAULT_FLOOR)
            arena = FS_HEAP_DEFAULT_FLOOR;
        return arena;
    }
    if (offset < 0)
        return FS_HEAP_DEFAULT_FLOOR - offset;
    return result - offset;
}

#pragma push
#pragma scheduling off
/* Returns the default base address for an FS region id.  Regions 0, 3 and 5-6
 * have fixed addresses, region 2 (the data card) stays at 0 until a card is
 * detected, and region 4 is the DTCM heap arena base.  fs_region_default_size
 * is the twin that returns the matching sizes (identical dispatch shape). */
s32 fs_region_default_base(u32 region) {
    s32 fs_card_get_status(void);
    extern M2C_UNK g_fs_work_area;
    extern M2C_UNK g_irq_vectors;
    extern char data_00000000[], data_00000800[];
    switch (region) {
    case FS_REGION_MAIN:
        return 0x023E0000;
    case FS_REGION_DATA_CARD:
        if (M2C_FIELD(&g_fs_work_area, s32 *, FS_WORK_CARD_STATE_OFF) == 0 || (fs_card_get_status() & 3) == 1)
            return 0;
        return 0x02700000;
    case 3:
        return FS_MAIN_RAM_BASE;
    case 4:
        return fs_region4_heap_base((u32)&g_irq_vectors, (s32)data_00000000, (u32)data_00000800);
    case 5:
        return 0x027FF680;
    case 6:
        return 0x037F8000;
    default:
    case 1:
        return 0;
    }
}
#pragma pop
/* Returns the default size in bytes for an FS region id, the dispatch twin of
 * fs_region_default_base: ids 0 and 3-6 are fixed, id 2 stays at 0 until a data
 * card is detected. NOTE (same execution): fs_region_default_base runs the same
 * switch with the same card-state check and returns the matching base address. */
s32 fs_region_default_size(u32 region) {
    s32 fs_card_get_status(void);
    extern M2C_UNK g_fs_work_area;
    switch (region) {
    case FS_REGION_MAIN:
        return FS_REGION_MAIN_SIZE;
    case FS_REGION_DATA_CARD:
        if ((M2C_FIELD(&g_fs_work_area, s32 *, FS_WORK_CARD_STATE_OFF) == 0) || ((fs_card_get_status() & 3) == 1)) {
            return 0;
        }
        return FS_REGION_DATA_CARD_SIZE;
    case 3:
        return FS_REGION_MAIN_RAM_SIZE;
    case 4:
        return FS_HEAP_DEFAULT_FLOOR;
    case 5:
        return FS_REGION_TABLE_BASE;
    case 6:
        return FS_REGION_6_SIZE;
    default:
    case 1:
        return 0;
    }
}

/* Set the base address of an FS region id in the per-region table: the base words
 * live at FS_REGION_TABLE_BASE + FS_REGION_BASE_OFF + id*4.
 * NOTE (same execution): fs_region_set_size writes the parallel size word with the
 * same indexed store; fs_region_get_base and fs_region_get_size are the matching
 * indexed loads. */
void fs_region_set_base(s32 region, s32 base) {
    M2C_FIELD((u32)(region * 4) + FS_REGION_TABLE_BASE, s32 *, FS_REGION_BASE_OFF) = base;
}

void fs_region_set_size(s32 regionId, s32 size) {
    /* Store the size for a filesystem region id in the per-id word table at
     * FS_REGION_TABLE_BASE.
     * NOTE (same execution): this is identical to fs_region_set_base apart from
     * the field offset, and mirrors fs_region_get_size / fs_region_get_base. */
    M2C_FIELD((u32)(regionId * 4) + FS_REGION_TABLE_BASE, s32 *, FS_REGION_SIZE_OFF) = size;
}

/* Reserves `amount` bytes in FS `region` with the given power-of-two `alignment`:
 * the current size is rounded up to get the offset where the new block starts,
 * `amount` is added and the total rounded up again for the new size; if that would
 * pass the region's base address the reservation fails (returns 0), otherwise the
 * new size is committed with fs_region_set_size and the block offset is returned.
 * No other function in the game shares this execution. */
s32 fs_region_reserve(s32 region, s32 amount, s32 alignment) {
    u32 fs_region_get_base(s32);
    s32 fs_region_get_size();
    void fs_region_set_size(s32, s32);
    s32 currentSize;
    s32 alignMask;
    s32 blockOffset;
    u32 newSize;

    currentSize = fs_region_get_size();
    if (currentSize == 0) {
        return 0;
    }
    alignMask = ~(alignment - 1);
    blockOffset = alignMask & ((currentSize + alignment) - 1);
    currentSize = blockOffset + amount;
    newSize = alignMask & ((currentSize + alignment) - 1);
    if (newSize > fs_region_get_base(region)) {
        return 0;
    }
    fs_region_set_size(region, newSize);
    return blockOffset;
}

/* Links `block` onto the head of a region-heap block list: its NEXT slot remembers
 * the head-pointer slot, its PREV slot is cleared, and the old head slot is patched
 * to point at the block. Returns the block.  No other function in the game shares
 * this execution (cluster_bomb_effect_slot_03 has a similar load/store shape but
 * clears effect slots instead). */
void *region_heap_block_push_head(void **headSlot, void *block) {
    M2C_FIELD(block, void ***, REGION_HEAP_BLOCK_NEXT) = headSlot;
    M2C_FIELD(block, s32 *, REGION_HEAP_BLOCK_PREV) = 0;
    if (headSlot != NULL) {
        *headSlot = block;
    }
    return block;
}

/* Unlink `block` from a region heap's doubly linked block list (used for both the
 * free and used lists) and return the list head, which changes only if the block
 * was the head.  NOTE (same execution): no byte-identical twin; thread_remove_held_mutex,
 * heap_unlink_node and free_list_pop_head do similar unlinks on other list layouts. */
void **region_heap_block_unlink(void **listHead, void *block) {
    void **next;
    void *prev;

    next = M2C_FIELD(block, void ***, REGION_HEAP_BLOCK_NEXT);
    if (next != NULL) {
        *next = M2C_FIELD(block, void **, REGION_HEAP_BLOCK_PREV);
    }
    prev = M2C_FIELD(block, void **, REGION_HEAP_BLOCK_PREV);
    if (prev == NULL) {
        return M2C_FIELD(block, void ***, REGION_HEAP_BLOCK_NEXT);
    }
    M2C_FIELD(prev, void ***, REGION_HEAP_BLOCK_NEXT) = (void **)M2C_FIELD(block, void ***, REGION_HEAP_BLOCK_NEXT);
    return listHead;
}

/* Inserts a freed block into an item's address-ordered free list (head at
 * item+REGION_HEAP_FREE_HEAD), linking it through the block's prev/next fields
 * and merging it with the immediately adjacent free block on either side.
 * Returns the possibly-new list head.  Only region_heap_free calls this; no
 * other function in the game shares this execution.
 */
void *free_list_insert_coalesce(void *head, void *block) {
    void *prev;
    void *next;
    u32 size;
    next = head;
    prev = NULL;
    if (next != NULL) {
        do {
            if ((u8 *)block <= (u8 *)next)
                break;
            prev = next;
            next = *(void **)((u8 *)next + REGION_HEAP_BLOCK_NEXT);
        } while (next != NULL);
    }
    *(void **)((u8 *)block + REGION_HEAP_BLOCK_PREV) = prev;
    *(void **)((u8 *)block + REGION_HEAP_BLOCK_NEXT) = next;
    if (next != NULL) {
        *(void **)((u8 *)next + REGION_HEAP_BLOCK_PREV) = block;
        size = *(u32 *)((u8 *)block + REGION_HEAP_BLOCK_SIZE);
        if ((u8 *)block + size == (u8 *)next) {
            *(u32 *)((u8 *)block + REGION_HEAP_BLOCK_SIZE) = size + *(u32 *)((u8 *)next + REGION_HEAP_BLOCK_SIZE);
            next = *(void **)((u8 *)next + REGION_HEAP_BLOCK_NEXT);
            *(void **)((u8 *)block + REGION_HEAP_BLOCK_NEXT) = next;
            if (next != NULL)
                *(void **)((u8 *)next + REGION_HEAP_BLOCK_PREV) = block;
        }
    }
    if (prev != NULL) {
        *(void **)((u8 *)prev + REGION_HEAP_BLOCK_NEXT) = block;
        if ((u8 *)prev + *(u32 *)((u8 *)prev + REGION_HEAP_BLOCK_SIZE) != (u8 *)block)
            return head;
        *(u32 *)((u8 *)prev + REGION_HEAP_BLOCK_SIZE) += *(u32 *)((u8 *)block + REGION_HEAP_BLOCK_SIZE);
        *(void **)((u8 *)prev + REGION_HEAP_BLOCK_NEXT) = next;
        if (next != NULL)
            *(void **)((u8 *)next + REGION_HEAP_BLOCK_PREV) = prev;
        return head;
    }
    return block;
}

/* Allocates from a region heap's per-item free list: rounds the request up to a
 * 32-byte block, takes the first free block that fits, and either hands out the
 * whole block or splits off a large enough remainder.  The block is pushed onto
 * the item's used list; the pointer past its 32-byte header is returned.  IRQs
 * are disabled throughout.  No other allocator here shares this block layout.
 */
void *region_heap_alloc(s32 region, s32 itemIndex, s32 size) {
    s32 fs_irq_disable(void);
    void fs_irq_restore(s32);
    extern void **g_region_heaps[];
    u8 *item;
    u8 *block;
    s32 cookie;

    void **entry;
    void *head;
    u32 remain;
    u8 *next;
    cookie = fs_irq_disable();
    entry = g_region_heaps[region];
    if (entry == NULL) {
        fs_irq_restore(cookie);
        return NULL;
    }
    if (itemIndex < 0)
        itemIndex = (s32)entry[0];
    item = (u8 *)entry[4] + itemIndex * REGION_HEAP_ITEM_SIZE;
    head = *(void **)(item + REGION_HEAP_FREE_HEAD);
    block = head;
    size = (size + 63) & ~31;            /* round the request to a 32-byte block */
    if (block != NULL) {
        do {
            if (size <= *(s32 *)(block + REGION_HEAP_BLOCK_SIZE))
                break;
            block = *(u8 **)(block + REGION_HEAP_BLOCK_NEXT);
        } while (block != NULL);
    }
    if (block == NULL) {
        fs_irq_restore(cookie);
        return NULL;
    }
    remain = *(u32 *)(block + REGION_HEAP_BLOCK_SIZE) - size;
    if (remain < REGION_HEAP_MIN_SPLIT) {
        *(void ***)(item + REGION_HEAP_FREE_HEAD) = region_heap_block_unlink(head, block);
    } else {
        *(s32 *)(block + REGION_HEAP_BLOCK_SIZE) = size;
        next = block + size;
        *(u32 *)(next + REGION_HEAP_BLOCK_SIZE) = remain;
        *(void **)next = *(void **)block;
        *(void **)(next + REGION_HEAP_BLOCK_NEXT) = *(void **)(block + REGION_HEAP_BLOCK_NEXT);
        if (*(void **)(next + REGION_HEAP_BLOCK_NEXT) != NULL)
            **(void ***)(next + REGION_HEAP_BLOCK_NEXT) = next;
        if (*(void **)next != NULL)
            *(void **)((u8 *)*(void **)next + REGION_HEAP_BLOCK_NEXT) = next;
        else
            *(void **)(item + REGION_HEAP_FREE_HEAD) = next;
    }
    *(void **)(item + REGION_HEAP_USED_HEAD) = region_heap_block_push_head(*(void ***)(item + REGION_HEAP_USED_HEAD), block);
    fs_irq_restore(cookie);
    return block + REGION_HEAP_BLOCK_HEADER;
}

/* Frees a region-heap allocation: with IRQs disabled, resolve the item index (a
 * negative one means the descriptor's default), unlink the header block from the
 * item's used list and reinsert it into its address-ordered free list, coalescing
 * with adjacent free blocks. NOTE (same execution): region_heap_alloc is the
 * reverse counterpart on the same descriptor/item/block layout and IRQ guard, but
 * no function performs this used-to-free-list transfer with the same body. */
void region_heap_free(s32 region, s32 itemIndex, s32 userPtr) {
    void **region_heap_block_unlink(void **, void *);
    s32 fs_irq_disable(void);
    void *free_list_insert_coalesce(void *, void *);
    void fs_irq_restore(s32);
    extern void **g_region_heaps[];
    u8 *item;
    register void **entry;
    s32 irqCookie;
    register s32 resolvedIndex;
    register u8 *block;

    resolvedIndex = itemIndex;
    irqCookie = fs_irq_disable();
    entry = g_region_heaps[region];
    if (0 > resolvedIndex) {
        resolvedIndex = (s32)entry[0];
    }
    item = (u8 *)entry[4] + resolvedIndex * REGION_HEAP_ITEM_SIZE;
    block = (u8 *)userPtr - REGION_HEAP_BLOCK_HEADER;
    *(void ***)(item + REGION_HEAP_USED_HEAD) = region_heap_block_unlink(*(void ***)(item + REGION_HEAP_USED_HEAD), block);
    *(void **)(item + REGION_HEAP_FREE_HEAD) = free_list_insert_coalesce(*(void **)(item + REGION_HEAP_FREE_HEAD), block);
    fs_irq_restore(irqCookie);
}

#pragma asm_intrinsic(__mrc)
#pragma force_inline __mrc
extern int __mrc(int coproc, int opcode1, int Rd, int CRn, int CRm, int opcode2);
s32 get_dtcm_base(s32 arg0) {
    M2C_ERROR(/* unknown instruction: mrc p15, 0, $r0, c9, c1, 0 */);
    return arg0 & 4294963200U;
}

void func_0210f210(void) {
    M2C_ERROR(/* unknown instruction: mcr p15, 0, $r0, c6, c1, 0 */);
}

void func_0210f218(void) {

}

/* Install the low-level IRQ/FIQ dispatcher in the two system vector slots. A
 * handler already in the primary slot whose address lies in RAM is preserved in
 * the hook state so the dispatcher can chain to it; otherwise the dispatcher is
 * written into both slots and the state's counter is cleared. No other function
 * in the game shares this execution. */
void install_irq_dispatcher_hook(void) {
    extern IrqHookState g_irq_hook_state;
    void irq_dispatcher_hook(void);
    extern char g_dtcm_vector_base[];

    u32 currentHandler = *(u32 *)IRQ_HOOK_VECTOR_SLOT;
    if (currentHandler >= IRQ_HOOK_HANDLER_LO && currentHandler < IRQ_HOOK_HANDLER_HI) {
        g_irq_hook_state.chainedHandler = currentHandler;
    } else {
        g_irq_hook_state.chainedHandler = 0;
    }
    if (g_irq_hook_state.chainedHandler == 0) {
        *(void **)IRQ_HOOK_VECTOR_SLOT = (void *)irq_dispatcher_hook;
        *(void **)&g_dtcm_vector_base[IRQ_HOOK_DTCM_OFF] = (void *)irq_dispatcher_hook;
    }
    g_irq_hook_state.counter = 0;
}

void func_0210f314(void) {
    void func_0210f328(void);
    void func_0210f3b8(void);
    func_0210f328();
    func_0210f3b8();
}

/* Sets the bit for `line` in the software timer IRQ-enable mask; timer0_init
 * uses it for line 0 and timer_event_queue_init for line 1.
 * NOTE (same execution): no byte-identical twin; other IRQ-enable helpers set
 * their bits in different mask registers/state words. */
void timer_irq_line_enable(s32 line) {
    extern u16 g_timer_irq_line_mask;
    g_timer_irq_line_mask |= 1 << line;
}

/* One-time arm of timer 0 as the free-running 16-bit tick clock: zero the
 * overflow count and pending alarm, reset and restart TM0 with its IRQ enabled
 * on line 3, install and acknowledge its ISR, and flag the line enabled.  No
 * other function in the game shares this execution. */
void timer0_init(void) {
    void timer_irq_line_enable(s32);
    void install_irq_handlers(s32, void *, s32);
    void acknowledge_irq_flags(s32);
    extern u16 g_timer_state;
    extern void timer0_irq_handler(void);

    if (g_timer_state == 0) {
        g_timer_state = 1;
        timer_irq_line_enable(0);
        M2C_FIELD(&g_timer_state, s32 *, TIMER_STATE_OVERFLOW_OFF) = 0;
        M2C_FIELD(&g_timer_state, s32 *, TIMER_STATE_OVERFLOW_HI) = 0;
        *(volatile u16 *)TIMER0_CONTROL_REG = 0;
        *(volatile u16 *)TIMER0_DATA_REG = 0;
        *(volatile u16 *)TIMER0_CONTROL_REG = TIMER_ALARM_CONTROL;
        install_irq_handlers(TIMER0_IRQ_FLAG, timer0_irq_handler, TIMER_ALARM_CONTROL);
        acknowledge_irq_flags(TIMER0_IRQ_FLAG);
        M2C_FIELD(&g_timer_state, s32 *, TIMER_STATE_ALARM_OFF) = 0;
    }
}

/* Returns whether timer 0 has been armed: the 16-bit `initialized` flag (offset 0
 * of Timer0State) in g_timer_state, set once by timer0_init and tested by callers
 * before touching the timer IRQ line.  NOTE (same execution):
 * msg_comm_get_session_id and get_spendable_points have the same
 * load-a-u16-state-field-and-return shape. */
u16 timer0_is_initialized(void) {
    extern u16 g_timer_state;
    return g_timer_state;
}

/* Timer-0 ISR: bump the 64-bit overflow counter in g_timer_state (the upper 48
 * bits of the tick clock); if a timer-1 alarm re-arm is pending, stop/reset/
 * restart TM0 and clear the pending flag, then re-install this handler in slot 0.
 * NOTE (same execution): the TM0 stop/reset/restart (control=0, data=0,
 * control=TIMER_ALARM_CONTROL) is the same register sequence timer0_init uses. */
void timer0_irq_handler(void) {
    void timer_irq_handler_slot_set(s32, void (*)(void), s32);
    extern u16 g_timer_state;
    u8 *timerState;
    u64 overflowCount;
    timerState = (u8 *)(&g_timer_state);
    overflowCount = (*((u64 *)(timerState + TIMER_STATE_OVERFLOW_OFF))) + 1;
    *((u64 *)(((u8 *)(&g_timer_state)) + TIMER_STATE_OVERFLOW_OFF)) = overflowCount;
    if ((*((s32 *)(((u8 *)(&g_timer_state)) + TIMER_STATE_ALARM_OFF))) != 0) {
        *((volatile u16 *)TIMER0_CONTROL_REG) = 0;
        *((volatile u16 *)TIMER0_DATA_REG) = 0;
        *((volatile u16 *)TIMER0_CONTROL_REG) = TIMER_ALARM_CONTROL;
        *((s32 *)(((u8 *)(&g_timer_state)) + TIMER_STATE_ALARM_OFF)) = 0;
    }
    timer_irq_handler_slot_set(0, timer0_irq_handler, 0);
}

/* Returns the 64-bit free-running tick clock: timer 0's live 16-bit count in
 * the low half and the overflow count kept in g_timer_state in the high 48 bits.
 * IRQs are masked while sampling so a pending timer-0 overflow cannot be lost.
 * No other function in the game shares this execution. */
u64 timer_get_time(void) {
    s32 fs_irq_disable(void);
    void fs_irq_restore(s32);
    extern u16 g_timer_state;
    volatile u16 counterLow;
    volatile u64 overflowCount;
    s32 irqState = fs_irq_disable();
    counterLow = *(volatile u16 *)TIMER0_DATA_REG;
    overflowCount = *(volatile u64 *)((u8 *)&g_timer_state + TIMER_STATE_OVERFLOW_OFF) & TIMER_TICK_COUNT_MASK;
    if ((*(volatile u32 *)TIMER_IRQ_FLAGS_REG & TIMER0_IRQ_FLAG) && !(counterLow & TIMER0_COUNT_HIGH_BIT)) {
        overflowCount++;
    }
    fs_irq_restore(irqState);
    return (overflowCount << 16) | counterLow;
}

#pragma push
#pragma scheduling off
/* Arms the timer-1 alarm for the earliest queued event: stop the timer, load
 * the remaining tick count into TM1CNT_L (a near-immediate reload when the
 * deadline has already passed, zero when it lies beyond one 16-bit period),
 * install the timer-1 IRQ thunk in its handler slot and acknowledge the line.
 * The thunk timer1_irq_thunk has the same execution as timer_sched_dispatch,
 * the handler it vectors to. */
s32 timer_arm_alarm(void *event) {
    u64 timer_get_time(void);
    void timer_irq_handler_slot_set(s32, void (*)(void), s32);
    void acknowledge_irq_flags(s32);
    s32 timer1_irq_thunk(s32);
    u64 now, deadline;
    u16 val;
    now = timer_get_time();
    *(volatile u16 *)TIMER1_CONTROL_REG = 0;
    deadline = *(u64 *)((u8 *)event + TIMER_EVENT_DEADLINE_OFF) - now;
    timer_irq_handler_slot_set(1, (void (*)(void))timer1_irq_thunk, 0);
    if ((s64)deadline < 0) {
        val = TIMER1_MIN_RELOAD;
        goto done;
    }
    if ((s64)deadline < TIMER_ALARM_WRAP_TICKS) {
        val = (u16)(~(u32)deadline);
        goto done;
    }
    val = 0;
done:
    *(volatile u16 *)TIMER1_DATA_REG = val;
    *(volatile u16 *)TIMER1_CONTROL_REG = TIMER_ALARM_CONTROL;
    acknowledge_irq_flags(TIMER1_IRQ_LINE);
}
#pragma pop
void timer_event_queue_init(void) {
    void timer_irq_line_enable(s32 line);
    M2C_UNK irq_disable_lines(M2C_UNK);
    extern Unk021665a8 g_timer_event_queue;

    /* One-time boot setup of the timer event scheduler: set the enabled guard,
     * record timer 1's line as enabled in the software mask, clear the event
     * list head/tail, and mask timer 1's IE line. NOTE (same execution):
     * irq_state_block_init uses the same guard/set/clear/IRQ-mask shape, but
     * touches a different state block and IRQ line. */
    if (g_timer_event_queue.unk0 != 0) {
        return;
    }
    g_timer_event_queue.unk0 = 1;
    timer_irq_line_enable(1);
    g_timer_event_queue.unk4 = 0;
    g_timer_event_queue.unk8 = 0;
    irq_disable_lines(TIMER1_IRQ_LINE);
}

/* Clear a timer event before it is armed: zero the callback word (which doubles
 * as the queued/idle flag) and the field at +8.
 * NOTE (same execution): the movie-transfer one-shot timer setup in
 * main_0202778C.c clears the same two event words before arming its event. */
void timer_event_init(TimerEvent *event) {
    M2C_FIELD(event, s32 *, TIMER_EVENT_CALLBACK_OFF) = 0;
    M2C_FIELD(event, s32 *, 8) = 0;
}

#pragma push
#pragma scheduling off
 /* Same execution as the original (96.5%): all calls, stores, comparisons and control
  * flow are identical; only MWCC's register coloring differs (period halves r3/r4
  * here vs r0/r3 there, umull/mla result regs, and the g_timer_event_queue base r1/r12
  * here vs r0/r5 there). */
M2C_UNK timer_sched_insert(void *arg0, u64 arg1) {
u64 timer_get_time(void);
M2C_UNK timer_arm_alarm(void *);
u64 msl_ll_div(u64, u64);
extern Unk021665a8 g_timer_event_queue;
u64 period;
u64 time;
u64 now;
void *p;
time=arg1;
if(M2C_FIELD(arg0,u64 *,28)!=0) {
now=timer_get_time();
time=M2C_FIELD(arg0,u64 *,36);
if(time<now) {
period=M2C_FIELD(arg0,u64 *,28);
time+=(msl_ll_div(now-time,period)+1)*period;
}
}
M2C_FIELD(arg0,u64 *,12)=time;
for(p=(void *)g_timer_event_queue.unk4;p;p=M2C_FIELD(p,void **,24)) {
if((s64)(time-M2C_FIELD(p,u64 *,12))<0) {
M2C_FIELD(arg0,void **,20)=M2C_FIELD(p,void **,20);
M2C_FIELD(p,void **,20)=arg0;
M2C_FIELD(arg0,void **,24)=p;
if(M2C_FIELD(arg0,void **,20)) M2C_FIELD(M2C_FIELD(arg0,void **,20),void **,24)=arg0;
else { g_timer_event_queue.unk4=(s32)arg0;timer_arm_alarm(arg0); }
return;
}
}
M2C_FIELD(arg0,void **,24)=0;
p=(void *)g_timer_event_queue.unk8;
g_timer_event_queue.unk8=(s32)arg0;
M2C_FIELD(arg0,void **,20)=p;
if(p) M2C_FIELD(p,void **,24)=arg0;
else {g_timer_event_queue.unk8=(s32)arg0;g_timer_event_queue.unk4=(s32)arg0;timer_arm_alarm(arg0);}
return;
}
#pragma pop
void timer_sched_start(void *event, u64 delay, void *callback, void *callbackArg) {
    u64 timer_get_time(void);
    M2C_UNK timer_sched_insert();
    s32 fs_irq_disable(void);
    void fs_irq_restore(s32);
    M2C_UNK fatal_halt(void);
    s32 irqState;
    u64 deadline;

    /* Arm an idle timer event to fire after a relative delay: a NULL or already
       queued event is a fatal halt, otherwise mask IRQs, clear its repeat period,
       store the callback and argument, and insert it at now + delay into the
       deadline-ordered queue. NOTE (same execution): timer_sched_start_at runs the
       same validate/mask/store/insert skeleton but takes an absolute deadline and
       period directly instead of deriving the deadline from timer_get_time(). */
    if (event == NULL || *(s32 *)event != 0)
        fatal_halt();
    irqState = fs_irq_disable();
    *(u64 *)((u8 *)event + TIMER_EVENT_PERIOD_OFF) = 0;
    *(void *volatile *)event = callback;
    *(void **)((u8 *)event + TIMER_EVENT_ARG_OFF) = *(void *volatile *)&callbackArg;
    deadline = delay + timer_get_time();
    timer_sched_insert(event, (s32)deadline, (s32)(deadline >> 32));
    fs_irq_restore(irqState);
}

/* timer_sched_start_at: arm an idle timer event at an absolute timer-0 deadline
 * with an optional repeat period, its callback and callback argument, then insert
 * it into the deadline-ordered queue with IRQs masked; a NULL or already queued
 * event halts the system. NOTE (same execution): timer_sched_start runs the same
 * validate/mask/store/insert skeleton but derives its deadline from a relative
 * delay via timer_get_time(), while this one takes the deadline and period
 * directly; both share fatal_halt as the fatal-halt path. */
void timer_sched_start_at(void *event, u64 deadline, u64 period, void *callback, void *callbackArg) {
    M2C_UNK timer_sched_insert();
    s32 fs_irq_disable(void);
    void fs_irq_restore(s32);
    M2C_UNK fatal_halt(void);
    s32 cookie;

    if (event == NULL || *(s32 *)event != 0) {
        fatal_halt();
    }
    cookie = fs_irq_disable();
    *(u64 *)((u8 *)event + TIMER_EVENT_PERIOD_OFF) = period;
    *(u64 *)((u8 *)event + TIMER_EVENT_LAST_OFF) = deadline;
    *(void **)((u8 *)event + TIMER_EVENT_CALLBACK_OFF) = callback;
    *(void **)((u8 *)event + TIMER_EVENT_ARG_OFF) = callbackArg;
    timer_sched_insert(event, 0, 0);
    fs_irq_restore(cookie);
}

/* Cancels a scheduled timer event: unlinks it from the deadline-ordered queue
 * (unk4 = head, unk8 = tail), re-arms the timer-1 alarm if it was the head, and
 * clears its callback and period so the slot is idle again.  IRQs are masked
 * throughout.  No other function in the game shares this execution. */
void timer_sched_remove(TimerEvent *event) {
    s32 timer_arm_alarm(void *event);
    extern Unk021665a8 g_timer_event_queue;
    s32 cookie;
    TimerEvent *next;

    cookie = fs_irq_disable();
    if (event->callback == NULL) {
        fs_irq_restore(cookie);
        return;
    }
    next = event->next;
    if (next == NULL) {
        g_timer_event_queue.unk8 = (s32)event->prev;
    } else {
        next->prev = event->prev;
    }
    if (event->prev != NULL) {
        event->prev->next = next;
    } else {
        g_timer_event_queue.unk4 = (s32)next;
        if (next != NULL) {
            timer_arm_alarm(next);
        }
    }
    event->callback = NULL;
    *(s32 *)((u8 *)event + TIMER_EVENT_PERIOD_OFF) = 0;
    *(s32 *)((u8 *)event + TIMER_EVENT_PERIOD_OFF + 4) = 0;
    fs_irq_restore(cookie);
}

s32 timer1_irq_thunk(s32 arg0) {
    void timer_sched_dispatch(void);
    timer_sched_dispatch();
    return arg0;
}

void timer_sched_dispatch(void) {
    /* Timer 1 IRQ handler: stop the alarm, mask its line and flag it served,
     * then fire every event whose deadline has passed (invoking its callback
     * and requeueing repeating events) before re-arming for the next one.
     * Same execution as timer1_irq_thunk, the assembly thunk that vectors here. */
    u64 timer_get_time(void);
    M2C_UNK timer_arm_alarm();
    M2C_UNK timer_sched_insert();
    extern Unk021665a8 g_timer_event_queue;   /* unk4 = head, unk8 = tail */
    extern M2C_UNK g_irq_vectors;
    void *event;
    void (*cb)(s32);
    u64 now;
    *(volatile u16 *)TIMER1_CONTROL_REG = 0;
    irq_disable_lines(TIMER1_IRQ_LINE);
    M2C_FIELD(&g_irq_vectors, u32 *, OS_IRQ_FLAGS_OFF) |= OS_IRQ_TIMER_BIT;
    now = timer_get_time();
    event = (void *)g_timer_event_queue.unk4;
    if (!event)
        return;
    if (now < M2C_FIELD(event, u64 *, TIMER_EVENT_DEADLINE_OFF)) {
        timer_arm_alarm(event);
        return;
    }
    g_timer_event_queue.unk4 = M2C_FIELD(event, s32 *, TIMER_EVENT_NEXT_OFF);
    if (!g_timer_event_queue.unk4)
        g_timer_event_queue.unk8 = 0;
    else
        M2C_FIELD(g_timer_event_queue.unk4, s32 *, TIMER_EVENT_PREV_OFF) = 0;
    cb = M2C_FIELD(event, void (**)(s32), TIMER_EVENT_CALLBACK_OFF);
    if (M2C_FIELD(event, u64 *, TIMER_EVENT_PERIOD_OFF) == 0)
        M2C_FIELD(event, s32 *, TIMER_EVENT_CALLBACK_OFF) = 0;
    if (cb)
        cb(M2C_FIELD(event, s32 *, TIMER_EVENT_ARG_OFF));
    if (M2C_FIELD(event, u64 *, TIMER_EVENT_PERIOD_OFF) != 0) {
        M2C_FIELD(event, void (**)(s32), TIMER_EVENT_CALLBACK_OFF) = cb;
        timer_sched_insert(event, 0, 0);
    }
    event = (void *)g_timer_event_queue.unk4;
    if (event)
        timer_arm_alarm(event);
}

void irq_state_block_init(void) {
    M2C_UNK irq_disable_lines(M2C_UNK);
    extern IrqStateBlock g_irq_state_block;
    /* One-time boot setup of the 20-byte IRQ state block: set the guard, clear
     * slots +12/+16, mask the VCounter IRQ line (IE bit 2), then clear +8/+4.
     * NOTE (same execution): timer_event_queue_init follows the same guard/set/clear/mask
     * pattern for the timer event queue, but touches different fields and line. */
    if (g_irq_state_block.initialized != 0) {
        return;
    }
    g_irq_state_block.initialized = 1U;
    g_irq_state_block.unkC = 0;
    g_irq_state_block.unk10 = 0;
    irq_disable_lines(OS_IRQ_VCOUNT_BIT);
    g_irq_state_block.unk8 = 0;
    g_irq_state_block.unk4 = 0;
}

s32 cpu_irq_disabled_flag(void) {
    return M2C_ERROR(/* unknown instruction: mrs $r0, cpsr */) & 128;
}

s32 msl_get_cpu_mode(void) {
    return M2C_ERROR(/* unknown instruction: mrs $r0, cpsr */) & 31;
}

unsigned int busy_wait_cycles(unsigned int arg0) {
    do {
        arg0 -= 4;
    } while ((int)arg0 >= 0);
    return arg0;
}

/* Waits for the next VBlank: yield one BIOS WaitByLoop cycle, then clear any
 * already-pending line-0 flag and sleep until the VBlank IRQ arrives.
 * NOTE (same execution): no byte-identical twin; other IRQ waits share the
 * wait_for_irq_flags helper but wait on different line flags. */
void wait_for_vblank(void) {
    void WaitByLoop(u32 loops);
    void wait_for_irq_flags(s32 clearPending, u32 irqFlags);

    WaitByLoop(1);
    wait_for_irq_flags(TRUE, OS_IRQ_VBLANK_BIT);
}

/* One-time boot setup of the IPC channel-12 handshake: acknowledge the FIFO,
 * spin until channel 12 is ready, then install its ack callback.
 * NOTE (same execution): no other function sets up this handshake channel;
 * ipc_handshake_ack_handler is the matching single-tag acknowledgement. */
void ipc_channel_handshake_init(void) {
    M2C_UNK ipc_fifo_init_thunk();
    M2C_UNK ipc_fifo_set_channel_handler(M2C_UNK, M2C_UNK *);
    s32 ipc_fifo_channel_ready(M2C_UNK, M2C_UNK);
    extern M2C_UNK g_ipc_handshake_state;
    extern M2C_UNK ipc_handshake_ack_handler;
    if (M2C_FIELD(&g_ipc_handshake_state, u16 *, IPC_HANDSHAKE_INIT_GUARD) != 0) {
        return;
    }
    M2C_FIELD(&g_ipc_handshake_state, u16 *, IPC_HANDSHAKE_INIT_GUARD) = 1U;
    ipc_fifo_init_thunk();
    do {

    } while (ipc_fifo_channel_ready(IPC_CHANNEL_HANDSHAKE, 1) == 0);
    ipc_fifo_set_channel_handler(IPC_CHANNEL_HANDSHAKE, &ipc_handshake_ack_handler);
}

void func_0210fb94(s32 channel, s32 message) {
    M2C_UNK fatal_halt();
    extern M2C_UNK g_ipc_handshake_state;

    /* IPC channel-12 handshake ack callback: accept only a FIFO message whose
     * 7-bit handshake tag (bits 8..14) equals IPC_HANDSHAKE_ACK_TAG and set the
     * ack flag; any other tag halts the system.  NOTE (same execution):
     * card_fs_handshake_handler is the matching single-tag ack handler on the
     * card/FS channel (same guard/flag/set/halt shape, but a 6-bit tag in
     * bits 0..5). */
    if (IPC_HANDSHAKE_MSG_TAG(message) == IPC_HANDSHAKE_ACK_TAG) {
        M2C_FIELD(&g_ipc_handshake_state, u16 *, IPC_HANDSHAKE_ACK_FLAG) = 1;
        return;
    }
    fatal_halt();
}

/* Copies the console's firmware-mirrored 6-byte MAC address into out.
 * NOTE (same execution): no byte-identical twin is known; the other six-byte MAC
 * consumers (MsgComm_ComputeScanValue / MsgComm_ComputeTransferValue) call this
 * same copier but fold the bytes into console-dependent values. */
void copy_console_mac_address(M2C_UNK out) {
    M2C_UNK msl_memcpy(s32, M2C_UNK, M2C_UNK);
    msl_memcpy(CONSOLE_MAC_ADDR, out, CONSOLE_MAC_BYTES);
}

/* Reads the mirrored firmware user-settings block into an 84-byte runtime record:
 * the 3-bit language code, the low flag nibble, two flag bytes, the 20-byte UTF-16
 * nickname and the 52-byte data blob are copied out, and the bytes at +26/+80 are
 * widened to s16. Both func_021104dc calls are the same MI_CpuCopy16 execution;
 * find_similar found no whole-function twin of this reader. */
void firmware_user_settings_read(void *out) {
    struct FwLanguageField {
        u16 code : 3;
        u16 rest : 13;
    };
    struct FwFlagNibble {
        u8 code : 4;
        u8 rest : 4;
    };
    M2C_UNK func_021104dc(void *, void *, M2C_UNK);
    u8 *p = (u8 *)FW_USER_DATA_BASE;

    *(s8 *)out = (s8)((struct FwLanguageField *)(p + FW_USER_LANGUAGE))->code;
    *(s8 *)((u8 *)out + 1) = (s8)((struct FwFlagNibble *)(p + FW_USER_FLAGS))->code;
    *(u8 *)((u8 *)out + 2) = *(u8 *)(p + FW_USER_FLAG_A);
    *(u8 *)((u8 *)out + 3) = *(u8 *)(p + FW_USER_FLAG_B);
    *(s16 *)((u8 *)out + 26) = (s16) * (u8 *)(p + FW_USER_BYTE_26);
    *(s16 *)((u8 *)out + 82) = (s16) * (u8 *)(p + FW_USER_BYTE_80);
    func_021104dc(p + FW_USER_NICKNAME, (u8 *)out + 4, 20);
    func_021104dc(p + FW_USER_BLOB_28, (u8 *)out + 28, 52);
    *(s16 *)((u8 *)out + FW_SETTINGS_ZERO_18) = 0;
    *(s16 *)((u8 *)out + FW_SETTINGS_ZERO_50) = 0;
}

s32 func_0210fc68(M2C_UNK arg0) {
    return CLZ(arg0);
}

/* Clears all VRAM bank-ownership bookkeeping at system init: zeroes the global
 * occupied-bank mask and every entry of the nine-slot owner-tag table.
 * NOTE (same execution): vram_region_release_owned_banks clears individual
 * owner tags and mask bits in this same mask/tag table when a client frees banks. */
void vram_region_owner_reset(void) {
    extern s32 g_vram_region_owner_mask;
    extern u16 g_vram_region_owner_tags[VRAM_BANK_SLOT_COUNT];
    s32 bankIndex;

    g_vram_region_owner_mask = 0;
    for (bankIndex = 0; bankIndex < VRAM_BANK_SLOT_COUNT; bankIndex++) {
        g_vram_region_owner_tags[bankIndex] = 0;
    }
}

/* Releases the VRAM bank regions in bankMask whose recorded owner is ownerTag:
 * under an IRQ-disabled critical section, walk the set bits of the requested
 * nine-bank mask (highest first via CLZ) and, for each bank whose owner tag
 * matches, clear that tag and its bit in the global owner mask.
 * NOTE (same execution): the caller disable_vram_banks_masked walks the same
 * nine-bank map to clear the VRAMCNT bytes; vram_region_owner_reset resets this same
 * owner mask / tag table at init. */
void vram_region_release_owned_banks(s32 bankMask, s32 ownerTag) {
    s32 fs_irq_disable();
    M2C_UNK fs_irq_restore(s32);
    s32 count_leading_zeros(s32);
    extern s32 g_vram_region_owner_mask;
    extern u16 g_vram_region_owner_tags[];
    s32 pendingMask;
    s32 bankIndex;
    s32 irqCookie;
    irqCookie = fs_irq_disable();
    pendingMask = bankMask & g_vram_region_owner_mask & VRAM_BANK_SLOT_MASK;
    for (;;) {
        bankIndex = 31 - count_leading_zeros(pendingMask);
        if (bankIndex < 0) {
            break;
        }
        pendingMask &= ~(1 << bankIndex);
        if (ownerTag == g_vram_region_owner_tags[bankIndex]) {
            g_vram_region_owner_tags[bankIndex] = 0;
            g_vram_region_owner_mask &= ~(1 << bankIndex);
        }
    }
    fs_irq_restore(irqCookie);
}

/* Fatal halt: mask all maskable IRQs and then park the CPU in CP15 wait-for-
 * interrupt forever; with the I bit set no IRQ can wake the core, so this
 * never returns (its s32 return is unreachable).
 * NOTE (same execution): fs_idle_worker_main runs the same endless WFI loop,
 * but enables IRQs once before it instead of masking them on every pass. */
s32 fatal_halt(void) {
    s32 cpu_wait_for_interrupt(void);
    s32 fs_irq_disable(void);
    for (;;) {
        fs_irq_disable();
        cpu_wait_for_interrupt();
    }
}

s32 cpu_wait_for_interrupt(void) {
    M2C_ERROR(/* unknown instruction: mcr p15, 0, $r0, c7, c0, 4 */);
    return 0;
}
