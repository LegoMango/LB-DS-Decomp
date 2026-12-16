/* 2 functions from 0x020D0CF8 to 0x020D1744 (main), found by ds-decomp. */
#include "common.h"

extern u8 g_selected_board_pos[3];
extern u8 g_ui_state[128];
extern u32 g_game_state_root;
extern u8 data_0214e944[];


#pragma thumb on
s32 magic_menu_setup(void *, u32, u32, u32);
void user_list_set_enabled(void *);
void user_list_set_disabled(void *);
void magic_ref_list_clear(void *);
s32 *get_selected_unit(void *);
void set_widget_text_id(void *, u32);
void user_store_catalog_preview_update(void *, void *);
s32 entity_is_flagged(void *);
void *get_widget_anim(s32, s32);
s32 get_unit_icon_anim_id(s32, s32, s32);
s32 get_anim_x(void *, s32, s32);
s32 get_anim_y(void *, s32, s32);
s32 get_anim_width(void *, s32, s32);
s32 get_anim_height(void *, s32, s32);
void draw_tilemap_anim(void *, s32, s32, s32, s32, s32, s32, s32);
void *getInputFlags(void);
void text_format(void *, void *, s32);
void set_widget_text(void *, void *);
s32 magic_menu_setup(void *, u32, u32, u32);
void set_widget_text_id(void *, u32);
void user_store_catalog_preview_update(void *, void *);
void *get_widget_anim(s32, s32);
s32 get_unit_icon_anim_id(s32, s32, s32);
s32 get_anim_x(void *, s32, s32);
s32 get_anim_y(void *, s32, s32);
s32 get_anim_width(void *, s32, s32);
s32 get_anim_height(void *, s32, s32);
void draw_tilemap_anim(void *, s32, s32, s32, s32, s32, s32, s32);
void text_format(void *, void *, s32);
void set_widget_text(void *, void *);
void *catalog_unit_by_id(s32);
void magic_menu_refresh(void *arg0, u32 a, u32 b, u32 c)
{
  u8 t0[12];
  u8 t1[8];
  u8 buf[12];
  u8 *self;
  volatile u32 scene;
  u32 ctx;
  s32 mode;
  s32 *item;
  s32 *entry;
  s32 *out;
  s32 *in;
  s32 *g;
  u32 i;
  u32 j;
  s32 x;
  unsigned long y;
  s32 w;
  s32 h;
  s32 sx;
  s32 sy;
  s32 screen;
  s32 *cnt;
  self = arg0;
  if (magic_menu_setup(arg0, a, b, c)) {
    user_list_set_enabled(self+588);
    item = *(s32**)(self+924);
    *(*(u8**)((u8*)item+4)) &= ~2;
    return;
  }
  item = *(s32**)(self+924);
  *(*(u8**)((u8*)item+4)) |= 2;
  user_list_set_disabled(self+588);
  magic_ref_list_clear(self+108);
  magic_ref_list_clear(self+132);
  *(s32*)(self+100) = 0;
  *(s32*)(self+72) = 0;
  buf[0] = g_selected_board_pos[0];
  buf[1] = g_selected_board_pos[1];
  item = get_selected_unit(buf);
  if (!item) goto end;
  entry = *(s32**)((u8*)item+352);
  switch (*(s32*)(self+944)) {
  case 1: set_widget_text_id(*(void**)(self+932), 101); break;
  case 2: set_widget_text_id(*(void**)(self+932), 102); break;
  case 0: set_widget_text_id(*(void**)(self+932), 100); break;
  }
  item = *(s32**)(self+932);
  *(*(u8**)((u8*)item+4)) &= ~2;
  scene = *(u32*)(g_ui_state+112);
  ctx = *(u32*)(g_ui_state+116);
  user_store_catalog_preview_update(arg0, entry);
  mode = *(s32*)(self+944);
  if (!mode) {
    for (j=0; j<2; j++) {
      g = (s32*)(scene+332);
      if (j) g = (s32*)((u8*)g+48);
      for (i=0; i<(u8)*(u32*)((u8*)g+20); i++) {
        cnt = (s32*)(self+72);
        entry = (*(s32**)((u8*)g+16))[(u8)i];
        if (!entry || !entry[0] || *(u8*)((u8*)g+1) || !entry[1]) continue;
        if (entity_is_flagged(entry[0])) continue;
        if (*(s32*)(self+72) >= 12) break;
        item = entry[1];
        screen = *(s32*)(ctx+108);
        out = (s32*)get_widget_anim(*(s32*)(self+72)+328, 0);
        in = (s32*)get_widget_anim(get_unit_icon_anim_id(*(u16*)(*(s32*)((u8*)item+4)+4), 0, 0), 0);
        mode = *(s32*)(g_game_state_root+164);
        x = get_anim_x(out, 0, 0);
        y = get_anim_y(out, 0, 0);
        w = get_anim_width(out, 0, 0);
        h = get_anim_height(out, 0, 0);
        sx = get_anim_x(in, 0, mode);
        sy = get_anim_y(in, 0, mode);
        draw_tilemap_anim((void*)screen, (s16)x, (s16)y, w, h, mode, (s16)sx, (s16)sy);
        ((u8*)out)[15] = ((u8*)in)[15];
        entry = (*(s32**)((u8*)self+652))[(u8)*(s32*)(self+72)];
        if (entry && entry[0]) {
          text_format(t0+2, data_0214e944, ((u8*)getInputFlags())[19] ? 1 : *(u16*)(*(void**)((u8*)item+8)+94));
          set_widget_text(entry[0], t0+2);
        }
        (*cnt)++;
      }
    }
  } else if (mode == 1) {
    g = (s32*)(scene+284);
    for (i=0; i<(u8)*(u32*)((u8*)g+20); i++) {
      cnt = (s32*)(self+72);
      entry = (*(s32**)((u8*)g+16))[(u8)i];
      if (!entry || !entry[0]) continue;
      if (entity_is_flagged(entry[0])) continue;
      item = entry[1];
      screen = *(s32*)(ctx+108);
      out = (s32*)get_widget_anim(*(s32*)(self+72)+328, 0);
      in = (s32*)get_widget_anim((s32)(data_0214e944+((u8*)item)[1]), 0);
      mode = *(s32*)(g_game_state_root+156);
      x = get_anim_x(out, 0, 0);
      y = get_anim_y(out, 0, 0);
      w = get_anim_width(out, 0, 0);
      h = get_anim_height(out, 0, 0);
        sx = get_anim_x(in, 0, mode);
        sy = get_anim_y(in, 0, mode);
        draw_tilemap_anim((void*)screen, (s16)x, (s16)y, w, h, mode, (s16)sx, (s16)sy);
        entry = (*(s32**)((u8*)self+652))[(u8)*(s32*)(self+72)];
        ((u8*)out)[15] = ((u8*)in)[15];
        if (entry && entry[0]) {
          text_format(t1, data_0214e944, *(s32*)((u8*)item+12));
          set_widget_text(entry[0], t1);
        }
        (*cnt)++;
      }
    } else if (mode == 2) {
      scene = scene+236;
      for (i=0; i<(u8)*(u32*)(scene+20); i++) {
        cnt = (s32*)(self+72);
        entry = (*(s32**)(scene+16))[(u8)i];
        if (!entry || !entry[0]) continue;
        if (entity_is_flagged(entry[0])) continue;
        item = entry[1];
        screen = *(s32*)(ctx+108);
        out = (s32*)get_widget_anim(*(s32*)(self+72)+328, 0);
        in = (s32*)get_widget_anim(get_unit_icon_anim_id(*(u16*)(*(s32*)((u8*)item+4)+4), 1, 1), 0);
        mode = *(s32*)(g_game_state_root+164);
        x = get_anim_x(out, 0, 0);
        y = get_anim_y(out, 0, 0);
        w = get_anim_width(out, 0, 0);
        h = get_anim_height(out, 0, 0);
        sx = get_anim_x(in, 0, mode);
        sy = get_anim_y(in, 0, mode);
        draw_tilemap_anim((void*)screen, (s16)x, (s16)y, w, h, mode, (s16)sx, (s16)sy);
        ((u8*)out)[15] = ((u8*)in)[15];
        mode = (s32)catalog_unit_by_id(*(u16*)(*(s32*)((u8*)item+4)+4)+1);
        entry = (*(s32**)((u8*)self+652))[(u8)*(s32*)(self+72)];
        if (entry && entry[0]) {
          text_format(buf+2, data_0214e944, ((u8*)getInputFlags())[19] ? 1 : *(u16*)(*(void**)((u8*)mode+8)+94));
          set_widget_text(entry[0], buf+2);
        }
        (*cnt)++;
      }
    }
  end:
    user_list_set_disabled(self+684);
    user_list_set_disabled(self+732);
    user_list_set_disabled(self+780);
    user_list_set_disabled(self+876);
}
extern u32 g_ui_effect_file_tag;
#pragma opt_strength_reduction off
/* Rebuild the battle-command magic sub-menu: draw up to MAGIC_LIST_MAX_ICONS
 * spell icons in a row and lay out the mode-labelled buttons beneath them,
 * returning 0 when the list is empty or nothing was drawn. Same execution
 * pattern as user_info_tab_refresh and the magic_influence_list_contains_tag family of mode-driven menu
 * update routines (mode switches plus the trailing rect-placement loop). */
