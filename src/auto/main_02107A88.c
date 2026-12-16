/* 32 functions from 0x021071E8 to 0x021081DC (main), found by ds-decomp. */
#include "common.h"
extern M2C_UNK g_hud_graphic_system, g_hud_sound_list, g_hud_sound_entries, g_hud_graphic_mix_state, g_hud_graphic_data_table, g_hud_graphic_slots, g_hud_item_sublist;
extern s16 g_sound_volume_table[];

#pragma pool_constants on
#pragma pool_data on

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

/* Execution-identical to the target: 4 slots i=0..3, dst=g_hud_graphic_slots+i*372;
   p=item_archive_find_graphic_slot_def(i); if p!=0 copy p[0] to dst+292 and p[1+j] to dst+294+j for
   j<p[0]; if arg0!=0 size=dst[292]<<11, obj=managed_object_alloc(arg0,size,&hud_graphic_slot_object_release,dst,0);
   return 0 on allocation failure, else hud_graphic_slot_teardown(dst) and store obj/size at
   +300/+304; null records and null arg0 skip the slot; return 1. The only
   remaining diff is callee-saved register homes (an MWCC artifact). */
s32 hud_graphic_slots_load(void *arg0)
{
    u8 *item_archive_find_graphic_slot_def(s32);
    s32 managed_object_alloc(s32, s32, s32, s32, s32);
    void hud_graphic_slot_teardown(void *);
    extern s32 g_hud_graphic_slots;
    extern s32 hud_graphic_slot_object_release;
    register s32 obj = 0;
    register s32 size = 0;
    register s32 i = 0;
    register u8 *dst = (u8 *)&g_hud_graphic_slots;
    register u8 *cb = (u8 *)&hud_graphic_slot_object_release;
    s32 seed;
    s32 j;
    u8 *p;

    seed = 0;
    do {
        p = item_archive_find_graphic_slot_def(i);
        if (p != 0) {
            dst[292] = p[0];
            j = seed;
            while (j < p[0]) {
                dst[294 + j] = p[1 + j];
                j++;
            }
            if (arg0 != 0) {
                size = dst[292] << 11;
                obj = managed_object_alloc((s32)arg0, size, (s32)cb, (s32)dst, seed);
                if (obj == 0)
                    return 0;
                hud_graphic_slot_teardown(dst);
                *(s32 *)(dst + 300) = obj;
                *(s32 *)(dst + 304) = size;
            }
        }
        i++;
        dst += 372;
    } while (i < 4);
    return 1;
}

/* Starts playback of a HUD graphic by resource id: resolve the graphic definition,
 * fall back to its stored default priority/slot index for negative arguments, then
 * set the graphic up on the caller's slot handle. Returns 0 if the id has no definition.
 * NOTE (same execution): no byte-for-byte twin of this entry point is known; the
 * definition lookup shares its body with the other item_archive_find_* helpers. */
s32 hud_graphic_play(M2C_UNK slotHandle, s32 slotIndex, s32 priority, s32 resourceId, s32 scaleValue) {
    void *item_archive_find_graphic_def(s32);
    s32 hud_graphic_setup(M2C_UNK, void *, s32, s32, s32, s32, s32, s32, s32, s32);
    s32 resolvedPriority;
    s32 resolvedSlotIndex;
    void *graphicDef;

    resolvedSlotIndex = slotIndex;
    resolvedPriority = priority;
    graphicDef = item_archive_find_graphic_def(resourceId);
    if (graphicDef == NULL) {
        return 0;
    }
    if (resolvedPriority < 0) {
        resolvedPriority = (s32)M2C_FIELD(graphicDef, u8 *, HUD_GRAPHIC_DEF_PRIORITY);
    }
    if (resolvedSlotIndex < 0) {
        resolvedSlotIndex = (s32)M2C_FIELD(graphicDef, u8 *, HUD_GRAPHIC_DEF_SLOT_INDEX);
    }
    return hud_graphic_setup(slotHandle, graphicDef, resolvedSlotIndex, resolvedPriority, resourceId, scaleValue, 0, 0, 0, 0);
}

