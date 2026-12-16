/* Field-view unit containers and menu actions, the disabled canvas/field-view
 * stubs, and the movie VRAM-transfer and streamed-audio helpers. */
#include "common.h"

/* Delete (slot_01) callback for a unit-container effect: release the effect
 * block and return the same pointer, the deleting-destructor shape used by the
 * game's effect heap. NOTE (same execution): byte-identical to
 * movie_vram_transfer_slot_01 and cxxabiv1_type_info_non_deleting_destructor,
 * which free a block through their own release helper and return it unchanged. */
s32 unit_container_effect_delete(s32 container) {
    M2C_UNK effect_free();
    effect_free();
    return container;
}

/* Initialise a throwaway tagged board position and report whether the current
 * floor's tile at that position is MAP_TILE_TYPE_1. NOTE (same execution): the
 * three-argument field_view_tile_type_is_one used by field_view_update_tile_type_mask
 * makes the analogous per-row tile-type test; no byte-identical whole-function twin
 * exists here. */
s32 field_view_tile_type_is_one(void) {
    s32 world_get_tile_type(s32, void *);
    M2C_UNK init_byte_board_pos(void *);
    extern s32 g_current_floor;
    ByteBoardPos queryPos;

    init_byte_board_pos(&queryPos);
    return world_get_tile_type(g_current_floor, &queryPos) == MAP_TILE_TYPE_1;
}

/* Converts a clamped query tile (local x/y at +4/+5, each 0..95) into a tagged
 * floor board position by mapping both coordinates through the canvas-to-floor
 * LUT. NOTE (same execution): make_query_min_corner_from_params,
 * make_query_max_corner_from_params and make_board_pos_from_ref_current all run
 * this same conversion call chain, differing only in the event field they read. */
void query_tile_to_floor_pos(void *outPos, M2C_UNK fieldView, void *queryTile) {
    s8 field_view_canvas_to_floor_coord(M2C_UNK, u8);
    M2C_UNK vector2u8_init(void *);
    u8 tileX;
    u8 tileY;

    tileX = M2C_FIELD(queryTile, u8 *, BOARD_POS_TILE_X);
    tileY = M2C_FIELD(queryTile, u8 *, BOARD_POS_TILE_Y);
    if ((u32)tileX >= FIELD_QUERY_TILE_COUNT) {
        tileX = FIELD_QUERY_TILE_MAX;
    }
    if ((u32)tileY >= FIELD_QUERY_TILE_COUNT) {
        tileY = FIELD_QUERY_TILE_MAX;
    }
    vector2u8_init(outPos);
    M2C_FIELD(outPos, s8 *, BOARD_POS_TILE_X) = field_view_canvas_to_floor_coord(fieldView, tileX);
    M2C_FIELD(outPos, s8 *, BOARD_POS_TILE_Y) = field_view_canvas_to_floor_coord(fieldView, tileY);
}

/* Routes a field-view menu event to its action handler based on the event kind
 * at MENU_EVT_KIND_OFFSET (+12). Kinds 34/54 (the two unit-container builders,
 * which share the same execution apart from the entity they wrap) use this same
 * switch along with the picker open/close and board-position reset actions. */
void field_view_menu_dispatch(void *menu, void *menuEvent) {
    void field_view_menu_action_select_units(void *, void *);
    void field_view_menu_action_release_picker(void *, void *);
    void unit_container_add_queried_actor(void *, void *);
    void unit_container_add_selected_units(void *, void *);
    void field_view_menu_action_set_board_pos(void *, void *);
    s32 eventKind = *(s32 *)((u8 *)menuEvent + MENU_EVT_KIND_OFFSET);
    switch (eventKind) {
    case FIELD_VIEW_MENU_ACT_SELECT_UNITS:
        field_view_menu_action_select_units(menu, menuEvent);
        return;
    case FIELD_VIEW_MENU_ACT_RELEASE_PICKER:
        field_view_menu_action_release_picker(menu, menuEvent);
        return;
    case FIELD_VIEW_MENU_ACT_UNIT_POINT:
        unit_container_add_queried_actor(menu, menuEvent);
        return;
    case FIELD_VIEW_MENU_ACT_UNIT_ENTRY:
        unit_container_add_selected_units(menu, menuEvent);
        return;
    case FIELD_VIEW_MENU_ACT_SET_BOARD_POS:
        field_view_menu_action_set_board_pos(menu, menuEvent);
        return;
    }
}

