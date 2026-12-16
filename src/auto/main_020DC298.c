/* 1 function from 0x020DC298 to 0x020DCD34 (main), found by ds-decomp. */
#include "common.h"

extern u8 data_02151344[];
extern void *gp_field_state[];
extern void *data_0214bb00[];
extern u32 data_021575b8;

#define WV_ACTION_FLAG(arg0) \
    ((((u32)*(u8 *)*(void **)((char *)(arg0) + 4) << 31) >> 31) != 0)
#define WV_ITEM_PRICE(entity) \
    (*(u16 *)((char *)*(void **)((char *)*(void **)((char *)(entity) + 4) + 8) + 94))
#define WV_PURCHASE_PREFIX(arg0, arg2) \
    u16 wv_price; \
    void *wv_team; \
    if (WV_ACTION_FLAG(arg0)) { \
        entity = world_view_find_action_entry(arg2, arg0); \
        wv_price = WV_ITEM_PRICE(entity); \
        entity = (void *)get_query_state(); \
        wv_team = get_other_team_state(get_queried_team_ref(entity)); \
        if (wv_price <= *(u32 *)((char *)wv_team + 144)) { \
            activate_ui_widget_slot((s32)(arg2), 64, 5, 1000); \
            hud_set_effect_state_for_event(get_hud_context(), 7); \
        } \
    } else

#pragma thumb on
/* SAME EXECUTION groups in func_020dc298:
 *   631-636 / 644 / 647 share the item-purchase/text path;
 *   637-642 share the event-9 purchase path;
 *   645 / 646 / 643 share one path, differing only in event 10 / 9 / 8;
 *   657/659/.../675 and 658/660/.../676 differ only in event 12 vs 13;
 *   677-707 share one path;
 *   606/610/611, 607/612, and 608/613 are grouped paths. */
