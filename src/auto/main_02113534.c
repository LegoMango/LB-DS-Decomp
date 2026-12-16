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

/* The symbol func_021139a8 is the overlay archive's notification stub for an
 * absent overlay header; it can't be renamed in the symbol table, so call it by
 * this alias here. */
#define overlay_archive_absent_notify_cb func_021139a8

s32 fs_irq_disable(void);
void archive_service_files(void *);
s32 func_02112d54(void *);

s32 func_02113534(M2C_UNK arg0, s32 arg1, s32 arg2, s32 arg3) {
    register M2C_UNK p = arg0;
    register long len = arg2;
    register long async = arg3;
    s32 pos = M2C_FIELD(p, s32 *, 44);
    s32 max_len = M2C_FIELD(p, s32 *, 40) - pos;
    M2C_FIELD(p, s32 *, 48) = arg1;
    if (len > max_len) len = max_len;
    if (len < 0) len = 0;
    M2C_FIELD(p, s32 *, 52) = arg2;
    M2C_FIELD(p, s32 *, 56) = len;
    if (async == 0) M2C_FIELD(p, s32 *, 12) |= 4;
    func_02112d98(p, 0);
    if (async == 0) {
        if (func_0211372c(p) != 0) len = M2C_FIELD(p, s32 *, 44) - pos;
        else len = -1;
    }
    return len;
}

/* Resolve `path` to an (archive, fileId) pair written into `fileRef`: build a
 * temporary notify request on the stack, start a path search with no separate
 * directory-result slot, and return 1 iff the search was submitted.
 * NOTE (same execution): no byte-identical twin is known; archive_file_exists
 * wraps the same init/search pair but also finishes the read immediately. */
s32 archive_find_file_by_path(void *fileRef, void *path) {
    u8 request[72];
    archive_request_init_idle(request);
    return archive_begin_path_search(request, path, fileRef, 0) != 0;
}

/* Stage a caller-supplied byte range [start, end] with its file id on an archive
 * request node and submit it as op 7; on success mark the read phase staged.
 * Returns 0 when the request cannot be submitted, 1 otherwise.
 * NOTE (same execution): archive_begin_file_read shares the submit/phase-update
 * tail but stages a file id with op 6; no byte-identical whole-function twin. */
s32 archive_read_range_begin(void *request, s32 archive, s32 start, s32 end, s32 fileId) {
    M2C_FIELD(request, s32 *, ARCHIVE_REQUEST_ARCHIVE_OFF) = archive;
    M2C_FIELD(request, s32 *, ARCHIVE_READ_FILE_ID_OFF) = fileId;
    M2C_FIELD(request, s32 *, ARCHIVE_READ_START_OFF) = start;
    M2C_FIELD(request, s32 *, ARCHIVE_READ_END_OFF) = end;
    if (archive_submit_request(request, ARCHIVE_OP_SET_READ_RANGE) == 0) {
        return 0;
    }
    M2C_FIELD(request, s32 *, ARCHIVE_FILE_STATE_OFF) = (s32)((M2C_FIELD(request, s32 *, ARCHIVE_FILE_STATE_OFF) | ARCHIVE_FILE_FLAG_READ_STAGED) & ~ARCHIVE_FILE_FLAG_READ_BIT5);
    return 1;
}

/* Stage a file-id read on an archive request node and submit it as op 6.  The
 * first word is the archive handle (also primed into the staged start offset,
 * which the op-6 handler overwrites with the file record's value); the second
 * is the file id staged at +52.  On success the node's read phase advances to
 * "staged".  NOTE (same execution): no byte-identical twin —
 * archive_read_range_begin shares only the submit/phase-update tail, staging a
 * full range with op 7 instead of a file id. */