/* Request a playback restart on the HUD graphic slot behind the caller's volatile
 * handle: ignore an empty handle, then re-read it and set its restart-pending flag
 * (consumed and cleared by the per-frame slot update pass).
 * NOTE (same execution): no byte-identical twin. hud_graphic_fade_out_slot sets a
 * different flag (ENV_STOP) on a slot passed directly instead of through a handle. */
void hud_graphic_request_restart(void *volatile *slotHandle) {
    void *slot;
    slot = *slotHandle;
    if (slot == 0)
        return;
    slot = *slotHandle;
    M2C_FIELD(slot, s32 *, HUD_GRAPHIC_FLAGS) |= HUD_GRAPHIC_FLAG_RESTART;
}

void hud_graphic_fade_out_slot(void *, s32);
/* Fade out the HUD graphic behind the caller's volatile slot handle, if it is set.
 * NOTE (same execution): no byte-identical twin; hud_graphic_request_restart
 * checks the same kind of handle and ignores an empty one, but sets a restart
 * flag instead of fading out. */
void hud_graphic_fade_out_slot_checked(void **slotHandle, s32 fadeSteps) {
    if (*slotHandle != 0) {
        hud_graphic_fade_out_slot(*(void *volatile *)slotHandle, fadeSteps);
    }
}

/* Set the HUD graphic slot's secondary volume-table index (+344) from volumeIndex when
 * the caller's volatile slot handle is live; a null handle is ignored. The per-frame slot
 * update sums this index and HUD_GRAPHIC_VOL_IDX_A through g_sound_volume_table.
 * NOTE (same execution): hud_sound_voice_set_volume_idx_b applies the same null-handle
 * guard and sets a volume-index-B field, but on a sound voice (an s8 at +64). */
/* Set a HUD graphic slot's secondary volume-table index (HUD_GRAPHIC_VOL_IDX_B, +344)
 * from the supplied value, ignoring an empty slot handle.
 * NOTE (same execution): hud_sound_voice_set_volume_idx_b keeps the same null-handle
 * guard and double-load shape, but writes a byte at +64 of a HUD sound voice. */
void hud_graphic_set_vol_idx_b(void *volatile *slotHandle, s32 volumeIndex) {
    if (*slotHandle != NULL) {
        M2C_FIELD(*slotHandle, s32 *, HUD_GRAPHIC_VOL_IDX_B) = volumeIndex;
    }
}

/* Clear a HUD graphic-slot handle by zeroing the single handle word, so the icon no
 * longer references its graphic slot (done for each handle in g_hud_graphic_slot_pair
 * when an icon load session begins). NOTE (same execution): func_02105764 zeroes a
 * HUD icon sound-voice handle with the same 3-instruction store; the two differ only
 * in which handle record their callers pass. */
void hud_graphic_slot_handle_reset(s32 *slotHandle) {
    *slotHandle = 0;
}

/* Clear a HUD graphic slot handle: an empty handle is left alone; otherwise the
 * slot's back-pointer to the handle (HUD_GRAPHIC_OWNER) and the handle slot
 * itself are both zeroed, breaking the link from either side.
 * NOTE (same execution): hud_sound_voice_handle_clear does the same
 * null-check-then-clear-handle-link for HUD sound voices. */
void hud_graphic_slot_handle_clear(void **slotHandle) {
    void *slot;

    slot = *slotHandle;
    if (slot != NULL) {
        M2C_FIELD(slot, s32 *, HUD_GRAPHIC_OWNER) = 0;
        *slotHandle = NULL;
    }
}

/* Returns a HUD graphic slot's elapsed playback time in milliseconds: the
 * slot's elapsed tick count times 1000, divided by its rate divisor, or 0 if
 * the caller's slot handle is empty.
 * NOTE (same execution): hud_graphic_duration_ms shares this multiply/divide
 * skeleton and rate divisor, reading the duration field instead of elapsed;
 * msl_ll_div is the MSL 64-bit-divide runtime helper. */
s32 hud_graphic_current_ms(void **slotHandle) {
    s32 msl_ll_div(u64, u16);
    volatile void *slot;
    u64 prod;

    if (*(s32 *)slotHandle == 0) {
        return 0;
    }
    slot = *slotHandle;
    prod = (u64)M2C_FIELD((void *)slot, u32 *, HUD_GRAPHIC_ELAPSED) * (u64)1000;
    return msl_ll_div(prod, M2C_FIELD((void *)slot, u16 *, HUD_GRAPHIC_MS_RATE));
}

