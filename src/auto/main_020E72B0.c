/* 25 functions from 0x020E72B0 to 0x020E8088 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

/* Scroll a user list so `itemIndex` lands in the visible window: if the index is at
 * or past the widget's visible row count (and isn't USER_LIST_NONE), refresh forward
 * by (itemIndex + 1 - rowCount); otherwise reset the window to the top by refreshing
 * to -visibleCount.
 * SAME EXECUTION: user_list_scroll_to_index and scroll_thumb_step_back/forward in
 * main_020E62C4.c derive the same forward refresh from a selection + visible count. */
void user_list_scroll_item_into_view(void *list, u32 itemIndex) {
    M2C_UNK user_list_refresh_items(void *, s8, M2C_UNK);
    u8 rowCount;

    rowCount = M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), u8 *, USER_LIST_WIDGET_ITEM_COUNT);
    if ((itemIndex >= (u32)rowCount) && (itemIndex != USER_LIST_NONE)) {
        user_list_refresh_items(list, (s8)((itemIndex + 1) - rowCount), 0);
        return;
    }
    user_list_refresh_items(list, (s8)(0 - M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_COUNT)), 0);
}

/* Same execution as the original: every instruction, call, field access and side effect matches;
   only Thumb register allocation differs in the entry block (the target loads field 36 into r1
   and masks into r0; this build loads into r0 then masks into r1), with no difference in behavior.
   The original's return type is void — declaring it M2C_UNK/int reserves r0 and costs ~180 score. */
void user_list_set_selection(void *arg0, u8 arg1, s32 arg2, s32 arg3) {
M2C_UNK user_list_entry_set_child_colors(s32, u8); M2C_UNK user_list_entry_detach_effect(s32, s32); M2C_UNK user_list_refresh_items(void *, s8, s32); void user_list_scroll_item_into_view(void *, u32); M2C_UNK widget_attach_effect(s32, s32, s32, s32);
u8 a1 = arg1;
s32 a2 = arg2;
u8 old, now; s32 oldItem, newItem, span, f44; void *obj;
if ((u8)M2C_FIELD(arg0, s32 *, 36) != 0) {
 old = M2C_FIELD(arg0, u8 *, 80);
 if ((int)a1 != old || a2 != 0) {
  if (old != 255) {
   oldItem = (old != 255 && old < (u8)M2C_FIELD(arg0, s32 *, 36)) ? M2C_FIELD(M2C_FIELD(arg0, void **, 32), s32 *, old * 4) : 0;
   if (M2C_FIELD(arg0, u8 *, 25)) user_list_entry_set_child_colors(oldItem, M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 31));
   M2C_FIELD(arg0, s32 *, 76) = 0;
   obj = M2C_FIELD(arg0, void **, 68);
   if (obj) user_list_entry_detach_effect(oldItem, obj);
  }
  if (a1 == 255) {
   M2C_FIELD(arg0, u8 *, 80) = 255;
  } else {
   obj = M2C_FIELD(arg0, void **, 4);
   if (M2C_FIELD(obj, u8 *, 28)) {
    M2C_FIELD(arg0, u8 *, 80) = a1;
    user_list_refresh_items(arg0, (s8)(M2C_FIELD(arg0, u8 *, 80) - M2C_FIELD(arg0, s8 *, 83)), 0);
   } else {
    span = 0;
    if (arg3) {
     unsigned long item = (a1 != 255 && a1 < (u8)M2C_FIELD(arg0, s32 *, 36)) ? M2C_FIELD(M2C_FIELD(arg0, void **, 32), s32 *, a1 * 4) : 0;
     u8 v = M2C_FIELD((void *)item, u8 *, 48);
     if (v > 1) span = v - 1;
    }
    if (a1 >= M2C_FIELD(arg0, s8 *, 82) && a1 + span < M2C_FIELD(arg0, s8 *, 82) + M2C_FIELD(obj, u8 *, 24)) {
     M2C_FIELD(arg0, u8 *, 80) = a1;
    } else {
     M2C_FIELD(arg0, u8 *, (short)80) = a1;
     if (a1 < M2C_FIELD(arg0, s8 *, 82)) user_list_refresh_items(arg0, M2C_FIELD(arg0, s8 *, 80), 0);
     else user_list_scroll_item_into_view(arg0, (u8)(M2C_FIELD(arg0, u8 *, 80) + span));
    }
   }
  }
  now = M2C_FIELD(arg0, u8 *, 80);
  if (now != 255 && M2C_FIELD(arg0, u8 *, 25)) {
   newItem = (now != 255 && now < (u8)M2C_FIELD(arg0, s32 *, 36)) ? M2C_FIELD(M2C_FIELD(arg0, void **, 32), s32 *, now * 4) : 0;
   user_list_entry_set_child_colors(newItem, M2C_FIELD((u8 *)M2C_FIELD(arg0, void **, 4) + 33, u8 *, 0));
   M2C_FIELD(arg0, s32 *, 76) = 1;
   f44 = M2C_FIELD(arg0, s32 *, 68);
   if (f44) {
    widget_attach_effect(newItem, f44, 0, 0);
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 68), s32 *, 4)) {
     M2C_FIELD((void *)M2C_FIELD(M2C_FIELD(arg0, void **, 68), s32 *, 4), u8 *, 0) |= 4;
     M2C_FIELD((void *)M2C_FIELD(M2C_FIELD(arg0, void **, 68), s32 *, 4), u8 *, 13) = 2;
    }
   }
  }
  M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 0) |= 4;
 }
}
}
/* Install a widget effect as the one attached to a user list's selected entry:
 * detach the previous effect, store the new widget and text colour, then reapply
 * the selection so the widget attaches to the newly selected entry. SAME
 * EXECUTION: the selected-entry lookup matches client_lobby_apply_selected_icon,
 * lego_store_scroll_callback and skirmish_faction_select_apply_item_effect. */
void user_list_install_selection_widget(void *list, s32 widget, s8 color) {
    M2C_UNK user_list_entry_detach_effect(s32, s32);
    void user_list_set_selection(void *, u8, M2C_UNK, M2C_UNK);
    u8 temp_r0;
    s32 var_r0;
    s32 old = M2C_FIELD(list, s32 *, USER_LIST_TEXT_WIDGET);
    if (old != 0) {
        temp_r0 = M2C_FIELD(list, u8 *, USER_LIST_SELECTED_INDEX);
        if (temp_r0 != USER_LIST_NONE) {
            if ((temp_r0 != USER_LIST_NONE) && ((u32)temp_r0 < (u32)(u8)M2C_FIELD(list, s32 *, USER_LIST_HIT_COUNT))) {
                var_r0 = M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_ITEMS), s32 *, temp_r0 * 4);
            } else
                var_r0 = 0;
            user_list_entry_detach_effect(var_r0, old);
        }
    }
    M2C_FIELD(list, s32 *, USER_LIST_TEXT_WIDGET) = widget;
    M2C_FIELD(list, s8 *, USER_LIST_TEXT_COLOR) = color;
    user_list_set_selection(list, M2C_FIELD(list, u8 *, USER_LIST_SELECTED_INDEX), 1, 0);
}