s32 archive_begin_file_read(void *request, volatile s32 archiveHandle, volatile s32 fileId, ...) {
    s32 handle = archiveHandle;
    if (handle == 0)
        return 0;
    M2C_FIELD(request, s32 *, ARCHIVE_REQUEST_ARCHIVE_OFF) = handle;
    M2C_FIELD(request, s32 *, ARCHIVE_READ_START_OFF) = handle;
    M2C_FIELD(request, s32 *, ARCHIVE_READ_COUNT_OFF) = fileId;
    if (archive_submit_request(request, ARCHIVE_OP_BEGIN_FILE_READ) == 0)
        return 0;
    M2C_FIELD(request, s32 *, ARCHIVE_FILE_STATE_OFF) = (M2C_FIELD(request, s32 *, ARCHIVE_FILE_STATE_OFF) | ARCHIVE_FILE_FLAG_READ_STAGED) & ~ARCHIVE_FILE_FLAG_READ_BIT5;
    return 1;
}

/* Resolve the path in the incoming second argument register to an
 * (archive, fileId) pair and start a file read on `request`, returning 1 only
 * when both steps succeed.  NOTE (same execution): item_archive_open calls the
 * same archive_find_file_by_path / archive_begin_file_read pair and then caches
 * the archive tables; archive_read_range_begin shares only the submit tail. */
s32 archive_read_file_by_path(void *request) {
    ArchiveFileRef fileRef;

    if (((s32 (*)(void *))archive_find_file_by_path)(&fileRef) != 0 &&
        ((s32 (*)(void *, ArchiveFileRef))archive_begin_file_read)(request, fileRef) != 0) {
        return 1;
    }
    return 0;
}

/* Tear down a completed file read: submit op 8 (a no-op finish handler), then reset
 * the request node by clearing its archive handle, stamping the idle op and clearing
 * both read-phase bits in its +12 state.
 * NOTE (same execution): no byte-identical twin. archive_read_range_begin and
 * archive_begin_file_read share the submit-then-update-tail pattern, and
 * archive_request_init_idle stamps the same idle op and clears the same handle. */
s32 archive_read_finish(void *request) {
    s32 archive_submit_request(void *, s32);
    if (archive_submit_request(request, ARCHIVE_OP_READ_FINISH) == 0) {
        return 0;
    }
    M2C_FIELD(request, s32 *, ARCHIVE_REQUEST_ARCHIVE_OFF) = 0;
    M2C_FIELD(request, s32 *, ARCHIVE_FILE_OP_OFF) = ARCHIVE_OP_NONE;
    M2C_FIELD(request, s32 *, ARCHIVE_FILE_STATE_OFF) =
        (s32)(M2C_FIELD(request, s32 *, ARCHIVE_FILE_STATE_OFF) &
              ~(ARCHIVE_FILE_FLAG_READ_STAGED | ARCHIVE_FILE_FLAG_READ_BIT5));
    return 1;
}

/* Waits for a submitted archive request node to complete.  IRQs stay disabled
 * across the decision: while the node is still SUBMITTED, it either forces an
 * immediate close (NOW) and yields until ACTIVE, or just yields until SUBMITTED
 * clears; a forced close goes through archive_close_request, otherwise the node's
 * +20 result word decides success.  NOTE (same execution): no byte-identical twin —
 * archive_suspend_service and the close tail of archive_submit_request run the same
 * disable/yield/restore loop but on the archive's +28 flags, not this node's +12. */
