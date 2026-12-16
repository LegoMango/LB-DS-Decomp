/* 34 functions from 0x020EFB00 to 0x020F0ACC (main), found by ds-decomp. */
#include "common.h"

/* Removes `node` from the compact doubly-linked list `list`, clears the node's links,
 * decrements the list's element count and returns the node. The list stores head +0,
 * tail +4 and an s32 count +8; each node's next link is +0 and prev link is +4.
 * NOTE (same execution): d_list_remove runs the same unlink algorithm at different
 * offsets (+4/+8/+12), so the two are not byte-identical twins. */
void *c_list_remove(void *list, void *node) {
    void **prev;
    void *next;

    prev = M2C_FIELD(node, void ***, C_LIST_NODE_PREV);
    next = M2C_FIELD(node, void **, C_LIST_NODE_NEXT);
    if (prev == 0) {
        if (next == 0) {
            M2C_FIELD(list, s32 **, C_LIST_TAIL) = 0;
            M2C_FIELD(list, M2C_UNK **, C_LIST_HEAD) = 0;
        } else {
            M2C_UNK *newHead = M2C_FIELD(list, M2C_UNK **, C_LIST_HEAD);
            newHead = *newHead;
            M2C_FIELD(list, M2C_UNK **, C_LIST_HEAD) = newHead;
            M2C_FIELD(newHead, s32 *, C_LIST_NODE_PREV) = 0;
        }
    } else if (next == 0) {
        if (prev == 0) {
            M2C_FIELD(list, s32 **, C_LIST_TAIL) = 0;
            M2C_FIELD(list, M2C_UNK **, C_LIST_HEAD) = 0;
        } else {
            s32 *newTail = M2C_FIELD(M2C_FIELD(list, s32 **, C_LIST_TAIL), s32 **, C_LIST_NODE_PREV);
            M2C_FIELD(list, s32 **, C_LIST_TAIL) = newTail;
            *newTail = 0;
        }
    } else {
        *prev = next;
        M2C_FIELD(next, void ***, C_LIST_NODE_PREV) = prev;
    }
    M2C_FIELD(node, s32 *, C_LIST_NODE_PREV) = 0;
    M2C_FIELD(node, s32 *, C_LIST_NODE_NEXT) = 0;
    M2C_FIELD(list, s32 *, C_LIST_COUNT) = M2C_FIELD(list, s32 *, C_LIST_COUNT) - 1;
    return node;
}

/* Returns true when the compact doubly-linked list holds no elements, i.e. its
 * element count at C_LIST_COUNT is zero. NOTE (same execution): d_list_is_empty,
 * pair_vec_is_empty and int_vector_is_empty run the same count-is-zero test on
 * count fields at other offsets. */
s32 c_list_is_empty(void *list) {
    if (M2C_FIELD(list, s32 *, C_LIST_COUNT) == 0) {
        return 1;
    }
    return 0;
}

void c_list_clear(void *list) {
    /* Empties a compact intrusive doubly-linked c_list (head +0, tail +4, count +8;
     * node next +0, prev +4) by unlinking its front node repeatedly until the head
     * link is NULL. NOTE (same execution): c_list_drain and func_020f1458 run the
     * identical pop-until-empty loop using c_list_pop_front_checked and
     * s_list_pop_front on their respective list layouts. */
    void *c_list_pop_front(void *);

    if (M2C_FIELD(list, void **, C_LIST_HEAD) == NULL) {
        return;
    }
    do {
        c_list_pop_front(list);
    } while (M2C_FIELD(list, void **, C_LIST_HEAD) != NULL);
}

/* Initializes a file-info stream item as callback-only: installs the fixed
 * "CallbackOnly" tail text, records the callback parameter, assigns a fresh
 * file handle and clears the buffer/size/flag fields.
 * NOTE (same execution): file_info_item_init_with_text writes the same field
 * sequence but appends the caller's text and clears flag B, so they are not
 * byte-identical. */
void file_info_item_init_callback_only(void *item, s32 callbackParam) {
    u16 file_info_next_handle(void);
    M2C_UNK text_set_tail(s32, M2C_UNK *);
    extern M2C_UNK g_callback_only_text;

    text_set_tail(item + STREAM_ITEM_TEXT_OFF, &g_callback_only_text);
    M2C_FIELD(item, s32 *, STREAM_ITEM_PARAM) = callbackParam;
    M2C_FIELD(item, u16 *, STREAM_ITEM_HANDLE) = file_info_next_handle();
    M2C_FIELD(item, s32 *, STREAM_ITEM_BUFFER) = 0;
    M2C_FIELD(item, s32 *, STREAM_ITEM_SIZE) = 0;
    M2C_FIELD(item, u8 *, STREAM_ITEM_FLAG_A) = 0;
    M2C_FIELD(item, u8 *, STREAM_ITEM_FLAG_B) = 1;
}

