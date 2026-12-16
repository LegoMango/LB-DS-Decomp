/* 31 functions from 0x0202778C to 0x020286E0 (main), found by ds-decomp. */
#include "common.h"
#pragma cplusplus on
static inline s32 call_method8(void *obj) {
    return ((Object_020a6fe8 *)obj)->method8();
}
#pragma cplusplus reset


void movie_vram_transfer_flush(void *paletteArg) {
    extern M2C_UNK g_movie_xfer_state;
    M2C_UNK movie_palette_vram_dest_hw(void);
    M2C_UNK movie_palette_vram_dest_alt(void);
    M2C_UNK mods_frame_prepare_guarded(void *, M2C_UNK, s32, s32);
    void *palette = paletteArg;
    /* Wait for the transfer to be armed and for the periodic timer to fire, consume
     * the tick, then write one palette block to VRAM through the graphics handle
     * (target address picked by the palette-source flag) and disarm the transfer.
     * NOTE (same execution): no byte-identical sibling exists — this is the only
     * function waiting on both the ready and timer-tick flags together. */
    while (*(volatile s32 *)((u8 *)&g_movie_xfer_state + MOVIE_XFER_READY) == 0) {
    }
    while (*(volatile s32 *)((u8 *)&g_movie_xfer_state + MOVIE_XFER_TIMER_TICK) != 1) {
    }
    *(volatile s32 *)((u8 *)&g_movie_xfer_state + MOVIE_XFER_TIMER_TICK) = 0;
    if (*(volatile u8 *)((u8 *)&g_movie_xfer_state + MOVIE_XFER_PALETTE_SOURCE) != 0) {
        mods_frame_prepare_guarded(palette, movie_palette_vram_dest_hw(), 256, 0);
    } else {
        mods_frame_prepare_guarded(palette, movie_palette_vram_dest_alt(), 256, 0);
    }
    *(volatile s32 *)((u8 *)&g_movie_xfer_state + MOVIE_XFER_READY) = 0;
}

/* Periodic timer callback for the movie VRAM transfer: mark a tick as fired by
 * setting MOVIE_XFER_TIMER_TICK, which movie_vram_transfer_flush waits on and
 * then clears. NOTE (same execution): card_fs_ack_handler and the other state
 * flag setters share the one-field-store shape but write different globals and
 * offsets, so none is a byte-identical twin of this tick notification. */
void movie_xfer_timer_tick_notify(void) {
    extern M2C_UNK g_movie_xfer_state;
    M2C_FIELD(&g_movie_xfer_state, s32 *, MOVIE_XFER_TIMER_TICK) = 1;
}

/* Set the movie VRAM-transfer mode word MOVIE_XFER_FLAGS to `flags` (one of the
 * MOVIE_XFER_FLAG_* values). The movie screen's item and button callbacks use
 * this to pause, resume, skip the per-frame palette flush or loop the stream.
 * NOTE (same execution): no byte-identical twin. Other single-store setters
 * such as movie_xfer_timer_tick_notify write different fields of the same
 * g_movie_xfer_state block. */
void movie_xfer_flags_set(s32 flags) {
    extern M2C_UNK g_movie_xfer_state;
    M2C_FIELD(&g_movie_xfer_state, s32 *, MOVIE_XFER_FLAGS) = flags;
}

/* Return the movie VRAM-transfer status byte (MOVIE_XFER_STATE: 0 running, 1 stopped).
 * NOTE (same execution): movie_transfer_is_active reads another byte of the same
 * g_movie_xfer_state block the same way; only the field offset differs. */
u8 movie_xfer_get_state(void) {
    extern M2C_UNK g_movie_xfer_state;
    return M2C_FIELD(&g_movie_xfer_state, u8 *, MOVIE_XFER_STATE);
}

u8 movie_transfer_is_active(void) {
    extern M2C_UNK g_movie_xfer_state;

    /* Return MOVIE_XFER_ACTIVE from the movie-transfer state: nonzero while the
     * background streaming task is installed.
     * NOTE (same execution): movie_xfer_get_state (this file) reads MOVIE_XFER_STATE
     * from this same global with the same literal-pool load, and read-one-flag getters
     * such as field_map_ui_screen_ready run the identical ldr/ldrb/bx sequence on
     * their own state globals. */
    return M2C_FIELD(&g_movie_xfer_state, u8 *, MOVIE_XFER_ACTIVE);
}

#pragma opt_propagation off
/* Same execution as the original: archive/notify setup, texture allocation and the
   periodic timer install; compiles to the same logic but not byte-identical under this
   file's MWCC build (literal-pool/CSE differences). */