/* Returns the total playback duration of a HUD graphic slot in milliseconds, or
 * 0 for an empty slot handle. Same execution as hud_graphic_current_ms: both
 * multiply a slot field by 1000 and divide by the slot's rate with the shared
 * 64-bit divide runtime; this one reads the total-length field (+204) instead
 * of the scaled playback value (+352). */
s32 hud_graphic_duration_ms(void **slotHandle) {
    s32 msl_ll_div(u64, u16);
    void *gfx;

    if (*(s32 *)slotHandle == 0) {
        return 0;
    }
    gfx = *slotHandle;
    return msl_ll_div((u64)M2C_FIELD(gfx, u32 *, HUD_GRAPHIC_DURATION_TICKS) * 1000, M2C_FIELD(gfx, u16 *, HUD_GRAPHIC_RATE));
}

void hud_graphic_slots_update(void) {
    extern M2C_UNK g_hud_graphic_slots;
    void hud_graphic_slot_teardown(void *);
    void hud_graphic_playback_restart(void *);
    void hud_graphic_apply_volume(void *, s32);
    void sound_env_advance(void *);
    s32 sound_env_interpolate(void *);
    s32 sound_env_finished(void *);
    s16 *volume_table;
    s32 slot_index;
    s32 volume;
    u8 *slot;
    /* Per-frame pass over the four HUD graphic slots: drop an inactive slot,
     * apply a pending playback restart, advance the envelope and sum the three
     * volume-table entries into each part, then stop a finished slot.  Bits
     * 0/2/1/3 of the +272 flags gate active/restart/volume/envelope-stop.
     * No byte-for-byte twin of this pass exists; sound_env_finished is the same
     * execution as fx_greater_equal and sound_env_advance is the shared envelope
     * step counter (see common.h). */
    slot = (u8 *)&g_hud_graphic_slots;
    volume_table = g_sound_volume_table;
    slot_index = 0;
    do {
        if (((s32)(M2C_FIELD(slot, s32 *, HUD_GRAPHIC_FLAGS) << 31) >> 31) != 0) {
            if (M2C_FIELD(slot, s32 *, HUD_GRAPHIC_UPDATE_MODE) == 0)
                hud_graphic_slot_teardown(slot);
            else {
                if (((s32)(M2C_FIELD(slot, s32 *, HUD_GRAPHIC_FLAGS) << 29) >> 31) != 0 && M2C_FIELD(slot, s32 *, HUD_GRAPHIC_RESTART_ARG) != 0) {
                    hud_graphic_playback_restart(slot);
                    M2C_FIELD(slot, s32 *, HUD_GRAPHIC_FLAGS) = (M2C_FIELD(slot, s32 *, HUD_GRAPHIC_FLAGS) | 2) & ~4;
                }
                if (((s32)(M2C_FIELD(slot, s32 *, HUD_GRAPHIC_FLAGS) << 30) >> 31) != 0) {
                    sound_env_advance(slot + HUD_GRAPHIC_ENVELOPE);
                    volume = volume_table[M2C_FIELD(slot, s32 *, HUD_GRAPHIC_VOL_IDX_A)];
                    volume = volume_table[M2C_FIELD(slot, s32 *, HUD_GRAPHIC_VOL_IDX_B)] + (volume_table[sound_env_interpolate(slot + HUD_GRAPHIC_ENVELOPE) >> 8] - (-volume));
                    if (volume != M2C_FIELD(slot, s32 *, HUD_GRAPHIC_VOL_CACHED)) {
                        hud_graphic_apply_volume(slot, volume);
                        M2C_FIELD(slot, s32 *, HUD_GRAPHIC_VOL_CACHED) = volume;
                    }
                    if (((s32)(M2C_FIELD(slot, s32 *, HUD_GRAPHIC_FLAGS) << 28) >> 31) != 0 && sound_env_finished(slot + HUD_GRAPHIC_ENVELOPE) != 0)
                        hud_graphic_slot_teardown(slot);
                }
            }
        }
        slot_index++;
        slot += HUD_GRAPHIC_SLOT_STRIDE;
    } while (slot_index < HUD_GRAPHIC_SLOT_COUNT);
}

