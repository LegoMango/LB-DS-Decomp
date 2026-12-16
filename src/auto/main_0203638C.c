/* 30 functions from 0x0203638C to 0x020370B4 (main), found by ds-decomp. */
#include "common.h"

void res_apply_pending_object(void *);
void field_map_ui_default_loads_done(void);
void effect_free();

static inline u32 *ResourceEntry(void *ptr, u32 index) {
    if (ptr != 0 && index < M2C_FIELD(ptr, u8 *, 1)) {
        return ptr + M2C_FIELD(ptr, u16 *, 6) + 4 + index * 4;
    }
    return 0;
}

static inline u32 *ResourceEntrySized(void *item, u32 index) {
    void *ptr;
    u32 offset;
    u32 stride;
    if (item == 0) {
        return 0;
    }
    ptr = (u8 *)item + 4;
    if (ptr != 0 && index < M2C_FIELD(item, u8 *, 5)) {
        offset = M2C_FIELD(item, u16 *, 10);
        stride = M2C_FIELD((u8 *)ptr + offset, u16 *, 0);
        return (u8 *)ptr + offset + 4 + stride * index;
    }
    return 0;
}

/* Tear down the field-map UI: clear the composite-palette pending counter,
 * release the used menu row effects (rows 0..33 plus the trailing 48..50) and
 * reset every field-map UI effect slot. Called when the map screen is rebuilt.
 * NOTE (same execution): the per-row release is the shared menu_release_row_effect
 * and the slot reset is field_map_ui_effect_slots_reset_all; no byte-identical
 * twin of this whole teardown is known. */
M2C_UNK field_map_ui_reset(void) {
    extern M2C_UNK g_field_map_ui_state;
    extern M2C_UNK g_game_state_root;
    s32 row;

    ((u8 *)&g_field_map_ui_state)[RES_COMPOSITE_PENDING_COUNT] = 0;
    for (row = 0; row <= 33; row++)
        menu_release_row_effect(*(void **)&g_game_state_root, (u8)row);
    menu_release_row_effect(*(void **)&g_game_state_root, 48);
    menu_release_row_effect(*(void **)&g_game_state_root, 49);
    menu_release_row_effect(*(void **)&g_game_state_root, 50);
    field_map_ui_effect_slots_reset_all();
}

/* Tears down the field-map UI when the cleanup menu event carries the reset command:
 * resets the map UI, then clears the screen-ready and default-loads-done flags so a
 * later setup can raise them again. field_map_ui_menu_close_handler shares the same
 * reset gate but uses command 2 and does not clear the two flags.
 * NOTE (same execution): no byte-identical whole-function twin; the reset gate is shared
 * with field_map_ui_menu_close_handler and the teardown itself is field_map_ui_reset. */
void field_map_ui_menu_cleanup(void *event) {
    M2C_UNK field_map_ui_reset();
    extern M2C_UNK g_field_map_ui_state;
    if (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) != FIELD_MAP_UI_CLEANUP_CMD_RESET) {
        return;
    }
    field_map_ui_reset();
    M2C_FIELD(&g_field_map_ui_state, u8 *, FIELD_MAP_UI_SCREEN_READY) = 0;
    M2C_FIELD(&g_field_map_ui_state, u8 *, RES_DEFAULT_LOADS_DONE) = 0;
}

s32 map_ui_composite_idle(void);
s32 field_map_ui_flush_gate_clear(void);
s32 field_map_ui_default_loads_ready(void);
u8 field_map_ui_screen_ready(void);
/* Gate for field_map_ui_flush_pending: a queued scene/map reload may be flushed only when the
 * +6 flush gate is clear, no composite palette callbacks are outstanding, the map screen UI
 * setup has completed, and the default resource loads are done (the flag returned last).
 * NOTE (same execution): no byte-identical whole-function twin; the composite callbacks
 * map_ui_draw_composite_callback and map_ui_palette_effect_done share the map_ui_composite_idle gate and the
 * field_map_ui_flush_pending call, but do not test the other three conditions. */
s32 field_map_ui_flush_ready(void) {
    if (field_map_ui_flush_gate_clear() == 0) {
        return 0;
    }
    if (map_ui_composite_idle() == 0) {
        return 0;
    }
    if (field_map_ui_screen_ready() == 0) {
        return 0;
    }
    return field_map_ui_default_loads_ready();
}

void field_map_ui_palette_effect_callback(M2C_UNK unusedCtx, M2C_UNK group) {
    extern M2C_UNK g_field_ui_resource_bank;
    extern M2C_UNK g_field_map_ui_state;

    /* Callback fired for each map-UI palette effect: requests file 909 for the effect
     * group, passes the loaded handle to field_map_ui_scroll_texture_loaded (which stores it in the map UI
     * state and refreshes the floor's scrolling textures), then clears the file-info
     * text effect handle. NOTE (same execution): no byte-identical whole-function
     * twin; func_02035fac creates the file-info effect whose handle this clears. */
    file_loaded_callback_take_resource(group, &g_field_ui_resource_bank, MAP_UI_PALETTE_EFFECT_FILE_ID);
    field_map_ui_scroll_texture_loaded();
    M2C_FIELD(&g_field_map_ui_state, u16 *, MAP_UI_FILE_INFO_TEXT_EFFECT) = 0;
}

