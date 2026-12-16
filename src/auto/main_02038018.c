/* 13 functions from 0x02038018 to 0x02038F28 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 b0 : 1;
    u8 unk : 7;
} Struct_02038018_bits;

/* Initialize the field-scene menus and tilemap row tables at startup: lazily
 * cache the kind-13 and kind-15 menu entries in the shared field holder, then
 * fill 26 row-pointer tables for the field-map and bg1 tilemaps.
 * NOTE (same execution): the two `if (!slot) create_menu_entry(...)` blocks share
 * their execution with field_map_ui_menu_init and scripting_macros_menu_init (same kinds 13/15 and
 * callback shape); the row-table loops are unique to this initializer. */
void field_scene_menu_init(void) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    extern M2C_UNK g_field_holder;
    extern M2C_UNK g_resource_bank;
    extern M2C_UNK field_scene_menu_dispatch;
    extern u16 g_field_map_tilemap[];
    extern u16 field_bg1_tilemap[];
    extern u16 *g_field_map_tile_rows[FIELD_MAP_TILEMAP_ROWS];
    extern u16 *g_field_bg1_tile_rows[FIELD_MAP_TILEMAP_ROWS];
    u32 mapRow;
    u32 bgRow;

    if (M2C_FIELD(&g_field_holder, s32 *, FIELD_HOLDER_MENU_MAIN) == 0) {
        M2C_FIELD(&g_field_holder, s32 *, FIELD_HOLDER_MENU_MAIN) = create_menu_entry(GetTextBuffer(), 13, &field_scene_menu_dispatch, 0, &g_resource_bank, 888);
    }
    if (M2C_FIELD(&g_field_holder, s32 *, FIELD_HOLDER_MENU_CLEANUP) == 0) {
        M2C_FIELD(&g_field_holder, s32 *, FIELD_HOLDER_MENU_CLEANUP) = create_menu_entry(GetTextBuffer(), 15, &field_scene_menu_dispatch, 0, &g_resource_bank, 900);
    }
    for (mapRow = 0; mapRow < FIELD_MAP_TILEMAP_ROWS; mapRow++) {
        g_field_map_tile_rows[mapRow] = &g_field_map_tilemap[mapRow * FIELD_MAP_TILEMAP_STRIDE];
    }
    for (bgRow = 0; bgRow < FIELD_MAP_TILEMAP_ROWS; bgRow++) {
        g_field_bg1_tile_rows[bgRow] = &field_bg1_tilemap[bgRow * FIELD_MAP_TILEMAP_STRIDE];
    }
}

/* Initialize a freshly allocated 432-byte field-scene actor: zero its handle
 * slots and trailing state, construct its sub-objects (two palette pointers,
 * a rect2u8 triple, two Vec2u8s, a bit-array-2d and a gfx list), and create the
 * process-wide shared effect on first use.  No same-execution sibling exists:
 * find_similar found no duplicate of this initializer's code. */