void file_info_item_init_with_text(void *item, s32 textBuf, s32 callbackParam) {
    u16 file_info_next_handle(void);

    /* Appends text to the item's embedded Text, records the load callback parameter
     * and a fresh file handle, then clears the buffer/size/flag fields.
     * NOTE (same execution): file_info_item_init_callback_only writes the same field
     * sequence but installs the fixed "CallbackOnly" tail text and sets flag B, so
     * the two are not byte-identical. */
    text_append(item + STREAM_ITEM_TEXT_OFF);
    M2C_FIELD(item, s32 *, STREAM_ITEM_PARAM) = callbackParam;
    M2C_FIELD(item, s16 *, STREAM_ITEM_HANDLE) = file_info_next_handle();
    M2C_FIELD(item, s32 *, STREAM_ITEM_BUFFER) = 0;
    M2C_FIELD(item, s32 *, STREAM_ITEM_SIZE) = 0;
    M2C_FIELD(item, s8 *, STREAM_ITEM_FLAG_A) = 0;
    M2C_FIELD(item, s8 *, STREAM_ITEM_FLAG_B) = 0;
}

/* Fills an archive stream from a queued file-info stream item: appends the item's
 * embedded Text and copies its metadata fields into the stream so the loader can
 * read the item's payload. NOTE (same execution): no byte-identical twin is known;
 * the field-by-field copy pattern is shared with array_rect2u8_push (record append) and
 * the file-info initializers file_info_item_init_callback_only / file_info_item_init_with_text, which write these fields. */
void archive_stream_setup_from_item(void *stream, void *item) {
    M2C_UNK text_append(s32, s32);
    text_append(stream + STREAM_ITEM_TEXT_OFF, item + STREAM_ITEM_TEXT_OFF);
    M2C_FIELD(stream, s32 *, STREAM_ITEM_PARAM) = (s32) M2C_FIELD(item, s32 *, STREAM_ITEM_PARAM);
    M2C_FIELD(stream, u16 *, STREAM_ITEM_HANDLE) = (u16) M2C_FIELD(item, u16 *, STREAM_ITEM_HANDLE);
    M2C_FIELD(stream, s32 *, STREAM_ITEM_BUFFER) = (s32) M2C_FIELD(item, s32 *, STREAM_ITEM_BUFFER);
    M2C_FIELD(stream, s32 *, STREAM_ITEM_SIZE) = (s32) M2C_FIELD(item, s32 *, STREAM_ITEM_SIZE);
    M2C_FIELD(stream, u8 *, STREAM_ITEM_FLAG_A) = (u8) M2C_FIELD(item, u8 *, STREAM_ITEM_FLAG_A);
    M2C_FIELD(stream, u8 *, STREAM_ITEM_FLAG_B) = (u8) M2C_FIELD(item, u8 *, STREAM_ITEM_FLAG_B);
    M2C_FIELD(stream, s32 *, STREAM_ITEM_FILE_CONTEXT) = (s32) M2C_FIELD(item, s32 *, STREAM_ITEM_FILE_CONTEXT);
    M2C_FIELD(stream, s32 *, STREAM_ITEM_FILE_ID) = (s32) M2C_FIELD(item, s32 *, STREAM_ITEM_FILE_ID);
    M2C_FIELD(stream, u8 *, STREAM_ITEM_FLAGS) = (u8) M2C_FIELD(item, u8 *, STREAM_ITEM_FLAGS);
}

/* Constructs the global archive-backed loader stream: installs the list-item and
 * file-info vtables around an embedded Text, stores the allocator context and file
 * id, then swaps in the file-loader vtable and resets the read state. NOTE (same
 * execution): no byte-identical twin of the whole constructor is known;
 * file_info_text_effect_create repeats its vtable/text_init/store tail. */
void *archive_stream_init(void *stream, s32 fileContext, s32 fileId) {
    M2C_UNK text_init(void *);
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK g_file_info_vtable;
    extern M2C_UNK g_file_loader_vtable;

    M2C_FIELD(stream, M2C_UNK **, 0) = &g_list_item_vtable;
    M2C_FIELD(stream, M2C_UNK **, 4) = 0;
    M2C_FIELD(stream, M2C_UNK **, 0) = &g_file_info_vtable;
    text_init(stream + ARCHIVE_STREAM_TEXT_OFF);
    M2C_FIELD(stream, s32 *, STREAM_ITEM_FILE_CONTEXT) = fileContext;
    M2C_FIELD(stream, s32 *, STREAM_ITEM_FILE_ID) = fileId;
    M2C_FIELD(stream, s8 *, STREAM_ITEM_FLAGS) = 0;
    M2C_FIELD(stream, M2C_UNK **, 0) = &g_file_loader_vtable;
    M2C_FIELD(stream, s32 *, ARCHIVE_STREAM_READ_STATE) = 0;
    M2C_FIELD(stream, s8 *, STREAM_ITEM_FLAG_A) = 1;
    return stream;
}