void func_02027858(s32 arg0, void *arg1) {
    extern M2C_UNK g_movie_xfer_state;
    extern M2C_UNK data_02151a80;
    extern M2C_UNK g_movie_xfer_fade_step;
    extern M2C_UNK volatile g_movie_xfer_effect_tag;
    extern M2C_UNK data_02151ac8;
    extern M2C_UNK data_02151a54;
    extern M2C_UNK g_effect_task_mgr;
    extern M2C_UNK data_02143f0c;
    extern M2C_UNK data_02143f1c;
    extern M2C_UNK data_02143f34;
    void movie_xfer_timer_tick_notify(void);
    void func_02027ca0(void);
    s32 fs_region_get_size(s32);
    s32 fs_region_get_base(s32);
    s32 mods_data_block_size(void);
    void mods_pool_init_anim_stream(s32, s32);
    void mods_pool_init_shared_streams(s32, s32);
    void text_format(void *, void *, s32);
    void archive_request_init_idle(void *);
    s32 archive_read_file_by_path(void *, void *);
    void *mods_graphics_info_create(void *, s32);
    void gfx_set_brightness(void *, s32);
    void gfx_switch_display_mode(s32);
    void func_0211057c(s32, s32, s32);
    s32 get_sub_bg2_screen_base(void);
    s32 movie_xfer_deferred_functor_acquire(void *, s32, s32);
    void *movie_xfer_functor_init(void *, void *, s32);
    void display_object_register(s32, s32, void *, s32, s32, void *, s32);
    s32 mods_graphics_info_get_frame_count_guarded(void *);
    s32 mods_graphics_info_get_block_samples_guarded(void *);
    void *mods_graphics_info_get_sample_rate_guarded(void *);
    s32 mods_graphics_info_get_rate_scale(void *);
    u64 msl_ll_div(u64, u64);
    void *effect_alloc(s32, void *, s32);
    void *mem_fill_bytes(void *, s32, s32);
    void func_0210ea5c(void *);
    void timer_event_init(void *);
    u64 timer_get_time(void);
    void timer_sched_start_at(void *, u64, u64, void *, void *);
    s32 effect_task_create(void *, void *, s32, void *, s32, s32);
    u8 buf[64];
    u8 *bufp;
    u32 a;
    u32 b;
    u32 thresh;
    u32 c;
    s32 v;
    s32 idx;
    void *p;
    s32 entry;
    u64 q;
    u64 now;
    u64 q1;
    u64 scaled;
    u32 period;
    s32 div_result;
    u32 mult;
    void *alloc;
    s32 res;
    void *res2;
    s32 tmp;
    M2C_FIELD(&g_movie_xfer_state, u8 *, 2) = 0;
    M2C_FIELD(&g_movie_xfer_state, s32 *, 12) = 0;
    *(u8 *)&g_movie_xfer_state = 0;
    M2C_FIELD(&g_movie_xfer_state, u8 *, 4) = 0;
    a = fs_region_get_size(3);
    b = fs_region_get_base(3);
    thresh = mods_data_block_size();
    if (b - a < thresh)
        return;
    thresh = mods_data_block_size();
    c = fs_region_get_size(3);
    mods_pool_init_anim_stream(c, thresh);
    mods_pool_init_shared_streams(0, 0);
    p = M2C_FIELD(arg1, void **, 344);
    bufp = buf;
    v = call_method8(arg1);
    idx = v - 1;
    if (arg0 == 0) {
        entry = M2C_FIELD(&data_02143f0c, s32 *, idx * 4);
        ((void (*)(void *, void *, s32, s32))text_format)(bufp, &data_02143f1c, M2C_FIELD(p, s8 *, 8), entry);
    } else {
        text_format(bufp, &data_02143f34, M2C_FIELD(p, s8 *, 8));
    }
    M2C_FIELD(&g_movie_xfer_state, u8 *, 3) = 1;
    archive_request_init_idle(&data_02151a80);
    if (archive_read_file_by_path(&data_02151a80, bufp) == 0) {
        *(u8 *)&g_movie_xfer_state = 1;
        return;
    }
    M2C_FIELD(&g_movie_xfer_state, s32 *, 24) = 6;
    M2C_FIELD(&g_movie_xfer_state, void **, 36) = mods_graphics_info_create(&data_02151a80, 6);
    if (M2C_FIELD(&g_movie_xfer_state, void **, 36) == 0) {
        *(u8 *)&g_movie_xfer_state = 1;
        return;
    }
    {
        u8 *gx = (u8 *)67112960;
        M2C_FIELD(&g_movie_xfer_state, s32 *, 28) = *(u32 *)gx & 96;
        gx += 108;
        gfx_set_brightness(gx, -16);
    }
    gfx_set_brightness((void *)67108972, -16);
    gfx_switch_display_mode(4);
    func_0211057c(0, 106954752, 131072);
    func_0211057c(0, get_sub_bg2_screen_base(), 131072);
    *(u8 *)&g_movie_xfer_fade_step = 0;
    res = movie_xfer_deferred_functor_acquire((void *)12, (void *)&g_movie_xfer_effect_tag, 577);
    if (res) {
        res2 = movie_xfer_functor_init((void *)res, (void *)&g_movie_xfer_effect_tag, 577);
        display_object_register(41, 0, &data_02151ac8, 512, 0, res2, 0);
    }
    res = movie_xfer_deferred_functor_acquire((void *)12, (void *)&g_movie_xfer_effect_tag, 586);
    if (res) {
        res2 = movie_xfer_functor_init((void *)res, (void *)&g_movie_xfer_effect_tag, 586);
        display_object_register(42, 0, &data_02151ac8, 512, 0, res2, 0);
    }
    M2C_FIELD(&g_movie_xfer_state, u8 *, 6) = 1;
    tmp = M2C_FIELD(&g_movie_xfer_state, s32 *, 64);
    if (tmp != 0) {
        gfx_set_brightness((void *)67113068, -16);
    }
    M2C_FIELD(&g_movie_xfer_state, s32 *, 44) = 0;
    M2C_FIELD(&g_movie_xfer_state, s32 *, 48) = 0;
    M2C_FIELD(&g_movie_xfer_state, s32 *, 52) = mods_graphics_info_get_frame_count_guarded(M2C_FIELD(&g_movie_xfer_state, void **, 36));
    M2C_FIELD(&g_movie_xfer_state, s32 *, 56) = mods_graphics_info_get_block_samples_guarded(M2C_FIELD(&g_movie_xfer_state, void **, 36));
    q = msl_ll_div((u64)(u32)mods_graphics_info_get_sample_rate_guarded(M2C_FIELD(&g_movie_xfer_state, void **, 36)) << 24,
                      (u64)(u32)M2C_FIELD(&g_movie_xfer_state, s32 *, 56) * (u64)(u32)mods_graphics_info_get_rate_scale(M2C_FIELD(&g_movie_xfer_state, void **, 36)));
    M2C_FIELD(&g_movie_xfer_state, u32 *, 8) = (u32)(q + 1);
    mult = (u32)(q + 1) * (M2C_FIELD(&g_movie_xfer_state, s32 *, 24) + 1);
    M2C_FIELD(&g_movie_xfer_state, s32 *, 72) = mult;
    alloc = effect_alloc((mult * M2C_FIELD(&g_movie_xfer_state, s32 *, 56)) << 1, (void *)&g_movie_xfer_effect_tag, 630);
    M2C_FIELD(&g_movie_xfer_state, void **, 16) = alloc;
    func_0210ea5c(mem_fill_bytes(alloc, 0, (M2C_FIELD(&g_movie_xfer_state, s32 *, 72) * M2C_FIELD(&g_movie_xfer_state, s32 *, 56)) << 1));
    M2C_FIELD(&g_movie_xfer_state, s32 *, 76) = 0;
    M2C_FIELD(&g_movie_xfer_state, s32 *, 80) = 0;
    M2C_FIELD(&g_movie_xfer_state, s32 *, 60) = 0;
    M2C_FIELD(&g_movie_xfer_state, s32 *, 84) = 0;
    M2C_FIELD(&g_movie_xfer_state, s32 *, 88) = 0;
    M2C_FIELD(&g_movie_xfer_state, s32 *, 68) = 0;
    M2C_FIELD(&g_movie_xfer_state, s32 *, 64) = 1;
    M2C_FIELD(&g_movie_xfer_state, u8 *, 1) = 0;
    timer_event_init(&data_02151a54);
    now = timer_get_time();
    div_result = mods_graphics_info_get_rate_scale(M2C_FIELD(&g_movie_xfer_state, void **, 36));
    q1 = msl_ll_div((u64)1000000 << 24, (u64)(u32)div_result);
    scaled = (q1 * 33514) >> 6;
    period = (u32)msl_ll_div(scaled, 1000);
    timer_sched_start_at(&data_02151a54, now + 5, (u64)period, (void *)movie_xfer_timer_tick_notify, 0);
    M2C_FIELD(&g_movie_xfer_state, u8 *, 5) = 1;
    if (M2C_FIELD(&g_movie_xfer_state, s32 *, 20) != 0)
        return;
    M2C_FIELD(&g_movie_xfer_state, s32 *, 20) = effect_task_create(&g_effect_task_mgr, (void *)&g_movie_xfer_effect_tag, 27, (void *)func_02027ca0, 0, 0);
}
#pragma optimization_level 3
void func_02027ca0(void) {
 extern M2C_UNK g_movie_xfer_fade_step, g_movie_xfer_state;
 void gfx_set_brightness(void *, s32);
 void movie_audio_stop_voices(void);
 s32 mods_frame_advance_guarded(void *);
 void mods_graphics_advance_stream_guarded(void *);
 u32 fs_card_get_status(void);
 void *mods_graphics_info_get_sample_rate_guarded(void *);
 u32 mods_graphics_info_get_frame_offset_guarded(void *);
 void slot_buffer_write_item_guarded(void *, void *);
 void func_0210ead8(void *, u32);
 void movie_audio_start_voices(void *, u32);
 void mods_graphics_info_advance_checked(void *);
 void mods_graphics_rewind_to_first_frame(void *);
 u32 n, flags; s32 i;
 if (*(u8 *)&g_movie_xfer_fade_step < 2) { gfx_set_brightness((void *)0x0400106c, -16); return; }
 if (*(u8 *)&g_movie_xfer_fade_step == 2) {
  gfx_set_brightness((void *)0x0400106c, 0);
  gfx_set_brightness((void *)0x0400006c, 0);
  *(u8 *)&g_movie_xfer_fade_step = 3;
 }
 if (*(u8 *)&g_movie_xfer_state) return;
 flags=M2C_FIELD(&g_movie_xfer_state,u32 *,12);
 if (flags & 1) {
  if (!M2C_FIELD(&g_movie_xfer_state,u8 *,4) && M2C_FIELD(&g_movie_xfer_state,u8 *,2)==1) {
   movie_audio_stop_voices(); M2C_FIELD(&g_movie_xfer_state,u8 *,4)=1; M2C_FIELD(&g_movie_xfer_state,u8 *,2)=0;
  }
  return;
 }
 M2C_FIELD(&g_movie_xfer_state,u8 *,4)=0;
 if (!(flags&2) && mods_frame_advance_guarded(M2C_FIELD(&g_movie_xfer_state,void **,36))) {
  mods_graphics_advance_stream_guarded(M2C_FIELD(&g_movie_xfer_state,void **,36));
  M2C_FIELD(&g_movie_xfer_state,u32 *,44)++;
  if ((fs_card_get_status() & 0x40000000) || ((fs_card_get_status() & 0x80000000) && mods_graphics_info_get_sample_rate_guarded(M2C_FIELD(&g_movie_xfer_state,void **,36)))) {
   n=mods_graphics_info_get_frame_offset_guarded(M2C_FIELD(&g_movie_xfer_state,void **,36));
   i=0;
   if ((unsigned long long)i<n) do {
    if (!M2C_FIELD(&g_movie_xfer_state,u8 *,2) || M2C_FIELD(&g_movie_xfer_state,u64 *,76)>M2C_FIELD(&g_movie_xfer_state,u64 *,84) || M2C_FIELD(&g_movie_xfer_state,u32 *,72)-(M2C_FIELD(&g_movie_xfer_state,u64 *,84)-M2C_FIELD(&g_movie_xfer_state,u64 *,76))!=0) {
    slot_buffer_write_item_guarded(M2C_FIELD(&g_movie_xfer_state,void **,36),(u8 *)M2C_FIELD(&g_movie_xfer_state,void **,16)+M2C_FIELD(&g_movie_xfer_state,u32 *,60)*2);
    func_0210ead8((u8 *)M2C_FIELD(&g_movie_xfer_state,void **,16)+M2C_FIELD(&g_movie_xfer_state,u32 *,60)*2,M2C_FIELD(&g_movie_xfer_state,u32 *,56)*2);
    }
    i++;
    M2C_FIELD(&g_movie_xfer_state,u32 *,60)+=M2C_FIELD(&g_movie_xfer_state,u32 *,56);
    if (M2C_FIELD(&g_movie_xfer_state,u32 *,60)==M2C_FIELD(&g_movie_xfer_state,u32 *,72)*M2C_FIELD(&g_movie_xfer_state,u32 *,56)) M2C_FIELD(&g_movie_xfer_state,u32 *,60)=0;
    M2C_FIELD(&g_movie_xfer_state,u64 *,84)++;
   } while ((unsigned long long)i<n);
   if (!M2C_FIELD(&g_movie_xfer_state,u8 *,2) && M2C_FIELD(&g_movie_xfer_state,u32 *,44)>=M2C_FIELD(&g_movie_xfer_state,u32 *,24)) {
    movie_audio_start_voices(mods_graphics_info_get_sample_rate_guarded(M2C_FIELD(&g_movie_xfer_state,void **,36)), M2C_FIELD(&g_movie_xfer_state,u32 *,56));
    M2C_FIELD(&g_movie_xfer_state,u8 *,2)=1;
   }
  }
  if (M2C_FIELD(&g_movie_xfer_state,u32 *,44)>=M2C_FIELD(&g_movie_xfer_state,u32 *,24) || !mods_graphics_info_get_sample_rate_guarded(M2C_FIELD(&g_movie_xfer_state,void **,36))) {
   if ((s32)(M2C_FIELD(&g_movie_xfer_state,u64 *,84)-M2C_FIELD(&g_movie_xfer_state,u64 *,76)) <= M2C_FIELD(&g_movie_xfer_state,s32 *,8)*3 && !M2C_FIELD(&g_movie_xfer_state,u8 *,1) && mods_graphics_info_get_sample_rate_guarded(M2C_FIELD(&g_movie_xfer_state,void **,36))) {
    mods_graphics_info_advance_checked(M2C_FIELD(&g_movie_xfer_state,void **,36)); M2C_FIELD(&g_movie_xfer_state,u8 *,1)=1;
   } else { movie_vram_transfer_flush(M2C_FIELD(&g_movie_xfer_state,void **,36)); M2C_FIELD(&g_movie_xfer_state,u8 *,1)=0; }
  }
  M2C_FIELD(&g_movie_xfer_state,u32 *,48)++;
  if (M2C_FIELD(&g_movie_xfer_state,u32 *,48)==M2C_FIELD(&g_movie_xfer_state,u32 *,52)) {
   *(u8 *)&g_movie_xfer_state=1; M2C_FIELD(&g_movie_xfer_state,u8 *,5)=0;
  }
   if (M2C_FIELD(&g_movie_xfer_state,u32 *,12)&4) {
    M2C_FIELD(&g_movie_xfer_state,u32 *,48)=0; mods_graphics_rewind_to_first_frame(M2C_FIELD(&g_movie_xfer_state,void **,36)); M2C_FIELD(&g_movie_xfer_state,u32 *,12)=0;
   }
 } else { *(u8 *)&g_movie_xfer_state=1; M2C_FIELD(&g_movie_xfer_state,u8 *,5)=0; }
}
#pragma optimization_level reset
/* Shut down the movie VRAM-transfer subsystem on leaving the movie screen: mark
 * it stopped, cancel its task and flush pending palette transfers, stop the two
 * sound voices, release the transfer buffer/palette/notify request, restore the
 * video modes and put the sub-screen control bits back.  NOTE: find_similar found
 * no same-execution sibling here - no other function tears down this exact set
 * of transfer state fields. */