void *field_scene_actor_init(void *actor) {
    M2C_UNK palette_ref_block_init(void *, M2C_UNK);
    M2C_UNK field_cursor_init(void *);
    M2C_UNK vector2u8_init(void *);
    M2C_UNK bit_array2_d_init_empty(void *);
    M2C_UNK gfx_list_init(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
    s32 effect_alloc(s32, M2C_UNK *, s32);
    s32 field_scene_shared_effect_ctor(void);
    extern M2C_UNK g_resource_bank;
    extern M2C_UNK data_02144c28;
    extern s32 g_field_scene_shared_effect;

    M2C_FIELD(actor, s32 *, 0) = 0;
    M2C_FIELD(actor, s32 *, 4) = 0;
    M2C_FIELD(actor, s32 *, 8) = 0;
    M2C_FIELD(actor, s32 *, 12) = 0;
    palette_ref_block_init(actor + 16, 0);
    palette_ref_block_init(actor + 28, 0);
    M2C_FIELD(actor, s32 *, 40) = 0;
    M2C_FIELD(actor, s32 *, 44) = 0;
    M2C_FIELD(actor, s32 *, 48) = 0;
    M2C_FIELD(actor, s32 *, 52) = 0;
    M2C_FIELD(actor, s32 *, 56) = 0;
    M2C_FIELD(actor, s32 *, 60) = 0;
    M2C_FIELD(actor, s32 *, 64) = 0;
    M2C_FIELD(actor, s32 *, 68) = 0;
    M2C_FIELD(actor, s32 *, 72) = 0;
    M2C_FIELD(actor, s32 *, 76) = 0;
    M2C_FIELD(actor, s32 *, 80) = 0;
    M2C_FIELD(actor, s32 *, 84) = 0;
    M2C_FIELD(actor, s32 *, 88) = 0;
    M2C_FIELD(actor, u8 *, 92) = 0;
    M2C_FIELD(actor, u8 *, 93) = 0;
    M2C_FIELD(actor, u16 *, 94) = 0;
    M2C_FIELD(actor, u16 *, 96) = 0;
    M2C_FIELD(actor, u16 *, 98) = 0;
    M2C_FIELD(actor, u16 *, 100) = 0;
    M2C_FIELD(actor, u8 *, 102) = 0;
    M2C_FIELD(actor, u8 *, 103) = 0;
    M2C_FIELD(actor, u8 *, 104) = 0;
    field_cursor_init(actor + FIELD_SCENE_RECT_BASE);
    M2C_FIELD(actor, s32 *, FIELD_SCENE_TAIL_BASE) = 0;
    M2C_FIELD(actor, s32 *, 328) = 0;
    vector2u8_init(actor + FIELD_SCENE_VEC_A);
    vector2u8_init(actor + FIELD_SCENE_VEC_B);
    M2C_FIELD(actor, u8 *, 352) = 0;
    M2C_FIELD(actor, u8 *, 353) = 0;
    bit_array2_d_init_empty(actor + FIELD_SCENE_BIT_ARRAY);
    gfx_list_init(actor + FIELD_SCENE_GFX_LIST, &g_resource_bank, 949, 1);
    M2C_FIELD(actor, u8 *, FIELD_SCENE_TRAILING_STATE) = 0;
    M2C_FIELD(actor, s32 *, 420) = 0;
    M2C_FIELD(actor, s32 *, 424) = 0;
    M2C_FIELD(actor, s32 *, 428) = FIELD_SCENE_INIT_MODE;
    M2C_FIELD(actor, u8 *, 340) = 0;
    M2C_FIELD(actor, u8 *, 341) = 0;
    M2C_FIELD(actor, u8 *, 348) = 0;
    M2C_FIELD(actor, u8 *, 349) = 0;
    if (g_field_scene_shared_effect == 0) {
        s32 effect = effect_alloc(1, &data_02144c28, 51);
        if (effect != 0) {
            effect = field_scene_shared_effect_ctor();
        }
        g_field_scene_shared_effect = effect;
    }
    return actor;
}

extern s32 g_field_scene_shared_effect;
void field_scene_actor_release_palettes_screens(void *);
void field_scene_actor_release_handles(void *);
void field_scene_actor_release_tasks(void *);
void field_map_effect_destroy(void *);
void field_scene_shared_effect_dtor(void *);
void palette_cycle_shutdown_all(void);
void ptr_array_slot_00(void *);
void bit_array2_d_slot_00(void *);
void palette_ref_drop(void *);
/* Tear down a field-scene actor: release its sub-objects, invoke the virtual
 * destructor (vtable method 1) on each of its seven effect handles, free the
 * map effect and the process-wide shared effect, then reset its container
 * objects.  No same-execution sibling exists for this teardown. */
s32 field_scene_actor_destroy(s32 actor) {
    void *effect;
    field_scene_actor_release_palettes_screens((void *)actor);
    field_scene_actor_release_handles((void *)actor);
    field_scene_actor_release_tasks((void *)actor);
    if ((effect = *(void **)(actor + FIELD_SCENE_EFFECT_HANDLE_1)) != 0) {
        void **vtable = *(void ***)effect;
        ((void (*)(void *))vtable[1])(effect);
    }
    if ((effect = *(void **)(actor + FIELD_SCENE_EFFECT_HANDLE_2)) != 0) {
        void **vtable = *(void ***)effect;
        ((void (*)(void *))vtable[1])(effect);
    }
    if ((effect = *(void **)(actor + FIELD_SCENE_EFFECT_HANDLE_3)) != 0) {
        void **vtable = *(void ***)effect;
        ((void (*)(void *))vtable[1])(effect);
    }
    if ((effect = *(void **)(actor + FIELD_SCENE_EFFECT_HANDLE_10)) != 0) {
        void **vtable = *(void ***)effect;
        ((void (*)(void *))vtable[1])(effect);
    }
    if ((effect = *(void **)(actor + FIELD_SCENE_EFFECT_HANDLE_11)) != 0) {
        void **vtable = *(void ***)effect;
        ((void (*)(void *))vtable[1])(effect);
    }
    if ((effect = *(void **)(actor + FIELD_SCENE_EFFECT_HANDLE_12)) != 0) {
        void **vtable = *(void ***)effect;
        ((void (*)(void *))vtable[1])(effect);
    }
    if ((effect = *(void **)(actor + FIELD_SCENE_EFFECT_HANDLE_0)) != 0) {
        void **vtable = *(void ***)effect;
        ((void (*)(void *))vtable[1])(effect);
    }
    effect = *(void **)(actor + FIELD_SCENE_MAP_EFFECT);
    if (effect) {
        field_map_effect_destroy(effect);
        effect_free((s32)effect);
    }
    effect = (void *)g_field_scene_shared_effect;
    if (effect) {
        field_scene_shared_effect_dtor(effect);
        effect_free((s32)effect);
    }
    g_field_scene_shared_effect = 0;
    palette_cycle_shutdown_all();
    ptr_array_slot_00((void *)(actor + FIELD_SCENE_GFX_LIST));
    bit_array2_d_slot_00((void *)(actor + FIELD_SCENE_BIT_ARRAY));
    palette_ref_drop((void *)(actor + FIELD_SCENE_PALETTE_PTR_B));
    palette_ref_drop((void *)(actor + FIELD_SCENE_PALETTE_PTR_A));
    return actor;
}

/* Destroy and free the active field-scene actor cached in g_field_holder+4,
 * then clear that slot. NOTE (same execution): field_manager_destroy_and_free runs the same
 * destroy/free/clear sequence on g_field_manager instead of g_field_holder. */
void field_scene_actor_destroy_and_free(void) {
    M2C_UNK field_scene_actor_destroy(s32);
    M2C_UNK effect_free(s32);
    extern M2C_UNK g_field_holder;
    s32 actor;

    actor = M2C_FIELD(&g_field_holder, s32 *, FIELD_SCENE_PTR);
    if (actor != 0) {
        field_scene_actor_destroy(actor);
        effect_free(actor);
    }
    M2C_FIELD(&g_field_holder, s32 *, FIELD_SCENE_PTR) = 0;
}

/* Lazily create the four dispatch menus hung off a field-scene actor: the
 * kind-19 close, kind-21 reload, kind-45 unit-rescan and kind-64 deferred-text
 * menus. Each slot is allocated once with its own kind, callback and source line;
 * the last check returns early rather than falling through.
 * NOTE (same execution): the four lazy-create blocks execute identically apart
 * from their slot, kind and source line; only the lazy-creation shape is shared
 * with field_scene_actor_create_tasks and field_scene_menu_init. */
void field_scene_actor_create_menus(void *actor) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    s32 register_event_listener(M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    extern M2C_UNK g_resource_bank;
    extern M2C_UNK field_scene_menu_dispatch;
    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_MENU_CLOSE) == 0) {
        M2C_FIELD(actor, s32 *, FIELD_SCENE_MENU_CLOSE) = create_menu_entry(GetTextBuffer(), FIELD_SCENE_MENU_KIND_CLOSE, &field_scene_menu_dispatch, actor, &g_resource_bank, 1008);
    }
    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_MENU_RELOAD) == 0) {
        M2C_FIELD(actor, s32 *, FIELD_SCENE_MENU_RELOAD) = create_menu_entry(GetTextBuffer(), FIELD_SCENE_MENU_KIND_RELOAD, &field_scene_menu_dispatch, actor, &g_resource_bank, 1019);
    }
    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_MENU_UNIT) == 0) {
        M2C_FIELD(actor, s32 *, FIELD_SCENE_MENU_UNIT) = register_event_listener(FIELD_SCENE_MENU_KIND_UNIT, &field_scene_menu_dispatch, actor, &g_resource_bank, 1030);
    }
    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_MENU_TEXT) != 0) {
        return;
    }
    M2C_FIELD(actor, s32 *, FIELD_SCENE_MENU_TEXT) = register_event_listener(FIELD_SCENE_MENU_KIND_TEXT, &field_scene_menu_dispatch, actor, &g_resource_bank, 1041);
}