/* File-loader non-deleting destructor (vtable slot 0): reinstalls g_file_loader_vtable,
 * finishes any outstanding archive read, then frees the embedded path Text at
 * ARCHIVE_STREAM_TEXT_OFF and returns the loader.
 * NOTE (same execution): file_loader_destroy runs this same teardown with a trailing
 * effect_free of the loader itself; screen_slot_00 and particle_system_slot_00 use
 * the same install-vtable / release / free-embedded-object sequence. */
M2C_UNK **file_loader_slot_00(M2C_UNK **loader) {
    void archive_stream_finish_pending_read();
    M2C_UNK text_free(void *);
    extern M2C_UNK g_file_loader_vtable;
    *loader = &g_file_loader_vtable;
    archive_stream_finish_pending_read();
    text_free((void *)((s8 *)loader + ARCHIVE_STREAM_TEXT_OFF));
    return loader;
}

M2C_UNK **file_loader_destroy(M2C_UNK **loader) {
    void archive_stream_finish_pending_read();
    extern M2C_UNK g_file_loader_vtable;

    /* Deleting destructor (file-loader vtable slot 01): reinstall the loader vtable,
     * finish any outstanding archive read, free the embedded path Text at
     * ARCHIVE_STREAM_TEXT_OFF, then free the loader effect itself.
     * NOTE (same execution): file_loader_slot_00 runs this same teardown without the
     * trailing effect_free, and the simulation deleting destructors (e.g.
     * sim_astar_plotter_slot_01) share the restore-vtable-then-release-then-free chain. */
    *loader = &g_file_loader_vtable;
    archive_stream_finish_pending_read();
    text_free((void *)((s8 *)loader + ARCHIVE_STREAM_TEXT_OFF));
    effect_free(loader);
    return loader;
}

/* Finishes a loader stream's outstanding archive read under g_archive_stream_mutex:
 * if the read state is pending or later, tear down the request block at +52 and mark
 * the read finished.  NOTE (same execution): the mutex guard/unlock skeleton is shared
 * with node_pool_release_item, archive_load_item_queue_push_back and archive_load_queue_push, but those guard a
 * different mutex and body, so no byte-identical twin is known. */
void archive_stream_finish_pending_read(void *stream) {
    void mutex_lock(void *);
    M2C_UNK archive_read_finish(M2C_UNK *);
    void mutex_unlock(void *);
    extern M2C_UNK g_archive_stream_mutex;
    volatile struct {
        void *ptr;
        u8 flag;
    } lock;

    lock.ptr = &g_archive_stream_mutex;
    lock.flag = 1;
    mutex_lock(&g_archive_stream_mutex);
    if (M2C_FIELD(stream, s32 *, ARCHIVE_STREAM_READ_STATE) >= ARCHIVE_STREAM_READ_PENDING) {
        archive_read_finish((M2C_UNK *)(stream + ARCHIVE_STREAM_REQUEST_OFF));
        M2C_FIELD(stream, s32 *, ARCHIVE_STREAM_READ_STATE) = ARCHIVE_STREAM_READ_FINISHED;
    }
    if (lock.flag != 0) {
        mutex_unlock(lock.ptr);
    }
    lock.flag = 0;
}

/* Returns the size of the archive-backed file as the embedded reader's end offset minus
 * its start offset (stream +92 minus +88, i.e. request +40 minus +36).
 * NOTE (same execution): mods_archive_stream_construct derives the same stream length
 * from a reader's end-start pair, but is not byte-identical to this tiny accessor. */
s32 archive_stream_file_size(void *stream) {
    return M2C_FIELD(stream, s32 *, ARCHIVE_STREAM_READER_END_OFF) -
           M2C_FIELD(stream, s32 *, ARCHIVE_STREAM_READER_START_OFF);
}

/* Returns the next nonzero u16 handle for a file-info stream item, post-incrementing
 * the shared counter under g_archive_stream_mutex; zero means "no handle".
 * NOTE (same execution): no byte-identical twin is known; only the mutex
 * guard/unlock skeleton is shared with the other archive-stream helpers. */
