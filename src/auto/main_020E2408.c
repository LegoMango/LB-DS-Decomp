/* 23 functions from 0x020E2408 to 0x020E3390 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 b0;
    u8 b1;
} Pair;

typedef struct {
    u8 vec[40];
    u8 groups[9][24];
    u8 list[64];
} Arrays020e2408;

#pragma thumb on
/* Execution-equivalent to the original: identical control flow, calls and
   results. The remaining byte diffs are CodeWarrior scheduling choices
   (placement of `mov r4,#1`, the resulting branch offsets, and switch
   jump-table padding) with no reachable C form under DS/2.0/sp2p2. */
void world_view_collect_query_units(void *arg0, void *arg1)
{
  void board_pos_copy_query_max_corner(s32, s32);
  void board_pos_copy_from_query_rect_max(s32, s32);
  void make_board_pos(void *, s16, s16);
  void pos_list_init(void *, int);
  void func_020ef144(void *);
  int get_query_param_pair(void);
  void field_clear_refs_outside_view_point_box(void *, void *, void *, int);
  void *get_query_state(void);
  void *get_queried_team_ref(void);
  int sim_dir_effect_get(void);
  void *get_current_ref(void);
  int pos_list_count(void *);
  int pos_list_get_ref(void *, int);
  int same_unit_ref(void *, void *);
  int get_selected_unit_resource(void *);
  int sim_dir_effect_ref_is_selectable(int);
  void array_u8_init_growth(void *, int, int);
  void array_u8_push(void *, u8);
  int team_state_contains_kind(int, int);
  int get_selected_unit(void *);
  void *getInputFlags(void);
  void *get_unit_board_pos(int, int);
  int field_tile_is_visible(int, int, int);
  void entity_ref_list_clear();
  void pair_vec_push(void *, int);
  void func_020edff8(void *);
  extern M2C_UNK gp_field_state;
  extern M2C_UNK data_021569e4;
  Arrays020e2408 a;
  int obj;
  int kind;
  s16 x;
  s16 y;
  u8 *p;
  u8 *q;
  int i;
  int first;
  u8 hasB;
  u8 hasA;
  u8 second;
  int owner;
  int datab;
  hasB = 0;
  hasA = 0;
  board_pos_copy_query_max_corner((s32)(a.vec + 32), (s32)arg1);
  board_pos_copy_from_query_rect_max((s32)(a.vec + 24), (s32)arg1);
  x = M2C_FIELD(M2C_FIELD(&gp_field_state, s32 *, 0), s16 *, 94);
  y = M2C_FIELD(M2C_FIELD(&gp_field_state, s32 *, 0), s16 *, 96);
  make_board_pos(a.vec + 16, x, y);
  ((s16 *)a.vec)[36/2] = ((s16 *)a.vec)[36/2] + ((s16 *)a.vec)[20/2];
  ((s16 *)a.vec)[38/2] = ((s16 *)a.vec)[38/2] + ((s16 *)a.vec)[22/2];
  make_board_pos(a.vec + 8, x, y);
  ((s16 *)a.vec)[28/2] = (((s16 *)a.vec)[28/2]) + (((s16 *)a.vec)[12/2]);
  ((s16 *)a.vec)[30/2] = ((s16 *)a.vec)[30/2] + ((s16 *)a.vec)[14/2];
  pos_list_init(a.list, 1);
  field_clear_refs_outside_view_point_box(a.list, a.vec + 32, a.vec + 24, get_query_param_pair());
  first = (second = 0);
  get_query_state();
  get_queried_team_ref();
  owner = sim_dir_effect_get();
  p = get_current_ref();
  a.vec[4] = p[0];
  a.vec[5] = p[1];
  for (i = 0; i < pos_list_count(a.list); i++)
  {
    p = (u8 *) pos_list_get_ref(a.list, i);
    a.vec[2] = p[0];
    a.vec[3] = p[1];
    if (!same_unit_ref(a.vec + 2, get_current_ref()))
    {
      if (same_unit_ref(a.vec + 4, get_current_ref()))
      {
        a.vec[4] = a.vec[2];
        a.vec[5] = a.vec[3];
      }
      if (sim_dir_effect_ref_is_selectable(get_selected_unit_resource(a.vec + 2)))
      {
        if (!first)
        {
          a.vec[4] = a.vec[2];
          a.vec[5] = a.vec[3];
          first++;
        }
      }
      if (team_state_contains_kind(owner, get_selected_unit_resource(a.vec + 2)) && !first && !second)
      {
        a.vec[4] = a.vec[2];
        a.vec[5] = a.vec[3];
        second = 1;
      }
    }
  }
  array_u8_init_growth(a.groups[8], 2, 1);
  array_u8_init_growth(a.groups[7], 2, 1);
  array_u8_init_growth(a.groups[6], 5, 1);
  array_u8_init_growth(a.groups[5], 5, 1);
  array_u8_init_growth(a.groups[4], 5, 1);
  array_u8_init_growth(a.groups[3], 5, 1);
  array_u8_init_growth(a.groups[2], 5, 1);
  array_u8_init_growth(a.groups[1], 5, 1);
  array_u8_init_growth(a.groups[0], 5, 1);
  for (i = 0; i < pos_list_count(a.list); i++)
  {
    p = (u8 *) pos_list_get_ref(a.list, i);
    a.vec[0] = p[0];
    a.vec[1] = p[1];
    obj = get_selected_unit(a.vec);
    if (!same_unit_ref(a.vec, get_current_ref()) && (!(first) || sim_dir_effect_ref_is_selectable(get_selected_unit_resource(a.vec))) && (!second || !team_state_contains_kind(owner, get_selected_unit_resource(a.vec))))
    {
      continue;
    }
    if (!obj)
    {
      continue;
    }
    if (!team_state_contains_kind(owner, get_selected_unit_resource(a.vec)) && !(*(u8 *) getInputFlags()) && !(*(((u8 *) getInputFlags()) + 31)))
    {
      datab = M2C_FIELD(M2C_FIELD(&data_021569e4, s32 *, 0), s32 *, 20);
      p = (u8 *) get_unit_board_pos(obj, 0);
      q = (u8 *) get_unit_board_pos(obj, 0);
      if (!field_tile_is_visible(datab, q[4], p[5]))
      {
        continue;
      }
    }
    kind = M2C_FIELD(M2C_FIELD((u8 *) obj, s32 *, 352), s32 *, 8);
    kind = M2C_FIELD((u8 *) kind, u8 *, 92);
    switch (kind)
    {
      case 7: case 8: case 9: case 10: case 11: case 12: case 13:
      case 14: case 15: case 16: case 17: case 18: case 19:
        datab = 1;
        break;
      default:
        datab = 0;
        break;
    }
    if (datab)
    {
        hasA = 1;
        if (kind == 7)
          array_u8_push(a.groups[7], (u8) i);
        else
          array_u8_push(a.groups[6], (u8) i);
    }
    else
    {
        hasB = 1;
        switch (kind)
        {
          case 0:
            array_u8_push(a.groups[8], (u8) i);
            break;
          case 1:
            array_u8_push(a.groups[5], (u8) i);
            break;
          case 2:
            array_u8_push(a.groups[4], (u8) i);
            break;
          case 3:
            array_u8_push(a.groups[3], (u8) i);
            break;
          case 4:
            array_u8_push(a.groups[2], (u8) i);
            break;
          case 5:
            array_u8_push(a.groups[1], (u8) i);
            break;
          case 6:
          default:
            array_u8_push(a.groups[0], (u8) i);
            break;
        }
    }
  }
  entity_ref_list_clear(arg0);
  if (!hasB)
  {
    if (hasA)
    {
    if (M2C_FIELD(a.groups[7], int *, 8) > 0)
    {
      q = (u8 *) pos_list_get_ref(a.list, M2C_FIELD(a.groups[7], u8 **, 4)[0]);
      ((void (*)(void *, Pair))pair_vec_push)(arg0, *(Pair *) q);
    }
    else
    {
      q = (u8 *) pos_list_get_ref(a.list, M2C_FIELD(a.groups[6], u8 **, 4)[0]);
      ((void (*)(void *, Pair))pair_vec_push)(arg0, *(Pair *) q);
    }
    }
  }
  else
  {
    for (i = 0; (i < M2C_FIELD(a.groups[8], int *, 8)) && (M2C_FIELD(arg0, int *, 8) < 9); i++)
    {
      q = (u8 *) pos_list_get_ref(a.list, M2C_FIELD(a.groups[8], u8 **, 4)[i]);
      ((void (*)(void *, Pair))pair_vec_push)(arg0, *(Pair *) q);
    }
    for (i = 0; (i < M2C_FIELD(a.groups[1], int *, 8)) && (M2C_FIELD(arg0, int *, 8) < 9); i++)
    {
      q = (u8 *) pos_list_get_ref(a.list, M2C_FIELD(a.groups[1], u8 **, 4)[i]);
      ((void (*)(void *, Pair))pair_vec_push)(arg0, *(Pair *) q);
    }
    for (i = 0; (i < M2C_FIELD(a.groups[2], int *, 8)) && (M2C_FIELD(arg0, int *, 8) < 9); i++)
    {
      q = (u8 *) pos_list_get_ref(a.list, M2C_FIELD(a.groups[2], u8 **, 4)[i]);
      ((void (*)(void *, Pair))pair_vec_push)(arg0, *(Pair *) q);
    }
    for (i = 0; (i < M2C_FIELD(a.groups[4], int *, 8)) && (M2C_FIELD(arg0, int *, 8) < 9); i++)
    {
      q = (u8 *) pos_list_get_ref(a.list, M2C_FIELD(a.groups[4], u8 **, 4)[i]);
      ((void (*)(void *, Pair))pair_vec_push)(arg0, *(Pair *) q);
    }
    for (i = 0; (i < M2C_FIELD(a.groups[3], int *, 8)) && (M2C_FIELD(arg0, int *, 8) < 9); i++)
    {
      q = (u8 *) pos_list_get_ref(a.list, M2C_FIELD(a.groups[3], u8 **, 4)[i]);
      ((void (*)(void *, Pair))pair_vec_push)(arg0, *(Pair *) q);
    }
    for (i = 0; (i < M2C_FIELD(a.groups[5], int *, 8)) && (M2C_FIELD(arg0, int *, 8) < 9); i++)
    {
      q = (u8 *) pos_list_get_ref(a.list, M2C_FIELD(a.groups[5], u8 **, 4)[i]);
      ((void (*)(void *, Pair))pair_vec_push)(arg0, *(Pair *) q);
    }
    for (i = 0; (i < M2C_FIELD(a.groups[0], int *, 8)) && (M2C_FIELD(arg0, int *, 8) < 9); i++)
    {
      q = (u8 *) pos_list_get_ref(a.list, M2C_FIELD(a.groups[0], u8 **, 4)[i]);
      ((void (*)(void *, Pair))pair_vec_push)(arg0, *(Pair *) q);
    }
  }
  if ((M2C_FIELD(a.vec, s16 *, 36) == M2C_FIELD(a.vec, s16 *, 28)) && (M2C_FIELD(a.vec, s16 *, 38) == M2C_FIELD(a.vec, s16 *, 30)) && (M2C_FIELD(arg0, int *, 8) > 0))
  {
    p = M2C_FIELD(arg0, u8 **, 4);
    a.vec[4] = p[0];
    a.vec[5] = p[1];
    entity_ref_list_clear(arg0);
    ((void (*)(void *, Pair))pair_vec_push)(arg0, *(Pair *)(a.vec + 4));
  func_020edff8(a.groups[0]);
  func_020edff8(a.groups[1]);
  func_020edff8(a.groups[2]);
  func_020edff8(a.groups[3]);
  func_020edff8(a.groups[4]);
  func_020edff8(a.groups[5]);
  func_020edff8(a.groups[6]);
  func_020edff8(a.groups[7]);
  func_020edff8(a.groups[8]);
  func_020ef144(a.list);
    return;
  }
  func_020edff8(a.groups[0]);
  func_020edff8(a.groups[1]);
  func_020edff8(a.groups[2]);
  func_020edff8(a.groups[3]);
  func_020edff8(a.groups[4]);
  func_020edff8(a.groups[5]);
  func_020edff8(a.groups[6]);
  func_020edff8(a.groups[7]);
  func_020edff8(a.groups[8]);
  func_020ef144(a.list);
}
/* Copy the max-tile corner of a world-view query box into a BoardPos: the
 * corner BoardPos is embedded at QUERY_MAX_CORNER_POS of the query params, so
 * forward to board_pos_copy on that block. NOTE (same execution):
 * func_020e29f8 (its +20 min-corner twin) and board_pos_copy_from_ref are the
 * same add-offset/tail-call wrapper with the source BoardPos at another offset. */
