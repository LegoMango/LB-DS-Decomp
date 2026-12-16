/* 3 functions from 0x020D33D8 to 0x020D4258 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

s32 sim_dir_effect_ref_is_selectable(void *);
void *get_widget_anim(s32, s32);
s32 get_unit_icon_anim_id(u16, s32, s32);
s32 get_anim_x(void *, s32, s32);
s32 get_anim_y(void *, s32, s32);
s32 get_anim_width(void *, s32, s32);
s32 get_anim_height(void *, s32, s32);
void draw_tilemap_anim(void *, s16, s16, s32, s32, s32, s16, s16);
s32 user_list_set_selection_flag(void *, s32);
s32 user_list_clear_deep(void *);
s32 point2d_init(void *);
s32 user_list_add_message_lines(void *, s32, s32, void *, s32);
void *user_list_add_sprite_item(void *, s32, void *, u8);
s32 set_widget_text_id(void *, u16);
s32 build_game_player_card_name(void *, void *, s32);
s32 text_equals(void *, void *);
s32 callback_entry_create(void *, void *, s32);
s32 menu_add_category_text_row(void *, void *, s32, s32);
s32 text_append(void *, void *);
s32 world_view_refresh_item_widgets(void *, s32, void *);
s32 user_list_set_enabled(void *);
s32 user_list_set_disabled(void *);
s32 text_free(void *);
extern u8 g_ui_state[];
extern u8 g_game_state_root[];
extern s32 user_info_catalog_row_refresh;
struct FlagBits {
    u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
};
struct Vec2b {
    u8 x;
    u8 y;
};
struct Collection {
    s32 unk0;
    u8 *items;
    s32 count;
    u8 rest[12];
};

#pragma thumb on

/* Same execution as the original: this UI update rebuilds the two selection
 * collections from the query lists, redraws their changed widgets, and handles
 * the type==5 / type==7/11/16/12 selection modes. The remaining objdiff rows are
 * whole-function register/stack allocation: the target keeps arg0 in r4 and
 * places its six-word ID arrays at sp+228/252, while this build spills arg0 and
 * reserves ten-word arrays at sp+196/236 to preserve the 324-byte frame. */
