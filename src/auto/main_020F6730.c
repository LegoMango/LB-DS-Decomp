/* 30 functions from 0x020F6730 to 0x020F765C (main), found by ds-decomp. */
#include "common.h"

/* 216-byte MODS graphics info block: allocated by mods_graphics_info_create, filled by
 * mods_archive_read_into_info, released by mods_graphics_info_cleanup. +0 is the
 * ModsArchiveStream reader (vtable methods at +24 and +4); +92/+96 are
 * slot_count-entry pointer tables and +112/+116 a fixed two-entry table. */
typedef struct ModsGraphicsInfo {
    /* 0 */ void *stream;
    u8 pad004[12 - 4];
    /* 12 */ s32 frame_count;
    u8 pad010[52 - 16];
    /* 52 */ void *graphics;
    u8 pad038[88 - 56];
    /* 88 */ void *anim_data;
    /* 92 */ void **sprite_buffers;
    /* 96 */ void **palette_buffers;
    /* 100 */ void *table_64;
    /* 104 */ void *buffer_68;
    /* 108 */ void *buffer_6C;
    /* 112 */ void *buffers[2];
    u8 pad078[148 - 120];
    /* 148 */ void *records;
    u8 pad098[168 - 152];
    /* 168 */ u32 slot_count;
} ModsGraphicsInfo;

#pragma cplusplus on
/* Vtable interface of the 20-byte C++ archive-stream reader: close (m0),
 * deleting destructor (m1), seek (m2) and read (m3). */
struct ModsArchiveStream {
    virtual void m0();
    virtual void m1();
    virtual s32 m2(s32);
    virtual s32 m3(void *, u32);
};
extern "C" s32 movie_xfer_alloc_tracked(u32);
extern "C" s32 func_0211057c(s32, void *, s32);
extern "C" s32 mem_fill_bytes(void *, s32, s32);
extern "C" s32 mods_pool_get_data_block(void);
extern "C" s32 mods_pool_get_palette_block(void);
extern "C" s32 mods_pool_get_blank_block(void);
extern "C" s32 mods_pool_get_index_block(void);
#pragma cplusplus off


