/* 32 functions from 0x021071E8 to 0x021081DC (main), found by ds-decomp. */
#include "common.h"
extern M2C_UNK g_hud_graphic_system, g_hud_sound_list, g_hud_sound_entries, g_hud_graphic_mix_state, g_hud_graphic_data_table, g_hud_graphic_slots, g_hud_item_sublist;
extern s16 g_sound_volume_table[];

#pragma pool_constants on
#pragma pool_data on

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

void hud_graphic_fade_out_slot(void *, s32);

extern M2C_UNK g_hud_graphic_slots;
void hud_graphic_slot_handle_clear(void **);
void hud_graphic_slot_teardown(void *);

#pragma optimization_level 2

void sound_env_reset(void *, s32);
#pragma optimization_level 4

#pragma peephole off

#pragma peephole off
/* Releases a HUD graphic slot for a new request. An idle slot, or a request with
 * no fade length, is torn down immediately; otherwise the envelope is restarted
 * from its current interpolated value down to silence over fadeSteps steps and
 * the slot is marked to tear down when that fade finishes (and its priority is
 * cleared so the incoming graphic can claim it).
 * NOTE (same execution): no byte-identical twin of this whole function exists;
 * the teardown it calls is shared with hud_graphic_slot_object_release. */
void hud_graphic_fade_out_slot(void *slot, s32 fadeSteps) {
    extern void hud_graphic_slot_teardown();
    extern void sound_env_reset(void *, s32);
    s32 running = (M2C_FIELD(slot, s32 *, HUD_GRAPHIC_FLAGS) << 30) >> 31;
    if (running == 0) { hud_graphic_slot_teardown(slot, running, fadeSteps); return; }
    if (fadeSteps == 0) { hud_graphic_slot_teardown(slot, running, fadeSteps); return; }
    sound_env_reset((u8 *)slot + HUD_GRAPHIC_ENVELOPE, 0);
    M2C_FIELD(slot, s32 *, HUD_GRAPHIC_FLAGS) |= HUD_GRAPHIC_FLAG_ENV_STOP;
    M2C_FIELD(slot, s32 *, HUD_GRAPHIC_PRIORITY) = 0;
}
#pragma peephole reset
/* Tears a HUD graphic slot down: take the slot mutex (and the item sublist's
 * mutex when a subsystem context exists), stop a still-running playback, call
 * the slot's teardown callback, release its sound streams, then unlock in the
 * reverse order.
 * NOTE (same execution): the two-mutex guard is shared with
 * hud_graphic_slot_object_release; no byte-identical whole-function twin. */
void hud_graphic_slot_teardown(void *slot) {
    int hud_graphic_stop_playback_if_active(void *);
    int hud_graphic_slot_release_streams(void *);
    int mutex_lock(int *);
    int mutex_unlock(int *);
    extern int g_hud_graphic_system;
    extern int g_hud_graphic_slot_mutex;

    mutex_lock(&g_hud_graphic_slot_mutex);
    if (M2C_FIELD(&g_hud_graphic_system, s32 *, HUD_SYS_CONTEXT) != 0) {
        mutex_lock((int *)((s8 *)M2C_FIELD(&g_hud_graphic_system, s32 *, HUD_SYS_CONTEXT) + ITEM_SUBLIST_MUTEX));
    }
    if (((int)(M2C_FIELD(slot, s32 *, HUD_GRAPHIC_FLAGS) << 30) >> 31) != 0) {
        hud_graphic_stop_playback_if_active(slot);
    }
    if (((int)(M2C_FIELD(slot, s32 *, HUD_GRAPHIC_FLAGS) << 31) >> 31) != 0) {
        (*(int (**)(void *))((s8 *)slot + HUD_GRAPHIC_TEARDOWN_CALLBACK))(slot);
    }
    hud_graphic_slot_release_streams(slot);
    mutex_unlock(&g_hud_graphic_slot_mutex);
    if (M2C_FIELD(&g_hud_graphic_system, s32 *, HUD_SYS_CONTEXT) == 0) {
        return;
    }
    mutex_unlock((int *)((s8 *)M2C_FIELD(&g_hud_graphic_system, s32 *, HUD_SYS_CONTEXT) + ITEM_SUBLIST_MUTEX));
}