s32 magic_menu_setup(void *menu, u32 unused0, u32 unused1, u32 unused2) {
    register u8 *self = menu;
    u8 *entry;
    u8 rect[8];
    u32 icons[9];
    s32 count;
    register int i;
    u8 group = 0;
    u8 *out_anim, *in_anim;
    u32 tint;
    s32 out_x, out_y, out_w, out_h, in_x, in_y;
    u32 mode;
    u32 scene, manager;
    unsigned j;
    u32 screen;
    if (!*(u8 **)(self + 104))
        return 0;
    manager = *(u32 *)(g_ui_state + 112);
    scene = *(u32 *)(g_ui_state + 116);
    set_widget_text_id(*(void **)(self + 932), *(u16 *)(*(u8 **)(*(u8 **)(self + 104) + 4) + 6));
    count = 0;
    mode = *(*(u8 **)(*(u8 **)(self + 104) + 8) + 92);
    switch (mode) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
    case 8: case 9: case 10: case 13: case 14: case 15:
        break;
    case 7: case 11: case 12: case 16:
        gfx_list_init(icons, &g_ui_effect_file_tag, 719, 1);
        magic_menu_build_icon_list(manager, icons, *(void **)(self + 104));
        j = 0;
        if (j < icons[2])
            do {
                if (count >= MAGIC_LIST_MAX_ICONS)
                    break;
                entry = ((u8 **)icons[1])[j];
                screen = *(u32 *)(scene + 108);
                out_anim = (u8 *)func_020e3e08(count + MAGIC_ICON_ANIM_BASE, 0);
                in_anim = (u8 *)func_020e3e08(get_unit_icon_anim_id(*(u16 *)(*(u8 **)(entry + 4) + 4), 1, 0), 0);
                tint = *(u32 *)(g_game_state_root + 164);
                out_x = func_020332e8(out_anim, 0, 0);
                out_y = func_0203323c(out_anim, 0, 0);
                out_w = func_02033020(out_anim, 0, 0);
                out_h = func_02033138(out_anim, 0, 0);
                in_x = func_020332e8(in_anim, 0, tint);
                in_y = func_0203323c(in_anim, 0, tint);
                draw_tilemap_anim(screen, (s16)out_x, (s16)out_y, out_w, out_h, tint, (s16)in_x, (s16)in_y);
                out_anim[15] = in_anim[15];
                count++;
                j++;
            } while (j < icons[2]);
        if (!count) {
            ptr_array_slot_00(icons);
            return 0;
        }
        ptr_array_slot_00(icons);
        break;
    }
    *(u8 *)(*(u8 **)(*(u8 **)(self + 924) + 4) + 30) = 1;
    user_list_set_selection_flag(*(void **)(self + 924), 0);
    user_list_clear_deep(*(void **)(self + 924));
    **(u8 **)(*(u8 **)(self + 924) + 4) &= ~2;
    point2d_init(rect);
    group = 0;
    mode = *(*(u8 **)(*(u8 **)(self + 104) + 8) + 92);
    switch (mode) {
    case 7:
        *(u16 *)(rect + 4) = 8;
        *(u16 *)(rect + 6) = group;
        user_list_add_message_lines(*(void **)(self + 924), 117, group, rect, group);
        group = (u8) * (u32 *)(*(u8 **)(self + 924) + 36);
        break;
    case 8:
        *(u16 *)(rect + 4) = 8;
        *(u16 *)(rect + 6) = group;
        user_list_add_message_lines(*(void **)(self + 924), 121, group, rect, group);
        group = (u8) * (u32 *)(*(u8 **)(self + 924) + 36);
        break;
    case 9:
        *(u16 *)(rect + 4) = 8;
        *(u16 *)(rect + 6) = group;
        user_list_add_message_lines(*(void **)(self + 924), 122, group, rect, group);
        group = (u8) * (u32 *)(*(u8 **)(self + 924) + 36);
        break;
    case 10:
        *(u16 *)(rect + 4) = 8;
        *(u16 *)(rect + 6) = group;
        user_list_add_message_lines(*(void **)(self + 924), 114, group, rect, group);
        group = (u8) * (u32 *)(*(u8 **)(self + 924) + 36);
        *(u16 *)(rect + 4) = 32;
        *(u16 *)(rect + 6) = 8;
        user_list_add_message_lines(*(void **)(self + 924), 115, 0, rect, group);
        *(u16 *)(rect + 4) = 8;
        *(u16 *)(rect + 6) = 0;
        entry = (u8 *)user_list_add_sprite_item(*(void **)(self + 924), 0, rect, group);
        *(u16 *)(*(u8 **)(entry + 4) + 24) = 355;
        if (*(u8 **)(entry + 4))
            **(u8 **)(entry + 4) |= 4;
        group = (u8) * (u32 *)(*(u8 **)(self + 924) + 36);
        *(u16 *)(rect + 4) = 32;
        *(u16 *)(rect + 6) = 16;
        user_list_add_message_lines(*(void **)(self + 924), 116, 0, rect, group);
        *(u16 *)(rect + 4) = 8;
        *(u16 *)(rect + 6) = 8;
        entry = (u8 *)user_list_add_sprite_item(*(void **)(self + 924), 0, rect, group);
        *(u16 *)(*(u8 **)(entry + 4) + 24) = 354;
        if (*(u8 **)(entry + 4))
            **(u8 **)(entry + 4) |= 4;
        group = (u8) * (u32 *)(*(u8 **)(self + 924) + 36);
        break;
    case 11:
        *(u16 *)(rect + 4) = 8;
        *(u16 *)(rect + 6) = group;
        user_list_add_message_lines(*(void **)(self + 924), 119, group, rect, group);
        group = (u8) * (u32 *)(*(u8 **)(self + 924) + 36);
        break;
    case 12:
        *(u16 *)(rect + 4) = 8;
        *(u16 *)(rect + 6) = group;
        user_list_add_message_lines(*(void **)(self + 924), 123, group, rect, group);
        group = (u8) * (u32 *)(*(u8 **)(self + 924) + 36);
        break;
    case 13: case 14: case 15:
        *(u16 *)(rect + 4) = 8;
        *(u16 *)(rect + 6) = group;
        user_list_add_message_lines(*(void **)(self + 924), 126, group, rect, group);
        group = (u8) * (u32 *)(*(u8 **)(self + 924) + 36);
        if (*(*(u8 **)(*(u8 **)(self + 104) + 8) + 92) != 15) {
            *(u16 *)(rect + 4) = 8;
            *(u16 *)(rect + 6) = 0;
            user_list_add_message_lines(*(void **)(self + 924), 127, 0, rect, group);
            group = (u8) * (u32 *)(*(u8 **)(self + 924) + 36);
        }
        break;
    case 16:
        *(u16 *)(rect + 4) = 8;
        *(u16 *)(rect + 6) = group;
        user_list_add_message_lines(*(void **)(self + 924), 125, group, rect, group);
        group = (u8) * (u32 *)(*(u8 **)(self + 924) + 36);
        break;
    case 17:
        *(u16 *)(rect + 4) = 8;
        *(u16 *)(rect + 6) = group;
        user_list_add_message_lines(*(void **)(self + 924), 129, group, rect, group);
        group = (u8) * (u32 *)(*(u8 **)(self + 924) + 36);
        break;
    case 19:
        *(u16 *)(rect + 4) = 8;
        *(u16 *)(rect + 6) = group;
        user_list_add_message_lines(*(void **)(self + 924), 128, group, rect, group);
        group = (u8) * (u32 *)(*(u8 **)(self + 924) + 36);
        break;
    default:
        break;
    }
    switch (*(*(u8 **)(*(u8 **)(self + 104) + 8) + 92)) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
    case 8: case 9: case 10: case 13: case 14: case 15:
        break;
    case 7: case 11: case 12: case 16:
        for (i = 0; i < count; i++) {
            s32 bias = (u32)i >> 31;
            u16 width = (i % 2) == 0 ? 8 : 40;
            *(u16 *)(rect + 4) = width;
            *(u16 *)(rect + 6) = ((i + bias) >> 1) * 16;
            entry = (u8 *)user_list_add_sprite_item(*(void **)(self + 924), 0, rect, group);
            *(u16 *)(*(u8 **)(entry + 4) + 24) = i + MAGIC_ICON_ANIM_BASE;
            if (*(u8 **)(entry + 4))
                **(u8 **)(entry + 4) |= 4;
            if ((i + 1) % 2 == 0)
                group = (u8) * (u32 *)(*(u8 **)(self + 924) + 36);
        }
        break;
    }
    user_store_catalog_preview_update(self, *(void **)(self + 104));
    return 1;
}