u16 file_info_next_handle(void) {
    void mutex_lock(void *);
    void mutex_unlock(void *);
    extern M2C_UNK g_archive_stream_mutex;
    extern u16 data_0214fb84;
    volatile u32 framePad[2]; /* keeps the original's 8-byte stack frame */
    void *mutex = &g_archive_stream_mutex;
    u16 handle;
    (void)framePad;
    mutex_lock(mutex);
    if (data_0214fb84 == 0) data_0214fb84 += FILE_INFO_HANDLE_FIRST;
    handle = data_0214fb84;
    data_0214fb84 = handle + 1;
    mutex_unlock(mutex);
    return handle;
}

/* Boots the archive-backed loader: clears the stream mutex, initializes the virtual
 * overlay archive once, sizes its two table regions, allocates a buffer for them and
 * stages the regions into it, then spawns the stream pump task.
 * NOTE (same execution): overlay_tables_load is a thin wrapper around
 * fs_overlay_load_table_regions with g_overlay_load_desc, and the mutex-clear/spawn
 * tail matches archive_stream_task_create; no byte-identical twin of this init is known. */
void archive_stream_system_init(void) {
    s32 effect_alloc(s32, M2C_UNK *, M2C_UNK);
    M2C_UNK archive_stream_task_create();
    M2C_UNK zero_four_words(M2C_UNK *);
    M2C_UNK overlay_archive_init_once(M2C_UNK);
    s32 overlay_tables_load(s32, s32);
    extern M2C_UNK g_archive_effect_tag;
    extern M2C_UNK g_archive_stream_mutex;
    s32 tableBytes;
    s32 tableBuffer;

    zero_four_words(&g_archive_stream_mutex);
    overlay_archive_init_once(1);
    tableBytes = overlay_tables_load(0, 0);
    tableBuffer = effect_alloc(tableBytes, &g_archive_effect_tag, OVERLAY_TABLE_ALLOC_TAG);
    if (tableBuffer != 0) {
        overlay_tables_load(tableBuffer, tableBytes);
    }
    archive_stream_task_create();
}

/* Allocates a file-info effect with an embedded text buffer and load callback, stores
 * the file context/id and flags on it, starts the load with the caller's text buffer,
 * and returns its u16 handle after dropping the temporary reference. NOTE (same
 * execution): func_020f00e4 has the identical alloc/init/store tail, differing only in
 * its tag, tail calls and fixed zero flags byte. */
u16 file_info_text_effect_create(s32 textBuf, s32 callback, s32 fileContext, s32 fileId, u8 flags) {
    s32 effect_alloc(s32, M2C_UNK *, s32);
    s32 text_init(void *);
    void file_info_item_init_with_text(void *, s32, s32);
    void archive_load_queue_push(M2C_UNK);
    extern M2C_UNK data_0214fc08, g_list_item_vtable, g_file_info_vtable;
    s32 effect;
    u16 handle;

    effect = effect_alloc(FILE_INFO_EFFECT_SIZE, &data_0214fc08, FILE_INFO_EFFECT_TAG);
    if (effect != 0) {
        M2C_FIELD(effect, M2C_UNK **, 0) = &g_list_item_vtable;
        M2C_FIELD(effect, s32 *, 4) = 0;
        M2C_FIELD(effect, M2C_UNK **, 0) = &g_file_info_vtable;
        text_init((void *)(effect + FILE_INFO_TEXT_BUF));
        M2C_FIELD(effect, s32 *, FILE_INFO_FILE_CONTEXT) = fileContext;
        M2C_FIELD(effect, s32 *, FILE_INFO_FILE_ID) = fileId;
        M2C_FIELD(effect, u8 *, FILE_INFO_FLAGS) = flags;
    }
    file_info_item_init_with_text((void *)effect, textBuf, callback);
    handle = M2C_FIELD(effect, u16 *, FILE_INFO_HANDLE);
    archive_load_queue_push(effect);
    return handle;
}

/* Starts loading a file into a loader stream: finishes any outstanding read, appends
 * the path Text, submits a path-based archive read and marks the stream pending on
 * success or failed on failure.  No byte-identical twin is known; archive_file_exists shares
 * the request-submission tail but works on a stack request block instead. */
