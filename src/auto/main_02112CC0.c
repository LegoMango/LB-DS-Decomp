/* 38 functions from 0x02112CC0 to 0x02113BE8 (main), found by ds-decomp. */
#include "common.h"

struct FldNode {
    void *prev;
    void *next;
};

extern ArchiveDirPos g_current_path;

typedef struct {
    void *ptr;
    s32 val;
} Struct_02113bc0;

typedef struct {
    void (*func)(M2C_UNK);
    s32 arg0;
    s32 flag;
} Arg_021138e4;

extern void archive_set_notify_callback(void *arg0, s32 arg1, s32 arg2);

/* Drive the archive's file-service loop starting from a ready request node:
 * mark each node ACTIVE, free its sub-list and stop on a NOW close, otherwise
 * flag it as being serviced, dispatch its op via archive_request, and advance
 * to the next ready file until none remain or a request completes
 * asynchronously (result 6). NOTE (same execution): the ACTIVE/NOW/servicing
 * flag sequence is shared with archive_service_next_file, and the
 * close-then-service tail is shared by archive_close_request and archive_complete_pending_request. */
void archive_service_files(void *request) {
    M2C_UNK fs_wait_queue_wake_all(void *);
    s32 fs_irq_disable();
    M2C_UNK fs_irq_restore(s32);
    s32 archive_request(void *, s32);
    s32 archive_service_next_file(s32);
    s32 archive;
    s32 irqState;
    s32 closeNow;
    void *node;

    node = request;
    archive = M2C_FIELD(node, s32 *, 8);
    if (node == NULL) {
        return;
    }
loop:
    irqState = fs_irq_disable();
    M2C_FIELD(node, volatile s32 *, 12) = (s32)(M2C_FIELD(node, volatile s32 *, 12) | ARCHIVE_FILE_FLAG_ACTIVE);
    if (M2C_FIELD(node, volatile s32 *, 12) & ARCHIVE_FILE_FLAG_NOW) {
        closeNow = 1;
    } else {
        closeNow = 0;
    }
    if (closeNow != 0) {
        fs_wait_queue_wake_all((s8 *)node + ARCHIVE_FILE_WAIT_OFF);
        fs_irq_restore(irqState);
        return;
    }
    M2C_FIELD(node, volatile s32 *, 12) = (s32)(M2C_FIELD(node, volatile s32 *, 12) | ARCHIVE_FILE_FLAG_SERVICING);
    fs_irq_restore(irqState);
    if (archive_request(node, M2C_FIELD(node, s32 *, 16)) == 6) {
        return;
    }
    node = (void *)archive_service_next_file(archive);
    if (node == NULL) {
        return;
    }
    goto loop;
}

s32 func_02112d54(void *request) {
    /* Close a finished request node with its operation result, kick the archive's
     * service loop if another file is ready, and return 1 when the result word
     * (+20) was zero (success), 0 otherwise.
     * NOTE (same execution): the close-then-service tail is shared with
     * archive_complete_pending_request and archive_resume_service. */
    M2C_UNK archive_close_file(void *, s32);
    s32 archive_request(void *, s32);
    s32 archive_service_next_file(s32);
    void archive_service_files();
    archive_close_file(request, archive_request(request, M2C_FIELD(request, s32 *, ARCHIVE_FILE_OP_OFF)));
    if (archive_service_next_file(M2C_FIELD(request, s32 *, ARCHIVE_FILE_ARCHIVE_OFF)) != 0) {
        archive_service_files();
    }
    if (M2C_FIELD(request, s32 *, ARCHIVE_FILE_RESULT_OFF) == 0) {
        return 1;
    }
    return 0;
}

s32 fs_irq_disable(void);
void archive_service_files(void *);
s32 func_02112d54(void *);
/* Submits an archive operation on a request node: records the op, unlinks and
 * re-links the node at the tail of the archive's open-file list, then either
 * starts the service loop, marks the node active for the caller, or waits /
 * closes down. NOTE (same execution): the "BUSY flag + START notify + ACTIVE/
 * NOW node flags" service path mirrors archive_service_next_file, and the
 * close-then-service tail is shared by func_02112d54 and archive_complete_pending_request. */
