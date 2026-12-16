/* 40 functions from 0x02089A0C to 0x0208A9C4 (main), found by ds-decomp. */
#include "common.h"

struct Pair {
    u8 x;
    u8 y;
};

#define RET_02089D70 s32
#define RET_0208A51C void
RET_0208A51C user_army_squad_manager_release_listeners(void *);

#pragma thumb on
#pragma thumb on
/* When the graphic HUD is idle or its current playback has finished, flag the
 * outgoing graphic for a restart, flip the two-slot handle pair and apply the
 * HUD slot value to the incoming graphic's volume index.
 * NOTE (same execution): hud_update repeats the same elapsed-vs-duration test
 * on this slot pair before deciding whether to reselect; both use the same
 * ms helpers, but this function also flips the slots, so it is no twin. */
void hud_switch_graphic_slot(void) {
    void hud_graphic_request_restart(void *);
    void hud_graphic_set_volume_index_b(void *, s32);
    s32 hud_graphic_current_ms(void *);
    s32 hud_graphic_duration_ms(void *);
    extern M2C_UNK g_hud_state;
    extern M2C_UNK g_hud_runtime;
    extern void *g_hud_graphic_slot_pair[];
    s32 elapsedMs;
    s32 durationMs;
    s32 oldSlot;
    s32 newSlot;

    elapsedMs = hud_graphic_current_ms(&g_hud_graphic_slot_pair[M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_CURRENT_SLOT)]);
    durationMs = hud_graphic_duration_ms(&g_hud_graphic_slot_pair[M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_CURRENT_SLOT)]);
    if ((M2C_FIELD(&g_hud_state, s32 *, HUD_STATE_SCREEN) != HUD_SCREEN_GRAPHIC) || (elapsedMs == 0) || (elapsedMs == durationMs)) {
        hud_graphic_request_restart(M2C_FIELD(&g_hud_runtime, void **, HUD_RUNTIME_SLOT_ARRAY));
        oldSlot = M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_SLOT);
        M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_CURRENT_SLOT) = oldSlot;
        newSlot = (oldSlot + 1) % 2;
        M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_SLOT) = newSlot;
        M2C_FIELD(&g_hud_runtime, void **, HUD_RUNTIME_SLOT_ARRAY) = &g_hud_graphic_slot_pair[newSlot];
        M2C_FIELD(&g_hud_state, s32 *, HUD_STATE_SCREEN) = HUD_SCREEN_GRAPHIC;
        M2C_FIELD(&g_hud_runtime, s8 *, HUD_RUNTIME_RESULT) = 0;
        hud_graphic_set_volume_index_b(&g_hud_graphic_slot_pair[oldSlot], M2C_FIELD(&g_hud_state, s32 *, HUD_STATE_SLOT_VALUE));
    }
}

void hud_request_graphic_impl(s32 fadeSteps) {
    void hud_graphic_fade_out_slot_checked(void *, s32);
    extern s32 g_hud_state;
    extern M2C_UNK g_hud_runtime;
    extern void *g_hud_graphic_slot_pair[];
    /* Fade out the HUD graphic slot currently playing, then mark the screen pending
     * so the next hud_switch_graphic_slot brings up the requested graphic.
     * NOTE (same execution): no byte-identical twin; its forwarder hud_request_graphic
     * shares the one-argument tail-call skeleton with hud_set_icon_index (main_02087C08.c). */
    hud_graphic_fade_out_slot_checked(&g_hud_graphic_slot_pair[M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_CURRENT_SLOT)], fadeSteps);
    g_hud_state = HUD_SCREEN_PENDING;
}

#pragma thumb on
/* Plays a HUD icon's sound the first time it is requested each frame. iconGroup
 * selects the icon group (0 and 1 share the main voice-handle record, all others
 * use the single fallback handle) and iconIndex the icon inside that group. The
 * 217x20 g_hud_icon_dirty_flags grid gates one playback per icon; the trailing
 * calls read sound-slot and voice-handle state but discard the results.
 * SAME EXECUTION: hud_update clears this same dirty-flag grid every frame and
 * hud_switch_graphic_slot repeats the two-slot playback test; no byte-identical
 * whole-function twin exists. */