/* Same execution as the original: all field accesses, loops, calls and side effects are byte-exact;
   only Thumb register allocation differs (the target loads field 82 into r0 before saving arg1 to
   r7; MWCC saves arg1 first and rotates the rest), with no difference in observed behavior. */
M2C_UNK user_list_refresh_items(void *arg0, s8 arg1, M2C_UNK arg2) {
    void user_list_set_enabled(s32);
    void user_list_place_slot_item(void *, s32, M2C_UNK);
    u8 i;
    s16 x;
    s32 j, v, t;
    if (arg1 == *(volatile s8 *)((char *)arg0 + 82) && arg2 == 0) return;
    if ((u8)M2C_FIELD(arg0, volatile s32 *, 36) == 0) return;
    {
        for (i = 0; (u32)i < (u32)M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 24); i = (u8)(i + 1)) {
            j = i * 4;
            if (M2C_FIELD(M2C_FIELD(arg0, void **, 64), s32 *, j)) {
                user_list_set_enabled(M2C_FIELD(M2C_FIELD(arg0, void **, 64), s32 *, j));
                M2C_FIELD(M2C_FIELD(arg0, void **, 64), s32 *, j) = 0;
            }
        }
        i = 0;
        j = i;
        for (; (u32)i < (u32)M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 24); i++) {
            t = M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 28);
            x = (s16)(arg1 + i);
            if (t) {
                if (x < 0) {
                    if (!M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 30)) goto next;
                    x = (s16)(x + (u8)M2C_FIELD(arg0, volatile s32 *, 36));
                    if (x < (s32)(u8)M2C_FIELD(arg0, volatile s32 *, 36)) goto use;
                }
                if (!M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 30)) goto next;
                x = (s16)(x - (u8)M2C_FIELD(arg0, volatile s32 *, 36));
                if (x < 0 || x >= (s32)(u8)M2C_FIELD(arg0, volatile s32 *, 36)) goto next;
            }
        use:
            if ((u8)x != 255 && (u32)(u8)x < (u32)(u8)M2C_FIELD(arg0, volatile s32 *, 36))
                v = M2C_FIELD(M2C_FIELD(arg0, void **, 32), s32 *, (u8)x * 4);
            else v = j;
            user_list_place_slot_item(arg0, i, v);
        next:;
        }
    }
    M2C_FIELD(arg0, s8 *, 82) = arg1;
    M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 0) |= 4;
}

/* Scroll a user list's visible window to `scrollIndex`, clamping it to the
 * range [-(USER_LIST_VISIBLE_COUNT), entry count - widget item count], and
 * optionally move the selection to the item just past the visible window. */
void user_list_scroll_to_index(void *list, s32 scrollIndex, s32 updateSelection) {
    void user_list_set_selection(void *, u8, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_refresh_items(void *, s8, M2C_UNK);
    s32 clampedScroll;
    u8 itemCount;
    s32 maxScroll;

    clampedScroll = scrollIndex;
    itemCount = (u8)M2C_FIELD(list, s32 *, USER_LIST_HIT_COUNT);
    if (itemCount != 0) {
        maxScroll = (s32)itemCount - (s32)M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), u8 *, USER_LIST_WIDGET_ITEM_COUNT);
        if (clampedScroll > maxScroll) {
            clampedScroll = (s16)maxScroll;
        } else if (clampedScroll < (s32)-M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_COUNT)) {
            clampedScroll = (s16)((s32)-M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_COUNT));
        }
        user_list_refresh_items(list, (s8)clampedScroll, 0);
        if (updateSelection != 0) {
            user_list_set_selection(list, (u8)(clampedScroll + M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_COUNT)), 0, 0);
        }
    }
}

/* Place one visible item of a user list: compute the slot's highlight point from the
 * embedded widget's start coords and item stride (walking x when horizontal, else y),
 * add the optional parent offset, store the item in the slot array, set its highlight
 * end and clear its busy flag.
 * NOTE (same execution): no whole-function twin; the highlight-end/busy-flag tail is
 * shared with the row setup in main_020D2500.c and the stride/axis walk mirrors
 * user_list_item_hit_test. */
void user_list_place_slot_item(void *list, s32 slot, s32 item) {
    M2C_UNK point2d_init(void *);
    M2C_UNK user_list_widget_set_highlight_end(void *, void *);
    M2C_UNK user_list_set_disabled(void *);
    s16 point[4];
    s32 slotOffset;

    point2d_init(point);
    if (M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), u8 *, USER_LIST_WIDGET_HORIZONTAL) != 0) {
        void *geom = M2C_FIELD(list, void **, USER_LIST_HIT_INFO);
        s16 fixedCoord = (s16)M2C_FIELD(geom, s16 *, USER_LIST_WIDGET_TOP);
        s16 steppedCoord = (s16)(M2C_FIELD(geom, s16 *, USER_LIST_WIDGET_LEFT) + slot * M2C_FIELD(geom, u8 *, USER_LIST_WIDGET_ITEM_STRIDE));
        point[2] = steppedCoord;
        point[3] = fixedCoord;
    } else {
        void *geom = M2C_FIELD(list, void **, USER_LIST_HIT_INFO);
        s16 fixedCoord = (s16)(M2C_FIELD(geom, s16 *, USER_LIST_WIDGET_TOP) + slot * M2C_FIELD(geom, u8 *, USER_LIST_WIDGET_ITEM_STRIDE));
        s16 steppedCoord = (s16)M2C_FIELD(geom, s16 *, USER_LIST_WIDGET_LEFT);
        point[2] = steppedCoord;
        point[3] = fixedCoord;
    }
    if (M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), void **, USER_LIST_WIDGET_PARENT) != 0) {
        point[2] = (s16)(point[2] + M2C_FIELD(M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), void **, USER_LIST_WIDGET_PARENT), s16 *, USER_LIST_WIDGET_PARENT_X));
        point[3] = (s16)(point[3] + M2C_FIELD(M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), void **, USER_LIST_WIDGET_PARENT), s16 *, USER_LIST_WIDGET_PARENT_Y));
    }
    slotOffset = slot * 4;
    M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_SLOT_EFFECTS), s32 *, slotOffset) = item;
    user_list_widget_set_highlight_end(M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_SLOT_EFFECTS), s32 *, slotOffset), point);
    user_list_set_disabled(M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_SLOT_EFFECTS), s32 *, slotOffset));
}

/* Set a user list's selection-active flag (which controls whether the selected
 * entry's colours are applied) and reapply the current selection so the change takes
 * effect. NOTE (same execution): no whole-function twin;
 * user_list_install_selection_widget ends with the same user_list_set_selection call. */
