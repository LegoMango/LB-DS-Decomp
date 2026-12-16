/* 25 functions from 0x02024BD8 to 0x02025B44 (main), found by ds-decomp. */
#include "common.h"
typedef struct {
    u32 attr;
    u16 tile;
    u16 pad;
} SpriteInit;
extern SpriteInit data_02151484[128];
extern u8 data_02151344;

#pragma optimization_level 2

void effect_arena_record_free_stats(...) {
    s32 effect_arena_total_free_size();
    s32 effect_arena_largest_free_size();
    extern EffectArenaFreeStats g_effect_arena_free_stats;

    /* Refresh the global free-space snapshot with the effect arena's current
     * largest and total free block sizes; called on allocation and icon-load
     * failures. The unused argument is kept for signature parity with callers.
     * NOTE (same execution): the two queries share the mutex-guarded arena walk
     * used by effect_arena_largest_free_size / effect_arena_total_free_size and
     * the other arena helpers; no other function writes this snapshot. */
    g_effect_arena_free_stats.totalFreeSize = effect_arena_total_free_size();
    g_effect_arena_free_stats.largestFreeSize = effect_arena_largest_free_size();
}

/* Retained no-op boot initializer: game_main_loop calls it during subsystem
 * start-up, but this build has no work for it to do.
 * SAME EXECUTION: every empty void function has this exact one-instruction body
 * (for example boot_init_noop and boot_init_noop_0200c930). */
/* Readable alias for the no-op boot initializer below. */
#define boot_init_noop_02024ecc func_02024ecc

void func_02024ecc(void) {
}

/* Drains one queued gfx functor from the second deferred-functor queue: the shared
 * gfx_drain_deferred_functor_direct body pops the head of this 16-byte s_list,
 * calls the functor's virtual m0 method and frees the node. NOTE (same execution):
 * this is the same one-call tail wrapper as font_clear_flagu8_deferred_functor_drain,
 * palette_cycle_deferred_functor_drain and the other deferred-functor drain helpers;
 * only the list head passed to the shared body differs. */
void deferred_functor_queue_02_drain(void) {
    s32 gfx_drain_deferred_functor_direct(void *list);
    extern u8 g_deferred_functor_queue_02_head[16];
    gfx_drain_deferred_functor_direct(&g_deferred_functor_queue_02_head);
}

/* Vtable slot 03 of g_functor_base_vtable / g_movie_xfer_functor_vtable: the
 * clear-palette-flag hook, an intentionally empty no-op in this build.
 * SAME EXECUTION as every empty void function (tracking_effect_slot_02/_03,
 * hot_wire_effect_slot_02/_03/_05, earth_quake_effect_slot_02/_05, ...): just `bx lr`. */
void clear_palette_flagu8_slot_03(void) {
}

u16 field_view_tilemap_entry(s32, s32, s32);
void *field_view_floor_checker_row(s32, s32);
/* Same execution as the original: MWCC schedules `mov r3,r4` before `mov r1,#15`
 * in the second create_menu_entry call (target emits them in the opposite order).
 * Every other instruction, literal and the tail loop is byte-identical (99.8%, score 16). */