void hud_icon_sound_request(s32 iconGroup, s32 iconIndex) {
    void hud_icon_sound_play(void *, s32, s32);
    void hud_sound_slot_get_active_voices(s32);
    void hud_sound_voice_get_owner_id(void *);
    void hud_sound_voice_get_owner_sub_id(void *);
    extern M2C_UNK g_hud_icon_voice_handles;
    extern M2C_UNK g_hud_icon_voice_handle;
    extern u8 g_hud_icon_dirty_flags[];
    void *voiceHandle;
    u8 *dirtyFlag;

    if (iconGroup == 0) {
        voiceHandle = &g_hud_icon_voice_handles;
    } else if (iconGroup == 1) {
        voiceHandle = &g_hud_icon_voice_handles;
    } else {
        voiceHandle = &g_hud_icon_voice_handle;
    }
    dirtyFlag = &g_hud_icon_dirty_flags[iconGroup * HUD_ICON_FLAG_COLS];
    if (dirtyFlag[iconIndex] == 0) {
        hud_icon_sound_play(voiceHandle, iconGroup, iconIndex);
        dirtyFlag[iconIndex] = 1;
        hud_sound_slot_get_active_voices(0);
        hud_sound_slot_get_active_voices(1);
        if (voiceHandle != NULL) {
            hud_sound_voice_get_owner_id(voiceHandle);
            hud_sound_voice_get_owner_sub_id(voiceHandle);
        }
    }
}
/* Force a full preload of HUD item icon `iconId` through the item-archive icon
 * loader, passing the HUD archive context (HUD_RUNTIME_ARCHIVE_CONTEXT) as the
 * allocator, and flatten the loader's status to 1 on nonzero or 0 on success.
 * NOTE (same execution): hud_item_object_preload is the sibling wrapper with the
 * same forward-arg-and-context, flatten-to-boolean shape, but it calls
 * item_archive_preload_object with a fixed object type, so they are no byte twin. */
s32 hud_item_icon_preload(s32 iconId) {
    s32 item_icon_preload(s32, s32);
    extern M2C_UNK g_hud_runtime;
    if (item_icon_preload(iconId, M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_ARCHIVE_CONTEXT)) != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb on
/* Preload a HUD item object's main graphic and its parts from the item archive:
 * forward itemObjectId with the load+parts flags and the HUD archive context,
 * then flatten the archive status to 1 on success (status 0) or 0 on failure.
 * NOTE (same execution): hud_item_icon_preload has the identical wrapper shape,
 * forwarding to item_icon_preload with the same HUD_RUNTIME_ARCHIVE_CONTEXT. */
s32 hud_item_object_preload(s32 itemObjectId) {
    s32 item_archive_preload_object(M2C_UNK, M2C_UNK, s32);
    extern M2C_UNK g_hud_runtime;
    if (item_archive_preload_object(itemObjectId, ITEM_OBJFLAG_LOAD | ITEM_OBJFLAG_PARTS, M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_ARCHIVE_CONTEXT)) != 0) {
        return 1;
    }
    return 0;
}
/* Resets the HUD icon load session: commit the queued icon batch, drain pending sound
 * callbacks from the session's sound manager, invalidate the cached item-archive table
 * count, then commit the batch again before a fresh hud_icon_load_session_begin.
 * NOTE (same execution): no byte-identical twin; the surrounding reset/begin/commit
 * sequence is shared with hud_icon_load_session_run and Hud_BuildUnitIconList. */
void hud_icon_load_session_reset(void) {
    void hud_icon_batch_commit(void);
    void sound_env_flush_pending(s32);
    extern M2C_UNK g_hud_runtime;
    hud_icon_batch_commit();
    sound_env_flush_pending(M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_ARCHIVE_CONTEXT));
    M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_ARCHIVE_TABLES) = 0;
    hud_icon_batch_commit();
}