void movie_vram_transfer_shutdown(void) {
    extern M2C_UNK g_movie_xfer_state;
    extern M2C_UNK data_02151a54;
    extern M2C_UNK data_02151a80;
    u32 flushed;
    u32 value;
    u32 savedBits;
    volatile u32 *subGfx;

    *(u8 *)&g_movie_xfer_state = 1;
    M2C_FIELD(&g_movie_xfer_state, u8 *, MOVIE_XFER_ACTIVE) = 0;
    if (M2C_FIELD(&g_movie_xfer_state, u32 *, MOVIE_XFER_TASK) == 0)
        return;
    effect_task_release();
    flushed = 0;
    M2C_FIELD(&g_movie_xfer_state, u32 *, MOVIE_XFER_TASK) = 0;
    if ((M2C_FIELD(&g_movie_xfer_state, u32 *, MOVIE_XFER_FLAGS) & 2) == 0) {
        value = M2C_FIELD(&g_movie_xfer_state, u32 *, MOVIE_XFER_FRAME_COUNT) - 1;
        if (value != 0) {
            do {
                movie_vram_transfer_flush(M2C_FIELD(&g_movie_xfer_state, void **, MOVIE_XFER_PALETTE));
                flushed++;
                value = M2C_FIELD(&g_movie_xfer_state, u32 *, MOVIE_XFER_FRAME_COUNT) - 1;
            } while (flushed < value);
        }
    }
    if (((fs_card_get_status() & 1073741824) || (fs_card_get_status() & 2147483648U)) && M2C_FIELD(&g_movie_xfer_state, u8 *, MOVIE_XFER_PHASE) == 1)
        movie_audio_stop_voices();
    gfx_set_brightness((void *)GFX_BRIGHTNESS_MAIN, -16);
    M2C_FIELD(&g_movie_xfer_state, u8 *, MOVIE_XFER_FLAG6) = 0;
    timer_sched_remove(&data_02151a54);
    effect_free(M2C_FIELD(&g_movie_xfer_state, void **, MOVIE_XFER_BUFFER));
    mods_graphics_info_destroy(M2C_FIELD(&g_movie_xfer_state, void **, MOVIE_XFER_PALETTE));
    archive_read_finish(&data_02151a80);
    func_0211057c(0, 106954752, 131072);
    func_0211057c(0, get_sub_bg2_screen_base(), 131072);
    gfx_switch_display_mode(1);
    savedBits = *(volatile u32 *)((u8 *)&g_movie_xfer_state + MOVIE_XFER_GX_STATE);
    subGfx = (volatile u32 *)GFX_DEFAULTS_SUB;
    value = subGfx[0];
    value = (value & ~MOVIE_XFER_GX_MASK) | savedBits;
    subGfx[0] = value;
    gfx_set_brightness((u8 *)subGfx + 108, 0);
}