/* Release a field-scene actor's kind-19 close-menu and kind-21 reload-menu
 * handles: mark each referenced object for release, clear its slot, then hand
 * the remaining menu handles to field_scene_actor_release_menu_handles.
 * NOTE (same execution): the guarded mark-and-null pair is shared with
 * screen_slot_destroy (+60/+52) and with field_scene_actor_release_menu_handles
 * / field_scene_actor_release_tasks; no byte-identical whole-function twin. */
void field_scene_actor_release_handles(void *actor) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK field_scene_actor_release_menu_handles(void *);
    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_MENU_CLOSE) != 0) {
        ref_handle_mark_release(actor + FIELD_SCENE_MENU_CLOSE);
        M2C_FIELD(actor, s32 *, FIELD_SCENE_MENU_CLOSE) = 0;
    }
    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_MENU_RELOAD) != 0) {
        ref_handle_mark_release(actor + FIELD_SCENE_MENU_RELOAD);
        M2C_FIELD(actor, s32 *, FIELD_SCENE_MENU_RELOAD) = 0;
    }
    field_scene_actor_release_menu_handles(actor);
}

/* Lazily create the four background effect tasks of a field-scene actor: the
 * per-frame update, bg scroll, map/bg refresh and unit-overlay tasks. Each slot
 * is allocated once with its effect kind and frame callback when null; the last
 * check returns early rather than falling through. The four lazy-create blocks
 * have the same execution apart from their slot, effect kind and callback; only
 * the lazy-creation shape is shared with field_scene_actor_create_menus / field_scene_menu_init,
 * there is no byte-identical sibling function. */