#pragma thumb on
void hud_icon_load_session_begin(void) {
    void hud_icon_batch_commit(void);
    void hud_icon_voice_handle_clear(void *);
    s32 item_archive_open(void *, void *, s32, s32);
    s32 hud_archive_highest_table_index(s32);
    void hud_sound_slots_load(s32);
    void hud_graphic_system_init(s32, s32);
    void hud_graphic_slot_handle_reset(void *);
    extern M2C_UNK data_0214b438;
    extern M2C_UNK g_hud_runtime;
    extern M2C_UNK g_hud_icon_voice_handles;
    extern M2C_UNK data_021554c0;
    extern void *g_hud_graphic_slot_pair[];
    extern M2C_UNK data_02155514;
    s32 slotIndex;
    void *slotHandle;

    /* Begin a HUD icon load session: open Sound/sound_data.sdat as the item
     * archive, load its sound slots and graphic data, cache the table count,
     * then reset the two graphic slot handles and both icon voice handles.
     * Same execution as no other function here. */
    if (item_archive_open(&data_02155514, &data_0214b438, M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_ARCHIVE_CONTEXT), 0) ? 1 : 0) {
        hud_sound_slots_load(M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_ARCHIVE_CONTEXT));
        hud_graphic_system_init(HUD_ICON_SUBLIST_ID, M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_ARCHIVE_CONTEXT));
        M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_ARCHIVE_TABLES) = hud_archive_highest_table_index(M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_ARCHIVE_CONTEXT));
        slotHandle = &g_hud_graphic_slot_pair;
        slotIndex = 0;
        do {
            hud_graphic_slot_handle_reset(slotHandle);
            slotIndex += 1;
            slotHandle = (u8 *)slotHandle + 4;
        } while (slotIndex < HUD_GRAPHIC_SLOT_PAIR_COUNT);
        hud_icon_voice_handle_clear(&data_021554c0);
        hud_icon_voice_handle_clear(&g_hud_icon_voice_handles);
        hud_icon_batch_commit();
    }
}
/* Commits a HUD icon batch by re-querying, from the HUD archive context, both the
 * largest payload the sound manager can still allocate and the span of its arena;
 * the two results are discarded. SAME EXECUTION: no byte-identical twin; the
 * archive-session helpers hud_icon_load_session_reset and
 * hud_icon_load_session_begin call this as their batch-commit step. */
void hud_icon_batch_commit(void) {
    extern M2C_UNK g_hud_runtime;
    M2C_UNK sound_manager_largest_managed_payload(s32);
    M2C_UNK frame_heap_arena_size(s32);
    sound_manager_largest_managed_payload(M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_ARCHIVE_CONTEXT));
    frame_heap_arena_size(M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_ARCHIVE_CONTEXT));
}

/* Returns the base graphic id for a HUD icon animation: if the mode/index record has
 * frames, advance HUD_RUNTIME_SELECTED with wraparound, index its frame-id table and
 * subtract one; otherwise hand back the cached HUD_RUNTIME_BASE_ID. NOTE (same
 * execution): no byte-identical twin; hud_refresh supplies the mode/index from
 * g_hud_state and caches the returned id at HUD_RUNTIME_BASE_ID. */
s32 hud_anim_base_id(s32 mode, s32 iconIndex) {
    extern M2C_UNK g_hud_runtime;
    extern u8 g_hud_anim_frame_counts[];
    extern u8 g_hud_anim_frame_tables[];
    s32 entryOffset = HUD_BYTE_TABLE_STRIDE * iconIndex;
    s32 modeOffset = HUD_ANIM_MODE_STRIDE * mode;
    s32 frame = *(s32 *)(g_hud_anim_frame_counts + modeOffset + entryOffset);
    s32 baseId = M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_BASE_ID);
    if (frame > 0) {
        if (M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_SELECTED) >= frame) {
            M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_SELECTED) = 0;
        }
        frame = M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_SELECTED);
        M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_SELECTED) = frame + 1;
        baseId = *(s32 *)(g_hud_anim_frame_tables + modeOffset + entryOffset);
        baseId = ((u8 *)baseId)[frame] - 1;
    }
    return baseId;
}

