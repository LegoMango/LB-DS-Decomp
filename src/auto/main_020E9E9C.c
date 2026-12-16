/* 42 functions from 0x020E9E9C to 0x020EADD4 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
} Bitfield3;

#pragma cplusplus on
struct Obj_020ea2ec {
    virtual void m0();
    virtual void m1();
    virtual void *m2();
};
#pragma cplusplus off

typedef struct {
    void *pad[2];
    void *(*func)(void *);
} VTable_020ea2ec;

typedef struct Thing_020ea2ec {
    VTable_020ea2ec *vt;
    u8 *field4;
} Thing_020ea2ec;

#pragma thumb on
// Matches the original execution and machine code.
void message_widget_layout_text(M2C_UNK *widget, M2C_UNK *text) {
    u32 text_measure_width(s32, s32);
    M2C_UNK text_init(M2C_UNK *);
    M2C_UNK text_copy(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    M2C_UNK text_append_bytes(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_append_char(M2C_UNK *, u8 *);
    M2C_UNK text_clear(M2C_UNK *);
    M2C_UNK text_append(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_set_tail(M2C_UNK *, u8 *);
    s32 utf8_char_len(u8 *);
    s32 text_get_data(M2C_UNK *);
    u8 *text_get_cursor(M2C_UNK *);
    M2C_UNK text_split_at(M2C_UNK *, u8 *);
    extern s32 g_default_font_manager;
    extern s32 g_message_font_manager;
    M2C_UNK line_text[3];
    M2C_UNK tail_text[3];
    M2C_UNK work_text[3];
    u8 newline_char;
    M2C_UNK *dest_text;
    u32 wrap_width;
    u8 line_count;
    s32 font_mgr;
    M2C_UNK *cur_widget;
    M2C_UNK *p_work, *p_line;
    M2C_UNK *child_text;
    M2C_UNK *child_text_2;
    M2C_UNK *child_text_3;
    register u8 *cursor asm("r4");
    register u8 *last_space asm("r5");
    u8 max_lines;
    u8 ch;
    void *subobj;
    /* Wraps `text` to the widget's inner width (sub-object +6..+10), breaking at
     * the last space or inserting a newline, and stores up to +19 lines directly
     * in the widget's own +20 text buffer; text that already fits is appended
     * unchanged. NOTE (same execution): the UTF-8 scan and line-splitting sequence
     * mirrors message_window_build_wrapped_lines in this file - that helper emits a
     * text effect per line, while this one appends to the widget's own text. */
    cur_widget = widget;
    font_mgr = g_message_font_manager;
    if (g_message_font_manager == 0) {
        font_mgr = g_default_font_manager;
    }
    subobj = M2C_FIELD(cur_widget, void **, MESSAGE_WIDGET_SUBOBJ);
    wrap_width = M2C_FIELD(subobj, s16 *, MESSAGE_WIDGET_TEXT_RIGHT) - M2C_FIELD(subobj, s16 *, MESSAGE_WIDGET_TEXT_LEFT);
    if (text_measure_width(font_mgr, text_get_data(text)) < wrap_width) {
        child_text = (M2C_UNK *)((u8 *)cur_widget + MESSAGE_WIDGET_TEXT);
        cur_widget = child_text;
        text_append(child_text, text);
        return;
    }
    text_clear((M2C_UNK *)((u8 *)cur_widget + MESSAGE_WIDGET_TEXT));
    text_init(line_text);
    text_copy(tail_text, text);
    text_copy(work_text, tail_text);
    cursor = text_get_cursor(work_text);
    last_space = NULL;
    line_count = 0;
    ch = *cursor;
    if (ch != 0) {
        p_work = work_text;
        dest_text = cur_widget;
        p_line = line_text;
        dest_text = (M2C_UNK *)((u8 *)cur_widget + MESSAGE_WIDGET_TEXT);
loop_6:
        if (ch == MESSAGE_WRAP_SPACE) {
            last_space = cursor;
        }
        text_append_char(p_line, cursor);
        if (text_measure_width(font_mgr, text_get_data(p_line)) >= wrap_width) {
            if (last_space == NULL) {
                text_set_tail(tail_text, cursor);
                text_split_at(p_work, cursor);
                text_append(p_line, p_work);
            } else {
                text_set_tail(tail_text, last_space + 1);
                text_split_at(p_work, last_space);
                text_append(p_line, p_work);
            }
            line_count++;
            max_lines = M2C_FIELD(cur_widget, u8 *, MESSAGE_WIDGET_MAX_LINES);
            if ((max_lines != 0) && ((u32) max_lines <= line_count)) {
                child_text_2 = (M2C_UNK *)((u8 *)cur_widget + MESSAGE_WIDGET_TEXT);
                cur_widget = child_text_2;
                text_append_bytes(child_text_2, line_text);
            } else {
                newline_char = MESSAGE_WRAP_NEWLINE;
                text_append_char(p_line, &newline_char);
                text_append_bytes(dest_text, p_line);
                text_append(p_work, tail_text);
                cursor = text_get_cursor(p_work);
                last_space = NULL;
                text_clear(p_line);
                if (text_measure_width(font_mgr, text_get_data(p_work)) < wrap_width) {
                    child_text_3 = (M2C_UNK *)((u8 *)cur_widget + MESSAGE_WIDGET_TEXT);
                    cur_widget = child_text_3;
                    text_append_bytes(child_text_3, work_text);
                } else {
                    goto block_18;
                }
            }
        } else {
            cursor = &cursor[utf8_char_len(cursor)];
block_18:
            ch = *cursor;
            if (ch != 0) {
                goto loop_6;
            }
        }
    }
    text_free(work_text);
    text_free(tail_text);
    text_free(line_text);
}