void game_main_loop(void) {
    extern u16 g_file_io_lock_id;
    extern u32 g_debug_text_spell[16], g_debug_text_free_memory[16], gp_field_state[3], g_frame_tick_counter, g_main_power_state, g_timing_state[3], g_effect_task_mgr[11],
        g_debug_text_fps[16], g_debug_text_build[16], g_fmt_free_memory[4], g_fmt_fps[2], g_fmt_build, g_debug_spell_text_0, g_debug_spell_text_1,
        g_debug_text_queued_user0, g_debug_text_queued_user1, g_debug_text_pending_cmds, g_fmt_user0_commands, g_fmt_user1_commands, g_fmt_balance_count, g_debug_spell_name_and_idx, g_debug_spell_idx,
        g_fmt_spell_named, g_fmt_spell_on;
    unsigned long long get_time_ms(void);
    u8 firmwareSettings[84];
    u32 fpsElapsedFrames;
    u32 *fieldStateBase;
    u32 *debugTextList;
    u32 movieActive;
    unsigned long long nowMs;
    u32 frameStart;
    unsigned long long oldMs;

    /* Run every subsystem's one-time boot initializer, then enter the game's
       frame loop: wait for VBlank (twice when the frame came in short), pump the
       power/effect tasks, and append whichever debug lines the input flags ask
       for (free memory, FPS, build, RNG scratch, query counts, spell).
       NOTE (same execution): no byte-identical twin of this whole loop is known;
       vblank_isr performs the IRQ-side half of the per-frame tick. */
    func_0204c608();
    boot_init_noop_020f170c();
    crc32_table_init();
    overlay_load_state_clear_first_entry();
    event_listener_pool_init();
    boot_init_noop_0204df78();
    boot_subsystem_init_noop();
    func_02028148();
    boot_subsystem_init_noop_2();
    func_0202d960();
    boot_init_noop_020273c4();
    menu_boot_placeholder();
    boot_init_noop_0200c858();
    func_02024ecc();
    boot_init_noop_0200c930();
    upgrade_blueprint_refs_create();
    current_query_ref_pair_init();
    query_param_pair_primary_kind_init();
    archive_stream_system_init();
    init_display_system();
    text_overlay_init();
    func_0203dc24();
    MsgState_Init();
    text_buffer_manager_create();
    error_text_init();
    timer_message_task_init();
    boot_init_noop_020f2330();
    boot_init_noop_020f22e4();
    func_020894a4();
    get_hud_context();
    hud_context_init();
    rng_seed_context_init();
    language_state_reset();
    boot_init_noop();
    catalog_blueprint_register_menus();
    team_sim_event_register_menus();
    gfx_display_init_noop_thunk();
    g_file_io_lock_id = alloc_lock_id();
    game_settings_state_init();
    ui_window_register_command_listener();
    field_map_ui_menu_init();
    user_army_squad_manager_system_init();
    field_scene_menu_init();
    grid_overlay_register_menu();
    scripting_macros_timer_register_menus();
    puzzle_targets_register_menus();
    script_info_menu_register_menus();
    particle_effects_register_menus();
    effects_init();
    gfx_set_brightness((void *)GFX_BRIGHTNESS_MAIN, 4294967280U);
    gfx_set_brightness((void *)GFX_BRIGHTNESS_SUB, 4294967280U);
    key_config_ui_manager_create();
    input_flags_init();
    pathfind_context_register_menus();
    camera_task_init();
    user_widget_boot_init();
    user_widget_node_pool_init();
    radio_button_widget_pool_init();
    user_palette_button_widget_pool_init();
    func_02031abc();
    func_0204c608();
    wait_for_vblank();
    *(volatile u16 *)GFX_POWCNT1_REG &= ~GFX_POWCNT1_UNLOCK;
    gfx_switch_display_mode(1);
    gfx_setup_ortho_camera();
    firmware_user_settings_read(firmwareSettings);
    game_language_from_firmware_code(firmwareSettings[0]);
    error_text_gfx_load();
    get_query_state();
    query_state_register_result_menus();
    func_020a68d0();
    game_system_init();
    ui_manager_set_mode(1);
    get_hud_context();
    hud_icon_load_finalize();
    load_spinning_lego_brick_graphics();
    splash_effect_create(0);
    for (;;) {
        movieActive = movie_transfer_is_active();
        fieldStateBase = &gp_field_state[0];
        frameStart = g_frame_tick_counter;
        error_text_poll_power_phase(g_main_power_state);
        nowMs = get_time_ms();
        g_timing_state[TIMING_STATE_TICK_OFF]++;
        if (!movieActive)
            wait_for_vblank();
        effect_task_manager_tick(g_effect_task_mgr);
        oldMs = get_time_ms();
        if (!movieActive && oldMs - nowMs < 20)
            wait_for_vblank();
        debugTextList = (u32 *)gp_field_state[0];
        if (!debugTextList)
            continue;
        debug_text_list_clear(debugTextList);
        if (*(u8 *)(getInputFlags() + INPUT_FLAG_OPTION_23)) {
            zero_memory(g_debug_text_free_memory, 0, 64);
            text_format(g_debug_text_free_memory, g_fmt_free_memory, effect_arena_total_free_size());
            field_debug_text_add(debugTextList, g_debug_text_free_memory);
        }
        if (*(u8 *)(getInputFlags() + INPUT_FLAG_SHOW_FPS)) {
            zero_memory(g_debug_text_fps, 0, 64);
            fpsElapsedFrames = g_frame_tick_counter;
            fpsElapsedFrames -= frameStart;
            fpsElapsedFrames = u32_divmod(60, fpsElapsedFrames);
            text_format(g_debug_text_fps, g_fmt_fps, fpsElapsedFrames);
            field_debug_text_add(debugTextList, g_debug_text_fps);
        }
        if (*(u8 *)(getInputFlags() + INPUT_FLAG_SHOW_BUILD)) {
            zero_memory(g_debug_text_build, 0, 64);
            text_format(g_debug_text_build, &g_fmt_build, DEBUG_BUILD_VERSION);
            field_debug_text_add(debugTextList, g_debug_text_build);
        }
        if (*(u8 *)(getInputFlags() + INPUT_FLAG_OPTION_25)) {
            zero_memory(&g_debug_spell_text_0, 0, 64);
            zero_memory(&g_debug_spell_text_1, 0, 64);
            rng_get_context();
        }
        if (*(u8 *)(getInputFlags() + INPUT_FLAG_SHOW_QUERY_COUNTS)) {
            zero_memory(&g_debug_text_queued_user0, 0, 64);
            zero_memory(&g_debug_text_queued_user1, 0, 64);
            zero_memory(&g_debug_text_pending_cmds, 0, 64);
            oldMs = query_user_queued_count(0);
            nowMs = query_user_queued_count(1);
            text_format(&g_debug_text_queued_user0, &g_fmt_user0_commands, (u32)oldMs);
            field_debug_text_add(gp_field_state[0], &g_debug_text_queued_user0);
            text_format(&g_debug_text_queued_user1, &g_fmt_user1_commands, (u32)nowMs);
            field_debug_text_add(gp_field_state[0], &g_debug_text_queued_user1);
            text_format(&g_debug_text_pending_cmds, &g_fmt_balance_count, query_pending_count());
            field_debug_text_add(gp_field_state[0], &g_debug_text_pending_cmds);
        }
        if (*(u8 *)(getInputFlags() + INPUT_FLAG_OPTION_28)) {
            zero_memory(g_debug_text_spell, 0, 64);
            if (g_debug_spell_name_and_idx)
                text_format(g_debug_text_spell, &g_fmt_spell_named, g_debug_spell_name_and_idx, g_debug_spell_idx);
            else
                text_format(g_debug_text_spell, &g_fmt_spell_on);
            field_debug_text_add(gp_field_state[0], g_debug_text_spell);
        }
    }
}