s32 archive_submit_request(void *request, s32 op) {
    void *archive;
    s32 irqState;
    void *node;
    s32 opMask;
    s32 busy;
    s32 closeNow2;
    s32 waiting;
    s32 closeNow;
    void *tail;
    void *prev;
    void *next;
    void *cursor;

    node = request;
    archive = M2C_FIELD(node, void **, 8);
    M2C_FIELD(node, s32 *, 16) = op;
    M2C_FIELD(node, s32 *, 20) = 2;
    opMask = 1 << op;
    M2C_FIELD(node, volatile s32 *, 12) = (s32)(M2C_FIELD(node, volatile s32 *, 12) | 1);
    irqState = fs_irq_disable();
    if (M2C_FIELD(archive, volatile s32 *, 28) & 128) {
        archive_close_file(node, 3);
        fs_irq_restore(irqState);
        return 0;
    }
    if (opMask & 508) {
        M2C_FIELD(node, volatile s32 *, 12) = (s32)(M2C_FIELD(node, volatile s32 *, 12) | ARCHIVE_FILE_FLAG_NOW);
    }
    prev = M2C_FIELD(node, void **, 0);
    tail = (u8 *)archive + 32;
    next = M2C_FIELD(node, void **, 4);
    if (prev != NULL) {
        ((struct FldNode *)prev)->next = next;
    }
    if (next != NULL) {
        ((struct FldNode *)next)->prev = prev;
    }
    cursor = M2C_FIELD(tail, void **, 4);
    if (cursor != NULL) {
        do {
            tail = cursor;
            cursor = M2C_FIELD(cursor, void **, 4);
        } while (cursor != NULL);
    }
    M2C_FIELD(tail, void **, 4) = node;
    M2C_FIELD(node, void **, 0) = tail;
    waiting = 0;
    M2C_FIELD(node, void ***, 4) = NULL;
    if (M2C_FIELD(archive, volatile s32 *, 28) & ARCHIVE_FLAG_WAITING) {
        waiting = 1;
    }
    if (waiting == 0) {
        if (M2C_FIELD(archive, volatile s32 *, 28) & ARCHIVE_FLAG_BUSY) {
            busy = 1;
        } else {
            busy = 0;
        }
        if (busy == 0) {
            M2C_FIELD(archive, volatile s32 *, 28) = (s32)(M2C_FIELD(archive, volatile s32 *, 28) | ARCHIVE_FLAG_BUSY);
            fs_irq_restore(irqState);
            if (M2C_FIELD(archive, s32 *, 88) & ARCHIVE_NOTIFY_MASK_START) {
                (*(void (**)(void *, s32))((u8 *)archive + 84))(node, ARCHIVE_NOTIFY_START);
            }
            irqState = fs_irq_disable();
            M2C_FIELD(node, volatile s32 *, 12) = (s32)(M2C_FIELD(node, volatile s32 *, 12) | ARCHIVE_FILE_FLAG_ACTIVE);
            if (M2C_FIELD(node, volatile s32 *, 12) & ARCHIVE_FILE_FLAG_NOW) {
                closeNow = 1;
            } else {
                closeNow = 0;
            }
            if (closeNow == 0) {
                fs_irq_restore(irqState);
                archive_service_files(node);
                return 1;
            }
            fs_irq_restore(irqState);
            goto done;
        }
    }
    if (M2C_FIELD(node, volatile s32 *, 12) & ARCHIVE_FILE_FLAG_NOW) {
        closeNow2 = 1;
    } else {
        closeNow2 = 0;
    }
    if (closeNow2 == 0) {
        fs_irq_restore(irqState);
        return 1;
    }
    do {
        fs_thread_wait((u8 *)node + 24);
    } while (!(M2C_FIELD(node, volatile s32 *, 12) & ARCHIVE_FILE_FLAG_ACTIVE));
    fs_irq_restore(irqState);
done:
    return func_02112d54(node);
}