#pragma thumb on
s32 message_window_build_wrapped_lines(void *out, M2C_UNK messageId, u32 width) {
    u32 text_measure_width(s32, s32);
    M2C_UNK message_text_load_id(M2C_UNK *, M2C_UNK);
    void *text_effect_init(void *);
    M2C_UNK set_widget_text_object(void *, M2C_UNK *);
    M2C_UNK gfx_list_clear();
    M2C_UNK array_s32_push(void *, void *);
    M2C_UNK text_init(M2C_UNK *);
    M2C_UNK text_copy(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    M2C_UNK text_append_char(M2C_UNK *, u8 *);
    M2C_UNK text_clear(M2C_UNK *);
    M2C_UNK text_append(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_set_tail(M2C_UNK *, u8 *);
    s32 utf8_char_len(u8 *);
    s32 text_get_data(M2C_UNK *);
    u8 *text_get_cursor(M2C_UNK *);
    extern M2C_UNK g_message_effect_data;
    extern s32 g_default_font_manager, g_message_font_manager;
    /* Wraps a message into pixel-width lines and pushes one 96-byte text effect
     * per line onto `out`, returning the final element count at out+8.  Wrapping
     * breaks at the last space/newline and re-appends the unplaced tail.
     * Same execution: the in-loop effect block is repeated for the last line
     * (only the effect kind, rect width source and text buffer change), and its
     * UTF-8 scan mirrors message_widget_layout_text. */
    M2C_UNK srcText[3], lineText[3], splitTail[3], workText[3];
    s16 lineWidth;
    s32 fontMgr;
    u8 *cursor, *lastBreak, ch;
    void *lineEffect;
    M2C_UNK *work, *line;
    s32 count;
    gfx_list_clear();
    fontMgr = g_message_font_manager;
    if (!fontMgr)
        fontMgr = g_default_font_manager;
    text_init(srcText);
    message_text_load_id(srcText, messageId);
    text_init(lineText);
    text_copy(splitTail, srcText);
    text_copy(workText, splitTail);
    cursor = text_get_cursor(workText);
    ch = *cursor;
    lastBreak = NULL;
    if (ch) {
        line = lineText;
        work = workText;
        lineWidth = (s16)width;
        do {
            if (ch == MESSAGE_WRAP_SPACE || ch == MESSAGE_WRAP_NEWLINE)
                lastBreak = cursor;
            text_append_char(line, cursor);
            if (text_measure_width(fontMgr, text_get_data(line)) >= width || *cursor == MESSAGE_WRAP_NEWLINE) {
                if (!lastBreak) {
                    text_set_tail(splitTail, cursor);
                    *cursor = 0;
                    text_append(line, work);
                } else {
                    text_set_tail(splitTail, lastBreak + 1);
                    *lastBreak = 0;
                    text_append(line, work);
                }
                lineEffect = effect_alloc(MESSAGE_LINE_EFFECT_SIZE, &g_message_effect_data, MESSAGE_LINE_KIND_WRAP);
                if (lineEffect)
                    lineEffect = text_effect_init(lineEffect);
                M2C_FIELD(M2C_FIELD(lineEffect, void **, 4), s16 *, MESSAGE_LINE_RECT_X) = 0;
                M2C_FIELD(M2C_FIELD(lineEffect, void **, 4), s16 *, MESSAGE_LINE_RECT_Y) = 0;
                M2C_FIELD(M2C_FIELD(lineEffect, void **, 4), s16 *, MESSAGE_LINE_RECT_W) = MESSAGE_LINE_RECT_TOP;
                M2C_FIELD(M2C_FIELD(lineEffect, void **, 4), s16 *, MESSAGE_LINE_RECT_H) = lineWidth;
                set_widget_text_object(lineEffect, line);
                array_s32_push(out, lineEffect);
                text_append(work, splitTail);
                cursor = text_get_cursor(work);
                lastBreak = NULL;
                text_clear(line);
            } else {
                cursor += utf8_char_len(cursor);
            }
            ch = *cursor;
        } while (ch);
    }
    lineEffect = effect_alloc(MESSAGE_LINE_EFFECT_SIZE, &g_message_effect_data, MESSAGE_LINE_KIND_LAST);
    if (lineEffect)
        lineEffect = text_effect_init(lineEffect);
    M2C_FIELD(M2C_FIELD(lineEffect, void **, 4), s16 *, MESSAGE_LINE_RECT_X) = 0;
    M2C_FIELD(M2C_FIELD(lineEffect, void **, 4), s16 *, MESSAGE_LINE_RECT_Y) = 0;
    M2C_FIELD(M2C_FIELD(lineEffect, void **, 4), s16 *, MESSAGE_LINE_RECT_W) = MESSAGE_LINE_RECT_TOP;
    M2C_FIELD(M2C_FIELD(lineEffect, void **, 4), s16 *, MESSAGE_LINE_RECT_H) = width;
    set_widget_text_object(lineEffect, workText);
    array_s32_push(out, lineEffect);
    count = M2C_FIELD(out, s32 *, 8);
    text_free(workText);
    text_free(splitTail);
    text_free(lineText);
    text_free(srcText);
    return count;
}
s32 widget_descriptor_hit_test(void *rect, void *widget, s32 x, s32 y) {
    void *info = M2C_FIELD(widget, void **, WIDGET_HIT_INFO);
    void *hitRect = rect;
    void *parent = M2C_FIELD(info, void **, WIDGET_HIT_PARENT);
    s32 xShift = 0;
    s32 px = x;
    s32 yShift = xShift;
    /* Tests whether (x,y) falls inside the widget's hit rectangle: the descriptor's
     * s16 bounds expanded by the four signed cell offsets in `rect` and shifted by the
     * optional parent. NOTE (same execution): no byte-identical twin; the bounds/parent
     * layout is shared with user_list_item_hit_test, which walks list items instead. */

    if (parent != NULL) {
        xShift = M2C_FIELD(parent, s16 *, WIDGET_HIT_PARENT_X);
        yShift = M2C_FIELD(parent, s16 *, WIDGET_HIT_PARENT_Y);
    }
    if ((px >= (s32)((M2C_FIELD(hitRect, s8 *, WIDGET_HIT_RECT_LEFT) * WIDGET_HIT_CELL) +
                     (M2C_FIELD(info, s16 *, WIDGET_HIT_LEFT) + xShift))) &&
        (px <= (s32)((M2C_FIELD(hitRect, s8 *, WIDGET_HIT_RECT_RIGHT) * WIDGET_HIT_CELL) +
                     (M2C_FIELD(info, s16 *, WIDGET_HIT_RIGHT) + xShift)))) {
        if ((y >= (s32)((M2C_FIELD(hitRect, s8 *, WIDGET_HIT_RECT_TOP) * WIDGET_HIT_CELL) +
                        (M2C_FIELD(info, s16 *, WIDGET_HIT_TOP) + yShift))) &&
            (y <= (s32)((M2C_FIELD(hitRect, s8 *, WIDGET_HIT_RECT_BOTTOM) * WIDGET_HIT_CELL) +
                        (M2C_FIELD(info, s16 *, WIDGET_HIT_BOTTOM) + yShift)))) {
            if (hitRect != NULL) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}
#pragma thumb on
/* Initialise the common part of a user widget: install the shared vtable, cache
 * the caller's info/flags descriptor at +4, zero the widget's state words and
 * raise the descriptor's dirty flag so it gets repainted.
 * NOTE (same execution): no byte-identical twin. The vtable / descriptor / zeroed
 * state prefix mirrors the grow-array initializers (array_u8_init and friends),
 * which store a stride and capacity instead of a widget info block. */
void *user_widget_init(void *widget, u8 *info) {
    extern M2C_UNK g_user_widget_vtable;
    u8 *widgetInfo;

    M2C_FIELD(widget, M2C_UNK **, USER_WIDGET_VTABLE) = &g_user_widget_vtable;
    M2C_FIELD(widget, u8 **, USER_BG_WIDGET_INFO) = info;
    M2C_FIELD(widget, s32 *, 8) = 0;
    M2C_FIELD(widget, s32 *, 12) = 0;
    M2C_FIELD(widget, u8 *, 16) = 0;
    widgetInfo = M2C_FIELD(widget, u8 **, USER_BG_WIDGET_INFO);
    if (widgetInfo != NULL) {
        *widgetInfo |= WIDGET_FLAG_DIRTY;
    }
    return widget;
}
/* Restore the widget's vtable (g_user_widget_vtable), detach it from the list entry
 * named in its cached info block, and free that block when its owned bit is set;
 * the widget itself is left allocated.
 * NOTE (same execution): byte-identical to user_widget_teardown - the detach/free-info
 * tail is also shared with user_widget_destroy_free, which additionally frees the widget. */
void *user_widget_slot_00(void *widget) {
    void user_list_entry_detach_effect(s32, void *);
    extern M2C_UNK g_user_widget_vtable;
    void *self = widget;
    void *info;

    M2C_FIELD(self, M2C_UNK **, 0) = &g_user_widget_vtable;
    info = M2C_FIELD(self, void **, USER_BG_WIDGET_INFO);
    if (info != NULL) {
        s32 listEntry = M2C_FIELD(info, s32 *, USER_WIDGET_INFO_LIST_ENTRY);
        if (listEntry != 0) {
            user_list_entry_detach_effect(listEntry, self);
        }
    }
    info = M2C_FIELD(self, void **, USER_BG_WIDGET_INFO);
    if (info != NULL) {
        if (((Bitfield3 *)info)->b3) {
            effect_free((s32)info);
            M2C_FIELD(self, void **, USER_BG_WIDGET_INFO) = NULL;
        }
    }
    return self;
}

#pragma thumb on
/* Restore the widget's vtable, detach it from its list entry, free the owned UI
 * info block when its owned bit is set, then free the widget itself.
 * Same execution as user_widget_slot_00 and user_widget_teardown: those run the
 * identical detach/free-info tail but leave the widget itself allocated. */
void *user_widget_destroy_free(void *widget) {
    void user_list_entry_detach_effect(s32, void *);
    extern M2C_UNK g_user_widget_vtable;
    void *self = widget;
    void *info;

    M2C_FIELD(self, M2C_UNK **, 0) = &g_user_widget_vtable;
    info = M2C_FIELD(self, void **, USER_BG_WIDGET_INFO);
    if (info != NULL) {
        s32 listEntry = M2C_FIELD(info, s32 *, USER_WIDGET_INFO_LIST_ENTRY);
        if (listEntry != 0) {
            user_list_entry_detach_effect(listEntry, self);
        }
    }
    info = M2C_FIELD(self, void **, USER_BG_WIDGET_INFO);
    if (info != NULL) {
        if (((Bitfield3 *)info)->b3) {
            effect_free((s32)info);
            M2C_FIELD(self, void **, USER_BG_WIDGET_INFO) = NULL;
        }
    }
    effect_free((s32)self);
    return self;
}

/* Restore the widget's vtable (g_user_widget_vtable), detach it from the list entry
 * named in its cached info block, and free that block when its owned bit is set;
 * the widget itself is left allocated.
 * NOTE (same execution): byte-identical to user_widget_slot_00; the detach/free-info
 * tail is also shared with user_widget_destroy_free, which additionally frees the widget. */
void *user_widget_teardown(void *widget) {
    void user_list_entry_detach_effect(s32, void *);
    extern M2C_UNK g_user_widget_vtable;
    void *self = widget;
    void *info;

    M2C_FIELD(self, M2C_UNK **, 0) = &g_user_widget_vtable;
    info = M2C_FIELD(self, void **, USER_BG_WIDGET_INFO);
    if (info != NULL) {
        s32 listEntry = M2C_FIELD(info, s32 *, USER_WIDGET_INFO_LIST_ENTRY);
        if (listEntry != 0) {
            user_list_entry_detach_effect(listEntry, self);
        }
    }
    info = M2C_FIELD(self, void **, USER_BG_WIDGET_INFO);
    if (info != NULL) {
        if (((Bitfield3 *)info)->b3) {
            effect_free((s32)info);
            M2C_FIELD(self, void **, USER_BG_WIDGET_INFO) = NULL;
        }
    }
    return self;
}

#pragma cplusplus on
/* Starts a kind-1 (full) transition on the widget's owner: write the command via
 * widget_owner_init_full_transition using the duration, percent and tracked value,
 * start the owner lerp, then set the shared info block's dirty bit so the widget face
 * is rebuilt. NOTE (same execution): this setter/start/dirty-flag tail is the same as
 * start_widget_full_alt_transition, start_widget_scaled_transition and start_ui_widget;
 * only the command setter differs. */
extern "C" void start_widget_full_transition(Obj_020ea2ec *widget, s8 trackedValue, s16 duration, s8 percent) {
    void widget_owner_init_full_transition(void *, s8, s16, s8);
    void widget_owner_start_transition(void *);
    u8 *infoFlags;

    if (widget->m2() != NULL) {
        widget_owner_init_full_transition(widget->m2(), trackedValue, duration, percent);
        widget_owner_start_transition(widget->m2());
        infoFlags = *(u8 **)((u8 *)widget + 4);
        if (infoFlags != NULL) {
            *infoFlags |= WIDGET_INFO_REFRESH_FLAG;
        }
    }
}
#pragma cplusplus on
/* Starts a kind-2 (full-alt) transition on a widget's owner: writes the command via
 * widget_owner_init_full_alt_transition, starts the owner lerp, then sets the widget
 * info dirty bit. NOTE (same execution): this dirty-flag tail is byte-for-byte the
 * same as in start_widget_full_transition, start_widget_scaled_transition and
 * start_ui_widget. */
extern "C" void start_widget_full_alt_transition(Obj_020ea2ec *widget, s8 param, s8 trackedValue, s16 duration, u8 percent) {
    void widget_owner_init_full_alt_transition(void *, s8, s8, s16, u8);
    void widget_owner_start_transition(void *);
    u8 *infoFlags;
    if (widget->m2() != NULL) {
        widget_owner_init_full_alt_transition(widget->m2(), param, trackedValue, duration, percent);
        widget_owner_start_transition(widget->m2());
        infoFlags = *(u8 **)((u8 *)widget + 4);
        if (infoFlags != NULL)
            *infoFlags |= WIDGET_INFO_REFRESH_FLAG;
    }
}

#pragma cplusplus on
/* Snaps the running fixed-point transition on the widget's owner to its end value,
 * then raises the shared info block's refresh flag so the widget face is rebuilt.
 * NOTE (same execution): the info-flag tail is the same as start_widget_full_transition,
 * start_widget_full_alt_transition, start_widget_scaled_transition and start_ui_widget;
 * here the owner lerp is finished directly rather than started. */
extern "C" void snap_widget_transition(Obj_020ea2ec *widget) {
    M2C_UNK lerp_finish(s32);
    u8 *infoFlags;
    if (widget->m2() != 0) {
        lerp_finish((s32)((u8 *)widget->m2() + 12));
        infoFlags = M2C_FIELD(widget, u8 **, WIDGET_INFO_BLOCK);
        if (infoFlags != 0) {
            *infoFlags |= WIDGET_INFO_REFRESH_FLAG;
        }
    }
}
#pragma cplusplus off
/* Copies a menu element's screen point into `out`: the descriptor's left/top edges give
 * x/y, and an optional parent descriptor adds its x/y shift. NOTE (same execution): the
 * descriptor/parent layout is the one used by widget_descriptor_hit_test, which applies
 * the same parent shift when testing a hit rect instead of writing a screen point. */
void menu_element_get_screen_point(void *element, void *out) {
    void *parent;

    M2C_FIELD(out, s16 *, UI_POINT_X) = (s16)M2C_FIELD(M2C_FIELD(element, void **, WIDGET_HIT_INFO), s16 *, WIDGET_HIT_LEFT);
    M2C_FIELD(out, s16 *, UI_POINT_Y) = (s16)M2C_FIELD(M2C_FIELD(element, void **, WIDGET_HIT_INFO), s16 *, WIDGET_HIT_TOP);
    parent = M2C_FIELD(M2C_FIELD(element, void **, WIDGET_HIT_INFO), void **, WIDGET_HIT_PARENT);
    if (parent != NULL) {
        M2C_FIELD(out, s16 *, UI_POINT_X) = (s16)(M2C_FIELD(out, s16 *, UI_POINT_X) + M2C_FIELD(parent, s16 *, WIDGET_HIT_PARENT_X));
        M2C_FIELD(out, s16 *, UI_POINT_Y) =
            (s16)(M2C_FIELD(out, s16 *, UI_POINT_Y) + M2C_FIELD(M2C_FIELD(M2C_FIELD(element, void **, WIDGET_HIT_INFO), void **, WIDGET_HIT_PARENT), s16 *, WIDGET_HIT_PARENT_Y));
    }
}

#pragma thumb on
s32 menu_tree_handle_direction(void *widget, void *event, void *menuTree) {
    void *menu_tree_find_up_child(void *, void *);
    void *menu_tree_find_down_child(void *, void *);
    void *menu_tree_find_left_child(void *, void *);
    u8 menu_tree_find_right_neighbour(void *, void *);
    s32 menu_tree_child_is_selectable(void *, void *);
    void menu_tree_set_selected_child(void *, void *);
    s32 result = 0;
    void *nextChild;
    s32 padBit;

    /* Walk the menu tree in the direction held on the d-pad and select the next
       child, returning its navigation code (5 up, 6 down, 7 left, 8 right) or 0.
       NOTE (same execution): no byte-identical twin; the four direction arms run
       the same lookup/validate/select sequence with a different neighbour index. */
    if (*(u8 *)((u8 *)event + UI_INPUT_EVENT_KEY_A) != 0 || *(u8 *)((u8 *)event + UI_INPUT_EVENT_KEY_B) != 0) {
        padBit = *(s32 *)((u8 *)event + UI_INPUT_EVENT_PADBIT);
        if (padBit == (s32)PAD_BUTTON_UP) {
            nextChild = menu_tree_find_up_child(menuTree, widget);
            if (menu_tree_child_is_selectable(menuTree, nextChild) != 0) {
                menu_tree_set_selected_child(menuTree, nextChild);
                result = MENU_NAV_UP;
            }
        } else if (padBit == (s32)PAD_BUTTON_DOWN) {
            nextChild = menu_tree_find_down_child(menuTree, widget);
            if (menu_tree_child_is_selectable(menuTree, nextChild) != 0) {
                menu_tree_set_selected_child(menuTree, nextChild);
                result = MENU_NAV_DOWN;
            }
        } else if (padBit == (s32)PAD_BUTTON_LEFT) {
            nextChild = menu_tree_find_left_child(menuTree, widget);
            if (menu_tree_child_is_selectable(menuTree, nextChild) != 0) {
                menu_tree_set_selected_child(menuTree, nextChild);
                result = MENU_NAV_LEFT;
            }
        } else if (padBit == (s32)PAD_BUTTON_RIGHT) {
            nextChild = menu_tree_find_right_neighbour(menuTree, widget);
            if (menu_tree_child_is_selectable(menuTree, nextChild) != 0) {
                menu_tree_set_selected_child(menuTree, nextChild);
                result = MENU_NAV_RIGHT;
            }
        }
    }
    return result;
}
s32 widget_list_entry_flag2_set(void *widget) {
    s32 flagged;
    s32 hasEntry;
    void *info;
    /* Returns nonzero when the widget's cached info block points at a list entry
     * whose FLAG_2 byte (+2) is set, so detached entries can be skipped on repaint.
     * NOTE (same execution): no byte-identical twin; entity_is_flagged is the closest
     * look-alike, testing the info flag bit and list-entry byte +1 instead of +2. */
    flagged = 0;
    hasEntry = flagged;
    info = *(void **)((u8 *)widget + WIDGET_INFO_BLOCK);
    if (info == NULL)
        goto check;
    if (*(void **)((u8 *)info + USER_WIDGET_INFO_LIST_ENTRY) == NULL)
        goto check;
    hasEntry = 1;
check:
    switch (hasEntry) {
    case 0:
        break;
    default:
        if (*(u8 *)((u8 *)*(void **)((u8 *)info + USER_WIDGET_INFO_LIST_ENTRY) + USER_LIST_ENTRY_FLAG_2) != 0)
            flagged = 1;
    }
    return flagged;
}

#pragma thumb on
s32 entity_is_flagged(void *entity) {
    register s32 flagged = 1;
    s32 guardFlagged;
    u8 *state = *(u8 **)((u8 *)entity + ENTITY_STATE_PTR_OFF);
    u8 *guard;
    /* Returns 1 when the entity is flagged: its state flag byte has ENTITY_STATE_FLAG_HELD
     * (bit 1) set, or the secondary guard object at +20 has a nonzero byte at +1.
     * Callers skip flagged entities. NOTE (same execution): no byte-identical twin;
     * the neighbour func_020ea48c tests the same state and guard pointers but reads
     * the guard byte at +2 and never checks the state flag bit. */
    if ((((u32)*state << 30) >> 31) != 0)
        goto return_flagged;
    guardFlagged = 0;
    guard = *(u8 **)(state + ENTITY_STATE_SUB_OFF);
    if (guard == 0)
        goto check_guard;
    if (guard[ENTITY_SUB_GUARD_FLAG_OFF] == 0)
        goto check_guard;
    guardFlagged = 1;
check_guard:
    if (guardFlagged != 0)
        goto return_flagged;
    flagged = 0;
return_flagged:
    return flagged;
}

#pragma thumb on
/* Move the shared background/info widget so its cached rectangle's top-left corner
 * sits at `position` (x/y at UI_POINT_X/Y): save the old width and height, write the
 * new top/left from the point, restore the right/bottom edges from the saved size,
 * then raise WIDGET_FLAG_DIRTY to request a repaint.  Does nothing when the widget
 * has no cached info block.  NOTE (same execution): find_similar found no
 * byte-identical sibling; the repeated info-block reloads are kept deliberately. */
void user_background_widget_slot_04(void *widget, void *position) {
    register u16 rectWidth;
    register void *info;
    register s32 rectHeight;
    void *infoReloadA;
    void *infoReloadB;
    void *infoReloadC;

    info = *(void **)((u8 *)widget + USER_BG_WIDGET_INFO);
    if (info != NULL) {
        rectWidth = (info != NULL) ? (*(s16 *)((u8 *)info + USER_WIDGET_RECT_RIGHT) - *(s16 *)((u8 *)info + USER_WIDGET_RECT_LEFT)) : 0;
        rectHeight = (info != NULL) ? (*(s16 *)((u8 *)info + USER_WIDGET_RECT_BOTTOM) - *(s16 *)((u8 *)info + USER_WIDGET_RECT_TOP)) : 0;
        *(s16 *)((u8 *)info + USER_WIDGET_RECT_LEFT) = *(s16 *)((u8 *)position + UI_POINT_X);
        *(s16 *)((u8 *)*(void **)((u8 *)widget + USER_BG_WIDGET_INFO) + USER_WIDGET_RECT_TOP) = *(s16 *)((u8 *)position + UI_POINT_Y);
        infoReloadA = *(void **)((u8 *)widget + USER_BG_WIDGET_INFO);
        *(s16 *)((u8 *)infoReloadA + USER_WIDGET_RECT_RIGHT) = *(s16 *)((u8 *)infoReloadA + USER_WIDGET_RECT_LEFT) + rectWidth;
        infoReloadB = *(void **)((u8 *)widget + USER_BG_WIDGET_INFO);
        *(s16 *)((u8 *)infoReloadB + USER_WIDGET_RECT_BOTTOM) = *(s16 *)((u8 *)infoReloadB + USER_WIDGET_RECT_TOP) + (u16)rectHeight;
        infoReloadC = *(void **)((u8 *)widget + USER_BG_WIDGET_INFO);
        *(u8 *)infoReloadC |= WIDGET_FLAG_DIRTY;
    }
}
s32 widget_owner_reset_state_thunk(s32 owner) {
    void widget_owner_reset_transition(s32 *);
    /* Passthrough reset callback: clear the widget owner's state word at +0 via the
     * reset helper, then return the owner pointer unchanged so it can be chained.
     * NOTE (same execution): the clear-then-return-arg body is identical in
     * resource_detail_widget_clear_thunk, user_radio_button_widget_slot_00,
     * selection_changed_event_slot_01 and timer1_irq_thunk. */
    widget_owner_reset_transition((s32 *)owner);
    return owner;
}

/* Clear the widget owner's transition command word at +0 back to kind NONE,
 * cancelling any transition written by the widget_owner_init_*_transition setters.
 * NOTE (same execution): widget_owner_reset_state_thunk performs this same store
 * through this helper before returning the owner, and the init setters write
 * WIDGET_TRANSITION_KIND_FULL/FULL_ALT/SCALED to the same word. */
void widget_owner_reset_transition(s32 *owner) {
    M2C_FIELD(owner, s32 *, WIDGET_TRANSITION_KIND) = WIDGET_TRANSITION_KIND_NONE;
}

/* Set one bit in the widget owner's u16 transition-flags word at
 * WIDGET_TRANSITION_FLAGS (+4); widget_owner_test_flag reads that bit back.
 * NOTE (same execution): no other function shares this body - widget_owner_test_flag
 * tests the same bit instead of setting it, and the init setters write 65535 to it. */
void widget_owner_set_flag(void *owner, s32 flagIndex) {
    M2C_FIELD(owner, u16 *, WIDGET_TRANSITION_FLAGS) = (u16)(M2C_FIELD(owner, u16 *, WIDGET_TRANSITION_FLAGS) | (1 << flagIndex));
}

/* Write a kind-1 (full) transition command into a widget owner: kind at +0, flags
 * 65535 at +4, duration at +6, start percent at +8 and the tracked value at +11.
 * SAME EXECUTION: widget_owner_init_full_alt_transition writes the same flags and
 * duration with kind 2 plus a +10 param, and widget_owner_init_scaled_transition
 * writes kind 3 with a second percent at +9 and a zero tracked value. */
void widget_owner_init_full_transition(void *owner, s8 trackedValue, s16 duration, s8 percent) {
    M2C_FIELD(owner, s32 *, WIDGET_TRANSITION_KIND) = WIDGET_TRANSITION_KIND_FULL;
    M2C_FIELD(owner, s16 *, WIDGET_TRANSITION_FLAGS) = 255;
    M2C_FIELD(owner, s16 *, WIDGET_TRANSITION_DURATION) = duration;
    M2C_FIELD(owner, s8 *, WIDGET_TRANSITION_PERCENT_FROM) = percent;
    M2C_FIELD(owner, s8 *, WIDGET_TRANSITION_TRACK_PARAM) = trackedValue;
}

#pragma thumb on
/* Writes the kind-2 (full-alt) transition command into a widget owner: command word at +0,
 * flags 65535 at +4, duration at +6, percent at +8, the kind-2 param at +10 and the
 * tracked value at +11. NOTE (same execution): widget_owner_init_full_transition writes the
 * same flags/duration/percent/tracked-value fields but sets kind 1, omits +10, and takes its
 * tracked value as the first argument; widget_owner_init_scaled_transition writes kind 3. */
void widget_owner_init_full_alt_transition(void *owner, s8 param, s8 trackedValue, s16 duration, u8 percent) {
    M2C_FIELD(owner, s32 *, WIDGET_TRANSITION_KIND) = WIDGET_TRANSITION_KIND_FULL_ALT;
    M2C_FIELD(owner, s16 *, WIDGET_TRANSITION_FLAGS) = 255;
    M2C_FIELD(owner, s16 *, WIDGET_TRANSITION_DURATION) = duration;
    M2C_FIELD(owner, u8 *, WIDGET_TRANSITION_PERCENT_FROM) = percent;
    M2C_FIELD(owner, s8 *, WIDGET_TRANSITION_KIND2_PARAM) = param;
    M2C_FIELD(owner, s8 *, WIDGET_TRANSITION_TRACK_PARAM) = trackedValue;
}

/* Writes the kind-3 (scaled) transition command into a widget owner: the scaled command
 * word at +0, flags 65535 at +4, duration at +6, the start/end s8 percentages at +8/+9
 * and a zero tracked value at +11. NOTE (same execution):
 * widget_owner_init_full_alt_transition and widget_owner_init_full_transition write the
 * same flags/duration fields and their kind's command word, but differ in the
 * percentage/tracked-value layout. */
void widget_owner_init_scaled_transition(void *owner, s16 duration, s8 percentFrom, s8 percentTo) {
    M2C_FIELD(owner, s32 *, WIDGET_TRANSITION_KIND) = WIDGET_TRANSITION_KIND_SCALED;
    M2C_FIELD(owner, s16 *, WIDGET_TRANSITION_FLAGS) = 255;
    M2C_FIELD(owner, s16 *, WIDGET_TRANSITION_DURATION) = duration;
    M2C_FIELD(owner, s8 *, WIDGET_TRANSITION_PERCENT_FROM) = percentFrom;
    M2C_FIELD(owner, s8 *, WIDGET_TRANSITION_PERCENT_TO) = percentTo;
    M2C_FIELD(owner, s8 *, WIDGET_TRANSITION_TRACK_PARAM) = 0;
}

/* Returns 1 when flag bit `flagIndex` is set in the widget owner's u16 flags word
 * at +4, 0 otherwise; reads back the bit written by widget_owner_set_flag.
 * NOTE (same execution): no other function shares this body - widget_owner_set_flag
 * writes the same bit instead of testing it. */
s32 widget_owner_test_flag(void *owner, s32 flagIndex) {
    if (M2C_FIELD(owner, u16 *, WIDGET_TRANSITION_FLAGS) & (1 << flagIndex)) {
        return 1;
    }
    return 0;
}

s32 widget_owner_reset_and_init_lerp(s32 owner) {
    M2C_UNK lerp_object_init(s32);
    M2C_UNK widget_owner_reset_state_thunk();
    /* Zero the owner's state word through the reset thunk (r0 still holds `owner`),
     * then initialise the lerp object embedded at +12 and return the owner unchanged.
     * NOTE (same execution): widget_owner_reset_state_thunk clears the owner's +0 word;
     * widget_owner_finish_lerp finalises that same +12 lerp object; and the *_slot_01
     * thunks (e.g. user_units_tab_slot_01) share this call-then-return skeleton. */
    widget_owner_reset_state_thunk();
    lerp_object_init(owner + 12);
    return owner;
}

/* Slot callback that finalises the transition lerp embedded at USER_OWNER_LERP
 * (+12) in a widget owner state object, then returns the same owner pointer so
 * the wrapper can be chained. NOTE (same execution): byte-identical to the
 * finalise-one-owned-member-and-return-self wrappers dialog_panel_desc_slot_00,
 * world_mark_effect_slot_00 and overlay_item_record_slot_00; the sibling
 * widget_owner_reset_and_init_lerp shares this call-then-return skeleton. */
s32 widget_owner_finish_lerp(s32 owner) {
    M2C_UNK lerp_finish(s32);
    lerp_finish(owner + USER_OWNER_LERP);
    return owner;
}

/* Returns 1 once a running widget-owner transition has passed the percentage
 * threshold stored at +8: the owner's fixed-point lerp output (read from +12) is
 * compared against (percent << 12). Returns 0 when no transition is active
 * (+44 clear) or the threshold has not been reached yet.
 * NOTE (same execution): widget_owner_advance_lerp gates its lerp_update with the
 * same +44 active flag, and user_button_widget_slot_03 / user_text_widget_slot_03
 * call this helper to decide when to apply a mid-transition effect. */
s32 widget_owner_transition_elapsed(void *owner) {
    M2C_UNK widget_owner_read_transition_value(s32 *, void *);
    s32 transitionValue;

    if (M2C_FIELD(owner, u8 *, WIDGET_TRANSITION_FLAG_ACTIVE) != 0) {
        widget_owner_read_transition_value(&transitionValue, owner);
        if (transitionValue > (s32)(M2C_FIELD(owner, u8 *, WIDGET_TRANSITION_PERCENT_FROM) << WIDGET_TRANSITION_FIXED_SHIFT)) {
            return 1;
        }
        return 0;
    }
    return 0;
}

#pragma thumb on
void widget_owner_start_transition(void *owner) {
    void lerp_start(void *, s32 *, s32 *, u16, s32);
    s32 s32_divmod(s32, s32);
    s32 scaledFrom;
    s32 scaledTo;
    s32 fullFrom1;
    s32 fullTo1;
    s32 fullFrom2;
    s32 fullTo2;
    u8 trackedValue;

    /* Starts the owner's fixed-point transition lerp at +12 according to the command
     * word at +0. Kind 1 and kind 2 have the SAME execution: both sweep 0 -> 100<<12
     * and copy +11 to +51 while setting the tracking flag at +47; kind 3 instead
     * sweeps between the two 31/100-scaled percentages at +8/+9 and sets +46. */
    if (*(s32 *)owner == WIDGET_TRANSITION_KIND_FULL) {
        goto kind_full;
    }
    if (*(s32 *)owner == WIDGET_TRANSITION_KIND_FULL_ALT) {
        goto kind_full_alt;
    }
    if (*(s32 *)owner != WIDGET_TRANSITION_KIND_SCALED) {
        return;
    }
    scaledFrom = s32_divmod(WIDGET_TRANSITION_SCALE_MAX * *(u8 *)((u8 *)owner + WIDGET_TRANSITION_PERCENT_FROM), 100) << WIDGET_TRANSITION_FIXED_SHIFT;
    scaledTo = s32_divmod(WIDGET_TRANSITION_SCALE_MAX * *(u8 *)((u8 *)owner + WIDGET_TRANSITION_PERCENT_TO), 100) << WIDGET_TRANSITION_FIXED_SHIFT;
    lerp_start((u8 *)owner + WIDGET_TRANSITION_LERP, &scaledFrom, &scaledTo, *(u16 *)((u8 *)owner + WIDGET_TRANSITION_DURATION), 1);
    *(u8 *)((u8 *)owner + WIDGET_TRANSITION_FLAG_SCALED) = 1;
    return;

kind_full:
    fullFrom1 = 0;
    fullTo1 = WIDGET_TRANSITION_FULL_END;
    lerp_start((u8 *)owner + WIDGET_TRANSITION_LERP, &fullFrom1, &fullTo1, *(u16 *)((u8 *)owner + WIDGET_TRANSITION_DURATION), 1);
    trackedValue = *(u8 *)((u8 *)owner + WIDGET_TRANSITION_TRACK_PARAM);
    *(u8 *)((u8 *)owner + WIDGET_TRANSITION_FLAG_TRACK) = 1;
    *(u8 *)((u8 *)owner + WIDGET_TRANSITION_TRACK_VALUE) = trackedValue;
    return;

kind_full_alt:
    fullFrom2 = 0;
    fullTo2 = WIDGET_TRANSITION_FULL_END;
    lerp_start((u8 *)owner + WIDGET_TRANSITION_LERP, &fullFrom2, &fullTo2, *(u16 *)((u8 *)owner + WIDGET_TRANSITION_DURATION), 1);
    trackedValue = *(u8 *)((u8 *)owner + WIDGET_TRANSITION_TRACK_PARAM);
    *(u8 *)((u8 *)owner + WIDGET_TRANSITION_FLAG_TRACK) = 1;
    *(u8 *)((u8 *)owner + WIDGET_TRANSITION_TRACK_VALUE) = trackedValue;
}
void widget_owner_advance_lerp(void *owner) {
    M2C_UNK lerp_update(void *);
    /* Advances the widget owner's fixed-point transition lerp: when its running flag
     * (+44) is set, step the lerp object at +12. NOTE (same execution):
     * widget_owner_transition_elapsed (this file) gates on the very same +44 flag,
     * and widget_owner_finish_lerp finalises that same +12 lerp object. */
    if (((UserWidgetOwnerState *)owner)->running != 0) {
        lerp_update(((UserWidgetOwnerState *)owner)->lerp);
    }
}

#pragma thumb on
void *collection_manager_init(void *collection) {
    void collection_reset_defaults(void *);
    void bit_array_init(void *);
    void bit_array_init_sized(void *, s32);
    extern M2C_UNK g_user_unlockable_manager_vtable;
    void *manager = collection;

    /* Initialises the collection-manager effect kept in g_collection_manager: installs
     * the user-unlockable-manager vtable at +0, clears the live flag arrays A/B at
     * +4/+20, allocates the 289-entry saved copies at +36/+52, then registers the
     * default objects. NOTE (same execution): user_action_query_init builds the map-selection
     * object with the same vtable + embedded-subobject + finaliser shape, and the
     * user_unlockable_manager_slot_00/_01 handlers tear down these four bit arrays. */
    *(void **)manager = &g_user_unlockable_manager_vtable;
    bit_array_init((u8 *)manager + COLLECTION_FLAG_ARRAY_A);
    bit_array_init((u8 *)manager + COLLECTION_FLAG_ARRAY_B);
    bit_array_init_sized((u8 *)manager + COLLECTION_FLAG_ARRAY_A_SAVED, COLLECTION_SAVED_FLAG_BIT_COUNT);
    bit_array_init_sized((u8 *)manager + COLLECTION_FLAG_ARRAY_B_SAVED, COLLECTION_SAVED_FLAG_BIT_COUNT);
    collection_reset_defaults(manager);
    return manager;
}

s32 user_unlockable_manager_slot_00(s32 manager) {
    M2C_UNK bit_array_dtor(s32);

    /* Vtable slot 00 destructor for the collection/unlockable manager: release the
     * saved copies and then the live flag arrays A/B, leaving the manager effect
     * itself for the caller to free. NOTE (same execution): slot_01 runs this same
     * bit-array teardown in the same order, then effect_free()s the manager. */
    bit_array_dtor(manager + COLLECTION_FLAG_ARRAY_B_SAVED);
    bit_array_dtor(manager + COLLECTION_FLAG_ARRAY_A_SAVED);
    bit_array_dtor(manager + COLLECTION_FLAG_ARRAY_B);
    bit_array_dtor(manager + COLLECTION_FLAG_ARRAY_A);
    return manager;
}

/* Destroys a collection / user-unlockable manager (vtable slot 01): tears down the
 * saved and live flag bit arrays in reverse construction order (B saved, A saved,
 * B live, A live), frees the manager effect itself, and returns the same handle.
 * NOTE (same execution): user_unlockable_manager_slot_00 runs the identical
 * four-array teardown but leaves the manager effect allocated; the final
 * dtor-then-effect_free step is shared with bit_array_delete. */
s32 user_unlockable_manager_slot_01(s32 manager) {
    M2C_UNK effect_free(s32);
    bit_array_dtor(manager + COLLECTION_FLAG_ARRAY_B_SAVED);
    bit_array_dtor(manager + COLLECTION_FLAG_ARRAY_A_SAVED);
    bit_array_dtor(manager + COLLECTION_FLAG_ARRAY_B);
    bit_array_dtor(manager + COLLECTION_FLAG_ARRAY_A);
    effect_free(manager);
    return manager;
}

#pragma thumb on
void skirmish_overlay_request_unlocked_reward_items(void *collection) {
    void *catalog_object_find_by_gfx_id(u32);
    void skirmish_overlay_request_item(u16);
    s32 collection_gfx_item_is_available(void *, void *);
    u32 gfxId;
    void *object;

    /* Walk every gfx id known to the collection and request each available
     * reward-kind store item (kinds 5, 7, 9 and 11) in the skirmish overlay.
     * NOTE (same execution): no byte-identical whole-function twin; the gfx-id
     * scan shares its shape with the catalog scans in catalog_object_find_by_gfx_id
     * and count_character_items, while skirmish_overlay_request_item and the
     * single-item helpers func_020a6744 / func_020a6794 / func_020a6820 perform the
     * request itself. */
    gfxId = 0;
    while (gfxId < (u32)M2C_FIELD(collection, u32 *, COLLECTION_FLAG_ARRAY_A_SAVED_COUNT)) {
        object = catalog_object_find_by_gfx_id((u16)gfxId);
        if (collection_gfx_item_is_available(collection, object) != 0) {
            u8 itemKind = M2C_FIELD(M2C_FIELD(object, void **, CATALOG_ITEM_INFO), u8 *, CATALOG_ITEM_KIND);
            switch (itemKind) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 6:
            case 8:
            case 10:
                break;
            case REWARDS_KIND_ITEM59:
            case REWARDS_KIND_REWARD:
            case REWARDS_KIND_ITEM19:
            case REWARDS_KIND_ITEM47:
                skirmish_overlay_request_item(M2C_FIELD(M2C_FIELD(object, void **, CATALOG_INFO), u16 *, CATALOG_ID));
                break;
            }
        }
        gfxId++;
    }
}
#pragma thumb on
/* Tests whether a catalog game id counts as a featured game for collection
 * bookkeeping.  The reserved ids 0 and 2..9 are rejected outright; every other id
 * (including 1) is forwarded through the profile_game_is_featured_thunk wrapper to
 * profile_game_is_featured, whose result becomes this function's return value.
 * NOTE (same execution): that forwarding path reaches the same featured-game
 * predicate store_mini_figs_refresh_item_list calls through the same thunk; no
 * byte-identical whole-function twin exists. */
s32 collection_game_is_featured(u32 gameId) {
    s32 profile_game_is_featured_thunk(u32);
    switch (gameId) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        return 0;
    case 1:
    default:
        ((void (*)(u32))profile_game_is_featured_thunk)(gameId);
    }
}
/* Tail-call wrapper: passes a profile-card game id through to
 * profile_game_is_featured and returns whether the game is featured.
 * NOTE (same execution): identical to calling profile_game_is_featured
 * directly; it exists only so callers can reference a distinct symbol. */
s32 profile_game_is_featured_thunk(u32 gameId) {
    s32 profile_game_is_featured(s32 gameId);
    return profile_game_is_featured(gameId);
}

/* Maps a profile-card game id (0..181) to the text id of that game's name on
 * the card; ids with no known name yield TEXT_ID_NONE. The same game-id domain
 * is also interpreted by profile_game_is_catalogued, profile_game_is_featured and get_profile_game_group_id. */
s32 get_profile_game_name_text_id(u32 gameId) {
    s32 textId = TEXT_ID_NONE;
    switch (gameId) {
    case 1:
        textId = 187;
        break;
    case 21:
        textId = 188;
        break;
    case 80:
        textId = 189;
        break;
    case 101:
        textId = 190;
        break;
    case 41:
        textId = 191;
        break;
    case 61:
        textId = 192;
        break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        textId = 193;
        break;
    case 20:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
        textId = 194;
        break;
    case 40:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
        textId = 197;
        break;
    case 60:
    case 62:
    case 63:
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
        textId = 198;
        break;
    case 81:
    case 82:
    case 83:
    case 84:
    case 85:
    case 86:
    case 87:
    case 88:
    case 89:
        textId = 195;
        break;
    case 100:
    case 102:
    case 103:
    case 104:
    case 105:
    case 106:
    case 107:
    case 108:
    case 109:
        textId = 196;
        break;
    case 162:
        textId = 199;
        break;
    case 163:
        textId = 200;
        break;
    case 161:
        textId = 201;
        break;
    case 166:
        textId = 202;
        break;
    case 167:
        textId = 203;
        break;
    case 165:
        textId = 204;
        break;
    case 146:
        textId = 211;
        break;
    case 147:
        textId = 212;
        break;
    case 145:
        textId = 213;
        break;
    case 150:
        textId = 214;
        break;
    case 151:
        textId = 215;
        break;
    case 149:
        textId = 216;
        break;
    case 130:
        textId = 205;
        break;
    case 131:
        textId = 206;
        break;
    case 129:
        textId = 207;
        break;
    case 134:
        textId = 208;
        break;
    case 135:
        textId = 209;
        break;
    case 133:
        textId = 210;
        break;
    case 175:
        textId = 217;
        break;
    case 176:
        textId = 218;
        break;
    case 177:
        textId = 222;
        break;
    case 178:
        textId = 221;
        break;
    case 180:
        textId = 219;
        break;
    case 179:
        textId = 220;
        break;
    case 181:
        textId = 223;
        break;
    }
    return textId;
}

/* Returns whether a catalog id belongs to the collectible-maps set (255..268
 * except 259 and 261). NOTE (same execution): catalog_id_is_collectible_map is byte-for-byte
 * this same switch, used by the collection-progress counter. */
s32 catalog_id_is_map(s32 itemId) {
    switch (itemId) {
    case 255:
    case 256:
    case 257:
    case 258:
    case 260:
    case 262:
    case 263:
    case 264:
    case 265:
    case 266:
    case 267:
    case 268:
        return 1;
    default:
        return 0;
    }
}

/* Returns whether a catalog id belongs to the collectible-maps set (255..268
 * except 259 and 261). NOTE (same execution): byte-for-byte identical to
 * catalog_id_is_map; this copy is used by the collection-progress counter. */
s32 catalog_id_is_collectible_map(s32 itemId) {
    switch (itemId) {
    case 255:
    case 256:
    case 257:
    case 258:
    case 260:
    case 262:
    case 263:
    case 264:
    case 265:
    case 266:
    case 267:
    case 268:
        return 1;
    default:
        return 0;
    }
}

#pragma thumb on
/* Same execution as the original: returns 1 (true) for x in
 * {0, 1, 10-21, 30-41, 50-61, 70-81, 90-101, 129, 131, 133-135,
 *  145-147, 149-151, 161-163, 165-167, 175-180}, and 0 otherwise.
 * Byte-for-byte match is blocked by MWCC jump-table/tail-stub codegen
 * under DS/2.0/sp2p2 (stride lsl #5 vs #3, bge/beq vs blt/bne, cmp #0
 * placement); it needs a compiler/flags setup change, not C rewriting. */
s32 profile_game_is_catalogued(s32 x) {
 if (x <= 151) {
  if (x >= 151) goto yes;
  if (x <= 134) {
   if (x >= 134) goto yes;
   if (x >= 130) { if (x > 130) goto mid; goto yes; }
   if (x <= 109) { switch(x) { case 0: case 1: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39: case 40: case 41: case 50: case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59: case 60: case 61: case 70: case 71: case 72: case 73: case 74: case 75: case 76: case 77: case 78: case 79: case 80: case 81: case 90: case 91: case 92: case 93: case 94: case 95: case 96: case 97: case 98: case 99: case 100: case 101: goto yes; case 102: case 103: case 104: case 105: case 106: case 107: case 108: case 109: goto no; default: if (x == 129) goto yes; goto no; } }
   else if (x == 129) goto yes;
  } else {
   if (x <= 146) { if (x == 146) goto yes; if (x <= 135) { if (x == 135) goto yes; } else if (x == 145) goto yes; }
   else if (x <= 149) { if (x == 149 || x == 147) goto yes; } else if (x == 150) goto yes;
  }
 } else {
  if (x <= 167) { if (x == 167) goto yes; if (x <= 163) { if (x == 163) goto yes; if (x <= 161) { if (x == 161) goto yes; } else if (x == 162) goto yes; } else if (x <= 165) { if (x == 165) goto yes; } else if (x == 166) goto yes; }
  else if (x <= 177) { if (x == 177) goto yes; if (x <= 175) { if (x == 175) goto yes; } else if (x == 176) goto yes; } else if (x <= 179) { if (x == 179 || x == 178) goto yes; } else if (x == 180) goto yes;
 }
mid: if (x == 131 || x == 133) goto yes;
no: return 0;
yes: return 1;
}
/* Returns 1 for a featured profile-card game id: any catalogued id passes
 * profile_game_is_catalogued, then the first two ids of each 20-id game group
 * (0/1, 20/21, 40/41, 60/61, 80/81, 100/101) plus specials 131, 135, 147, 151,
 * 163, 167 and 175..181. Same execution: none of the other game-id helpers
 * shares this predicate (see the profile-card game-id notes in common.h). */
s32 profile_game_is_featured(s32 gameId) {
    s32 profile_game_is_catalogued(s32);
    if (profile_game_is_catalogued(gameId) != 0) {
        return 1;
    }
    switch (gameId) {
    case 0:
    case 1:
    case 20:
    case 21:
    case 40:
    case 41:
    case 60:
    case 61:
    case 80:
    case 81:
    case 100:
    case 101:
    case 131:
    case 135:
    case 147:
    case 151:
    case 163:
    case 167:
    case 175:
    case 176:
    case 177:
    case 178:
    case 179:
    case 180:
    case 181:
        return 1;
    default:
        return 0;
    }
}
/* Allocate and initialise the collection manager for the selected save slot, then
 * publish it in g_collection_manager (NULL when the allocation fails).
 * NOTE (same execution): action_select_effect_create, board_pos_registry_create and key_config_ui_manager_create share this
 * allocate-then-init-and-store skeleton; none is a byte-identical twin. */
void collection_manager_create(void) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    void *collection_manager_init(void *);
    extern M2C_UNK g_collection_manager_alloc_tag;
    extern s32 g_collection_manager;
    s32 manager;

    manager = effect_alloc(COLLECTION_MANAGER_EFFECT_SIZE, &g_collection_manager_alloc_tag, COLLECTION_MANAGER_ALLOC_LINE);
    if (manager != 0) {
        manager = (s32)collection_manager_init((void *)manager);
    }
    g_collection_manager = manager;
}

/* Destroy the global collection/unlockable manager through its vtable slot 1
 * (user_unlockable_manager_slot_01, which also frees the effect), then clear the
 * published handle. Pairs with collection_manager_create.
 * NOTE (same execution): sim_active_simulation_destroy, magic_influence_pool_destroy,
 * spell_target_pool_destroy and spell_query_pos_list_release destroy-and-clear their
 * own singleton with this same body. */
void collection_manager_destroy(void) {
    extern M2C_UNK g_collection_manager;
    M2C_UNK manager;
    manager = g_collection_manager;
    if (manager != 0) {
        ((void (*)(M2C_UNK))(*(M2C_UNK **)manager)[COLLECTION_MANAGER_VT_DESTROY])(manager);
    }
    g_collection_manager = 0;
}

/* Maps a profile-card game id (0..181) to its six-way group id (124..129): each
 * 20-id block, a special id (175..180) and a few extra ids fold into one group,
 * and unrecognised ids fall back to the first group. NOTE (distinct execution):
 * this shares the game-id domain with profile_game_is_catalogued,
 * profile_game_is_featured and get_profile_game_name_text_id, but none of them
 * yields the same value -- here the result is a group id (a 0..5 index once
 * PROFILE_GAME_GROUP_FIRST is subtracted). */
s32 get_profile_game_group_id(s32 gameId) {
    if (((gameId >= 0) && (gameId <= 19)) || (gameId == 175) || ((gameId >= 161) && (gameId <= 163))) {
        return PROFILE_GAME_GROUP_CASTLE_A;
    }
    if (((gameId >= 20) && (gameId <= 39)) || (gameId == 176) || ((gameId >= 165) && (gameId <= 167))) {
        return PROFILE_GAME_GROUP_CASTLE_B;
    }
    if (((gameId >= 40) && (gameId <= 59)) || (gameId == 177) || ((gameId >= 145) && (gameId <= 147))) {
        return PROFILE_GAME_GROUP_PIRATE_A;
    }
    if (((gameId >= 60) && (gameId <= 79)) || (gameId == 178) || ((gameId >= 149) && (gameId <= 151))) {
        return PROFILE_GAME_GROUP_PIRATE_B;
    }
    if (((gameId >= 80) && (gameId <= 99)) || (gameId == 180) || ((gameId >= 129) && (gameId <= 131))) {
        return PROFILE_GAME_GROUP_MARS_A;
    }
    if (((gameId >= 100) && (gameId <= 119)) || (gameId == 179) || ((gameId >= 133) && (gameId <= 135))) {
        return PROFILE_GAME_GROUP_MARS_B;
    }
    return PROFILE_GAME_GROUP_FIRST;
}

#pragma thumb on
/* Returns 1 for the seven special profile-card game ids (175..181), 0 for any
 * other id. NOTE (same execution): profile_game_is_featured accepts this block
 * too, but along with many other ids; only this helper tests exactly 175..181. */
s32 profile_game_is_special(s32 gameId) {
    switch (gameId) {
    case PROFILE_GAME_SPECIAL_FIRST:
    case 176:
    case 177:
    case 178:
    case 179:
    case 180:
    case PROFILE_GAME_SPECIAL_LAST:
        return 1;
    default:
        return 0;
    }
}