/* Tear down the field view's unit picker when the menu event's phase selector is
 * FIELD_VIEW_MENU_PHASE_RELEASE_PICKER: stop the view's palette effect task,
 * release its two cached ref handles, and clear the palette-ready flag so the
 * floor palette can be rebuilt.
 * NOTE (same execution): team_sim_event_menu_cleanup shares the phase-gated
 * early-return shape but a different teardown tail; no byte-identical twin. */
void field_view_menu_action_release_picker(void *fieldView, void *menuEvent) {
    void release_effect_task_handle(s32 *);
    void release_two_ref_handles(void *);

    if (M2C_FIELD(menuEvent, s32 *, FIELD_MENU_ACTION_PHASE) != FIELD_VIEW_MENU_PHASE_RELEASE_PICKER) {
        return;
    }
    release_effect_task_handle((s32 *)fieldView);
    release_two_ref_handles(fieldView);
    M2C_FIELD(fieldView, u8 *, FIELD_VIEW_PALETTE_READY) = 0;
}

/* Field-view menu action 21: for the board-position-reset phase, clear the
 * palette-ready flag and zero both of the view's ByteBoardPos records by copying
 * a freshly initialised (0, 0) position into each.  NOTE (same execution): no
 * byte-identical twin — the sibling menu actions build unit containers or open
 * and close the unit picker. */
void field_view_menu_action_set_board_pos(void *fieldView, void *menuEvent) {
    M2C_UNK init_byte_board_pos(void *);
    u8 boardPosA[8];
    u8 boardPosB[8];

    if (*(s32 *)((u8 *)menuEvent + FIELD_MENU_ACTION_PHASE) != FIELD_VIEW_MENU_PHASE_SET_BOARD_POS)
        return;
    M2C_FIELD(fieldView, u8 *, FIELD_VIEW_PALETTE_READY) = 0;
    ((void (*)(void *, s32, s32))init_byte_board_pos)(boardPosA, 0, 0);
    M2C_FIELD(fieldView, u8 *, FIELD_VIEW_BOARD_POS_A_X) = boardPosA[4];
    M2C_FIELD(fieldView, u8 *, FIELD_VIEW_BOARD_POS_A_Y) = boardPosA[5];
    ((void (*)(void *, s32, s32))init_byte_board_pos)(boardPosB, 0, 0);
    M2C_FIELD(fieldView, u8 *, FIELD_VIEW_BOARD_POS_B_X) = boardPosB[4];
    M2C_FIELD(fieldView, u8 *, FIELD_VIEW_BOARD_POS_B_Y) = boardPosB[5];
}

/* Marks the two embedded ref handles at +80/+92 for release and clears their slots:
 * on a FieldMapEffect these are subHandleA/subHandleB, while +92 on a field-view
 * menu is its unit-picker listener. SAME EXECUTION: sim_team_release_event_listeners releases an
 * analogous pair at +4/+12 and sim_patrol_entity_command_release_ref_handles at +24/+28 with the by-value helper;
 * none is a byte-identical whole-function twin. */
void release_two_ref_handles(void *object) {
    M2C_UNK ref_handle_mark_release(void *);
    if (M2C_FIELD(object, s32 *, OBJECT_REF_HANDLE_A) != 0) {
        ref_handle_mark_release(object + OBJECT_REF_HANDLE_A);
        M2C_FIELD(object, s32 *, OBJECT_REF_HANDLE_A) = 0;
    }
    if (M2C_FIELD(object, s32 *, OBJECT_REF_HANDLE_B) == 0) {
        return;
    }
    ref_handle_mark_release(object + OBJECT_REF_HANDLE_B);
    M2C_FIELD(object, s32 *, OBJECT_REF_HANDLE_B) = 0;
}

/* Field-view menu action 13: for event key 10, open the unit-picker submenu by
 * registering its kind-54 listener and kind-34 menu entry (both routed through
 * field_view_menu_dispatch) and appending a text entry; if the view has no tile
 * canvas yet, flag the action to be deferred instead. NOTE (same execution): this
 * action shares the field_view_menu_dispatch switch and the
 * register-listener/create-menu-entry/append-text setup shape with the other
 * handlers here (actions 15, 54, 34 and 21), which only differ in the kinds,
 * resource ids and callbacks they bind. */