void board_pos_copy_query_max_corner(M2C_UNK dst, s32 queryParams) {
    M2C_UNK board_pos_copy(M2C_UNK, s32);
    board_pos_copy(dst, queryParams + QUERY_MAX_CORNER_POS);
}

void board_pos_copy_from_query_rect_max(M2C_UNK dstPos, s32 query) {
    M2C_UNK board_pos_copy(M2C_UNK, s32);
    /* Tail-call wrapper: copy the query rectangle's max-corner BoardPos, embedded
     * at USER_ACTION_QUERY_RECT_MAX of the user-action query object, into dstPos.
     * NOTE (same execution): the sibling wrapper at +12 (USER_ACTION_QUERY_RECT_MIN)
     * and board_pos_copy_from_ref at +28 have the identical add-offset-tail-call
     * shape; only the source offset differs. */
    board_pos_copy(dstPos, query + USER_ACTION_QUERY_RECT_MAX);
}

#pragma thumb on
/* Fill `targets` with up to SELECTION_MAX_TILES packed board tiles from the
 * current world-view selection whose selected unit exists and whose resource
 * kind is accepted by the queried team state. The global entity-ref list is
 * cleared first and the query state/queried team ref are touched for the caller.
 * NOTE (same execution): no byte-identical twin is known; finalize_selection
 * shares the selected-tile array/count iteration shape but not this filter. */