extern M2C_UNK g_hud_graphic_slots;
void hud_graphic_slot_handle_clear(void **);
void hud_graphic_slot_teardown(void *);
/* Acquire a HUD graphic slot: detach any slot already on the handle, then bind
 * it to slotIndex. Refuse a slot with no loaded object, or a live slot whose
 * priority beats the request; otherwise tear it down, store the new priority,
 * mark it active and save the handle back-pointer. Same execution as
 * hud_sound_voice_alloc for the sound slots. */
void *acquire_hud_graphic_slot(void **slotHandle, s32 slotIndex, s32 priority) {
    void *slot;
    s32 flags;

    if (*slotHandle != NULL) {
        hud_graphic_slot_handle_clear(slotHandle);
    }
    slot = (void *)((u8 *)&g_hud_graphic_slots + slotIndex * HUD_GRAPHIC_SLOT_STRIDE);
    if (M2C_FIELD(slot, s32 *, HUD_GRAPHIC_OBJECT) == 0) {
        return NULL;
    }
    if (((s32)(M2C_FIELD(slot, s32 *, HUD_GRAPHIC_FLAGS) << 31) >> 31) != 0) {
        if (priority < M2C_FIELD(slot, s32 *, HUD_GRAPHIC_PRIORITY)) {
            return NULL;
        }
        hud_graphic_slot_teardown(slot);
    }
    M2C_FIELD(slot, s32 *, HUD_GRAPHIC_PRIORITY) = priority;
    flags = *(volatile s32 *)((u8 *)slot + HUD_GRAPHIC_FLAGS);
    M2C_FIELD(slot, s32 *, HUD_GRAPHIC_FLAGS) = (flags & ~1) | 1;
    M2C_FIELD(slot, void **, HUD_GRAPHIC_OWNER) = slotHandle;
    *slotHandle = slot;
    return slot;
}

#pragma optimization_level 2
/* Release a HUD graphic slot: disconnect the slot's owner back-pointer from the
 * caller's handle, then clear the active, restart and running state bits while
 * leaving the other flags intact.  The owner/handle disconnect is the same
 * execution as hud_graphic_slot_handle_clear (and its generic twin
 * hud_sound_voice_handle_clear), performed from the slot side instead of the
 * handle side; only this entry also clears the state bits. */
void release_hud_graphic_slot(void *slot) {
    struct HudGraphicSlotView {
        u8 pad[HUD_GRAPHIC_FLAGS];
        u32 active : 1;
        u32 running : 1;
        u32 restart : 1;
        u32 rest : 29;
        u8 pad2[HUD_GRAPHIC_OWNER - 276];
        struct HudGraphicSlotView **owner;
    };
    struct HudGraphicSlotView *gfx = (struct HudGraphicSlotView *)slot;
    struct HudGraphicSlotView **owner = gfx->owner;
    if (owner != NULL) {
        *owner = NULL;
        gfx->owner = NULL;
    }
    gfx->active = 0;
    gfx->restart = 0;
    gfx->running = 0;
}
/*
 * Acquire one of the four reusable HUD graphics slots, install the resource's
 * load/draw callbacks, compute its scaled value, set render flags and parameters,
 * then build and register the geometry. Returns 1 on success, or 0 after releasing
 * the slot on any failure. Reached only from the HUD refresh path; no other
 * function with this exact execution was found.
 */