/* Zero-initialize an archive request node (the 92-byte block shared by real
 * archives and the virtual overlay archive): clear the whole block, then reset
 * the state, op, result and wait fields. NOTE (same execution):
 * text_record_init, stat_buf_magic_influence_init and
 * sprite_attr_manager_base_init zero a block the same way with different sizes. */
void archive_request_node_init(void *node) {
    M2C_UNK mem_fill_bytes(void *, M2C_UNK, M2C_UNK);
    mem_fill_bytes(node, 0, ARCHIVE_FILE_NODE_SIZE);
    M2C_FIELD(node, s32 *, ARCHIVE_FILE_OP_OFF) = 0;
    M2C_FIELD(node, s32 *, ARCHIVE_FILE_STATE_OFF) = 0;
    M2C_FIELD(node, s32 *, ARCHIVE_FILE_WAIT_OFF) = 0;
    M2C_FIELD(node, s32 *, ARCHIVE_FILE_RESULT_OFF) = 0;
}

/* Look up a registered archive by name: hash the (up to 3-byte) name, disable
 * IRQs, walk the global registry comparing each handle's hash field, then restore
 * IRQs and return the matching handle (or NULL).
 * NOTE (same execution): no other function has byte-identical execution to this one. */
s32 archive_find_by_name(s32 name, s32 nameLen) {
    s32 fs_irq_disable();
    s32 fs_irq_restore(s32);
    s32 archive_name_hash(s32, s32);
    extern M2C_UNK g_archive_list;
    s32 nameHash;
    s32 irqState;
    void *arc;

    nameHash = archive_name_hash(name, nameLen);
    irqState = fs_irq_disable();
    arc = M2C_FIELD(&g_archive_list, void **, ARCHIVE_LIST_HEAD_OFF);
    while ((arc != NULL) && (M2C_FIELD(arc, s32 *, ARCHIVE_NAME_HASH_OFF) != nameHash)) {
        arc = M2C_FIELD(arc, void **, ARCHIVE_NEXT_OFF);
    }
    fs_irq_restore(irqState);
    return (s32)arc;
}

/* Register an archive handle in the global archive list under its name hash,
 * appending it at the tail; returns 1 when inserted, 0 if the name already
 * exists. NOTE (same execution): archive_find_by_name is the lookup half, and
 * archive_submit_request uses the same prev/next tail-append link pattern. */
s32 archive_register(void *archive, M2C_UNK name, M2C_UNK nameLen) {
    s32 fs_irq_disable();
    M2C_UNK fs_irq_restore(s32);
    s32 archive_name_hash(M2C_UNK, M2C_UNK);
    s32 archive_find_by_name(M2C_UNK, M2C_UNK);
    extern M2C_UNK g_archive_list;
    s32 irqState;
    s32 registered;
    void *next;
    void *cursor;

    registered = 0;
    irqState = fs_irq_disable();
    if (archive_find_by_name(name, nameLen) == 0) {
        cursor = M2C_FIELD(&g_archive_list, void **, ARCHIVE_LIST_HEAD_OFF);
        if (cursor == NULL) {
            M2C_FIELD(&g_archive_list, void **, ARCHIVE_LIST_HEAD_OFF) = archive;
            M2C_FIELD(&g_archive_list, void **, ARCHIVE_LIST_TAIL_OFF) = archive;
            M2C_FIELD(&g_archive_list, s32 *, 12) = 0;
            M2C_FIELD(&g_archive_list, s16 *, 10) = 0;
            M2C_FIELD(&g_archive_list, s16 *, 8) = 0;
        } else {
            next = M2C_FIELD(cursor, void **, ARCHIVE_NEXT_OFF);
            if (next != NULL) {
                do {
                    cursor = next;
                    next = M2C_FIELD(next, void **, ARCHIVE_NEXT_OFF);
                } while (next != NULL);
            }
            M2C_FIELD(cursor, void **, ARCHIVE_NEXT_OFF) = archive;
            M2C_FIELD(archive, void **, ARCHIVE_PREV_OFF) = cursor;
        }
        M2C_FIELD(archive, s32 *, ARCHIVE_NAME_HASH_OFF) = archive_name_hash(name, nameLen);
        registered = 1;
        M2C_FIELD(archive, s32 *, ARCHIVE_FLAGS_OFF) = (s32)(M2C_FIELD(archive, s32 *, ARCHIVE_FLAGS_OFF) | ARCHIVE_FLAG_REGISTERED);
    }
    fs_irq_restore(irqState);
    return registered;
}