#pragma scheduling off
/* Same execution as the original; only the two literal loads before pooled_node_acquire are scheduled in the opposite order. */
void func_02036494(void *arg0, void *arg1) {
    extern M2C_UNK g_field_ui_resource_bank;
    extern M2C_UNK g_display_object_free_list;
    extern M2C_UNK data_02144b14;
    s32 var_r7;
    void *temp_r5;
    void *temp_r0;
    void *temp_r6;

    temp_r5 = field_map_ui_effect_slot_find_by_id_group(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 20));
    var_r7 = (M2C_FIELD(arg1, s32 *, 36) == 0) ? M2C_FIELD(arg1, s32 *, 40) : 0;
    M2C_FIELD(temp_r5, void **, 84) = file_loaded_callback_take_resource(arg1, &g_field_ui_resource_bank, 1004);
    effect_resource_load_noop();
    temp_r0 = M2C_FIELD(temp_r5, void **, 84);
    clean_dcache_range(temp_r0, M2C_FIELD(temp_r0, s32 *, 8));
    temp_r6 = pooled_node_acquire(&g_display_object_free_list, 16, &g_field_ui_resource_bank, 1024);
    if (temp_r6 != 0) {
        list_item_base_ctor(temp_r6, &g_field_ui_resource_bank, 1024);
        M2C_FIELD(temp_r6, void **, 0) = &data_02144b14;
        M2C_FIELD(temp_r6, void **, 12) = arg0;
    }
    display_object_register(14, 0, M2C_FIELD(temp_r5, void **, 84), var_r7, 0, temp_r6, 0);
}
#pragma scheduling on
/* Default resource-load callback (slots 02/03 of the resource setup table).
 * With cancel nonzero it frees the context and decrements the pending-load
 * counter. Otherwise it looks up the effect object named by the context,
 * resolves its resource archive, walks every entry of the archive's item table
 * copying the u16 at entry+28 into object+98, then releases the resource
 * through func_02101300/func_0201300 and applies it with func_020fd318. Finally
 * it records the context in the pending-object table and, once the last load
 * finishes, flushes all pending objects.
 * NOTE (same execution): res_load_for_pending_apply and res_apply_pending_object share the trailing
 * pending-counter decrement/flush execution, and field_map_ui_flush_pending_objects is the shared
 * flush this function triggers. No other setup path walks this item table. */
void do_res_default_setup(void *ctx, s32 cancel)
{
  extern M2C_UNK g_field_map_ui_state;
  extern M2C_UNK g_field_map_ui_pending_objects;
  void *records;
  void *state;
  void *object;
  u32 count;
  u32 i;
  u16 value;
  void *item;
  void *base;
  void *resource;
  void *entry;
  u32 stride;
  u32 offset;
  u8 slot;
  u32 idx;
  if (cancel != 0)
  {
    effect_free();
    *((u8 *) (((s8 *) (&g_field_map_ui_state)) + RES_PENDING_COUNT)) = (*((u8 *) (((s8 *) (&g_field_map_ui_state)) + RES_PENDING_COUNT))) - 1;
    return;
  }
  state = *((void **) (((s8 *) ctx) + 4));
  object = (void *) field_map_ui_effect_slot_find_by_id_group(*((s32 *) (((s8 *) ctx) + 0)), *((u8 *) (((s8 *) state) + 20)));
  resource = (void *) resource_blob_payload(*((void **) (((s8 *) object) + 84)));
  if (resource != 0)
  {
    entry = ResourceEntry(((u8 *) resource) + 8, 0);
    if (entry != 0)
    {
      base = ((u8 *) resource) + (*((u32 *) entry));
      goto base_ready;
    }
  }
  base = 0;
  base_ready:
  i = 0;

  if ((base != 0) && ((*((u32 *) (((u8 *) base) + 8))) != 0))
  {
    item = ((u8 *) base) + (*((u32 *) (((u8 *) base) + 8)));
  }
  else
  {
    item = 0;
  }
  count = *((u8 *) (((u8 *) item) + 5));
  if (i < count)
  {
    records = ((u8 *) item) + 4;
    do
    {
      if (item != 0)
      {
        if ((records != 0) && (i < (*((volatile u8 *) (((u8 *) item) + 5)))))
        {
          offset = *((u16 *) (((u8 *) item) + 10));
          stride = *((u16 *) (((u8 *) records) + offset));
          entry = ((((u8 *) records) + offset) + 4) + (stride * i);
        }
        else
        {
          entry = 0;
        }
        if (entry != 0)
        {
          entry = ((u8 *) item) + (*((u32 *) entry));
          goto item_entry_ready;
        }
      }
      entry = 0;
      item_entry_ready:
      value = *((u16 *) (((u8 *) entry) + 28));

      script_info_menu_get_active();
      sim_team_get_id(state);
      i = (i + 1) & 255;
      *((u16 *) (((s8 *) object) + RES_OBJ_VALUE)) = value;
    }
    while (i < count);
  }
  func_02101300(base, 0, 15);
  func_0201300(base, 0, 0x1F0000);
  func_020fd318(object, base);
  slot = (*((u8 *) (((s8 *) (&g_field_map_ui_state)) + RES_PENDING_COUNT)) = (u8) ((*((u8 *) (((s8 *) (&g_field_map_ui_state)) + RES_PENDING_COUNT))) - 1));
  idx = slot & 255;
  *((void **) (((s8 *) (&g_field_map_ui_pending_objects)) + (idx * 4))) = ctx;
  if ((slot == 0) && ((*((u8 *) (((s8 *) (&g_field_map_ui_state)) + RES_LOAD_COUNT))) == 0))
  {
    field_map_ui_flush_pending_objects();
  }
}
/* Applies and frees every pending default-resource context in the field-map UI
 * pending-object table, clears each slot, then marks the loads done and flushes
 * the map UI. NOTE (same execution): text_overlay_drop_all_items walks and drops
 * a table of contexts the same way (minus the final flag/flush); the trailing
 * finalize is shared with res_load_for_pending_apply and res_apply_pending_object. */