s32 archive_wait_request(void *request) {
    M2C_UNK fs_scheduler_yield(void *);
    s32 irq_state;
    s32 pending;
    s32 pending_again;
    s32 force_close;

    force_close = 0;
    irq_state = fs_irq_disable();
    if (M2C_FIELD(request, s32 *, ARCHIVE_FILE_STATE_OFF) & ARCHIVE_FILE_FLAG_SUBMITTED) {
        pending = 1;
    } else {
        pending = force_close;
    }
    if (pending != 0) {
        if (!(*(volatile s32 *)((u8 *)request + ARCHIVE_FILE_STATE_OFF) &
              (ARCHIVE_FILE_FLAG_NOW | ARCHIVE_FILE_FLAG_ACTIVE))) {
            force_close = 1;
        } else {
            force_close = 0;
        }
        if (force_close != 0) {
            *(volatile s32 *)((u8 *)request + ARCHIVE_FILE_STATE_OFF) =
                *(volatile s32 *)((u8 *)request + ARCHIVE_FILE_STATE_OFF) | ARCHIVE_FILE_FLAG_NOW;
            do {
                fs_scheduler_yield((u8 *)request + ARCHIVE_FILE_WAIT_OFF);
            } while (!(M2C_FIELD(request, s32 *, ARCHIVE_FILE_STATE_OFF) & ARCHIVE_FILE_FLAG_ACTIVE));
        } else {
            s32 clear = 0;
            s32 set = 1;
            do {
                fs_scheduler_yield((u8 *)request + ARCHIVE_FILE_WAIT_OFF);
                if (M2C_FIELD(request, s32 *, ARCHIVE_FILE_STATE_OFF) & ARCHIVE_FILE_FLAG_SUBMITTED) {
                    pending_again = set;
                } else {
                    pending_again = clear;
                }
            } while (pending_again != 0);
        }
    }
    fs_irq_restore(irq_state);
    if (force_close != 0) {
        return archive_close_request(request);
    }
    if (M2C_FIELD(request, s32 *, ARCHIVE_FILE_RESULT_OFF) == 0) {
        return 1;
    }
    return 0;
}

/* Cancel a still-submitted archive request: with IRQs masked, if the request's
 * +12 state still has the SUBMITTED bit, set its CLOSE flag and mark the owning
 * archive's +28 node-list flags dirty so the service loop closes it at once.
 * NOTE (same execution): no byte-identical twin exists. archive_wait_request
 * reads the same +12 state bits but runs a different wait/close flow. */
void archive_request_cancel(void *request) {
    s32 pending;
    void *archive;
    s32 irqState;

    irqState = fs_irq_disable();
    if (M2C_FIELD(request, s32 *, ARCHIVE_FILE_STATE_OFF) & ARCHIVE_FILE_FLAG_SUBMITTED) {
        pending = 1;
    } else {
        pending = 0;
    }
    if (pending != 0) {
        M2C_FIELD(request, s32 *, ARCHIVE_FILE_STATE_OFF) |= ARCHIVE_FILE_FLAG_CLOSE;
        archive = M2C_FIELD(request, void **, ARCHIVE_REQUEST_ARCHIVE_OFF);
        M2C_FIELD(archive, s32 *, ARCHIVE_FLAGS_OFF) |= ARCHIVE_FLAG_LIST_DIRTY;
    }
    fs_irq_restore(irqState);
}

/* Start a non-blocking archive read: hand the reader/request node, destination
 * buffer and requested byte count to the shared read core with its async flag
 * set to 1, so it submits the request without waiting for completion.  The
 * core's byte count (or -1) comes back in r0.
 * NOTE (same execution): archive_read_sync is the identical one-call wrapper
 * with the async flag hard-wired to 0; both tail-call func_02113534. */
