/* 21 functions from 0x020E8088 to 0x020E8FBC (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

void widget_map_slide_coord(s32 *out, void *widget, s32 x, s32 y) {
    extern s32 g_game_state_root;
    s32 get_widget_anim(u16, s32);
    s32 get_widget_gfx_id(u16);
    void fx_div_by_whole(void *, void *, s32);
    void fx_sub(void *, void *, void *);
    void fx_mul12(void *, void *, void *);
    void fx_div(void *, void *, void *);
    s32 get_anim_width(s32, s32, s32);
    s32 get_anim_height(s32, s32, s32);
    s32 anim_index;
    void *anim_table;
    u8 frame_kind;
    s32 y_origin;
    s32 y_point;
    s32 y_span;
    s32 y_result;
    s32 x_origin;
    s32 x_point;
    s32 x_span;
    s32 x_result;
    s32 y_input;
    s32 y_scaled_origin;
    s32 y_span_raw;
    s32 y_edge;
    s32 y_distance;
    s32 y_scale;
    s32 y_scaled_distance;
    s32 y_frame_range;
    s32 y_scaled_frame;
    s32 y_frame_end;
    s32 y_frame_offset;
    s32 x_input;
    s32 x_scaled_origin;
    s32 x_span_raw;
    s32 x_edge;
    s32 x_distance;
    s32 x_scale;
    s32 x_scaled_distance;
    s32 x_frame_range;
    s32 x_scaled_frame;
    s32 x_frame_end;
    s32 x_frame_offset;
    s32 y_frame_table;
    s32 x_frame_table;
    s32 anim;
    void *sprite;
    s32 edge_fixed;

    /* Map a widget-local touch coordinate to a fixed-point slide position using the
     * widget's current animation frames. The flag at +89 picks the vertical branch.
     * Both branches have the same execution, differing only in the axis and in the
     * frame-metric helper: get_anim_height and get_anim_width are the same function with
     * different field/offset constants. */
    if (M2C_FIELD(widget, u8 *, SCROLL_WIDGET_VERTICAL) != 0) {
        if ((get_widget_anim(M2C_FIELD(M2C_FIELD(widget, void **, SCROLL_WIDGET_INFO), u16 *, SCROLL_WIDGET_INFO_ANIM_THUMB), M2C_FIELD(widget, s32 *, SCROLL_WIDGET_THUMB_ANIM_STATE)) == 0) ||
            (M2C_FIELD(widget, void **, SCROLL_WIDGET_THUMB_SPRITE) == NULL)) {
            goto fail;
        }
        anim_index = get_widget_gfx_id(M2C_FIELD(M2C_FIELD(widget, void **, SCROLL_WIDGET_INFO), u16 *, SCROLL_WIDGET_INFO_ANIM_THUMB));
        anim_table = (void *)g_game_state_root;
        frame_kind = M2C_FIELD(anim_table + anim_index * GFX_RESOURCE_STRIDE, u8 *, GFX_RESOURCE_ID_OFFSET);
        y_frame_table = M2C_FIELD(anim_table + frame_kind * 4, s32 *, 4);
        y_origin = M2C_FIELD(M2C_FIELD(widget, void **, SCROLL_WIDGET_THUMB_SPRITE), u16 *, SPRITE_UI_H) << SCROLL_WIDGET_POS_SHIFT;
        y_input = y << SCROLL_WIDGET_POS_SHIFT;
        fx_div_by_whole(&y_scaled_origin, &y_origin, 2);
        fx_sub(&y_point, &y_input, &y_scaled_origin);
        sprite = M2C_FIELD(widget, void **, SCROLL_WIDGET_INFO);
        x = M2C_FIELD(sprite, s16 *, USER_WIDGET_RECT_TOP);
        y = M2C_FIELD(sprite, s16 *, USER_WIDGET_RECT_BOTTOM);
        anim = get_widget_anim(M2C_FIELD(sprite, u16 *, SCROLL_WIDGET_INFO_ANIM_START), M2C_FIELD(widget, s32 *, SCROLL_WIDGET_START_ANIM_STATE));
        if ((anim != 0) && (M2C_FIELD(widget, s32 *, SCROLL_WIDGET_START_HANDLE) != 0)) {
            x = (s16)(x + (s16)get_anim_height(anim, 0, y_frame_table));
        }
        edge_fixed = x << SCROLL_WIDGET_POS_SHIFT;
        if (y_point < edge_fixed) {
            y_point = edge_fixed;
        }
        anim = get_widget_anim(M2C_FIELD(M2C_FIELD(widget, void **, SCROLL_WIDGET_INFO), u16 *, SCROLL_WIDGET_INFO_ANIM_END), M2C_FIELD(widget, s32 *, SCROLL_WIDGET_END_ANIM_STATE));
        if ((anim != 0) && (M2C_FIELD(widget, s32 *, SCROLL_WIDGET_END_HANDLE) != 0)) {
            y = (s16)(y - (s16)get_anim_height(anim, 0, y_frame_table));
        }
        anim = get_widget_anim(M2C_FIELD(M2C_FIELD(widget, void **, SCROLL_WIDGET_INFO), u16 *, SCROLL_WIDGET_INFO_ANIM_THUMB), M2C_FIELD(widget, s32 *, SCROLL_WIDGET_THUMB_ANIM_STATE));
        if ((anim == 0) || (M2C_FIELD(widget, void **, SCROLL_WIDGET_THUMB_SPRITE) == NULL)) {
            goto fail;
        }
        y_span_raw = (y - x) << SCROLL_WIDGET_POS_SHIFT;
        fx_sub(&y_span, &y_span_raw, &y_origin);
        y_edge = edge_fixed;
        fx_sub(&y_distance, &y_point, &y_edge);
        fx_sub(&y_scale, (u8 *)widget + SCROLL_WIDGET_MAX_POS, (u8 *)widget + SCROLL_WIDGET_MIN_POS);
        fx_mul12(&y_scaled_distance, &y_distance, &y_scale);
        y_frame_range = (M2C_FIELD(widget, u16 *, SCROLL_WIDGET_SLIDER_COUNT) - M2C_FIELD(widget, u16 *, SCROLL_WIDGET_SLIDER_START)) << SCROLL_WIDGET_POS_SHIFT;
        fx_mul12(&y_scaled_frame, &y_scaled_distance, &y_frame_range);
        y_frame_end = M2C_FIELD(widget, u16 *, SCROLL_WIDGET_SLIDER_COUNT) << SCROLL_WIDGET_POS_SHIFT;
        fx_mul12(&y_frame_offset, &y_frame_end, &y_span);
        fx_div(&y_result, &y_scaled_frame, &y_frame_offset);
        *out = y_result;
        return;
    }
    if ((get_widget_anim(M2C_FIELD(M2C_FIELD(widget, void **, SCROLL_WIDGET_INFO), u16 *, SCROLL_WIDGET_INFO_ANIM_THUMB), M2C_FIELD(widget, s32 *, SCROLL_WIDGET_THUMB_ANIM_STATE)) == 0) ||
        (M2C_FIELD(widget, void **, SCROLL_WIDGET_THUMB_SPRITE) == NULL)) {
        goto fail;
    }
    anim_index = get_widget_gfx_id(M2C_FIELD(M2C_FIELD(widget, void **, SCROLL_WIDGET_INFO), u16 *, SCROLL_WIDGET_INFO_ANIM_THUMB));
    anim_table = (void *)g_game_state_root;
    frame_kind = M2C_FIELD(anim_table + anim_index * GFX_RESOURCE_STRIDE, u8 *, GFX_RESOURCE_ID_OFFSET);
    x_frame_table = M2C_FIELD(anim_table + frame_kind * 4, s32 *, 4);
    x_origin = M2C_FIELD(M2C_FIELD(widget, void **, SCROLL_WIDGET_THUMB_SPRITE), u16 *, SPRITE_UI_W) << SCROLL_WIDGET_POS_SHIFT;
    x_input = x << SCROLL_WIDGET_POS_SHIFT;
    fx_div_by_whole(&x_scaled_origin, &x_origin, 2);
    fx_sub(&x_point, &x_input, &x_scaled_origin);
    sprite = M2C_FIELD(widget, void **, SCROLL_WIDGET_INFO);
    x = M2C_FIELD(sprite, s16 *, USER_WIDGET_RECT_LEFT);
    y = M2C_FIELD(sprite, s16 *, USER_WIDGET_RECT_RIGHT);
    anim = get_widget_anim(M2C_FIELD(sprite, u16 *, SCROLL_WIDGET_INFO_ANIM_START), M2C_FIELD(widget, s32 *, SCROLL_WIDGET_START_ANIM_STATE));
    if ((anim != 0) && (M2C_FIELD(widget, s32 *, SCROLL_WIDGET_START_HANDLE) != 0)) {
        x = (s16)(x + (s16)get_anim_width(anim, 0, x_frame_table));
    }
    edge_fixed = x << SCROLL_WIDGET_POS_SHIFT;
    if (x_point < edge_fixed) {
        x_point = edge_fixed;
    }
    anim = get_widget_anim(M2C_FIELD(M2C_FIELD(widget, void **, SCROLL_WIDGET_INFO), u16 *, SCROLL_WIDGET_INFO_ANIM_END), M2C_FIELD(widget, s32 *, SCROLL_WIDGET_END_ANIM_STATE));
    if ((anim != 0) && (M2C_FIELD(widget, s32 *, SCROLL_WIDGET_END_HANDLE) != 0)) {
        y = (s16)(y - (s16)get_anim_width(anim, 0, x_frame_table));
    }
    anim = get_widget_anim(M2C_FIELD(M2C_FIELD(widget, void **, SCROLL_WIDGET_INFO), u16 *, SCROLL_WIDGET_INFO_ANIM_THUMB), M2C_FIELD(widget, s32 *, SCROLL_WIDGET_THUMB_ANIM_STATE));
    if ((anim == 0) || (M2C_FIELD(widget, void **, SCROLL_WIDGET_THUMB_SPRITE) == NULL)) {
        goto fail;
    }
    x_span_raw = (y - x) << SCROLL_WIDGET_POS_SHIFT;
    fx_sub(&x_span, &x_span_raw, &x_origin);
    x_edge = edge_fixed;
    fx_sub(&x_distance, &x_point, &x_edge);
    fx_sub(&x_scale, (u8 *)widget + SCROLL_WIDGET_MAX_POS, (u8 *)widget + SCROLL_WIDGET_MIN_POS);
    fx_mul12(&x_scaled_distance, &x_distance, &x_scale);
    x_frame_range = (M2C_FIELD(widget, u16 *, SCROLL_WIDGET_SLIDER_COUNT) - M2C_FIELD(widget, u16 *, SCROLL_WIDGET_SLIDER_START)) << SCROLL_WIDGET_POS_SHIFT;
    fx_mul12(&x_scaled_frame, &x_scaled_distance, &x_frame_range);
    x_frame_end = M2C_FIELD(widget, u16 *, SCROLL_WIDGET_SLIDER_COUNT) << SCROLL_WIDGET_POS_SHIFT;
    fx_mul12(&x_frame_offset, &x_frame_end, &x_span);
    fx_div(&x_result, &x_scaled_frame, &x_frame_offset);
    *out = x_result;
    return;