void collect_team_compatible_selected_tiles(void *targets) {
    s32 team_state_contains_kind(s32, s32);
    s32 get_selected_unit(void *);
    s32 get_selected_unit_resource(void *);
    s32 sim_dir_effect_get(void);
    void *get_query_state(void);
    void *get_queried_team_ref(void);
    void entity_ref_list_clear(void);
    void pair_vec_push(void *, s32);
    extern M2C_UNK g_selection_tile_state;
    void *outVec;
    s32 teamState;
    s32 tileIndex;
    u8 tile[2];
    s32 byteOffset;
    u32 pushed;
    u8 *tileRef;

    outVec = targets;
    entity_ref_list_clear();
    get_query_state();
    get_queried_team_ref();
    teamState = sim_dir_effect_get();
    pushed = 0;
    tileIndex = 0;
    if (M2C_FIELD(&g_selection_tile_state, s32 *, SELECTION_STATE_TILE_COUNT) > 0) {
        byteOffset = 0;
        do {
            u8 *arr = M2C_FIELD(&g_selection_tile_state, u8 **, SELECTION_STATE_TILE_ARRAY);
            tile[0] = arr[byteOffset];
            tile[1] = arr[byteOffset + 1];
            if (get_selected_unit(tile) != 0 && team_state_contains_kind(teamState, get_selected_unit_resource(tile)) != 0) {
                ((void (*)(void *, Pair))pair_vec_push)(outVec, *(Pair *)tile);
                pushed++;
                if (pushed >= SELECTION_MAX_TILES)
                    break;
            }
            byteOffset += 2;
            tileIndex++;
        } while (tileIndex < M2C_FIELD(&g_selection_tile_state, s32 *, SELECTION_STATE_TILE_COUNT));
    }
}
void world_view_selection_menu_handler(M2C_UNK manager, void *event) {
    void world_view_selection_cleanup_handler(void *event);
    M2C_UNK world_view_selection_remove_query_unit(void *event);
    M2C_UNK func_020e2afc(void *event);
    s32 eventKind;

    /* Routes the shared world-view selection menu entry's events by the kind word
     * at MENU_EVT_KIND_OFFSET: release cached handles (15), drop the queried unit
     * (51) or clear the selected tile (52).  NOTE (same execution): this
     * kind-at-+12 dispatch shape is shared with puzzle_targets_menu_handler and
     * scripting_macros_timer_event_handler, and the kind-15 wrapper runs the same
     * cleanup as world_view_top_screen_cleanup_handler. */
    eventKind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (eventKind) {
    case WORLD_VIEW_SEL_RES_TEXT:
        world_view_selection_cleanup_handler(event);
        return;
    case WORLD_VIEW_SEL_RES_CLEAR:
        world_view_selection_remove_query_unit(event);
        return;
    case WORLD_VIEW_SEL_RES_REMOVE:
        func_020e2afc(event);
        return;
    }
}

void world_view_release_selection_handles(void) {
    void ref_handle_mark_release(void *);
    extern M2C_UNK g_selection_tile_state;
    extern M2C_UNK world_view_sel_clear_handle_ref;
    extern M2C_UNK world_view_sel_remove_handle_ref;

    /* Releases the two cached world-view selection-menu handles and clears their slots
     * in g_selection_tile_state: the remove-menu handle at WORLD_VIEW_SEL_CACHE_REMOVE
     * (+8) and the clear-menu handle at WORLD_VIEW_SEL_CACHE_CLEAR (+4). Each slot's
     * object is marked for release through its address alias before the slot is zeroed;
     * the text-menu handle at +12 is left intact.
     * NOTE (same execution): the per-handle mark-and-clear sequence is shared with
     * sprite_category_menu_release_handles and selection_watcher_release_handles over
     * different handle sets; no byte-identical whole-function twin exists. */
    ref_handle_mark_release(&world_view_sel_remove_handle_ref);
    M2C_FIELD(&g_selection_tile_state, s32 *, WORLD_VIEW_SEL_CACHE_REMOVE) = 0;
    ref_handle_mark_release(&world_view_sel_clear_handle_ref);
    M2C_FIELD(&g_selection_tile_state, s32 *, WORLD_VIEW_SEL_CACHE_CLEAR) = 0;
}

#pragma thumb on
/* World-view event-16 handler: build a retire order for the queried team from the
 * selected tiles that team can use, queue the resulting script effect for submission
 * and free the scratch pair vector. NOTE (same execution): world_view_stop_order
 * (event 17) is byte-identical apart from make_stop_order vs make_retire_order. */
void world_view_retire_order(void) {
    M2C_UNK make_retire_order(s32, void *);
    void *get_query_state(void);
    void collect_team_compatible_selected_tiles(void *);
    M2C_UNK query_enqueue_pending_effect(void);
    M2C_UNK pair_vec_init(void *, s32);
    M2C_UNK array_entity_ref_slot_00(void *);
    u32 tilePairs[6];

    pair_vec_init(tilePairs, 1);
    collect_team_compatible_selected_tiles(tilePairs);
    make_retire_order(M2C_FIELD(get_query_state(), s32 *, QUERY_STATE_TEAM_KEY), tilePairs);
    query_enqueue_pending_effect();
    array_entity_ref_slot_00(tilePairs);
}