#pragma thumb on
/* Returns the graphics resource-ID offset for a HUD element selected by mode (g_hud_state+12,
 * set by the mode setter) and index (g_hud_state+8, set by Hud_SetIndex); Hud_Refresh adds this
 * offset to a base graphic ID when drawing the element. */
s32 func_02089c38(u32 mode, u32 index) {
    switch (mode) {
    case 0:
        switch (index) {
        case 1:
            return 4;
        case 2:
            return 10;
        case 3:
            return 16;
        case 4:
            return 17;
        }
        break;
    case 1:
        switch (index) {
        case 1:
            return 18;
        case 2:
            return 24;
        case 3:
            return 30;
        case 4:
            return 31;
        }
        break;
    case 2:
        switch (index) {
        case 1:
            return 66;
        case 2:
            return 72;
        case 3:
            return 78;
        case 4:
            return 79;
        }
        break;
    case 3:
        switch (index) {
        case 1:
            return 80;
        case 2:
            return 87;
        case 3:
            return 96;
        case 4:
            return 97;
        }
        break;
    case 4:
        switch (index) {
        case 1:
            return 32;
        case 2:
            return 38;
        case 3:
            return 47;
        case 4:
            return 48;
        }
        break;
    case 5:
        switch (index) {
        case 1:
            return 49;
        case 2:
            return 55;
        case 3:
            return 64;
        case 4:
            return 65;
        }
        break;
    }
    return -1;
}

#pragma thumb on
/* Tear down the 30 per-mode HUD byte tables: run the array_u8 destructor
 * byte_vector_dtor over each HUD_BYTE_TABLE_STRIDE entry of g_hud_byte_tables.
 * SAME EXECUTION: destroy_script_slot_queues makes the same cxx_destroy_array
 * walk with the same destructor over four script lanes; only the global, count
 * and stride differ, so the two are not byte-identical. */
void destroy_hud_byte_tables(void) {
    M2C_UNK cxx_destroy_array(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK g_hud_byte_tables;
    extern M2C_UNK byte_vector_dtor;
    cxx_destroy_array(&g_hud_byte_tables, HUD_BYTE_TABLE_COUNT, HUD_BYTE_TABLE_STRIDE, &byte_vector_dtor);
}

#pragma thumb off
/* Initialise a 36-byte effect-task record: install the generic list-item vtable
 * and then the task vtable, clear the list link, store the owner, priority,
 * callback, callback arg and kind, and zero the release flag and remaining state.
 * NOTE (same execution): the allocate/init/insert chain in effect_task_create is
 * shared with the other effect_task_create call sites, but no other function
 * writes this exact field sequence. */
s32 init_effect_task(s32 task, M2C_UNK owner, M2C_UNK priority, M2C_UNK taskFunc, s32 taskArg, u8 kind) {
    extern void *g_list_item_vtable;
    extern void *g_effect_task_vtable;

    *(void **)task = &g_list_item_vtable;
    *(s32 *)((u8 *)task + EFFECT_TASK_NEXT) = 0;
    *(void **)task = &g_effect_task_vtable;
    *(s32 *)((u8 *)task + EFFECT_TASK_FUNC) = taskFunc;
    *(s32 *)((u8 *)task + EFFECT_TASK_ARG) = taskArg;
    *(s8 *)((u8 *)task + EFFECT_TASK_PRIORITY) = priority;
    *(s32 *)((u8 *)task + EFFECT_TASK_OWNER) = owner;
    *(s8 *)((u8 *)task + EFFECT_TASK_RELEASE) = 0;
    *(s8 *)((u8 *)task + 25) = 0;
    *(s16 *)((u8 *)task + 26) = 0;
    *(s32 *)((u8 *)task + 28) = 0;
    *(u8 *)((u8 *)task + EFFECT_TASK_KIND) = kind;
}
/* Effect-task vtable slot 0 (non-deleting destructor): the task owns no resources
 * that this hook must release, so it does nothing and returns.
 * SAME EXECUTION: byte-identical to every empty non-deleting destructor slot in
 * this build (event_base_slot_00, sim_scan_command_slot_00,
 * collected_coin_sim_event_slot_00, ...); the deleting destructor at slot 1
 * frees the task block through effect_free and returns it. */
void effect_task_slot_00(void) {
}

s32 task_slot_01(s32 task) {
    M2C_UNK effect_free();
    /* Effect-task vtable slot 1 (deleting destructor): free the task block
     * through the effect arena allocator and hand the same pointer back.
     * SAME EXECUTION: byte-identical to event_base_slot_01, effect_slot_01 and
     * the other *_slot_01 deleting destructors — same save-arg / effect_free /
     * return-arg body, only the owning vtable differs. */
    effect_free();
    return task;
}

/* Marks an effect task for release by setting its EFFECT_TASK_RELEASE flag to 1.
 * NOTE (same execution): no byte-identical twin; other effect-task vtable slots
 * touch different fields of the same task struct. */
void effect_task_set_release_flag(void *task) {
    M2C_FIELD(task, s8 *, EFFECT_TASK_RELEASE) = 1;
}

s32 effect_task_create(M2C_UNK mgr, M2C_UNK owner, M2C_UNK priority, M2C_UNK taskFunc, s32 taskArg, u8 kind) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void effect_task_insert_by_priority(void *, void *);
    extern M2C_UNK g_effect_task_alloc_tag;
    s32 task;
    s32 handle;

    /* Allocate a 36-byte effect task from the arena, initialise it with the
     * owner, priority, callback and kind, then insert it into the manager's
     * priority-sorted list; returns the task handle (0 if allocation failed).
     * SAME EXECUTION: message_window_title_text_effect_callback and
     * spawn_collect_menu_effect run the same allocate/init/insert chain with a
     * different final setup; none is byte-identical. */
    task = effect_alloc(36, &g_effect_task_alloc_tag, 24);
    handle = task;
    if (handle != 0) {
        handle = init_effect_task(task, owner, priority, taskFunc, taskArg, (s32)kind);
    }
    effect_task_insert_by_priority(mgr, handle);
    return handle;
}