/* Readable alias for the no-op boot initializer below. */
#define boot_init_noop_02028148 func_02028148

/* Retained no-op boot initializer: game_main_loop calls it during subsystem
 * start-up, but this build has no work for it to do. SAME EXECUTION: every
 * empty void function has this exact one-instruction body (for example
 * boot_init_noop and boot_init_noop_0200c930). */
void func_02028148(void) {
}

void *palette_cycle_effect_init(void *effect, void *paletteRef, s32 cycle, void *allocTag, s32 effectId) {
    M2C_UNK palette_ref_block_init_from_holder(void *, M2C_UNK);
    M2C_UNK list_item_base_init(void *, void *, s32);
    extern M2C_UNK g_palette_cycle_effect_vtable;
    /* Build a palette-cycle display effect: run the list-item base constructor,
     * install this class's vtable, copy the refcounted palette reference into the
     * embedded block and store the owning palette cycle. allocTag/effectId are
     * forwarded to the base constructor but unused there. NOTE (same execution):
     * the sibling constructors in main_02006D9C.c share the base-init/vtable/capture
     * skeleton but install different vtables and helpers, so none matches this one. */
    list_item_base_init(effect, allocTag, effectId);
    M2C_FIELD(effect, M2C_UNK **, PALETTE_CYCLE_EFFECT_VTABLE) = &g_palette_cycle_effect_vtable;
    palette_ref_block_init_from_holder(effect + PALETTE_CYCLE_EFFECT_REF, paletteRef);
    M2C_FIELD(effect, s32 *, PALETTE_CYCLE_EFFECT_CYCLE) = cycle;
    return effect;
}