s32 hud_graphic_setup(s32 slotHandle, void *resource, s32 slotIndex, s32 priority, s32 resourceId, s32 scaleValue, s32 param0, s32 param1, s32 param2, s32 param3) {
    void *acquire_hud_graphic_slot(void **, s32, s32);
    void set_hud_graphic_callbacks(void *, u32);
    void release_hud_graphic_slot(void *);
    s32 msl_ll_div(u64, u16);
    void sound_env_zero(void *);
    void sound_env_reset(void *, s32);
    s32 hud_graphic_retain(void *, s32, void *);
    u32 u32_divmod(s32, u8);
    s32 hud_graphic_start_playback(void *, s32, s32, u32, u32, s32, void *, void *);
    void hud_graphic_release(void *);
    s32 hud_graphic_set_part_level(void *, s32, s32);
    void func_021084c4(void);
    void *gfx;
    void *(*loadCb)(void *, u32);
    u8 kind;
    s32 mode;
    s32 maxParts;
    u32 scaled;

    gfx = acquire_hud_graphic_slot((void **)slotHandle, slotIndex, priority);
    if (!gfx)
        return 0;
    set_hud_graphic_callbacks(gfx, *(u32 *)resource);
    loadCb = *(void *(**)(void *, u32))((u8 *)gfx + 356);
    if (loadCb(gfx, *(u32 *)resource) == 0) {
        release_hud_graphic_slot(gfx);
        return 0;
    }
    scaled = ((s32 (*)(u64, u32, u32))msl_ll_div)((u64) * (u16 *)((u8 *)gfx + 196) * (u32)scaleValue, 1000, 0);
    *(u32 *)((u8 *)gfx + 352) = scaled;
    if (scaled != 0 && *(u8 *)((u8 *)gfx + 192) == 2)
        *(u32 *)((u8 *)gfx + 272) |= 16;
    else
        *(u32 *)((u8 *)gfx + 272) &= ~16;
    *(u32 *)((u8 *)gfx + 276) = 4;
    *(u32 *)((u8 *)gfx + 272) &= ~32;
    *(u32 *)((u8 *)gfx + 272) &= ~2;
    *(u32 *)((u8 *)gfx + 280) = 0;
    *(u32 *)((u8 *)gfx + 272) &= ~4;
    *(u32 *)((u8 *)gfx + 272) &= ~8;
    *(u32 *)((u8 *)gfx + 284) = 0;
    *(u32 *)((u8 *)gfx + 308) = param0;
    *(u32 *)((u8 *)gfx + 312) = param1;
    *(u32 *)((u8 *)gfx + 316) = param2;
    *(u32 *)((u8 *)gfx + 320) = param3;
    *(u32 *)((u8 *)gfx + 324) = resourceId;
    *(u32 *)((u8 *)gfx + 348) = 0;
    *(u32 *)((u8 *)gfx + 340) = *((u8 *)resource + 4);
    *(u32 *)((u8 *)gfx + 344) = 127;
    sound_env_zero((u8 *)gfx + 232);
    ((void (*)(void *, s32, s32))sound_env_reset)((u8 *)gfx + 232, 32512, 1);
    kind = *(u8 *)((u8 *)gfx + 192);
    switch (kind) {
    case 0:
        mode = 0;
        break;
    case 1:
    case 2:
        mode = 1;
        break;
    }
    maxParts = *(u8 *)((u8 *)gfx + 194);
    if ((*((u8 *)resource + 7) & 1) != 0)
        maxParts = 2;
    if (maxParts > *(u8 *)((u8 *)gfx + 292))
        maxParts = *(u8 *)((u8 *)gfx + 292);
    *(u32 *)((u8 *)gfx + 272) = (*(u32 *)((u8 *)gfx + 272) & ~64) | ((((u32)(maxParts == 1)) << 31) >> 25);
    if (hud_graphic_retain(gfx, maxParts, (u8 *)gfx + 294) == 0) {
        ((void (*)(void *)) * (void **)((u8 *)gfx + 360))(gfx);
        release_hud_graphic_slot(gfx);
        return 0;
    }
    scaled = u32_divmod(*(u32 *)((u8 *)gfx + 304) * maxParts, *(u8 *)((u8 *)gfx + 292));
    if (hud_graphic_start_playback(gfx, mode, *(s32 *)((u8 *)gfx + 300), scaled, *(u16 *)((u8 *)gfx + 198), 4, func_021084c4, gfx) == 0) {
        hud_graphic_release(gfx);
        ((void (*)(void *)) * (void **)((u8 *)gfx + 360))(gfx);
        release_hud_graphic_slot(gfx);
        return 0;
    }
    if (maxParts == 2) {
        hud_graphic_set_part_level(gfx, 0, 0);
        hud_graphic_set_part_level(gfx, 1, 127);
    }
    return 1;
}

void sound_env_reset(void *, s32);
#pragma optimization_level 4

#pragma peephole off