/* Line-0 VBlank ISR: arm the pending movie palette transfer, restore the BG2
 * screen graphics for a pending video-mode change, advance the real-time frame
 * tick, then set the VBlank event flag to wake IRQ waiters.
 * NOTE (same execution): these three calls and the single flag OR are the whole
 * handler; no other routine marks the VBlank line serviced this way. */
void vblank_isr(void) {
    void movie_xfer_arm_palette_transfer(void);
    void video_mode_vblank_restore_gfx(void);
    void frame_tick_increment(void);
    extern M2C_UNK g_irq_vectors;
    movie_xfer_arm_palette_transfer();
    video_mode_vblank_restore_gfx();
    frame_tick_increment();
    M2C_FIELD(&g_irq_vectors, s32 *, OS_IRQ_FLAGS_OFF) = (s32)(M2C_FIELD(&g_irq_vectors, s32 *, OS_IRQ_FLAGS_OFF) | OS_IRQ_VBLANK_BIT);
}

/* Shutdown cleanup for the effect task manager: drain the pending list at
 * EFFECT_TASK_MGR_LIST and then the active list at +0, leaving both empty.
 * NOTE (same execution): reverses the two s_list_init calls made by
 * init_effect_task_manager; the two-list destroy-and-return skeleton is shared
 * with other destructor slots, but those call their own free helpers. */
s32 destroy_effect_task_manager(s32 mgr) {
    M2C_UNK s_list_dtor(s32);
    s_list_dtor(mgr + EFFECT_TASK_MGR_LIST);
    s_list_dtor(mgr);
    return mgr;
}

/* Thin wrapper around the MODS loader: marks the call site with the no-op assert
 * hook, then loads the archive into the info block.
 * NOTE (same execution): the core loader mods_archive_read_into_info shares its
 * execution with the related MODSN2/MODSN3 loader variants in other units. */
void mods_graphics_archive_load(M2C_UNK info, M2C_UNK stream, M2C_UNK slotCount) {
    M2C_UNK assert_site_hook(s32);
    M2C_UNK mods_archive_read_into_info(M2C_UNK, M2C_UNK, M2C_UNK);
    assert_site_hook(MODS_LOAD_ASSERT_SITE);
    mods_archive_read_into_info(info, stream, slotCount);
}

#pragma cplusplus on
extern "C" void *mods_archive_stream_alloc(u32);
extern "C" s32 mods_archive_stream_construct(void *, void *);
extern "C" void mods_graphics_info_alloc(void);
extern "C" void mods_graphics_info_init(void *);
extern "C" s32 mods_graphics_info_release(s32);
extern "C" void mods_graphics_info_free(s32);
extern "C" void *mods_archive_stream_ctor_vtable;
extern "C" void *mods_archive_stream_vtable;
extern "C" void *mods_graphics_info_create(void *archive, void *slotCount) {
    void **stream;
    void *info;

    /* Build a 20-byte ModsArchiveStream reader over `archive`, allocate and init a
     * 216-byte ModsGraphicsInfo, then load the MODS graphics archive into it with
     * `slotCount` slots. Returns the info block, or 0 if any step fails (releasing
     * the partial info block on load failure). */
    stream = (void **)mods_archive_stream_alloc(20);
    if (stream != 0) {
        stream[0] = &mods_archive_stream_ctor_vtable;
        stream[1] = 0;
        stream[2] = 0;
        stream[0] = &mods_archive_stream_vtable;
    }
    if (stream == 0) {
        return 0;
    }
    if (mods_archive_stream_construct(stream, archive) == 0) {
        if (stream != 0) {
            ((ModsArchiveStream *)stream)->m1();
        }
        return 0;
    }
    info = (void *)((s32 (*)(u32))mods_graphics_info_alloc)(216);
    if (info != 0) {
        info = ((void *(*)(void *))mods_graphics_info_init)(info);
    }
    if (((s32 (*)(void *, void *, void *))mods_graphics_archive_load)(info, stream, slotCount) == 0) {
        if (info != 0) {
            mods_graphics_info_release((s32)info);
            mods_graphics_info_free((s32)info);
        }
        return 0;
    }
    return info;
}
#pragma cplusplus off
s32 mods_archive_stream_deleting_destructor(s32 stream) {
    /* Deleting destructor (slot 1 of mods_archive_stream_vtable): free the
     * tracked stream block via mods_archive_stream_free and return `this`.
     * NOTE (same execution): unit_container_effect_delete,
     * movie_vram_transfer_slot_01 and cxxabiv1_type_info_non_deleting_destructor run the same
     * free-then-return-argument skeleton with their own free helpers. */
    M2C_UNK mods_archive_stream_free();
    mods_archive_stream_free();
    return stream;
}