s32 archive_stream_begin_load(void *stream, void *path) {
    M2C_UNK text_append(s32, s32);
    s32 text_get_data(M2C_UNK);
    void mutex_lock();
    void mutex_unlock(void *);
    M2C_UNK archive_request_init_idle(M2C_UNK *);
    s32 archive_read_file_by_path(M2C_UNK *, s32);
    extern M2C_UNK g_archive_stream_mutex;
    struct { void *ptr; volatile u8 flag; } lock;
    s32 pending;
    lock.ptr = &g_archive_stream_mutex;
    lock.flag = 1;
    mutex_lock(&g_archive_stream_mutex);
    if (M2C_FIELD(stream, s32 *, ARCHIVE_STREAM_READ_STATE) >= ARCHIVE_STREAM_READ_PENDING)
        archive_stream_finish_pending_read(stream);
    M2C_FIELD(stream, s32 *, 32) = -1;
    M2C_FIELD(stream, s32 *, ARCHIVE_STREAM_FAIL_FLAG) = 0;
    text_append((s32)(stream + ARCHIVE_STREAM_TEXT_OFF), (s32)path);
    M2C_FIELD(stream, s32 *, 28) = 0;
    M2C_FIELD(stream, s32 *, 32) = 0;
    archive_request_init_idle(stream + ARCHIVE_STREAM_REQUEST_OFF);
    if (archive_read_file_by_path(stream + ARCHIVE_STREAM_REQUEST_OFF, text_get_data(path)) != 0)
        M2C_FIELD(stream, s32 *, ARCHIVE_STREAM_READ_STATE) = ARCHIVE_STREAM_READ_PENDING;
    else
        M2C_FIELD(stream, s32 *, ARCHIVE_STREAM_FAIL_FLAG) = 1;
    pending = (M2C_FIELD(stream, s32 *, ARCHIVE_STREAM_READ_STATE) == ARCHIVE_STREAM_READ_PENDING);
    if (lock.flag) mutex_unlock(lock.ptr);
    lock.flag = 0;
    return pending;
}

/* Probes the archive for the file named by `path`'s text data: initializes a stack
 * request block, starts a path-based read and immediately finishes it.  Returns 1
 * when the file was found and the read was started, 0 otherwise.
 * NOTE (same execution): no byte-identical twin is known; archive_stream_begin_load
 * shares the request-submission tail but drives a heap stream, not a stack block. */
s32 archive_file_exists(M2C_UNK path) {
    s32 text_get_data(M2C_UNK);
    M2C_UNK archive_request_init_idle(M2C_UNK *);
    s32 archive_read_file_by_path(M2C_UNK *, s32);
    M2C_UNK archive_read_finish(M2C_UNK *);
    M2C_UNK request[18];
    s32 found;

    archive_request_init_idle(request);
    if (archive_read_file_by_path(request, text_get_data(path)) != 0) found = 1;
    else found = 0;
    if (found != 0) archive_read_finish(request);
    return found;
}

/* Locks the stream and marks it as reading, then performs a synchronous archive
 * read of `length` bytes into `buffer` through the stream's request block (only
 * when that request has been submitted).  On success the bytes-read count is
 * returned and the stream state goes back to pending; on an error the read-fail
 * flag is set and 0 is returned.  No byte-identical twin is known. */
s32 archive_stream_read(void *stream, s32 buffer, s32 length) {
    void mutex_lock(void *);
    void mutex_unlock(void *);
    s32 archive_read_sync(void *, s32, s32);
    extern M2C_UNK g_archive_stream_mutex;
    void *mutex;
    s32 bytes_read;
    s32 request_active;
    volatile s32 dummy[4];

    (void)dummy;
    mutex = &g_archive_stream_mutex;
    mutex_lock(mutex);
    M2C_FIELD(stream, s32 *, ARCHIVE_STREAM_READ_STATE) = ARCHIVE_STREAM_READ_READING;
    mutex_unlock(mutex);
    request_active = (M2C_FIELD(stream, s32 *, ARCHIVE_STREAM_REQUEST_FLAGS) & ARCHIVE_REQUEST_FLAG_SUBMITTED) ? 1 : 0;
    bytes_read = -1;
    if (request_active != 0) {
        bytes_read = archive_read_sync((u8 *)stream + ARCHIVE_STREAM_REQUEST_OFF, buffer, length);
    }
    mutex = &g_archive_stream_mutex;
    mutex_lock(mutex);
    M2C_FIELD(stream, s32 *, ARCHIVE_STREAM_READ_STATE) = ARCHIVE_STREAM_READ_PENDING;
    if (bytes_read == -1) goto fail;
    if (bytes_read == length) goto success;
fail:
    M2C_FIELD(stream, s32 *, ARCHIVE_STREAM_FAIL_FLAG) = ARCHIVE_STREAM_FAIL_READ;
    mutex_unlock(mutex);
    return 0;
success:
    mutex_unlock(mutex);
    return bytes_read;
}