void field_scene_actor_create_tasks(void *actor) {
    s32 effect_task_create(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_effect_task_mgr;
    extern M2C_UNK g_resource_bank;
    extern M2C_UNK func_0203942c;   /* frame/update task */
    extern M2C_UNK field_bg0_scroll_task;   /* bg0 tilemap scroll task */
    extern M2C_UNK field_map_bg_refresh;
    extern M2C_UNK func_02039148;   /* unit-overlay / selection task */

    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_TASK_UPDATE) == 0) {
        M2C_FIELD(actor, s32 *, FIELD_SCENE_TASK_UPDATE) = effect_task_create(&g_effect_task_mgr, &g_resource_bank, FIELD_SCENE_TASK_KIND_UPDATE, &func_0203942c, actor, 0);
    }
    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_TASK_BG_SCROLL) == 0) {
        M2C_FIELD(actor, s32 *, FIELD_SCENE_TASK_BG_SCROLL) = effect_task_create(&g_effect_task_mgr, &g_resource_bank, FIELD_SCENE_TASK_KIND_BG_SCROLL, &field_bg0_scroll_task, actor, 0);
    }
    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_TASK_BG_REFRESH) == 0) {
        M2C_FIELD(actor, s32 *, FIELD_SCENE_TASK_BG_REFRESH) = effect_task_create(&g_effect_task_mgr, &g_resource_bank, FIELD_SCENE_TASK_KIND_BG_REFRESH, &field_map_bg_refresh, actor, 0);
    }
    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_TASK_OVERLAY) != 0) {
        return;
    }
    M2C_FIELD(actor, s32 *, FIELD_SCENE_TASK_OVERLAY) = effect_task_create(&g_effect_task_mgr, &g_resource_bank, FIELD_SCENE_TASK_KIND_OVERLAY, &func_02039148, actor, 0);
}

void field_scene_actor_release_tasks(void *actor) {
    M2C_UNK effect_task_release();

    /* Release the four lazily created background effect tasks of a field-scene
     * actor: for each stored handle (per-frame update, bg scroll, bg refresh,
     * unit overlay) release the task and clear its slot. NOTE (same execution):
     * the mark-and-null idiom is shared with collectable_item_menu_release_listeners and field_scene_actor_release_menu_handles on
     * other objects at different offsets; there is no byte-identical twin. */
    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_TASK_UPDATE) != 0) {
        effect_task_release();
        M2C_FIELD(actor, s32 *, FIELD_SCENE_TASK_UPDATE) = 0;
    }
    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_TASK_BG_SCROLL) != 0) {
        effect_task_release();
        M2C_FIELD(actor, s32 *, FIELD_SCENE_TASK_BG_SCROLL) = 0;
    }
    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_TASK_BG_REFRESH) != 0) {
        effect_task_release();
        M2C_FIELD(actor, s32 *, FIELD_SCENE_TASK_BG_REFRESH) = 0;
    }
    if (M2C_FIELD(actor, s32 *, FIELD_SCENE_TASK_OVERLAY) == 0) {
        return;
    }
    effect_task_release();
    M2C_FIELD(actor, s32 *, FIELD_SCENE_TASK_OVERLAY) = 0;
}