/* Deleting destructor for a ModsGraphicsInfo block: when `info` is non-null,
 * release its internal buffers via mods_graphics_info_release, then free the
 * 216-byte block itself. The doubled null test is kept for its code shape.
 * NOTE (same execution): this null-guarded release-then-free skeleton is shared
 * with the other deleting-destructor slots, each with its own release/free pair. */
void mods_graphics_info_destroy(s32 info) {
    void mods_graphics_info_free(s32);
    s32 mods_graphics_info_release(s32);
    if ((info == 0) || (info == 0)) {
        return;
    }
    mods_graphics_info_release(info);
    mods_graphics_info_free(info);
}

/* Null-guarded getter for the MODS info's PCM sample rate: returns the header word
 * read by mods_graphics_info_get_sample_rate when `info` is non-null, else 0.
 * `info` reaches that getter in r0 without being passed explicitly. NOTE (same
 * execution): mods_graphics_info_get_rate_scale, mods_graphics_info_get_frame_count_guarded
 * and mods_graphics_info_get_block_samples_guarded share this null-guard-then-call shape. */
s32 mods_graphics_info_get_sample_rate_guarded(s32 info) {
    if (info == 0) {
        return 0;
    }
    return mods_graphics_info_get_sample_rate();
}

/* Return the MODS info's Q24 rate scale, or 0 for a null info pointer.  NOTE (same
 * execution): the sibling guarded header getters for the sample rate, block samples
 * and the +12 header word use this same null-guard-then-call shape. */
s32 mods_graphics_info_get_rate_scale(s32 info) {
    if (info == 0) {
        return 0;
    }
    return mods_graphics_info_read_rate_scale();
}

s32 mods_graphics_info_get_frame_count_guarded(s32 info) {
    /* Returns the total frame count from a MODS graphics info block, or 0 for a
     * null block; the block is forwarded to the getter in r0.
     * NOTE (same execution): mods_graphics_info_get_sample_rate_guarded,
     * mods_graphics_info_get_rate_scale and mods_graphics_info_get_block_samples_guarded
     * run this same null-guard-then-delegate shape with other getters. */
    if (info == 0) {
        return 0;
    }
    return mods_graphics_info_get_frame_count();
}

/* Return the PCM samples per MODS transfer block, or 0 when no graphics info is loaded;
 * this null-guarded wrapper seeds MOVIE_XFER_BLOCK_SAMPLES. NOTE (same execution):
 * sibling guarded header getters mods_graphics_info_get_sample_rate_guarded/mods_graphics_info_get_rate_scale/mods_graphics_info_get_frame_count_guarded share
 * this null-then-delegate shape. */
s32 mods_graphics_info_get_block_samples_guarded(s32 info) {
    s32 mods_graphics_info_get_block_samples();
    if (info == 0) {
        return 0;
    }
    return mods_graphics_info_get_block_samples();
}

s32 mods_frame_advance_guarded(s32 state) {
    s32 mods_frame_advance();
    /* Returns 1 only when the MODS graphics state pointer is nonzero and
     * mods_frame_advance completes a frame; `state` is passed to that callee
     * implicitly in r0. NOTE (same execution): mods_graphics_advance_stream_guarded,
     * mods_graphics_rewind_to_first_frame, mods_frame_prepare_guarded,
     * mods_graphics_info_advance_checked and slot_buffer_write_item_guarded run this
     * same guard-and-call sequence with a different callee. */
    if (state == 0) {
        return 0;
    }
    if (mods_frame_advance() == 1) {
        return 1;
    }
    return 0;
}

/* Rewinds a MODS graphics state to its first frame when the state is present:
 * delegates to mods_graphics_select_first_frame and reports success as 1, else 0.
 * NOTE (same execution): mods_frame_advance_guarded, mods_graphics_advance_stream_guarded,
 * mods_frame_prepare_guarded, mods_graphics_info_advance_checked and
 * slot_buffer_write_item_guarded share this null-then-delegate-then-boolean shape,
 * each with a different MODS graphics callee. */