// Same execution as the original: the only residual diff is the scheduling of
// the `ldr r1, [pc, &data_0214fc08]` literal load (2 instructions earlier in the
// target). MWCC DS/2.0/sp2p2 emits it after `mov r6, r2` regardless of C form;
// no C expression changes this, and all calls, stores and the return path match.
u16 func_020f00e4(s32 arg0, s32 arg1, s32 arg2) {
    s32 effect_alloc(s32, M2C_UNK *, s32);
    s32 text_init(void *);
    void file_info_item_init_callback_only(void *, s32);
    void archive_load_item_queue_push_back(M2C_UNK);
    extern M2C_UNK data_0214fc08, g_list_item_vtable, g_file_info_vtable;
    s32 temp_r5;
    u16 result;

    /* SAME EXECUTION as file_info_text_effect_create: allocate from data_0214fc08,
       install the g_file_info_vtable vtable, init text, store arg1/arg2 at
       40/44, tail through file_info_item_init_callback_only and archive_load_item_queue_push_back. */
    temp_r5 = effect_alloc(52, &data_0214fc08, 52 + 231);
    if (temp_r5 != 0) {
        *(M2C_UNK **)temp_r5 = &g_list_item_vtable;
        *(u32 *)((u8 *)temp_r5 + 4) = 0;
        *(M2C_UNK **)temp_r5 = &g_file_info_vtable;
        text_init((void *)((u8 *)temp_r5 + 8));
        *(s32 *)((u8 *)temp_r5 + 40) = arg1;
        *(s32 *)((u8 *)temp_r5 + 44) = arg2;
        *(u8 *)((u8 *)temp_r5 + 48) = 0;
    }
    file_info_item_init_callback_only((void *)temp_r5, arg0);
    result = *(u16 *)((u8 *)temp_r5 + 24);
    archive_load_item_queue_push_back(temp_r5);
    return result;
}
void file_loader_slot_02(void *loader) {
    /* File-loader vtable slot 02: when the stream's last archive read has finished
       (ARCHIVE_STREAM_READ_FINISHED), reset ARCHIVE_STREAM_READ_STATE back to idle
       so the loader can be reused. NOTE (same execution): no byte-identical twin is
       known; the compare-and-clear shape is shared with the *_is_empty helpers
       (c_list_is_empty, d_list_is_empty, pair_vec_is_empty), which test a count
       field at other offsets, but their semantics differ. */
    if (M2C_FIELD(loader, s32 *, ARCHIVE_STREAM_READ_STATE) == ARCHIVE_STREAM_READ_FINISHED) {
        M2C_FIELD(loader, s32 *, ARCHIVE_STREAM_READ_STATE) = 0;
    }
}

/* Deleting destructor (file-info vtable slot 01): free the embedded Text at
 * FILE_INFO_TEXT_BUF, then release the file-info effect block itself and return it.
 * NOTE (same execution): file_info_release frees only the embedded text, while
 * area_of_influence_manager_destroy / stack_array_entity_ref_slot_01 /
 * destroy_effect_task_manager run this same free-child-then-free-effect skeleton. */
s32 file_info_type_slot_01(s32 effect) {
    M2C_UNK effect_free(s32);
    text_free(effect + FILE_INFO_TEXT_BUF);
    effect_free(effect);
    return effect;
}

/* Non-deleting destructor (file-info vtable slot 00): frees the embedded Text at
 * FILE_INFO_TEXT_BUF without freeing the effect block itself, then returns the effect.
 * NOTE (same execution): stack_array_entity_ref_slot_00, field_dir_grid_destroy and
 * area_of_influence_manager_release free an embedded child and return self the same way. */
s32 file_info_release(s32 effect) {
    M2C_UNK text_free(s32);
    text_free(effect + FILE_INFO_TEXT_BUF);
    return effect;
}

/* Starts the archive-backed loader: sets the enable byte on g_archive_stream_state, clears
 * the pending-load queue mutex and spawns the priority-15 effect task that pumps queued
 * file loads. SAME EXECUTION: other effect-task spawners (e.g. button_input_task_create) run the same
 * allocate/init/insert chain but skip the enable flag and mutex clear. */
s32 archive_stream_task_create(void) {
    M2C_UNK zero_four_words(M2C_UNK *);
    M2C_UNK effect_task_create(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK *, s32, s32);
    extern s32 g_archive_stream_state[];
    extern M2C_UNK g_archive_load_queue_mutex;
    extern M2C_UNK g_effect_task_mgr;
    extern M2C_UNK g_archive_stream_alloc_tag;
    extern M2C_UNK archive_stream_task;

    *(u8 *)g_archive_stream_state = ARCHIVE_STREAM_ENABLED;
    zero_four_words(&g_archive_load_queue_mutex);
    return effect_task_create(&g_effect_task_mgr, &g_archive_stream_alloc_tag, ARCHIVE_STREAM_TASK_PRIORITY, &archive_stream_task, 0, 0);
}