fail:
    *out = M2C_FIELD(widget, s32 *, SCROLL_WIDGET_POS);
}

void scroll_widget_reset_slider_params(void *widget) {
    void scroll_widget_set_slider_params(void *, s32 *, s32 *, s32 *, u16, u16);
    s32 minPos;
    s32 maxPos;
    s32 pos;

    /* Reset a scroll widget's slider state: zero the Q12 minimum, maximum and current
     * thumb position via scroll_widget_set_slider_params (which also raises the info
     * object's dirty bit) and clear the linked user-list pointer at
     * SCROLL_WIDGET_LINKED_LIST.
     * Same execution: no byte-identical whole-function twin is known;
     * scroll_widget_set_slider_params itself shares its body with
     * item_view_set_transform (main_020ACCFC.c). */
    minPos = 0;
    maxPos = 0;
    pos = 0;
    scroll_widget_set_slider_params(widget, &minPos, &maxPos, &pos, 0, 0);
    M2C_FIELD(widget, s32 *, SCROLL_WIDGET_LINKED_LIST) = 0;
}

/*
 * Sets a scroll widget's slider parameters: copies the fixed-point minimum,
 * maximum and current thumb position from the three pointers, stores the u16
 * slider start/count and raises SCROLL_WIDGET_DIRTY on the widget's info object.
 * scroll_widget_reset_slider_params calls this with all zeros to reset a widget.
 * NOTE (same execution): item_view_set_transform (main_020ACCFC.c) has the same
 * body, but fixes the two u16 fields to 1 / an angle instead of taking them
 * as arguments.
 */
void scroll_widget_set_slider_params(void *widget, s32 *minPosPtr, s32 *maxPosPtr, s32 *posPtr, u16 sliderStart, u16 sliderCount) {
    M2C_UNK fx_copy(s32, s32 *);
    s32 minPos, maxPos, pos;
    u8 *infoFlags;

    minPos = *minPosPtr;
    fx_copy((s32)((u8 *)widget + SCROLL_WIDGET_MIN_POS), &minPos);
    maxPos = *maxPosPtr;
    fx_copy((s32)((u8 *)widget + SCROLL_WIDGET_MAX_POS), &maxPos);
    pos = *posPtr;
    fx_copy((s32)((u8 *)widget + SCROLL_WIDGET_POS), &pos);
    *(u16 *)((u8 *)widget + SCROLL_WIDGET_SLIDER_START) = sliderStart;
    *(u16 *)((u8 *)widget + SCROLL_WIDGET_SLIDER_COUNT) = sliderCount;
    infoFlags = *(u8 **)((u8 *)widget + SCROLL_WIDGET_INFO);
    *infoFlags |= SCROLL_WIDGET_DIRTY;
}

/* Hit-test a scroll widget at (x, y): 0 = no part, 1 = start handle, 2 = end
 * handle, 3 = thumb (also the fallback when the point is off the bar while thumb
 * mode 3 is set), 4 = past the start handle, 5 = past the end handle. The vertical
 * flag at +89 swaps which coordinate/axis the handle bounds are tested against. */