int field_map_ui_flush_pending_objects(void) {
    extern M2C_UNK g_field_map_ui_state;
    extern M2C_UNK g_field_map_ui_pending_objects;
    u32 i = 0;
    for (; i < M2C_FIELD(&g_field_map_ui_state, u32 *, RES_PENDING_OBJECTS_COUNT); i++) {
        u32 pending = ((u32 *)&g_field_map_ui_pending_objects)[i];
        res_apply_pending_object((void *)pending);
        effect_free((void *)((u32 *)&g_field_map_ui_pending_objects)[i]);
        ((u32 *)&g_field_map_ui_pending_objects)[i] = 0;
    }
    field_map_ui_default_loads_done();
}

/* Loads the resource that res_apply_pending_object will later apply into the
 * map-UI object's +88 slot, then decrements the secondary load counter and
 * flushes the pending-object table once every default-resource load completes.
 * Same execution as res_apply_pending_object in the trailing counter-decrement /
 * conditional-flush sequence; field_map_ui_flush_pending_objects is the shared flush. */
void res_load_for_pending_apply(void *ctx, void *source) {
    extern M2C_UNK g_field_ui_resource_bank;
    extern M2C_UNK g_field_map_ui_state;
    void *object;
    u32 loadCount;
    object = field_map_ui_effect_slot_find_by_id_group(M2C_FIELD(ctx, s32 *, 0), M2C_FIELD(M2C_FIELD(ctx, void **, 4), u8 *, 20));
    M2C_FIELD(object, void **, 88) = file_loaded_callback_take_resource(source, &g_field_ui_resource_bank, RES_LOAD_FOR_APPLY_ID);
    loadCount = M2C_FIELD(&g_field_map_ui_state, u8 *, RES_LOAD_COUNT) - 1;
    M2C_FIELD(&g_field_map_ui_state, u8 *, RES_LOAD_COUNT) = loadCount;
    if (M2C_FIELD(&g_field_map_ui_state, u8 *, RES_PENDING_COUNT) != 0)
        return;
    if ((loadCount & 255) != 0)
        return;
    field_map_ui_flush_pending_objects();
}

void field_map_ui_default_loads_done(void);
/* Applies a pending default-resource load for ctx: resolves the effect object
 * and its resource payload, builds a resource-backed sprite from message 1130
 * into object+92, binds it to the object, clears flag bits on the payload, then
 * decrements the secondary load counter and finalizes the map UI once no loads
 * remain.
 * NOTE (same execution): the trailing counter decrement / conditional flush is
 * shared with res_load_for_pending_apply, and field_map_ui_flush_pending_objects is the shared flush that calls
 * this routine once per pending object. */
void res_apply_pending_object(void *ctx) {
    extern M2C_UNK g_field_ui_resource_bank;
    extern M2C_UNK g_field_map_ui_state;
    void *object;
    void *resource;
    void *base;
    void *payload;
    u32 *entry;
    u32 loadCount;
    object = field_map_ui_effect_slot_find_by_id_group(M2C_FIELD(ctx, s32 *, 0), M2C_FIELD(M2C_FIELD(ctx, void **, 4), u8 *, 20));
    resource = resource_list_get(M2C_FIELD(object, void **, 88), 0);
    base = resource_blob_payload(M2C_FIELD(object, void **, 84));
    if (base != 0) {
        entry = ResourceEntry(base + 8, 0);
        if (entry != 0) {
            payload = base + *entry;
            goto ready;
        }
    }
    payload = 0;
ready:
    M2C_FIELD(object, void **, 92) = effect_alloc_resource_sprite(resource, payload, &g_field_ui_resource_bank, 1130);
    anim_keyed_binding_init(M2C_FIELD(object, void **, 92), resource, payload, 0);
    resource_sprite_insert_by_tag(object, M2C_FIELD(object, void **, 92));
    func_02101300(payload, 0, 48);
    func_02101300(payload, 0, 192);
    func_02101300(payload, 0, 1056964608);
    loadCount = M2C_FIELD(&g_field_map_ui_state, u8 *, RES_LOAD_COUNT) - 1;
    M2C_FIELD(&g_field_map_ui_state, u8 *, RES_LOAD_COUNT) = loadCount;
    if (M2C_FIELD(&g_field_map_ui_state, u8 *, RES_PENDING_COUNT) != 0)
        return;
    if (loadCount & 255)
        return;
    field_map_ui_default_loads_done();
}