/* Palette-cycle clear-flag functor vtable slot 02: clear the captured u8 flag byte,
 * then flush the captured cycle's pending label text. NOTE (same execution): the flag
 * clear matches font_clear_flagu8_slot_02/_03, but no byte-identical twin of this
 * flag-clear + label-flush pair exists. */
void clear_palette_flagu8_slot_02(void *functor) {
    M2C_UNK palette_cycle_flush_label_text(s32);
    *M2C_FIELD(functor, s8 **, PALETTE_CYCLE_CLEAR_FLAG_FLAG) = 0;
    palette_cycle_flush_label_text(M2C_FIELD(functor, s32 *, PALETTE_CYCLE_CLEAR_FLAG_CYCLE));
}

/* Acquire a deferred gfx functor node for the palette-cycle queue: recycle the front
 * node from its s_list free list, or effect_alloc a fresh block of `size` attributed
 * to fileTag/line when the list is empty.
 * NOTE (same execution): movie_xfer_deferred_functor_acquire and the other pooled-node
 * wrappers have the same body, differing only in the free list they pass. */
void palette_cycle_deferred_functor_acquire(void *size, s32 fileTag, s32 line) {
    M2C_UNK pooled_node_acquire(void *, void *, s32, s32);
    extern M2C_UNK g_palette_cycle_deferred_functor_queue;
    pooled_node_acquire(&g_palette_cycle_deferred_functor_queue, size, fileTag, line);
}

