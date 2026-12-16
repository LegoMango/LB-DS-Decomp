/* 3 functions from 0x020D33D8 to 0x020D4258 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

s32 sim_dir_effect_ref_is_selectable(void *);
s32 get_widget_anim(s32, s32);
s32 get_unit_icon_anim_id(u16, s32, s32);
s32 get_anim_x(void *, s32, s32);
s32 get_anim_y(void *, s32, s32);
s32 get_anim_width(void *, s32, s32);
s32 get_anim_height(void *, s32, s32);
s32 draw_tilemap_anim(s32, s16, s16, s32, s32, s32, s32, s32);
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
/* Refresh the user info tab for a single selected unit: draw the unit's ability
 * icons in the selectable modes, fill the tab's user-list panel with the mode's
 * label rows and one sprite item per icon, then update the player-card name
 * preview row. NOTE (same execution): the info-tab twin of
 * user_store_catalog_preview_update (store tab) — same name-change detection and
 * deferred category-row setup; its mode dispatch and rect-placement loop share
 * the pattern of magic_menu_setup, func_020d3a94, func_020d1244, func_020d27bc
 * and objectives_widget_populate (only the owning widget and label ids differ). */
void user_info_tab_refresh(void *screen, void *unit) {
register u8 *self = screen;
u8 *entry, *inAnim, *effect, *unitInfo;
void *cardItem;
s32 active, valid;
void *effectList;
unsigned int effectIndex;
void *scene;
void *manager;
u8 cardName[12];
u8 rect[8];
int iconCount, i, iconIndex;
u8 group = 0;
u8 tmpGroup;
s32 screenX, tint, outX, outY, outW, outH, inX, inY, nameChanged;
void *gameState;
cardItem = *(void **)((u8 *)unit + USER_TAB_UNIT_INFO);
manager = *(void **)(g_ui_state + UI_STATE_ACTIVE_OBJ);
scene = *(void **)(g_ui_state + UI_STATE_ANIM_OBJ);
active = 0;
{
s32 mode;
mode = *(u8 *)((u8 *)*(void **)((u8 *)cardItem + 8) + 92);
switch (mode) {
case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
case 16: case 17: case 18: case 19: valid = 1; break;
default: valid = 0; break;
}
}
if (valid && sim_dir_effect_ref_is_selectable((u8 *)unit + 228) != 0) active = 1;
if (active) {
effectList = (u8 *)manager + 332;
iconCount = 0;
{
s32 mode;
mode = *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)unit + USER_TAB_UNIT_INFO) + 8) + 92);
switch (mode) {
case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 8: case 9: case 10: case 13: case 14: case 15: break;
case 7: case 11: case 12: case 16: {
effectIndex = iconCount;
while (effectIndex < (u8)*(u32 *)((u8 *)effectList + 20)) {
effect = *(void **)(*(u32 **)((u8 *)effectList + 16) + (u8)effectIndex);
if (effect != 0) {
entry = *(void **)effect;
if (entry != 0) {
unitInfo = *(void **)((u8 *)effect + 4);
if (unitInfo != 0 && ((struct FlagBits *)(*(void **)((u8 *)entry + 4)))->b1 == 0) {
if (iconCount >= MAGIC_LIST_MAX_ICONS) break;
screenX = *(s32 *)((u8 *)scene + 108);
entry = (void *)get_widget_anim(iconCount + MAGIC_ICON_ANIM_BASE, 0);
inAnim = (void *)get_widget_anim(get_unit_icon_anim_id(*(u16 *)((u8 *)*(void **)((u8 *)unitInfo + 4) + 4), 1, 0), 0);
tint = *(s32 *)((u8 *)*(void **)g_game_state_root + 164);
outX = get_anim_x(entry, 0, 0); outY = get_anim_y(entry, 0, 0);
outW = get_anim_width(entry, 0, 0); outH = get_anim_height(entry, 0, 0);
inX = get_anim_x(inAnim, 0, tint); inY = get_anim_y(inAnim, 0, tint);
draw_tilemap_anim(screenX, (s16)outX, (s16)outY, outW, outH, tint, (s16)inX, (s16)inY);
iconCount++;
*((u8 *)entry + 15) = *((u8 *)inAnim + 15);
}
}
}
effectIndex++;
}
if (iconCount == 0) active = 0;
break;
}
default: break;
}
}
*(u8 *)(*(u8 **)(*(u8 **)(self + 904) + 4) + 30) = 1;
user_list_set_selection_flag(*(void **)(self + 904), 0); user_list_clear_deep(*(void **)(self + 904));
if (active) {
**(u8 **)(*(u8 **)(self + 904) + 4) &= ~2;
point2d_init(rect);
group = 0;
{
s32 mode;
mode = *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)unit + USER_TAB_UNIT_INFO) + 8) + 92);
switch (mode) {
case 7: *(u16 *)(rect + 4) = 8; *(u16 *)(rect + 6) = group; user_list_add_message_lines(*(void **)(self + 904), 117, group, rect, group); group = (u8)*(u32 *)(*(u8 **)(self + 904) + 36); break;
case 8: *(u16 *)(rect + 4) = 8; *(u16 *)(rect + 6) = group; user_list_add_message_lines(*(void **)(self + 904), 121, group, rect, group); group = (u8)*(u32 *)(*(u8 **)(self + 904) + 36); break;
case 9: *(u16 *)(rect + 4) = 8; *(u16 *)(rect + 6) = group; user_list_add_message_lines(*(void **)(self + 904), 122, group, rect, group); group = (u8)*(u32 *)(*(u8 **)(self + 904) + 36); break;
case 10:
*(u16 *)(rect + 4) = 8; *(u16 *)(rect + 6) = group; user_list_add_message_lines(*(void **)(self + 904), 114, group, rect, group);
tmpGroup = (u8)*(u32 *)(*(u8 **)(self + 904) + 36);
*(u16 *)(rect + 4) = 32; *(u16 *)(rect + 6) = 8; user_list_add_message_lines(*(void **)(self + 904), 115, group, rect, tmpGroup);
*(u16 *)(rect + 4) = 8; *(u16 *)(rect + 6) = group; entry = user_list_add_sprite_item(*(void **)(self + 904), 0, rect, tmpGroup);
*(u16 *)(*(u8 **)(entry + 4) + 24) = 355; if (*(u8 **)(entry + 4)) **(u8 **)(entry + 4) |= 4;
tmpGroup = (u8)*(u32 *)(*(u8 **)(self + 904) + 36);
*(u16 *)(rect + 4) = 32; *(u16 *)(rect + 6) = 16; user_list_add_message_lines(*(void **)(self + 904), 116, 0, rect, tmpGroup);
*(u16 *)(rect + 4) = 8; *(u16 *)(rect + 6) = 8; entry = user_list_add_sprite_item(*(void **)(self + 904), 0, rect, tmpGroup);
*(u16 *)(*(u8 **)(entry + 4) + 24) = 354; if (*(u8 **)(entry + 4)) **(u8 **)(entry + 4) |= 4;
group = (u8)*(u32 *)(*(u8 **)(self + 904) + 36); break;
case 11: *(u16 *)(rect + 4) = 8; *(u16 *)(rect + 6) = group; user_list_add_message_lines(*(void **)(self + 904), 119, group, rect, group); group = (u8)*(u32 *)(*(u8 **)(self + 904) + 36); break;
case 12: *(u16 *)(rect + 4) = 8; *(u16 *)(rect + 6) = group; user_list_add_message_lines(*(void **)(self + 904), 123, group, rect, group); group = (u8)*(u32 *)(*(u8 **)(self + 904) + 36); break;
case 13: case 14: case 15: *(u16 *)(rect + 4) = 8; *(u16 *)(rect + 6) = group; user_list_add_message_lines(*(void **)(self + 904), 126, group, rect, group); group = (u8)*(u32 *)(*(u8 **)(self + 904) + 36); if (*(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)unit + USER_TAB_UNIT_INFO) + 8) + 92) != 15) { *(u16 *)(rect + 4) = 8; *(u16 *)(rect + 6) = 0; user_list_add_message_lines(*(void **)(self + 904), 127, 0, rect, group); group = (u8)*(u32 *)(*(u8 **)(self + 904) + 36); } break;
case 16: *(u16 *)(rect + 4) = 8; *(u16 *)(rect + 6) = group; user_list_add_message_lines(*(void **)(self + 904), 125, group, rect, group); group = (u8)*(u32 *)(*(u8 **)(self + 904) + 36); break;
case 17: *(u16 *)(rect + 4) = 8; *(u16 *)(rect + 6) = group; user_list_add_message_lines(*(void **)(self + 904), 129, group, rect, group); group = (u8)*(u32 *)(*(u8 **)(self + 904) + 36); break;
case 19: *(u16 *)(rect + 4) = 8; *(u16 *)(rect + 6) = group; user_list_add_message_lines(*(void **)(self + 904), 128, group, rect, group); group = (u8)*(u32 *)(*(u8 **)(self + 904) + 36); break;
default: break;
}
}
{
s32 mode;
mode = *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)unit + USER_TAB_UNIT_INFO) + 8) + 92);
switch (mode) {
case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 8: case 9: case 10: case 13: case 14: case 15: break;
case 7: case 11: case 12: case 16: {
for (iconIndex = 0; iconIndex < iconCount; iconIndex++) {
s32 bias = (u32)iconIndex >> 31;
u16 w = (iconIndex % 2) == 0 ? 8 : 40;
*(u16 *)(rect + 4) = w;
*(u16 *)(rect + 6) = ((iconIndex + bias) >> 1) * 16;
entry = user_list_add_sprite_item(*(void **)(self + 904), 0, rect, group);
*(u16 *)(*(u8 **)(entry + 4) + 24) = iconIndex + MAGIC_ICON_ANIM_BASE;
if (*(u8 **)(entry + 4)) **(u8 **)(entry + 4) |= 4;
if ((iconIndex + 1) % 2 == 0) group = (u8)*(u32 *)(*(u8 **)(self + 904) + 36);
}
break;
}
default: break;
}
}
} else {
**(u8 **)(*(u8 **)(self + 904) + 4) |= 2;
}
} else {
**(u8 **)(*(u8 **)(self + 904) + 4) |= 2;
}
done:
set_widget_text_id(*(void **)(self + 76), *(u16 *)((u8 *)*(void **)((u8 *)cardItem + 4) + 6));
build_game_player_card_name(cardName, cardItem, 0);
nameChanged = text_equals((u8 *)scene + CATALOG_PREVIEW_CACHED_NAME, cardName) == 0;
if (nameChanged) {
**(u8 **)(*(u8 **)(self + CATALOG_PREVIEW_QUERY_WIDGET) + 4) |= 2;
if (*(u8 *)((u8 *)scene + 144) == 0) { gameState = *(void **)g_game_state_root; menu_add_category_text_row(gameState, cardItem, 0, callback_entry_create(&user_info_catalog_row_refresh, self, 0)); }
text_append((u8 *)scene + CATALOG_PREVIEW_CACHED_NAME, cardName);
*(s32 *)((u8 *)scene + 148) = *(u16 *)((u8 *)*(void **)((u8 *)cardItem + 4) + 4);
(*(u8 *)((u8 *)scene + 144))++;
} else if (*(u8 *)((u8 *)scene + 144) == 0) {
**(u8 **)(*(u8 **)(self + CATALOG_PREVIEW_QUERY_WIDGET) + 4) &= ~2;
if (*(void **)(*(u8 **)(self + CATALOG_PREVIEW_QUERY_WIDGET) + 4) != 0) **(u8 **)(*(u8 **)(self + CATALOG_PREVIEW_QUERY_WIDGET) + 4) |= 4;
}
if (active) world_view_refresh_item_widgets(scene, 0, unit);
user_list_set_enabled(self + 180);
user_list_set_disabled(self + 708); user_list_set_disabled(self + 756);
user_list_set_disabled(self + 804); user_list_set_disabled(self + 660);
*(u8 *)(self + 908) = 1;
**(u8 **)(*(u8 **)(self + 76) + 4) &= ~2;
**(u8 **)(*(u8 **)(self + 72) + 4) &= ~2;
*(s32 *)(self + 912) = 1;
text_free(cardName);
}