/* Marks the default resource loads as finished (RES_DEFAULT_LOADS_DONE) and
 * attempts to flush any queued scene/map reload through field_map_ui_flush_pending.
 * NOTE (same execution): field_map_ui_screen_ready_set has the same
 * raise-flag-then-flush body, differing only in the flag byte it raises
 * (FIELD_MAP_UI_SCREEN_READY at +7 instead of RES_DEFAULT_LOADS_DONE at +2 here). */
void field_map_ui_default_loads_done(void) {
    extern M2C_UNK g_field_map_ui_state;
    M2C_UNK field_map_ui_flush_pending();
    M2C_FIELD(&g_field_map_ui_state, u8 *, RES_DEFAULT_LOADS_DONE) = 1;
    field_map_ui_flush_pending();
}

/* Completion callback for setup_map_screen_ui: raise the map-screen-ready flag
 * and flush any pending scene/map reload.
 * NOTE (same execution): the sibling field_map_ui_default_loads_done shares the
 * flag-set + field_map_ui_flush_pending tail but raises a different flag; there
 * is no byte-identical whole-function twin. */
void field_map_ui_screen_ready_set(void) {
    extern M2C_UNK g_field_map_ui_state;
    M2C_UNK field_map_ui_flush_pending();
    M2C_FIELD(&g_field_map_ui_state, u8 *, FIELD_MAP_UI_SCREEN_READY) = 1;
    field_map_ui_flush_pending();
}

void setup_map_screen_ui(void) {
    /*
     * Builds the map screen UI from the current floor id. The floor-name text
     * is combined with the ".NCLR" suffix for a palette effect and a label
     * (message 1201), two screen slots are initialized, and two windows are
     * filled: the fog-of-war view ("FoWTileset.NCGR" / "FowMap001.NSCR",
     * message 1214) and the king view (floor name + ".NCGR" /
     * "KingMap001.NSCR", message 1220). A callback effect (message 1222,
     * field_map_ui_screen_ready_set) is then registered and every temporary text is freed.
     * g_current_floor is the current floor id, g_field_map_ui_state the map UI state,
     * gp_field_state the map screen object, and g_field_ui_resource_bank the UI resource
     * bank; data_02144be8/44bf0/44c00/44c10/44c18 hold the ".NCLR",
     * "FoWTileset.NCGR", "FowMap001.NSCR", ".NCGR" and "KingMap001.NSCR"
     * strings. No other function has the same execution: the sibling map
     * setup routines use different message ids and resource strings.
     */
    void palette_cycle_create(void *, s32, void *, s32);
    void palette_ref_copy(void *, void *);
    void palette_ref_drop(void *);
    u16 palette_cycle_show_field_text(void *, s32, void *, s32, s32);
    void screen_slot_init(void *, s32, s32, s32, s32);
    u16 message_window_setup(void *, void *, void *, void *, void *, s32, s32, s32);
    s32 callback_entry_create(void *, s32, s32);
    void func_020f00e4(s32, void *, s32);
    void *floor_get_name(s32);
    void text_load_from_string(void *, void *);
    void text_copy(void *, void *);
    void text_free(void *);
    void text_concat(void *, void *, void *);
    void field_map_ui_screen_ready_set(void);
    extern s32 g_current_floor;
    extern M2C_UNK g_field_map_ui_state;
    extern void *gp_field_state;
    extern M2C_UNK g_field_ui_resource_bank;
    extern M2C_UNK data_02144be8;
    extern M2C_UNK data_02144bf0;
    extern M2C_UNK data_02144c00;
    extern M2C_UNK data_02144c10;
    extern M2C_UNK data_02144c18;
    M2C_UNK floorName[3];
    M2C_UNK paletteEffect[3];
    M2C_UNK nclrSuffix[3];
    M2C_UNK floorPaletteName[3];
    M2C_UNK emptyLabel[3];
    M2C_UNK fowTilesetName[3];
    M2C_UNK fowMapName[3];
    M2C_UNK emptyLabel2[3];
    M2C_UNK ncgrSuffix[3];
    M2C_UNK kingName[3];
    M2C_UNK kingMapName[3];
    s32 floorId;

    floorId = g_current_floor;
    M2C_FIELD(&g_field_map_ui_state, u8 *, 7) = 0;
    text_copy(floorName, floor_get_name(floorId));
    if (M2C_FIELD(gp_field_state, s32 *, 24) == 0) {
        palette_cycle_create(paletteEffect, 8, &g_field_ui_resource_bank, 1198);
        palette_ref_copy((u8 *)gp_field_state + 16, paletteEffect);
        palette_ref_drop(paletteEffect);
        text_load_from_string(nclrSuffix, &data_02144be8);
        text_concat(floorPaletteName, floorName, nclrSuffix);
        M2C_FIELD(&g_field_map_ui_state, u16 *, 22) = palette_cycle_show_field_text(floorPaletteName, M2C_FIELD(gp_field_state, s32 *, 24), &g_field_ui_resource_bank, 1201, 0);
        text_free(floorPaletteName);
        text_free(nclrSuffix);
    }
    screen_slot_init(M2C_FIELD(gp_field_state, void **, 40), 2, 0, 0, 0);
    screen_slot_init(M2C_FIELD(gp_field_state, void **, 8), 2, 0, 0, 0);
    text_load_from_string(emptyLabel, 0);
    text_load_from_string(fowTilesetName, &data_02144bf0);
    text_load_from_string(fowMapName, &data_02144c00);
    M2C_FIELD(&g_field_map_ui_state, u16 *, 14) =
        message_window_setup(M2C_FIELD(gp_field_state, void **, 8), emptyLabel, fowTilesetName, fowMapName, &g_field_ui_resource_bank, 1214, 0, 0);
    text_free(fowMapName);
    text_free(fowTilesetName);
    text_free(emptyLabel);
    screen_slot_init(M2C_FIELD(gp_field_state, void **, 4), 1, 0, 1, 1);
    text_load_from_string(emptyLabel2, 0);
    text_load_from_string(ncgrSuffix, &data_02144c10);
    text_concat(kingName, floorName, ncgrSuffix);
    text_load_from_string(kingMapName, &data_02144c18);
    M2C_FIELD(&g_field_map_ui_state, u16 *, 12) =
        message_window_setup(M2C_FIELD(gp_field_state, void **, 4), emptyLabel2, kingName, kingMapName, &g_field_ui_resource_bank, 1220, 0, 0);
    text_free(kingMapName);
    text_free(kingName);
    text_free(ncgrSuffix);
    text_free(emptyLabel2);
    func_020f00e4(callback_entry_create(&field_map_ui_screen_ready_set, 0, 0), &g_field_ui_resource_bank, 1222);
    text_free(floorName);
}