M2C_UNK palette_cycle_deferred_functor_release(M2C_UNK functor) {
    M2C_UNK s_list_push_front_if_nonzero(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_palette_cycle_deferred_functor_queue;
    /* Recycle a palette-cycle deferred-functor node: push the non-null handle back onto
     * the front of g_palette_cycle_deferred_functor_queue so
     * palette_cycle_deferred_functor_acquire can reuse it. NOTE (same execution):
     * font_fill_data_functor_release and movie_xfer_deferred_functor_release
     * (func_02027444) run this same one-call guarded push through
     * s_list_push_front_if_nonzero; only the free list differs. */
    s_list_push_front_if_nonzero(&g_palette_cycle_deferred_functor_queue, functor);
}

void palette_cycle_deferred_functor_drain(void) {
    M2C_UNK gfx_drain_deferred_functor_direct(M2C_UNK *);
    extern M2C_UNK g_palette_cycle_deferred_functor_queue;
    /* Run one queued palette-cycle deferred gfx functor: pop its node from
     * g_palette_cycle_deferred_functor_queue, invoke its virtual m0 method and
     * free it through the shared gfx_drain_deferred_functor_direct helper.
     * NOTE (same execution): font_fill_data_functor_drain, font_clear_flagu8_functor_drain
     * (font_clear_flagu8_deferred_functor_drain) and the other deferred-functor drain wrappers share this
     * one-call body; only the queue global differs. */
    gfx_drain_deferred_functor_direct(&g_palette_cycle_deferred_functor_queue);
}

s32 palette_cycle_deferred_functor_destroy(s32 functor) {
    s32 palette_cycle_deferred_functor_release(s32);
    /* Destructor for a 28-byte palette-cycle deferred functor: release the palette
     * held in its embedded ref block, then recycle the functor node back onto the
     * shared queue, returning the object unchanged.
     * NOTE (same execution): file_info_type_slot_01, stack_array_entity_ref_slot_01
     * and destroy_effect_task_manager share this release-subobject/release-parent/
     * return-object shape, differing only in the teardown helpers they call. */
    palette_ptr_slot_00(functor + PALETTE_CYCLE_EFFECT_REF);
    palette_cycle_deferred_functor_release(functor);
    return functor;
}

s32 clear_palette_flagu8_slot_00(s32 functor) {
    /* Non-deleting destructor (vtable slot 00) for a palette-cycle clear-flag
     * deferred functor: drop the refcounted palette held by the block at
     * PALETTE_CYCLE_CLEAR_FLAG_REF, leaving the functor itself alive, and return
     * it unchanged.
     * NOTE (same execution): file_info_release, stack_array_entity_ref_slot_00
     * and field_dir_grid_destroy share this release-one-subobject/return-object
     * body, each calling a different teardown helper. */
    M2C_UNK palette_ref_drop(s32);
    palette_ref_drop(functor + PALETTE_CYCLE_CLEAR_FLAG_REF);
    return functor;
}

/*
 * Initialise the 12-byte palette-reference block at `refBlock` from the palette
 * object held at `holder+8`: install the list-item vtable, then the palette-ref
 * vtable, clear the link, copy the object pointer and increment its refcount
 * (no-op for a NULL object).
 * NOTE (same execution): palette_ref_block_init does the same with a direct
 * palette object instead of reading it out of a holder.
 */
M2C_UNK palette_ref_block_init_from_holder(void *refBlock, M2C_UNK holder) {
    extern void *g_list_item_vtable;
    extern void *g_palette_ref_vtable;
    void *palette;

    *(volatile u32 *)refBlock = (u32)&g_list_item_vtable;
    *(u32 *)((u8 *)refBlock + PALETTE_REF_LINK) = 0;
    *(u32 *)refBlock = (u32)&g_palette_ref_vtable;
    palette = M2C_FIELD(holder, void **, PALETTE_REF_HOLDER_OBJ);
    *(void **)((u8 *)refBlock + PALETTE_REF_OBJECT) = palette;
    if (palette)
        ++*(s32 *)((u8 *)palette + PALETTE_CYCLE_REFCOUNT);
}

/*
 * Initialise a 12-byte palette-reference block directly from a palette object:
 * install the list-item vtable then the palette-ref vtable, clear the link,
 * store the object and bump its refcount (no-op when NULL). Returns the block.
 * NOTE (same execution): palette_ref_block_init_from_holder is the same walk but
 * reads the palette object out of a holder instead of taking it directly.
 */
void *palette_ref_block_init(void *refBlock, void *palette) {
    extern void *g_list_item_vtable;
    extern void *g_palette_ref_vtable;

    *(volatile u32 *)refBlock = (u32)&g_list_item_vtable;
    *(u32 *)((u8 *)refBlock + PALETTE_REF_LINK) = 0;
    *(u32 *)refBlock = (u32)&g_palette_ref_vtable;
    *(void **)((u8 *)refBlock + PALETTE_REF_OBJECT) = palette;
    if (palette)
        ++*(s32 *)((u8 *)palette + PALETTE_CYCLE_REFCOUNT);
    return refBlock;
}

/* Drop the palette held by a 12-byte palette-ref block: decrement the palette's
 * refcount (when present) and clear the block's object pointer, leaving the block
 * itself alive. NOTE (same execution): palette_ptr_slot_01 is this same decrement-
 * and-clear teardown followed by an effect_free, and palette_ref_set shares the
 * release step before installing a new palette. */
s32 palette_ref_drop(s32 refBlock) {
    void *palette;

    palette = M2C_FIELD((void *)refBlock, void **, PALETTE_REF_OBJECT);
    if (palette != NULL) {
        M2C_FIELD(palette, s32 *, PALETTE_CYCLE_REFCOUNT) -= 1;
    }
    M2C_FIELD((void *)refBlock, s32 *, PALETTE_REF_OBJECT) = NULL;
}

void *palette_ptr_slot_01(void *refBlock) {
    M2C_UNK effect_free(void *);
    void *palette;

    /* Deleting destructor for a refcounted palette-reference block: drop the held
     * palette's reference and clear its pointer, then return the block to the
     * effect arena. NOTE (same execution): palette_ref_drop is this exact
     * decrement-and-clear teardown without the trailing effect_free; palette_ref_set
     * shares the same release step before installing a new palette. */
    palette = M2C_FIELD(refBlock, void **, PALETTE_REF_OBJECT);
    if (palette != NULL) {
        M2C_FIELD(palette, s32 *, PALETTE_CYCLE_REFCOUNT) =
            (s32)(M2C_FIELD(palette, s32 *, PALETTE_CYCLE_REFCOUNT) - 1);
    }
    M2C_FIELD(refBlock, void **, PALETTE_REF_OBJECT) = NULL;
    effect_free(refBlock);
    return refBlock;
}

/* Replace the palette held by a palette-ref node: drop the old palette's
 * refcount, store the new palette and bump its refcount.
 * NOTE (same execution): palette_ref_copy does the same release/store/acquire
 * but takes the new palette from another ref node rather than a direct pointer. */
void *palette_ref_set(void *ref, void *palette) {
    void *oldPalette;

    oldPalette = M2C_FIELD(ref, void **, PALETTE_REF_OBJECT);
    if (oldPalette != NULL) {
        M2C_FIELD(oldPalette, s32 *, PALETTE_CYCLE_REFCOUNT) = (s32)(M2C_FIELD(oldPalette, s32 *, PALETTE_CYCLE_REFCOUNT) - 1);
    }
    M2C_FIELD(ref, void **, PALETTE_REF_OBJECT) = palette;
    if (palette != NULL) {
        M2C_FIELD(palette, s32 *, PALETTE_CYCLE_REFCOUNT) = (s32)(M2C_FIELD(palette, s32 *, PALETTE_CYCLE_REFCOUNT) + 1);
    }
    return ref;
}

/* Copy a palette reference between two 12-byte palette-ref blocks: release the
 * destination's old palette (if any), copy the source block's palette pointer into
 * the destination, then bump the new palette's refcount (no-op when NULL). Returns
 * the destination block.
 * SAME EXECUTION: palette_ref_set does the same release/store/retain walk with a
 * direct palette object instead of copying it out of a source block;
 * palette_ref_drop and palette_ptr_slot_01 share the decrement-and-clear
 * teardown, and palette_ref_block_init / palette_ref_block_init_from_holder share
 * the retain step. */
void *palette_ref_copy(void *dstRef, void *srcRef) {
    void *newPalette;
    void *oldPalette;

    oldPalette = M2C_FIELD(dstRef, void **, PALETTE_REF_OBJECT);
    if (oldPalette != NULL) {
        M2C_FIELD(oldPalette, s32 *, PALETTE_CYCLE_REFCOUNT) = (s32)(M2C_FIELD(oldPalette, s32 *, PALETTE_CYCLE_REFCOUNT) - 1);
    }
    newPalette = M2C_FIELD(srcRef, void **, PALETTE_REF_OBJECT);
    M2C_FIELD(dstRef, void **, PALETTE_REF_OBJECT) = newPalette;
    if (newPalette != NULL) {
        M2C_FIELD(newPalette, s32 *, PALETTE_CYCLE_REFCOUNT) = (s32)(M2C_FIELD(newPalette, s32 *, PALETTE_CYCLE_REFCOUNT) + 1);
    }
    return dstRef;
}

/* Initialise a palette-cycle object: clear the state/pause/claimed bytes, set up
 * the empty rotation and sequence s-lists, store the creation flags, and reset
 * the palette index, timestamp, refcount, palette handle and child effect slots.
 * Called by palette_cycle_create on its freshly allocated 72-byte object.
 * No byte-identical sibling: the similar grid_overlay_init and
 * sprite_attr_manager_base_init constructors use different fields and defaults. */
void *palette_cycle_init(void *cycle, s32 flags) {
    M2C_UNK s_list_init(void *);
    M2C_FIELD(cycle, s8 *, PALETTE_CYCLE_STATE) = 0;
    M2C_FIELD(cycle, s8 *, PALETTE_CYCLE_PAUSED) = 0;
    M2C_FIELD(cycle, s8 *, PALETTE_CYCLE_CLAIMED) = 0;
    s_list_init(cycle + PALETTE_CYCLE_ROT_LIST);
    s_list_init(cycle + PALETTE_CYCLE_SEQ_LIST);
    M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_FLAGS) = flags;
    M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_INDEX) = 0;
    M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_LAST_TIME) = -1;
    M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_REFCOUNT) = 0;
    M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_PALETTE) = 0;
    M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_FLAG2_FX) = 0;
    M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_SECOND_FX) = 0;
    M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_LABEL_CALLBACK) = 0;
    return cycle;
}