s32 scroll_widget_hit_test(void *widget, s32 x, s32 y) {
    s32 get_widget_anim(u16, s32);
    register u8 pastStart;
    u8 verticalThumb;
    register s32 verticalStart;
    u8 verticalEnd;
    void *info, *endHandle, *thumb, *startHandle;
    info = M2C_FIELD(widget, void **, SCROLL_WIDGET_INFO);
    if (x >= (s32)M2C_FIELD(info, s16 *, USER_WIDGET_RECT_LEFT))
        goto inBounds;
    goto offBar;
inBounds:
    if (x > (s32)M2C_FIELD(info, s16 *, USER_WIDGET_RECT_RIGHT))
        goto offBar;
    if (y < (s32)M2C_FIELD(info, s16 *, USER_WIDGET_RECT_TOP))
        goto offBar;
    if (y > (s32)M2C_FIELD(info, s16 *, USER_WIDGET_RECT_BOTTOM))
        goto offBar;
    if (get_widget_anim(M2C_FIELD(info, u16 *, SCROLL_WIDGET_INFO_ANIM_END), M2C_FIELD(widget, s32 *, SCROLL_WIDGET_END_ANIM_STATE)) != 0) {
        endHandle = M2C_FIELD(widget, void **, SCROLL_WIDGET_END_HANDLE);
        if (endHandle != NULL) {
            verticalEnd = (*(volatile u8 *)((u8 *)widget + SCROLL_WIDGET_VERTICAL));
            if (verticalEnd != 0 && y >= (s32)M2C_FIELD(endHandle, s16 *, SPRITE_UI_Y))
                return 2;
            if (verticalEnd == 0 && x >= (s32)M2C_FIELD(endHandle, s16 *, SPRITE_UI_X))
                return 2;
            goto checkThumb;
        }
    }
checkThumb:
    if (get_widget_anim(M2C_FIELD(M2C_FIELD(widget, void **, SCROLL_WIDGET_INFO), u16 *, SCROLL_WIDGET_INFO_ANIM_THUMB), M2C_FIELD(widget, s32 *, SCROLL_WIDGET_THUMB_ANIM_STATE)) != 0) {
        thumb = M2C_FIELD(widget, void **, SCROLL_WIDGET_THUMB_SPRITE);
        if (thumb != NULL) {
            verticalThumb = (*(volatile u8 *)((u8 *)widget + SCROLL_WIDGET_VERTICAL));
            if (verticalThumb != 0 && y > (s32)(M2C_FIELD(thumb, s16 *, SPRITE_UI_Y) + M2C_FIELD(thumb, u16 *, SPRITE_UI_H)))
                return 5;
            if (verticalThumb == 0 && x > (s32)(M2C_FIELD(thumb, s16 *, SPRITE_UI_X) + M2C_FIELD(thumb, u16 *, SPRITE_UI_W)))
                return 5;
            if (verticalThumb != 0 && y >= (s32)M2C_FIELD(thumb, s16 *, SPRITE_UI_Y))
                return 3;
            if (verticalThumb == 0 && x >= (s32)M2C_FIELD(thumb, s16 *, SPRITE_UI_X))
                return 3;
            goto checkStart;
        }
    }
checkStart:
    if (get_widget_anim(M2C_FIELD(M2C_FIELD(widget, void **, SCROLL_WIDGET_INFO), u16 *, SCROLL_WIDGET_INFO_ANIM_START), M2C_FIELD(widget, s32 *, SCROLL_WIDGET_START_ANIM_STATE)) != 0) {
        startHandle = M2C_FIELD(widget, void **, SCROLL_WIDGET_START_HANDLE);
        if (startHandle != NULL) {
            pastStart = 0;
            verticalStart = M2C_FIELD(widget, u8 *, SCROLL_WIDGET_VERTICAL);
            if (verticalStart != 0 && y > (s32)(M2C_FIELD(startHandle, s16 *, SPRITE_UI_Y) + M2C_FIELD(startHandle, u16 *, SPRITE_UI_H)))
                pastStart = 1;
            if (verticalStart == 0 && x > (s32)(M2C_FIELD(startHandle, s16 *, SPRITE_UI_X) + M2C_FIELD(startHandle, u16 *, SPRITE_UI_W)))
                pastStart = 1;
            if (pastStart != 0) {
                if (M2C_FIELD(widget, void **, SCROLL_WIDGET_THUMB_SPRITE) == NULL)
                    goto ret0;
                return 4;
            }
            return 1;
        }
    }
    goto ret0;
offBar:
    if (M2C_FIELD(widget, u8 *, SCROLL_WIDGET_THUMB3_FLAG) == 0)
        goto ret0;
    return 3;
ret0:
    return 0;
}

/* Handles a UI input event for a scroll widget: d-pad directions navigate a linked
 * menu tree or page the thumb (up/left back, down/right forward), while button
 * events create/dismiss the text tooltip. Returns 1 for a handled scroll/button
 * press, 4 while the tooltip is active, and 0 otherwise.
 * NOTE (same execution): find_similar found no whole-function twin. The sibling
 * user_list_widget_handle_input (list-widget input handler) has the same switch skeleton but steps a
 * scroll thumb instead of paging the widget, so its execution differs. */
s32 scroll_widget_handle_input(void *widget, void *event, M2C_UNK unused, u16 mode) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    s32 menu_input_is_accept(void *);
    s32 menu_input_is_cancel(void *);
    void scroll_widget_page_step(void *, u32);
    void scroll_widget_set_thumb_mode(void *, u16);
    s32 menu_tree_handle_direction(void *, void *);
    extern M2C_UNK data_0214f674;
    extern M2C_UNK scroll_widget_tooltip_event_handler;
    s32 eventKind, result;
    result = 0;
    if (M2C_FIELD(M2C_FIELD(widget, void **, SCROLL_WIDGET_INFO), u8 *, 32) != 0 && (u32)M2C_FIELD(widget, u16 *, SCROLL_WIDGET_SLIDER_START) >= (u32)M2C_FIELD(widget, u16 *, SCROLL_WIDGET_SLIDER_COUNT))
        return 0;
    eventKind = M2C_FIELD(event, s32 *, UI_INPUT_EVENT_KIND);
    switch (eventKind) {
    case UI_INPUT_DIRECTION:
        result = menu_tree_handle_direction(widget, event);
        if (result == 0) {
            if (M2C_FIELD(widget, u8 *, SCROLL_WIDGET_VERTICAL) != 0) {
                if ((M2C_FIELD(event, u8 *, UI_INPUT_EVENT_KEY_A) != 0 && M2C_FIELD(event, s32 *, UI_INPUT_EVENT_PADBIT) == PAD_BUTTON_UP) ||
                    (M2C_FIELD(event, u8 *, UI_INPUT_EVENT_KEY_B) != 0 && M2C_FIELD(event, s32 *, UI_INPUT_EVENT_PADBIT) == PAD_BUTTON_UP)) {
                    scroll_widget_page_step(widget, 1);
                    result = 1;
                }
                if ((M2C_FIELD(event, u8 *, UI_INPUT_EVENT_KEY_A) != 0 && M2C_FIELD(event, s32 *, UI_INPUT_EVENT_PADBIT) == PAD_BUTTON_DOWN) ||
                    (M2C_FIELD(event, u8 *, UI_INPUT_EVENT_KEY_B) != 0 && M2C_FIELD(event, s32 *, UI_INPUT_EVENT_PADBIT) == PAD_BUTTON_DOWN)) {
                    scroll_widget_page_step(widget, 2);
                    result = 1;
                }
            } else {
                if ((M2C_FIELD(event, u8 *, UI_INPUT_EVENT_KEY_A) != 0 && M2C_FIELD(event, s32 *, UI_INPUT_EVENT_PADBIT) == PAD_BUTTON_LEFT) ||
                    (M2C_FIELD(event, u8 *, UI_INPUT_EVENT_KEY_B) != 0 && M2C_FIELD(event, s32 *, UI_INPUT_EVENT_PADBIT) == PAD_BUTTON_LEFT)) {
                    scroll_widget_page_step(widget, 1);
                    result = 1;
                }
                if ((M2C_FIELD(event, u8 *, UI_INPUT_EVENT_KEY_A) != 0 && M2C_FIELD(event, s32 *, UI_INPUT_EVENT_PADBIT) == PAD_BUTTON_RIGHT) ||
                    (M2C_FIELD(event, u8 *, UI_INPUT_EVENT_KEY_B) != 0 && M2C_FIELD(event, s32 *, UI_INPUT_EVENT_PADBIT) == PAD_BUTTON_RIGHT)) {
                    scroll_widget_page_step(widget, 2);
                    result = 1;
                }
            }
        }
        break;
    case UI_INPUT_BUTTON:
        if (menu_input_is_accept(event)) {
            if (M2C_FIELD(widget, s32 *, SCROLL_WIDGET_TEXT_EFFECT) == 0)
                M2C_FIELD(widget, s32 *, SCROLL_WIDGET_TEXT_EFFECT) = create_menu_entry(GetTextBuffer(), 1, &scroll_widget_tooltip_event_handler, widget, &data_0214f674, SCROLL_WIDGET_TOOLTIP_MSG);
            if (M2C_FIELD(widget, u16 *, SCROLL_WIDGET_THUMB_MODE) != 3)
                scroll_widget_set_thumb_mode(widget, mode);
            if (M2C_FIELD(widget, u8 *, SCROLL_WIDGET_THUMB3_FLAG) != 0)
                result = 4;
        } else if (menu_input_is_cancel(event)) {
            scroll_widget_set_thumb_mode(widget, 0);
            scroll_widget_page_step(widget, mode);
            M2C_FIELD(widget, u8 *, SCROLL_WIDGET_THUMB3_FLAG) = 0;
            result = 1;
        }
        break;
    }
    return result;
}

/* Draws a scroll widget: refreshes the focus/state flags, positions the two end
 * handles, the thumb and the filled track, then releases the temporary effects.
 * Naming only: this has the same execution as the original. The vertical branch
 * (widget+89) and the horizontal branch run the same algorithm with the axes
 * swapped, just like get_anim_height (vertical) and get_anim_width (horizontal). */