/* Returns nonzero once field-map screen UI setup has completed (the
 * FIELD_MAP_UI_SCREEN_READY byte of g_field_map_ui_state); one of the gates
 * checked by field_map_ui_flush_ready before a queued reload may be flushed.
 * NOTE (same execution): no byte-identical twin; the plain u8 getter shape is
 * shared with field_map_ui_default_loads_ready and field_map_scroll_y_get, which read
 * different globals/offsets. */
u8 field_map_ui_screen_ready(void) {
    extern M2C_UNK g_field_map_ui_state;
    return M2C_FIELD(&g_field_map_ui_state, u8 *, FIELD_MAP_UI_SCREEN_READY);
}

/* Completion callback for a map-UI palette effect: decrement the outstanding
 * composite-anim palette count and, once it reaches zero with no composite
 * animations busy, flush any pending map/scene reload.
 * NOTE (same execution): the trailing counter decrement / map_ui_composite_idle
 * / field_map_ui_flush_pending flush is identical to map_ui_draw_composite_callback. */
void map_ui_palette_effect_done(void) {
    extern M2C_UNK g_field_map_ui_state;
    s32 pending;

    pending = M2C_FIELD(&g_field_map_ui_state, u8 *, RES_COMPOSITE_PENDING_COUNT) - 1;
    M2C_FIELD(&g_field_map_ui_state, u8 *, RES_COMPOSITE_PENDING_COUNT) = pending;
    if (pending & 255) {
        return;
    }
    if (map_ui_composite_idle() == 0) {
        return;
    }
    field_map_ui_flush_pending();
}

/* Palette-row completion callback: draws the composite map animation bound to
 * this palette id (looked up through g_game_state_root) at 256x256 with UV rect
 * (0,96,0,96), frees the context, then decrements the composite pending counter
 * and finalizes the map UI once it reaches zero.
 * NOTE (same execution): the trailing counter decrement / map_ui_composite_idle
 * / field_map_ui_flush_pending flush is identical to map_ui_palette_effect_done. */