void field_view_menu_action_select_units(void *menu, void *menuEvent) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, void *, void *, s32);
    void field_view_menu_add_text_entry();
    s32 register_event_listener(s32, void *, void *, void *, s32);
    extern void g_field_view_resource_bank;
    s32 eventKey;

    eventKey = M2C_FIELD(menuEvent, s32 *, FIELD_VIEW_MENU_EVENT_KEY_OFF);
    if (eventKey != FIELD_VIEW_MENU_EVENT_KEY_SKIP && eventKey == FIELD_VIEW_MENU_EVENT_KEY_OPEN_UNITS) {
        if (M2C_FIELD(menu, s32 *, FIELD_VIEW_MENU_CANVAS_OFF) != 0) {
            M2C_FIELD(menu, s32 *, FIELD_VIEW_MENU_PICKER_LISTENER_OFF) = register_event_listener(FIELD_VIEW_MENU_PICKER_LISTENER_KIND, &field_view_menu_dispatch, menu, &g_field_view_resource_bank, FIELD_VIEW_MENU_PICKER_LISTENER_ID);
            M2C_FIELD(menu, s32 *, FIELD_VIEW_MENU_PICKER_ENTRY_OFF) = create_menu_entry(GetTextBuffer(), FIELD_VIEW_MENU_PICKER_MENU_KIND, &field_view_menu_dispatch, menu, &g_field_view_resource_bank, FIELD_VIEW_MENU_PICKER_ENTRY_ID);
            field_view_menu_add_text_entry(menu);
        } else {
            M2C_FIELD(menu, u8 *, FIELD_VIEW_MENU_PENDING_ACTION_OFF) = 1;
        }
    }
}

#pragma scheduling off
/* Field-view menu action 54: look up the single actor at the board position carried
 * in the menu event and, when it belongs to the queried team, build a 16-byte unit
 * container for it and push it onto the menu's container list.
 * NOTE (same execution): unit_container_add_selected_units builds the same 16-byte
 * container and pushes it onto the same list; only the source of the entity differs
 * (each selected unit vs. the one queried actor). */
void unit_container_add_queried_actor(void *menu, void *menuEvent) {
    void *get_entity_at_queried_pos(void *);
    M2C_UNK get_query_state(void);
    u8 *get_queried_team_ref(void);
    M2C_UNK effect_alloc(s32, void *, s32);
    void s_list_push_front_at4(void *, void *);
    extern void g_field_view_resource_bank;
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK g_unit_container_vtable;
    Vec2b boardPos;
    void *actor;
    void *container;
    boardPos = *(Vec2b *)((u8 *)menuEvent + FIELD_VIEW_MENU_EVENT_BOARD_POS);
    actor = get_entity_at_queried_pos(&boardPos);
    get_query_state();
    if (M2C_FIELD(actor, u8 *, SIM_ENT_TEAM_REF) != *get_queried_team_ref())
        return;
    container = (void *)effect_alloc(UNIT_CONTAINER_EFFECT_SIZE, &g_field_view_resource_bank, UNIT_CONTAINER_KIND_SINGLE);
    if (container != NULL) {
        *(void **)container = (void *)&g_list_item_vtable;
        *(void **)((u8 *)container + 4) = 0;
        *(void **)container = (void *)&g_unit_container_vtable;
        *(void **)((u8 *)container + UNIT_CONTAINER_ENTITY) = actor;
    }
    *(s32 *)((u8 *)container + UNIT_CONTAINER_SIZE_WORD) = UNIT_CONTAINER_EFFECT_SIZE;
    s_list_push_front_at4((u8 *)menu + FIELD_VIEW_MENU_CONTAINERS, container);
}
/* Field-view menu action 34: collect the selected units of the player team and
 * create a unit-container effect for each, pushing it onto the menu's container
 * list. NOTE (same execution): unit_container_add_queried_actor builds the same 16-byte container
 * (kind 1959) for a single actor at a board position and pushes it onto the same
 * list; only the source of the entity differs. */