s32 mods_graphics_rewind_to_first_frame(s32 state) {
    s32 mods_graphics_select_first_frame();
    if (state == 0) {
        return 0;
    }
    if (mods_graphics_select_first_frame() == 1) {
        return 1;
    }
    return 0;
}

/* Advance the MODS graphics stream once for a movie-transfer state: report 1
 * when a frame was decoded, 0 for a null state or a frame-limit stop.
 * NOTE (same execution): mods_frame_prepare_guarded, mods_graphics_info_advance_checked and
 * slot_buffer_write_item_guarded are the same null-guard + call + 0/1-normalise
 * wrapper for their own advance helpers. */
s32 mods_graphics_advance_stream_guarded(ModsGraphicsState *info) {
    s32 mods_graphics_advance_stream();

    if (info == 0) {
        return 0;
    }
    if (mods_graphics_advance_stream() == 1) {
        return 1;
    }
    return 0;
}

s32 mods_frame_prepare_guarded(s32 state) {
    s32 mods_frame_prepare();

    /* Prepare one MODS animation frame only when `state` is non-null. `state` and the
     * remaining argument registers are forwarded to mods_frame_prepare implicitly —
     * the call has no explicit arguments — and its 1/0 result is passed through.
     * NOTE (same execution): mods_frame_advance_guarded, mods_graphics_rewind_to_first_frame,
     * mods_graphics_advance_stream_guarded and the other guarded thunks in this file
     * run the identical null-guard + call + 0/1-normalise sequence with other callees. */
    if (state == 0) {
        return 0;
    }
    if (mods_frame_prepare() == 1) {
        return 1;
    }
    return 0;
}

/* Advances the MODS graphics info one animation step when a valid info pointer is
 * supplied: returns 1 on success, 0 for a null pointer or a frame-limit stop.
 * NOTE (same execution): this null-check wrapper has the same shape as
 * mods_frame_advance_guarded, mods_graphics_rewind_to_first_frame,
 * mods_graphics_advance_stream_guarded, mods_frame_prepare_guarded and
 * slot_buffer_write_item_guarded — each guards its info pointer then normalises its
 * callee's result to 0/1. */
s32 mods_graphics_info_advance_checked(s32 info) {
    s32 mods_graphics_info_advance();
    if (info == 0) {
        return 0;
    }
    if (mods_graphics_info_advance() == 1) {
        return 1;
    }
    return 0;
}

s32 mods_graphics_info_get_frame_offset_guarded(s32 info) {
    s32 mods_graphics_info_get_frame_offset();
    /* Returns the active frame's byte offset from a MODS graphics info block, or 0
     * for a null block; the block is forwarded to the getter in r0.
      * NOTE (same execution): mods_graphics_info_get_sample_rate_guarded,
 * mods_graphics_info_get_rate_scale, mods_graphics_info_get_frame_count_guarded and
 * mods_graphics_info_get_block_samples_guarded run this same null-guard-then-delegate
 * shape with other getters. */
    if (info == 0) {
        return 0;
    }
    return mods_graphics_info_get_frame_offset();
}

s32 slot_buffer_write_item_guarded(s32 graphicsInfo) {
    s32 slot_buffer_write_item();
    /* Guarded entry point for the MODS stream: writes one item into the slot
     * buffer via slot_buffer_write_item only when graphicsInfo is non-null,
     * returning 1 on success and 0 otherwise. The incoming state pointer and
     * data pointer pass straight through to the callee. Same execution as the
     * other guarded advance wrappers in this file, e.g.
     * mods_graphics_advance_stream_guarded and mods_graphics_info_advance_checked. */
    if (graphicsInfo == 0) {
        return 0;
    }
    if (slot_buffer_write_item() == 1) {
        return 1;
    }
    return 0;
}

/* Empty MODS no-op stub between the guarded graphics thunks and the effect
 * arena deleting destructor; it does nothing and compiles to a bare return.
 * NOTE (same execution): every empty function is an equivalent no-op; see
 * mods_noop (main_020F765C.c) and fs_cmd24_complete_noop (main_020F57C4.c). */
void mods_noop_020f6e98(void) {
}

s32 effect_arena_delete_slot_01(s32 self) {
    /* Deleting destructor (vtable slot 1): hand a non-null `self` back to the
     * effect arena through the guarded operator delete and return it.
     * NOTE (same execution): effect_slot_01, unit_container_effect_delete and
     * movie_vram_transfer_slot_01 run this same free-then-return-this slot but
     * call effect_free/movie_xfer_deferred_functor_release directly instead of
     * the guarded operator delete; no byte-identical whole-function twin. */
    void cxx_operator_delete(s32);
    cxx_operator_delete(self);
    return self;
}