void user_scroll_widget_slot_03(void *widget, s32 force) {
    extern s32 g_game_state_root;
    void *get_active_widget(void);
    s32 get_widget_anim(u16, s32);
    s32 get_widget_gfx_id(u16);
    s32 get_anim_height(s32, s32, s32);
    s32 get_anim_width(s32, s32, s32);
    M2C_UNK sprite_ui_engine_set_anim(void **, void *, s32, s32);
    void sprite_ui_engine_set_shade(void *, s32);
    void user_list_set_selection_flag(void *, u8);
    s32 scroll_widget_compute_thumb_rect(void *, s16 *);
    s32 refresh_scroll_widget_state(void *);
    s16 rect[4];
    void *d_table;
    register void *info;
    s32 startAnim;
    u32 endAnim;
    s32 value, extent, idx, state;
    s16 fillStart, fillEnd;
    u8 *p;

    if (M2C_FIELD(widget, u8 *, 91)) {
        value = (get_active_widget() == widget);
        if (M2C_FIELD(widget, u8 *, 90) != value) {
            info = M2C_FIELD(widget, void **, 28);
            if (info && M2C_FIELD(info, void **, 4)) {
                M2C_FIELD(widget, u8 *, 90) = !M2C_FIELD(widget, u8 *, 90);
                info = M2C_FIELD(widget, void **, 28);
                p = M2C_FIELD(info, u8 **, 4);
                if ((p ? ((u32)(*p << 24) >> 28) : 14) == 13)
                    user_list_set_selection_flag(info, M2C_FIELD(widget, u8 *, 90));
            }
        }
    }
    refresh_scroll_widget_state(widget);
    if (force == 0 && ((u32)(M2C_FIELD(M2C_FIELD(widget, void **, 4), u8 *, 0) << 29) >> 31) == 0)
        goto finish;
    info = M2C_FIELD(widget, void **, 4);
    {
        s16 top = M2C_FIELD(info, s16 *, 4);
        s16 bottom = M2C_FIELD(info, s16 *, 8);
        s16 right = M2C_FIELD(info, s16 *, 10);
        s16 height = bottom - top;
        s16 left = M2C_FIELD(info, s16 *, 6);
        s16 width = right - left;
        rect[0] = left;
        rect[1] = top;
        rect[2] = width;
        rect[3] = height;
    }
    info = M2C_FIELD(widget, void **, 4);
    fillStart = M2C_FIELD(info, s16 *, 4);
    fillEnd = M2C_FIELD(info, s16 *, 8);

    startAnim = get_widget_anim(M2C_FIELD(info, u16 *, 24), M2C_FIELD(widget, s32 *, 68));
    if (startAnim && M2C_FIELD(widget, void **, 48)) {
        u32 tile;
        idx = get_widget_gfx_id(M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 24));
        d_table = (void *)g_game_state_root;
        tile = *(u32 *)(d_table + *(u8 *)(d_table + idx * 3 + 2302) * 4 + 4);
        if (M2C_FIELD(widget, u8 *, 89)) {
            rect[1] = M2C_FIELD(M2C_FIELD(widget, void **, 4), s16 *, 4);
            extent = get_anim_height(startAnim, 0, tile);
            rect[3] = extent;
            fillStart = rect[1] + (u16)rect[3];
        } else {
            rect[0] = M2C_FIELD(M2C_FIELD(widget, void **, 4), s16 *, 6);
            extent = get_anim_width(startAnim, 0, tile);
            rect[2] = extent;
            fillStart = rect[0] + (u16)rect[2];
        }
        sprite_ui_engine_set_anim((void **)M2C_FIELD(widget, void **, 48), rect, startAnim, tile);
    }

    endAnim = get_widget_anim(M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 26), M2C_FIELD(widget, s32 *, 72));
    if (endAnim && M2C_FIELD(widget, void **, 52)) {
        u32 tile;
        idx = get_widget_gfx_id(M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 26));
        d_table = (void *)g_game_state_root;
        tile = *(u32 *)(d_table + *(u8 *)(d_table + idx * 3 + 2302) * 4 + 4);
        info = M2C_FIELD(widget, void **, 4);
        if (M2C_FIELD(widget, u8 *, 89)) {
            extent = get_anim_height(endAnim, 0, tile);
            rect[1] = M2C_FIELD(info, s16 *, 8) - extent;
            rect[3] = get_anim_height(endAnim, 0, tile);
            fillEnd = rect[1];
        } else {
            extent = get_anim_width(endAnim, 0, tile);
            rect[0] = M2C_FIELD(info, s16 *, 10) - extent;
            rect[2] = get_anim_width(endAnim, 0, tile);
            fillEnd = rect[0];
        }
        sprite_ui_engine_set_anim((void **)M2C_FIELD(widget, void **, 52), rect, endAnim, tile);
    }

    if (scroll_widget_compute_thumb_rect(widget, rect)) {
        u32 tile;
        idx = get_widget_gfx_id(M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 28));
        d_table = (void *)g_game_state_root;
        tile = *(u32 *)(d_table + *(u8 *)(d_table + idx * 3 + 2302) * 4 + 4);
        state = M2C_FIELD(widget, s32 *, 76);
        extent = (get_active_widget() == widget);
        if (extent)
            state = 1;
        value = get_widget_anim(M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 28), state);
        sprite_ui_engine_set_anim((void **)M2C_FIELD(widget, void **, 56), rect, value, tile);
        sprite_ui_engine_set_shade(M2C_FIELD(widget, void **, 56), 3);
    }

    if (M2C_FIELD(widget, void **, 60) &&
        (value = get_widget_anim(M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 30), M2C_FIELD(widget, s32 *, 80))) &&
        M2C_FIELD(widget, void **, 60)) {
        u32 tile;
        idx = get_widget_gfx_id(M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 30));
        d_table = (void *)g_game_state_root;
        tile = *(u32 *)(d_table + *(u8 *)(d_table + idx * 3 + 2302) * 4 + 4);
        if (M2C_FIELD(widget, u8 *, 89)) {
            rect[1] = fillStart;
            rect[3] = fillEnd - rect[1];
        } else {
            rect[0] = fillStart;
            rect[2] = fillEnd - rect[0];
        }
        sprite_ui_engine_set_anim((void **)M2C_FIELD(widget, void **, 60), rect, value, tile);
    }

finish:
    if (!M2C_FIELD(M2C_FIELD(widget, void **, 4), u8 *, 32) || M2C_FIELD(widget, u16 *, 44) < M2C_FIELD(widget, u16 *, 46)) {
        register void *ptr;
        extent = 0;
        ptr = widget;
        for (; extent < 5U; extent++) {
            void *o = *(void **)((u8 *)ptr + 48);
            if (o) {
                void (**v)(void ***) = *(void (***)(void ***))o;
                v[2](o);
            }
            ptr = (u8 *)ptr + 4;
        }
    }
    info = M2C_FIELD(widget, void **, 4);
    *(u8 *)info &= ~4;
}

void option_item_set_q12_value(void *optionItem, s32 *valueQ12) {
    M2C_UNK fx_copy(s32, s32 *);
    s32 value;
    u8 *infoFlags;

    /* Write a Q12 fixed-point value into an option item's SCROLL_WIDGET_POS field and raise
     * the SCROLL_WIDGET_DIRTY bit on the info object at SCROLL_WIDGET_INFO (option items use
     * the scroll-widget layout). No byte-identical twin (find_similar found none); the
     * fx_copy-into-SCROLL_WIDGET_POS/dirty tail is shared with scroll_widget_set_position
     * and scroll_widget_page_step, which differ in their surrounding control flow. */
    value = *valueQ12;
    fx_copy(optionItem + SCROLL_WIDGET_POS, &value);
    infoFlags = M2C_FIELD(optionItem, u8 **, SCROLL_WIDGET_INFO);
    *infoFlags |= SCROLL_WIDGET_DIRTY;
}