void func_020d3acc(void *arg0, void *arg1)
{
  void get_query_state(void);
  void get_queried_team_ref(void);
  void *sim_dir_effect_get(void);
  s32 team_state_contains_kind(void *, void *);
  void magic_ref_list_init(void *, s32);
  void *magic_influence_find_or_current(void *);
  void pair_vector_push_back(void *, struct Vec2b);
  s32 magic_ref_list_contains(void *, void *);
  void magic_ref_list_clear(void *);
  void *get_unit_stats_entry(s32);
  s32 upgrade_influence_stat0_scale(void *);
  s32 upgrade_influence_stat1_scale(void *);
  s32 upgrade_influence_stat3_scale(void *);
  s32 upgrade_influence_get_info_field_28(void *);
  void func_020ecc74(void *);
  void *get_selectable_unit_at_queried_pos(void *);
  void *sim_entity_get_garrisoned_unit(void *, s32);
  register u8 *self asm("r4");
  u8 *list;
  struct Collection collB;
  struct Collection collA;
  s32 ids2[10];
  s32 ids1[10];
  s32 i, off;
  self = (u8 *)arg0;
  *(s32 *)(self + 916) = 0;
  get_query_state();
  get_queried_team_ref();
  if (!team_state_contains_kind(sim_dir_effect_get(), (u8 *)arg1 + 228)) return;
  {
  u8 *q;
  list = (u8 *)arg1 + 484;
  magic_ref_list_init(&collB, 1);
  magic_ref_list_init(&collA, 1);
  for (i = 0, off = 0; i < *(s32 *)(list + 8); i++, off += 2) {
    q = magic_influence_find_or_current(*(u8 **)(list + 4) + off);
    if (q) {
      switch (*(s32 *)(q + 8)) {
      case 0:
        if (!magic_influence_list_contains_tag(self, &collB, q)) pair_vector_push_back(&collB, *(struct Vec2b *)(*(u8 **)(list + 4) + off));
        break;
      case 1:
        pair_vector_push_back(&collA, *(struct Vec2b *)(*(u8 **)(list + 4) + off));
        break;
      }
    }
  }
  }
  {
  s32 changed = 0, j;
  u8 *q, *dst, *src, *ctx, *screen;
  s32 x, y, w, h, sx, mode, id;
  if (collB.count == *(s32 *)(self + 140)) {
    for (j = 0; j < collB.count; j++) if (!changed && !magic_ref_list_contains(self + 132, collB.items + j * 2)) changed = 1;
  } else changed = 1;
  if (changed) {
    magic_ref_list_clear(self + 132);
    for (j = 0, off = 0; j < collB.count; j++, off += 2) {
      q = magic_influence_find_or_current(collB.items + off);
      if (q) {
        id = *(u8 *)(get_unit_stats_entry(*(s32 *)(q + 28)) + 1) + 290;
        if (id != 1277 && j < 3) {
          ctx = *(u8 **)(g_ui_state + 116);
          screen = *(u8 **)(ctx + 108);
          dst = get_widget_anim(j + 342, 0);
          src = get_widget_anim(id, 0);
          mode = *(s32 *)(ctx + 216);
          x = get_anim_x(dst, 0, 0);
          y = get_anim_y(dst, 0, 0);
          w = get_anim_width(dst, 0, 0);
          h = get_anim_height(dst, 0, 0);
          sx = get_anim_x(src, 0, mode);
          draw_tilemap_anim(screen, x, y, w, h, mode, sx, get_anim_y(src, 0, mode));
          dst[15] = src[15];
          pair_vector_push_back(self + 132, *(struct Vec2b *)(collB.items + off));
        }
      }
    }
  }
  }
  {
  s32 changed = 0, j, kind;
  u8 *q, *dst, *src, *ctx, *screen;
  s32 x, y, w, h, sx, mode;
  if (collA.count == *(s32 *)(self + 164)) {
    for (j = 0; j < collA.count; j++) if (!changed && !magic_ref_list_contains(self + 156, collA.items + j * 2)) changed = 1;
  } else changed = 1;
  if (changed) {
    magic_ref_list_clear(self + 156);
    for (j = 0, off = 0; j < collA.count; j++, off += 2) {
      q = magic_influence_find_or_current(collA.items + off);
      if (q) {
        kind = 1277;
        if ((float)upgrade_influence_stat0_scale(q) > 1.0f) kind = 324;
        if ((float)upgrade_influence_stat1_scale(q) > 1.0f) kind = 321;
        if ((float)upgrade_influence_stat3_scale(q) > 1.0f) kind = 325;
        if ((float)upgrade_influence_get_info_field_28(q) > 1.0f) kind = 322;
        if (kind != 1277 && j < 2) {
          ctx = *(u8 **)(g_ui_state + 116);
          screen = *(u8 **)(ctx + 108);
          dst = get_widget_anim(340 + j, 0);
          src = get_widget_anim(kind, 0);
          mode = *(s32 *)(ctx + 216);
          x = get_anim_x(dst, 0, 0);
          y = get_anim_y(dst, 0, 0);
          w = get_anim_width(dst, 0, 0);
          h = get_anim_height(dst, 0, 0);
          sx = get_anim_x(src, 0, mode);
          draw_tilemap_anim(screen, x, y, w, h, mode, sx, get_anim_y(src, 0, mode));
          dst[15] = src[15];
          pair_vector_push_back(self + 156, *(struct Vec2b *)(collA.items + off));
        }
      }
    }
  }
  }
  user_list_set_enabled(self + 852);
  {
  s32 type;
  s32 changed2 = 0, j, n;
  u8 *list2, *dst, *src, *ctx, *screen, *q, *node, *unit;
  s32 x, y, w, h, sx, mode;
  type = *(u8 *)(*(u8 **)(*(u8 **)((u8 *)arg1 + 352) + 8) + 92);
  if (type == 5) {
    *(s32 *)(self + 916) = 1;
    list2 = (u8 *)arg1 + 252;
#pragma opt_strength_reduction off
    for (j = 0; j < 6; j++) {
      if (j < 4) {
        node = *(*(u8 ***)(*(u8 **)(self + 820) + j * 4));
        *(u16 *)(*(u8 **)(node + 4) + 36) = 352 - 1;
        q = *(u8 **)(node + 4);
        if (q) *q |= 4;
      } else {
        node = *(*(u8 ***)(*(u8 **)(self + 820) + j * 4));
        *(u16 *)(*(u8 **)(node + 4) + 36) = 352;
        q = *(u8 **)(node + 4);
        if (q) *q |= 4;
      }
    }
#pragma opt_strength_reduction on
    for (j = 0; j < 6; j++) ids2[j] = 551;
    {
    s32 a = 0, b = 4;
    for (j = 0, off = 0; j < *(s32 *)(list2 + 8); j++, off += 2) {
      if (j >= 6) break;
      unit = get_selectable_unit_at_queried_pos(*(u8 **)(list2 + 4) + off);
      if (!unit) break;
      unit = *(u8 **)(unit + 352);
      n = *(u8 *)(*(u8 **)(unit + 8) + 92) == 6 ? b++ : a++;
      ids2[n] = *(u16 *)(*(u8 **)(unit + 4) + 4);
      if (*(s32 *)(self + 104 + n * 4) != ids2[n]) {
        *(s32 *)(self + 104 + n * 4) = ids2[n];
        ctx = *(u8 **)(g_ui_state + 116);
        screen = *(u8 **)(ctx + 108);
        dst = get_widget_anim(345 + n, 0);
        src = get_widget_anim(get_unit_icon_anim_id(ids2[n], 1, 0), 0);
        mode = *(s32 *)(ctx + 200);
        x = get_anim_x(dst, 0, 0);
        y = get_anim_y(dst, 0, 0);
        w = get_anim_width(dst, 0, 0);
        h = get_anim_height(dst, 0, 0);
        sx = get_anim_x(src, 0, mode);
        draw_tilemap_anim(screen, x, y, w, h, mode, sx, get_anim_y(src, 0, mode));
        dst[15] = src[15];
      }
      node = *(*(u8 ***)(*(u8 **)(self + 820) + n * 4));
      *(u16 *)(*(u8 **)(node + 4) + 36) = 345 + n;
      q = *(u8 **)(node + 4);
      if (q) *q |= 4;
      *(s32 *)(self + 104 + n * 4) = ids2[n];
      *(s32 *)(self + 128) = 6;
    }
    }
    for (j = 0; j < 6; j++) if (ids2[j] == 551) *(s32 *)(self + 104 + j * 4) = 551;
  } else if (type == 7 || type == 11 || type == 16 || type == 12) {
    *(s32 *)(self + 916) = 2;
    user_list_set_disabled(self + 852);
    n = *(s32 *)((u8 *)arg1 + 516);
    for (j = 0; j < n; j++) ids1[j] = *(u16 *)(*(u8 **)(sim_entity_get_garrisoned_unit(arg1, j) + 4) + 4);
    if (n == *(s32 *)(self + 128)) {
      for (j = 0; j < n; j++) if (!changed2 && ids1[j] != *(s32 *)(self + 104 + j * 4)) changed2 = 1;
    } else changed2 = 1;
    if (changed2) {
      for (j = 0; j < n; j++) {
        *(s32 *)(self + 104 + j * 4) = ids1[j];
        ctx = *(u8 **)(g_ui_state + 116);
        screen = *(u8 **)(ctx + 108);
        dst = get_widget_anim(345 + j, 0);
        src = get_widget_anim(get_unit_icon_anim_id(ids1[j], 1, 0), 0);
        mode = *(s32 *)(ctx + 200);
        x = get_anim_x(dst, 0, 0);
        y = get_anim_y(dst, 0, 0);
        w = get_anim_width(dst, 0, 0);
        h = get_anim_height(dst, 0, 0);
        sx = get_anim_x(src, 0, mode);
        draw_tilemap_anim(screen, x, y, w, h, mode, sx, get_anim_y(src, 0, mode));
        dst[15] = src[15];
        node = *(*(u8 ***)(*(u8 **)(self + 820) + j * 4));
        *(u16 *)(*(u8 **)(node + 4) + 36) = 345 + j;
        q = *(u8 **)(node + 4);
        if (q) *q |= 4;
      }
      *(s32 *)(self + 128) = n;
    }
  } else {
    *(s32 *)(self + 128) = 0;
  }
  func_020ecc74(&collA);
  func_020ecc74(&collB);
  }
}