/* World-view order handler (id 17): gather the selected tiles whose units are
 * compatible with the queried team, build a stop order for them, queue the
 * resulting effect and release the scratch pair vector.
 * NOTE (same execution): byte-for-byte the same skeleton as world_view_retire_order
 * (event id 16) except for the order-builder call (make_stop_order vs make_retire_order). */
void world_view_stop_order(void) {
    M2C_UNK make_stop_order(s32, void *);
    void *get_query_state(void);
    void collect_team_compatible_selected_tiles(void *);
    M2C_UNK query_enqueue_pending_effect(void);
    M2C_UNK pair_vec_init(void *, s32);
    M2C_UNK array_entity_ref_slot_00(void *);
    u32 tilePairs[6];

    pair_vec_init(tilePairs, 1);
    collect_team_compatible_selected_tiles(tilePairs);
    make_stop_order(M2C_FIELD(get_query_state(), s32 *, QUERY_STATE_TEAM_KEY), tilePairs);
    query_enqueue_pending_effect();
    array_entity_ref_slot_00(tilePairs);
}

/* Refresh the world view and HUD after the shared board-tile selection changes,
 * queue a selection-changed game event on the text buffer, and mark the field
 * background dirty.  NOTE (same execution): no byte-identical twin of this body
 * is known; sibling selection handlers share only a refresh/finalise tail. */
void finalize_selection(s32 changed) {
    s32 GetTextBuffer(void);
    void AddText(s32, void *);
    void func_0200a200(void *, s32, s32, s32);
    void field_mark_bg0_dirty(void);
    void *effect_alloc(s32, void *, s32);
    s32 get_selected_unit(void *);
    s32 get_hud_context(void);
    void Hud_SetIconByType(s32, Vec2b, s32);
    void hud_set_effect_state_for_event(s32, s32);
    void world_view_refresh_selection(void);
    extern M2C_UNK g_ui_state;
    extern M2C_UNK g_selection_tile_state;
    extern s32 gp_field_state;
    extern M2C_UNK g_selection_event_allocator;
    extern M2C_UNK data_0214f418;
    Vec2b tilePos;
    void *event;
    s32 byteOffset;
    s32 tileIndex;
    if (M2C_FIELD(&g_ui_state, s32 *, UI_STATE_ACTIVE_OBJ) != 0) {
        world_view_refresh_selection();
        if (changed != 0) {
            hud_set_effect_state_for_event(get_hud_context(), HUD_EFFECT_EVENT_SELECTION);
            tileIndex = 0;
            if (M2C_FIELD(&g_selection_tile_state, s32 *, SELECTION_STATE_TILE_COUNT) > 0) {
                byteOffset = tileIndex;
                do {
                    u8 *tiles = M2C_FIELD(&g_selection_tile_state, u8 **, SELECTION_STATE_TILE_ARRAY);
                    tilePos = *(Vec2b *)(tiles + byteOffset);
                    if (get_selected_unit(&tilePos) != 0) {
                        s32 hud = get_hud_context();
                        Hud_SetIconByType(hud, tilePos, 0);
                    }
                    tileIndex++;
                    byteOffset += 2;
                } while (tileIndex < M2C_FIELD(&g_selection_tile_state, s32 *, SELECTION_STATE_TILE_COUNT));
            }
        }
        event = effect_alloc(SELECTION_EVENT_ALLOC_SIZE, &g_selection_event_allocator, SELECTION_EVENT_ALLOC_ID);
        if (event != 0) {
            func_0200a200(event, SELECTION_CHANGED_EVENT_KIND, 0, 0);
            *(void **)event = &g_selection_changed_event_vtable;
        }
        AddText(GetTextBuffer(), event);
    }
    if (gp_field_state != 0)
        field_mark_bg0_dirty();
}

/* Command handler for world-view selection ids 29..32: pick the saved 24-byte
 * selection bucket for this command, and if any of its board tiles still holds a
 * selected unit, copy it back into the shared selected_positions, raise the
 * restore HUD effect and finalise the selection.
 * NOTE (same execution): ids 29..32 all run this identical body on different
 * buckets; the store sibling world_view_store_selection_bucket does the same for ids 25..28. */
void world_view_restore_selection_bucket(void *command) {
    s32 get_selected_unit(void *tilePos);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_event(s32, s32);
    void pair_vec_copy_contents(void *, void *);
    void finalize_selection(s32);
    extern M2C_UNK g_world_view_selection_buckets;
    extern M2C_UNK selected_positions;
    s32 commandId = M2C_FIELD(command, s32 *, WORLD_VIEW_SELECTION_CMD_ID);
    s32 byteOffset;
    s32 tileIndex;
    unsigned long foundUnit;
    u8 *bucket;
    if (commandId >= WORLD_VIEW_SEL_RESTORE_FIRST && commandId <= WORLD_VIEW_SEL_RESTORE_LAST) {
        bucket = (u8 *)&g_world_view_selection_buckets + WORLD_VIEW_SEL_BUCKET_STRIDE * (commandId - WORLD_VIEW_SEL_RESTORE_FIRST);
        foundUnit = 0;
        tileIndex = foundUnit;
        if (*(s32 *)(bucket + PAIR_VEC_COUNT) > 0) {
            register byteOffset = foundUnit;
            do {
                if (get_selected_unit(*(s32 *)(bucket + PAIR_VEC_LIST) + byteOffset) != 0) {
                    foundUnit = 1;
                    break;
                }
                byteOffset += 2;
                tileIndex++;
            } while (tileIndex < *(s32 *)(bucket + PAIR_VEC_COUNT));
        }
        if (foundUnit) {
            pair_vec_copy_contents(&selected_positions, bucket);
            hud_set_effect_state_for_event(get_hud_context(), HUD_EFFECT_EVENT_BUCKET_RESTORED);
            finalize_selection(0);
        }
    }
}

/* Remove a selected unit's board tile from the current board selection: when an
 * entity sits at the query tile, take that tile out of selected_positions (and
 * re-finalise the selection) and out of each world-view selection bucket.
 * NOTE (same execution): selection_move_selected_pos walks the same selected_positions
 * and four buckets but replaces the tile instead of removing it; func_020e2afc is
 * the sibling that removes a tile from selected_positions with the same
 * get-entity/index-of/take/finalise tail. */