/* Refreshes a scroll widget's slider range and thumb position from the user-list widget
 * linked at SCROLL_WIDGET_LINKED_LIST. When that list's descriptor is UI_WIDGET_KIND_SELECT,
 * clears SCROLL_WIDGET_MIN_POS, re-derives MAX_POS/SLIDER_COUNT from the list item count,
 * copies the list's widget item count and visible offset into SLIDER_START/POS (in Q12),
 * and returns 1 with SCROLL_WIDGET_DIRTY raised if any field changed (0 if no list linked).
 * NOTE (same execution): the UI_WIDGET_KIND_SELECT kind check is shared with
 * scroll_widget_set_position, scroll_widget_page_step and user_scroll_widget_slot_03, but
 * they then update different state; find_similar found no whole-function twin. */
s32 refresh_scroll_widget_state(void *widget) {
    s32 currentMaxPos;
    u32 itemCount;
    u32 listKind;
    u32 visibleOffset;
    s32 changed;
    void *listInfo;
    u8 *infoFlags;
    u8 sliderStart;
    void *list;
    unsigned int currentPos;
    s32 rawCount;

    list = M2C_FIELD(widget, void **, SCROLL_WIDGET_LINKED_LIST);
    if ((list == NULL) || (listInfo = M2C_FIELD(list, void **, USER_LIST_HIT_INFO), (listInfo == NULL))) {
        return 0;
    }
    changed = 0;
    if (listInfo != NULL) {
        listKind = (u32)(M2C_FIELD(listInfo, u8 *, 0) << 24) >> 28;
    } else {
        listKind = UI_WIDGET_KIND_NONE;
    }
    if (listKind == UI_WIDGET_KIND_SELECT) {
        if (M2C_FIELD(widget, s32 *, SCROLL_WIDGET_MIN_POS) != 0) {
            changed = 1;
            M2C_FIELD(widget, s32 *, SCROLL_WIDGET_MIN_POS) = 0;
        }
        rawCount = M2C_FIELD(list, s32 *, USER_LIST_HIT_COUNT);
        currentMaxPos = *(volatile s32 *)((u8 *)widget + SCROLL_WIDGET_MAX_POS);
        itemCount = (u32)(rawCount << 24) >> 24;
        if ((currentMaxPos != ((itemCount - 1) << SCROLL_WIDGET_POS_SHIFT)) || (M2C_FIELD(widget, u16 *, SCROLL_WIDGET_SLIDER_COUNT) != itemCount)) {
            changed = 1;
            M2C_FIELD(widget, s32 *, SCROLL_WIDGET_MAX_POS) = (itemCount - 1) * SCROLL_WIDGET_POS_ONE;
            M2C_FIELD(widget, u16 *, SCROLL_WIDGET_SLIDER_COUNT) = (u16)(u8)M2C_FIELD(list, s32 *, USER_LIST_HIT_COUNT);
        }
        sliderStart = M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), u8 *, USER_LIST_WIDGET_ITEM_COUNT);
        if (M2C_FIELD(widget, u16 *, SCROLL_WIDGET_SLIDER_START) != sliderStart) {
            changed = 1;
            M2C_FIELD(widget, u16 *, SCROLL_WIDGET_SLIDER_START) = (u16)sliderStart;
        }
        visibleOffset = M2C_FIELD(list, s8 *, USER_LIST_VISIBLE_OFFSET);
        currentPos = *(volatile s32 *)((u8 *)widget + SCROLL_WIDGET_POS);
        if (currentPos != (visibleOffset << SCROLL_WIDGET_POS_SHIFT)) {
            changed = 1;
            M2C_FIELD(widget, s32 *, SCROLL_WIDGET_POS) = visibleOffset << (unsigned)SCROLL_WIDGET_POS_SHIFT;
        }
    }
    if (changed) {
        infoFlags = M2C_FIELD(widget, u8 **, SCROLL_WIDGET_INFO);
        *infoFlags |= SCROLL_WIDGET_DIRTY;
    }
    return changed;
}
/* Steps a scroll widget's value by one page: modes 1/4 move back (clamped at the
 * minimum), modes 2/5 move forward (clamped at the maximum), 0/3 do nothing. A
 * widget with a linked scroll bar instead steps that bar's thumb and resyncs.
 * Cases 1/4 share execution, as do 2/5; no separate function has this body. */
void scroll_widget_page_step(void *widget, u32 stepMode) {
    s32 backRange, backSpan, backStep, backCandidate, minPos;
    s32 backSpan2, backRange2, backStep2, backCandidate2, backResult;
    s32 fwdRange, fwdSpan, fwdStep, fwdCandidate, maxPos;
    s32 fwdSpan2, fwdRange2, fwdStep2, fwdCandidate2, fwdResult;
    s32 *chosen;
    u32 infoMode;
    void *linkedInfo;
    u8 *flags;
    linkedInfo = M2C_FIELD(widget, void **, 28);
    if (linkedInfo != NULL) {
        flags = M2C_FIELD(linkedInfo, u8 **, 4);
        if (flags == NULL)
            return;
        if (flags != NULL)
            infoMode = (u32)(*flags << 24) >> 28;
        else
            infoMode = 14;
        if (infoMode == 13) {
            switch (stepMode) {
            case 0:
            case 3:
                break;
            case 1:
            case 4:
                scroll_thumb_step_back(linkedInfo, 1, M2C_FIELD(M2C_FIELD(widget, void **, 4), u8 *, 33) == 0);
                break;
            case 2:
            case 5:
                scroll_thumb_step_forward(linkedInfo, 1, M2C_FIELD(M2C_FIELD(widget, void **, 4), u8 *, 33) == 0);
                break;
            }
            flags = M2C_FIELD(widget, u8 **, 4);
            *flags |= 4;
        }
        refresh_scroll_widget_state(widget);
        return;
    }
    switch (stepMode) {
    case 0:
    case 3:
        break;
    case 1:
    case 4:
        fx_sub(&backRange, (u8 *)widget + 36, (u8 *)widget + 32);
        backSpan = (M2C_FIELD(widget, u16 *, 46) - 1) << 12;
        fx_div(&backStep, &backRange, &backSpan);
        fx_sub(&backCandidate, (u8 *)widget + 40, &backStep);
        minPos = M2C_FIELD(widget, s32 *, 32);
        if (fx_greater(&backCandidate, &minPos) != 0) {
            backSpan2 = (M2C_FIELD(widget, u16 *, 46) - 1) << 12;
            fx_sub(&backRange2, (u8 *)widget + 36, (u8 *)widget + 32);
            fx_div(&backStep2, &backRange2, &backSpan2);
            fx_sub(&backCandidate2, (u8 *)widget + 40, &backStep2);
            chosen = &backCandidate2;
        } else
            chosen = (s32 *)((u8 *)widget + 32);
        backResult = *chosen;
        fx_copy((u8 *)widget + 40, &backResult);
        break;
    case 2:
    case 5:
        fx_sub(&fwdRange, (u8 *)widget + 36, (u8 *)widget + 32);
        fwdSpan = (M2C_FIELD(widget, u16 *, 46) - 1) << 12;
        fx_div(&fwdStep, &fwdRange, &fwdSpan);
        fx_add(&fwdCandidate, (u8 *)widget + 40, &fwdStep);
        maxPos = M2C_FIELD(widget, s32 *, 36);
        if (fx_less(&fwdCandidate, &maxPos) != 0) {
            fwdSpan2 = (M2C_FIELD(widget, u16 *, 46) - 1) << 12;
            fx_sub(&fwdRange2, (u8 *)widget + 36, (u8 *)widget + 32);
            fx_div(&fwdStep2, &fwdRange2, &fwdSpan2);
            fx_add(&fwdCandidate2, (u8 *)widget + 40, &fwdStep2);
            chosen = &fwdCandidate2;
        } else
            chosen = (s32 *)((u8 *)widget + 36);
        fwdResult = *chosen;
        fx_copy((u8 *)widget + 40, &fwdResult);
        break;
    }
    flags = M2C_FIELD(widget, u8 **, 4);
    *flags |= 4;
}

/* Applies a Q12 fixed-point thumb position to a scroll widget. If the widget is linked to a
 * user-list widget at SCROLL_WIDGET_LINKED_LIST, the value is converted to a row index and
 * forwarded there (only when the list's info kind is UI_WIDGET_KIND_SELECT); otherwise it is
 * clamped to [SCROLL_WIDGET_MIN_POS, SCROLL_WIDGET_MAX_POS], stored at SCROLL_WIDGET_POS and
 * the info object marked dirty.
 * NOTE (same execution): no byte-identical twin (find_similar found none);
 * option_item_set_q12_value and scroll_widget_page_step share the clamp/fx_copy tail. */