/* Configure an archive handle's data layout and byte-copy callbacks: fill the
 * copy base, file-table location/count and read range, install the caller's
 * callbacks (or the default byte-copy pair) and mark the handle OPEN.
 * NOTE (same execution): the two default callbacks archive_default_read_cb and
 * archive_default_write_cb have the same execution (one msl_memcpy byte copy with the
 * source and destination swapped), and the +80 slot mirrors the +72 slot. */
s32 archive_configure_layout(void *archive, s32 copyBase, s32 tableBase, s32 tableCount,
                             s32 dataBase, s32 fileId, M2C_UNK *readCb, M2C_UNK *writeCb) {
    extern M2C_UNK archive_default_read_cb;
    extern M2C_UNK archive_default_write_cb;

    M2C_FIELD(archive, s32 *, ARCHIVE_COPY_BASE_OFF) = copyBase;
    M2C_FIELD(archive, s32 *, ARCHIVE_FILE_TABLE_COUNT_OFF) = tableCount;
    M2C_FIELD(archive, s32 *, ARCHIVE_TABLE_BASE_COPY_OFF) = tableBase;
    M2C_FIELD(archive, s32 *, ARCHIVE_FILE_TABLE_BASE_OFF) = M2C_FIELD(archive, s32 *, ARCHIVE_TABLE_BASE_COPY_OFF);
    M2C_FIELD(archive, s32 *, ARCHIVE_STAGED_FILE_ID_OFF) = fileId;
    M2C_FIELD(archive, s32 *, ARCHIVE_DATA_BASE_OFF) = dataBase;
    M2C_FIELD(archive, s32 *, ARCHIVE_STAGED_COUNT_OFF) = dataBase;
    M2C_FIELD(archive, M2C_UNK **, ARCHIVE_READ_CB_OFF) = (readCb != NULL) ? readCb : &archive_default_read_cb;
    M2C_FIELD(archive, M2C_UNK **, ARCHIVE_WRITE_CB_OFF) = (writeCb != NULL) ? writeCb : &archive_default_write_cb;
    M2C_FIELD(archive, M2C_UNK **, ARCHIVE_ACTIVE_CB_OFF) = M2C_FIELD(archive, M2C_UNK **, ARCHIVE_READ_CB_OFF);
    M2C_FIELD(archive, s32 *, ARCHIVE_RESULT_PTR_OFF) = 0;
    M2C_FIELD(archive, s32 *, ARCHIVE_FLAGS_OFF) = M2C_FIELD(archive, s32 *, ARCHIVE_FLAGS_OFF) | ARCHIVE_FLAG_OPEN;
    return 1;
}

/* Stage the descriptor's two overlay-table source regions into `destBase` (a
 * caller buffer of `bufSize` bytes): return the 32-byte-aligned space required,
 * and only when it fits, align the destination, read region A then region B via
 * an archive request (zero-filling a region whose read fails), record the
 * destination and completion callback, and flag the descriptor as loaded.
 * NOTE (same execution): fs_overlay_info_load_from_archive and fs_overlay_info_load issue the same
 * archive_read_range_begin + archive_read_sync + archive_read_finish sequence. */