void unit_container_add_selected_units(void *menu, void *menuEntry) {
    void pair_vec_init(void *, s32);
    void collect_team_compatible_selected_tiles(void *);
    void array_entity_ref_slot_00(void *);
    void *get_entity_at_queried_pos(void *);
    M2C_UNK effect_alloc(s32, void *, s32);
    void s_list_push_front_at4(void *, void *);
    extern void g_field_view_resource_bank;
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK g_unit_container_vtable;
    u8 selectedPairs[24];
    s32 index;
    s32 offset;
    void *entity;
    void *container;
    pair_vec_init(selectedPairs, 1);
    collect_team_compatible_selected_tiles(selectedPairs);
    index = 0;
    if (*(s32 *)(selectedPairs + PAIR_VEC_COUNT) > 0) {
        offset = 0;
        do {
            entity = get_entity_at_queried_pos(*(u8 **)(selectedPairs + PAIR_VEC_LIST) + offset);
            if (entity != 0) {
                container = (void *)effect_alloc(UNIT_CONTAINER_EFFECT_SIZE, &g_field_view_resource_bank, UNIT_CONTAINER_KIND_SELECTED);
                if (container != 0) {
                    *(void **)container = &g_list_item_vtable;
                    *(void **)((u8 *)container + 4) = 0;
                    *(void **)container = &g_unit_container_vtable;
                    *(void **)((u8 *)container + UNIT_CONTAINER_ENTITY) = entity;
                }
                *(s32 *)((u8 *)container + UNIT_CONTAINER_SIZE_WORD) = UNIT_CONTAINER_EFFECT_SIZE;
                s_list_push_front_at4((u8 *)menu + FIELD_VIEW_MENU_CONTAINERS, container);
            }
            index++;
            offset += 2;
        } while (index < *(s32 *)(selectedPairs + PAIR_VEC_COUNT));
    }
    array_entity_ref_slot_00(selectedPairs);
}

/* Queue an empty (id 0) text line on the field-view menu's shared text buffer:
 * fetch the TextBuffer with GetTextBuffer, create the line effect, and append it
 * with AddText. NOTE (same execution): byte-identical with
 * field_map_ui_add_scene_reload_text, field_map_ui_add_texture_reload_text and
 * field_map_ui_add_empty_text_line; only the callers differ. */
void field_view_menu_add_text_entry(void) {
    s32 GetTextBuffer(void);
    M2C_UNK AddText(s32 textBuffer, s32 textEffect);
    s32 text_line_effect_create(s32 textId);
    s32 textBuffer;

    textBuffer = GetTextBuffer();
    AddText(textBuffer, text_line_effect_create(0));
}

/* Canvas dirty tracker: mark the byte at byteOffset in canvas dirty for the next
 * VRAM refresh. In the shipped build the tracker is disabled, so this is a no-op:
 * the graphics code still calls it (draw_vline_4bpp, field_marker_draw_tile and
 * canvas_mark_dirty), but nothing is recorded.
 * NOTE (same execution): the empty stubs field_view_tilemap_cell_hook, unit_container_slot_00 and
 * boot_init_noop_020273c4 compile to the same single `bx lr'. */
void canvas_mark_dirty_byte(void *canvas, s32 byteOffset) {
}

/* Flag a canvas data word dirty for the next VRAM refresh: the dirty tracker works
 * per byte, so mark both the first and last byte of the 4-byte word at byteAddr
 * (draw_hline_4bpp calls this before each packed-word store).
 * NOTE (same execution): draw_vline_4bpp and field_marker_draw_tile flag their single
 * written byte directly through canvas_mark_dirty_byte; no byte-identical whole-function twin. */
void canvas_mark_dirty(M2C_UNK canvas, s32 byteAddr) {
    void canvas_mark_dirty_byte();
    canvas_mark_dirty_byte(canvas, byteAddr);
    canvas_mark_dirty_byte(canvas, byteAddr + 3);
}

/* Per-cell hook run just before func_02026298 writes each tilemap entry of its
 * 12x12 field-view grid (it passes the view and the destination cell). Like the
 * canvas dirty tracker it is disabled in the shipped build, so it does nothing.
 * NOTE (same execution): canvas_mark_dirty_byte, unit_container_slot_00 and
 * boot_init_noop_020273c4 are the same empty `bx lr' stub. */
void field_view_tilemap_cell_hook(void *view, u16 *cell) {
}

/* Non-deleting destructor (vtable slot 0) of g_unit_container_vtable: a unit
 * container holds no owned resources, so it has nothing to release. Its deleting
 * slot 1 is unit_container_effect_delete, which frees the container and returns it.
 * NOTE (same execution): canvas_mark_dirty_byte, field_view_tilemap_cell_hook,
 * movie_vram_transfer_slot_00 and boot_init_noop_020273c4 are the same empty `bx lr' stub. */
void unit_container_slot_00(void) {
}