void scroll_widget_set_position(void *widget, s32 *pos) {
    s32 fx_greater(s32 *, s32 *);
    s32 fx_less(s32 *, s32 *);
    M2C_UNK user_list_scroll_to_index(void *, u8, M2C_UNK);
    s32 minPos;
    s32 clampedMin;
    s32 maxPos;
    s32 clampedMax;
    s32 newPos;
    u32 infoType;
    u8 *listInfo;
    u8 *infoFlags;
    void *listWidget;

    listWidget = M2C_FIELD(widget, void **, SCROLL_WIDGET_LINKED_LIST);
    if (listWidget != NULL) {
        listInfo = M2C_FIELD(listWidget, u8 **, SCROLL_WIDGET_INFO);
        if (listInfo != NULL) {
            if (listInfo != NULL) {
                infoType = (u32)(*listInfo << 24) >> 28;
            } else {
                infoType = UI_WIDGET_KIND_NONE;
            }
            if (infoType == UI_WIDGET_KIND_SELECT) {
                user_list_scroll_to_index(listWidget, (u8)((s32)*pos >> 12), 1);
            }
        }
    } else {
        minPos = M2C_FIELD(widget, s32 *, SCROLL_WIDGET_MIN_POS);
        if (fx_less(pos, &minPos) != 0) {
            clampedMin = M2C_FIELD(widget, s32 *, SCROLL_WIDGET_MIN_POS);
            fx_copy(widget + SCROLL_WIDGET_POS, &clampedMin);
        } else {
            maxPos = M2C_FIELD(widget, s32 *, SCROLL_WIDGET_MAX_POS);
            if (fx_greater(pos, &maxPos) != 0) {
                clampedMax = M2C_FIELD(widget, s32 *, SCROLL_WIDGET_MAX_POS);
                fx_copy(widget + SCROLL_WIDGET_POS, &clampedMax);
            } else {
                newPos = *pos;
                fx_copy(widget + SCROLL_WIDGET_POS, &newPos);
            }
        }
        infoFlags = M2C_FIELD(widget, u8 **, SCROLL_WIDGET_INFO);
        *infoFlags |= SCROLL_WIDGET_DIRTY;
    }
}

/* Switches which thumb segment of a scroll widget is highlighted: mode 1 is the
 * start handle, 2 the end handle, 3 the thumb itself and 0 none. The segment being
 * left is reset to animation state 0, the new one set to state 4, and selecting the
 * thumb raises SCROLL_WIDGET_THUMB3_FLAG.
 * NOTE (same execution): no byte-identical twin (find_similar found none); the
 * input/tooltip handlers share state with this function but do different work. */
void scroll_widget_set_thumb_mode(void *widget, u16 mode) {
    u16 oldMode;
    u8 *infoFlags;
    if (M2C_FIELD(widget, u16 *, SCROLL_WIDGET_THUMB_MODE) != mode) {
        infoFlags = M2C_FIELD(widget, u8 **, SCROLL_WIDGET_INFO);
        *infoFlags |= SCROLL_WIDGET_DIRTY;
    }
    oldMode = M2C_FIELD(widget, u16 *, SCROLL_WIDGET_THUMB_MODE);
    if (oldMode != 0) {
        switch (oldMode) {
        case SCROLL_THUMB_MODE_START:
            M2C_FIELD(widget, s32 *, SCROLL_WIDGET_START_ANIM_STATE) = 0;
            break;
        case SCROLL_THUMB_MODE_END:
            M2C_FIELD(widget, s32 *, SCROLL_WIDGET_END_ANIM_STATE) = 0;
            break;
        case SCROLL_THUMB_MODE_THUMB:
            M2C_FIELD(widget, s32 *, SCROLL_WIDGET_THUMB_ANIM_STATE) = 0;
            break;
        }
    }
    if (mode != 0) {
        switch (mode) {
        case SCROLL_THUMB_MODE_START:
            M2C_FIELD(widget, s32 *, SCROLL_WIDGET_START_ANIM_STATE) = 4;
            break;
        case SCROLL_THUMB_MODE_END:
            M2C_FIELD(widget, s32 *, SCROLL_WIDGET_END_ANIM_STATE) = 4;
            break;
        case SCROLL_THUMB_MODE_THUMB:
            M2C_FIELD(widget, s32 *, SCROLL_WIDGET_THUMB_ANIM_STATE) = 4;
            M2C_FIELD(widget, s8 *, SCROLL_WIDGET_THUMB3_FLAG) = 1;
            break;
        }
    }
    M2C_FIELD(widget, u16 *, SCROLL_WIDGET_THUMB_MODE) = mode;
}

void scroll_widget_tooltip_event_handler(register void *widget, register void *event) {
    void ref_handle_mark_release(void *);
    s32 menu_input_is_cancel_thunk(void *);
    s32 fx_not_equal(void *, s32 *);
    s32 slide_pos, cur_pos;
    register u8 touch_x, touch_y;
    void *info;
    /* Handles one menu event for a scroll widget's tooltip: cancel (or a touch outside
     * the bar) dismisses it, while a touch inside the bar in thumb-mode 3 drags the
     * thumb. NOTE (same execution): find_similar found no byte-identical twin;
     * scroll_widget_handle_input shares the event-kind guard but pages the widget. */
    if (*(s32 *)((u8 *)event + UI_INPUT_EVENT_KIND) == UI_INPUT_BUTTON) {
        if (menu_input_is_cancel_thunk(event)) {
            if (*(s32 *)((u8 *)widget + SCROLL_WIDGET_TEXT_EFFECT)) {
                ref_handle_mark_release((u8 *)widget + SCROLL_WIDGET_TEXT_EFFECT);
                *(s32 *)((u8 *)widget + SCROLL_WIDGET_TEXT_EFFECT) = 0;
            }
            *(u8 *)((u8 *)widget + SCROLL_WIDGET_THUMB3_FLAG) = 0;
            return;
        }
        touch_x = *(u16 *)((u8 *)event + UI_TOUCH_X);
        touch_y = *(u16 *)((u8 *)event + UI_TOUCH_Y);
        if (*(u8 *)((u8 *)widget + SCROLL_WIDGET_THUMB3_FLAG) == 0) {
            info = *(void **)((u8 *)widget + SCROLL_WIDGET_INFO);
            if ((s32)touch_x < *(s16 *)((u8 *)info + SCROLL_WIDGET_BAR_LEFT) ||
                (s32)touch_x > *(s16 *)((u8 *)info + SCROLL_WIDGET_BAR_RIGHT) ||
                (s32)touch_y < *(s16 *)((u8 *)info + SCROLL_WIDGET_BAR_TOP) ||
                (s32)touch_y > *(s16 *)((u8 *)info + SCROLL_WIDGET_BAR_BOTTOM)) {
                scroll_widget_set_thumb_mode(widget, 0);
                if (*(s32 *)((u8 *)widget + SCROLL_WIDGET_TEXT_EFFECT)) {
                    ref_handle_mark_release((u8 *)widget + SCROLL_WIDGET_TEXT_EFFECT);
                    *(s32 *)((u8 *)widget + SCROLL_WIDGET_TEXT_EFFECT) = 0;
                }
            }
        } else {
            widget_map_slide_coord(&slide_pos, widget, touch_x, touch_y);
            cur_pos = *(s32 *)((u8 *)widget + SCROLL_WIDGET_POS);
            if (fx_not_equal(&slide_pos, &cur_pos))
                scroll_widget_set_position(widget, &slide_pos);
        }
    }
}