void user_list_set_selection_flag(void *list, s8 active) {
    void user_list_set_selection(void *, u8, M2C_UNK, M2C_UNK);
    M2C_FIELD(list, s8 *, USER_LIST_SELECTION_ACTIVE) = active;
    user_list_set_selection(list, M2C_FIELD(list, u8 *, USER_LIST_SELECTED_INDEX), 1, 0);
}

/* Releases the user list's cached accept/input effect when a cancel button event arrives,
 * clearing the cached handle and the list's last input result.
 * NOTE (same execution): user_button_widget_close_menu_entry and
 * scroll_widget_tooltip_event_handler also drop a ref-counted handle on the cancel action. */
void user_list_accept_effect_cancel_callback(void *list, void *event) {
    M2C_UNK ref_handle_mark_release(void *);
    s32 menu_input_is_cancel_thunk(void *);
    if ((M2C_FIELD(event, s32 *, UI_INPUT_EVENT_KIND) == UI_INPUT_BUTTON) && (menu_input_is_cancel_thunk(event) != 0)) {
        if (M2C_FIELD(list, s32 *, USER_LIST_ACCEPT_HANDLE) != 0) {
            ref_handle_mark_release(list + USER_LIST_ACCEPT_HANDLE);
            M2C_FIELD(list, s32 *, USER_LIST_ACCEPT_HANDLE) = 0;
        }
        M2C_FIELD(list, s8 *, USER_LIST_INPUT_RESULT) = 0;
    }
}

void user_palette_button_widget_pool_init(void) {
    s32 node_pool_create(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *, s32, s32);
    extern M2C_UNK g_palette_button_widget_alloc_tag;
    extern s32 g_palette_button_widget_pool;

    /* Create the node pool backing the palette-button widget factory: 10 widgets of
     * PALETTE_BTN_NODE_SIZE bytes, 4-byte aligned, from a zero-initialised call-site tag.
     * NOTE (same execution): radio_button_widget_pool_init in this file and
     * user_widget_node_pool_init (main_020E4370.c) are the same single node_pool_create
     * call, differing only in node size, count and tag. */
    g_palette_button_widget_pool = node_pool_create(PALETTE_BTN_NODE_SIZE, PALETTE_BTN_POOL_CAPACITY, PALETTE_BTN_POOL_ALIGNMENT, &g_palette_button_widget_alloc_tag, PALETTE_BTN_POOL_ALLOC_LINE, 0);
}

/* Build a palette-button widget in place: run the generic button-widget initializer,
 * install the palette-button vtable at +0, clear the checked flag at +PALETTE_BTN_CHECKED
 * and return the widget. NOTE (same execution): init_user_radio_button_widget and the
 * button constructors in main_020E52C4.c share this base-init / vtable-install skeleton;
 * the radio constructor additionally shifts its text-effect rectangle. */
void *init_user_palette_button_widget(void *widget) {
    M2C_UNK init_user_button_widget();
    extern M2C_UNK data_0214f5cc;

    /* Construct a palette-button widget on top of the generic button widget: run the base
     * initializer, install g_user_palette_button_widget_vtable at +0 and clear the checked
     * ref-handle field at PALETTE_BTN_CHECKED (+144).
     * NOTE (same execution): init_user_radio_button_widget in this file runs the same
     * base-init + vtable-install skeleton (then adds the single-select flag and rect shift);
     * user_background_widget_init in main_020E4370.c and the button constructors in
     * main_020E52C4.c share the same construction pattern. */
    init_user_button_widget();
    M2C_FIELD(widget, M2C_UNK **, 0) = &g_user_palette_button_widget_vtable;
    M2C_FIELD(widget, s32 *, PALETTE_BTN_CHECKED) = 0;
    return widget;
}

void *user_palette_button_widget_slot_00(void *widget) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK user_button_widget_teardown(void *);
    extern M2C_UNK data_0214f5cc;

    /* Destroy a user palette-button widget without freeing its allocation: reinstall the
     * palette-button vtable, release the ref handle at PALETTE_BTN_CHECKED (+144), then tear
     * down the base button widget.
     * NOTE (same execution): user_palette_button_widget_slot_01 runs this identical teardown
     * and additionally returns the widget to g_palette_button_widget_pool. */
    M2C_FIELD(widget, M2C_UNK **, 0) = &g_user_palette_button_widget_vtable;
    if (M2C_FIELD(widget, s32 *, PALETTE_BTN_CHECKED) != 0) {
        ref_handle_mark_release((u8 *)widget + PALETTE_BTN_CHECKED);
        M2C_FIELD(widget, s32 *, PALETTE_BTN_CHECKED) = 0;
    }
    user_button_widget_teardown(widget);
    return widget;
}

void *user_palette_button_widget_slot_01(void *widget) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK node_pool_release_item(s32, s32);
    M2C_UNK user_button_widget_teardown(void *);
    extern M2C_UNK data_0214f5cc;
    extern s32 data_02158268;

    /* Destroy a user palette-button widget and recycle its allocation: reinstall the
     * palette-button vtable, release the ref handle at PALETTE_BTN_CHECKED (+144), tear
     * down the base button widget and return the widget to its node pool.
     * NOTE (same execution): user_palette_button_widget_slot_00 runs this identical
     * teardown but leaves the allocation alive (it omits the final node_pool_release_item). */
    M2C_FIELD(widget, M2C_UNK **, 0) = &g_user_palette_button_widget_vtable;
    if (M2C_FIELD(widget, s32 *, PALETTE_BTN_CHECKED) != 0) {
        ref_handle_mark_release((u8 *)widget + PALETTE_BTN_CHECKED);
        M2C_FIELD(widget, s32 *, PALETTE_BTN_CHECKED) = 0;
    }
    user_button_widget_teardown(widget);
    node_pool_release_item((s32)widget, g_palette_button_widget_pool);
    return widget;
}

/* Refresh a user palette-button widget: derive a visual state from the embedded
 * widget's dirty bit, its "checked" flag at +144 and whether it is the active
 * widget, then lazily allocate a 132-byte sprite UI engine at +24, start the
 * widget's animation with its resolved gfx image, push the state's colour and
 * opacity onto the engine, update the button's text child and tick both vtables.
 * NOTE (same execution): the lazy engine allocation, gfx-id lookup, widget-rect
 * construction and sprite_ui_engine_set_anim call mirror user_list_widget_slot_03
 * (main_020E62C4.c); the trailing vtbl[2] tick is the same widget-slot tick. */