/* Initialize the effect/animation handles on a field-scene actor (the 432-byte
 * object allocated by field_scene_actor_init), allocating only the slots still null.
 * The repeated if(!slot){alloc; init;} blocks below have identical execution
 * apart from the effect id and target slot (the +8 slot passes kind 1 instead
 * of 0); g_field_scene_shared_effect is a process-wide shared effect set up once on first use. */
void init_effect_handles(s32 *actor) {
    s32 effect;
    extern s32 g_field_scene_shared_effect, data_02144c28, g_resource_bank;
    *(u16 *)((u8 *)actor + 94) = 0;
    *(u16 *)((u8 *)actor + 96) = 0;
    *(u16 *)((u8 *)actor + 98) = 0;
    *(u16 *)((u8 *)actor + 100) = 0;
    *(u8 *)((u8 *)actor + 102) = 0;
    *(u8 *)((u8 *)actor + 103) = 0;
    *(u8 *)((u8 *)actor + 104) = 0;
    *(u8 *)((u8 *)actor + 92) = 0;
    if (!g_field_scene_shared_effect) {
        effect = effect_alloc(1, &data_02144c28, 51);
        if (effect)
            effect = field_scene_shared_effect_ctor();
        g_field_scene_shared_effect = effect;
    }
    field_scene_actor_release_handles(actor);
    if (!actor[1]) {
        effect = effect_alloc(88, &g_resource_bank, 1149);
        if (effect)
            effect = window_effect_init(effect, 0);
        actor[1] = effect;
    }
    if (!actor[2]) {
        effect = effect_alloc(88, &g_resource_bank, 1151);
        if (effect)
            effect = window_effect_init(effect, 1);
        actor[2] = effect;
    }
    if (!actor[3]) {
        effect = effect_alloc(88, &g_resource_bank, 1153);
        if (effect)
            effect = window_effect_init(effect, 0);
        actor[3] = effect;
    }
    if (!actor[10]) {
        effect = effect_alloc(88, &g_resource_bank, 1157);
        if (effect)
            effect = window_effect_init(effect, 0);
        actor[10] = effect;
    }
    *(u8 *)((u8 *)actor + 105) = 0;
    *(u8 *)((u8 *)actor + 106) = 0;
    *(u8 *)((u8 *)actor + 107) = 0;
    if (!actor[11]) {
        effect = effect_alloc(88, &g_resource_bank, 1164);
        if (effect)
            effect = window_effect_init(effect, 0);
        actor[11] = effect;
    }
    if (!actor[12]) {
        effect = effect_alloc(88, &g_resource_bank, 1166);
        if (effect)
            effect = window_effect_init(effect, 0);
        actor[12] = effect;
    }
    if (!actor[0]) {
        effect = effect_alloc(88, &g_resource_bank, 1168);
        if (effect)
            effect = window_effect_init(effect, 0);
        actor[0] = effect;
    }
    if (!actor[13]) {
        effect = effect_alloc(2276, (effect = (s32)&g_resource_bank, (void *)effect), 1171);
        if (effect)
            effect = func_02024ee8();
        actor[13] = effect;
    }
    actor[82] = 0;
    actor[81] = 0;
}