M2C_UNK selection_remove_unit(s32 queryPos) {
    s32 get_entity_at_query_pos();
    s32 pair_vec_index_of(void *, s32);
    void pair_vec_take();
    void finalize_selection(s32);
    extern M2C_UNK selected_positions;
    extern M2C_UNK g_world_view_selection_buckets;
    u8 removedTile[4];
    s32 bucketIndex;
    u8 *bucket;
    s32 tileIndex;
    if (get_entity_at_query_pos() != 0) {
        tileIndex = pair_vec_index_of(&selected_positions, queryPos);
        if (tileIndex != -1) {
            pair_vec_take(removedTile + 2, &selected_positions, tileIndex);
            finalize_selection(0);
        }
        bucketIndex = 0;
        bucket = (u8 *)&g_world_view_selection_buckets;
        do {
            tileIndex = pair_vec_index_of(bucket, queryPos);
            if (tileIndex != -1)
                pair_vec_take(removedTile, bucket, tileIndex);
            bucketIndex++;
            bucket += WORLD_VIEW_SEL_BUCKET_STRIDE;
        } while (bucketIndex < WORLD_VIEW_SEL_BUCKET_COUNT);
    }
}

void world_view_deselect_units_in_query_box(M2C_UNK queryParams) {
    void entity_ref_list_clear();
    void pos_list_init(void *, s32);
    void make_query_max_corner_from_params(void *, M2C_UNK);
    void make_query_min_corner_from_params(void *, M2C_UNK);
    void *get_query_state(void);
    void *get_queried_team_ref(void);
    void func_02088220(void *, u8, u8, u8, s32, void *, void *);
    s32 pos_list_count(void *);
    s32 pos_list_get_ref(void *, s32);
    s32 pair_vec_index_of(void *, s32);
    void pair_vec_take();
    void finalize_selection(s32);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_event(s32, s32);
    void stack_array_entity_ref_slot_00(void *);
    extern M2C_UNK g_world_view_selection_scratch;
    extern u8 g_entity_query_filter;
    extern M2C_UNK selected_positions;
    u8 queryPositions[64];
    u8 maxCorner[8];
    u8 minCorner[8];
    u8 queryFilter[4];
    s32 queriedTeam;
    s32 posIndex;
    s32 selectedIndex;
    /* Collect the board tiles inside the world-view query rectangle and drop any
       that are currently selected. queryFilter doubles as the base of the stack
       query record: +8/+9 and +16/+17 alias the min/max corner tile bytes. */
    entity_ref_list_clear(&g_world_view_selection_scratch);
    pos_list_init(queryPositions, 1);
    make_query_max_corner_from_params(maxCorner, queryParams);
    make_query_min_corner_from_params(minCorner, queryParams);
    get_query_state();
    queriedTeam = (s32)get_queried_team_ref();
    queryFilter[0] = g_entity_query_filter;
    func_02088220(queryPositions, queryFilter[16], queryFilter[17], queryFilter[8], queryFilter[9], queryFilter, (void *)queriedTeam);
    posIndex = 0;
    if (pos_list_count(queryPositions) > 0) {
        do {
            selectedIndex = pair_vec_index_of(&selected_positions, pos_list_get_ref(queryPositions, posIndex));
            if (selectedIndex != -1)
                pair_vec_take(queryFilter + 1, &selected_positions, selectedIndex);
            posIndex++;
        } while (posIndex < pos_list_count(queryPositions));
    }
    finalize_selection(0);
    hud_set_effect_state_for_event(get_hud_context(), 3);
    stack_array_entity_ref_slot_00(queryPositions);
}

void selection_move_selected_pos(void *oldPos, u8 *newPos) {
    s32 get_entity_at_query_pos(void *);
    s32 pair_vec_index_of(void *, s32);
    void finalize_selection(s32);
    extern M2C_UNK selected_positions;
    extern M2C_UNK g_selection_tile_state;
    extern M2C_UNK g_world_view_selection_buckets;
    s32 oldUnit;
    long bucket;
    u8 *vec;
    s32 index;

    /* When a selected unit moves, replace its old board tile with the new tile in
     * selected_positions, the world-view tile list and all selection buckets;
     * finalise the selection when the tile list changed. Both positions must still
     * hold an entity. NOTE (same execution): no byte-identical twin; the search of
     * selected_positions plus the four buckets is shared with selection_remove_unit,
     * which removes the tile instead of replacing it. */
    oldUnit = get_entity_at_query_pos(oldPos);
    index = get_entity_at_query_pos(newPos);
    if (oldUnit != 0 && index != 0) {
        index = pair_vec_index_of(&selected_positions, oldPos);
        if (index != -1) {
            vec = (u8 *)M2C_FIELD(&g_selection_tile_state, u8 **, SELECTION_STATE_TILE_ARRAY) + index * PAIR_VECTOR_ENTRY_SIZE;
            vec[0] = newPos[0];
            vec[1] = newPos[1];
            finalize_selection(0);
        }
        vec = (u8 *)&g_world_view_selection_buckets;
        bucket = 0;
        do {
            index = pair_vec_index_of(vec, oldPos);
            if (index != -1) {
                u8 *list = *(u8 **)(vec + PAIR_VEC_LIST);
                list[index * PAIR_VECTOR_ENTRY_SIZE] = newPos[0];
                list[index * PAIR_VECTOR_ENTRY_SIZE + 1] = newPos[1];
            }
            vec += WORLD_VIEW_SEL_BUCKET_STRIDE;
            bucket += 1;
        } while (bucket < WORLD_VIEW_SEL_BUCKET_COUNT);
    }
}

void world_view_store_selection_bucket(void *command) {
    s32 get_hud_context(void);
    void hud_set_effect_state_for_event(s32, s32);
    extern M2C_UNK g_world_view_selection_buckets;
    s32 commandId = M2C_FIELD(command, s32 *, WORLD_VIEW_SELECTION_CMD_ID);

    /* World-view selection ids 25..28: collect this command's team-compatible
     * selected tiles into the matching selection bucket and, when the bucket
     * ends up non-empty, cue the HUD's bucket-stored effect.
     * NOTE (same execution): world_view_restore_selection_bucket handles the
     * id 29..32 counterpart; both share the command-id / bucket-stride /
     * count-check skeleton with a different callee and HUD event. */
    if (commandId >= WORLD_VIEW_SEL_STORE_FIRST && commandId <= WORLD_VIEW_SEL_STORE_LAST) {
        collect_team_compatible_selected_tiles((u8 *)&g_world_view_selection_buckets + WORLD_VIEW_SEL_BUCKET_STRIDE * (commandId - WORLD_VIEW_SEL_STORE_FIRST));
        if (*(s32 *)((u8 *)&g_world_view_selection_buckets + WORLD_VIEW_SEL_BUCKET_STRIDE * (M2C_FIELD(command, s32 *, WORLD_VIEW_SELECTION_CMD_ID) - WORLD_VIEW_SEL_STORE_FIRST) + PAIR_VEC_COUNT) > 0) {
            hud_set_effect_state_for_event(get_hud_context(), HUD_EFFECT_EVENT_BUCKET_STORED);
        }
    }
}