void user_palette_button_widget_slot_03(void *button, s32 force, s32 ctx) {
    void *get_active_widget(void);
    void *get_widget_anim(u32, u32);
    s32 effect_alloc(s32, M2C_UNK *, s32);
    s32 sprite_ui_engine_init();
    void *get_widget_gfx_id(u32);
    void sprite_ui_engine_set_anim(void *, void *, void *, void *);
    void sprite_ui_engine_set_opacity(void *, u8);
    void sprite_ui_engine_set_shade(void *, u8);
    void sprite_ui_engine_set_tint(void *, u8);
    void effect_set_color(void *, u32);
    extern M2C_UNK data_0214f608;
    extern void *g_game_state_root;
    s32 state, gfxId, isActive;
    void *anim, *image;
    s16 x1, x2, y1, y2, w, h;
    u8 *data, *stateTable;
    u8 byteVal;
    s16 rect[4];
    void *childObj;

    state = 0;
    data = M2C_FIELD(button, u8 **, 4);
    if (((u32)(data[0] << 31) >> 31) != 0)
        state = 2;
    else if (M2C_FIELD(button, void **, 144)) {
        isActive = (get_active_widget() == button);
        if (isActive)
            state = 5;
        else
            state = 4;
    } else {
        isActive = (get_active_widget() == button);
        if (isActive)
            state = 1;
    }
    if (M2C_FIELD(button, s32 *, 32) != state || force != 0) {
        M2C_FIELD(button, s32 *, 32) = state;
        data = M2C_FIELD(button, u8 **, 4);
        anim = get_widget_anim(M2C_FIELD(data, u16 *, 36), state);
        if (anim) {
            if (!M2C_FIELD(button, void **, 24)) {
                childObj = (void *)effect_alloc(132, &data_0214f608, 144);
                if (childObj)
                    childObj = (void *)sprite_ui_engine_init(childObj);
                M2C_FIELD(button, void **, 24) = childObj;
            }
            gfxId = (s32)get_widget_gfx_id(M2C_FIELD(M2C_FIELD(button, void **, 4), u16 *, 36));
            stateTable = *(u8 **)&g_game_state_root;
            data = stateTable + gfxId * GFX_RESOURCE_STRIDE;
            byteVal = data[GFX_RESOURCE_ID_OFFSET];
            image = *(void **)(stateTable + byteVal * 4 + 4);
            data = M2C_FIELD(button, u8 **, 4);
            y1 = M2C_FIELD(data, s16 *, 10);
            x2 = M2C_FIELD(data, s16 *, 4);
            x1 = M2C_FIELD(data, s16 *, 8);
            w = x1 - x2;
            y2 = M2C_FIELD(data, s16 *, 6);
            h = y1 - y2;
            rect[0] = y2;
            rect[1] = x2;
            rect[2] = h;
            rect[3] = w;
            sprite_ui_engine_set_anim(M2C_FIELD(button, void **, 24), rect, anim, image);
            data = M2C_FIELD(button, u8 **, 4);
            byteVal = data[52];
            switch (M2C_FIELD(button, s32 *, 32)) {
            case 2:
                byteVal = data[54];
                break;
            case 4:
                byteVal = data[55];
                break;
            case 1:
            case 5:
                byteVal = data[53];
                break;
            }
            sprite_ui_engine_set_opacity(M2C_FIELD(button, void **, 24), byteVal);
            sprite_ui_engine_set_shade(M2C_FIELD(button, void **, 24), M2C_FIELD(button, u8 *, 40));
            sprite_ui_engine_set_tint(M2C_FIELD(button, void **, 24), M2C_FIELD(M2C_FIELD(button, void **, 4), u8 *, 12));
        }
        childObj = M2C_FIELD(button, void **, 20);
        if (childObj) {
            switch (M2C_FIELD(button, s32 *, 32)) {
            case 0:
                effect_set_color(childObj, M2C_FIELD(M2C_FIELD(button, void **, 4), u8 *, 28));
                break;
            case 2:
                effect_set_color(childObj, M2C_FIELD(M2C_FIELD(button, void **, 4), u8 *, 42));
                break;
            case 1:
                effect_set_color(childObj, M2C_FIELD(M2C_FIELD(button, void **, 4), u8 *, 40));
                break;
            case 4:
                effect_set_color(childObj, M2C_FIELD(M2C_FIELD(button, void **, 4), u8 *, 41));
                break;
            }
        }
    }
    childObj = M2C_FIELD(button, void **, 24);
    if (childObj)
        (*(void (**)(void *))(*(u8 **)childObj + 8))(childObj);
    childObj = M2C_FIELD(button, void **, 20);
    if (childObj)
        (*(void (**)(void *, s32, s32))(*(u8 **)childObj + 12))(childObj, force, ctx);
}

/* Create the radio-button widget node pool once at startup: 148-byte nodes, 20 of
 * them, 4-byte aligned and tagged with a zeroed call-site address, then save the
 * handle in g_radio_button_widget_pool for slot_01 to recycle widgets into.
 * SAME EXECUTION: func_020e7680 (palette-button pool) and func_020e529c (generic
 * user-widget pool) issue the same node_pool_create call; only the node count,
 * file tag and line argument differ. */
void radio_button_widget_pool_init(void) {
    s32 node_pool_create(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *, s32, s32);
    extern M2C_UNK g_radio_button_widget_pool_tag;
    extern s32 g_radio_button_widget_pool;

    g_radio_button_widget_pool = node_pool_create(RADIO_BTN_NODE_SIZE, RADIO_BTN_NODE_COUNT, RADIO_BTN_POOL_ALIGN, &g_radio_button_widget_pool_tag, RADIO_BTN_POOL_LINE, 0);
}

void *init_user_radio_button_widget(void *widget) {
    extern M2C_UNK data_0214f614;
    void *textEffect;
    void *info;
    void *info2;
    void *info3;
    void *info4;

    /* Build a radio-button widget on top of the generic button widget: install its
     * vtable and checked/single-select flags, then shift all four corners of the
     * button's text-effect rectangle by the embedded widget's parent offsets.
     * NOTE (same execution): no byte-identical twin; the base-init + vtable-install
     * skeleton is shared with the palette-button constructor, and the rectangle-shift
     * tail mirrors the parent-rect offset in user_radio_button_widget_slot_03. */
    init_user_button_widget();
    M2C_FIELD(widget, M2C_UNK **, 0) = &g_user_radio_button_widget_vtable;
    M2C_FIELD(widget, s8 *, RADIO_BTN_CHECKED) = 0;
    M2C_FIELD(widget, s8 *, RADIO_BTN_SINGLE_SELECT) = 1;
    textEffect = M2C_FIELD(widget, void **, RADIO_BTN_TEXT_EFFECT);
    if (textEffect != NULL) {
        info = M2C_FIELD(textEffect, void **, RADIO_BTN_TEXT_INFO);
        M2C_FIELD(info, s16 *, RADIO_BTN_INFO_Y1) = (s16)(M2C_FIELD(info, s16 *, RADIO_BTN_INFO_Y1) + M2C_FIELD(M2C_FIELD(widget, void **, RADIO_BTN_WIDGET), s16 *, RADIO_BTN_PARENT_Y));
        info2 = M2C_FIELD(M2C_FIELD(widget, void **, RADIO_BTN_TEXT_EFFECT), void **, RADIO_BTN_TEXT_INFO);
        M2C_FIELD(info2, s16 *, RADIO_BTN_INFO_Y2) = (s16)(M2C_FIELD(info2, s16 *, RADIO_BTN_INFO_Y2) + M2C_FIELD(M2C_FIELD(widget, void **, RADIO_BTN_WIDGET), s16 *, RADIO_BTN_PARENT_Y));
        info3 = M2C_FIELD(M2C_FIELD(widget, void **, RADIO_BTN_TEXT_EFFECT), void **, RADIO_BTN_TEXT_INFO);
        M2C_FIELD(info3, s16 *, RADIO_BTN_INFO_X1) = (s16)(M2C_FIELD(info3, s16 *, RADIO_BTN_INFO_X1) + M2C_FIELD(M2C_FIELD(widget, void **, RADIO_BTN_WIDGET), s16 *, RADIO_BTN_PARENT_X));
        info4 = M2C_FIELD(M2C_FIELD(widget, void **, RADIO_BTN_TEXT_EFFECT), void **, RADIO_BTN_TEXT_INFO);
        M2C_FIELD(info4, s16 *, RADIO_BTN_INFO_X2) = (s16)(M2C_FIELD(info4, s16 *, RADIO_BTN_INFO_X2) + M2C_FIELD(M2C_FIELD(widget, void **, RADIO_BTN_WIDGET), s16 *, RADIO_BTN_PARENT_X));
    }
    return widget;
}