void *user_sliding_sprite_widget_init(void *widget) {
    M2C_UNK lerp_object_init(void *);
    M2C_UNK user_widget_init();
    extern M2C_UNK g_sliding_sprite_widget_vtable;

    /* Construct a user sliding-sprite widget in place: run the shared user-widget base
     * initializer, install the sliding-sprite vtable, init the embedded X/Y lerp states at
     * +24/+64 and clear the cached sprite engine. NOTE (same execution): user_background_widget_init
     * and unit_order_init share this base-construct / override-vtable / return-object
     * skeleton; only the base constructor, vtable and extra fields differ. */
    user_widget_init();
    M2C_FIELD(widget, M2C_UNK **, 0) = &g_sliding_sprite_widget_vtable;
    lerp_object_init(widget + SLIDING_WIDGET_LERP_X);
    lerp_object_init(widget + SLIDING_WIDGET_LERP_Y);
    M2C_FIELD(widget, s32 *, SLIDING_WIDGET_ENGINE) = 0;
    return widget;
}

void *user_sliding_sprite_widget_slot_00(void *widget) {
    void user_widget_teardown(void *);
    extern M2C_UNK g_sliding_sprite_widget_vtable;
    void **engine;

    /* Non-deleting destructor (vtable slot 00) for a user sliding-sprite widget:
     * restore the widget vtable, invoke the cached sprite UI engine's virtual
     * destructor (slot 1), clear the cache and run the shared widget teardown.
     * NOTE (same execution): user_sliding_sprite_widget_slot_01 is this exact
     * teardown plus a closing effect_free. */
    M2C_FIELD(widget, M2C_UNK **, 0) = &g_sliding_sprite_widget_vtable;
    engine = M2C_FIELD(widget, void ***, SLIDING_WIDGET_ENGINE);
    if (engine != NULL) {
        if (engine != NULL)
            M2C_FIELD(*engine, M2C_UNK(**)(void *), 4)(engine);
        M2C_FIELD(widget, void ***, SLIDING_WIDGET_ENGINE) = NULL;
    }
    user_widget_teardown(widget);
    return widget;
}

void *user_sliding_sprite_widget_slot_01(void *widget) {
    void user_widget_teardown(void *);
    void effect_free(void *);
    extern M2C_UNK g_sliding_sprite_widget_vtable;
    void **engine;

    /* Deleting destructor for a user sliding-sprite widget: restore the widget
     * vtable, invoke the cached sprite UI engine's virtual destructor (slot 1),
     * clear the cache, run the shared widget teardown, then free the widget.
     * NOTE (same execution): user_sliding_sprite_widget_slot_00 is this exact
     * teardown without the final effect_free. */
    M2C_FIELD(widget, M2C_UNK **, 0) = &g_sliding_sprite_widget_vtable;
    engine = M2C_FIELD(widget, void ***, SLIDING_WIDGET_ENGINE);
    if (engine != NULL) {
        if (engine != NULL)
            M2C_FIELD(*engine, M2C_UNK(**)(void *), 4)(engine);
        M2C_FIELD(widget, void ***, SLIDING_WIDGET_ENGINE) = NULL;
    }
    user_widget_teardown(widget);
    effect_free(widget);
    return widget;
}

/* Vtable slot 03 for a user sliding-sprite widget: advance its X/Y lerps while either
 * is unfinished and flag the embedded info dirty, then on a forced/dirty pass lazily
 * create the sprite UI engine, read the Q12 lerp outputs, build the (x, y, h, w) rect
 * and start the widget animation with its resolved gfx image; finally tick the engine.
 * NOTE (same execution): user_list_widget_slot_03 (main_020E62C4.c) and
 * user_palette_button_widget_slot_03 (main_020E72B0.c) share the lazy engine allocation,
 * gfx-id lookup, rect build, sprite_ui_engine_set_anim call and trailing vtbl[2] tick,
 * but animate one state instead of driving two lerps. */
void user_sliding_sprite_widget_slot_03(void *widget, s32 force) {
    void **sprite_ui_engine_init(void *);
    M2C_UNK sprite_ui_engine_set_anim(void **, void *, s32, s32);
    M2C_UNK lerp_update(void *);
    s32 effect_alloc();
    M2C_UNK lerp_read_output(s32 *, void *);
    s32 get_widget_anim(u16, M2C_UNK);
    s32 get_widget_gfx_id(u16);
    extern M2C_UNK data_0214f6c8;
    extern s32 g_game_state_root;
    s16 rect[4];
    s32 x_fixed;
    s32 y_fixed;
    s32 anim;
    s32 width;
    s32 height;
    s32 gfx_index;
    s32 root;
    void **engine;
    void **new_engine;
    void *info;
    void *dirty_info;

    if ((M2C_FIELD(widget, u8 *, SLIDING_WIDGET_X_FINISHED) == 0) ||
        (M2C_FIELD(widget, u8 *, SLIDING_WIDGET_Y_FINISHED) == 0)) {
        lerp_update(widget + SLIDING_WIDGET_LERP_X);
        lerp_update(widget + SLIDING_WIDGET_LERP_Y);
        info = M2C_FIELD(widget, void **, SLIDING_WIDGET_INFO);
        if (info != NULL) {
            M2C_FIELD(info, u8 *, 0) = (u8)(WIDGET_FLAG_DIRTY | M2C_FIELD(info, u8 *, 0));
        }
    }
    if ((force != 0) || ((u32)(M2C_FIELD(M2C_FIELD(widget, u8 **, SLIDING_WIDGET_INFO), u8 *, 0) << 29) >> 31)) {
        anim = get_widget_anim(M2C_FIELD(M2C_FIELD(widget, void **, SLIDING_WIDGET_INFO), u16 *, SLIDING_WIDGET_TYPE_ID), 0);
        if (anim != 0) {
            if (M2C_FIELD(widget, void ***, SLIDING_WIDGET_ENGINE) == NULL) {
                new_engine = (void **)effect_alloc(SLIDING_WIDGET_ENGINE_SIZE, &data_0214f6c8, SLIDING_WIDGET_EFFECT_ID);
                if (new_engine != NULL) {
                    new_engine = sprite_ui_engine_init(new_engine);
                }
                M2C_FIELD(widget, void ***, SLIDING_WIDGET_ENGINE) = new_engine;
            }
            lerp_read_output(&x_fixed, widget + SLIDING_WIDGET_LERP_X);
            lerp_read_output(&y_fixed, widget + SLIDING_WIDGET_LERP_Y);
            info = M2C_FIELD(widget, void **, SLIDING_WIDGET_INFO);
            width = M2C_FIELD(info, s16 *, SLIDING_WIDGET_X1) - M2C_FIELD(info, s16 *, SLIDING_WIDGET_X0);
            height = M2C_FIELD(info, s16 *, SLIDING_WIDGET_Y1) - M2C_FIELD(info, s16 *, SLIDING_WIDGET_Y0);
            rect[0] = (s16)(x_fixed >> SLIDING_WIDGET_POS_SHIFT);
            rect[1] = (s16)(y_fixed >> SLIDING_WIDGET_POS_SHIFT);
            rect[2] = height;
            rect[3] = width;
            gfx_index = get_widget_gfx_id(M2C_FIELD(M2C_FIELD(widget, void **, SLIDING_WIDGET_INFO), u16 *, SLIDING_WIDGET_TYPE_ID));
            root = g_game_state_root;
            sprite_ui_engine_set_anim(M2C_FIELD(widget, void ***, SLIDING_WIDGET_ENGINE), &rect, anim,
                          M2C_FIELD((root + (M2C_FIELD((root + (gfx_index * GFX_RESOURCE_STRIDE)), u8 *, GFX_RESOURCE_ID_OFFSET) * 4)), s32 *, 4));
        }
        dirty_info = M2C_FIELD(widget, void **, SLIDING_WIDGET_INFO);
        M2C_FIELD(dirty_info, u8 *, 0) = (u8)(M2C_FIELD(dirty_info, u8 *, 0) & ~WIDGET_FLAG_DIRTY);
    }
    engine = M2C_FIELD(widget, void ***, SLIDING_WIDGET_ENGINE);
    if (engine != NULL) {
        M2C_FIELD(*engine, M2C_UNK(**)(void *), 8)(engine);
    }
}