s32 fs_overlay_load_table_regions(s32 *desc, s32 destBase, s32 bufSize) {
    void archive_request_init_idle(void *);
    s32 archive_read_range_begin(void *, s32, s32, s32, s32);
    void archive_read_sync(s32, s32, s32);
    s32 archive_read_finish(void *);
    s32 mem_fill_bytes(void *, s32, s32);
    void fs_overlay_copy_complete(void);
    u32 needed;
    u32 dest;
    u8 request[72];
    needed = (M2C_FIELD(desc, u32 *, OVERLAY_DESC_REGION_A_SIZE) + M2C_FIELD(desc, u32 *, OVERLAY_DESC_REGION_B_SIZE) + 63) & ~31;
    if (needed <= (u32)bufSize) {
        dest = (destBase + 31) & ~31;
        archive_request_init_idle(request);
        if (archive_read_range_begin(request, (s32)desc, M2C_FIELD(desc, u32 *, OVERLAY_DESC_REGION_A_OFF), M2C_FIELD(desc, u32 *, OVERLAY_DESC_REGION_A_OFF) + M2C_FIELD(desc, u32 *, OVERLAY_DESC_REGION_A_SIZE), -1)) {
            if (((s32 (*)(void *, u32, u32))archive_read_sync)(request, dest, M2C_FIELD(desc, u32 *, OVERLAY_DESC_REGION_A_SIZE)) < 0)
                mem_fill_bytes((void *)dest, 0, M2C_FIELD(desc, u32 *, OVERLAY_DESC_REGION_A_SIZE));
            archive_read_finish(request);
        }
        M2C_FIELD(desc, u32 *, OVERLAY_DESC_REGION_A_OFF) = dest;
        dest += M2C_FIELD(desc, u32 *, OVERLAY_DESC_REGION_A_SIZE);
        if (archive_read_range_begin(request, (s32)desc, M2C_FIELD(desc, u32 *, OVERLAY_DESC_REGION_B_OFF), M2C_FIELD(desc, u32 *, OVERLAY_DESC_REGION_B_OFF) + M2C_FIELD(desc, u32 *, OVERLAY_DESC_REGION_B_SIZE), -1)) {
            if (((s32 (*)(void *, u32, u32))archive_read_sync)(request, dest, M2C_FIELD(desc, u32 *, OVERLAY_DESC_REGION_B_SIZE)) < 0)
                mem_fill_bytes((void *)dest, 0, M2C_FIELD(desc, u32 *, OVERLAY_DESC_REGION_B_SIZE));
            archive_read_finish(request);
        }
        M2C_FIELD(desc, u32 *, OVERLAY_DESC_REGION_B_OFF) = dest;
        M2C_FIELD(desc, u32 *, OVERLAY_DESC_DEST_BASE) = destBase;
        M2C_FIELD(desc, void (**)(void), OVERLAY_DESC_CALLBACK) = fs_overlay_copy_complete;
        M2C_FIELD(desc, u32 *, OVERLAY_DESC_FLAGS) |= OVERLAY_DESC_FLAG_LOADED;
    }
    return needed;
}

/* Suspend the archive's file service with interrupts off: when it is not already
 * suspended, mark it WAITING; if a file is currently being serviced, raise SHUTDOWN
 * and park on the service wait object until that flag clears.  Returns 1 when this
 * call acquired the suspension.  NOTE (same execution): no byte-identical twin, but
 * the disable/yield/restore loop is the same one archive_wait_request and the close
 * tail of archive_submit_request run on a request node's +12 flags instead of the
 * archive's +28 flags. */
s32 archive_suspend_service(void *archive) {
    M2C_UNK fs_thread_wait(void *);
    s32 fs_irq_disable();
    M2C_UNK fs_irq_restore(s32);
    volatile s32 *flags = (volatile s32 *)((u8 *)archive + ARCHIVE_FLAGS_OFF);
    s32 irq_cookie, old_flags, waiting, busy, shutdown_still_set, acquired, clear, set;
    irq_cookie = fs_irq_disable();
    if (*flags & ARCHIVE_FLAG_WAITING)
        waiting = 1;
    else
        waiting = 0;
    if (waiting == 0)
        acquired = 1;
    else
        acquired = 0;
    if (acquired != 0) {
        if (*flags & ARCHIVE_FLAG_BUSY)
            busy = 1;
        else
            busy = 0;
        old_flags = *flags;
        if (busy != 0) {
            *flags = old_flags | ARCHIVE_FLAG_SHUTDOWN;
            clear = 0;
            set = 1;
            do {
                fs_thread_wait((u8 *)archive + ARCHIVE_SERVICE_WAIT_OFF);
                if (*flags & ARCHIVE_FLAG_SHUTDOWN)
                    shutdown_still_set = set;
                else
                    shutdown_still_set = clear;
            } while (shutdown_still_set != 0);
        } else
            *flags = old_flags | ARCHIVE_FLAG_WAITING;
    }
    fs_irq_restore(irq_cookie);
    return acquired;
}