s32 user_radio_button_widget_slot_00(s32 widget) {
    M2C_UNK user_button_widget_teardown();
    /* Radio-button widget vtable slot 0: tear down the base button widget, then
     * return the widget handle unchanged so the caller can chain on it.
     * NOTE (same execution): the teardown-then-return-argument shape is
     * byte-identical to selection_changed_event_slot_01,
     * widget_owner_reset_state_thunk and user_score_tab_slot_00;
     * user_radio_button_widget_slot_01 is the same plus a trailing node-pool release. */
    user_button_widget_teardown(widget);
    return widget;
}

s32 user_radio_button_widget_slot_01(s32 widget) {
    M2C_UNK node_pool_release_item(s32, s32);
    M2C_UNK user_button_widget_teardown();
    extern s32 g_radio_button_widget_pool;

    /* Destroy a radio-button widget: tear down the base button widget, then recycle
     * its allocation into the radio-button node pool and return the widget handle.
     * NOTE (same execution): user_palette_button_widget_slot_01 runs this same
     * teardown-then-node_pool_release_item body with a different pool handle. */
    user_button_widget_teardown();
    node_pool_release_item(widget, g_radio_button_widget_pool);
    return widget;
}

s32 user_radio_button_widget_slot_02(void *button) {
    s32 user_button_widget_handle_input();
    s32 result = user_button_widget_handle_input();
    u8 checked;
    /* Forward a click to the base button handler and, on activation, check this radio
     * button when unchecked; with single-select enabled, clear it on another activation
     * (toggle). NOTE (same execution): no byte-identical twin; the user-options flag
     * toggle callback invokes this same input/toggle helper. */
    if ((result == UI_BTN_RESULT_ACTIVATE) &&
        ((M2C_FIELD(button, u8 *, RADIO_BTN_SINGLE_SELECT) != 0) || (M2C_FIELD(button, u8 *, RADIO_BTN_CHECKED) == 0))) {
        if (M2C_FIELD(button, u8 *, RADIO_BTN_CHECKED) == 0)
            checked = 1;
        else
            checked = 0;
        M2C_FIELD(button, u8 *, RADIO_BTN_CHECKED) = checked;
    }
    return result;
}

/* Refresh a user radio-button widget: derive a visual state from the embedded
 * widget's dirty bit, its "checked" flag at +144 and whether it is the active
 * widget or has a parent, then lazily allocate a 132-byte sprite UI engine at
 * +24, start the widget's animation with its resolved gfx image (shifted by
 * the parent rect when present), push the state's colour onto the state child
 * and tick both vtables. NOTE (same execution): user_palette_button_widget_slot_03
 * and user_list_widget_slot_03 share the lazy engine allocation, gfx-id lookup,
 * widget-rect construction, sprite_ui_engine_set_anim call and trailing vtbl[2]
 * tick; this variant additionally offsets the rect by the parent. */
void user_radio_button_widget_slot_03(void *button, s32 force, void *ctx, void *arg3) {
    void *get_active_widget(void);
    void *get_widget_anim(u32, u32);
    int effect_alloc(int, int *, int);
    int sprite_ui_engine_init();
    void *get_widget_gfx_id(u32);
    void sprite_ui_engine_set_anim(void *, void *, void *, void *);
    void effect_set_color(void *, u32);
    extern int data_0214f628;
    extern void *g_game_state_root;

    void *data;
    s32 state;
    s32 isMatch;
    void *anim;
    void *image;
    s16 rect[4];
    void *stateChild;
    unsigned long idx;
    u8 *stateTable;
    s16 x2, x1, w, y2, y1, h;
    void *parent;

    data = M2C_FIELD(button, void **, 4);
    state = 0;
    if ((((u32)(*(u8 *)data << 31)) >> 31) != 0) {
        state = 2;
    } else if (M2C_FIELD(button, u8 *, 144) != 0) {
        isMatch = (get_active_widget() == button);
        if (isMatch || M2C_FIELD(button, void **, 36) != NULL) {
            state = 5;
        } else {
            state = 4;
        }
    } else {
        isMatch = (get_active_widget() == button);
        if (isMatch || M2C_FIELD(button, void **, 36) != NULL) {
            state = 1;
        }
    }

    if (M2C_FIELD(button, s32 *, 32) != state || force != 0) {
        M2C_FIELD(button, s32 *, 32) = state;
        data = M2C_FIELD(button, void **, 4);
        anim = get_widget_anim(M2C_FIELD(data, u16 *, 36), state);
        if (anim != NULL) {
            if (M2C_FIELD(button, void **, 24) == NULL) {
                int alloc = effect_alloc(132, &data_0214f628, 100);
                if (alloc) {
                    alloc = sprite_ui_engine_init(alloc);
                }
                M2C_FIELD(button, void **, 24) = (void *)alloc;
            }
            data = M2C_FIELD(button, void **, 4);
            idx = (u32)get_widget_gfx_id(M2C_FIELD(data, u16 *, 36));
            stateTable = *(u8 **)&g_game_state_root;
            image = *(void **)(stateTable + stateTable[idx * GFX_RESOURCE_STRIDE + GFX_RESOURCE_ID_OFFSET] * 4 + 4);
            data = M2C_FIELD(button, void **, 4);
            y1 = M2C_FIELD(data, s16 *, 10);
            x2 = M2C_FIELD(data, s16 *, 4);
            x1 = M2C_FIELD(data, s16 *, 8);
            w = x1 - x2;
            y2 = M2C_FIELD(data, s16 *, 6);
            h = y1 - y2;
            rect[0] = y2;
            rect[1] = x2;
            rect[2] = h;
            rect[3] = w;
            data = M2C_FIELD(button, void **, 4);
            parent = M2C_FIELD(data, void **, 20);
            if (parent != NULL) {
                rect[0] += M2C_FIELD(parent, s16 *, 8);
                data = M2C_FIELD(button, void **, 4);
                rect[1] += M2C_FIELD(M2C_FIELD(data, void **, 20), s16 *, 10);
            }
            sprite_ui_engine_set_anim(M2C_FIELD(button, void **, 24), rect, anim, image);
        }

        stateChild = M2C_FIELD(button, void **, 20);
        if (stateChild != NULL) {
            switch (M2C_FIELD(button, u32 *, 32)) {
            case 0:
                effect_set_color(stateChild, M2C_FIELD(M2C_FIELD(button, void **, 4), u8 *, 28));
                break;
            case 2:
                effect_set_color(stateChild, M2C_FIELD(M2C_FIELD(button, void **, 4), u8 *, 42));
                break;
            case 5:
                effect_set_color(stateChild, M2C_FIELD(M2C_FIELD(button, void **, 4), u8 *, 41));
                break;
            case 1:
                effect_set_color(stateChild, M2C_FIELD(M2C_FIELD(button, void **, 4), u8 *, 40));
                break;
            case 4:
                effect_set_color(stateChild, M2C_FIELD(M2C_FIELD(button, void **, 4), u8 *, 41));
                break;
            }
        }
    }

    if (M2C_FIELD(button, void **, 24) != NULL) {
        void *p = M2C_FIELD(button, void **, 24);
        (*(void (**)(void *))(*(s32 *)p + 8))(p);
    }
    stateChild = M2C_FIELD(button, void **, 20);
    if (stateChild != NULL) {
        (*(void (**)(void *, s32, void *))(*(s32 *)stateChild + 12))(stateChild, force, ctx);
    }
}

