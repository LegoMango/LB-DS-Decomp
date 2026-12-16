/* 43 functions from 0x02110D3C to 0x02111CD4 (main), found by ds-decomp. */
#include "common.h"

extern M2C_UNK g_sound_cmd_queue;
extern M2C_UNK g_sound_cmd_node_pool;
extern M2C_UNK data_02166644;

/* g_sound_cmd_queue queue header: head@0, wait@4, tail@16, index@20, count@28 */
typedef struct queue_02110f24 {
    M2C_UNK head;
    s32 wait;
    M2C_UNK unk08;
    M2C_UNK unk0c;
    M2C_UNK tail;
    s32 index;
    M2C_UNK unk18;
    s32 count;
} queue_02110f24;

/* Enqueue sound command 23 with the HUD's clamped 0..127 numeric value; the other
 * three command words are zero.  Called from hud_set_value through the hud_set_value_thunk tail-call thunk.
 * NOTE (same execution): sound_cmd_stop_channel, sound_cmd_set_channel_level and the
 * other one-line sound_cmd_enqueue wrappers run this same body; only the id differs. */
void sound_cmd_set_hud_value(M2C_UNK hudValue) {
    M2C_UNK sound_cmd_enqueue(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    /* Forward the HUD's numeric readout (clamped to 0..127) in sound command 23;
     * the trailing command words are zero.
     * NOTE (same execution): sound_cmd_stop_channel, sound_cmd_set_channel_level and
     * the other one-line sound_cmd_enqueue wrappers run this same body; only the
     * command id differs. */
    sound_cmd_enqueue(SOUND_CMD_SET_HUD_VALUE, hudValue, 0, 0, 0);
}

/* Enqueue sound command SOUND_CMD_ENV_STOP, the final IPC command sent when a
 * mode-1 sound environment is stopped.  All four parameter words are forwarded
 * unchanged (the sole caller passes zero for each).
 * NOTE (same execution): this is the one-line sound_cmd_enqueue wrapper shared
 * with sound_cmd_start_voice, sound_cmd_stream_start and the other command
 * wrappers here; only the command id differs. */
void sound_cmd_env_stop(M2C_UNK unused0, M2C_UNK unused1, M2C_UNK unused2, s32 unused3) {
    sound_cmd_enqueue(SOUND_CMD_ENV_STOP, unused0, unused1, unused2, unused3);
}

/* Enqueue sound command 6: forward the channel index, sub-mode selector, value and
 * word count to sound_cmd_enqueue unchanged.  The callers are
 * sound_cmd_push_channel_volume (mode 6, two words) and sound_cmd_set_channel_notify (mode 4, one
 * word).  NOTE (same execution): this is the same one-line sound_cmd_enqueue wrapper
 * as sound_cmd_start_voice, sound_cmd_stream_start and the other command wrappers;
 * only the command id differs. */
void sound_cmd_mixer_channel_write(M2C_UNK channel, M2C_UNK subMode, M2C_UNK value, s32 wordCount) {
    sound_cmd_enqueue(SOUND_CMD_MIXER_CHANNEL_WRITE, channel, subMode, value, wordCount);
}

/* Enqueue a sound command: allocate a command node (with reclaim/blocking enabled),
 * stamp its command id and four parameter words, then append it to the queued list.
 * Nothing is queued if no free node can be obtained.
 * NOTE (same execution): the one-line command wrappers share this enqueue tail, but
 * no other matched function allocates a node and writes the same five fields. */
M2C_UNK sound_cmd_enqueue(M2C_UNK commandId, M2C_UNK param0, M2C_UNK param1, M2C_UNK param2, s32 param3) {
    M2C_UNK sound_cmd_node_alloc(M2C_UNK);
    M2C_UNK sound_cmd_list_push(M2C_UNK);
    M2C_UNK node;

    node = sound_cmd_node_alloc(SOUND_CMD_ALLOC_RECLAIM);
    if (node == 0) {
        return;
    }
    M2C_FIELD(node, s32 *, SOUND_CMD_NODE_TAG) = commandId;
    M2C_FIELD(node, s32 *, SOUND_CMD_NODE_ARG) = param0;
    M2C_FIELD(node, s32 *, SOUND_CMD_NODE_ARG1) = param1;
    M2C_FIELD(node, s32 *, SOUND_CMD_NODE_ARG2) = param2;
    M2C_FIELD(node, s32 *, SOUND_CMD_NODE_ARG3) = param3;
    return sound_cmd_list_push(node);
}

void sound_cmd_system_init(void) {
    void zero_four_words(void *);
    void sound_cmd_init(void);
    void sound_voice_callback_slots_init(void);
    extern s32 g_sound_cmd_system_init_guard;
    extern M2C_UNK g_sound_item_mutex;

    /* One-time boot of the sound command system: claim the init guard, clear the
       item mutex, initialize the command queue and reset the voice callback slots.
       NOTE (same execution): hud_sound_system_init uses the identical one-time-init
       guard (test flag, set flag, then initialise); no other function clears this
       mutex and boots the command system in the same call. */
    if (g_sound_cmd_system_init_guard != 0) {
        return;
    }
    g_sound_cmd_system_init_guard = 1;
    zero_four_words(&g_sound_item_mutex);
    sound_cmd_init();
    sound_voice_callback_slots_init();
}

void sound_item_mutex_lock(void) {
    M2C_UNK mutex_lock(M2C_UNK *mutex);
    extern M2C_UNK g_sound_item_mutex;
    /* Take the sound-item lock by tail-calling mutex_lock on g_sound_item_mutex.
     * NOTE (same execution): sound_item_mutex_unlock tail-calls mutex_unlock on the
     * same record, and movie_xfer_deferred_functor_drain / system_boot_mutex_clear
     * are the same one-argument tail-call wrapper with a different helper and global. */
    mutex_lock(&g_sound_item_mutex);
}

M2C_UNK sound_item_mutex_unlock(void) {
    M2C_UNK mutex_unlock(M2C_UNK *mutex);
    extern M2C_UNK g_sound_item_mutex;
    /* Release the sound-item lock by tail-calling mutex_unlock on g_sound_item_mutex.
     * NOTE (same execution): sound_item_mutex_lock (which tail-calls mutex_lock on the
     * same global), movie_xfer_deferred_functor_drain and system_boot_mutex_clear are
     * the same one-argument tail-call wrapper, differing only in helper and global. */
    mutex_unlock(&g_sound_item_mutex);
}

void sound_cmd_init(void) {
    s32 sound_cmd_queue_submit(s32);
    M2C_UNK sound_cmd_node_alloc(M2C_UNK);
    M2C_UNK sound_cmd_list_push(M2C_UNK);
    void sound_cmd_register_handler(void);
    void sound_shared_state_init(void *);
    extern M2C_UNK g_sound_cmd_queue;
    extern M2C_UNK g_sound_cmd_node_pool;
    extern M2C_UNK data_02167620;
    extern M2C_UNK g_sound_cmd_node_tail;
    extern M2C_UNK g_sound_shared_state;
    extern s32 *g_sound_shared_state_ptr;
    SoundCmdNode *pool;
    M2C_UNK node;
    s32 i;
    u32 node_stride;
    u32 next_stride;

    /* Register the command handler, thread the 255-node pool into a free list,
       clear the queue header, initialize the shared state and post a handshake
       node carrying a pointer to it.  NOTE (same execution): reached only
       through sound_cmd_system_init's one-time boot guard; the pool-threading loop has
       no byte-identical twin. */
    sound_cmd_register_handler();
    pool = (SoundCmdNode *)&g_sound_cmd_node_pool;
    *(M2C_UNK *)&g_sound_cmd_queue = pool;
    node_stride = SOUND_CMD_NODE_SIZE;
    next_stride = SOUND_CMD_NODE_SIZE;
    i = 0;
    goto pool_loop_test;
pool_loop_body:
    *(SoundCmdNode **)((u8 *)pool + i * next_stride) = (SoundCmdNode *)((u8 *)pool + (i + 1) * node_stride);
    i = i + 1;
pool_loop_test:
    if (i < SOUND_CMD_POOL_COUNT)
        goto pool_loop_body;
    *(s32 *)((u8 *)&data_02167620 + SOUND_CMD_TAIL_OFFSET) = 0;
    *(M2C_UNK *)((u8 *)&g_sound_cmd_queue + SOUND_CMD_HDR_FREE_TAIL) = (M2C_UNK)&g_sound_cmd_node_tail;
    *(M2C_UNK *)((u8 *)&g_sound_cmd_queue + SOUND_CMD_HDR_ACTIVE) = 0;
    *(M2C_UNK *)((u8 *)&g_sound_cmd_queue + SOUND_CMD_HDR_QUEUED_TAIL) = 0;
    *(M2C_UNK *)((u8 *)&g_sound_cmd_queue + SOUND_CMD_HDR_PENDING) = 0;
    *(M2C_UNK *)((u8 *)&g_sound_cmd_queue + SOUND_CMD_HDR_RING_IDX) = 0;
    *(M2C_UNK *)((u8 *)&g_sound_cmd_queue + SOUND_CMD_HDR_RING_WRITE) = 0;
    *(M2C_UNK *)((u8 *)&g_sound_cmd_queue + SOUND_CMD_HDR_SUBMITTED) = (M2C_UNK)1;
    *(M2C_UNK *)((u8 *)&g_sound_cmd_queue + SOUND_CMD_HDR_SEQ_ID) = 0;
    g_sound_shared_state_ptr = (s32 *)&g_sound_shared_state;
    sound_shared_state_init(&g_sound_shared_state);
    node = sound_cmd_node_alloc(1);
    if (node == 0) {
        return;
    }
    *(s32 *)((u8 *)node + SOUND_CMD_NODE_TAG) = SOUND_CMD_INIT_TAG;
    *(M2C_UNK *)((u8 *)node + SOUND_CMD_NODE_ARG) = *(M2C_UNK *)&g_sound_shared_state_ptr;
    sound_cmd_list_push(node);
    sound_cmd_queue_submit(1);
}

#pragma scheduling on
/* sound_cmd_ring_reclaim: best attempt is execution-identical to the original but not
   byte-identical (97.0%, one scheduled load). The target computes index+1 before
   loading the node from the ring table; MWCC DS/2.0/sp2p2 hoists the indexed load
   above the add. Control flow, calls, offsets, tail walk and all counter updates
   match exactly. No C shape found that forces the add/load order while keeping
   the register homes (tried post-increment, next temporaries, store-before-load,
   volatile accesses and scheduler pragmas). */
s32 sound_cmd_ring_reclaim(s32 arg0) {
    s32 state;
    M2C_UNK node;
    M2C_UNK tail;
    s32 index;
    M2C_UNK *last;
    state = func_0210faa8();
    if (arg0 & 1) {
        while (*(s32 *)((u8 *)&g_sound_cmd_queue + 4) == sound_acknowledged_seq_id()) {
            func_0210fabc(state);
            busy_wait_cycles(100);
            state = func_0210faa8();
        }
    } else {
        if (*(s32 *)((u8 *)&g_sound_cmd_queue + 4) == sound_acknowledged_seq_id()) {
            func_0210fabc(state);
            return 0;
        }
    }
    index = *(s32 *)((u8 *)&g_sound_cmd_queue + 20);
    node = ((M2C_UNK *)&data_02166644)[index];
    *(s32 *)((u8 *)&g_sound_cmd_queue + 20) = index + 1;
    if (*(s32 *)((u8 *)&g_sound_cmd_queue + 20) > 8)
        *(s32 *)((u8 *)&g_sound_cmd_queue + 20) = 0;
    tail = node;
    while (*(M2C_UNK *)tail != 0)
        tail = *(M2C_UNK *)tail;
    last = *(M2C_UNK **)((u8 *)&g_sound_cmd_queue + 16);
    if (last != 0)
        *last = node;
    else
        *(M2C_UNK *)&g_sound_cmd_queue = node;
    *(volatile M2C_UNK *)((u8 *)&g_sound_cmd_queue + 16) = tail;
    *(volatile s32 *)((u8 *)&g_sound_cmd_queue + 28) = *(s32 *)((u8 *)&g_sound_cmd_queue + 28) - 1;
    *(volatile s32 *)((u8 *)&g_sound_cmd_queue + 4) = *(s32 *)((u8 *)&g_sound_cmd_queue + 4) + 1;
    func_0210fabc(state);
    return node;
}
extern s32 sound_cmd_reclaimable_count(void);
/* Allocate a sound command node: take one from the free list, and when it is
   empty recycle ring nodes (or submit the pending queue) before waiting for a
   free one.  flags bit 0 selects that reclaim/blocking path.
   NOTE (same execution): sound_wait_for_seq_id runs the same reclaim/ack/blocking-reclaim
   sequence, but waits for a sequence id instead of a popped node;
   sound_cmd_queue_submit also calls sound_cmd_ring_reclaim to recycle nodes. */
s32 sound_cmd_node_alloc(s32 flags) {
    s32 sound_cmd_ring_reclaim(s32);
    s32 sound_cmd_queue_submit(s32);
    void sound_cmd_ipc_wait_ack(void);
    s32 sound_cmd_free_node_pop(void);
    s32 sound_cmd_can_alloc(void);
    s32 node;
    s32 reclaimFlags;

    if (sound_cmd_can_alloc() == 0) {
        return 0;
    }
    node = sound_cmd_free_node_pop();
    if (node != 0) {
        return node;
    }
    if ((flags & SOUND_CMD_ALLOC_RECLAIM) == 0) {
        return 0;
    }
    if (sound_cmd_reclaimable_count() > 0) {
        reclaimFlags = 0;
        while (sound_cmd_ring_reclaim(reclaimFlags) != 0) {
        }
        node = sound_cmd_free_node_pop();
        if (node != 0) {
            return node;
        }
    } else {
        sound_cmd_queue_submit(1);
    }
    sound_cmd_ipc_wait_ack();
    do {
        sound_cmd_ring_reclaim(1);
        node = sound_cmd_free_node_pop();
    } while (node == 0);
    return node;
}

/* Append a command node to the tail of the queued command list under an IRQ
 * lock: an empty list sets both head and tail, otherwise the old tail's next
 * pointer is linked to the new node. The node's next is then cleared and the
 * saved IRQ state restored. SAME EXECUTION: sound_cmd_free_node_pop is the
 * matching pop on the free list with the same IRQ-guard shape, not a
 * byte-identical twin of this push. */
M2C_UNK sound_cmd_list_push(M2C_UNK node) {
    s32 irqState = fs_irq_disable();
    void *tail = *(void **)((u8 *)&g_sound_cmd_queue + SOUND_CMD_HDR_QUEUED_TAIL);
    if (tail == NULL) {
        *(void **)((u8 *)&g_sound_cmd_queue + SOUND_CMD_HDR_ACTIVE) = (void *)node;
        *(void **)((u8 *)&g_sound_cmd_queue + SOUND_CMD_HDR_QUEUED_TAIL) = (void *)node;
    } else {
        *(void **)tail = (void *)node;
        *(void **)((u8 *)&g_sound_cmd_queue + SOUND_CMD_HDR_QUEUED_TAIL) = (void *)node;
    }
    *(void **)node = NULL;
    fs_irq_restore(irqState);
}

#pragma cplusplus on
/* Same execution as target: 99.0% match; the 13 remaining diffs are MWCC
   register-coloring swaps in the tail (n/val and base/counter), not semantics.
   Register asm is unavailable here (only a file's first ARM function may pin). */
s32 sound_cmd_queue_submit(s32 arg0)
{
    void sound_cmd_ipc_wait_ack(void);
    M2C_UNK clean_invalidate_dcache_range(void *, M2C_UNK);
    s32 func_02111cd4(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 state = func_0210faa8();

    if (*(s32 *)((u8 *)&g_sound_cmd_queue + 8) == 0) {
        func_0210fabc(state);
        return 1;
    }
    if (*(s32 *)((u8 *)&g_sound_cmd_queue + 28) >= 8) {
        if (!(arg0 & 1)) {
            func_0210fabc(state);
            return 0;
        }
        do {
            sound_cmd_ring_reclaim(1);
        } while (*(s32 *)((u8 *)&g_sound_cmd_queue + 28) >= 8);
        if (*(s32 *)((u8 *)&g_sound_cmd_queue + 8) == 0) {
            func_0210fabc(state);
            return 1;
        }
    }
    clean_invalidate_dcache_range(&g_sound_cmd_node_pool, 6144);
    if (func_02111cd4(7, *(s32 *)((u8 *)&g_sound_cmd_queue + 8), 0) < 0) {
        if (!(arg0 & 1)) {
            func_0210fabc(state);
            return 0;
        }
        while (*(s32 *)((u8 *)&g_sound_cmd_queue + 28) >= 8 || func_02111cd4(7, *(s32 *)((u8 *)&g_sound_cmd_queue + 8), 0) < 0) {
            func_0210fabc(state);
            sound_cmd_ring_reclaim(0);
            state = func_0210faa8();
            clean_invalidate_dcache_range(&g_sound_cmd_node_pool, 6144);
            if (*(s32 *)((u8 *)&g_sound_cmd_queue + 8) == 0) {
                func_0210fabc(state);
                return 1;
            }
        }
    }
    /* Same execution as the target: queue the value, wrap the ring index,
       clear the head, bump both counters and optionally kick the worker. */
    {
        s32 v = *(s32 *)((u8 *)&g_sound_cmd_queue + 8);
        s32 n = *(s32 *)((u8 *)&g_sound_cmd_queue + 24);
        ((s32 *)&data_02166644)[n] = v;
        n++;
        *(s32 *)((u8 *)&g_sound_cmd_queue + 24) = n;
        if (n > 8) {
            *(s32 *)((u8 *)&g_sound_cmd_queue + 24) = 0;
        }
        *(s32 *)((u8 *)&g_sound_cmd_queue + 8) = 0;
        *(s32 *)((u8 *)&g_sound_cmd_queue + 12) = 0;
        (*(s32 *)((u8 *)&g_sound_cmd_queue + 28))++;
        (*(s32 *)((u8 *)&g_sound_cmd_queue + 32))++;
        func_0210fabc(state);
        if (arg0 & 2) {
            sound_cmd_ipc_wait_ack();
        }
        return 1;
    }
}
#pragma cplusplus off
/* Wait until the sound process acknowledges that the given sequence id has been reached:
   drain the command ring, wait for an IPC acknowledgement, then keep reclaiming until the
   id is reached.  NOTE (same execution): sound_cmd_node_alloc uses the identical
   drain/ack/blocking-reclaim skeleton but waits for a free node instead of a sequence id. */
void sound_wait_for_seq_id(s32 seq_id) {
    void sound_cmd_ipc_wait_ack(void);
    s32 sound_cmd_ring_reclaim(s32);
    s32 sound_seq_id_reached(u32);

    if (sound_seq_id_reached(seq_id) != 0) {
        return;
    }
    while (sound_cmd_ring_reclaim(0) != 0) {
    }
    if (sound_seq_id_reached(seq_id) != 0) {
        return;
    }
    sound_cmd_ipc_wait_ack();
    if (sound_seq_id_reached(seq_id) != 0) {
        return;
    }
    do {
        sound_cmd_ring_reclaim(SOUND_CMD_ALLOC_RECLAIM);
    } while (sound_seq_id_reached(seq_id) == 0);
}

/* Return the sound command sequence id to stamp on a queued command: with IRQs
 * masked, use the last acknowledged id at SOUND_CMD_HDR_SEQ_ID when no node is
 * active, or the total submitted count at SOUND_CMD_HDR_SUBMITTED while one is.
 * NOTE (same execution): no byte-identical twin; only the IRQ-disable/restore
 * skeleton is shared with sound_seq_id_reached and the fs_sched_* helpers. */
s32 sound_cmd_get_seq_id(void) {
    extern M2C_UNK g_sound_cmd_queue;
    s32 seqId;
    s32 irqCookie = fs_irq_disable();
    if (*(s32 *)((s8 *)&g_sound_cmd_queue + SOUND_CMD_HDR_ACTIVE) == 0) {
        seqId = *(s32 *)((s8 *)&g_sound_cmd_queue + SOUND_CMD_HDR_SEQ_ID);
    } else {
        seqId = *(s32 *)((s8 *)&g_sound_cmd_queue + SOUND_CMD_HDR_SUBMITTED);
    }
    fs_irq_restore(irqCookie);
    return seqId;
}

/* Return nonzero once the sound command queue's sequence id has passed target_seq.
   The comparison is a 32-bit wrapping (signed) "has reached" test, so ids that wrap
   past INT_MAX still count as reached; IRQs stay masked across the read and compare.
   NOTE (same execution): this wrapping compare has no other matched duplicate; only
   the IRQ-disable/restore skeleton is shared with the fs_sched_* helpers. */
s32 sound_seq_id_reached(u32 target_seq) {
    M2C_UNK fs_irq_disable();
    M2C_UNK fs_irq_restore();
    extern M2C_UNK g_sound_cmd_queue;
    s32 reached, cookie;
    cookie = fs_irq_disable();
    if (target_seq > (u32)M2C_FIELD(&g_sound_cmd_queue, u32 *, SOUND_CMD_HDR_SEQ_ID)) {
        if ((u32)(target_seq - M2C_FIELD(&g_sound_cmd_queue, u32 *, SOUND_CMD_HDR_SEQ_ID)) < 2147483648U)
            reached = 0;
        else
            reached = 1;
    } else if ((u32)(M2C_FIELD(&g_sound_cmd_queue, u32 *, SOUND_CMD_HDR_SEQ_ID) - target_seq) < 2147483648U)
        reached = 1;
    else
        reached = 0;
    fs_irq_restore(cookie);
    return reached;
}

/* Count the nodes still linked on the sound command free list, with IRQs masked
 * so the sound process cannot change the list mid-walk. The queued-list walk in
 * func_021113d4 has the same execution but starts at a different header word. */
s32 sound_cmd_free_node_count(void) {
    s32 cpsr;
    extern M2C_UNK g_sound_cmd_queue;
    void *node;
    s32 count;

    cpsr = fs_irq_disable();
    count = 0;
    node = *(void **)&g_sound_cmd_queue;
    if (node != NULL) {
        do {
            node = *(void **)node;
            count++;
        } while (node != NULL);
    }
    fs_irq_restore(cpsr);
    return count;
}

/* Count the sound command nodes linked from the queue's active/queued head (+8),
 * with IRQs masked so the list cannot change mid-walk.
 * NOTE (same execution): func_02111398 runs this same walk/count loop on the
 * free-list head (+0); only the header offset differs. */
s32 sound_cmd_queued_list_count(void) {
    s32 cpsr;
    extern M2C_UNK g_sound_cmd_queue;
    void *node;
    s32 count;

    cpsr = fs_irq_disable();
    count = 0;
    node = *(void **)((u8 *)&g_sound_cmd_queue + SOUND_CMD_HDR_ACTIVE);
    if (node != NULL) {
        do {
            node = *(void **)node;
            count++;
        } while (node != NULL);
    }
    fs_irq_restore(cpsr);
    return count;
}

/* Count sound-command nodes that are checked out of the free list and not yet on
 * the queued list: these are the ring/in-flight nodes a reclaim pass can harvest.
 * The 256-node total is SOUND_CMD_POOL_COUNT plus the terminating sentinel node.
 * NOTE (same execution): no byte-identical twin; sound_cmd_node_alloc uses this
 * count to choose between reclaiming ring nodes and submitting the pending queue. */
s32 sound_cmd_reclaimable_count(void) {
    s32 sound_cmd_free_node_count();
    s32 sound_cmd_queued_list_count();
    s32 freeCount;

    freeCount = sound_cmd_free_node_count();
    return (SOUND_CMD_NODE_TOTAL - freeCount) - sound_cmd_queued_list_count();
}

/* IPC FIFO channel-7 callback: run the deferred voice callback carried in the
 * second FIFO word with interrupts disabled, then restore the prior IRQ state.
 * NOTE (same execution): the fs_irq_disable / work / fs_irq_restore envelope is
 * shared with wake_file_sublist and the other IPC channel handlers; only the
 * inner call differs. */
void sound_ipc_dispatch(M2C_UNK channel, M2C_UNK callbackWord) {
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    void sound_voice_callback_dispatch(M2C_UNK);
    s32 irqCookie;

    irqCookie = fs_irq_disable();
    sound_voice_callback_dispatch(callbackWord);
    fs_irq_restore(irqCookie);
}

/* Bring up the sound-command IPC channel (7): install sound_ipc_dispatch as its
 * callback, then wait for the channel's ready bit.  Returns immediately when
 * command nodes cannot be allocated or the channel is already live; otherwise
 * busy-waits until it becomes ready.
 * NOTE (same execution): the register-callback-then-poll-ready handshake matches
 * the other channel bring-ups (FS command 10, card 11, power 12, fatal 14); only
 * the channel index and callback differ. */
void sound_cmd_register_handler(void) {
    M2C_UNK busy_wait_cycles(M2C_UNK);
    s32 sound_cmd_can_alloc();
    M2C_UNK ipc_fifo_set_channel_handler(M2C_UNK, M2C_UNK *);
    s32 ipc_fifo_channel_ready(M2C_UNK, M2C_UNK);

    ipc_fifo_set_channel_handler(IPC_CHANNEL_SOUND_COMMAND, (M2C_UNK *)sound_ipc_dispatch);
    if (sound_cmd_can_alloc() == 0) {
        return;
    }
    if (ipc_fifo_channel_ready(IPC_CHANNEL_SOUND_COMMAND, 1) != 0) {
        return;
    }
    do {
        busy_wait_cycles(100);
    } while (ipc_fifo_channel_ready(IPC_CHANNEL_SOUND_COMMAND, 1) == 0);
}

void sound_cmd_ipc_wait_ack(void) {
    s32 ipc_fifo_send_message(M2C_UNK, M2C_UNK, M2C_UNK);

    /* Ping the sound process on IPC channel 7 with an empty payload, retrying
     * until the FIFO accepts the word. NOTE (same execution):
     * gfx_engine_ipc_send_and_wait runs the same retry loop on channel 8 with a
     * real command word; ipc_fifo_send_message returns only 0 / -1 / -2, so its
     * `< 0` test retries on exactly the same failures. */
    do {

    } while (ipc_fifo_send_message(IPC_CHANNEL_SOUND_COMMAND, 0, FALSE) < 0);
}

s32 sound_cmd_free_node_pop(void) {
    extern M2C_UNK g_sound_cmd_queue;
    void *node;
    void *next;
    s32 irqState;

    /* Pop the head node off the sound command free list with interrupts masked,
       clearing the free-list tail when the list becomes empty.  NOTE (same
       execution): the inverse of sound_cmd_list_push; the IRQ guard is the same
       critical-section shape used by gfx_engine_a_claim_busy, with no node-list
       twin in this build. */
    irqState = fs_irq_disable();
    node = *(void **)&g_sound_cmd_queue;
    if (node == NULL) {
        fs_irq_restore(irqState);
        return 0;
    }
    next = *(void **)node;
    *(void **)&g_sound_cmd_queue = next;
    if (next == NULL) {
        *(s32 *)((u8 *)&g_sound_cmd_queue + SOUND_CMD_HDR_FREE_TAIL) = 0;
    }
    fs_irq_restore(irqState);
    return (s32)node;
}

/* Return 1 when a sound command node may be allocated: the gate returns zero in
 * this build, which is an immediate yes; otherwise the allocation probe word is
 * written and read back with IRQs masked.  NOTE (same execution): this probe
 * sequence has no other matched twin. */
s32 sound_cmd_can_alloc(void) {
    s32 probeResult;
    s32 irqState;
    volatile s32 *probeReg = (volatile s32 *)SOUND_CMD_ALLOC_PROBE_REG;

    if (sound_cmd_alloc_gate() == 0) {
        return 1;
    }
    irqState = fs_irq_disable();
    *probeReg = SOUND_CMD_ALLOC_PROBE_VALUE;
    probeResult = *probeReg;
    fs_irq_restore(irqState);
    if (probeResult != 0) {
        return 1;
    }
    return 0;
}

/* Clear every deferred voice-callback slot: NULL callback, zero argument and zero
 * generation, so IPC dispatch ignores stale generations until one is registered.
 * NOTE (same execution): the zero writes are the inverse of the generation bumps in
 * sound_voice_callback_invalidate/register; both address the same slot table. */
void sound_voice_callback_slots_init(void) {
    extern M2C_UNK g_sound_voice_callback_slots;
    s32 i = 0;
    u8 *slot = (u8 *)&g_sound_voice_callback_slots;
    s32 zero = i;
    do {
        *(s32 *)(slot + SOUND_VOICE_CALLBACK_FN) = zero;
        *(s32 *)(slot + SOUND_VOICE_CALLBACK_ARG) = zero;
        i++;
        *(u8 *)(slot + SOUND_VOICE_CALLBACK_GENERATION) = zero;
        slot += SOUND_VOICE_CALLBACK_SLOT_SIZE;
    } while (i < SOUND_VOICE_CALLBACK_SLOT_COUNT);
}

/* Bump the generation counter of one deferred voice-callback slot so any previously
 * queued callback carrying the old generation becomes stale.
 * NOTE (same execution): sound_voice_callback_register bumps the same generation byte
 * but also stores a callback/argument and returns the new generation; this one only
 * invalidates the slot. */
void sound_voice_callback_invalidate(s32 voiceSlot) {
    extern M2C_UNK g_sound_voice_callback_slots;
    s32 slotAddr;

    slotAddr = (voiceSlot * SOUND_VOICE_CALLBACK_SLOT_SIZE) + (s32)&g_sound_voice_callback_slots;
    M2C_FIELD(slotAddr, u8 *, SOUND_VOICE_CALLBACK_GENERATION) = (u8)(M2C_FIELD(slotAddr, u8 *, SOUND_VOICE_CALLBACK_GENERATION) + 1);
}

u8 sound_voice_callback_register(s32 slot, s32 callback, s32 callbackArg) {
    extern M2C_UNK g_sound_voice_callback_slots;
    u8 *base = (u8 *)&g_sound_voice_callback_slots;
    u8 *p;
    u32 off = slot * SOUND_VOICE_CALLBACK_SLOT_SIZE;

    /* Store a callback and its argument in a voice slot, bump that slot's
       generation counter and return the new generation so a deferred dispatch
       can verify it. NOTE (same execution): sound_voice_callback_invalidate
       bumps the same generation byte but writes no callback/argument and
       returns nothing. */
    *(s32 *)(base + off + SOUND_VOICE_CALLBACK_FN) = callback;
    p = base + off;
    *(s32 *)(p + SOUND_VOICE_CALLBACK_ARG) = callbackArg;
    p[SOUND_VOICE_CALLBACK_GENERATION]++;
    return p[SOUND_VOICE_CALLBACK_GENERATION];
}

/* Dispatch a deferred voice callback from a packed IPC word: the low byte selects a
 * callback slot and the next byte is the expected generation. A stale generation or a
 * NULL callback is ignored; otherwise the slot's callback runs with its stored argument.
 * NOTE (same execution): the generation check is the read counterpart of the bump in
 * sound_voice_callback_invalidate and sound_voice_callback_register; sound_ipc_dispatch is its only caller. */
void sound_voice_callback_dispatch(s32 packed) {
    /* Run a deferred voice callback only when the generation packed in the IPC word
     * still matches its slot's counter. NOTE (same execution): the generation check
     * is the read counterpart of the bump in sound_voice_callback_invalidate and
     * sound_voice_callback_register; sound_ipc_dispatch is its only caller. */
    extern M2C_UNK g_sound_voice_callback_slots;
    u8 *slot = (u8 *)&g_sound_voice_callback_slots + (packed & SOUND_VOICE_CALLBACK_BYTE_MASK) * SOUND_VOICE_CALLBACK_SLOT_SIZE;
    void (*callback)(u32);

    if (((s32)packed >> SOUND_VOICE_CALLBACK_GEN_SHIFT & SOUND_VOICE_CALLBACK_BYTE_MASK) != (u8)slot[SOUND_VOICE_CALLBACK_GENERATION])
        return;
    callback = *(void (**)(u32))slot;
    if (callback == NULL)
        return;
    callback(*(u32 *)(slot + SOUND_VOICE_CALLBACK_ARG));
}

/* Return the active sound channel mask from the block shared with the sound
 * process: invalidate the cached word first, then read word 1 of that state.
 * NOTE (same execution): sound_acknowledged_seq_id is the same invalidate-then-read shape for
 * word 0 (the acknowledged sequence id); only the word index differs. */
s32 sound_channel_mask(void) {
    M2C_UNK invalidate_dcache_range(s32 *, M2C_UNK);
    extern s32 *g_sound_shared_state_ptr;
    invalidate_dcache_range(g_sound_shared_state_ptr + SOUND_SHARED_WORD_CHANNEL_MASK, 4);
    return g_sound_shared_state_ptr[SOUND_SHARED_WORD_CHANNEL_MASK];
}

/* Return the last sequence id acknowledged by the sound process: invalidate the
 * cached word of the block shared with it, then read word 0 (SOUND_SHARED_SEQ_ID).
 * NOTE (same execution): sound_channel_mask uses the same invalidate-then-read
 * shape for word 1 (the active channel mask); only the word index differs. */
s32 sound_acknowledged_seq_id(void) {
    M2C_UNK invalidate_dcache_range(s32 *, M2C_UNK);
    extern s32 *g_sound_shared_state_ptr;
    invalidate_dcache_range(g_sound_shared_state_ptr, 4);
    return g_sound_shared_state_ptr[SOUND_SHARED_WORD_SEQ_ID];
}

void sound_shared_state_init(void *state) {
    M2C_UNK clean_invalidate_dcache_range(void *, M2C_UNK);
    s32 slot;
    s32 entry;
    u8 *slotPtr;

    /* Zero the 640-byte block shared with the sound process: its two header
       words, 16 slots (each a 16-entry s16 table at +32 and an s32 at +64),
       and the trailing s16 table at +608, with unused entries set to -1.
       NOTE (same execution): the only initializer of this block, reached
       solely from sound_cmd_init's one-time boot path; no byte-identical twin. */
    *(s32 *)((u8 *)state + SOUND_SHARED_CHANNEL_MASK) = 0;
    *(s16 *)((u8 *)state + SOUND_SHARED_AUX_A) = 0;
    *(s16 *)((u8 *)state + SOUND_SHARED_AUX_B) = 0;
    slotPtr = (u8 *)state;
    *(s32 *)((u8 *)state + SOUND_SHARED_SEQ_ID) = 0;
    for (slot = 0; slot < SOUND_SHARED_SLOT_COUNT; slot++) {
        *(s32 *)(slotPtr + SOUND_SHARED_SLOT_COUNTER) = 0;
        for (entry = 0; entry < SOUND_SHARED_TABLE_ENTRIES; entry++) {
            ((s16 *)(slotPtr + SOUND_SHARED_SLOT_TABLE))[entry] = -1;
        }
        slotPtr += SOUND_SHARED_SLOT_STRIDE;
    }
    for (entry = 0; entry < SOUND_SHARED_TABLE_ENTRIES; entry++) {
        ((s16 *)((u8 *)state + SOUND_SHARED_TAIL_TABLE))[entry] = -1;
    }
    clean_invalidate_dcache_range(state, SOUND_SHARED_SIZE);
}

/* Convert a clamped dB volume index into a packed hardware volume word: the low
 * byte is a mantissa from g_sound_hw_volume_table, the high byte a 0..3 exponent
 * chosen by coarse dB thresholds.  hud_graphic_apply_volume feeds it to
 * sound_cmd_set_channel_volume.
 * NOTE (same execution): no byte-identical twin of this conversion exists; the
 * voice mixer's s16 g_sound_volume_table is a different table/path. */
u16 sound_volume_db_to_hw(s32 volume_db) {
    extern u8 g_sound_hw_volume_table[];
    s32 volume_mantissa;
    s32 exponent_code;

    if (volume_db < SOUND_HW_VOLUME_MIN_DB) {
        volume_db = SOUND_HW_VOLUME_MIN_DB;
    } else if (volume_db > SOUND_HW_VOLUME_MAX_DB) {
        volume_db = SOUND_HW_VOLUME_MAX_DB;
    }
    volume_mantissa = g_sound_hw_volume_table[volume_db + SOUND_HW_VOLUME_DB_BIAS];
    if (volume_db < SOUND_HW_VOL_EXP_STEP_A) {
        exponent_code = 3;
    } else if (volume_db < SOUND_HW_VOL_EXP_STEP_B) {
        exponent_code = 2;
    } else if (volume_db < SOUND_HW_VOL_EXP_STEP_C) {
        exponent_code = 1;
    } else {
        exponent_code = 0;
    }
    return (u16)(volume_mantissa | (exponent_code << 8));
}

/* Attach part as the new head of object's slot; locks the shared mutex,
 * splices the slot-head sentinel out of the old part chain and cleans the
 * touched cache lines.  NOTE (same execution): func_02111830 splices the
 * same head/sentinel links across all four slots but never inserts. */
void item_object_attach_part(void *object, s32 slot, void *part) {
    void clean_dcache_range(void *, s32);
    void *head;
    void *node;
    void *next;

    sound_item_mutex_lock();
    head = M2C_FIELD((u8 *)object + slot * ITEM_OBJ_PART_SLOT_STRIDE, void **, ITEM_OBJ_PART_SLOT_HEAD);
    if (head != NULL) {
        if (part == head) {
            sound_item_mutex_unlock();
            return;
        }
        if ((void *)((u8 *)object + ITEM_OBJ_PART_SLOT_HEAD + slot * ITEM_OBJ_PART_SLOT_STRIDE) == M2C_FIELD(head, void **, ITEM_PART_LIST_ANCHOR)) {
            M2C_FIELD(head, void **, ITEM_PART_LIST_ANCHOR) = M2C_FIELD((u8 *)object + slot * ITEM_OBJ_PART_SLOT_STRIDE, void **, ITEM_OBJ_PART_SLOT_LINK);
            clean_dcache_range(M2C_FIELD((u8 *)object + slot * ITEM_OBJ_PART_SLOT_STRIDE, void **, ITEM_OBJ_PART_SLOT_HEAD), 60);
        } else {
            node = M2C_FIELD(head, void **, ITEM_PART_LIST_ANCHOR);
            while (node != NULL) {
                next = M2C_FIELD(node, void **, ITEM_PART_CHAIN_NEXT);
                if ((void *)((u8 *)object + ITEM_OBJ_PART_SLOT_HEAD + slot * ITEM_OBJ_PART_SLOT_STRIDE) == next) {
                    break;
                }
                node = next;
            }
            M2C_FIELD(node, void **, ITEM_PART_CHAIN_NEXT) = *(void **)((s32 *)object + slot * 2 + 7);
            clean_dcache_range(node, 8);
        }
    }
    next = M2C_FIELD(part, void **, ITEM_PART_LIST_ANCHOR);
    M2C_FIELD(part, void **, ITEM_PART_LIST_ANCHOR) = (void *)((u8 *)object + ITEM_OBJ_PART_SLOT_HEAD + slot * ITEM_OBJ_PART_SLOT_STRIDE);
    M2C_FIELD((u8 *)object + slot * ITEM_OBJ_PART_SLOT_STRIDE, void **, ITEM_OBJ_PART_SLOT_LINK) = next;
    M2C_FIELD((u8 *)object + slot * ITEM_OBJ_PART_SLOT_STRIDE, void **, ITEM_OBJ_PART_SLOT_HEAD) = part;
    sound_item_mutex_unlock();
    clean_dcache_range(object, 60);
    clean_dcache_range(part, 60);
}

#pragma opt_strength_reduction off
/* Detach an item object from every part chain it heads: for each of the four
 * 8-byte part slots, splice the slot's embedded sentinel (the slot-head address
 * itself) out of the chain, whether it sits at the head or deeper in the list,
 * and clean the touched cache lines.  NOTE (same execution): the head/sentinel
 * unlink blocks are identical to item_object_attach_part's, and item_object_clear_part_chain
 * walks the same part chain; this routine only removes the links, it never
 * inserts a part. */
void func_02111830(void *object) {
    void sound_item_mutex_lock(void);
    M2C_UNK sound_item_mutex_unlock(void);
    void clean_dcache_range(void *, s32);
    void *head;
    void *node;
    void *next;
    u8 *sentinel;
    s32 i;

    sound_item_mutex_lock();
    sentinel = (u8 *)object + ITEM_OBJ_PART_SLOT_HEAD;
    for (i = 0; i < ITEM_OBJ_PART_SLOT_COUNT; i++, sentinel += ITEM_OBJ_PART_SLOT_STRIDE) {
        head = *(void **)((u8 *)object + i * ITEM_OBJ_PART_SLOT_STRIDE + ITEM_OBJ_PART_SLOT_HEAD);
        if (head != NULL) {
            node = M2C_FIELD(head, void **, ITEM_PART_LIST_ANCHOR);
            if (sentinel == node) {
                M2C_FIELD(head, void **, ITEM_PART_LIST_ANCHOR) = *(void **)((u8 *)object + i * ITEM_OBJ_PART_SLOT_STRIDE + ITEM_OBJ_PART_SLOT_LINK);
                clean_dcache_range(head, 60);
            } else {
                while (node != NULL) {
                    next = M2C_FIELD(node, void **, ITEM_PART_CHAIN_NEXT);
                    if (sentinel == next) {
                        break;
                    }
                    node = next;
                }
                M2C_FIELD(node, void **, ITEM_PART_CHAIN_NEXT) = *(void **)((s32 *)object + i * 2 + 7);
                clean_dcache_range(node, 8);
            }
        }
    }
    sound_item_mutex_unlock();
}
#pragma opt_strength_reduction reset
/* Release path: under the sound-item mutex, walk the slot-0 part chain rooted at
 * object+ITEM_OBJ_PART_SLOT_HEAD and clear each part's paired back-link and next
 * word (cleaning the 8 touched bytes), saving the next pointer before clearing it.
 * NOTE (same execution): func_02111830 walks and splices the same part-chain links
 * without inserting a part; neither body is a byte-identical twin of the other. */
void item_object_clear_part_chain(void *object) {
    void *next;
    void *part;

    sound_item_mutex_lock();
    part = M2C_FIELD(object, void **, ITEM_OBJ_PART_SLOT_HEAD);
    if (part != NULL) {
        do {
            next = M2C_FIELD(part, void **, ITEM_PART_CHAIN_NEXT);
            M2C_FIELD(part, s32 *, ITEM_PART_CHAIN_PREV) = 0;
            M2C_FIELD(part, void **, ITEM_PART_CHAIN_NEXT) = NULL;
            clean_dcache_range(part, 8);
            part = next;
        } while (next != NULL);
    }
    sound_item_mutex_unlock();
}

/* Zero a two-word item-table cursor (entryIndex/subIndex) before the caller walks
 * the packed effect table. The volatile scratch words reproduce the original's two
 * dead stack stores. NOTE (same execution): no byte-for-byte twin — zero_four_words
 * and s_list_init clear different field sets and have no stack writes. */
void item_table_cursor_init(void *cursor) {
    volatile s32 scratch[2];

    *(s32 *)cursor = 0;
    scratch[0] = 0;
    scratch[1] = 0;
    *((s32 *)cursor + 1) = 0;
}

s32 item_table_unpack_next(void *table, void *out, u32 *cursor) {
    u32 packedEntry;
    u32 payloadOffset;
    s32 recordTag;
    u8 *payload;
    u16 *outWords = (u16 *)out;
    u16 *src;
    u16 h0, h1;
    struct HwordPair {
        u16 first;
        u16 second;
    };

    /* Unpack the next tagged record of the item table into out (byte 0 = tag,
     * then five halfwords), advancing cursor[0] over entries and cursor[1] over
     * sub-records.  The simple tags 1..5 and the two list tags 16/17 pick
     * different halfwords from the same 12-byte-strided payload.  No other
     * function has this exact iterator; only the three copy blocks resemble
     * each other. */
    while (cursor[0] < *(u32 *)((u8 *)table + ITEM_TABLE_COUNT)) {
        packedEntry = *(u32 *)((u8 *)table + ITEM_TABLE_ENTRIES + cursor[0] * 4);
        recordTag = (s32)(packedEntry & ITEM_ENTRY_TAG_MASK);
        *(u8 *)out = packedEntry;
        payloadOffset = packedEntry >> ITEM_ENTRY_TAG_BITS;
        switch (recordTag) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            payload = (u8 *)table + payloadOffset;
            src = (u16 *)payload;
            ((struct HwordPair *)(outWords + 1))[0] = ((struct HwordPair *)src)[0];
            ((struct HwordPair *)(outWords + 1))[1] = ((struct HwordPair *)src)[1];
            outWords[5] = src[4];
            cursor[0]++;
            return 1;
        case 16:
            payload = (u8 *)table + payloadOffset;
            while (cursor[1] < (u32)(payload[1] - payload[0] + 1)) {
                src = (u16 *)(payload + cursor[1] * ITEM_REC_STRIDE);
                ((struct HwordPair *)outWords)[0] = ((struct HwordPair *)(src + 1))[0];
                ((struct HwordPair *)outWords)[1] = ((struct HwordPair *)(src + 1))[1];
                ((struct HwordPair *)outWords)[2] = ((struct HwordPair *)(src + 1))[2];
                cursor[1]++;
                return 1;
            }
            break;
        case 17:
            payload = (u8 *)table + payloadOffset;
            while (cursor[1] < ITEM_REC_MAX_SUB) {
                if (payload[cursor[1]] == 0)
                    break;
                src = (u16 *)(payload + cursor[1] * ITEM_REC_STRIDE);
                ((struct HwordPair *)outWords)[0] = ((struct HwordPair *)src)[2];
                ((struct HwordPair *)outWords)[1] = ((struct HwordPair *)src)[3];
                ((struct HwordPair *)outWords)[2] = ((struct HwordPair *)src)[4];
                cursor[1]++;
                return 1;
            }
            break;
        }
        cursor[0]++;
        cursor[1] = 0;
    }
    return 0;
}

/* Return the number of effect slots in a sound-item part object
 * (SOUND_ITEM_SLOT_COUNT_OFF); item_effect_payload_load uses it to find the
 * last slot, whose data size runs to SOUND_ITEM_DATA_END_OFF.
 * NOTE (same execution): no byte-identical twin; this is the only getter of
 * the slot count field. */
s32 sound_item_slot_count(void *partObject) {
    return M2C_FIELD(partObject, s32 *, SOUND_ITEM_SLOT_COUNT_OFF);
}

void sound_item_handle_set(s32 partObject, s32 effectId, s32 storedHandle) {
    M2C_UNK clean_dcache_range(s32, M2C_UNK);
    M2C_UNK sound_item_mutex_unlock();
    /* Install a sound-item effect handle: under the shared mutex, write storedHandle
     * into effect slot effectId of partObject's handle array, clean that word's cache
     * line, then release the mutex. NOTE (same execution): sound_item_handle_get reads
     * the same slot under the same mutex; item_effect_payload_load installs a handle
     * through this setter and item_part_effect_release clears one through it. */
    sound_item_mutex_lock();
    M2C_FIELD((partObject + (effectId * 4)), s32 *, SOUND_ITEM_HANDLE_BASE) = storedHandle;
    clean_dcache_range(partObject + SOUND_ITEM_HANDLE_BASE + (effectId * 4), 4);
    sound_item_mutex_unlock();
}

u32 sound_item_handle_get(s32 partObject, s32 effectId) {
    u32 storedHandle;

    /* Return the address of the effect object installed in slot effectId of
     * partObject: a small stored handle is a byte offset from the object, a
     * large one is already an absolute address, and 0 means an empty slot.
     * NOTE (same execution): no other matched function decodes a handle this
     * way; sound_item_handle_set writes the same slot under the same mutex. */
    sound_item_mutex_lock();
    storedHandle = *(u32 *)(partObject + effectId * 4 + SOUND_ITEM_HANDLE_BASE);
    if (storedHandle != 0) {
        storedHandle = (storedHandle < SOUND_ITEM_HANDLE_ABS_MIN) ? partObject + storedHandle : storedHandle;
    } else {
        storedHandle = 0;
    }
    sound_item_mutex_unlock();
    return storedHandle;
}

/* Tail-call wrapper: jump straight to ipc_fifo_init, so calling this is
 * execution-identical to calling ipc_fifo_init directly.  NOTE (same execution):
 * ipc_fifo_init_thunk and ipc_fifo_init run the same body; this is only a jump. */
void func_02111b58(void) {
    M2C_UNK ipc_fifo_init(void);
    ipc_fifo_init();
}

/* One-time IPC FIFO setup: clear the channel callbacks and their enable mask,
 * install the FIFO IRQ handler, then handshake with the other CPU until both
 * sides agree the mailbox is drained. */
M2C_UNK ipc_fifo_init(void) {
    extern u16 g_ipc_fifo_initialized;
    extern s32 g_ipc_fifo_channel_callbacks[];
    M2C_UNK fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    void clear_irq_flags(s32);
    void install_irq_handlers(s32, void *);
    void acknowledge_irq_flags(s32);
    extern M2C_UNK ipc_fifo_irq_handler(void);
    s32 irqState;
    s32 i;
    volatile u16 *syncReg;
    s32 retries;
    s32 echo;
    s32 *base;

    irqState = fs_irq_disable();
    if (g_ipc_fifo_initialized == 0) {
        g_ipc_fifo_initialized = 1;
        base = (s32 *)IPC_FIFO_SYS_BASE;
        base[IPC_FIFO_ENABLE_MASK_WORD] = 0;
        for (i = 0; i < IPC_FIFO_CALLBACK_TABLE_SIZE; i++)
            g_ipc_fifo_channel_callbacks[i] = 0;
        *(u16 *)REG_IPC_FIFO_CNT = IPC_FIFO_INIT_CONTROL;
        clear_irq_flags(IPC_FIFO_IRQ_BIT);
        install_irq_handlers(IPC_FIFO_IRQ_BIT, ipc_fifo_irq_handler);
        acknowledge_irq_flags(IPC_FIFO_IRQ_BIT);
        syncReg = (volatile u16 *)REG_IPC_FIFO_SYNC;
        i = 0;
        do {
            echo = *syncReg & IPC_FIFO_SYNC_NIBBLE_MASK;
            *syncReg = echo << IPC_FIFO_SYNC_ECHO_SHIFT;
            if (echo == 0 && i > IPC_FIFO_SYNC_ZERO_DELAY)
                break;
            retries = IPC_FIFO_SYNC_RETRIES;
            while ((*syncReg & IPC_FIFO_SYNC_NIBBLE_MASK) == echo) {
                if (retries <= 0) {
                    i = 0;
                    break;
                }
                retries--;
            }
            i++;
        } while (1);
    }
    fs_irq_restore(irqState);
}

#pragma push
#pragma pool_data on
M2C_UNK func_02111c64(M2C_UNK channel, M2C_UNK *handler) {
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    extern s32 g_ipc_fifo_channel_callbacks[];
    s32 irqState;
    s32 *base;

    /* With interrupts masked, install a channel's IPC FIFO callback (NULL clears it)
     * and set or clear the matching bit in the channel-enable mask.  NOTE (same
     * execution): ipc_fifo_channel_ready reads that same enable word and
     * ipc_fifo_init clears the whole word at boot; neither installs a callback. */
    irqState = fs_irq_disable();
    base = (s32 *)IPC_FIFO_SYS_BASE;
    g_ipc_fifo_channel_callbacks[channel] = (s32)handler;
    if (handler != NULL) {
        base[IPC_FIFO_ENABLE_MASK_WORD] = base[IPC_FIFO_ENABLE_MASK_WORD] | (1 << channel);
    } else {
        base[IPC_FIFO_ENABLE_MASK_WORD] = base[IPC_FIFO_ENABLE_MASK_WORD] & ~(1 << channel);
    }
    fs_irq_restore(irqState);
}
#pragma pop

#pragma push
#pragma pool_data on
/* Test a channel's ready bit in the IPC FIFO status word (word 226+index of the
 * 0x027FFC00 system-RAM window); callers pass index 1, the word just after the
 * enable mask.  NOTE (same execution): no other matched function reads a ready
 * bit here; ipc_fifo_set_channel_handler writes the adjacent enable-mask word
 * and ipc_fifo_init clears it at boot. */
s32 func_02111cb0(s32 channel, s32 statusWordIndex) {
    volatile u32 *base = (volatile u32 *)IPC_FIFO_SYS_BASE;
    u32 mask = 1;
    base += statusWordIndex;
    return (*(volatile u32 *)((volatile u8 *)base + IPC_FIFO_ENABLE_MASK_BYTE_OFFSET) & (mask << channel)) != 0;
}
#pragma pop