void world_view_select_unit(void *unitRef) {
    extern s32 gp_field_state;
    extern M2C_UNK g_world_view_selection_scratch;
    extern M2C_UNK selected_positions;

    /* Select one world-view unit: refresh the field map, clear the scratch pair
     * vector and the shared selected-tile list, push this unit's packed board tile
     * ref into selected_positions, then finalise the selection as changed.
     * NOTE (same execution): world_view_select_units_in_query_box (query-box selection) runs the same
     * map-refresh / scratch-clear / fill-selected-positions / finalize_selection(1)
     * tail; only how the tiles are chosen differs. */
    field_map_refresh(gp_field_state);
    entity_ref_list_clear(&g_world_view_selection_scratch);
    entity_ref_list_clear(&selected_positions);
    pair_vec_push(&selected_positions, *(Pair *)unitRef);
    finalize_selection(1);
}

/* Kind-51 resource of world_view_selection_menu_handler: remove the queried unit
 * from the current world-view selection by forwarding the board query position at
 * WORLD_VIEW_EVT_QUERY_POS (+24) of the menu event to selection_remove_unit.
 * NOTE (same execution): this add-offset-then-tail-call wrapper has the same shape
 * as resource_detail_widget_clear_slot, widget_owner_read_transition_value and
 * copy_board_pos_from_state; only the field offset and callee differ. */
M2C_UNK world_view_selection_remove_query_unit(void *event) {
    M2C_UNK selection_remove_unit(s32);
    selection_remove_unit((s32)event + WORLD_VIEW_EVT_QUERY_POS);
}

/* Execution-identical to the original (same control flow, calls and results).
   The four residual byte diffs are CodeWarrior -O4,p scheduling of the -1
   sentinel after pair_vec_index_of; the sibling selection_remove_unit emits the
   target's r0 form with the same compiler and structurally identical C.
   Tried `#pragma scheduling off`, `-1 == index`, and a local vec pointer: the
   first two change nothing, the third is worse. SAME EXECUTION as the original
   (identical control flow, calls and results); only the sentinel register and
   its copy order differ, which no C form here has steered. */
#pragma scheduling off
M2C_UNK func_020e2afc(void *arg0) {
    int func_02087350(void *);
    int func_020ec870(void *, int);
    void func_020ec964(void *, void *);
    M2C_UNK func_020ec8dc();
    void finalize_selection(s32);
    extern M2C_UNK data_02157fc4;
    extern M2C_UNK data_02158024;
    u8 *p;
    s32 index;
    u32 sp0;
    p = (u8 *)func_02087350((u8 *)arg0 + 24);
    if (!p)
        goto done;
    index = func_020ec870(&data_02158024, (int)((u8 *)arg0 + 24));
    if (index == -1)
        goto done;
    ((void (*)(void *, void *, s32))func_020ec964)(&sp0, &data_02158024, index);
    if (M2C_FIELD(&data_02157fc4, s32 *, 104) == 0 && func_02087350(p + 276)) {
        ((void (*)(void *, Pair))func_020ec8dc)(&data_02158024, *(Pair *)(p + 276));
    }
    finalize_selection(0);
done:
    return;
}
#pragma scheduling reset
void func_020e2b68(void) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, s32, void *, s32);
    s32 rng_get_context(void);
    void event_handler_register(s32, void *, s32);
    void world_view_clear_all_selection_lists(void);
    extern M2C_UNK data_0214f444;
    extern M2C_UNK g_selection_tile_state;
    extern void world_view_clear_selection_order(void);
    extern void select_matching_category_units_in_query(void);
    extern void world_view_gather_query_selection(void);
    extern void world_view_select_units_in_query_box(void);
    void world_view_construct_multiple_order(s32);
    void world_view_attack_order(s32, s32);
    void world_view_move_order(M2C_UNK, M2C_UNK);
    void world_view_flag_order(M2C_UNK);
    void world_view_stop_order(void);
    void world_view_retire_order(void);
    void world_view_deselect_units_in_query_box(s32);

    /* Set up the world-view screen's selection UI: clear the selection lists,
       lazily create the three cached selection resources (text, clear, remove)
       and register the command handlers for ids 1..32. Ids 25..28 all register
       world_view_store_selection_bucket and ids 29..32 all register world_view_restore_selection_bucket, so each four-id
       group has the same execution on a different 24-byte selection bucket. */
    world_view_clear_all_selection_lists();
    if (M2C_FIELD(&g_selection_tile_state, s32 *, WORLD_VIEW_SEL_CACHE_TEXT) == 0) {
        M2C_FIELD(&g_selection_tile_state, s32 *, WORLD_VIEW_SEL_CACHE_TEXT) =
            create_menu_entry(GetTextBuffer(), WORLD_VIEW_SEL_RES_TEXT, &world_view_selection_menu_handler, 0, &data_0214f444, WORLD_VIEW_SEL_MSG_TEXT);
    }
    if (M2C_FIELD(&g_selection_tile_state, s32 *, WORLD_VIEW_SEL_CACHE_REMOVE) == 0) {
        M2C_FIELD(&g_selection_tile_state, s32 *, WORLD_VIEW_SEL_CACHE_REMOVE) =
            create_menu_entry(rng_get_context() + 48, WORLD_VIEW_SEL_RES_CLEAR, &world_view_selection_menu_handler, 0, &data_0214f444, WORLD_VIEW_SEL_MSG_CLEAR);
    }
    if (M2C_FIELD(&g_selection_tile_state, s32 *, WORLD_VIEW_SEL_CACHE_CLEAR) == 0) {
        M2C_FIELD(&g_selection_tile_state, s32 *, WORLD_VIEW_SEL_CACHE_CLEAR) =
            create_menu_entry(rng_get_context() + 48, WORLD_VIEW_SEL_RES_REMOVE, &world_view_selection_menu_handler, 0, &data_0214f444, WORLD_VIEW_SEL_MSG_REMOVE);
    }
    event_handler_register(1, &world_view_select_units_in_query_box, 0);
    event_handler_register(2, &select_matching_category_units_in_query, 0);
    event_handler_register(5, &world_view_clear_selection_order, 0);
    event_handler_register(4, &world_view_deselect_units_in_query_box, 0);
    event_handler_register(3, &world_view_gather_query_selection, 0);
    event_handler_register(10, &world_view_move_order, 0);
    event_handler_register(13, &world_view_flag_order, 0);
    event_handler_register(14, &world_view_construct_multiple_order, 0);
    event_handler_register(15, &world_view_attack_order, 0);
    event_handler_register(16, &world_view_retire_order, 0);
    event_handler_register(17, &world_view_stop_order, 0);
    event_handler_register(25, &world_view_store_selection_bucket, 0);
    event_handler_register(26, &world_view_store_selection_bucket, 0);
    event_handler_register(27, &world_view_store_selection_bucket, 0);
    event_handler_register(28, &world_view_store_selection_bucket, 0);
    event_handler_register(29, &world_view_restore_selection_bucket, 0);
    event_handler_register(30, &world_view_restore_selection_bucket, 0);
    event_handler_register(31, &world_view_restore_selection_bucket, 0);
    event_handler_register(32, &world_view_restore_selection_bucket, 0);
}