/* Returns 1 when a query ref in `refList` resolves through the magic-influence pool
 * to an effect carrying the same MAGIC_INFLUENCE_ENTRY_TAG as `influence`, else 0.
 * `self` is an unused screen/context pointer. The count is reloaded each pass because
 * the pool lookup can re-file entities between query positions.
 * NOTE (same execution): func_020d04b8 is a byte-identical twin, and this scan matches
 * magic_ref_list_contains with the entry-tag comparator in place of its ref comparator. */
s32 magic_influence_list_contains_tag(void *self, void *refList, void *influence) {
    void *magic_influence_find_or_current(s32);
    s32 index;
    volatile s32 found;
    s32 offset;
    index = 0;
    found = index;
    if (*(volatile s32 *)((u8 *)refList + GROW_ARRAY_COUNT) > 0) {
        offset = found;
    loop_2:
        {
            void *resolved = magic_influence_find_or_current(*(s32 *)((u8 *)refList + GROW_ARRAY_ITEMS) + offset);
            s32 listTag = *(s32 *)((u8 *)resolved + MAGIC_INFLUENCE_ENTRY_TAG);
            s32 targetTag = *(s32 *)((u8 *)influence + MAGIC_INFLUENCE_ENTRY_TAG);
            if (listTag == targetTag) {
                found = 1;
            } else {
                index += 1;
                offset += PAIR_VECTOR_ENTRY_SIZE;
                if (index < *(volatile s32 *)((u8 *)refList + GROW_ARRAY_COUNT)) {
                    goto loop_2;
                }
            }
        }
    }
    return found;
}

#pragma thumb on