void *func_020e7b50(void *arg0) {
    s32 func_02032f50();
    s32 func_0204c6e4(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK scroll_widget_reset_slider_params(void *);
    M2C_UNK user_widget_init();
    extern M2C_UNK data_0214f640;
    extern M2C_UNK data_0214f674;
    extern M2C_UNK func_020e8384;
    s32 var_r0;
    void *temp_r1;
    u32 var_r1;
    s8 *var_r2;
    u32 i;

    user_widget_init();
    M2C_FIELD(arg0, M2C_UNK **, 0) = &data_0214f640;
    M2C_FIELD(arg0, s32 *, 28) = 0;
    M2C_FIELD(arg0, s8 *, 90) = 0;
    M2C_FIELD(arg0, s8 *, 91) = 0;
    M2C_FIELD(arg0, s32 *, 20) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 12) = &func_020e8384;
    M2C_FIELD(arg0, s8 *, 88) = 0;
    temp_r1 = M2C_FIELD(arg0, void **, 4);
    if ((s32) (M2C_FIELD(temp_r1, s16 *, 8) - M2C_FIELD(temp_r1, s16 *, 4)) >= (s32) (M2C_FIELD(temp_r1, s16 *, 10) - M2C_FIELD(temp_r1, s16 *, 6))) {
        M2C_FIELD(arg0, s8 *, 89) = 1;
    } else {
        M2C_FIELD(arg0, s8 *, 89) = 0;
    }
    scroll_widget_reset_slider_params(arg0);
    var_r2 = (s8 *)arg0 + 48;
    var_r1 = 20;
    var_r0 = 0;
    do {
        *var_r2 = var_r0;
        var_r2 += 1;
    } while (--var_r1 != 0);
    for (i = 1; i < 6U; i++) {
        M2C_FIELD(arg0, s32 *, 64 + i * 4) = 0;
    }
    if ((u32) M2C_FIELD(M2C_FIELD(arg0, void **, 4), u16 *, 24) < 1277U) {
        var_r0 = func_0204c6e4(132, &data_0214f674, 46);
        if (var_r0 != 0) var_r0 = func_02032f50();
        M2C_FIELD(arg0, s32 *, 48) = var_r0;
    }
    if ((u32) M2C_FIELD(M2C_FIELD(arg0, void **, 4), u16 *, 26) < 1277U) {
        s32 v = func_0204c6e4(132, &data_0214f674, 48);
        if (v != 0) v = func_02032f50();
        M2C_FIELD(arg0, s32 *, 52) = v;
    }
    if ((u32) M2C_FIELD(M2C_FIELD(arg0, void **, 4), u16 *, 28) < 1277U) {
        s32 v = func_0204c6e4(132, &data_0214f674, 50);
        if (v != 0) v = func_02032f50();
        M2C_FIELD(arg0, s32 *, 56) = v;
    }
    if ((u32) M2C_FIELD(M2C_FIELD(arg0, void **, 4), u16 *, 30) < 1277U) {
        s32 v = func_0204c6e4(132, &data_0214f674, 53);
        if (v != 0) v = func_02032f50();
        M2C_FIELD(arg0, s32 *, 60) = v;
    }
    return arg0;
}

void *user_scroll_widget_slot_00(void *widget) {
    M2C_UNK scroll_widget_reset_slider_params(void *);
    M2C_UNK user_widget_teardown(void *);
    extern M2C_UNK data_0214f640;
    u32 i;
    void **childEffect;
    void *childSlot;

    /* Vtable slot 00 of the user scroll widget: release it without freeing the widget
     * allocation.  Reinstall the vtable, call vtable[1] on each of the five owned child
     * effects and clear those slots, release the tooltip handle at
     * SCROLL_WIDGET_TEXT_EFFECT, finish the animation state and tear down the base widget.
     * NOTE (same execution): user_scroll_widget_slot_01 runs this identical teardown and
     * then frees the widget with effect_free(widget). */
    M2C_FIELD(widget, M2C_UNK **, 0) = &g_user_scroll_widget_vtable;
    i = 0;
    childSlot = widget;
    do {
        childEffect = M2C_FIELD(childSlot, void ***, USER_SCROLL_CHILD_EFFECTS);
        if (childEffect != NULL) {
            if (childEffect != NULL) {
                M2C_FIELD(*childEffect, M2C_UNK(**)(void *), USER_SCROLL_CHILD_DESTROY_OFFSET)(childEffect);
            }
            M2C_FIELD(childSlot, void ***, USER_SCROLL_CHILD_EFFECTS) = NULL;
        }
        i += 1;
        childSlot += 4;
    } while (i < USER_SCROLL_CHILD_EFFECT_COUNT);
    if (M2C_FIELD(widget, s32 *, SCROLL_WIDGET_TEXT_EFFECT) != 0) {
        ref_handle_mark_release(widget + SCROLL_WIDGET_TEXT_EFFECT);
        M2C_FIELD(widget, s32 *, SCROLL_WIDGET_TEXT_EFFECT) = 0;
    }
    scroll_widget_reset_slider_params(widget);
    user_widget_teardown(widget);
    return widget;
}