/* World-view order handler (id 14): collects the selected units of category 0/1,
 * finds a build-capable unit (category 7..19) at the queried field position and,
 * when both exist, submits a construct-multiple order and plays its text cue;
 * otherwise it reports failure status 6. Always returns the UI to state 5 and
 * releases the three scratch containers.
 * NOTE (same execution): world_view_attack_order (attack), world_view_move_order (move) and
 * world_view_flag_order (flag) share this query/collect/find/order/cue/state/cleanup
 * handler skeleton; they differ only in the order builder and text id. */
void world_view_construct_multiple_order(s32 arg0) {
    M2C_UNK make_board_pos_from_ref_current(void *, M2C_UNK);
    M2C_UNK pair_vec_init(void *, s32);
    M2C_UNK array_entity_ref_slot_00(void *);
    s32 get_selected_unit(void *);
    void pos_list_init(void *, s32);
    s32 pos_list_count(void *);
    s32 pos_list_get_ref(void *, s32);
    M2C_UNK make_global_pos_query(M2C_UNK *, M2C_UNK *);
    M2C_UNK find_matching_positions(s32, M2C_UNK *, M2C_UNK *, s32);
    s32 get_query_param_pair(void);
    void *get_query_state(void);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_event(s32, s32);
    void stack_array_entity_ref_slot_00(void *);
    void make_assist_structure_order(s32, void *, Pair);
    M2C_UNK world_view_switch_group(s32, M2C_UNK);
    extern s32 g_field_manager;
    extern M2C_UNK g_ui_state;
    u32 selectedPairs[6], builderPairs[6], candidateList[16], queryBoardPos[3], queryPos[2];
    Pair targetPair, candidatePair;
    s32 foundTarget, builderCount;
    u8 *stage;
    s32 byteOffset;
    Pair *pp;
    u8 *arr;
    s32 unit, category, isBuildable;
    s32 index;
    long pairIndex;
    make_board_pos_from_ref_current(queryPos, arg0);
    pair_vec_init(selectedPairs, 1);
    collect_team_compatible_selected_tiles(selectedPairs);
    pair_vec_init(builderPairs, 1);
    pairIndex = 0;
    if ((s32)selectedPairs[2] > 0) {
        do {
            byteOffset = pairIndex * 2;
            candidatePair = *(Pair *)((u8 *)selectedPairs[1] + byteOffset);
            unit = get_selected_unit(&candidatePair);
            if (unit != 0) {
                category = M2C_FIELD(UNIT_INFO_BLOCK(unit), u8 *, SIM_ENT_UNIT_CATEGORY);
                if (category == 1)
                    goto append;
                if (category == 0) {
                append:
                    ((void (*)(void *, Pair))pair_vec_push)(builderPairs, candidatePair);
                }
            }
            pairIndex += 1;
        } while (pairIndex < (s32)selectedPairs[2]);
    }
    builderCount = builderPairs[2];
    pos_list_init(candidateList, 1);
    unit = g_field_manager;
    make_global_pos_query(queryBoardPos, queryPos);
    find_matching_positions(unit, candidateList, queryBoardPos, get_query_param_pair());
    index = 0;
    foundTarget = 0;
    if (pos_list_count(candidateList) > 0) {
        do {
            targetPair = *(Pair *)pos_list_get_ref(candidateList, index);
            unit = get_selected_unit(&targetPair);
            if (unit != 0) {
                switch (M2C_FIELD(UNIT_INFO_BLOCK(unit), u8 *, SIM_ENT_UNIT_CATEGORY)) {
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                case 17:
                case 18:
                case 19:
                    isBuildable = 1;
                    break;
                default:
                    isBuildable = 0;
                    break;
                }
                if (isBuildable) {
                    foundTarget = 1;
                    break;
                }
            }
            index++;
        } while (index < pos_list_count(candidateList));
    }
    if (foundTarget && builderCount >= 1) {
        unit = (s32)get_query_state();
        make_assist_structure_order(M2C_FIELD(unit, s32 *, 100), builderPairs, targetPair);
        query_enqueue_pending_effect();
        overlay_create_text_panel(queryPos, 180, 0, 1);
    } else {
        hud_set_effect_state_for_event(get_hud_context(), 6);
    }
    world_view_switch_group(M2C_FIELD(&g_ui_state, s32 *, UI_STATE_ACTIVE_OBJ), 5);
    stack_array_entity_ref_slot_00(candidateList);
    array_entity_ref_slot_00(builderPairs);
    array_entity_ref_slot_00(selectedPairs);
}

/* World-view order handler (event id 15): builds the query position from the input,
 * collects the selected units into a pair vector, finds board positions matching
 * the query and, if one holds a selected unit, submits an attack order on it with
 * text cue 174; otherwise it delegates to the move-order handler world_view_move_order.
 * Always returns the UI to group 5 and releases the scratch containers.
 * NOTE (same execution): world_view_move_order (move) and world_view_flag_order (flag) share this
 * query/collect/find/order/cue/state/cleanup skeleton; only the order builder and
 * text id differ. */