/* Resume archive file service when it has been suspended with the WAITING flag:
 * with interrupts off, clear WAITING and service the next ready file (restoring
 * interrupts before the service call); if it was not suspended, just return 1.
 * NOTE (same execution): the clear-flag / next-file / service tail is shared with
 * archive_complete_pending_request and func_02112d54. */
s32 archive_resume_service(void *archive) {
    s32 fs_irq_disable();
    M2C_UNK fs_irq_restore(s32);
    s32 file;
    s32 irqState;
    s32 wasWaiting;
    s32 alreadyRunning;

    file = 0;
    irqState = fs_irq_disable();
    if (M2C_FIELD(archive, s32 *, ARCHIVE_FLAGS_OFF) & ARCHIVE_FLAG_WAITING) {
        wasWaiting = 1;
    } else {
        wasWaiting = file;
    }
    if (wasWaiting == 0) {
        alreadyRunning = 1;
    } else {
        alreadyRunning = 0;
    }
    if (alreadyRunning == 0) {
        M2C_FIELD(archive, s32 *, ARCHIVE_FLAGS_OFF) &= ~ARCHIVE_FLAG_WAITING;
        file = archive_service_next_file(archive);
    }
    fs_irq_restore(irqState);
    if (file != 0) {
        archive_service_files(file);
    }
    return alreadyRunning;
}

/* Install an archive's notification callback and event mask (+84/+88): clearing
 * either one clears both, so the callback is never active without a mask.
 * NOTE (same execution): the callback slot and mask written here are the pair the
 * service paths read to dispatch START/END events (archive_service_files and the
 * archive_request completion path). */
void archive_set_notify_callback(void *archive, s32 callback, s32 eventMask) {
    s32 cb;
    s32 mask;

    cb = callback;
    mask = eventMask;
    if (mask == 0) {
        cb = 0;
    } else if (cb == 0) {
        mask = 0;
    }
    M2C_FIELD(archive, s32 *, ARCHIVE_NOTIFY_CALLBACK_OFF) = cb;
    M2C_FIELD(archive, s32 *, ARCHIVE_NOTIFY_MASK_OFF) = mask;
}

/* Finish a pending archive request: a deferred op clears its pending flag,
 * closes the current file with the result and starts servicing the next file;
 * an immediate (NOW) op records the result on the file node, clears its pending
 * flag and wakes waiters. NOTE (same execution): the deferred/immediate close
 * and result paths mirror archive_request's other_result block, while the
 * close-then-service tail is shared with archive_close_request (func_02112d54). */
void archive_complete_pending_request(M2C_UNK archive, s32 result) {
    s32 deferred;
    if (M2C_FIELD(archive, volatile s32 *, ARCHIVE_FLAGS_OFF) & ARCHIVE_FLAG_DEFERRED_PENDING)
        deferred = 1;
    else
        deferred = 0;
    if (deferred != 0) {
        s32 flags = M2C_FIELD(archive, volatile s32 *, ARCHIVE_FLAGS_OFF);
        void *file = M2C_FIELD(archive, void **, 36);
        M2C_FIELD(archive, s32 *, ARCHIVE_FLAGS_OFF) = flags & ~ARCHIVE_FLAG_DEFERRED_PENDING;
        archive_close_file(file, result);
        file = (void *)archive_service_next_file(archive);
        if (file != 0)
            archive_service_files(file);
    } else {
        void *file = M2C_FIELD(archive, void **, 36);
        s32 irqState = fs_irq_disable();
        M2C_FIELD(file, s32 *, ARCHIVE_FILE_RESULT_OFF) = result;
        M2C_FIELD(archive, s32 *, ARCHIVE_FLAGS_OFF) &= ~ARCHIVE_FLAG_IMMEDIATE_PENDING;
        fs_wait_queue_wake_all((u8 *)archive + ARCHIVE_PENDING_WAIT_OFF);
        fs_irq_restore(irqState);
    }
}