/* Tail-call thunk that allocates a MODS graphics info block:
 * mods_graphics_info_create calls this through a u32-size function pointer with
 * 216 in r0, and the tail call forwards that size register to
 * movie_xfer_alloc_tracked untouched. NOTE (same execution):
 * mods_archive_stream_alloc (main_020F765C.c) has this identical body for the
 * 20-byte archive stream. */
void mods_graphics_info_alloc(void) {
    s32 movie_xfer_alloc_tracked();
    movie_xfer_alloc_tracked();
}

void mods_graphics_info_free(s32 info) {
    M2C_UNK heap_free_tracked();

    /* Tail-call the tracked heap free to release a 216-byte MODS graphics info block.
     * NOTE (same execution): mods_graphics_info_alloc is the matching tracked-allocation
     * thunk and mods_archive_stream_free uses the same tail-call shape (without an
     * argument); mods_graphics_info_destroy calls this after releasing the block's buffers. */
    heap_free_tracked(info);
}

void mods_graphics_info_init(void *infoPtr) {
    /* Zero every heap-pointer / stream field of a freshly allocated 216-byte
     * MODS graphics info block so mods_graphics_info_cleanup can safely test
     * them; called by mods_graphics_info_create before the archive is loaded.
     * Same execution family as the other MODSN2/MODSN3 info-block setup routines. */
    ModsGraphicsInfo *info = (ModsGraphicsInfo *)infoPtr;

    info->stream = 0;
    info->sprite_buffers = 0;
    info->palette_buffers = 0;
    info->buffer_68 = 0;
    info->buffer_6C = 0;
    info->buffers[0] = 0;
    info->buffers[1] = 0;
    info->table_64 = 0;
    info->anim_data = 0;
    info->records = 0;
}

/* Release the heap buffers owned by a ModsGraphicsInfo block via
 * mods_graphics_info_cleanup, then return the block pointer unchanged so the
 * call can serve as a deleting destructor returning `this`.
 * NOTE (same execution): unit_container_effect_delete and movie_vram_transfer_slot_01
 * share this cleanup-then-return-argument skeleton. */
s32 mods_graphics_info_release(s32 info) {
    void mods_graphics_info_cleanup(void *);
    mods_graphics_info_cleanup((void *)info);
    return info;
}