s32 func_020dc298(void *arg0, int arg1, void *arg2, unsigned short arg3)
{
  s32 world_view_entity_group_allowed(void *, void *);
  s32 func_020dcd34(void *, void *);
  s32 selection_panel_cancel(s32);
  s32 selection_panel_acknowledge_confirm();
  s32 user_button_widget_handle_input(void *, u32, void *, s32);
  void *v_arg0 = arg0;
  int v_arg1 = arg1;
  void *v_arg2 = arg2;
  s32 flag = 1;
  s32 allowed = 0;
  s32 status;
  int i, j;
  struct {
    u8 text_arg[4];
    u32 arg3;
    u32 offset;
    u32 i;
    u32 result;
    Vec2b tile;
    u8 obj[60];
    u8 vec269[24];
    u8 vec268[24];
    u8 vec1[24];
    u8 vec2[24];
    u8 vec3[24];
  } s;
  void *entity;
  u32 id;
  u8 *p;
  void *q;
  s32 camera_mode_is_settled();
  void *world_view_switch_group(void *, s32);
  void *GetTextBuffer(void);
  s32 game_menu_event_create(s32, s32, s32, s32, s32);
  s32 AddText(void *, s32);
  void overlay_dispatch_dialog_event(s32);
  void pair_vec_init(void *, s32);
  void entity_ref_list_clear(void *);
  void collect_team_compatible_selected_tiles(void *);
  void array_entity_ref_slot_00(void *);
  s32 get_current_ref(void *);
  s32 same_unit_ref(void *, s32);
  void *get_selected_unit(void *);
  void pair_vec_copy_assign(void *, void *);
  void pair_vec_push(void *, Vec2b);
  s32 pos_list_is_empty(void *);
  s32 get_query_state(void);
  void make_ungarrison_order(void *, void *);
  void query_enqueue_pending_effect(void);
  void field_set_origin(void *, s32);
  void world_view_open_result_query_submenu(void *);
  void *world_view_find_action_entry(void *, void *);
  s32 world_view_find_action_widget_index(void *, void *);
  void activate_ui_widget_slot(s32, s32, s32, s32);
  void *get_hud_context(void);
  void hud_set_effect_state_for_event(void *, s32);
  void *find_item_by_id(void *, void *);
  void overlay_begin_query_for_state(s32);
  void world_view_exit_to_field_menu(void);
  s32 user_action_query_init(void *);
  s32 unit_action_bind_event_handler(void *, s32);
  void user_action_query_invoke_callback(void *);
  s32 func_020aa774(void *);
  void make_retire_order(void *, void *);
  void make_stop_order(void *, void *);
  void selection_remove_unit(void *);
  u8 *get_queried_team_ref(void *);
  void *get_other_team_state(void *);
  s32 sim_unit_has_magic_command_category(void *);
  void create_build_category_order(void *, s32, s32);
  s32 ai_team_count_units_in_category(void *, s32, s32, s32);
  s32 inventory_free_slots(void *);
  s32 inventory_free_stack_space(void *);

  s.arg3 = arg3;
  s.result = 0;
  if (camera_mode_is_settled() == 0)
    goto done;
  if (*((u8 *)v_arg2 + 556) != 0)
    goto done;
  p = *((u8 **)((char *)v_arg2 + 28));
  if (p && (((((u32)*p << 30) >> 31) ^ data_02151344[0]) != 0)) allowed = 1;
  if (allowed) flag = 0;
done:
  if (flag)
    return 0;

  status = user_button_widget_handle_input(v_arg0, v_arg1, v_arg2, s.arg3);
  if (status == 1)
  {
    selection_panel_cancel(0);
    q = *((void **)((char *)v_arg0 + 4));
    id = (q != 0) ? (u32)*((u16 *)((char *)q + 2)) : 65535u;
    if (id == 65535u)
      return 0;
    if (world_view_entity_group_allowed(v_arg2, v_arg0) == 0)
      return 1;
    switch (id) {
    case 14: case 561:
      selection_panel_acknowledge_confirm(); s.result = 1; break;
    case 603:
      field_set_origin(*(void **)gp_field_state, (s32)((char *)v_arg2 + 540));
      s.result = 1; break;
    case 604:
      world_view_open_result_query_submenu(v_arg2); s.result = 1; break;
    case 605: case 609:
      field_set_origin(*(void **)gp_field_state, (s32)((char *)v_arg2 + 492));
      **(u8 **)((char *)*(void **)((char *)v_arg2 + 484) + 4) |= 2;
      s.result = 1; break;
    case 606: case 610: case 611:
      world_view_switch_group(v_arg2, 0);
      q = GetTextBuffer();
      AddText(q, game_menu_event_create(0, 9, 20, 20, 31));
      break;
    case 607: case 612:
      world_view_switch_group(v_arg2, 3);
      q = GetTextBuffer();
      AddText(q, game_menu_event_create(3, 9, 20, 20, 31));
      break;
    case 608: case 613:
      world_view_switch_group(v_arg2, 1);
      q = GetTextBuffer();
      AddText(q, game_menu_event_create(1, 9, 20, 20, 31));
      break;
    case 619:
      world_view_switch_group(v_arg2, 2);
      q = GetTextBuffer();
      AddText(q, game_menu_event_create(2, 9, 20, 20, 31));
      break;
    case 614:
      overlay_dispatch_dialog_event(1);
      world_view_switch_group(v_arg2, 5);
      q = GetTextBuffer();
      AddText(q, game_menu_event_create(5, 0, 20, 20, 31));
      break;
    case 620:
      overlay_dispatch_dialog_event(2);
      world_view_switch_group(v_arg2, 5);
      q = GetTextBuffer();
      AddText(q, game_menu_event_create(5, 3, 20, 20, 31));
      break;
    case 621:
      overlay_dispatch_dialog_event(3);
      world_view_switch_group(v_arg2, 5);
      q = GetTextBuffer();
      AddText(q, game_menu_event_create(5, 4, 20, 20, 31));
      break;
    case 618:
      overlay_dispatch_dialog_event(4);
      world_view_switch_group(v_arg2, 5);
      q = GetTextBuffer();
      AddText(q, game_menu_event_create(5, 1, 20, 20, 31));
      break;
    case 622:
      overlay_dispatch_dialog_event(5);
      world_view_switch_group(v_arg2, 5);
      q = GetTextBuffer();
      AddText(q, game_menu_event_create(5, 6, 20, 20, 31));
      break;
    case 623:
      overlay_dispatch_dialog_event(6);
      world_view_switch_group(v_arg2, 5);
      q = GetTextBuffer();
      AddText(q, game_menu_event_create(5, 2, 20, 20, 31));
      break;
    case 615:
      world_view_switch_group(v_arg2, 5);
      q = GetTextBuffer();
      AddText(q, game_menu_event_create(3, 9, 20, 20, 31));
      break;
    case 624: {
      Vec2b entity_ref;
      int different;
      q = GetTextBuffer();
      AddText(q, game_menu_event_create(5, 5, 20, 20, 31));
      pair_vec_init(s.vec1, 1);
      entity_ref_list_clear(s.vec1);
      collect_team_compatible_selected_tiles(s.vec1);
      pair_vec_init(s.vec2, 1);
      entity_ref_list_clear(s.vec2);
      pair_vec_init(s.vec3, 1);
      entity_ref_list_clear(s.vec3);
      for (s.i = 0; s.i < *(s32 *)(s.vec1 + 8); s.i++) {
        s.tile = *(Vec2b *)(*(u8 **)(s.vec1 + 4) + s.i * 2);
        different = !same_unit_ref(&s.tile, get_current_ref(&s.tile));
        if (different) {
          entity = get_selected_unit(&s.tile);
          if (entity) {
            pair_vec_copy_assign(s.vec3, (char *)entity + 252);
            for (j = 0; j < *(s32 *)(s.vec3 + 8); j++) {
              entity_ref = *(Vec2b *)(*(u8 **)(s.vec3 + 4) + j * 2);
              pair_vec_push(s.vec2, entity_ref);
            }
          }
        }
      }
      if (!pos_list_is_empty(s.vec2)) {
        entity = (void *)get_query_state();
        make_ungarrison_order(*(void **)((char *)entity + 100), s.vec2);
        query_enqueue_pending_effect();
        world_view_switch_group(v_arg2, 5);
      }
      array_entity_ref_slot_00(s.vec3);
      array_entity_ref_slot_00(s.vec2);
      array_entity_ref_slot_00(s.vec1);
      break;
    }
    case 616:
      pair_vec_init(s.vec268, 1);
      collect_team_compatible_selected_tiles(s.vec268);
      entity = (void *)get_query_state();
      make_retire_order(*(void **)((char *)entity + 100), s.vec268);
      query_enqueue_pending_effect();
      world_view_switch_group(v_arg2, 5);
      q = GetTextBuffer();
      AddText(q, game_menu_event_create(5, 7, 20, 20, 31));
      array_entity_ref_slot_00(s.vec268);
      break;
    case 617: {
      void *unit;
      void *query;
      int ordered = 0;
      q = GetTextBuffer();
      AddText(q, game_menu_event_create(5, 8, 20, 20, 31));
      pair_vec_init(s.vec269, 1);
      collect_team_compatible_selected_tiles(s.vec269);
      unit = 0;
      if (*(s32 *)(s.vec269 + 8) == 1) {
        unit = get_selected_unit(*(Vec2b **)(s.vec269 + 4));
        if (unit && *(u8 *)((char *)unit + 558) == 100) {
          selection_remove_unit((char *)unit + 220);
          entity_ref_list_clear(s.vec269);
          pair_vec_push(s.vec269, *(Vec2b *)((char *)unit + SIM_ENT_TILE_POS));
          query = (void *)get_query_state();
          make_stop_order(*(void **)((char *)query + 100), s.vec269);
          query_enqueue_pending_effect();
          ordered = 1;
        }
      }
      if (!ordered && unit && sim_unit_has_magic_command_category(unit)
          && *(s32 *)((char *)unit + SIM_ENT_UNIT_ARRAY_COUNT) > 0) {
        query = (void *)get_query_state();
        create_build_category_order(*(void **)((char *)query + 100),
                                    (s32)unit + 220, -1);
        query_enqueue_pending_effect();
        ordered = 1;
      }
      if (ordered) {
        world_view_switch_group(v_arg2, 5);
        array_entity_ref_slot_00(s.vec269);
      }
      break;
    }
    case 631: case 632: case 633: case 634: case 635:
    case 636: case 644: case 647: {
      WV_PURCHASE_PREFIX(v_arg0, v_arg2) {
        i = world_view_find_action_widget_index(v_arg2, v_arg0);
        if (i >= 0) {
          q = GetTextBuffer();
          AddText(q, game_menu_event_create(5, 9, i, 20, 31));
          entity = world_view_find_action_entry(v_arg2, v_arg0);
          data_0214bb00[0] = *(void **)((char *)entity + 4);
          overlay_dispatch_dialog_event(7);
          world_view_switch_group(v_arg2, 5);
        }
      }
      break;
    }
    case 637: case 638: case 639: case 640: case 641:
    case 642: {
      WV_PURCHASE_PREFIX(v_arg0, v_arg2) {
        entity = world_view_find_action_entry(v_arg2, v_arg0);
        data_0214bb00[0] = *(void **)((char *)entity + 4);
        overlay_dispatch_dialog_event(9);
        world_view_switch_group(v_arg2, 5);
      }
      break;
    }
    case 645: {
      WV_PURCHASE_PREFIX(v_arg0, v_arg2) {
        entity = world_view_find_action_entry(v_arg2, v_arg0);
        data_0214bb00[0] = *(void **)((char *)entity + 4);
        overlay_dispatch_dialog_event(10);
        world_view_switch_group(v_arg2, 5);
      }
      break;
    }
    case 646: {
      WV_PURCHASE_PREFIX(v_arg0, v_arg2) {
        entity = world_view_find_action_entry(v_arg2, v_arg0);
        data_0214bb00[0] = *(void **)((char *)entity + 4);
        overlay_dispatch_dialog_event(9);
        world_view_switch_group(v_arg2, 5);
      }
      break;
    }
    case 643: {
      WV_PURCHASE_PREFIX(v_arg0, v_arg2) {
        entity = world_view_find_action_entry(v_arg2, v_arg0);
        data_0214bb00[0] = *(void **)((char *)entity + 4);
        overlay_dispatch_dialog_event(8);
        world_view_switch_group(v_arg2, 5);
      }
      break;
    }
    case 648: case 649: case 650: case 651: case 652:
    case 653: case 654: case 655: case 656: {
      u16 price;
      void *team;
      if (WV_ACTION_FLAG(v_arg0)) {
        entity = world_view_find_action_entry(v_arg2, v_arg0);
        price = WV_ITEM_PRICE(entity);
        entity = (void *)get_query_state();
        team = get_other_team_state(get_queried_team_ref(entity));
        if (price <= *(u32 *)((char *)team + 144)) {
          activate_ui_widget_slot((s32)v_arg2, 64, 5, 1000);
          hud_set_effect_state_for_event(get_hud_context(), 7);
        }
        break;
      }
      entity = world_view_find_action_entry(v_arg2, v_arg0);
      price = WV_ITEM_PRICE(entity);
      entity = (void *)get_query_state();
      team = get_other_team_state(get_queried_team_ref(entity));
      switch (id - 648) {
      case 0:
        if (ai_team_count_units_in_category(team, 0, 0, 0) > 0
            && price <= *(u32 *)((char *)team + 144)) {
          activate_ui_widget_slot((s32)v_arg2, 64, 5, 1000);
          hud_set_effect_state_for_event(get_hud_context(), 7);
        }
        break;
      case 1: case 2: case 3: case 4:
        if (inventory_free_slots(team) >= 1)
          activate_ui_widget_slot((s32)v_arg2, 65, 5, 1000);
        if (price <= *(u32 *)((char *)team + 144)) {
          activate_ui_widget_slot((s32)v_arg2, 64, 5, 1000);
          hud_set_effect_state_for_event(get_hud_context(), 7);
        }
        break;
      case 5: case 6: case 7: case 8:
        if (inventory_free_stack_space(team) >= 1)
          activate_ui_widget_slot((s32)v_arg2, 66, 5, 1000);
        if (price <= *(u32 *)((char *)team + 144)) {
          activate_ui_widget_slot((s32)v_arg2, 64, 5, 1000);
          hud_set_effect_state_for_event(get_hud_context(), 7);
        }
        break;
      }
      entity = world_view_find_action_entry(v_arg2, v_arg0);
      data_0214bb00[0] = *(void **)((char *)entity + 4);
      i = world_view_find_action_widget_index(v_arg2, v_arg0);
      if (i >= 0) {
        q = GetTextBuffer();
        AddText(q, game_menu_event_create(5, 9, i, 20, 31));
      }
      overlay_dispatch_dialog_event(11);
      world_view_switch_group(v_arg2, 5);
      break;
    }
    case 657: case 659: case 661: case 663: case 665:
    case 667: case 669: case 671: case 673: case 675: {
      WV_PURCHASE_PREFIX(v_arg0, v_arg2) {
        entity = find_item_by_id((char *)v_arg2 + 236, v_arg0);
        data_0214bb00[0] = *(void **)((char *)entity + 4);
        overlay_dispatch_dialog_event(12);
        world_view_switch_group(v_arg2, 5);
      }
      break;
    }
    case 658: case 660: case 662: case 664: case 666:
    case 668: case 670: case 672: case 674: case 676: {
      WV_PURCHASE_PREFIX(v_arg0, v_arg2) {
        entity = find_item_by_id((char *)v_arg2 + 236, v_arg0);
        data_0214bb00[0] = *(void **)((char *)entity + 4);
        overlay_dispatch_dialog_event(13);
        world_view_switch_group(v_arg2, 5);
      }
      break;
    }
    case 677: case 678: case 679: case 680: case 681:
    case 682: case 683: case 684: case 685: case 686:
    case 687: case 688: case 689: case 690: case 691:
    case 692: case 693: case 694: case 695: case 696:
    case 697: case 698: case 699: case 700: case 701:
    case 702: case 703: case 704: case 705: case 706:
    case 707: {
      WV_PURCHASE_PREFIX(v_arg0, v_arg2) {
        entity = find_item_by_id((char *)v_arg2 + 284, v_arg0);
        data_021575b8 = **(u8 **)((char *)entity + 4);
        overlay_dispatch_dialog_event(15);
        world_view_switch_group(v_arg2, 5);
      }
      break;
    }
    case 625: overlay_begin_query_for_state(1); break;
    case 626: overlay_begin_query_for_state(0); break;
    case 627: world_view_exit_to_field_menu(); break;
    case 628:
      user_action_query_init(s.obj);
      if (unit_action_bind_event_handler(s.obj, 5)) overlay_dispatch_dialog_event(0);
      user_action_query_invoke_callback(s.obj);
      func_020aa774(s.obj);
      break;
    default: break;
    }
    return s.result;
  }
  if (status == 3) {
    func_020dcd34(v_arg2, v_arg0);
    s.result = 1;
  }
  return s.result;
}