/* Enqueues a file-info load item onto the global archive load queue under its mutex.
 * Same execution as archive_load_queue_push (an identical guarded push); the volatile
 * guard/unlock skeleton is shared with archive_stream_finish_pending_read and
 * node_pool_release_item, which guard a different mutex and body. */
void archive_load_item_queue_push_back(M2C_UNK item) {
    void mutex_lock(void *);
    void s_list_push_back(M2C_UNK *, M2C_UNK);
    void mutex_unlock(void *);
    extern M2C_UNK g_pending_load_queue;
    extern M2C_UNK g_archive_load_queue_mutex;
    volatile struct {
        void *ptr;
        u8 flag;
    } guard;
    guard.ptr = &g_archive_load_queue_mutex;
    guard.flag = 1;
    mutex_lock(&g_archive_load_queue_mutex);
    s_list_push_back(&g_pending_load_queue, item);
    if (guard.flag != 0) {
        mutex_unlock(guard.ptr);
    }
    guard.flag = 0;
}

/* Append a pending file-info load node to the back of the global pending-load
 * s_list, holding g_archive_load_queue_mutex for the push. The volatile guard
 * keeps the mutex pointer and flag in the original stack slots across the unlock.
 * NOTE (same execution): byte-identical to archive_load_item_queue_push_back;
 * the guard/unlock skeleton also matches archive_stream_finish_pending_read and
 * node_pool_release_item, which protect a different mutex/body. */
void archive_load_queue_push(M2C_UNK item) {
    void mutex_lock(void *);
    void s_list_push_back(M2C_UNK *, M2C_UNK);
    void mutex_unlock(void *);
    extern M2C_UNK g_pending_load_queue;
    extern M2C_UNK g_archive_load_queue_mutex;
    volatile struct {
        void *ptr;
        u8 flag;
    } lock;
    lock.ptr = &g_archive_load_queue_mutex;
    lock.flag = 1;
    mutex_lock(&g_archive_load_queue_mutex);
    s_list_push_back(&g_pending_load_queue, item);
    if (lock.flag != 0) {
        mutex_unlock(lock.ptr);
    }
    lock.flag = 0;
}

void archive_stream_task(void *taskArg) {
    s32 state_phase_is_active(s32);
    s32 archive_stream_load_one(void *);
    extern s32 g_main_power_state;
    extern s32 g_archive_stream_state[];
    s32 bytesProcessed = 0;
    s32 loadedBytes;

    /* Effect-task callback: pump queued archive-backed file loads until the loader
       deactivates or its per-tick byte budget is used up. SAME EXECUTION as the other
       archive-stream loaders: this only drives the shared loader loop. */
    if (state_phase_is_active(g_main_power_state) != 0) {
        return;
    }

    while (g_archive_stream_state[ARCHIVE_STREAM_STATE_ACTIVE_IDX] != 0 &&
           bytesProcessed < ARCHIVE_STREAM_TASK_BYTE_BUDGET) {
        loadedBytes = archive_stream_load_one(taskArg);
        if (loadedBytes == ARCHIVE_STREAM_LOAD_FAILED) {
            return;
        }
        bytesProcessed += loadedBytes;
    }
}