#pragma cplusplus on
// Loads a MODS ("MODSN2"/"MODSN3") graphics archive from a ModsArchiveStream into the
// info struct at modsAddr: validates the header and SN3 chunk chain, allocates the
// sprite/palette tables and per-slot buffers, then reads the mode-specific records.
// Returns 1 on success and 0 on failure. Same execution as the related MODS loader
// variants in other units.
extern "C" s32 mods_archive_read_into_info(s32 modsAddr, s32 streamAddr, s32 slotCount) {
    extern u8 g_mods_default_palette[];
    u8 *mods=(u8*)modsAddr; u32 *stream=(u32*)streamAddr; s32 slot; u32 savedPos, dataSize; s32 entry; u32 savedPos2; s32 entry2; s8 chunkTag[2]; u16 chunkLen;
    *(u32*)mods=streamAddr; *(u32*)(mods+212)=stream[2];
    if(!((ModsArchiveStream *)*(u32**)mods)->m3(mods+4,48)) return 0;
    if(*(s8*)(mods+4)!='M'||*(s8*)(mods+5)!='O'||*(s8*)(mods+6)!='D'||*(s8*)(mods+7)!='S'||*(s8*)(mods+8)!='N'||(*(s8*)(mods+9)!='2'&&*(s8*)(mods+9)!='3')||*(u16*)(mods+10)!=10) return 0;
    if(*(s8*)(mods+8)=='N'&&*(s8*)(mods+9)=='3') {
        do {
            u32 posv;
            stream=*(u32**)mods;
            if(!((ModsArchiveStream *)stream)->m3(chunkTag,2)) return 0;
            stream=*(u32**)mods;
            if(!((ModsArchiveStream *)stream)->m3(&chunkLen,2)) return 0;
            stream=*(u32**)mods;
            posv = stream[2];
            if(!((ModsArchiveStream *)stream)->m2(((u32)chunkLen << 2) + posv)) return 0;
        } while(chunkTag[0]!='H'||chunkTag[1]!='E');
    }
    if(*(u16*)(mods+28)!=0&&*(u16*)(mods+28)!=1&&*(u16*)(mods+28)!=2&&*(u16*)(mods+28)!=3&&*(u16*)(mods+28)!=4) return 0;
    *(u32*)(mods+52)=movie_xfer_alloc_tracked(1108);
    func_0211057c(0,(void*)(u32)*(u32*)(mods+52),1108);
    *(u32*)(mods+56)=mods_pool_get_data_block();
    *(u32*)(*(u32*)(mods+52)+60)=mods_pool_get_palette_block();
    *(u32*)(*(u32*)(mods+52)+64)=(u32)g_mods_default_palette;
    *(u32*)(*(u32*)(mods+52)+68)=mods_pool_get_blank_block()+64;
    *(u32*)(mods+76)=*(u32*)(mods+16); *(u32*)(mods+80)=*(u32*)(mods+20);
    *(u32*)(mods+84)=mods_pool_get_index_block();
    *(u32*)(*(u32*)(mods+52)+4)=*(u32*)(mods+16);
    *(u32*)(*(u32*)(mods+52)+8)=*(u32*)(mods+20);
    if(*(u32*)(mods+16)>256) return 0;
    if((u32)slotCount<6) return 0;
    *(u32*)(mods+168)=slotCount;
    *(u32*)(mods+92)=movie_xfer_alloc_tracked(slotCount*4); if(!*(u32*)(mods+92))return 0;
    *(u32*)(mods+96)=movie_xfer_alloc_tracked(*(u32*)(mods+168)*4); if(!*(u32*)(mods+96))return 0;
    for(slot=0;(u32)slot<*(u32*)(mods+168);slot++) {
        ((u32*)*(u32*)(mods+92))[slot]=movie_xfer_alloc_tracked(*(u32*)(mods+20)*256);
        if(!((u32*)*(u32*)(mods+92))[slot])return 0;
        ((u32*)*(u32*)(mods+96))[slot]=movie_xfer_alloc_tracked((*(u32*)(mods+20)>>1)*256);
        if(!((u32*)*(u32*)(mods+96))[slot])return 0;
        func_0211057c(0,(void*)(u32)((u32*)*(u32*)(mods+92))[slot],*(u32*)(mods+20)*256);
        mem_fill_bytes((void*)(u32)((u32*)*(u32*)(mods+96))[slot],128,(*(u32*)(mods+20)>>1)*256);
    }
    *(u32*)(mods+100)=movie_xfer_alloc_tracked(*(u32*)(mods+168)*4); if(!*(u32*)(mods+100))return 0;
    *(u32*)(mods+152)=0; *(u32*)(mods+172)=0;
    for(slot=1;slot<6;slot++) ((u32*)mods)[43+slot]=*(u32*)(mods+168)-slot;
    *(u32*)(mods+196)=0; *(u32*)(mods+160)=0; *(u32*)(mods+156)=0;
    for(slot=0;slot<2;slot++){ u32 v=movie_xfer_alloc_tracked(*(u32*)(mods+36)+1024); ((u32*)mods)[28+slot]=v; if(!v)return 0; }
    if(*(u16*)(mods+28)) {
        *(u32*)(mods+88)=movie_xfer_alloc_tracked(*(u16*)(mods+30)*5368); if(!*(u32*)(mods+88))return 0;
        func_0211057c(0,(void*)(u32)*(u32*)(mods+88),*(u16*)(mods+30)*5368);
    }
    stream=*(u32**)mods; savedPos=stream[2]; ((ModsArchiveStream *)stream)->m2(*(u32*)(mods+44)+*(u32*)(mods+212));
    *(u32*)(mods+148)=movie_xfer_alloc_tracked(*(u32*)(mods+48)*8);
    stream=*(u32**)mods; if(!((ModsArchiveStream *)stream)->m3((void*)(u32)*(u32*)(mods+148),*(u32*)(mods+48)*8))return 0;
    stream=*(u32**)mods; ((ModsArchiveStream *)stream)->m2(savedPos);
    if(*(u16*)(mods+28)==1) {
        stream=*(u32**)mods; savedPos2=stream[2]; ((ModsArchiveStream *)stream)->m2(*(u32*)(mods+40)+*(u32*)(mods+212));
        for(entry=0;entry<*(u16*)(mods+30);entry++) {
            stream=*(u32**)mods; if(!((ModsArchiveStream *)stream)->m3((u8*)*(u32*)(mods+88)+entry*5368+2240,3124))return 0;
            *(u32*)(*(u32*)(mods+88)+entry*5368+5364)=2;
        }
        stream=*(u32**)mods; ((ModsArchiveStream *)stream)->m2(savedPos2);
    } else if(*(u16*)(mods+28)==2) {
        for(entry2=0;entry2<*(u16*)(mods+30);entry2++) *(u32*)(*(u32*)(mods+88)+entry2*5368+460)=2;
    }
    stream=*(u32**)mods; ((ModsArchiveStream *)stream)->m3(&dataSize,4);
    *(u32*)(mods+120)=dataSize>>14; *(u32*)(mods+136)=dataSize&16383; *(u32*)(mods+128)=0;
    stream=*(u32**)mods; ((ModsArchiveStream *)stream)->m3((void*)(u32)*(u32*)(mods+112),*(u32*)(mods+120)+4);
    *(u32*)(mods+144)=1; return 1;
}
#pragma cplusplus off
/* Return the PCM sample rate from the MODS graphics info header word at +32;
 * zero means the movie's audio track is disabled. NOTE (same execution):
 * mods_graphics_info_read_rate_scale and mods_graphics_info_get_frame_count are
 * the same one-word header getter with only the header offset changed. */