/* Destroy a palette-cycle object: release its child effects, destroy the emptied
 * sequence (+20) and rotation (+4) lists, and return the cycle handle.
 * NOTE (same execution): sim_pool_destroy_embedded_arrays and
 * sim_index_and_instance_pool_slot_00 use the same tear-down-and-return skeleton
 * for their own embedded lists. */
s32 palette_cycle_destroy(s32 cycle) {
    M2C_UNK palette_cycle_release_children();
    M2C_UNK s_list_dtor(s32);
    palette_cycle_release_children();
    s_list_dtor(cycle + PALETTE_CYCLE_SEQ_LIST);
    s_list_dtor(cycle + PALETTE_CYCLE_ROT_LIST);
    return cycle;
}

/* Claims a palette cycle for a graphics request: paused cycles and those without
 * a palette handle are rejected, otherwise the claimed byte is set and the result
 * is 1 if it was already claimed or still idle, 0 on a fresh successful claim.
 * NOTE (same execution): no byte-identical sibling exists; this one claim gate is
 * shared by the g_game_state_root readiness scans in several UI files. */
s32 palette_cycle_claim(void *cycle) {
    s32 alreadyBusy;

    if ((M2C_FIELD(cycle, u8 *, PALETTE_CYCLE_PAUSED) != 0) || (M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_PALETTE) == 0)) {
        return 0;
    }
    if ((M2C_FIELD(cycle, u8 *, PALETTE_CYCLE_CLAIMED) != 0) || (M2C_FIELD(cycle, u8 *, PALETTE_CYCLE_STATE) == PALETTE_CYCLE_IDLE)) {
        alreadyBusy = 1;
    } else {
        alreadyBusy = 0;
    }
    M2C_FIELD(cycle, u8 *, PALETTE_CYCLE_CLAIMED) = 1U;
    return alreadyBusy;
}

void palette_cycle_rotation_add(void *cycle, u32 first, u32 last, u8 period) {
    void *effect_alloc(s32, void *, s32);
    void s_list_push_front_at4(void *, void *);
    extern void *g_list_item_vtable;
    extern void *g_palette_cycle_rotation_vtable;
    extern void *g_palette_cycle_effect_tag;
    u32 temp;
    void *rotation;

    /* Queue a colour-index rotation on a palette cycle: order the two bounds, allocate
     * a rotation list node and fill in its first/last colour indices and frame period,
     * then push it onto the cycle's rotation list.
     * NOTE (same execution): no other function queues a rotation entry; sequence
     * entries are queued separately by palette_cycle_apply_pending. */
    if (last < first) {
        temp = first;
        first = last;
        last = temp;
    }
    rotation = effect_alloc(PAL_ROT_NODE_SIZE, &g_palette_cycle_effect_tag, PAL_ROT_NODE_TAG);
    if (rotation != NULL) {
        *(volatile u32 *)rotation = (u32)&g_list_item_vtable;
        *(u32 *)((u8 *)rotation + S_LIST_NODE_NEXT) = 0;
        *(u32 *)rotation = (u32)&g_palette_cycle_rotation_vtable;
        *(u8 *)((u8 *)rotation + PAL_ROT_FIRST) = (u8)first;
        *(u8 *)((u8 *)rotation + PAL_ROT_LAST) = (u8)last;
        *(u8 *)((u8 *)rotation + PAL_ROT_PERIOD) = period;
    }
    s_list_push_front_at4((u8 *)cycle + PALETTE_CYCLE_ROT_LIST, rotation);
}

/* Write one u16 colour into a palette cycle's palette at (paletteIndex * 16) + colorIndex
 * and mark the cycle dirty; paused cycles and cycles without a palette handle are skipped.
 * NOTE (same execution): no byte-identical sibling exists — palette_cycle_read_template and
 * func_0202854c share this guard/write skeleton but copy whole 32-byte templates instead. */
void palette_cycle_set_color(void *cycle, s32 paletteIndex, s32 colorIndex, u16 color) {
    u16 *colors;

    if (M2C_FIELD(cycle, u8 *, PALETTE_CYCLE_PAUSED) != 0) {
        return;
    }
    if (!M2C_FIELD(cycle, void *volatile *, PALETTE_CYCLE_PALETTE)) {
        return;
    }
    colors = M2C_FIELD(M2C_FIELD(cycle, void **, PALETTE_CYCLE_PALETTE), u16 **, PALETTE_DATA);
    colors[(paletteIndex * 16) + colorIndex] = color;
    M2C_FIELD(cycle, u8 *, PALETTE_CYCLE_STATE) = PALETTE_CYCLE_DIRTY;
}

/* Read one 32-byte (16-colour) palette template out of a palette cycle into
 * templateBuf: paused cycles and cycles without a palette handle are skipped,
 * and the handle is loaded twice (re-read after the NULL check) on purpose.
 * NOTE (same execution): func_0202854c / palette_cycle_stage and copy_palette_range
 * share this guard / double-load / CpuCopyFast skeleton but copy the opposite
 * direction and mark the cycle dirty; no byte-identical whole-function twin. */