/* Retained no-op boot initializer: game_main_loop calls it during subsystem
 * start-up, but this build has no work for it to do. It is one of the empty
 * canvas/field-view stubs in this unit.
 * SAME EXECUTION: the other empty stubs here (field_view_tilemap_cell_hook, unit_container_slot_00,
 * canvas_mark_dirty_byte) compile to the same single `bx lr'. */

void boot_init_noop_020273c4(void) {
}

/* Construct a movie VRAM-transfer deferred functor: run the list-item base
 * constructor, then install the movie functor vtable at +0 and return the functor.
 * NOTE (same execution): real_time_timer_init, sim_event_base_init,
 * notice_event_base_init and team_command_construct_default run the same
 * base-init/vtable-install sequence with a different vtable; no byte-identical
 * whole-function twin exists here. */
M2C_UNK **movie_xfer_functor_init(M2C_UNK **functor) {
    void list_item_base_ctor(void *);
    extern M2C_UNK g_movie_xfer_functor_vtable;
    list_item_base_ctor(functor);
    *functor = &g_movie_xfer_functor_vtable;
    return functor;
}

/* VRAM-transfer callback slot 2: on a completion notification (transfer phase
 * 0 or 1) advance the movie fade-step counter; any other phase is ignored.
 * NOTE (same execution): user_customize_army_vram_transfer_callback_slot_02 and
 * user_store_mini_figs_vram_transfer_callback_slot_02 gate on the same phase
 * word. */
void movie_vram_transfer_slot_02(void *callback, void *transfer) {
    extern u8 g_movie_xfer_fade_step;
    s32 phase;
    s32 isCompletion;

    phase = M2C_FIELD(transfer, s32 *, VRAM_XFER_REQUEST_PHASE);
    isCompletion = 1;
    if ((phase != 1) && (phase != 0)) {
        isCompletion = 0;
    }
    if (isCompletion == 0) {
        return;
    }
    g_movie_xfer_fade_step += 1;
}

/* Readable alias for the movie-transfer deferred-functor free list; the linker
 * symbol keeps its data_021519d4 name (same alias as in main_021223E0.c). */
#define g_movie_xfer_deferred_functor_list data_021519d4

/* Acquire a deferred-functor node from the movie-transfer free list: recycle
 * the list's front node, or allocate a fresh block using the caller's size,
 * file tag and line. NOTE (same execution): display_object_size12_functor_acquire (main_0204DEA4.c) is
 * the byte-identical twin with a different free list; embedded_deferred_functor_queue_02_acquire and
 * display_object_alloc_size60 are the same wrapper around deferred_functor_acquire. */
void movie_xfer_deferred_functor_acquire(void *size, s32 fileTag, s32 line) {
    M2C_UNK pooled_node_acquire(void *, void *, s32, s32);
    extern M2C_UNK g_movie_xfer_deferred_functor_list;
    pooled_node_acquire(&g_movie_xfer_deferred_functor_list, size, fileTag, line);
}