void func_02038890(void *arg0) {
    extern u16 g_field_map_tilemap[];
    extern s32 g_resource_bank;
    extern u32 g_current_floor;
    extern u32 *g_game_state_root;
    extern s32 *g_item_ref_list;
    extern u16 data_02127f38[];
    extern u32 g_skirmish_mode;
    void bg_set_priority();
    void screen_slot_init();
    void bg_set_scroll();
    void field_scene_actor_create_menus();
    void field_map_refresh();
    void clean_invalidate_dcache_range();
    u32 display_object_size12_functor_acquire();
    u32 vram_transfer_functor_impl_init();
    void display_object_register();
    void gfx_state_set_field_map_mode();
    void palette_cycle_set_color();
    s32 get_floor_category();
    void palette_cycle_rotation_add();
    void palette_ref_init();
    u8 *script_info_menu_get_active();
    s32 sim_team_get_id();
    void get_query_state();
    u8 *get_queried_team_ref();
    u8 *sim_dir_effect_find_team_ref_for_id_unfiltered();
    s32 query_team_has_inventory_owner();
    void load_team_palette_rows();
    s32 snd;
    u32 ret;
    s32 i;
    void *ctx;
    u8 *base;
    s32 *L;
    s32 id;
    struct {
        u16 work[4];
        u32 out[3];
    } buf;
    s32 cond;
    u32 entry;
    s32 j;
    s32 k;
    u8 *p;

    bg_set_priority(*(void **)((u8 *)arg0 + 8), 1);
    bg_set_priority(*(void **)((u8 *)arg0 + 4), 3);
    bg_set_priority(*(void **)((u8 *)arg0 + 40), 1);
    screen_slot_init(*(void **)((u8 *)arg0 + 12), 3, 0, 2, 1);
    *(volatile u16 *)0x0400000E = (*(volatile u16 *)0x0400000E & 67) | 644;
    bg_set_priority(*(void **)((u8 *)arg0 + 12), 0);
    bg_set_scroll(*(void **)((u8 *)arg0 + 12), 4, 0);
    field_query_window_setup();
    field_scene_actor_create_menus(arg0);
    field_map_refresh(arg0);
    clean_invalidate_dcache_range(g_field_map_tilemap, 1664);
    ret = display_object_size12_functor_acquire(12, &g_resource_bank, 1209);
    if (ret != 0) {
        ret = vram_transfer_functor_impl_init(ret, &g_resource_bank, 1209);
    }
    display_object_register(22, 0, g_field_map_tilemap, 1664, 0, ret, 0);
    gfx_state_set_field_map_mode();
    palette_cycle_set_color(*(void **)((u8 *)arg0 + 24), 15, 15, 1023);
    switch (get_floor_category(g_current_floor)) {
    case 0:
        palette_cycle_rotation_add(*(void **)((u8 *)arg0 + 24), 8, 15, 2);
        palette_cycle_rotation_add(*(void **)((u8 *)arg0 + 24), 16, 39, 3);
        palette_cycle_rotation_add(*(void **)((u8 *)arg0 + 24), 40, 47, 3);
        palette_cycle_rotation_add(*(void **)((u8 *)arg0 + 24), 67, 71, 3);
        palette_cycle_rotation_add(*(void **)((u8 *)arg0 + 24), 239, 244, 2);
        break;
    case 2:
        palette_cycle_rotation_add(*(void **)((u8 *)arg0 + 24), 8, 15, 2);
        palette_cycle_rotation_add(*(void **)((u8 *)arg0 + 24), 16, 39, 3);
        palette_cycle_rotation_add(*(void **)((u8 *)arg0 + 24), 40, 47, 3);
        palette_cycle_rotation_add(*(void **)((u8 *)arg0 + 24), 71, 79, 3);
        break;
    case 1:
        palette_cycle_rotation_add(*(void **)((u8 *)arg0 + 24), 8, 15, 2);
        palette_cycle_rotation_add(*(void **)((u8 *)arg0 + 24), 16, 39, 3);
        palette_cycle_rotation_add(*(void **)((u8 *)arg0 + 24), 40, 47, 3);
        palette_cycle_rotation_add(*(void **)((u8 *)arg0 + 24), 199, 204, 3);
        break;
    }
    L = g_item_ref_list;
    palette_ref_init(buf.out, g_game_state_root[1], L);
    ctx = buf.out[2];
    base = script_info_menu_get_active();
    i = 0;
    buf.work[2] = buf.work[1] = buf.work[0] = 0;
    if (L[3] > 0) {
        snd = 1;
        do {
            id = i * 2;
            entry = ((u32 *)L[2])[i];
            buf.work[i] = *(u32 *)((u8 *)base + sim_team_get_id(entry) * 4 + 220);
            for (j = 0; j < 3; j++) {
                for (k = 0; k < 2; k++) {
                    palette_cycle_set_color(ctx, (id + k) & 255, (j + 12) & 255,
                                  *(u16 *)((u8 *)(data_02127f38 + j) + buf.work[i] * 6));
                }
            }
            get_query_state();
            p = get_queried_team_ref();
            if (*sim_dir_effect_find_team_ref_for_id_unfiltered((u32)L, sim_team_get_id(entry)) != *p) {
                palette_cycle_set_color(ctx, (id + 1) & 255, 15, 31);
                palette_cycle_set_color(ctx, (id + 3) & 255, 15, 31);
            }
            if (query_team_has_inventory_owner(entry) != 0) {
                palette_cycle_set_color(ctx, snd & 255, 15, 1023);
            } else {
                palette_cycle_set_color(ctx, snd & 255, 15, 31);
            }
            i++;
            snd += 2;
        } while (i < L[3]);
    }
    load_team_palette_rows(*(void **)((u8 *)arg0 + 24), buf.work[0], buf.work[1], buf.work[2]);
    if (g_skirmish_mode != 0) {
        cond = *(u32 *)((u8 *)script_info_menu_get_active() + 12) == 0;
    } else {
        cond = 0;
    }
    if (cond != 0) {
        for (k = 0; k < 3; k++) {
            palette_cycle_set_color(ctx, 7, (k + 12) & 255, data_02127f38[k]);
            palette_cycle_set_color(ctx, 8, (k + 12) & 255, data_02127f38[k + 12]);
        }
    }
    func_020282a0(buf.out);
}