void palette_cycle_read_template(void *cycle, s32 paletteIndex, M2C_UNK templateBuf) {
    M2C_UNK MI_CpuCopyFast(s32, M2C_UNK, M2C_UNK);
    void *palette;
    void *volatile *slot = (void *volatile *)((u8 *)cycle + PALETTE_CYCLE_PALETTE);
    if (M2C_FIELD(cycle, u8 *, PALETTE_CYCLE_PAUSED) != 0)
        return;
    palette = *slot;
    if (palette == NULL)
        return;
    palette = *slot;
    MI_CpuCopyFast(M2C_FIELD(palette, s32 *, PALETTE_DATA) + (paletteIndex << 5), templateBuf, PALETTE_STAGE_BYTES);
}

void copy_palette_range(void *cycle, s32 firstColor, void *dst, s32 colorCount) {
    M2C_UNK msl_memcpy(M2C_UNK, s32, s32);
    void *palette;
    /* Copy `colorCount` u16 colours starting at template index `firstColor` out of a
     * palette cycle's palette into `dst`. Paused cycles and cycles with no palette
     * handle are skipped; a successful copy marks the cycle dirty. The palette handle
     * is loaded twice on purpose (it is re-read after the NULL check). NOTE (same
     * execution): no byte-identical sibling exists — func_0202854c and
     * palette_cycle_read_template share this guard/copy skeleton but use a different
     * copy helper and size. */
    if (M2C_FIELD(cycle, u8 *, PALETTE_CYCLE_PAUSED) != 0)
        return;
    palette = *(void *volatile *)((u8 *)cycle + PALETTE_CYCLE_PALETTE);
    if (palette == NULL)
        return;
    palette = *(void *volatile *)((u8 *)cycle + PALETTE_CYCLE_PALETTE);
    msl_memcpy(dst, *(s32 *)((u8 *)palette + PALETTE_DATA) + (firstColor << 1), colorCount << 1);
    M2C_FIELD(cycle, u8 *, PALETTE_CYCLE_STATE) = PALETTE_CYCLE_DIRTY;
}

/* Install one 32-byte (16-colour) palette template into a palette-cycle object's
 * palette slot and mark the cycle dirty; paused cycles or those with no palette
 * handle are left untouched. NOTE (same execution): palette_cycle_stage does the
 * same copy-and-mark-dirty for every flagged cycle in the registered list. */
void func_0202854c(void *cycle, s32 paletteIndex, void *templateData) {
    M2C_UNK MI_CpuCopyFast(M2C_UNK, s32, M2C_UNK);
    void *palette;
    if (M2C_FIELD(cycle, u8 *, PALETTE_CYCLE_PAUSED) != 0)
        return;
    palette = *(void *volatile *)((u8 *)cycle + PALETTE_CYCLE_PALETTE);
    if (palette == NULL)
        return;
    palette = *(void *volatile *)((u8 *)cycle + PALETTE_CYCLE_PALETTE);
    MI_CpuCopyFast(templateData, *(s32 *)((u8 *)palette + PALETTE_DATA) + (paletteIndex << 5), PALETTE_STAGE_BYTES);
    M2C_FIELD(cycle, u8 *, PALETTE_CYCLE_STATE) = PALETTE_CYCLE_DIRTY;
}

/* Advance one palette cycle by the elapsed frames: rotation entries shift their
 * colour-index range by one slot and sequence entries walk their colour table
 * (optionally ping-ponging) into a destination palette index. Both fire only on
 * their period boundary and mark the cycle dirty.
 * NOTE (same execution): no other function walks both lists in one pass. */
void palette_cycle_tick(void *cycle, s32 time) {
    void *rot;
    s32 elapsed;
    u16 *colors;
    void *seq;
    s32 period;
    s32 last;
    s32 span;
    s32 index;
    u16 saved;
    s32 i;
    s32 end;
    elapsed = time - M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_LAST_TIME);
    if (M2C_FIELD(cycle, u8 *, PALETTE_CYCLE_PAUSED))
        return;
    if (!M2C_FIELD(cycle, void *volatile *, PALETTE_CYCLE_PALETTE))
        return;
    colors = M2C_FIELD(M2C_FIELD(cycle, void **, PALETTE_CYCLE_PALETTE), u16 **, PALETTE_DATA);
    for (rot = M2C_FIELD(cycle, void **, PALETTE_CYCLE_ROT_HEAD); rot; rot = M2C_FIELD(rot, void **, 4)) {
        period = M2C_FIELD(rot, u8 *, PAL_ROT_PERIOD);
        if (elapsed % period == period - 1) {
            i = M2C_FIELD(rot, u8 *, PAL_ROT_FIRST);
            end = M2C_FIELD(rot, u8 *, PAL_ROT_LAST);
            saved = colors[i];
            while (i <= end) {
                colors[i] = colors[i + 1];
                ++i;
                end = M2C_FIELD(rot, u8 *, PAL_ROT_LAST);
            }
            colors[end] = saved;
            M2C_FIELD(cycle, u8 *, PALETTE_CYCLE_STATE) = PALETTE_CYCLE_DIRTY;
        }
    }
    for (seq = M2C_FIELD(cycle, void **, PALETTE_CYCLE_SEQ_HEAD); seq; seq = M2C_FIELD(seq, void **, 4)) {
        period = M2C_FIELD(seq, u8 *, PAL_SEQ_PERIOD);
        if (elapsed % period == period - 1) {
            if (M2C_FIELD(seq, s32 *, PAL_SEQ_STEP) == -1)
                M2C_FIELD(seq, s32 *, PAL_SEQ_STEP) = elapsed;
            last = M2C_FIELD(seq, s32 *, PAL_SEQ_COUNT) - 1;
            span = last * 2;
            index = M2C_FIELD(seq, s32 *, PAL_SEQ_STEP) % (span + 1);
            if (index > last) {
                if (M2C_FIELD(seq, u8 *, PAL_SEQ_PINGPONG))
                    index = span - index;
                else
                    index -= last;
            }
            colors[M2C_FIELD(seq, u8 *, PAL_SEQ_INDEX)] = M2C_FIELD(seq, s32 **, PAL_SEQ_TABLE)[index];
            M2C_FIELD(seq, s32 *, PAL_SEQ_STEP)++;
            M2C_FIELD(cycle, u8 *, PALETTE_CYCLE_STATE) = PALETTE_CYCLE_DIRTY;
        }
    }
    M2C_FIELD(cycle, s32 *, PALETTE_CYCLE_LAST_TIME) = elapsed;
}