void effect_task_release(void) {
    /* Tail-call the task helper with the caller's still-live task pointer in r0:
     * it writes 1 to EFFECT_TASK_RELEASE, marking the effect task for release.
     * SAME EXECUTION: effect_task_manager_tick has the identical literal-pool tail-forwarder
     * skeleton (ldr r12,[pc]; bx r12); only the destination thunk differs, so
     * there is no byte-identical whole-function twin. */
    void effect_task_set_release_flag();
    effect_task_set_release_flag();
}

/* Runs one frame of the effect-task manager: called once per main-loop iteration,
 * it tail-calls the worker with the caller's still-live manager pointer in r0,
 * which re-sorts pending tasks by priority, dispatches active task callbacks and
 * deletes released tasks.
 * NOTE (same execution): effect_task_release has the identical literal-pool
 * tail-forwarder skeleton (ldr r12,[pc]; bx r12); only the destination thunk
 * differs, so the two are not byte-identical whole-function twins. */
void effect_task_manager_tick(void) {
    void effect_task_manager_process(void);
    effect_task_manager_process();
}

void *init_effect_task_manager(void *mgr, s32 defaultOwner) {
    /* Initialise the 44-byte effect-task manager in place: empty its active list at
     * +0 and its pending list at +EFFECT_TASK_MGR_LIST, store the default effect
     * owner, and clear the two status bytes and trailing word. The first s_list_init
     * relies on mgr still being in r0 from the call. NOTE (same execution): no
     * byte-identical twin; destroy_effect_task_manager reverses both list inits. */
    s_list_init();
    s_list_init((u8 *)mgr + EFFECT_TASK_MGR_LIST);
    M2C_FIELD(mgr, s32 *, EFFECT_TASK_MGR_DEFAULT_OWNER) = defaultOwner;
    M2C_FIELD(mgr, s8 *, EFFECT_TASK_MGR_BYTE_36) = 0;
    M2C_FIELD(mgr, s8 *, EFFECT_TASK_MGR_BYTE_37) = 0;
    M2C_FIELD(mgr, s32 *, EFFECT_TASK_MGR_WORD_40) = 0;
    return mgr;
}