void overlay_archive_init_once(s32 fileId) {
    void overlay_archive_init(s32);

    /* Boot the archive-backed overlay loader at most once: claim the guard, then hand
     * the overlay file id to overlay_archive_init. NOTE (same execution): the
     * test-guarded, set-then-initialise pattern is shared with sound_cmd_system_init
     * and hud_sound_system_init; camera_enter_alternate_view uses the complementary
     * "if already set, return" form of the same guard. */
    if (g_overlay_archive_initialized == 0) {
        g_overlay_archive_initialized = 1;
        overlay_archive_init(fileId);
    }
}

/* Reset an archive request node to its idle state: unlink it, clear the owner,
 * state, wait object and unused word, and set its op to ARCHIVE_OP_NONE so the
 * caller can submit a new request on the same block.
 * NOTE (same execution): no byte-identical twin; fs_msg_queue_init and
 * archive_request_node_init clear similar blocks but touch different fields. */
void archive_request_init_idle(void *request) {
    M2C_FIELD(request, s32 *, ARCHIVE_FILE_PREV_OFF) = 0;
    M2C_FIELD(request, s32 *, ARCHIVE_FILE_NEXT_OFF) = 0;
    M2C_FIELD(request, s32 *, 28) = 0;
    M2C_FIELD(request, s32 *, ARCHIVE_FILE_WAIT_OFF) = 0;
    M2C_FIELD(request, s32 *, ARCHIVE_FILE_ARCHIVE_OFF) = 0;
    M2C_FIELD(request, s32 *, ARCHIVE_FILE_OP_OFF) = ARCHIVE_OP_NONE;
    M2C_FIELD(request, s32 *, ARCHIVE_FILE_STATE_OFF) = 0;
}

/* Set up a path-search request: honour a leading '/' for the root, resolve an
 * optional "n:" archive prefix to a registered archive, then store the
 * remaining path, the wanted result kind and the result pointer before
 * submitting archive op 4. NOTE (same execution): no byte-identical sibling;
 * archive_resolve_path is the op-4 handler that consumes this request. */
s32 archive_begin_path_search(void *search, u8 *path, void *fileResult, void *dirResult) {
    s32 archive_submit_request(void *, s32);
    ArchiveDirPos pos;
    s32 i;
    void *arc;
    s32 open;
    u8 ch;

    if (*path == '/' || *path == '\\') {
        pos.arc = g_current_path.arc;
        pos.dir_id = 0;
        pos.offset = 0;
        pos.pad = 0;
        path++;
    } else {
        pos = g_current_path;
        for (i = 0; i <= 3; i++) {
            ch = path[i];
            if (ch == 0 || ch == '/' || ch == '\\')
                break;
            if (ch == ':') {
                arc = (void *)archive_find_by_name((s32)path, i);
                if (arc == 0)
                    return 0;
                if (M2C_FIELD(arc, s32 *, 28) & ARCHIVE_FLAG_OPEN)
                    open = 1;
                else
                    open = 0;
                if (open == 0)
                    return 0;
                pos.arc = arc;
                pos.offset = 0;
                pos.pad = 0;
                pos.dir_id = 0;
                path += i + 1;
                if (*path == '/' || *path == '\\')
                    path++;
                break;
            }
        }
    }
    M2C_FIELD(search, void **, 8) = pos.arc;
    M2C_FIELD(search, u8 **, 60) = path;
    M2C_FIELD(search, ArchiveDirPos *, 48) = pos;
    if (dirResult != 0) {
        M2C_FIELD(search, s32 *, 64) = 1;
        M2C_FIELD(search, s32 *, 68) = dirResult;
    } else {
        M2C_FIELD(search, s32 *, 64) = 0;
        M2C_FIELD(search, s32 *, 68) = fileResult;
    }
    return archive_submit_request(search, FS_ARCHIVE_OP_SEARCH_PATH);
}