M2C_UNK movie_xfer_deferred_functor_release(M2C_UNK functor) {
    /* Recycle a movie-transfer deferred-functor node: push it onto the front of
     * the movie-transfer free list when it is nonzero. movie_vram_transfer_slot_01
     * calls this with the instance being deleted.
     * NOTE (same execution): display_object_size12_functor_release (main_0204DEA4.c) is byte-identical for
     * the display-object size-12 functor free list; sound_link_push_front is the
     * same guarded push onto the sound link list. */
    M2C_UNK s_list_push_front_if_nonzero(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_movie_xfer_deferred_functor_list;
    s_list_push_front_if_nonzero(&g_movie_xfer_deferred_functor_list, functor);
}

/* Drain one deferred movie-transfer gfx functor from g_movie_xfer_deferred_functor_list:
 * pop its node, run its virtual m0 method and free it through the shared
 * gfx_drain_deferred_functor_direct helper.
 * NOTE (same execution): this is the same one-call wrapper as font_fill_data_functor_drain,
 * font_clear_flagu8_functor_drain and the other deferred-functor drain helpers; only
 * the list header differs. */
void movie_xfer_deferred_functor_drain(void) {
    M2C_UNK gfx_drain_deferred_functor_direct(M2C_UNK *);
    extern M2C_UNK g_movie_xfer_deferred_functor_list;
    gfx_drain_deferred_functor_direct(&g_movie_xfer_deferred_functor_list);
}

/* Vtable slot 01 of the movie-VRAM-transfer functor: recycle the functor handle back
 * onto g_movie_xfer_deferred_functor_list via movie_xfer_deferred_functor_release,
 * then return it.
 * NOTE (same execution): font_clear_flagu8_slot_01, font_fill_data_slot_01,
 * sprite_mgr_fill_data_slot_01 and vram_transfer_functor_impl_slot_01 are byte-identical
 * release-and-return wrappers; each pushes its own node onto its own free list. */
s32 movie_vram_transfer_slot_01(s32 functor) {
    M2C_UNK movie_xfer_deferred_functor_release();
    movie_xfer_deferred_functor_release();
    return functor;
}

/* Vtable slot 00 of the movie-VRAM-transfer functor: the default entry, a no-op.
 * NOTE (same execution): the empty canvas/field-view stubs canvas_mark_dirty_byte,
 * field_view_tilemap_cell_hook, unit_container_slot_00 and boot_init_noop_020273c4 compile to the same
 * single `bx lr'. */
void movie_vram_transfer_slot_00(void) {
}

M2C_UNK effect_alloc(s32, void *, s32);
/* Allocate effect memory for the movie transfer and add its byte size to the
 * running total kept in g_movie_xfer_state, so the freeing side can subtract
 * the same bytes. SAME EXECUTION: no byte-identical twin here; heap_free_tracked
 * is the inverse accounting step on that same field before effect_free. */
void movie_xfer_alloc_tracked(s32 size) {
    extern M2C_UNK g_movie_xfer_state;
    extern M2C_UNK g_movie_xfer_effect_tag;
    s32 allocBytes = M2C_FIELD(&g_movie_xfer_state, s32 *, MOVIE_XFER_ALLOC_BYTES);

    allocBytes = allocBytes + size;
    M2C_FIELD(&g_movie_xfer_state, s32 *, MOVIE_XFER_ALLOC_BYTES) = allocBytes;
    effect_alloc(size, &g_movie_xfer_effect_tag, MOVIE_XFER_ALLOC_TAG_LINE);
}

s32 heap_block_size(void);
/* Free a tracked heap block: subtract the block's size (read from its header by
 * heap_block_size) from the movie transfer's running allocation byte total, then
 * release the block through effect_free. NOTE (same execution): no byte-identical
 * whole-function twin; func_02027488 is the allocation counterpart that adds a
 * block's size to this same +40 field before calling effect_alloc. */
void heap_free_tracked(void *block) {
    extern M2C_UNK g_movie_xfer_state;
    s32 blockSize;
    s32 trackedBytes;
    blockSize = heap_block_size();
    trackedBytes = M2C_FIELD(&g_movie_xfer_state, s32 *, MOVIE_XFER_ALLOC_BYTES);
    trackedBytes -= blockSize;
    M2C_FIELD(&g_movie_xfer_state, s32 *, MOVIE_XFER_ALLOC_BYTES) = trackedBytes;
    effect_free(block);
}

/* Sound-voice callback: bump the movie stream's 64-bit playback position at
 * MOVIE_XFER_PLAYBACK_POS by one and return the transfer state in r0 (the sound
 * callback convention keeps the base pointer live). NOTE (same execution): no
 * byte-identical twin here — the 64-bit stream write position at
 * MOVIE_XFER_WRITE_POS is a separate counter, not advanced by this callback. */
void *movie_audio_advance_playback_pos(void) {
    extern M2C_UNK g_movie_xfer_state;
    volatile u64 *playbackPos = (volatile u64 *)((u8 *)&g_movie_xfer_state + MOVIE_XFER_PLAYBACK_POS);
    (*playbackPos)++;
    return &g_movie_xfer_state;
}

/* Start the two DS sound voices for the movie's streaming PCM buffer.  The stream's
 * sample rate sets the hardware voice timer, the PCM buffer is flushed from the
 * data cache, both voices get identical parameters (same execution apart from the
 * voice index), and a callback is installed to advance the playback position. */
void movie_audio_start_voices(s32 sampleRate, u32 blockSamples) {
    s32 u32_divmod(s32, s32);
    void clean_dcache_range(s32, u32);
    void sound_cmd_reserve_channels(s32, s32);
    void snd_set_voice_params(s32, s32, s32, s32, s32, u32, s32, s32, s32, s32);
    void snd_set_voice_callback(s32, u32, u32, void *, s32);
    void sound_cmd_stream_start(s32, s32, s32, s32);
    M2C_UNK sound_cmd_queue_submit(M2C_UNK);
    extern M2C_UNK g_movie_xfer_state;
    s32 voiceRate;
    u32 callbackSize;
    voiceRate = u32_divmod(MOVIE_AUDIO_RATE_NUMERATOR, sampleRate);
    callbackSize = (blockSamples >> 6) * (voiceRate * 2);
    clean_dcache_range(M2C_FIELD(&g_movie_xfer_state, s32 *, MOVIE_XFER_BUFFER), M2C_FIELD(&g_movie_xfer_state, u32 *, MOVIE_XFER_TOTAL_BLOCKS) * blockSamples * 2);
    sound_cmd_reserve_channels(3, 0);
    snd_set_voice_params(0, 1, M2C_FIELD(&g_movie_xfer_state, s32 *, MOVIE_XFER_BUFFER), 1, 0, M2C_FIELD(&g_movie_xfer_state, u32 *, MOVIE_XFER_TOTAL_BLOCKS) * blockSamples >> 1, 127, 0, voiceRate, 64);
    snd_set_voice_params(1, 1, M2C_FIELD(&g_movie_xfer_state, s32 *, MOVIE_XFER_BUFFER), 1, 0, M2C_FIELD(&g_movie_xfer_state, u32 *, MOVIE_XFER_TOTAL_BLOCKS) * blockSamples >> 1, 127, 0, voiceRate, 64);
    snd_set_voice_callback(0, callbackSize, callbackSize, &movie_audio_advance_playback_pos, 0);
    sound_cmd_stream_start(3, 0, 1, 0);
    sound_cmd_queue_submit(1);
}

/* Tear down the movie's streaming PCM audio: cancel the two voices and invalidate
 * channel 0's deferred callback, release the channels reserved by
 * movie_audio_start_voices, then submit the command queue so the sound process
 * applies both commands. Called from the movie abort fade and on VRAM-transfer
 * shutdown.
 * NOTE (same execution): sound_env_stop and hud_sound_env_play use the same
 * snd_cancel_voices + sound_cmd_queue_submit skeleton; releasing the reserved
 * channel mask here is unique to the movie voice teardown. */
void movie_audio_stop_voices(void) {
    M2C_UNK snd_cancel_voices(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK sound_cmd_release_channels(M2C_UNK, M2C_UNK);
    M2C_UNK sound_cmd_queue_submit(M2C_UNK);

    snd_cancel_voices(MOVIE_AUDIO_VOICE_MASK, 0, MOVIE_AUDIO_CALLBACK_CHANNEL, 0);
    sound_cmd_release_channels(MOVIE_AUDIO_VOICE_MASK, 0);
    sound_cmd_queue_submit(1);
}

/* Arms the movie palette VRAM transfer: only while the transfer is still enabled
 * (FLAG6) and the transfer lock is free (READY == 0) does it take the lock and,
 * according to PALETTE_SOURCE, page in the palette destination through either the
 * sub-screen DISPCNT layers or the boot BG mode. NOTE (same execution): both
 * callees flip MOVIE_XFER_BANK at the end; they differ only in what they page in. */
void movie_xfer_arm_palette_transfer(void) {
    void movie_xfer_switch_boot_palette_bank(void);
    void movie_xfer_switch_sub_palette_bank(void);
    extern M2C_UNK g_movie_xfer_state;
    if (M2C_FIELD(&g_movie_xfer_state, u8 *, MOVIE_XFER_FLAG6) == 0)
        return;
    if (M2C_FIELD(&g_movie_xfer_state, s32 *, MOVIE_XFER_READY) != 0)
        return;
    M2C_FIELD(&g_movie_xfer_state, s32 *, MOVIE_XFER_READY) = 1;
    if (M2C_FIELD(&g_movie_xfer_state, u8 *, MOVIE_XFER_PALETTE_SOURCE) != 0) {
        movie_xfer_switch_sub_palette_bank();
        return;
    }
    movie_xfer_switch_boot_palette_bank();
}

/* Returns the fixed palette-VRAM destination for a movie palette block on the
 * non-hardware-bank path: bank 0 gets one fixed address, other banks another.
 * NOTE (same execution): movie_palette_vram_dest_hw makes the same MOVIE_XFER_BANK
 * test but derives its destination from the live VRAM bank or BG2 screen base;
 * MOVIE_XFER_PALETTE_SOURCE selects between the two helpers. */
s32 movie_palette_vram_dest_alt(void) {
    extern M2C_UNK g_movie_xfer_state;
    if (M2C_FIELD(&g_movie_xfer_state, s32 *, MOVIE_XFER_BANK) == 0) {
        return MOVIE_PALETTE_VRAM_ALT_BANK0;
    }
    return MOVIE_PALETTE_VRAM_ALT_BANK1;
}

/* Fixed-address palette switch for the movie VRAM transfer: set the main boot
 * BG mode to 6 while MOVIE_XFER_BANK is 0, to 2 while it is 1, then flip the
 * bank word for the next transfer.
 * NOTE (same execution): movie_xfer_switch_sub_palette_bank flips the same
 * MOVIE_XFER_BANK word but reprograms the sub-screen DISPCNT layer bits instead
 * of the boot BG mode; the caller dispatches on MOVIE_XFER_PALETTE_SOURCE. */
void movie_xfer_switch_boot_palette_bank(void) {
    void gfx_set_boot_bg_mode(u16, s32, s32);
    extern M2C_UNK g_movie_xfer_state;
    if (M2C_FIELD(&g_movie_xfer_state, s32 *, MOVIE_XFER_BANK) == 0) {
        gfx_set_boot_bg_mode(MOVIE_XFER_BOOT_MODE_BANK0, 0, 0);
    } else {
        gfx_set_boot_bg_mode(MOVIE_XFER_BOOT_MODE_BANK1, 0, 0);
    }
    M2C_FIELD(&g_movie_xfer_state, s32 *, MOVIE_XFER_BANK) = M2C_FIELD(&g_movie_xfer_state, s32 *, (u32)MOVIE_XFER_BANK) ^ 1;
}

/* Hardware-bank palette switch for the movie VRAM transfer: set the sub-screen
 * display control to the OBJ layer when MOVIE_XFER_BANK is 0, to the BG2 layer
 * when it is 1, then flip the bank word for the next transfer.
 * NOTE (same execution): the sibling helper selected when MOVIE_XFER_PALETTE_SOURCE
 * is zero flips the same bank word but sets the boot BG mode instead of the
 * sub-screen layer bits; the caller dispatches between the two. */
void movie_xfer_switch_sub_palette_bank(void) {
    volatile s32 *subDispCnt = MOVIE_XFER_SUB_DISPCNT;
    extern M2C_UNK g_movie_xfer_state;
    if (M2C_FIELD(&g_movie_xfer_state, s32 *, MOVIE_XFER_BANK) != 0)
        goto set_bg2;
    *subDispCnt = (*subDispCnt & ~MOVIE_XFER_SUB_LAYER_MASK) | MOVIE_XFER_SUB_OBJ_ENABLE;
    goto toggle_bank;
set_bg2:
    *subDispCnt = (*subDispCnt & ~MOVIE_XFER_SUB_LAYER_MASK) | MOVIE_XFER_SUB_BG2_ENABLE;
toggle_bank:
    M2C_FIELD(&g_movie_xfer_state, s32 *, MOVIE_XFER_BANK) = M2C_FIELD(&g_movie_xfer_state, s32 *, (unsigned)MOVIE_XFER_BANK) ^ 1;
}

/* Returns the VRAM destination for a movie palette block on the hardware-bank
 * path: bank 0 uses the fixed sub-engine word-VRAM bank, any other bank uses the
 * live BG2 screen base; both are offset by MOVIE_PALETTE_VRAM_OFFSET.
 * NOTE (same execution): movie_palette_vram_dest_alt makes the same
 * MOVIE_XFER_BANK test but returns fixed addresses; the palette-source flag picks
 * between the two. No byte-identical twin of this helper is known. */
s32 movie_palette_vram_dest_hw(void) {
    extern M2C_UNK g_movie_xfer_state;
    s32 bank = M2C_FIELD(&g_movie_xfer_state, s32 *, MOVIE_XFER_BANK);
    s32 dest;
    if (bank == 0) {
        dest = GFX_SUB_ENGINE_VRAM_BASE;
        dest += MOVIE_PALETTE_VRAM_OFFSET;
    } else {
        dest = get_sub_bg2_screen_base();
        dest += MOVIE_PALETTE_VRAM_OFFSET;
    }
    return dest;
}