s32 mods_graphics_info_get_sample_rate(void *info) {
    return M2C_FIELD(info, s32 *, MODS_GFX_SAMPLE_RATE);
}

/* Returns the Q24 fixed-point rate/period scale stored in the MODS info header
 * at +24 (normally 0x01000000, unity).
 * NOTE (same execution): the sibling header getters
 * mods_graphics_info_get_sample_rate and mods_graphics_info_get_frame_count
 * return their own header word with this same single-field-load body. */
s32 mods_graphics_info_read_rate_scale(void *info) {
    return M2C_FIELD(info, s32 *, MODS_GFX_RATE_SCALE);
}

/* Return the total movie frame count from a MODS graphics info block (header word at +12). */
s32 mods_graphics_info_get_frame_count(ModsGraphicsInfo *info) {
    return info->frame_count;
}

s32 mods_graphics_info_get_block_samples(void *info) {
    /* Number of PCM samples in one movie transfer block: the MODS header word at
     * +32 gates the audio, and +40 selects a 128-sample block instead of 256.
     * NOTE (same execution): the guarded wrapper mods_graphics_info_get_block_samples_guarded has the same shape
     * as the sibling header getters mods_graphics_info_get_sample_rate_guarded/mods_graphics_info_get_rate_scale/mods_graphics_info_get_frame_count_guarded. */
    if (M2C_FIELD(info, s32 *, MODS_GFX_BLOCK_ENABLE) == 0) {
        return 0;
    }
    if (M2C_FIELD(info, s32 *, MODS_GFX_SHORT_BLOCK) != 0) {
        return MODS_GFX_SAMPLES_SHORT;
    }
    return MODS_GFX_SAMPLES_LONG;
}
void mods_graphics_info_cleanup(void *infoPtr) {
    M2C_UNK heap_free_tracked();
    ModsGraphicsInfo *info = (ModsGraphicsInfo *)infoPtr;
    s32 slot;
    s32 buf_index;

    /* Release every heap buffer owned by the MODS graphics info block, close its
     * archive stream and clear the pointers; mods_graphics_info_init sets them up. */
    if (info->stream != 0) {
        (*(void (**)(void *))(*(s32 *)info->stream + 24))(info->stream);
        if (info->stream != 0) {
            (*(void (**)(void *))(*(s32 *)info->stream + 4))(info->stream);
        }
    }
    heap_free_tracked((s32)info->graphics);
    if (info->sprite_buffers != 0) {
        for (slot = 0; slot < info->slot_count; slot++) {
            heap_free_tracked((s32)info->sprite_buffers[slot]);
        }
        heap_free_tracked((s32)info->sprite_buffers);
    }
    if (info->palette_buffers != 0) {
        for (slot = 0; slot < info->slot_count; slot++) {
            heap_free_tracked((s32)info->palette_buffers[slot]);
        }
        heap_free_tracked((s32)info->palette_buffers);
    }
    if (info->table_64 != 0) {
        heap_free_tracked((s32)info->table_64);
    }
    if (info->buffer_68 != 0) {
        heap_free_tracked((s32)info->buffer_68);
    }
    if (info->buffer_6C != 0) {
        heap_free_tracked((s32)info->buffer_6C);
    }
    for (buf_index = 0; buf_index < 2; buf_index++) {
        if (info->buffers[buf_index] != 0) {
            heap_free_tracked((s32)info->buffers[buf_index]);
        }
        info->buffers[buf_index] = 0;
    }
    if (info->records != 0) {
        heap_free_tracked((s32)info->records);
    }
    if (info->anim_data != 0) {
        heap_free_tracked((s32)info->anim_data);
    }
    info->stream = 0;
    info->sprite_buffers = 0;
    info->palette_buffers = 0;
    info->buffer_68 = 0;
    info->buffer_6C = 0;
    info->table_64 = 0;
    info->anim_data = 0;
    info->records = 0;
}