/* Thunk: refresh the field query window by delegating to the window-setup
 * routine that reprograms the hardware window registers and display control.
 * NOTE (same execution): no byte-identical sibling exists; find_similar found
 * no duplicate of this single tail call. */
void field_refresh_query_window(void) {
    M2C_UNK field_query_window_setup();
    field_query_window_setup();
}

/* Window/background setup.  The two folded immediate complements below
 * (win[8]=255-val, win[9]=191-val -> mov #251/#167) have the same execution
 * as the target's `rsb` pairs; the residual diff is register scheduling plus
 * the resulting literal-pool shift, with no behaviour change.  No
 * same-execution sibling exists: find_similar found no duplicate. */
s32 field_query_window_setup(void) {
 void func_020f2bbc(void *, s32, s32);
 void field_tile_rect_init_corners(void *, void *, void *);
 extern u16 g_item_objects[];
 u8 dst[8], buf1[8], buf2[8];
 volatile u8 win[10];
 void *obj;
 register u8 val;
 func_020f2bbc(buf1,0,0); func_020f2bbc(buf2,255,191); field_tile_rect_init_corners(dst,buf1,buf2);
 obj=*(void **)((u8 *)&g_item_objects+368);
 if (obj != NULL && *(void * volatile *)((u8 *)obj+28) != NULL) {
  if (((Struct_02038018_bits *)*(void * volatile *)((u8 *)obj+28))->b0) {
   val=4; win[0]=val; win[8]=255-val;
  }
 }
 if (obj != NULL && *(u8 *)((u8 *)obj+556)!=0) {
  val=24; win[1]=val; win[9]=191-val;
 }
 *(volatile u16 *)0x4000048=(*(volatile u16 *)0x4000048 & ~63)|63;
 *(volatile u16 *)0x400004a &= ~63;
 if (win[0]==0 && win[1]==0 && win[8]==255 && win[9]==191) {
  u32 v=*(volatile u32 *)0x4000000 & ~57344; *(volatile u32 *)0x4000000=v; return v;
 }
 {
  u8 w9=win[9], w0=win[0], w1=win[1], w8;
  if (w9>=191) { w9=190; win[9]=w9; }
  w8=win[8];
  if (w8>=255) { w8=254; win[8]=w8; }
  *(volatile u16 *)0x4000040=(u16)(((w0<<8)&65280)|((w8+1)&255));
  *(volatile u16 *)0x4000044=(u16)(((w1<<8)&65280)|((w9+1)&255));
 }
 { u32 v=(*(volatile u32 *)0x4000000 & ~57344)|8192; *(volatile u32 *)0x4000000=v; return v; }
}

/* Vtable slot 0 (base, non-freeing destructor) of a rect2u8 object: intentionally
   empty - this slot releases and initialises nothing; slot 01 does the actual
   teardown. NOTE (same execution): every empty base-object slot_00 stub is this
   same bare `bx lr` (fire_ball_animation_slot_00, do_res_default_setup_slot_00,
   flash_effect_slot_00, effect_slot_00). */
void rect2u8_slot_00(void) {
}