void *sprite_effect_init(void *self) {
    int fx_copy();
    int lerp_object_init(void *);
    int effect_alloc();
    int user_widget_init();
    int widget_owner_reset_and_init_lerp(void *);
    int mem_fill_bytes();
    extern M2C_UNK data_0214f6e0;
    extern M2C_UNK data_0214f714;
    s32 fixedOne;
    void *infoBits;
    void *infoDirty;
    void *infoColor;
    u16 noId;
    u32 noValue;

    /* Initialize a user sprite effect: allocate and clear its widget descriptor,
     * install the user-sprite-widget vtable, set up the embedded lerp objects and seed
     * the descriptor's flags, colour and fixed-point 1.0 scale. Same execution skeleton
     * (vtable, lerp, +24/+17/+29, fx_copy, +72) as sprite_effect_init_from_slot in this file, which
     * skips the descriptor setup and the final animation-state write. */
    user_widget_init(self, effect_alloc(SPRITE_EFFECT_INFO_SIZE, &g_sprite_effect_pool, SPRITE_EFFECT_KIND));
    M2C_FIELD(self, M2C_UNK **, 0) = &g_user_sprite_widget_vtable;
    lerp_object_init((u8 *)self + 32);
    widget_owner_reset_and_init_lerp((u8 *)self + 80);
    mem_fill_bytes(M2C_FIELD(self, void **, 4), 0, SPRITE_EFFECT_INFO_SIZE);
    infoBits = M2C_FIELD(self, void **, 4);
    M2C_FIELD(infoBits, u8 *, 0) = (u8)(SPRITE_INFO_FLAG_INIT | M2C_FIELD(infoBits, u8 *, 0));
    infoDirty = M2C_FIELD(self, void **, 4);
    M2C_FIELD(infoDirty, u8 *, 0) = (u8)(WIDGET_FLAG_DIRTY | M2C_FIELD(infoDirty, u8 *, 0));
    noId = SPRITE_INFO_NO_ID;
    M2C_FIELD(M2C_FIELD(self, void **, 4), u16 *, 2) = noId;
    noValue = SPRITE_INFO_NO_VALUE;
    M2C_FIELD(M2C_FIELD(self, void **, 4), u8 *, 1) = noValue;
    infoColor = M2C_FIELD(self, void **, 4);
    M2C_FIELD(infoColor, u8 *, 0) = (u8)(SPRITE_INFO_KIND_BITS | (M2C_FIELD(infoColor, u8 *, 0) & ~SPRITE_INFO_KIND_MASK));
    M2C_FIELD(M2C_FIELD(self, void **, 4), u16 *, 24) = noId;
    M2C_FIELD(M2C_FIELD(self, void **, 4), s32 *, 20) = 0;
    M2C_FIELD(M2C_FIELD(self, void **, 4), s8 *, 12) = USER_LIST_COLOR_MAX;
    M2C_FIELD(self, s32 *, 24) = 0;
    M2C_FIELD(self, s8 *, 17) = 0;
    M2C_FIELD(self, s8 *, 29) = 0;
    fixedOne = 4096;
    fx_copy((u8 *)self + 20, &fixedOne);
    M2C_FIELD(self, s32 *, 72) = 0;
    M2C_FIELD(self, s32 *, 76) = SPRITE_EFFECT_FINAL_STATE;
    return self;
}

/* Initialize a user sprite-effect widget created from a screen-slot descriptor: install
 * the sprite-widget vtable, set up the embedded lerp/owner objects and seed the state
 * fields (Q12 1.0 scale at +20, animation state at +72). When the inner descriptor's
 * item count at +28 is nonzero, arm a lerp from 0 to count<<12 over the duration at
 * +30 and raise the animation flags at +67/+71.
 * NOTE (same execution): sprite_effect_init performs the same vtable / lerp /
 * +24 / +17 / +29 / fx_copy / +72 setup but also allocates, clears and flags the
 * descriptor and writes the final +76 animation state. */
void *sprite_effect_init_from_slot(void *effect) {
    M2C_UNK lerp_start(void *, s32 *, s32 *, u16, s32);
    M2C_UNK widget_owner_reset_and_init_lerp(void *);
    extern M2C_UNK data_0214f6e0;
    s32 fixedOne;
    s32 lerpFrom;
    s32 lerpTo;

    user_widget_init();
    M2C_FIELD(effect, M2C_UNK **, 0) = &g_user_sprite_widget_vtable;
    lerp_object_init(effect + 32);
    widget_owner_reset_and_init_lerp(effect + 80);
    M2C_FIELD(effect, s32 *, 24) = 0;
    M2C_FIELD(effect, s8 *, 17) = 0;
    M2C_FIELD(effect, s8 *, 29) = 0;
    fixedOne = 4096;
    fx_copy(effect + 20, &fixedOne);
    M2C_FIELD(effect, s32 *, 72) = 0;
    if (M2C_FIELD(M2C_FIELD(effect, void **, 4), u8 *, 28) != 0) {
        lerpFrom = 0;
        lerpTo = M2C_FIELD(M2C_FIELD(effect, void **, 4), u8 *, 28) << 12;
        lerp_start(effect + 32, &lerpFrom, &lerpTo, M2C_FIELD(M2C_FIELD(effect, void **, 4), u16 *, 30), 1);
        M2C_FIELD(effect, s8 *, 67) = 1;
        M2C_FIELD(effect, s8 *, 71) = 0;
    }
    return effect;
}

/* Destroy a user sprite widget without freeing it: reinstall the sprite-widget
 * vtable, call vtable[1] on the owned effect at +24 and clear that slot, finish
 * the owner's lerp at +80, then tear down the shared user-widget state.
 * NOTE (same execution): user_sprite_widget_slot_01 runs the same vtable / owned
 * effect / lerp / teardown sequence and then frees the widget itself. */
void *user_sprite_widget_slot_00(void *widget) {
    void user_widget_teardown(void *);
    void widget_owner_finish_lerp(void *);
    extern M2C_UNK data_0214f6e0;
    void **ownedEffect;

    M2C_FIELD(widget, M2C_UNK **, 0) = &g_user_sprite_widget_vtable;
    ownedEffect = M2C_FIELD(widget, void ***, SPRITE_WIDGET_OWNED_EFFECT);
    if (ownedEffect != NULL) {
        if (ownedEffect != NULL)
            M2C_FIELD(*ownedEffect, M2C_UNK(**)(void *), 4)(ownedEffect);
        M2C_FIELD(widget, void ***, SPRITE_WIDGET_OWNED_EFFECT) = NULL;
    }
    widget_owner_finish_lerp((u8 *)widget + SPRITE_WIDGET_OWNER);
    user_widget_teardown(widget);
    return widget;
}

void *user_sprite_widget_slot_01(void *widget) {
    void effect_free(void *);
    void user_widget_teardown(void *);
    void widget_owner_finish_lerp(void *);
    extern M2C_UNK data_0214f6e0;
    void **ownedEffect;

    /* Destroy a user sprite widget: reinstall its vtable, invoke vtable[1] on the
     * owned effect at +24 and clear the slot, finish the owner's lerp at +80, tear
     * down the shared user widget and finally free the widget itself.
     * NOTE (same execution): user_sprite_widget_slot_00 runs the same teardown but leaves
     * the widget allocated; user_button_widget_slot_01 releases it to a node pool instead. */
    M2C_FIELD(widget, M2C_UNK **, 0) = &g_user_sprite_widget_vtable;
    ownedEffect = M2C_FIELD(widget, void ***, 24);
    if (ownedEffect != NULL) {
        if (ownedEffect != NULL)
            M2C_FIELD(*ownedEffect, M2C_UNK(**)(void *), 4)(ownedEffect);
        M2C_FIELD(widget, void ***, 24) = NULL;
    }
    widget_owner_finish_lerp((u8 *)widget + 80);
    user_widget_teardown(widget);
    effect_free(widget);
    return widget;
}

/* Vtable slot 2 (m2()) of a user sprite widget: return its owner/lerp state block at
 * +SPRITE_WIDGET_OWNER, the object initialised by widget_owner_reset_and_init_lerp and
 * finished by widget_owner_finish_lerp.
 * NOTE: user_button_widget_slot_02 (main_020E52C4.c) and user_text_widget_get_owner_state
 * (main_020E8FBC.c) are the same accessor for their widget classes, differing only in
 * the owner-block offset (+88 / +36). */
void *user_sprite_widget_slot_02(void *self) {
    return (u8 *)self + SPRITE_WIDGET_OWNER;
}