#pragma optimization_level 4
// Same execution as the original: stream/decompression setup plus per-item visibility update.
// The only residual diff is MWCC's internal branch-target layout of two identical tail blocks.
int archive_stream_load_one(void *arg)
{
  void mutex_lock(void *);
  void mutex_unlock(void *);
  void *s_list_pop_front(void *);
  s32 text_get_data(s32);
  s32 archive_item_name_is_compressed(s32);
  s32 archive_stream_begin_load(void *, void *);
  s32 func_0204c6e4(s32, s32 *, s32);
  s32 effect_arena_alloc(s32, s32 *, s32);
  u32 comp_stream_load_buffer(void **);
  s32 text_id_effect_create(s32, ...);
  s32 func_020097f8(void);
  void func_020099e4(s32, s32);
  extern s32 g_archive_stream_state[];
  extern s32 g_archive_load_queue_mutex;
  extern s32 g_pending_load_queue;
  extern s32 data_021587a0;
  extern s32 g_archive_stream_alloc_tag;
  extern s32 data_02158840;
  volatile struct
  {
    void *ptr;
    u8 flag;
  } lock;
  s32 buffer;
  s32 total = 0;
  void *item;
  s32 remaining;
  s32 used;
  s32 unaligned;
  s32 active;
  void *stream;
  s32 chunk;
  s32 compressed;
  s32 offset;
  if (g_archive_stream_state[15] != 0)
  {
    lock.ptr = &g_archive_load_queue_mutex;
    lock.flag = 1;
    mutex_lock(&g_archive_load_queue_mutex);
    item = s_list_pop_front(&g_pending_load_queue);
    if (lock.flag)
    {
      mutex_unlock(lock.ptr);
    }
    lock.flag = 0;
    stream = 0;
    if (!(*((u8 *) (((char *) item) + 37))))
    {
      if (*((u8 *) (((char *) item) + 36)))
      {
        stream = 0;
      }
      else
      {
        stream = &data_021587a0;
        archive_stream_setup_from_item(stream, item);
      }
      active = (*((s32 *) (((char *) stream) + 132))) >= 2;
      compressed = archive_item_name_is_compressed(text_get_data(((s32) (*((void * volatile *) (&stream)))) + 8));
      *((s32 *) (((char *) stream) + 136)) = 0;
      if (active || archive_stream_begin_load(stream, ((u8 *) stream) + 8))
      {
        unaligned = 0;
        if (!(*((s32 *) (((char *) stream) + 28))))
        {
          *((s32 *) (((char *) stream) + 32)) = archive_stream_file_size(stream);
          *((s32 *) (((char *) stream) + 124)) = 0;
          if (!compressed)
          {
            if (!(*((u8 *) (((char *) item) + 48))))
            {
              *((s32 *) (((char *) stream) + 28)) = func_0204c6e4(*((s32 *) (((char *) stream) + 32)), &g_archive_stream_alloc_tag, 179);
            }
            else
            {
              *((s32 *) (((char *) stream) + 28)) = effect_arena_alloc(*((s32 *) (((char *) stream) + 32)), &g_archive_stream_alloc_tag, 181);
            }
          }
          *((u8 *) (((char *) stream) + 128)) = 1;
        }
        if (compressed)
        {
          total = comp_stream_load_buffer(&stream);
        }
        else
        {
          chunk = *((s32 *) (((char *) stream) + 32));
          remaining = chunk;
          offset = (*((s32 *) (((char *) stream) + 28))) & 31;
          if (offset)
          {
            if (chunk >= 512)
            {
              chunk = 32 - offset;
            }
            unaligned = 1;
          }
          buffer = (s32) (&data_02158840);
          while ((remaining > 0) && (!(*((s32 *) (((char *) stream) + 136)))))
          {
            if (unaligned)
            {
              used = archive_stream_read(*((void * volatile *) (&stream)), buffer, chunk);
              if (used > 0)
              {
                msl_memcpy(buffer, (*((s32 *) (((char *) stream) + 28))) + total, used);
              }
              unaligned = 0;
            }
            else
            {
              used = archive_stream_read(stream, (*((s32 *) (((char *) stream) + 28))) + total, chunk);
            }
            remaining -= used;
            total += used;
            if (remaining >= 512)
            {
              chunk = 512;
            }
            else
            {
              chunk = remaining;
            }
          }
          *((s32 *) (((char *) stream) + 124)) = total;
        }
        if ((*((s32 *) (((char *) stream) + 136))) && (*((u8 *) (((char *) stream) + 128))))
        {
          effect_free(*((s32 *) (((char *) stream) + 28)));
          *((s32 *) (((char *) stream) + 28)) = 0;
          *((u8 *) (((char *) stream) + 128)) = 0;
        }
      }
      if (!active)
      {
        archive_stream_finish_pending_read(stream);
      }
      if (*((s32 *) (((char *) stream) + 136)))
      {
        return -1;
      }
    }
    {
      void *p = stream;
      if (!(*((u8 *) (((char *) item) + 37))))
      {
        s32 x = text_id_effect_create(*((s32 *) (((char *) p) + 20)));
        func_020099e4(func_020097f8(), x);
        archive_item_name_is_compressed(text_get_data(((s32) stream) + 8));
        (*((void (**)(void *)) ((*((u8 **) stream)) + 8)))(stream);
      }
      else
      {
        s32 x = text_id_effect_create(*((s32 *) (((char *) item) + 20)), 0);
        func_020099e4(func_020097f8(), x);
      }
    }
    if ((!(*((u8 *) (((char *) item) + 36)))) && item)
    {
#pragma cplusplus on
      ((Object_020a6fe8 *)item)->method1();
#pragma cplusplus reset
    }
  }
  return total;
}