void archive_read_data_async(M2C_UNK request, M2C_UNK buffer, M2C_UNK byteCount) {
    M2C_UNK func_02113534(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    func_02113534(request, buffer, byteCount, 1);
}

/* Synchronous archive read: tail-call the read helper with the sync flag so it
 * stages a byte-range read from `request` into `buffer` and waits for completion,
 * returning the number of bytes transferred.
 * NOTE (same execution): archive_read_data_async runs the same one-call thunk, but
 * passes ARCHIVE_READ_ASYNC so the transfer is submitted without waiting. */
void archive_read_sync(M2C_UNK request, M2C_UNK buffer, M2C_UNK byteCount) {
    func_02113534(request, buffer, byteCount, ARCHIVE_READ_SYNC);
}

s32 archive_reader_seek(void *reader, s32 offset, s32 origin) {
    s32 limit;

    /* Move a reader's position relative to its start, current position or end, clamp it
       into the reader's [start, end] byte range, and store it. Returns 0 for an unknown
       origin. NOTE (same execution): no byte-identical twin; the start/end/current triple
       is also read by mods_archive_stream_construct to derive a stream's size and length,
       and archive_reader_read advances the same reader through its callback, but neither
       performs this origin-dispatch plus clamp. */
    switch (origin) {
    case ARCHIVE_SEEK_SET:
        offset += M2C_FIELD(reader, s32 *, ARCHIVE_READER_START_OFF);
        break;
    case ARCHIVE_SEEK_CUR:
        offset += M2C_FIELD(reader, s32 *, ARCHIVE_READER_POS_OFF);
        break;
    case ARCHIVE_SEEK_END:
        offset += M2C_FIELD(reader, s32 *, ARCHIVE_READER_END_OFF);
        break;
    default:
        return 0;
    }
    limit = M2C_FIELD(reader, s32 *, ARCHIVE_READER_START_OFF);
    if (offset < limit) {
        offset = limit;
    }
    limit = M2C_FIELD(reader, s32 *, ARCHIVE_READER_END_OFF);
    if (offset > limit) {
        offset = limit;
    }
    M2C_FIELD(reader, s32 *, ARCHIVE_READER_POS_OFF) = offset;
    return 1;
}

/* Completion callback for an asynchronous overlay file read: close the archive's
 * pending request with result 0, or OVERLAY_READ_ABORT_RESULT when a channel-14
 * graphics reset is in progress. NOTE (same execution): no byte-identical twin;
 * selected_unit_exists_at shares the flag-to-0/1 branch shape but returns the
 * value instead of completing a request. */
void overlay_file_read_complete(M2C_UNK archive) {
    void archive_complete_pending_request(M2C_UNK, M2C_UNK);
    s32 channel14_reset_is_busy(void);
    s32 result;

    if (channel14_reset_is_busy() != 0) {
        result = OVERLAY_READ_ABORT_RESULT;
    } else {
        result = 0;
    }
    archive_complete_pending_request(archive, result);
}

s32 overlay_archive_read_cb(s32 archive, s32 dst, s32 sourceOffset) {
    extern s32 g_overlay_load_state;
    s32 unused;

    /* Read callback installed on the virtual overlay archive: start an asynchronous
     * file transfer for the file id cached in the overlay loader state, using the
     * requested destination and source offset, and return 6 so archive_reader_read
     * waits until overlay_file_read_complete closes the pending request.
     * NOTE (same execution): no byte-identical twin; the sibling callbacks
     * overlay_archive_absent_read_cb and overlay_archive_write_cb do have the same execution as each other. */
    func_021177f4(M2C_FIELD(&g_overlay_load_state, s32 *, OVERLAY_STATE_FILE_ID), sourceOffset, dst, unused, overlay_file_read_complete, archive, 1);
    return 6;
}

/* Write callback installed on the virtual overlay archive: the archive is
 * read-only, so a write is a no-op that reports success (1).
 * NOTE (same execution): overlay_archive_absent_read_cb (the read callback used when the overlay
 * header is absent) has the same stub execution. */
s32 overlay_archive_write_cb(void) {
    return 1;
}

/* Services events from the virtual overlay archive.  The file-access begin/end
 * events lock or unlock file I/O with the overlay loader's lock id (the low 16
 * bits of its state block); other events only report a value.  NOTE (same
 * execution): no byte-identical twin — the sibling overlay callbacks
 * overlay_archive_absent_read_cb, overlay_archive_write_cb and overlay_archive_read_cb answer a single event with a
 * constant and never touch file I/O.
 */
s32 overlay_event_handler(s32 archive, s32 event) {
    M2C_UNK overlay_file_io_lock(u16);
    M2C_UNK overlay_file_io_unlock(u16);
    extern s32 g_overlay_load_state;

    switch (event) {
    case OVERLAY_EVENT_IO_BEGIN:
        overlay_file_io_lock((u16)g_overlay_load_state);
        return 0;
    case OVERLAY_EVENT_IO_END:
        overlay_file_io_unlock((u16)g_overlay_load_state);
        return 0;
    case OVERLAY_EVENT_QUERY:
        return 4;
    default:
        return 8;
    }
}

/* Read callback installed on the virtual overlay archive when the overlay header
 * is absent: there is nothing to copy, so it only reports success (1).
 * NOTE (same execution): the archive's overlay_archive_write_cb has the identical
 * "mov r0,#1; bx lr" body. */
s32 overlay_archive_absent_read_cb(void) {
    return 1;
}

/* Notification callback installed on the virtual overlay archive when the
 * overlay header is absent: it answers every event with 4 (the same "absent"
 * report overlay_event_handler gives the query event).
 * NOTE (same execution): no byte-identical twin; overlay_event_handler's QUERY
 * case also returns 4, but it dispatches on the event code instead. */
s32 func_021139a8(void) {
    return 4;
}

/* overlay_archive_init: 96.6% (score 275). All control flow, calls and data references are exact;
 * the only diff is MWCC's register allocation: the target keeps the constant header
 * 0x027ffc40 in callee-saved r4 across archive_set_notify_callback and reliteralizes nothing, while
 * DS/2.0/sp2p2 rematerializes it into r3 with one extra ldr (and a {r3,lr} frame).
 * Execution is identical. The callbacks overlay_archive_absent_read_cb and overlay_archive_write_cb have the same
 * execution (both `s32 f(void) { return 1; }`).
 */
void overlay_archive_init(s32 arg0) {
s32 alloc_lock_id(void);
void file_io_state_init(void);
extern s32 g_overlay_load_state;
extern s32 g_overlay_load_desc;
extern s32 data_02150200;
const u8 *header;
s32 a,b;
M2C_FIELD(&g_overlay_load_state,s32*,4)=arg0;
g_overlay_load_state=alloc_lock_id();
M2C_FIELD(&g_overlay_load_state,s32*,8)=0;
M2C_FIELD(&g_overlay_load_state,s32*,12)=0;
M2C_FIELD(&g_overlay_load_state,s32*,16)=0;
M2C_FIELD(&g_overlay_load_state,s32*,20)=0;
file_io_state_init();
archive_request_node_init(&g_overlay_load_desc);
archive_register(&g_overlay_load_desc,(s32)&data_02150200,3);
header=(const u8 *)0x027ffc40;
if(*(const u16 *)header==2) {
M2C_FIELD(&g_overlay_load_state,s32*,8)=-1;
M2C_FIELD(&g_overlay_load_state,s32*,12)=0;
M2C_FIELD(&g_overlay_load_state,s32*,16)=-1;
M2C_FIELD(&g_overlay_load_state,s32*,20)=0;
((void (*)(void *,s32))archive_set_notify_callback)(&g_overlay_load_desc,(s32)overlay_archive_absent_notify_cb);
archive_configure_layout(&g_overlay_load_desc,0,0,0,0,0,(M2C_UNK *)overlay_archive_absent_read_cb,(M2C_UNK *)overlay_archive_write_cb);
return;
}
archive_set_notify_callback(&g_overlay_load_desc,(s32)overlay_event_handler,1538);
a=M2C_FIELD(header,s32*,512);
if(a!=-1 && a!=0 && (b=M2C_FIELD(header,s32*,520))!=-1 && b!=0) {
archive_configure_layout(&g_overlay_load_desc,0,b,M2C_FIELD(header,s32*,524),a,M2C_FIELD(header,s32*,516),(M2C_UNK *)overlay_archive_read_cb,(M2C_UNK *)overlay_archive_write_cb);
}
}
/* Set the overlay loader's current file id under IRQ lock (overlay_set_load_mode):
 * suspend the overlay archive service, replace g_overlay_load_state's file id with
 * the new one, resume the service if the suspension was acquired, and return the
 * previous file id. NOTE (same execution): the IRQ-disable / suspend / set /
 * resume / IRQ-restore shape mirrors the other archive-service mode setters. */
s32 func_02113af8(s32 fileId) {
    extern s32 g_overlay_load_state;
    extern s32 g_overlay_load_desc;
    s32 irqState;
    s32 previousFileId;
    s32 acquired;

    irqState = fs_irq_disable();
    previousFileId = M2C_FIELD(&g_overlay_load_state, s32 *, OVERLAY_STATE_FILE_ID);
    acquired = archive_suspend_service(&g_overlay_load_desc);
    M2C_FIELD(&g_overlay_load_state, s32 *, OVERLAY_STATE_FILE_ID) = fileId;
    if (acquired != 0) {
        archive_resume_service(&g_overlay_load_desc);
    }
    fs_irq_restore(irqState);
    return previousFileId;
}

/* Stage the virtual overlay archive's two table regions into a caller buffer via
 * g_overlay_load_desc.  Called with (0, 0) it only queries the required byte count
 * (left in the result register by the callee); with a real buffer it stages both
 * regions.  NOTE (same execution): a thin wrapper around
 * fs_overlay_load_table_regions, as used by archive_stream_system_init's
 * size-query-then-load sequence. */
void overlay_tables_load(s32 destBase, s32 bufSize) {
    s32 fs_overlay_load_table_regions(s32 *, s32, s32);
    extern s32 g_overlay_load_desc;

    fs_overlay_load_table_regions(&g_overlay_load_desc, destBase, bufSize);
}

/* Return an overlay's payload byte size: when the descriptor's flags mark the data
 * inline/compressed, use the 24-bit size packed into the flags word; otherwise use
 * the explicit size at OVERLAY_LOAD_DATA_SIZE.
 * NOTE (same execution): no byte-identical twin — fs_overlay_load_data and
 * fs_overlay_finalize_load both call this on the same descriptor. */
u32 overlay_desc_data_size(void *desc) {
    OverlayLoadDesc *d = (OverlayLoadDesc *)desc;
    if (d->loadFlags & OVERLAY_LOAD_COMPRESSED) {
        return d->inlineDataSize;
    }
    return *(u32 *)((u8 *)desc + OVERLAY_LOAD_DATA_SIZE);
}

/* Prepare an overlay's destination before the file read: invalidate the I- and
 * D-caches over the whole destination range, then zero the trailing bss portion
 * that the archive file does not supply.
 * NOTE (same execution): no byte-identical twin; fs_overlay_finalize_load flushes
 * the same destination range with clean_invalidate_dcache_range after the read. */
void overlay_dest_prepare(void *desc) {
    M2C_UNK invalidate_dcache_range(s32, s32);
    M2C_UNK invalidate_icache_range(s32, s32);
    s32 destStart;
    s32 dataSize;
    s32 totalSize;

    destStart = M2C_FIELD(desc, s32 *, OVERLAY_LOAD_DEST_START);
    dataSize = M2C_FIELD(desc, s32 *, OVERLAY_LOAD_DATA_SIZE);
    totalSize = dataSize + M2C_FIELD(desc, s32 *, OVERLAY_LOAD_BSS_SIZE);
    invalidate_icache_range(destStart, totalSize);
    invalidate_dcache_range(destStart, totalSize);
    mem_fill_bytes(destStart + dataSize, 0, totalSize - dataSize);
}

/* Build the (archive handle, file id) pair handed to archive_begin_file_read to
 * start an overlay data read: the archive is the global overlay-load descriptor
 * and the file id is the word at +24 of the overlay-info descriptor.
 * NOTE (same execution): archive_find_file_by_path fills the same ArchiveFileRef
 * (archive handle + file id), only resolving it from a path instead of from an
 * overlay-info block; no byte-identical whole-function twin exists. */
void overlay_archive_file_pair(ArchiveFileRef *fileRef, void *overlayInfo) {
    extern s32 g_overlay_load_desc;
    ArchiveFileRef sp;
    sp.archive = (s32)&g_overlay_load_desc;
    sp.fileId = M2C_FIELD(overlayInfo, s32 *, OVERLAY_INFO_FILE_ID);
    *fileRef = sp;
}