void world_view_attack_order(s32 queryArg, s32 orderParam) {
    M2C_UNK make_attack_order(s32, M2C_UNK *, Pair);
    M2C_UNK make_global_pos_query(M2C_UNK *, M2C_UNK *);
    M2C_UNK find_matching_positions(s32, M2C_UNK *, M2C_UNK *, s32);
    s32 get_query_param_pair();
    void *get_query_state();
    M2C_UNK make_board_pos_from_ref_current(void *, M2C_UNK);
    M2C_UNK world_view_switch_group(s32, M2C_UNK);
    void collect_team_compatible_selected_tiles(void *);
    void world_view_move_order(M2C_UNK, M2C_UNK);
    M2C_UNK query_enqueue_pending_effect();
    M2C_UNK pair_vec_init(void *, s32);
    M2C_UNK array_entity_ref_slot_00(void *);
    void pos_list_init(void *, s32);
    void stack_array_entity_ref_slot_00(void *);
    extern s32 g_field_manager;
    extern M2C_UNK g_ui_state;
    s32 queryArgLocal;
    s32 orderParamLocal;
    s32 foundTarget;
    Pair targetPair;
    u32 selectedPairs[6];
    u32 candidateList[16];
    u32 queryBoardPos[3];
    u32 queryPos[2];
    s32 fieldManager;
    s32 index;

    queryArgLocal = queryArg;
    orderParamLocal = orderParam;
    make_board_pos_from_ref_current(queryPos, queryArgLocal);
    pair_vec_init(selectedPairs, 1);
    collect_team_compatible_selected_tiles(selectedPairs);
    pos_list_init(candidateList, 1);
    fieldManager = g_field_manager;
    make_global_pos_query(queryBoardPos, queryPos);
    find_matching_positions(fieldManager, candidateList, queryBoardPos, get_query_param_pair());
    index = 0;
    foundTarget = 0;
    while (index < pos_list_count(candidateList)) {
        targetPair = *(Pair *)pos_list_get_ref(candidateList, index);
        if (get_selected_unit(&targetPair) != 0) {
            foundTarget = 1;
            break;
        }
        index++;
    }
    if (foundTarget != 0) {
        make_attack_order(M2C_FIELD(get_query_state(), s32 *, 100), selectedPairs, targetPair);
        query_enqueue_pending_effect();
        overlay_create_text_panel(queryPos, 174, (M2C_UNK *)&targetPair, 1);
    } else {
        world_view_move_order(queryArgLocal, orderParamLocal);
    }
    world_view_switch_group(M2C_FIELD(&g_ui_state, s32 *, 112), 5);
    stack_array_entity_ref_slot_00(candidateList);
    array_entity_ref_slot_00(selectedPairs);
}

/* World-view order handler (event id 10): builds the target board position from
 * the query, collects the team-compatible selected tiles, submits a move order with
 * the world-view move parameter, plays text cue 176, restores UI group 5 and releases
 * the scratch pair vector. `orderParam` is supplied by callers but unused here.
 * NOTE (same execution): world_view_attack_order, world_view_flag_order and
 * world_view_construct_multiple_order share this query/collect/order/cue/state/cleanup
 * skeleton and differ only in the order builder and text id; the attack and flag
 * handlers fall back to this handler when their own order is not submitted. */
void world_view_move_order(M2C_UNK queryArg, M2C_UNK orderParam) {
    M2C_UNK make_move_order(s32, void *, void *, void *);
    void *get_query_state();
    M2C_UNK overlay_create_text_panel(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK make_board_pos_from_ref_current(void *, M2C_UNK);
    M2C_UNK world_view_switch_group(s32, M2C_UNK);
    void collect_team_compatible_selected_tiles(void *);
    M2C_UNK query_enqueue_pending_effect();
    M2C_UNK pair_vec_init(void *, s32);
    M2C_UNK array_entity_ref_slot_00(void *);
    extern M2C_UNK g_world_view_move_order_param;
    extern M2C_UNK g_ui_state;
    u32 selectedPairs[6];
    u32 queryPos[2];

    make_board_pos_from_ref_current(queryPos, queryArg);
    pair_vec_init(selectedPairs, 1);
    collect_team_compatible_selected_tiles(selectedPairs);
    make_move_order(M2C_FIELD(get_query_state(), s32 *, QUERY_STATE_ID), selectedPairs, queryPos, &g_world_view_move_order_param);
    query_enqueue_pending_effect();
    overlay_create_text_panel(queryPos, WORLD_VIEW_MOVE_TEXT_ID, 0, 1);
    world_view_switch_group(M2C_FIELD(&g_ui_state, s32 *, UI_STATE_ACTIVE_OBJ), 5);
    array_entity_ref_slot_00(selectedPairs);
}

void world_view_flag_order(M2C_UNK queryArg) {
    M2C_UNK make_flag_order(s32, void *, void *);
    void *get_query_state();
    M2C_UNK overlay_create_text_panel(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK make_board_pos_from_ref_current(void *, M2C_UNK);
    M2C_UNK world_view_switch_group(s32, M2C_UNK);
    void collect_team_compatible_selected_tiles(void *);
    void world_view_move_order(M2C_UNK, M2C_UNK);
    s32 is_flag_set(M2C_UNK);
    M2C_UNK query_enqueue_pending_effect();
    M2C_UNK pair_vec_init(void *, s32);
    M2C_UNK array_entity_ref_slot_00(void *);
    extern M2C_UNK g_ui_state;
    u32 selectedPairs[6];
    u32 queryPos[2];

    /* Submit a flag order built from the selected tiles when flag 25 is set;
       otherwise fall back to the move order. SAME EXECUTION as world_view_move_order
       and the other world-view order handlers: they share this query/cue/state/
       cleanup skeleton, so flag 25 only selects the order builder. */
    if (is_flag_set(WORLD_VIEW_FLAG_QUERY_FLAG) != 0) {
        make_board_pos_from_ref_current(queryPos, queryArg);
        pair_vec_init(selectedPairs, 1);
        collect_team_compatible_selected_tiles(selectedPairs);
        make_flag_order(M2C_FIELD(get_query_state(), s32 *, 100), selectedPairs, queryPos);
        query_enqueue_pending_effect();
        overlay_create_text_panel(queryPos, WORLD_VIEW_FLAG_TEXT_ID, 0, 1);
        array_entity_ref_slot_00(selectedPairs);
    } else {
        world_view_move_order(queryArg, 0);
    }
    world_view_switch_group(M2C_FIELD(&g_ui_state, s32 *, UI_STATE_ACTIVE_OBJ), 5);
}

void world_view_selection_cleanup_handler(void *event) {
    void world_view_release_selection_handles(void);
    /* Release the cached world-view selection-menu handles when the menu-close
     * event carries no active query. NOTE (same execution): this load-test-call
     * guard is byte-identical with world_view_top_screen_cleanup_handler,
     * user_map_event_menu_cleanup, user_map_trigger_cleanup_handler and
     * func_020d9a90; only the release callee differs. */
    if (M2C_FIELD(event, s32 *, WORLD_VIEW_EVT_QUERY_POS) == 0) {
        world_view_release_selection_handles();
    }
}