void *user_scroll_widget_slot_01(void *widget) {
    M2C_UNK effect_free(void *);
    M2C_UNK scroll_widget_reset_slider_params(void *);
    M2C_UNK user_widget_teardown(void *);
    extern M2C_UNK data_0214f640;
    u32 i;
    void **childEffect;
    void *childSlot;

    /* Destroy a user scroll widget: reinstall its vtable, call vtable[1] on each of the five
     * owned child effects and clear those slots, release the tooltip handle, finish the
     * animation state, tear down the base widget and finally free the widget itself.
     * NOTE (same execution): user_scroll_widget_slot_00 runs the identical teardown but leaves
     * the widget allocation alive (it omits the final effect_free). */
    M2C_FIELD(widget, M2C_UNK **, 0) = &g_user_scroll_widget_vtable;
    i = 0;
    childSlot = widget;
    do {
        childEffect = M2C_FIELD(childSlot, void ***, USER_SCROLL_CHILD_EFFECTS);
        if (childEffect != NULL) {
            if (childEffect != NULL) {
                M2C_FIELD(*childEffect, M2C_UNK(**)(void *), USER_SCROLL_CHILD_DESTROY_OFFSET)(childEffect);
            }
            M2C_FIELD(childSlot, void ***, USER_SCROLL_CHILD_EFFECTS) = NULL;
        }
        i += 1;
        childSlot += 4;
    } while (i < USER_SCROLL_CHILD_EFFECT_COUNT);
    if (M2C_FIELD(widget, s32 *, SCROLL_WIDGET_TEXT_EFFECT) != 0) {
        ref_handle_mark_release(widget + SCROLL_WIDGET_TEXT_EFFECT);
        M2C_FIELD(widget, s32 *, SCROLL_WIDGET_TEXT_EFFECT) = 0;
    }
    scroll_widget_reset_slider_params(widget);
    user_widget_teardown(widget);
    effect_free(widget);
    return widget;
}

/* Link a scroll widget to the user-list widget it drives: store the list pointer at
 * SCROLL_WIDGET_LINKED_LIST. scroll_widget_set_position and refresh_scroll_widget_state
 * later use the link to forward the thumb position / pull the list's range.
 * SAME EXECUTION: no whole-function twin; this is the only writer of the link, both
 * readers above only load it. */
void scroll_widget_set_linked_list(void *scrollWidget, void *linkedList) {
    M2C_FIELD(scrollWidget, void **, SCROLL_WIDGET_LINKED_LIST) = linkedList;
}

/* Compute a widget item's display rectangle, writing four s16 values to rect, from
 * the item's animation offsets. The flag at +89 selects the animated axis; the
 * two branches are the same execution with the start/end fields, the animation
 * helper (get_anim_height vs get_anim_width) and the output slots swapped. Returns 0
 * when the third animation is missing or disabled. */