void map_ui_draw_composite_callback(void *arg0) {
    M2C_UNK draw_composite_anim(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK map_ui_composite_idle(void);
    M2C_UNK field_map_ui_flush_pending(void);
    extern M2C_UNK g_game_state_root;
    extern M2C_UNK g_field_map_ui_state;
    u32 uv[4];
    u8 paletteIndex;
    s32 pending;
    u32 *animEntry;
    uv[0] = 0;
    uv[1] = 96;
    uv[2] = 0;
    uv[3] = 96;
    paletteIndex = (u8)(M2C_FIELD(arg0, u32 *, 4) + MAP_UI_COMPOSITE_PALETTE_BASE);
    animEntry = (u32 *)((u8 *)M2C_FIELD(&g_game_state_root, void **, 0) + (u32)paletteIndex * 4);
    draw_composite_anim(M2C_FIELD(arg0, void **, 0), M2C_FIELD(animEntry, u32 *, 4), 256, 256, uv[0], uv[1], uv[2], uv[3]);
    effect_free(arg0);
    pending = M2C_FIELD(&g_field_map_ui_state, u8 *, RES_COMPOSITE_PENDING_COUNT) - 1;
    M2C_FIELD(&g_field_map_ui_state, u8 *, RES_COMPOSITE_PENDING_COUNT) = pending;
    if (pending & 255)
        return;
    if (map_ui_composite_idle() == 0)
        return;
    field_map_ui_flush_pending();
}

/* Deleting destructor (vtable slot 01) of a default resource-setup create info:
 * recycle a nonzero display-object handle into g_display_object_free_list, then
 * return the create-info itself. NOTE (same execution): the release-then-return-self
 * tail is shared with registered_create_info_slot_01 and event_listener_slot_01, but
 * neither is byte-identical (they use different pools and release helpers). */
s32 do_res_default_setup_slot_01(s32 displayObject) {
    M2C_UNK s_list_push_front_if_nonzero(M2C_UNK *, s32);
    extern M2C_UNK g_display_object_free_list;
    s_list_push_front_if_nonzero(&g_display_object_free_list, displayObject);
    return displayObject;
}

/* Cancel path (vtable slot 03) of a default resource-setup request: forward the
 * resource-setup context held at +12 of the create info to do_res_default_setup
 * with cancel=1, so it frees the context and decrements the pending-load counter.
 * SAME EXECUTION: do_res_default_setup_slot_02 is this exact body with cancel=0
 * (the load path); no other slot forwards to do_res_default_setup. */
void do_res_default_setup_slot_03(void *createInfo) {
    do_res_default_setup(M2C_FIELD(createInfo, s32 *, 12), 1);
}

/* Load path (vtable slot 02) of a default resource-setup request: forward the
 * resource-setup context held at +12 of the create info to do_res_default_setup
 * with cancel=0, so it resolves and applies the default resource instead of
 * freeing the context. SAME EXECUTION: do_res_default_setup_slot_03 has this exact
 * body with cancel=1 (the cancel path); no other slot forwards to do_res_default_setup. */
void do_res_default_setup_slot_02(void *createInfo) {
    do_res_default_setup(M2C_FIELD(createInfo, s32 *, 12), 0);
}

/* Vtable slot 0 (base, non-freeing destructor) of a default resource-setup
   create info: intentionally empty - this slot releases and initialises
   nothing; slot 01 does the actual cleanup. NOTE (same execution): every
   base-object slot_00 in the effect/animation/event vtables is this same bare
   `bx lr` (fire_ball_animation_slot_00, registered_create_info_slot_00,
   flash_effect_slot_00, effect_slot_00, and the other animation slot_00 stubs). */
void do_res_default_setup_slot_00(void) {
}

/* Whether a unit standing at a queried tile should have its category icon drawn.
 * The icon pass draws every SIM_ENT_UNIT_CATEGORY except the two direction/team
 * marker categories (5, 6) and the notify category (19), which have their own
 * overlay passes.
 * NOTE (same execution): unit_is_marker_category reads the same category byte with the
 * complementary 5/6 predicate, and unit_should_draw_direction_overlay is this
 * gate's exact inverse; no byte-identical whole-function twin is known. */
s32 unit_should_draw_icon_overlay(void *unit) {
    s32 shouldDraw;
    s32 notMarkerCategory;
    u8 category;

    shouldDraw = 0;
    notMarkerCategory = 0;
    category = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
    if ((category != UNIT_OVERLAY_CAT_MARKER_HI) && (category != UNIT_OVERLAY_CAT_NOTIFY)) {
        notMarkerCategory = 1;
    }
    if ((notMarkerCategory != 0) && (category != UNIT_OVERLAY_CAT_MARKER_LO)) {
        shouldDraw = 1;
    }
    return shouldDraw;
}

/* Whether a unit should have its direction/team marker overlay drawn: true only
 * for the two marker categories (5, 6). NOTE (same execution): unit_is_marker_category has
 * this exact body and predicate; unit_should_draw_icon_overlay tests the complement. */
s32 unit_should_draw_direction_overlay(void *unit) {
    s32 shouldDraw;
    u8 category;

    shouldDraw = 1;
    category = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
    if ((category != UNIT_OVERLAY_CAT_MARKER_HI) && (category != UNIT_OVERLAY_CAT_MARKER_LO)) {
        shouldDraw = 0;
    }
    return shouldDraw;
}

/* Initialize a field cursor: zero its three embedded Vec2u8s (board extent at +0,
 * query pos A at FIELD_CURSOR_QUERY_A_VECTOR, selected board pos at
 * FIELD_CURSOR_BOARD_POS) and clear the FIELD_CURSOR_ACTIVE byte. */
void *field_cursor_init(void *cursor) {
    /* Construct a field-cursor state block: install the Vec2u8 board-pos template
     * in its three slots (board extent, query pos A, selected tile) and clear the
     * active flag. NOTE (same execution): no byte-identical twin; the lookalike
     * destroy helpers only share the call/call-at-offset/return shape. */
    vector2u8_init();
    vector2u8_init(cursor + FIELD_CURSOR_QUERY_A_VECTOR);
    vector2u8_init(cursor + FIELD_CURSOR_BOARD_POS);
    M2C_FIELD(cursor, u8 *, FIELD_CURSOR_ACTIVE) = 0;
    return cursor;
}

#pragma scheduling off
// Same execution as the original: this corner-walkability/tile-query routine is
// byte-equivalent apart from DS/2.0 toolchain LICM (-O4 vs -O4,p, range #58),
// which hoists three loop-invariant stack-address computations.
s32 func_02036d1c(void *arg0, s16 *pos, s16 *end) {
    u8 *func_020092a8(void);
    void func_0207d238(void *, void *, u8 *);
    s32 field_pos_query_tile_dir_state_present(s32, void *);
    s32 func_020a4524(s32);
    s32 func_020a4530(s32);
    s32 field_tile_is_visible(void *, s32, s32);
    void func_020f2bbc(void *, u8, u8);
    extern s32 data_02155224;
    extern void *g_field_view;
    extern s32 data_02156cb0;
    s32 y, x;
    void *other;
    s32 check;

    other = *(void **)((u8 *)g_field_view + 16);
    check = 1;
    if (*func_020092a8() == 0 && func_020092a8()[31] == 0) {
        check = 0;
    }
    if (!check) {
        if (!field_tile_is_visible(other, pos[2], pos[3]) &&
            !field_tile_is_visible(other, end[2], pos[3]) &&
            !field_tile_is_visible(other, pos[2], end[3]) &&
            !field_tile_is_visible(other, end[2], end[3])) {
            return 0;
        }
    }
    for (y = pos[3]; y < end[3]; y++) {
        for (x = pos[2]; x < end[2]; x++) {
            u8 mask;
            u32 sp8[2];
            u32 sp10[3];
            if (y < 0 || x < 0 || y >= func_020a4530(data_02156cb0) || x >= func_020a4524(data_02156cb0)) {
                continue;
            }
            mask = 0;
            mask |= 5;
            func_020f2bbc(sp8, (u8)x, (u8)y);
            func_0207d238(sp10, sp8, &mask);
            if (field_pos_query_tile_dir_state_present(data_02155224, sp10)) {
                return 0;
            }
        }
    }
    return 1;
}
#pragma scheduling on
/* Set the field cursor's tracked catalog part: store the part/entity ref at
 * FIELD_CURSOR_TARGET and copy the part shape's width/height bytes into the
 * cursor's FIELD_CURSOR_COLS and FIELD_CURSOR_ROWS.
 * NOTE (same execution): field_cursor_clear_target_set_extent writes the same cols/rows from a caller-supplied
 * ByteBoardPos and clears the target ref; no byte-identical whole-function twin. */
void field_cursor_set_target_part(void *cursor, s32 partId) {
    void *catalog_get_part_offset(s32);
    ByteBoardPos *partShape;

    M2C_FIELD(cursor, s32 *, FIELD_CURSOR_TARGET) = partId;
    partShape = (ByteBoardPos *)catalog_get_part_offset(partId);
    M2C_FIELD(cursor, u8 *, FIELD_CURSOR_COLS) = (u8)partShape->x;
    M2C_FIELD(cursor, u8 *, FIELD_CURSOR_ROWS) = (u8)partShape->y;
}

/* Clear the field cursor's tracked target ref and copy a caller-supplied tagged
 * board position's x/y tile bytes into the cursor's cols/rows extent.
 * NOTE (same execution): field_cursor_set_target_part writes the same cols/rows
 * from a catalog part shape but stores the target ref instead of clearing it. */
void field_cursor_clear_target_set_extent(void *cursor, ByteBoardPos *boardPos) {
    M2C_FIELD(cursor, s32 *, FIELD_CURSOR_TARGET) = 0;
    M2C_FIELD(cursor, u8 *, FIELD_CURSOR_COLS) = boardPos->x;
    M2C_FIELD(cursor, u8 *, FIELD_CURSOR_ROWS) = boardPos->y;
}

/* Copy the tile x/y of a tagged ByteBoardPos into the field-cursor query state's
 * position A slot. NOTE (same execution): the two-byte tagged-position copy is
 * shared with func_02036f1c (position B), sim_action_copy_desc_tile_pos, user_army_squad_order_effect_set_tile and
 * sim_plotter_set_step_pos, which only differ in the destination offsets. */
void field_cursor_set_query_pos_a(void *cursor, ByteBoardPos *boardPos) {
    M2C_FIELD(cursor, u8 *, FIELD_CURSOR_QUERY_POS_A) = (u8)boardPos->x;
    M2C_FIELD(cursor, u8 *, FIELD_CURSOR_QUERY_POS_A + 1) = (u8)boardPos->y;
}

/* Copy a tagged board position's tile x/y into the field cursor's +20 query-A
 * position vector (tile bytes at +24/+25), as done when arming a mode-1
 * select query from the query's second position.
 * NOTE (same execution): the two-byte x/y copy shape is shared with func_02036f08,
 * user_army_squad_order_effect_set_tile, sim_action_copy_desc_tile_pos and sim_plotter_set_step_pos; those write the same
 * source bytes to different destination offsets, so none is a byte-identical twin. */
void field_cursor_set_query_a_tile(void *cursor, void *boardPos) {
    M2C_FIELD(cursor, u8 *, FIELD_CURSOR_QUERY_A_POS_X) = (u8)M2C_FIELD(boardPos, u8 *, BOARD_POS_X);
    M2C_FIELD(cursor, u8 *, FIELD_CURSOR_QUERY_A_POS_Y) = (u8)M2C_FIELD(boardPos, u8 *, BOARD_POS_Y);
}

/* Activates the map-follow field cursor: mark it active, store the requested
 * camera mode, reprogram the main blend-control register, then resolve the
 * cursor placement through field_cursor_resolve_camera_mode (the byte it
 * returns is left in r0 for the caller).
 * NOTE (same execution): gfx_setup_display_mode_2 writes the same blend word and
 * field_cursor_resolve_camera_mode is the shared tail resolver; no byte-identical
 * whole-function twin of this activation path is known. */
u8 func_02036f30(void *cursor, s32 cameraMode) {
    u8 field_cursor_resolve_camera_mode(void *);
    void gfx_write_blend_control(s32, s32, s32, s32, s32);

    M2C_FIELD(cursor, s8 *, FIELD_CURSOR_ACTIVE) = 1;
    gfx_write_blend_control(REG_BLDCNT_MAIN, 8, 2, 23, 7);
    M2C_FIELD(cursor, s32 *, FIELD_CURSOR_MODE) = cameraMode;
    return field_cursor_resolve_camera_mode(cursor);
}

/* Deactivate the map-follow cursor: if its field-cursor active byte is set, clear
 * it, refresh the field tilemap highlight through field_map_clear_highlight (which also clears
 * the scene's +104 flag), and set the hidden bit on the cursor widget's flags.
 * SAME EXECUTION: update_map_follow_cursor (this file) is the complementary
 * activate/position path; map_follow_reset and the field query callers rely on this. */
void deactivate_map_follow_cursor(void *cursor) {
    M2C_UNK field_map_clear_highlight(s32);
    extern M2C_UNK g_field_holder;
    extern void *g_cursor_widget;
    u8 *cursorFlags;

    if (M2C_FIELD(cursor, u8 *, FIELD_CURSOR_ACTIVE) == 0) {
        return;
    }
    M2C_FIELD(cursor, u8 *, FIELD_CURSOR_ACTIVE) = 0U;
    field_map_clear_highlight(M2C_FIELD(&g_field_holder, s32 *, FIELD_SCENE_PTR));
    cursorFlags = M2C_FIELD(g_cursor_widget, u8 **, CURSOR_WIDGET_FLAGS);
    *cursorFlags |= CURSOR_WIDGET_HIDDEN;
}

/* Hide the map-follow cursor when the field cursor is inactive or has no
 * placement; otherwise show it, convert the cursor's tagged board position into
 * a field-local pixel point (24 px per column, 16 px per row, minus the field
 * origin), apply the +4/+rows/-8 wrap offsets and move the widget there.
 * NOTE (same execution): no byte-for-byte twin of this positioning path is
 * known; deactivate_map_follow_cursor is the complementary deactivate path (clears the active
 * byte, drops the field highlight and sets the same hidden flag). */
void update_map_follow_cursor(void *cursor)
{
    void copy_byte_board_pos(void *, void *);
    void board_pos_to_field_point(void *, void *, void *);
    extern void *g_cursor_widget;
    extern s32 g_field_holder;
    ByteBoardPos boardPos;
    FieldViewPoint point;
    void *p;

    copy_byte_board_pos(&boardPos, (u8 *)cursor + FIELD_CURSOR_BOARD_POS);
    if (M2C_FIELD(cursor, u8 *, FIELD_CURSOR_ACTIVE) == 0 ||
        M2C_FIELD(cursor, u8 *, FIELD_CURSOR_PLACEMENT) == 0 ||
        M2C_FIELD(cursor, s32 *, FIELD_CURSOR_MODE) == 1) {
        p = M2C_FIELD(g_cursor_widget, void **, CURSOR_WIDGET_FLAGS);
        *(u8 *)p |= CURSOR_WIDGET_HIDDEN;
        return;
    }

    p = M2C_FIELD(g_cursor_widget, void **, CURSOR_WIDGET_FLAGS);
    *(u8 *)p &= ~CURSOR_WIDGET_HIDDEN;
    board_pos_to_field_point(&point, M2C_FIELD(&g_field_holder, void **, FIELD_SCENE_PTR), &boardPos);

    point.x += 4;
    if (point.y < 8) {
        point.y += M2C_FIELD(cursor, u8 *, FIELD_CURSOR_ROWS) << 4;
    } else {
        point.y -= 8;
    }

    if (point.x < 0) {
        point.x += (M2C_FIELD(cursor, u8 *, FIELD_CURSOR_COLS) * FIELD_TILE_W) - 8;
    }

    p = g_cursor_widget;
    ((void (*)(void *, void *))(*(void ***)p)[CURSOR_WIDGET_SET_POS_SLOT])(p, &point);
}