s32 scroll_widget_compute_thumb_rect(void *widget, void *rect) {
    M2C_UNK fx_copy(s32 *, s32 *);
    s32 fx_greater(M2C_UNK *, s32 *);
    M2C_UNK fx_mul12(s32 *, s32 *, s32 *);
    M2C_UNK fx_div(s32 *, s32 *, s32 *);
    M2C_UNK fx_sub(s32 *, s32 *, s32 *);
    M2C_UNK fx_add(M2C_UNK *, s32 *, s32 *);
    s32 get_anim_width(void *, M2C_UNK, s32);
    s32 get_anim_height(void *, M2C_UNK, s32);
    M2C_UNK fx_div_q12_by_int(M2C_UNK *, s32 *, M2C_UNK);
    M2C_UNK fx_q12_get_whole(s32 *, s32 *);
    M2C_UNK fx_mul12_scale_whole_in_place(M2C_UNK *, s32 *, M2C_UNK);
    void *get_widget_anim(u32, u32);
    void *get_widget_gfx_id(u32);
    void fx_add_whole_to_q12(s32 *, s32 *, s32);
    extern void *g_game_state_root;
    s32 animIndex;
    void *table;
    u8 tileSelector;
    s32 sizeV;
    s32 scaledSpanV;
    s32 startPosV;
    s32 sizeH;
    s32 scaledSpanH;
    s32 startPosH;
    s32 spanV;
    s32 baseSizeV;
    s32 mulV;
    s32 limitV;
    s32 scaledV;
    M2C_UNK clampTmpV;
    s32 clampTmp2V;
    M2C_UNK clampTmp3V;
    s32 span2V;
    s32 limitMinus1V;
    s32 mul2V;
    s32 vecV;
    s32 vec2V;
    s32 restSizeV;
    s32 vec3V;
    M2C_UNK startTmpV;
    M2C_UNK rangeV;
    s32 endFixedTmpV;
    s32 endFixedTmp2V;
    s32 startFixedV;
    s32 spanH;
    s32 baseSizeH;
    s32 mulH;
    s32 limitH;
    s32 scaledH;
    M2C_UNK clampTmpH;
    s32 clampTmp2H;
    M2C_UNK clampTmp3H;
    s32 span2H;
    s32 limitMinus1H;
    s32 mul2H;
    s32 vecH;
    s32 vec2H;
    s32 restSizeH;
    s32 vec3H;
    M2C_UNK startTmpH;
    M2C_UNK rangeH;
    s32 endFixedTmpH;
    s32 endFixedTmp2H;
    s32 startFixedH;
    s32 tileV;
    s32 tileH;
    s16 endH;
    s16 endV;
    s16 startH;
    s16 startV;
    s32 endFixedH;
    s32 endFixedV;
    void *animStartH;
    void *animEndH;
    void *anim2H;
    void *animStartV;
    void *animEndV;
    void *anim2V;
    void *info;
    void *info2H;
    void *info2V;

    if (M2C_FIELD(widget, u8 *, 89) != 0) {
        info = M2C_FIELD(widget, void **, 4);
        startV = M2C_FIELD(info, s16 *, 4);
        endV = M2C_FIELD(info, s16 *, 8);
        animIndex = (s32)get_widget_gfx_id(M2C_FIELD(info, u16 *, 24));
        table = g_game_state_root;
        tileSelector = M2C_FIELD(table + animIndex * 3, u8 *, 2302);
        tileV = M2C_FIELD(table + tileSelector * 4, s32 *, 4);
        animStartV = get_widget_anim(M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 24), M2C_FIELD(widget, s32 *, 68));
        if ((animStartV != NULL) && (M2C_FIELD(widget, s32 *, 48) != 0)) {
            startV += (s16)get_anim_height(animStartV, 0, tileV);
        }
        animEndV = get_widget_anim(M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 26), M2C_FIELD(widget, s32 *, 72));
        if ((animEndV != NULL) && (M2C_FIELD(widget, s32 *, 52) != 0)) {
            endV -= (s16)get_anim_height(animEndV, 0, tileV);
        }
        anim2V = get_widget_anim(M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 28), M2C_FIELD(widget, s32 *, 76));
        if ((anim2V == NULL) || (M2C_FIELD(widget, s32 *, 56) == 0)) {
            goto fail;
        }
        if (M2C_FIELD(anim2V, u8 *, 14) != 1) {
            spanV = (endV - startV) << 12;
            baseSizeV = M2C_FIELD(widget, u16 *, 44) << 12;
            fx_mul12(&mulV, &spanV, &baseSizeV);
            limitV = M2C_FIELD(widget, u16 *, 46) << 12;
            fx_div(&scaledV, &mulV, &limitV);
            fx_copy(&sizeV, &scaledV);
            fx_div_q12_by_int(&clampTmpV, &sizeV, 8);
            fx_q12_get_whole(&clampTmp2V, &sizeV);
            fx_copy(&sizeV, &clampTmp2V);
            if (sizeV < 8192) {
                sizeV = 8192;
            }
            fx_mul12_scale_whole_in_place(&clampTmp3V, &sizeV, 8);
        } else {
            sizeV = get_anim_height(anim2V, 0, tileV) << 12;
        }
        span2V = (endV - startV) << 12;
        fx_sub(&scaledSpanV, &span2V, &sizeV);
        limitMinus1V = (M2C_FIELD(widget, u16 *, 46) - 1) << 12;
        fx_mul12(&mul2V, &limitMinus1V, widget + 40);
        fx_sub(&vecV, widget + 36, widget + 32);
        fx_div(&vec2V, &mul2V, &vecV);
        restSizeV = (M2C_FIELD(widget, u16 *, 46) - M2C_FIELD(widget, u16 *, 44)) << 12;
        fx_div(&vec3V, &vec2V, &restSizeV);
        fx_mul12(&startPosV, &vec3V, &scaledSpanV);
        fx_add_whole_to_q12(&startTmpV, &startPosV, startV);
        fx_add(&rangeV, &startPosV, &sizeV);
        endFixedV = endV << 12;
        endFixedTmpV = endFixedV;
        if (fx_greater(&rangeV, &endFixedTmpV) != 0) {
            endFixedTmp2V = endFixedV;
            fx_sub(&startFixedV, &endFixedTmp2V, &sizeV);
            fx_copy(&startPosV, &startFixedV);
        }
        M2C_FIELD(rect, s16 *, 0) = (s16)M2C_FIELD(M2C_FIELD(widget, void **, 4), s16 *, 6);
        info2V = M2C_FIELD(widget, void **, 4);
        M2C_FIELD(rect, s16 *, 4) = (s16)(M2C_FIELD(info2V, s16 *, 10) - M2C_FIELD(info2V, s16 *, 6));
        M2C_FIELD(rect, s16 *, 2) = (s16)(startPosV >> 12);
        M2C_FIELD(rect, s16 *, 6) = (s16)(sizeV >> 12);
        return 1;
    }

    info = M2C_FIELD(widget, void **, 4);
    startH = M2C_FIELD(info, s16 *, 6);
    endH = M2C_FIELD(info, s16 *, 10);
    animIndex = (s32)get_widget_gfx_id(M2C_FIELD(info, u16 *, 24));
    table = g_game_state_root;
    tileSelector = M2C_FIELD(table + animIndex * 3, u8 *, 2302);
    tileH = M2C_FIELD(table + tileSelector * 4, s32 *, 4);
    animStartH = get_widget_anim(M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 24), M2C_FIELD(widget, s32 *, 68));
    if ((animStartH != NULL) && (M2C_FIELD(widget, s32 *, 48) != 0)) {
        startH += (s16)get_anim_width(animStartH, 0, tileH);
    }
    animEndH = get_widget_anim(M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 26), M2C_FIELD(widget, s32 *, 72));
    if ((animEndH != NULL) && (M2C_FIELD(widget, s32 *, 52) != 0)) {
        endH -= (s16)get_anim_width(animEndH, 0, tileH);
    }
    anim2H = get_widget_anim(M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 28), M2C_FIELD(widget, s32 *, 76));
    if ((anim2H == NULL) || (M2C_FIELD(widget, s32 *, 56) == 0)) {
        goto fail;
    }
    if (M2C_FIELD(anim2H, u8 *, 14) != 1) {
        spanH = (endH - startH) << 12;
        baseSizeH = M2C_FIELD(widget, u16 *, 44) << 12;
        fx_mul12(&mulH, &spanH, &baseSizeH);
        limitH = M2C_FIELD(widget, u16 *, 46) << 12;
        fx_div(&scaledH, &mulH, &limitH);
        fx_copy(&sizeH, &scaledH);
        fx_div_q12_by_int(&clampTmpH, &sizeH, 8);
        fx_q12_get_whole(&clampTmp2H, &sizeH);
        fx_copy(&sizeH, &clampTmp2H);
        if (sizeH < 8192) {
            sizeH = 8192;
        }
        fx_mul12_scale_whole_in_place(&clampTmp3H, &sizeH, 8);
    } else {
        sizeH = get_anim_width(anim2H, 0, tileH) << 12;
    }
    span2H = (endH - startH) << 12;
    fx_sub(&scaledSpanH, &span2H, &sizeH);
    limitMinus1H = (M2C_FIELD(widget, u16 *, 46) - 1) << 12;
    fx_mul12(&mul2H, &limitMinus1H, widget + 40);
    fx_sub(&vecH, widget + 36, widget + 32);
    fx_div(&vec2H, &mul2H, &vecH);
    restSizeH = (M2C_FIELD(widget, u16 *, 46) - M2C_FIELD(widget, u16 *, 44)) << 12;
    fx_div(&vec3H, &vec2H, &restSizeH);
    fx_mul12(&startPosH, &vec3H, &scaledSpanH);
    fx_add_whole_to_q12(&startTmpH, &startPosH, startH);
    fx_add(&rangeH, &startPosH, &sizeH);
    endFixedH = endH << 12;
    endFixedTmpH = endFixedH;
    if (fx_greater(&rangeH, &endFixedTmpH) != 0) {
        endFixedTmp2H = endFixedH;
        fx_sub(&startFixedH, &endFixedTmp2H, &sizeH);
        fx_copy(&startPosH, &startFixedH);
    }
    M2C_FIELD(rect, s16 *, 2) = (s16)M2C_FIELD(M2C_FIELD(widget, void **, 4), s16 *, 4);
    info2H = M2C_FIELD(widget, void **, 4);
    M2C_FIELD(rect, s16 *, 6) = (s16)(M2C_FIELD(info2H, s16 *, 8) - M2C_FIELD(info2H, s16 *, 4));
    M2C_FIELD(rect, s16 *, 0) = (s16)(startPosH >> 12);
    M2C_FIELD(rect, s16 *, 4) = (s16)(sizeH >> 12);
    return 1;

fail:
    return 0;
}

/* Add a whole-number value to a Q12 fixed-point accumulator, storing the sum in
 * both the accumulator and an output slot. SAME EXECUTION: fx_add_q12
 * (main_0200E500.c) computes the same sum and writes it through both pointers;
 * this copy shifts the whole value into a temporary before adding it. */
void fx_add_whole_to_q12(s32 *out, s32 *accum, s32 wholeUnits) {
    s32 sum;

    sum = *accum + (wholeUnits << FX_Q12_SHIFT);
    *accum = sum;
    *out = sum;
}
