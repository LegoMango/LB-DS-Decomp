/* 26 functions from 0x020E52C4 to 0x020E62C4 (main), found by ds-decomp. */
#include "common.h"
/* Bits of a widget's shared info block that control button refresh. */
typedef struct {
    unsigned char flag : 1;         /* bit 0: this button is a toggle/flag button */
    unsigned char unused1 : 1;
    unsigned char needsRefresh : 1; /* bit 2: force the animation refresh */
} Flag020E5628;

#pragma cplusplus on
/* Vtable interface of a user-button widget; m2() returns its state object. */
/* The combo widget shares this file and uses its own vtable at user_combo_widget_vtable. */
struct Obj020E52C4 {
    virtual void m0();
    virtual void m1();
    virtual void *m2();
};
#pragma cplusplus off

#pragma thumb on
/* Tear down a user-button widget without returning it to its node pool: set its
 * vtable, release the three owned effects at +20/+24/+28 through vtable[1], flag
 * the cached handle for release, finish the animation helper's lerp and detach
 * the base user widget.
 * NOTE (same execution): user_button_widget_teardown and the other slot_00
 * variants run this same teardown. */
void *user_button_widget_slot_00(void *widget) {
    M2C_UNK user_widget_teardown(void *);
    M2C_UNK widget_owner_finish_lerp(void *);
    extern M2C_UNK user_button_widget_vtable;
    void **ownedEffect;
    void (**destroyVtable)(void *);

    M2C_FIELD(widget, M2C_UNK **, 0) = &user_button_widget_vtable;
    ownedEffect = M2C_FIELD(widget, void ***, USER_BTN_EFFECT_B);
    if (ownedEffect != NULL) {
        if (ownedEffect != NULL) {
            destroyVtable = (void (**)(void *))*ownedEffect;
            destroyVtable[1](ownedEffect);
        }
        M2C_FIELD(widget, void ***, USER_BTN_EFFECT_B) = NULL;
    }
    ownedEffect = M2C_FIELD(widget, void ***, USER_BTN_EFFECT_A);
    if (ownedEffect != NULL) {
        if (ownedEffect != NULL) {
            destroyVtable = (void (**)(void *))*ownedEffect;
            destroyVtable[1](ownedEffect);
        }
        M2C_FIELD(widget, void ***, USER_BTN_EFFECT_A) = NULL;
    }
    ownedEffect = M2C_FIELD(widget, void ***, USER_BTN_EFFECT_TEXT);
    if (ownedEffect != NULL) {
        if (ownedEffect != NULL) {
            destroyVtable = (void (**)(void *))*ownedEffect;
            destroyVtable[1](ownedEffect);
        }
        M2C_FIELD(widget, void ***, USER_BTN_EFFECT_TEXT) = NULL;
    }
    if (M2C_FIELD(widget, s32 *, USER_BTN_CACHED_HANDLE) != 0) {
        ref_handle_mark_release(widget + USER_BTN_CACHED_HANDLE);
        M2C_FIELD(widget, s32 *, USER_BTN_CACHED_HANDLE) = 0;
    }
    widget_owner_finish_lerp(widget + USER_BTN_ANIM_HELPER);
    user_widget_teardown(widget);
    return widget;
}

void *user_button_widget_slot_01(void *widget) {
    M2C_UNK node_pool_release_item(void *, s32);
    M2C_UNK user_widget_teardown(void *);
    M2C_UNK widget_owner_finish_lerp(void *);
    extern M2C_UNK user_button_widget_vtable;
    extern s32 g_user_widget_node_pool;
    void **ownedEffect;
    void (**destroyVtable)(void *);

    /* Destroy a user-button widget: drop its three owned effects through their
     * vtable[1], flag the cached handle for release, tick the animation helper and
     * finally return the widget itself to its node pool.  NOTE (same execution):
     * user_button_widget_slot_00, user_button_widget_teardown and the other slot_00 variants run
     * the same teardown minus the node-pool release. */
    M2C_FIELD(widget, M2C_UNK **, 0) = &user_button_widget_vtable;
    ownedEffect = M2C_FIELD(widget, void ***, USER_BTN_EFFECT_B);
    if (ownedEffect != NULL) {
        if (ownedEffect != NULL) {
            destroyVtable = (void (**)(void *))*ownedEffect;
            destroyVtable[1](ownedEffect);
        }
        M2C_FIELD(widget, void ***, USER_BTN_EFFECT_B) = NULL;
    }
    ownedEffect = M2C_FIELD(widget, void ***, USER_BTN_EFFECT_A);
    if (ownedEffect != NULL) {
        if (ownedEffect != NULL) {
            destroyVtable = (void (**)(void *))*ownedEffect;
            destroyVtable[1](ownedEffect);
        }
        M2C_FIELD(widget, void ***, USER_BTN_EFFECT_A) = NULL;
    }
    ownedEffect = M2C_FIELD(widget, void ***, USER_BTN_EFFECT_TEXT);
    if (ownedEffect != NULL) {
        if (ownedEffect != NULL) {
            destroyVtable = (void (**)(void *))*ownedEffect;
            destroyVtable[1](ownedEffect);
        }
        M2C_FIELD(widget, void ***, USER_BTN_EFFECT_TEXT) = NULL;
    }
    if (M2C_FIELD(widget, s32 *, USER_BTN_CACHED_HANDLE) != 0) {
        ref_handle_mark_release(widget + USER_BTN_CACHED_HANDLE);
        M2C_FIELD(widget, s32 *, USER_BTN_CACHED_HANDLE) = 0;
    }
    widget_owner_finish_lerp(widget + USER_BTN_ANIM_HELPER);
    user_widget_teardown(widget);
    node_pool_release_item(widget, g_user_widget_node_pool);
    return widget;
}

void *user_button_widget_teardown(void *widget) {
    M2C_UNK user_widget_teardown(void *);
    M2C_UNK widget_owner_finish_lerp(void *);
    extern M2C_UNK user_button_widget_vtable;
    void **ownedEffect;
    void (**destroyVtable)(void *);

    /* Tear down a user-button-derived widget: set its vtable, drop the three owned effects at
     * +20/+24/+28 through their vtable[1], flag the cached handle at +36 for release, finish
     * the animation helper's lerp at +88 and detach the base user widget's effect.
     * NOTE (same execution): user_button_widget_slot_00 has exactly this body; this helper is
     * shared by the palette- and radio-button destructors in main_020E72B0.c. */
    M2C_FIELD(widget, M2C_UNK **, 0) = &user_button_widget_vtable;
    ownedEffect = M2C_FIELD(widget, void ***, USER_BTN_EFFECT_B);
    if (ownedEffect != NULL) {
        if (ownedEffect != NULL) {
            destroyVtable = (void (**)(void *))*ownedEffect;
            destroyVtable[1](ownedEffect);
        }
        M2C_FIELD(widget, void ***, USER_BTN_EFFECT_B) = NULL;
    }
    ownedEffect = M2C_FIELD(widget, void ***, USER_BTN_EFFECT_A);
    if (ownedEffect != NULL) {
        if (ownedEffect != NULL) {
            destroyVtable = (void (**)(void *))*ownedEffect;
            destroyVtable[1](ownedEffect);
        }
        M2C_FIELD(widget, void ***, USER_BTN_EFFECT_A) = NULL;
    }
    ownedEffect = M2C_FIELD(widget, void ***, USER_BTN_EFFECT_TEXT);
    if (ownedEffect != NULL) {
        if (ownedEffect != NULL) {
            destroyVtable = (void (**)(void *))*ownedEffect;
            destroyVtable[1](ownedEffect);
        }
        M2C_FIELD(widget, void ***, USER_BTN_EFFECT_TEXT) = NULL;
    }
    if (M2C_FIELD(widget, s32 *, USER_BTN_CACHED_HANDLE) != 0) {
        ref_handle_mark_release(widget + USER_BTN_CACHED_HANDLE);
        M2C_FIELD(widget, s32 *, USER_BTN_CACHED_HANDLE) = 0;
    }
    widget_owner_finish_lerp(widget + USER_BTN_ANIM_HELPER);
    user_widget_teardown(widget);
    return widget;
}

#pragma cplusplus on
/* Start a full-alt transition on a UI widget's owner and mark the widget's face dirty:
 * write the transition command through the owner returned by vtable slot 2 (m2()),
 * start the owner lerp, then raise WIDGET_INFO_REFRESH_FLAG on the shared info block.
 * Unlike the general start_widget_full_alt_transition helper this variant assumes a
 * non-NULL owner. NOTE (same execution): start_widget_full_alt_transition,
 * start_widget_full_transition and start_widget_scaled_transition share the same
 * start-transition / dirty-flag tail; finish_ui_widget is the snap counterpart used by
 * the same UI-widget dispatcher. */
extern "C" void start_ui_widget(void *widget, s32 param, s32 trackedValue, s32 duration, u8 percent) {
    M2C_UNK widget_owner_init_full_alt_transition(s32, s32, s32, s32, u8);
    M2C_UNK widget_owner_start_transition();
    struct Obj020E52C4 *obj = (struct Obj020E52C4 *)widget;
    u8 *infoFlags;

    widget_owner_init_full_alt_transition((s32)obj->m2(), param, trackedValue, duration, percent);
    obj->m2();
    widget_owner_start_transition();
    infoFlags = *(u8 **)((u8 *)widget + WIDGET_INFO_BLOCK);
    if (infoFlags != NULL) {
        *infoFlags |= WIDGET_INFO_REFRESH_FLAG;
    }
}
#pragma cplusplus off
void *user_button_widget_get_owner_state(void *self) {
    /* Vtable slot 2 (m2()): return the widget's owner state block at +88, the object
     * initialised by widget_owner_reset_and_init_lerp and ticked by
     * widget_owner_finish_lerp. NOTE (same execution): no byte-identical twin;
     * user_sprite_widget_slot_02 and user_text_widget_get_owner_state are the same accessor
     * for their widget classes, differing only in the owner-block offset (+80/+36). */
    return (u8 *)self + USER_BTN_ANIM_HELPER;
}

/* Hit-test callback installed at widget+12 for user-button widgets: forward the point
 * (x,y) to the shared descriptor rectangle test, passing the cell-offset rect at the
 * button descriptor's +WIDGET_HIT_RECT (the descriptor lives at widget+WIDGET_HIT_INFO).
 * NOTE (same execution): no byte-identical twin; widget_descriptor_hit_test performs the
 * rectangle test and user_combo_widget_hit_test reaches this through the same +12 callback. */
void user_button_widget_hit_test(void *widget, s32 x, s32 y) {
    s32 widget_descriptor_hit_test(s32, void *, s32, s32);
    widget_descriptor_hit_test(M2C_FIELD(widget, s32 *, WIDGET_HIT_INFO) + WIDGET_HIT_RECT, widget, x, y);
}

#pragma thumb on
s32 user_button_widget_handle_input(u8 *widget, u8 *event, void *menu_tree) {
    s32 menu_tree_handle_direction(u8 *, u8 *, void *);
    s32 menu_input_is_accept(void *);
    s32 menu_input_is_cancel(void *);
    void *menu_tree_get_selected_child(void *);
    void menu_tree_set_selected_child(void *, s32);
    void *GetTextBuffer(void);
    void *create_menu_entry(void *, s32, void *, void *, void *, s32);
    void *get_hud_context(void);
    void hud_set_effect_state_for_ui_state(void *, s32);
    void user_button_widget_close_menu_entry(void *, void *);
    extern s32 g_ui_widget_effect_tag;
    s32 result = 0;
    u8 *info;
    /* Handle one UI input event for a menu-tree-backed user-button widget: D-pad events
       navigate the tree, accept actions open a text menu entry and cancel actions report
       activation. No same-execution twin: the sibling widget handlers
       scroll_widget_handle_input and user_list_widget_handle_input share the event-kind switch skeleton but
       move a scroll thumb / list index instead of navigating a menu tree. */
    switch (*(s32 *)(event + UI_INPUT_EVENT_KIND)) {
    case UI_INPUT_DIRECTION: {
        result = menu_tree_handle_direction(widget, event, menu_tree);
        if (result == UI_BTN_RESULT_NONE && *(s32 *)(event + UI_INPUT_EVENT_PADBIT) == 1) {
            if (event[UI_INPUT_EVENT_KEY_A] == 0 && event[UI_INPUT_EVENT_KEY_B] == 0 && (event[UI_INPUT_EVENT_KEY_B] != 0 || *(u16 *)(event + 30) == 0)) {
                result = UI_BTN_RESULT_ACTIVATE;
                if (((Flag020E5628 *)*(u8 **)(widget + 4))->flag == 0)
                    hud_set_effect_state_for_ui_state(get_hud_context(), 2);
            } else
                result = UI_BTN_RESULT_SUBMENU;
        }
        break;
    }
    case UI_INPUT_BUTTON: {
        if (menu_input_is_accept(event)) {
            if ((*(u8 **)(widget + 4))[47] && !*(s32 *)(widget + 36))
                *(void **)(widget + 140) = menu_tree_get_selected_child(menu_tree);
            info = *(u8 **)(widget + 4);
            if (info[46] && ((Flag020E5628 *)info)->flag == 0)
                menu_tree_set_selected_child(menu_tree, info[1]);
            if (!*(s32 *)(widget + 36))
                *(void **)(widget + 36) = create_menu_entry(GetTextBuffer(), 1, user_button_widget_close_menu_entry, widget, &g_ui_widget_effect_tag, 163);
            result = UI_BTN_RESULT_SUBMENU;
        } else if (menu_input_is_cancel(event)) {
            info = *(u8 **)(widget + 4);
            result = UI_BTN_RESULT_ACTIVATE;
            if (info[47] && *(void **)(widget + 140) != widget)
                result = UI_BTN_RESULT_CHANGED;
            if (((Flag020E5628 *)info)->flag == 0)
                hud_set_effect_state_for_ui_state(get_hud_context(), 2);
        }
        break;
    }
    }
    return result;
}
#pragma cplusplus on
extern "C" void start_widget_scaled_transition(void *widget, M2C_UNK duration, M2C_UNK percentFrom, M2C_UNK percentTo) {
    M2C_UNK widget_owner_set_flag(s32, M2C_UNK);
    M2C_UNK widget_owner_init_scaled_transition(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK widget_owner_start_transition();
    struct Obj020E52C4 *obj = (struct Obj020E52C4 *)widget;
    u8 *info;

    /* Configure the owner block returned by the widget's vtable slot 2 (m2()) as a
     * kind-3 scaled transition with the given duration and from/to percentages, clear
     * its u16 flags word and set flag bit 1, then start the lerp. Finally mark the
     * shared info block dirty so the face is rebuilt on the next refresh.
     * NOTE (same execution): start_ui_widget and start_widget_full_transition run the
     * same m2() / start-transition / dirty-flag tail; only the command setter differs. */
    widget_owner_init_scaled_transition((s32)obj->m2(), duration, percentFrom, percentTo);
    *(s16 *)((u8 *)obj->m2() + WIDGET_TRANSITION_FLAGS) = 0;
    widget_owner_set_flag((s32)obj->m2(), 1);
    obj->m2();
    widget_owner_start_transition();
    info = *(u8 **)((u8 *)widget + 4);
    if (info != NULL) {
        *info |= WIDGET_INFO_REFRESH_FLAG;
    }
}

#pragma cplusplus on
extern "C" void user_button_widget_slot_03(void *self, s32 forceRefresh, s32 callbackArg, s32 unused) {
    void widget_owner_advance_lerp();
    void *get_active_widget();
    s32 lerp_read_output(s32, s32);
    void lerp_update(void *);
    void **get_widget_anim(u16, s32);
    s32 get_widget_gfx_id(u16);
    void *effect_alloc(s32, void *, s32);
    void *sprite_ui_engine_init(void *);
    void sprite_ui_engine_set_anim(void *, void *, void *, s32);
    void sprite_ui_engine_set_shade(void *, s32);
    void sprite_ui_engine_set_tint(void *, s32);
    void update_widget_sprite_anim(void *, s32, s32, s32);
    void effect_set_color(void *, s32);
    s32 widget_owner_transition_elapsed();
    s32 widget_owner_test_flag(void *, s32);
    void widget_owner_reset_transition();
    void sprite_ui_engine_set_opacity(void *, s32);
    void widget_owner_read_transition_value(s32, s32);
    extern s32 g_ui_widget_effect_tag;
    extern void *g_game_state_root;
    /* Refresh a user-button widget: choose its display mode, rebuild the face and
       overlay sprites from the shared info block, set the per-mode text, then run
       the sprites' and text widget's update callbacks.
       Note: the phantom symbol func_020e5778 has exactly this execution (same body). */
    Obj020E52C4 *widgetVtbl = (Obj020E52C4 *)self;
    u8 *widget = (u8 *)self;
    s32 sprite1Active = 1;
    void *anim1, *anim2, *newSprite;
    s16 rect1[4], rect2[4];
    s32 displayMode, cellBefore, cellAfter, cellTable, cellParam, cellState, tileIndex, oldCell, isActive, colorIndex;
    s16 x1, x0, y1, y0, width, height;
    u8 *gfxTable;
    u8 entry;
    s32 gfxId;
    u8 *info;
    if (*((u8 *)widgetVtbl->m2() + 44)) {
        widgetVtbl->m2();
        widget_owner_advance_lerp();
    }
    displayMode = 0;
    if (((Flag020E5628 *)(*(u8 **)(widget + 4)))->flag) {
        if (*(s32 *)(widget + 36))
            displayMode = 3;
        else
            displayMode = 2;
    } else if (*(s32 *)(widget + 36)) {
        isActive = get_active_widget() == self;
        if (isActive)
            displayMode = 5;
        else
            displayMode = 4;
    } else {
        isActive = get_active_widget() == self;
        if (isActive)
            displayMode = 1;
    }
    if (widget[76]) {
        lerp_read_output((s32)&cellBefore, (s32)(widget + 44));
        oldCell = cellBefore >> 12;
        lerp_update(widget + 44);
        widget = (u8 *)self;
        lerp_read_output((s32)&cellAfter, (s32)(widget + 44));
        if (oldCell != (cellAfter >> 12) && *(u8 **)(widget + 4))
            **(u8 **)(widget + 4) |= 4;
    }
    if (*(s32 *)(widget + 32) != displayMode || forceRefresh ||
        ((Flag020E5628 *)(*(u8 **)(widget + 4)))->needsRefresh) {
        if (widget[76] && *(s32 **)(widget + 84)) {
            lerp_read_output((s32)&cellTable, (s32)(widget + 44));
            *(u16 *)((*(u8 **)(widget + 4)) + 36) = (*(s32 **)(widget + 84))[cellTable >> 12];
            if (*(u8 **)(widget + 4))
                **(u8 **)(widget + 4) |= 4;
        }
        *(s32 *)(widget + 32) = displayMode;
        anim1 = get_widget_anim(*(u16 *)((*(u8 **)(widget + 4)) + 36), displayMode);
        if (anim1) {
            if (!*(void **)(widget + 24)) {
                newSprite = effect_alloc(132, &g_ui_widget_effect_tag, 252);
                if (newSprite)
                    newSprite = sprite_ui_engine_init(newSprite);
                *(void **)(widget + 24) = newSprite;
            }
            gfxId = get_widget_gfx_id(*(u16 *)((*(u8 **)(widget + 4)) + 36));
            gfxTable = *(u8 **)&g_game_state_root;
            entry = (gfxTable + gfxId * 3)[2302];
            tileIndex = *(s32 *)(gfxTable + entry * 4 + 4);
            info = *(u8 **)(widget + 4);
            y1 = *(s16 *)(info + 10);
            x0 = *(s16 *)(info + 4);
            x1 = *(s16 *)(info + 8);
            width = x1 - x0;
            y0 = *(s16 *)(info + 6);
            height = y1 - y0;
            rect1[0] = y0;
            rect1[1] = x0;
            rect1[2] = height;
            rect1[3] = width;
            if (*(u8 **)((*(u8 **)(widget + 4)) + 20)) {
                rect1[0] += *(s16 *)(*(u8 **)((*(u8 **)(widget + 4)) + 20) + 8);
                rect1[1] += *(s16 *)(*(u8 **)((*(u8 **)(widget + 4)) + 20) + 10);
            }
            sprite_ui_engine_set_anim(*(void **)(widget + 24), rect1, anim1, tileIndex);
            sprite_ui_engine_set_shade(*(void **)(widget + 24), widget[40]);
            sprite_ui_engine_set_tint(*(void **)(widget + 24), (*(u8 **)(widget + 4))[12]);
            if (widget[76] && !*(void **)(widget + 84)) {
                lerp_read_output((s32)&cellParam, (s32)(widget + 44));
                update_widget_sprite_anim(*(void **)(widget + 24), *(u16 *)((*(u8 **)(widget + 4)) + 36), *(u16 *)((*(u8 **)(widget + 4)) + 48), (u8)(cellParam >> 12));
            }
        } else
            sprite1Active = 0;
        anim2 = get_widget_anim(*(u16 *)((*(u8 **)(widget + 4)) + 38), 0);
        if (anim2 && (u32)(displayMode - 2) <= 1) {
            if (!*(void **)(widget + 28)) {
                newSprite = effect_alloc(132, &g_ui_widget_effect_tag, 280);
                if (newSprite)
                    newSprite = sprite_ui_engine_init(newSprite);
                *(void **)(widget + 28) = newSprite;
            }
            gfxId = get_widget_gfx_id(*(u16 *)((*(u8 **)(widget + 4)) + 38));
            gfxTable = *(u8 **)&g_game_state_root;
            entry = (gfxTable + gfxId * 3)[2302];
            tileIndex = *(s32 *)(gfxTable + entry * 4 + 4);
            info = *(u8 **)(widget + 4);
            y1 = *(s16 *)(info + 10);
            x0 = *(s16 *)(info + 4);
            x1 = *(s16 *)(info + 8);
            width = x1 - x0;
            y0 = *(s16 *)(info + 6);
            height = y1 - y0;
            rect2[0] = y0;
            rect2[1] = x0;
            rect2[2] = height;
            rect2[3] = width;
            if (*(u8 **)((*(u8 **)(widget + 4)) + 20)) {
                rect2[0] += *(s16 *)(*(u8 **)((*(u8 **)(widget + 4)) + 20) + 8);
                rect2[1] += *(s16 *)(*(u8 **)((*(u8 **)(widget + 4)) + 20) + 10);
            }
            sprite_ui_engine_set_anim(*(void **)(widget + 28), rect2, anim2, tileIndex);
            sprite_ui_engine_set_shade(*(void **)(widget + 28), (u8)(widget[40] + 1));
            sprite_ui_engine_set_tint(*(void **)(widget + 28), (*(u8 **)(widget + 4))[12]);
        }
        if (*(void **)(widget + 20))
            switch (*(s32 *)(widget + 32)) {
            case 0:
                effect_set_color(*(void **)(widget + 20), (*(u8 **)(widget + 4))[28]);
                break;
            case 2:
                effect_set_color(*(void **)(widget + 20), (*(u8 **)(widget + 4))[42]);
                break;
            case 1:
                effect_set_color(*(void **)(widget + 20), (*(u8 **)(widget + 4))[40]);
                break;
            case 3:
                break;
            case 4:
                effect_set_color(*(void **)(widget + 20), (*(u8 **)(widget + 4))[41]);
                break;
            }
    }
    if (*(void **)(widget + 24) && sprite1Active && *(u16 *)((*(u8 **)(widget + 4)) + 36) != 65535) {
        switch (*(s32 *)widgetVtbl->m2()) {
        case 2:
            if (*((u8 *)widgetVtbl->m2() + 44)) {
                widgetVtbl->m2();
                if (!widget_owner_transition_elapsed())
                    sprite_ui_engine_set_opacity(*(void **)(widget + 24), *((u8 *)widgetVtbl->m2() + 10));
            } else {
                if (*(u8 **)(widget + 4))
                    **(u8 **)(widget + 4) |= 4;
                widgetVtbl->m2();
                widget_owner_reset_transition();
            }
            break;
        case 3:
            colorIndex = (*(u8 **)(widget + 4))[12];
            if (*((u8 *)widgetVtbl->m2() + 44)) {
                if (widget_owner_test_flag(widgetVtbl->m2(), *(s32 *)(widget + 32))) {
                    widget_owner_read_transition_value((s32)&cellState, (s32)widgetVtbl->m2());
                    colorIndex = cellState >> 12;
                }
            } else {
                widgetVtbl->m2();
                widget_owner_reset_transition();
            }
            sprite_ui_engine_set_tint(*(void **)(widget + 24), (u8)colorIndex);
            break;
        }
        ((void (**)(void *)) * *(void ***)(widget + 24))[2](*(void **)(widget + 24));
    }
    if (*(void **)(widget + 28) && (u32)(displayMode - 2) <= 1)
        ((void (**)(void *)) * *(void ***)(widget + 28))[2](*(void **)(widget + 28));
    if (*(void **)(widget + 20))
        ((void (**)(void *, s32, s32)) * *(void ***)(widget + 20))[3](*(void **)(widget + 20), forceRefresh, callbackArg);
}
#pragma cplusplus off
#pragma thumb on
/* Read a widget owner's current fixed-point transition value: lerp_read_output
 * samples the lerp object at WIDGET_TRANSITION_LERP and writes it to *outValue.
 * Used by widget_owner_transition_elapsed and the button/text slot-03 refresh
 * to check transition progress.
 * NOTE (same execution): no other function reads that owner lerp value; the
 * other +12 thunks (widget_owner_finish_lerp / _reset_and_init_lerp) finalise
 * or initialise the lerp instead, and the other tail-call thunks forward to
 * different work. */
void widget_owner_read_transition_value(M2C_UNK outValue, s32 owner) {
    M2C_UNK lerp_read_output(M2C_UNK out, s32 lerp);
    lerp_read_output(outValue, owner + WIDGET_TRANSITION_LERP);
}

#pragma thumb on
void user_button_widget_set_position(void *widget, void *position) {
    void menu_element_get_screen_point(void *, void *);
    void point2d_subtract(void *, void *, void *);
    void user_background_widget_slot_04(void *, void *);
    s16 widgetPoint[4];
    s16 effectPoint[4];
    s16 delta[4];

    /* Move the button widget to `position`: when it owns a cached text/menu effect,
       compute that effect's screen point and refresh it through its set-position vtable
       method, then reposition the shared background/info widget. NOTE (same execution):
       find_similar found no byte-identical twin of this routine. */
    if (M2C_FIELD(widget, void **, USER_BTN_EFFECT_TEXT) != NULL) {
        point2d_init(widgetPoint);
        point2d_init(effectPoint);
        menu_element_get_screen_point(widget, widgetPoint);
        point2d_subtract(delta, position, widgetPoint);
        widgetPoint[2] = delta[2];
        widgetPoint[3] = delta[3];
        menu_element_get_screen_point(M2C_FIELD(widget, void **, USER_BTN_EFFECT_TEXT), effectPoint);
        delta[6] += widgetPoint[2];
        delta[7] += widgetPoint[3];
        ((void (*)(void *, void *))(*(void ***)M2C_FIELD(widget, void **, USER_BTN_EFFECT_TEXT))[USER_BTN_TEXT_EFFECT_SET_POS_SLOT])(M2C_FIELD(widget, void **, USER_BTN_EFFECT_TEXT), effectPoint);
    }
    user_background_widget_slot_04(widget, position);
}
void point2d_subtract(void *arg0, void *arg1, void *arg2) {
    M2C_UNK point2d_init();
    BoardPos *out = (BoardPos *)arg0;
    const BoardPos *posA = (const BoardPos *)arg1;
    const BoardPos *posB = (const BoardPos *)arg2;

    /* Subtract two tagged 2-D points: reinstall the shared point vtable through
     * point2d_init, then compute out = posA - posB on the s16 x/y fields (+4/+6).
     * NOTE (same execution): no byte-identical twin is known; board_pos_add is the
     * add counterpart with the same init-then-field-wise body. */
    point2d_init();
    out->x = (s16)(posA->x - posB->x);
    out->y = (s16)(posA->y - posB->y);
}

#pragma cplusplus on
/* Snaps the running fixed-point transition on the UI widget's owner to its end value,
 * then raises the shared info block's refresh flag so the widget face is rebuilt.
 * NOTE (same execution): snap_widget_transition (src/auto/main_020E9E9C.c) has this same
 * finish-lerp / dirty-flag body; start_ui_widget shares only the dirty-flag tail, since
 * it starts the lerp rather than finishing it. */
extern "C" void finish_ui_widget(struct Obj020E52C4 *widget) {
    void lerp_finish(void *);
    u8 *infoFlags;

    lerp_finish((u8 *)widget->m2() + 12);
    infoFlags = *(u8 **)((u8 *)widget + WIDGET_INFO_BLOCK);
    if (infoFlags != NULL) {
        *infoFlags |= WIDGET_INFO_REFRESH_FLAG;
    }
}
#pragma cplusplus off
/* Menu-entry callback installed by user_button_widget_handle_input: on a button
 * event, drop the widget's cached submenu handle when the input is a cancel or
 * the touch point lies outside the widget's hit rectangle.
 * NOTE (same execution): no byte-identical twin; user_list_accept_effect_cancel_callback and collection_item_flag_check
 * share the cancel-event/ref-handle release idiom but skip the touch hit test. */
void user_button_widget_close_menu_entry(void *widget, void *event) {
    M2C_UNK ref_handle_mark_release(void *);
    s32 menu_input_is_cancel_thunk(void *);
    if ((M2C_FIELD(event, s32 *, UI_INPUT_EVENT_KIND) == UI_INPUT_BUTTON) &&
        ((menu_input_is_cancel_thunk(event) != 0) ||
         (widget_descriptor_hit_test(M2C_FIELD(widget, s32 *, WIDGET_HIT_INFO) + WIDGET_HIT_RECT, widget, (u8)M2C_FIELD(event, u16 *, UI_TOUCH_X), (u8)M2C_FIELD(event, u16 *, UI_TOUCH_Y)) == 0)) &&
        (M2C_FIELD(widget, s32 *, USER_BTN_CACHED_HANDLE) != 0)) {
        ref_handle_mark_release(widget + USER_BTN_CACHED_HANDLE);
        M2C_FIELD(widget, s32 *, USER_BTN_CACHED_HANDLE) = 0;
    }
}

#pragma thumb on
void *init_user_combo_widget(void *widget, void *spec) {
    /* Initialize a user combo widget from the shared info block referenced at
     * widget+4 and the per-widget template `spec`: copy the info into a fresh
     * button-info effect, build the button/animation/list sub-effects around
     * it and link them into the widget.  No other function has this exact
     * execution; note that init_user_button_widget and init_user_button_widget_alt further down this
     * file are byte-identical button-info constructors (same execution). */
    void *effect_alloc(s32, void *, s32);
    s32 node_pool_take(M2C_UNK, M2C_UNK *, M2C_UNK, s32);
    void **get_widget_anim(u16, M2C_UNK);
    void *init_user_button_widget_alt(void *, void *);
    void *user_list_widget_construct(void *, void *);
    void *func_020e7b50(void *, void *);
    M2C_UNK scroll_widget_set_linked_list(void *, void *);
    void user_widget_init(void);
    M2C_UNK zero_memory(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK user_combo_widget_vtable;
    extern M2C_UNK data_0214f568;
    extern s32 g_user_widget_node_pool;
    extern M2C_UNK user_combo_widget_hit_test;
    s16 posY;
    s32 cellCount;
    void *buttonWidget;
    u16 animId0;
    u16 animId1;
    u16 animId2;
    u16 animId3;
    u16 chosenAnim;
    u8 *mainFlags;
    u8 *animFlags;
    void **animEntry;
    void *infoCopy;
    void *widgetState;
    void *animSpecCopy;
    void *animChild;
    void *info;
    void *info2;
    void *animEffect;
    void *mainEffect;

    user_widget_init();
    M2C_FIELD(widget, M2C_UNK **, 0) = &user_combo_widget_vtable;
    M2C_FIELD(widget, void **, 28) = NULL;
    M2C_FIELD(widget, s32 *, 20) = 0;
    M2C_FIELD(widget, s8 *, 17) = 1;
    M2C_FIELD(widget, M2C_UNK **, 12) = &user_combo_widget_hit_test;
    infoCopy = effect_alloc(52, &data_0214f568, 36);
    zero_memory(infoCopy, 0, 52);
    M2C_FIELD(infoCopy, u8 *, 0) = (u8)(M2C_FIELD(infoCopy, u8 *, 0) | 8);
    M2C_FIELD(infoCopy, u8 *, 0) = (u8)(M2C_FIELD(infoCopy, u8 *, 0) | 4);
    M2C_FIELD(infoCopy, u8 *, 0) = (u8)((M2C_FIELD(infoCopy, u8 *, 0) & ~240) | 16);
    M2C_FIELD(infoCopy, u16 *, 2) = 65535U;
    M2C_FIELD(infoCopy, u8 *, 1) = 255U;
    M2C_FIELD(infoCopy, u8 *, 14) = 255U;
    M2C_FIELD(infoCopy, u8 *, 15) = 255U;
    M2C_FIELD(infoCopy, u8 *, 16) = 255U;
    M2C_FIELD(infoCopy, u8 *, 17) = 255U;
    M2C_FIELD(infoCopy, u16 *, 36) = (u16)M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 40);
    M2C_FIELD(infoCopy, u8 *, 28) = (u8)M2C_FIELD(M2C_FIELD(widget, void **, 4), u8 *, 31);
    M2C_FIELD(infoCopy, u8 *, 40) = (u8)M2C_FIELD(M2C_FIELD(widget, void **, 4), u8 *, 33);
    M2C_FIELD(infoCopy, u8 *, 41) = (u8)M2C_FIELD(M2C_FIELD(widget, void **, 4), u8 *, 34);
    M2C_FIELD(infoCopy, u8 *, 42) = (u8)M2C_FIELD(M2C_FIELD(widget, void **, 4), u8 *, 35);
    M2C_FIELD(infoCopy, s16 *, 4) = (s16)M2C_FIELD(M2C_FIELD(widget, void **, 4), s16 *, 4);
    M2C_FIELD(infoCopy, s16 *, 6) = (s16)M2C_FIELD(M2C_FIELD(widget, void **, 4), s16 *, 6);
    M2C_FIELD(infoCopy, s16 *, 8) = (s16)M2C_FIELD(M2C_FIELD(widget, void **, 4), s16 *, 8);
    M2C_FIELD(infoCopy, s16 *, 10) = (s16)M2C_FIELD(M2C_FIELD(widget, void **, 4), s16 *, 10);
    M2C_FIELD(infoCopy, s8 *, 12) = 31;
    M2C_FIELD(infoCopy, u16 *, 24) = 65535U;
    M2C_FIELD(infoCopy, u16 *, 26) = (u16)M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 26);
    M2C_FIELD(infoCopy, s8 *, 30) = 0;
    buttonWidget = node_pool_take(144, &data_0214f568, 62, g_user_widget_node_pool);
    if (buttonWidget != 0) {
        buttonWidget = init_user_button_widget_alt(buttonWidget, infoCopy);
    }
    M2C_FIELD(widget, void **, 32) = buttonWidget;
    widgetState = effect_alloc(40, &data_0214f568, 65);
    M2C_FIELD(widgetState, u8 *, 0) = (u8)M2C_FIELD(spec, u8 *, 0);
    M2C_FIELD(widgetState, u8 *, 1) = (u8)M2C_FIELD(spec, u8 *, 1);
    M2C_FIELD(widgetState, u16 *, 2) = (u16)M2C_FIELD(spec, u16 *, 2);
    M2C_FIELD(widgetState, s16 *, 4) = (s16)M2C_FIELD(spec, s16 *, 4);
    M2C_FIELD(widgetState, s16 *, 6) = (s16)M2C_FIELD(spec, s16 *, 6);
    M2C_FIELD(widgetState, s16 *, 8) = (s16)M2C_FIELD(spec, s16 *, 8);
    M2C_FIELD(widgetState, s16 *, 10) = (s16)M2C_FIELD(spec, s16 *, 10);
    M2C_FIELD(widgetState, u8 *, 12) = (u8)M2C_FIELD(spec, u8 *, 12);
    M2C_FIELD(widgetState, u8 *, 13) = (u8)M2C_FIELD(spec, u8 *, 13);
    M2C_FIELD(widgetState, u8 *, 14) = (u8)M2C_FIELD(spec, u8 *, 14);
    M2C_FIELD(widgetState, u8 *, 15) = (u8)M2C_FIELD(spec, u8 *, 15);
    M2C_FIELD(widgetState, u8 *, 16) = (u8)M2C_FIELD(spec, u8 *, 16);
    M2C_FIELD(widgetState, u8 *, 17) = (u8)M2C_FIELD(spec, u8 *, 17);
    M2C_FIELD(widgetState, u16 *, 18) = (u16)M2C_FIELD(spec, u16 *, 18);
    M2C_FIELD(widgetState, s32 *, 20) = (s32)M2C_FIELD(spec, s32 *, 20);
    M2C_FIELD(widgetState, u8 *, 24) = (u8)M2C_FIELD(spec, u8 *, 24);
    M2C_FIELD(widgetState, u8 *, 25) = (u8)M2C_FIELD(spec, u8 *, 25);
    M2C_FIELD(widgetState, u16 *, 26) = (u16)M2C_FIELD(spec, u16 *, 26);
    M2C_FIELD(widgetState, u8 *, 28) = (u8)M2C_FIELD(spec, u8 *, 28);
    M2C_FIELD(widgetState, u8 *, 29) = (u8)M2C_FIELD(spec, u8 *, 29);
    M2C_FIELD(widgetState, u8 *, 30) = (u8)M2C_FIELD(spec, u8 *, 30);
    M2C_FIELD(widgetState, u8 *, 31) = (u8)M2C_FIELD(spec, u8 *, 31);
    M2C_FIELD(widgetState, u8 *, 32) = (u8)M2C_FIELD(spec, u8 *, 32);
    M2C_FIELD(widgetState, u8 *, 33) = (u8)M2C_FIELD(spec, u8 *, 33);
    M2C_FIELD(widgetState, u8 *, 34) = (u8)M2C_FIELD(spec, u8 *, 34);
    M2C_FIELD(widgetState, u8 *, 35) = (u8)M2C_FIELD(spec, u8 *, 35);
    M2C_FIELD(widgetState, u16 *, 36) = (u16)M2C_FIELD(spec, u16 *, 36);
    M2C_FIELD(widgetState, u8 *, 38) = (u8)M2C_FIELD(spec, u8 *, 38);
    M2C_FIELD(widgetState, u8 *, 0) = (u8)(M2C_FIELD(widgetState, u8 *, 0) | 8);
    M2C_FIELD(widgetState, u8 *, 0) = (u8)(4 | M2C_FIELD(widgetState, u8 *, 0));
    M2C_FIELD(widgetState, u8 *, 0) = (u8)(2 | M2C_FIELD(widgetState, u8 *, 0));
    M2C_FIELD(widgetState, u8 *, 0) = (u8)(208 | (M2C_FIELD(widgetState, u8 *, 0) & ~240));
    M2C_FIELD(widgetState, u16 *, 2) = 65535U;
    M2C_FIELD(widgetState, u8 *, 1) = 255U;
    M2C_FIELD(widgetState, u8 *, 14) = 255U;
    M2C_FIELD(widgetState, u8 *, 15) = 255U;
    M2C_FIELD(widgetState, u8 *, 16) = 255U;
    M2C_FIELD(widgetState, u8 *, 17) = 255U;
    M2C_FIELD(widgetState, s32 *, 20) = 0;
    M2C_FIELD(widgetState, u8 *, 12) = 31U;
    info = M2C_FIELD(widget, void **, 4);
    cellCount = M2C_FIELD(info, u8 *, 24) * M2C_FIELD(info, u8 *, 25);
    if ((M2C_FIELD(info, u8 *, 39) != 0) || (posY = M2C_FIELD(info, s16 *, 8), ((u32)(cellCount + posY) > 192U))) {
        M2C_FIELD(info, u8 *, 39) = 1U;
        M2C_FIELD(widgetState, s16 *, 4) = (s16)(u8)(M2C_FIELD(M2C_FIELD(widget, void **, 4), s16 *, 4) - cellCount);
        M2C_FIELD(widgetState, s16 *, 8) = (s16)(u8)M2C_FIELD(M2C_FIELD(widget, void **, 4), s16 *, 4);
    } else {
        M2C_FIELD(widgetState, s16 *, 4) = (s16)(u8)posY;
        M2C_FIELD(widgetState, s16 *, 8) = (s16)(u8)(cellCount + M2C_FIELD(M2C_FIELD(widget, void **, 4), s16 *, 8));
    }
    M2C_FIELD(widgetState, s16 *, 6) = (s16)M2C_FIELD(M2C_FIELD(widget, void **, 4), s16 *, 6);
    info2 = M2C_FIELD(widget, void **, 4);
    chosenAnim = 65535;
    animId0 = M2C_FIELD(info2, u16 *, 42);
    if (animId0 != 65535) {
        chosenAnim = animId0;
    } else {
        animId1 = M2C_FIELD(info2, u16 *, 44);
        if (animId1 != 65535) {
            chosenAnim = animId1;
        } else {
            animId2 = M2C_FIELD(info2, u16 *, 46);
            if (animId2 != 65535) {
                chosenAnim = animId2;
            } else {
                animId3 = M2C_FIELD(info2, u16 *, 48);
                if (animId3 != 65535) {
                    chosenAnim = animId3;
                }
            }
        }
    }
    animEntry = get_widget_anim(chosenAnim, 0);
    if (animEntry != NULL) {
        animSpecCopy = effect_alloc(36, &data_0214f568, 115);
        zero_memory(animSpecCopy, 0, 36);
        M2C_FIELD(animSpecCopy, u8 *, 0) = (u8)(M2C_FIELD(animSpecCopy, u8 *, 0) | 8);
        M2C_FIELD(animSpecCopy, u8 *, 0) = (u8)(4 | M2C_FIELD(animSpecCopy, u8 *, 0));
        M2C_FIELD(animSpecCopy, u8 *, 0) = (u8)(2 | M2C_FIELD(animSpecCopy, u8 *, 0));
        M2C_FIELD(animSpecCopy, u8 *, 0) = (u8)((M2C_FIELD(animSpecCopy, u8 *, 0) & ~240) | 128);
        M2C_FIELD(animSpecCopy, u16 *, 2) = 65535U;
        M2C_FIELD(animSpecCopy, u8 *, 1) = 255U;
        M2C_FIELD(animSpecCopy, u8 *, 14) = 255U;
        M2C_FIELD(animSpecCopy, u8 *, 15) = 255U;
        M2C_FIELD(animSpecCopy, u8 *, 16) = 255U;
        M2C_FIELD(animSpecCopy, u8 *, 17) = 255U;
        M2C_FIELD(animSpecCopy, u16 *, 24) = (u16)M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 42);
        M2C_FIELD(animSpecCopy, u16 *, 26) = (u16)M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 44);
        M2C_FIELD(animSpecCopy, u16 *, 28) = (u16)M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 46);
        M2C_FIELD(animSpecCopy, u16 *, 30) = (u16)M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 48);
        M2C_FIELD(animSpecCopy, s8 *, 12) = 31;
        M2C_FIELD(widgetState, s16 *, 10) = (s16)(u8)(M2C_FIELD(M2C_FIELD(widget, void **, 4), s16 *, 10) - M2C_FIELD(*animEntry, u16 *, 4));
        M2C_FIELD(animSpecCopy, s16 *, 4) = (s16)M2C_FIELD(widgetState, s16 *, 4);
        M2C_FIELD(animSpecCopy, s16 *, 6) = (s16)M2C_FIELD(widgetState, s16 *, 10);
        M2C_FIELD(animSpecCopy, s16 *, 8) = (s16)M2C_FIELD(widgetState, s16 *, 8);
        M2C_FIELD(animSpecCopy, s16 *, 10) = (s16)M2C_FIELD(M2C_FIELD(widget, void **, 4), s16 *, 10);
        animEffect = effect_alloc(92, &data_0214f568, 139);
        if (animEffect != NULL) {
            animEffect = func_020e7b50(animEffect, animSpecCopy);
        }
        M2C_FIELD(widget, void **, 28) = animEffect;
    } else {
        M2C_FIELD(widgetState, s16 *, 10) = (s16)M2C_FIELD(M2C_FIELD(widget, void **, 4), s16 *, 10);
    }
    mainEffect = effect_alloc(88, &data_0214f568, 145);
    if (mainEffect != NULL) {
        mainEffect = user_list_widget_construct(mainEffect, widgetState);
    }
    M2C_FIELD(widget, void **, 24) = mainEffect;
    mainFlags = M2C_FIELD(mainEffect, u8 **, 4);
    *mainFlags |= 2;
    animChild = M2C_FIELD(widget, void **, 28);
    if (animChild != NULL) {
        scroll_widget_set_linked_list(animChild, M2C_FIELD(widget, void **, 24));
        animFlags = M2C_FIELD(M2C_FIELD(widget, void **, 28), u8 **, 4);
        *animFlags |= 2;
    }
    return widget;
}
/* Tear down a combo widget without freeing it: install its vtable, release the
 * item list and the optional scroll bar through their vtable[1] destroy method,
 * flag the cached handle for release and detach the base user widget.
 * NOTE (same execution): user_combo_widget_slot_01 runs this exact body with a
 * trailing effect_free, and the user-button teardown slots use the same
 * vtable[1]/ref-handle skeleton over their own effect offsets. */
void *user_combo_widget_slot_00(void *widget) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK user_widget_teardown(void *);
    extern M2C_UNK user_combo_widget_vtable;
    void **ownedWidget;
    void (**destroyVtable)(void *);

    M2C_FIELD(widget, M2C_UNK **, 0) = &user_combo_widget_vtable;
    ownedWidget = M2C_FIELD(widget, void ***, USER_COMBO_LIST);
    if (ownedWidget != NULL) {
        if (ownedWidget != NULL) {
            destroyVtable = (void (**)(void *))*ownedWidget;
            destroyVtable[1](ownedWidget);
        }
        M2C_FIELD(widget, void ***, USER_COMBO_LIST) = NULL;
    }
    ownedWidget = M2C_FIELD(widget, void ***, USER_COMBO_SCROLL);
    if (ownedWidget != NULL) {
        if (ownedWidget != NULL) {
            destroyVtable = (void (**)(void *))*ownedWidget;
            destroyVtable[1](ownedWidget);
        }
        M2C_FIELD(widget, void ***, USER_COMBO_SCROLL) = NULL;
    }
    if (M2C_FIELD(widget, s32 *, USER_COMBO_CACHED_HANDLE) != 0) {
        ref_handle_mark_release((u8 *)widget + USER_COMBO_CACHED_HANDLE);
        M2C_FIELD(widget, s32 *, USER_COMBO_CACHED_HANDLE) = 0;
    }
    user_widget_teardown(widget);
    return widget;
}

void *user_combo_widget_slot_01(void *widget) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK user_widget_teardown(void *);
    M2C_UNK effect_free(void *);
    extern M2C_UNK user_combo_widget_vtable;
    void **ownedWidget;
    void (**destroyVtable)(void *);

    /* Destroy a combo widget: install its vtable, release the item list and the
       optional scroll bar through their vtable[1] destroy method, flag the cached
       handle for release, tear down the base user widget and free the widget effect
       itself. NOTE (same execution): user_combo_widget_slot_00 runs this exact body
       minus the final effect_free; the user-button teardown slots use the same
       vtable[1]/ref-handle skeleton over their own effect offsets. */
    M2C_FIELD(widget, M2C_UNK **, 0) = &user_combo_widget_vtable;
    ownedWidget = M2C_FIELD(widget, void ***, USER_COMBO_LIST);
    if (ownedWidget != NULL) {
        if (ownedWidget != NULL) {
            destroyVtable = (void (**)(void *))*ownedWidget;
            destroyVtable[1](ownedWidget);
        }
        M2C_FIELD(widget, void ***, USER_COMBO_LIST) = NULL;
    }
    ownedWidget = M2C_FIELD(widget, void ***, USER_COMBO_SCROLL);
    if (ownedWidget != NULL) {
        if (ownedWidget != NULL) {
            destroyVtable = (void (**)(void *))*ownedWidget;
            destroyVtable[1](ownedWidget);
        }
        M2C_FIELD(widget, void ***, USER_COMBO_SCROLL) = NULL;
    }
    if (M2C_FIELD(widget, s32 *, USER_COMBO_CACHED_HANDLE) != 0) {
        ref_handle_mark_release((u8 *)widget + USER_COMBO_CACHED_HANDLE);
        M2C_FIELD(widget, s32 *, USER_COMBO_CACHED_HANDLE) = 0;
    }
    user_widget_teardown(widget);
    effect_free(widget);
    return widget;
}

#pragma thumb on
u16 user_combo_widget_hit_test(void *widget, s32 x, s32 y) {
    void user_button_widget_hit_test(void *, M2C_UNK, M2C_UNK);
    u16 user_list_item_hit_test(void *, s32, s32);
    u16 scroll_widget_hit_test(void *, s32, s32);
    s32 entity_is_flagged(void *);
    u16 result;
    void *scroll;

    /* Hit-test the combo widget: the label/value button reports 1000; otherwise the
     * item list reports a 1-based item index, and a hit on the optional scroll bar
     * adds 1001 to that part's id. Disabled children are skipped. NOTE (same
     * execution): no byte-identical twin; widget_descriptor_hit_test shares the
     * rectangle test, but the list and scroll helpers return item/part indices. */
    result = ((u16 (*)(void *))user_button_widget_hit_test)(M2C_FIELD(widget, void **, USER_COMBO_BUTTON));
    if (result != 0) {
        result = USER_COMBO_HIT_BUTTON;
    } else if (entity_is_flagged(M2C_FIELD(widget, void **, USER_COMBO_LIST)) == 0) {
        result = user_list_item_hit_test(M2C_FIELD(widget, void **, USER_COMBO_LIST), x, y);
        if (result == 0) {
            scroll = M2C_FIELD(widget, void **, USER_COMBO_SCROLL);
            if (scroll != 0) {
                result = scroll_widget_hit_test(scroll, x, y);
                if (result != 0)
                    result += USER_COMBO_HIT_SCROLL_BASE;
            }
        }
    }
    return result;
}

#pragma optimization_level 4
void user_combo_widget_slot_03(void *arg0, s32 arg1, void *arg2) {
    s32 entity_is_flagged(void *);
    s32 func_020f1e64(void *);
    s32 set_widget_text_object(void *, void *);
    void *c;
    void *p;
    void *q;
    u32 idx;
    p = *(void **)((u8 *)arg0 + 24);
    if (p) {
        if ((((u32) * (u8 *)*(u32 *)((u8 *)p + 4)) << 29) >> 31) {
            *(u8 *)*(u32 *)((u8 *)arg0 + 4) |= 4;
        }
        if (entity_is_flagged(*(void **)((u8 *)arg0 + 24)) == 0) {
            ((void (*)(void *, s32, void *))((u32 *)*(u32 *)*(void **)((u8 *)arg0 + 24))[3])(
                *(void **)((u8 *)arg0 + 24), arg1 != 0 || ((((u32) * (u8 *)*(u32 *)((u8 *)arg0 + 4)) << 29) >> 31), arg2);
        }
    }
    if (*(u32 *)((u8 *)arg0 + 28) && entity_is_flagged(*(void **)((u8 *)arg0 + 24)) == 0 && entity_is_flagged(*(void **)((u8 *)arg0 + 28)) == 0) {
        s32 cond_ = arg1 != 0 || ((((u32) * (u8 *)*(u32 *)((u8 *)arg0 + 4)) << 29) >> 31);
        ((void (*)(void *, s32, void *))((u32 *)*(u32 *)*(void **)((u8 *)arg0 + 28))[3])(
            *(void **)((u8 *)arg0 + 28), cond_, arg2);
    }
    if ((((u32) * (u8 *)*(u32 *)((u8 *)arg0 + 4)) << 29) >> 31) {
        p = *(void **)((u8 *)arg0 + 24);
        idx = *(u8 *)((u8 *)p + 80);
        if (idx != 255 && idx < (u8) * (u32 *)((u8 *)p + 36))
            q = *(void **)(*(u32 *)((u8 *)p + 32) + idx * 4);
        else
            q = 0;
        if (q) {
            q = *(void **)((u8 *)q + 16);
            q = *(void **)q;
            c = *(void **)q;
            if (c) {
                switch (*(u32 *)((u8 *)c + 4) ? (((u32) * (u8 *)*(u32 *)((u8 *)c + 4)) << 24) >> 28 : 14) {
                case 11:
                    if (func_020f1e64((u8 *)c + 20) == 0)
                        c = 0;
                    else
                        c = (u8 *)c + 20;
                    if (*(u32 *)(*(u32 *)((u8 *)arg0 + 32) + 20))
                        set_widget_text_object(*(void **)(*(u32 *)((u8 *)arg0 + 32) + 20), c);
                    break;
                case 5: {
                    u16 tmp_;
                    q = *(void **)((u8 *)c + 4);
                    c = *(void **)((u8 *)arg0 + 32);
                    tmp_ = *(u16 *)((u8 *)q + 24);
                    *(u16 *)(*(u32 *)((u8 *)c + 4) + 36) = tmp_;
                    q = *(void **)((u8 *)c + 4);
                    if (q)
                        *(u8 *)q |= 4;
                    break;
                }
                }
            }
        }
    }
    if (*(void **)((u8 *)arg0 + 32) && entity_is_flagged(*(void **)((u8 *)arg0 + 32)) == 0) {
        ((void (*)(void *, s32, void *))((u32 *)*(u32 *)*(void **)((u8 *)arg0 + 32))[3])(
            *(void **)((u8 *)arg0 + 32), arg1 != 0 || ((((u32) * (u8 *)*(u32 *)((u8 *)arg0 + 4)) << 29) >> 31), arg2);
    }
    *(u8 *)*(u32 *)((u8 *)arg0 + 4) &= ~4;
}
/* Empty boot-init hook: user_widget_boot_init calls it once, so it does nothing.
 * SAME EXECUTION: any other empty function (the call resolves to a bare return). */
void user_widget_boot_init_nullsub(void) {
}

#pragma thumb on
/* Boot-time UI init hook: tail-calls an empty nullsub, so it does nothing.
 * SAME EXECUTION: a bare `return` (the callee user_widget_boot_init_nullsub is empty). */
void user_widget_boot_init(void) {
    void user_widget_boot_init_nullsub(void);
    user_widget_boot_init_nullsub();
}
void *user_list_entry_init(void *entry) {
    M2C_UNK gfx_list_init(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK make_board_pos(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_widget_group_entry_alloc_tag;
    /* Initialise a user-list entry in place: raise its dirty/enable flags, clear +2,
     * zero the embedded board position and set up the child-widget gfx list.
     * SAME EXECUTION: no byte-identical twin; user_list_entry_destroy tears down
     * the child group this helper creates. */
    M2C_FIELD(entry, s8 *, USER_LIST_ENTRY_DIRTY_FLAG) = 1;
    M2C_FIELD(entry, s8 *, USER_LIST_ENTRY_ENABLED_FLAG) = 1;
    M2C_FIELD(entry, s8 *, USER_LIST_ENTRY_FLAG_2) = 0;
    make_board_pos(entry + USER_LIST_ENTRY_BOARD_POS, 0, 0);
    gfx_list_init(entry + USER_LIST_ENTRY_GROUP_ARRAY, &g_widget_group_entry_alloc_tag, USER_LIST_ENTRY_CHILD_CAPACITY, 1);
    return entry;
}

#pragma opt_strength_reduction off
/* Destroys a user-list entry: walks its child widget group to clear each child's
 * group back-link and the child count, then erases the remaining children,
 * destroys any child effect that owns one, frees the children and releases the
 * group array.  user_list_clear and user_list_clear_deep reuse this destroy pass
 * but skip their selection/refresh tail; no other function has the same execution. */
void *user_list_entry_destroy(void *entry) {
    s32 effect_free(void *);
    void ptr_array_slot_00(void *);
    void *array_s32_erase_at(void *, s32);
    u32 i;
    void **ownedWidget;
    void (**destroyVtable)(void *);

    for (i = 0; i < *(volatile u32 *)((u8 *)entry + USER_LIST_ENTRY_CHILD_COUNT); i++) {
        void *childEffect = *(void **)(*(u8 **)((u8 *)entry + ITEM_ENTRY_WIDGET_GROUP) + (((u32)i << 24) >> 22));
        void *widgetInfo = *(void **)childEffect;
        void *group = *(void **)((u8 *)widgetInfo + WIDGET_INFO_GROUP_BACKLINK);
        *(u32 *)((u8 *)group + USER_LIST_ENTRY_CHILD_COUNT) = 0;
    }
    if (*(volatile u32 *)((u8 *)entry + USER_LIST_ENTRY_CHILD_COUNT) != 0) {
        do {
            void *child = array_s32_erase_at((u8 *)entry + USER_LIST_ENTRY_GROUP_ARRAY, 0);
            if (*(u8 *)((u8 *)child + USER_LIST_CHILD_FLAG) != 0) {
                ownedWidget = *(void ***)(u8 *)child;
                if (ownedWidget != 0) {
                    if (ownedWidget != 0) {
                        destroyVtable = (void (**)(void *))*ownedWidget;
                        destroyVtable[USER_LIST_CHILD_DESTROY_SLOT](ownedWidget);
                    }
                }
            }
            effect_free(child);
        } while (*(volatile u32 *)((u8 *)entry + USER_LIST_ENTRY_CHILD_COUNT) != 0);
    }
    ptr_array_slot_00((u8 *)entry + USER_LIST_ENTRY_GROUP_ARRAY);
    return entry;
}
#pragma opt_strength_reduction reset
s32 widget_attach_effect(void *group, void *effect, s32 id, u8 flag) {
    void *effect_alloc(s32, void *, s32);
    void array_s32_push(void *, void *);
    extern M2C_UNK g_widget_group_entry_alloc_tag;
    void *entry;

    /* Append an effect to a widget group: allocate a 12-byte entry holding the
     * effect, id and flag, push it onto the group's entry array, write the group
     * back-link through the effect's info block, mark the group dirty and return
     * the new entry's zero-based index.  NOTE (same execution): no byte-identical
     * twin; widget_group_set_entry shares the entry layout and back-link tail but
     * fills a requested index (growing the array) instead of appending. */
    entry = effect_alloc(WIDGET_GROUP_ENTRY_SIZE, &g_widget_group_entry_alloc_tag, 78);
    M2C_FIELD(entry, void **, WIDGET_GROUP_ENTRY_WIDGET) = effect;
    M2C_FIELD(entry, s32 *, WIDGET_GROUP_ENTRY_ID) = id;
    M2C_FIELD(entry, u8 *, WIDGET_GROUP_ENTRY_FLAG) = flag;
    array_s32_push((u8 *)group + WIDGET_GROUP_ENTRIES, entry);
    M2C_FIELD(M2C_FIELD(effect, void **, WIDGET_GROUP_WIDGET_INFO), void **, WIDGET_GROUP_INFO_BACKLINK) = group;
    M2C_FIELD(group, u8 *, WIDGET_GROUP_DIRTY_FLAG) = 1;
    return (u8)M2C_FIELD(group, s32 *, WIDGET_GROUP_ENTRY_COUNT) - 1;
}

void *init_user_button_widget(void *widget, void *spec) {
    void *effect_alloc(s32, void *, s32);
    void *text_effect_init();
    void lerp_object_init(void *);
    void user_widget_init(void);
    void widget_owner_reset_and_init_lerp(void *);
    void user_button_widget_hit_test(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK user_button_widget_vtable;
    extern M2C_UNK g_ui_widget_effect_tag;
    void *textEffect;
    u8 *info;

    /* Build a user-button widget: install its vtable and sub-objects, then copy the
       32-byte button-info template into a 96-byte text effect (or none when the shared
       info object's text id is NONE). Same execution as init_user_button_widget_alt. */
    user_widget_init();
    M2C_FIELD(widget, M2C_UNK **, 0) = &user_button_widget_vtable;
    lerp_object_init((u8 *)widget + 44);
    widget_owner_reset_and_init_lerp((u8 *)widget + 88);
    M2C_FIELD(widget, s8 *, 40) = 1;
    M2C_FIELD(widget, s32 *, 36) = 0;
    M2C_FIELD(widget, s32 *, 84) = 0;
    M2C_FIELD(widget, void **, 12) = (void *)user_button_widget_hit_test;
    if (M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 24) != USER_BTN_TEXT_ID_NONE) {
        textEffect = effect_alloc(USER_BTN_TEXT_EFFECT_SIZE, &g_ui_widget_effect_tag, USER_BTN_TEXT_EFFECT_ID);
        if (textEffect != NULL) {
            textEffect = text_effect_init();
        }
        M2C_FIELD(widget, void **, 20) = textEffect;
        info = M2C_FIELD(textEffect, u8 **, 4);
        M2C_FIELD(info, u8 *, 0) = M2C_FIELD(spec, u8 *, 0);
        M2C_FIELD(info, u8 *, 1) = M2C_FIELD(spec, u8 *, 1);
        M2C_FIELD(info, u16 *, 2) = M2C_FIELD(spec, u16 *, 2);
        M2C_FIELD(info, s16 *, 4) = M2C_FIELD(spec, s16 *, 4);
        M2C_FIELD(info, s16 *, 6) = M2C_FIELD(spec, s16 *, 6);
        M2C_FIELD(info, s16 *, 8) = M2C_FIELD(spec, s16 *, 8);
        M2C_FIELD(info, s16 *, 10) = M2C_FIELD(spec, s16 *, 10);
        M2C_FIELD(info, u8 *, 12) = M2C_FIELD(spec, u8 *, 12);
        M2C_FIELD(info, u8 *, 13) = M2C_FIELD(spec, u8 *, 13);
        M2C_FIELD(info, u8 *, 14) = M2C_FIELD(spec, u8 *, 14);
        M2C_FIELD(info, u8 *, 15) = M2C_FIELD(spec, u8 *, 15);
        M2C_FIELD(info, u8 *, 16) = M2C_FIELD(spec, u8 *, 16);
        M2C_FIELD(info, u8 *, 17) = M2C_FIELD(spec, u8 *, 17);
        M2C_FIELD(info, u16 *, 18) = M2C_FIELD(spec, u16 *, 18);
        M2C_FIELD(info, u32 *, 20) = M2C_FIELD(spec, u32 *, 20);
        M2C_FIELD(info, u16 *, 24) = M2C_FIELD(spec, u16 *, 24);
        M2C_FIELD(info, u16 *, 26) = M2C_FIELD(spec, u16 *, 26);
        M2C_FIELD(info, u8 *, 28) = M2C_FIELD(spec, u8 *, 28);
        M2C_FIELD(info, u8 *, 29) = M2C_FIELD(spec, u8 *, 29);
        M2C_FIELD(info, u8 *, 30) = M2C_FIELD(spec, u8 *, 30);
        M2C_FIELD(info, u8 *, 31) = M2C_FIELD(spec, u8 *, 31);
        M2C_FIELD(M2C_FIELD(M2C_FIELD(widget, void **, 20), void **, 4), u8 *, 0) |= 8;
        M2C_FIELD(M2C_FIELD(M2C_FIELD(widget, void **, 20), void **, 4), s16 *, 4) += 8;
    } else {
        M2C_FIELD(widget, void **, 20) = NULL;
    }
    M2C_FIELD(widget, s32 *, 24) = 0;
    M2C_FIELD(widget, s32 *, 28) = 0;
    M2C_FIELD(widget, s32 *, 32) = 6;
    return widget;
}

void *init_user_button_widget_alt(void *widget, void *spec) {
    void *effect_alloc(s32, void *, s32);
    void *text_effect_init();
    void lerp_object_init(void *);
    void user_widget_init(void);
    void widget_owner_reset_and_init_lerp(void *);
    void user_button_widget_hit_test(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK user_button_widget_vtable;
    extern M2C_UNK g_ui_widget_effect_tag;
    void *textEffect;
    u8 *info;

    /* Build a user-button widget exactly as init_user_button_widget does (same execution,
       byte-identical twin): install its vtable and sub-objects, then copy the 32-byte
       button-info template into a 96-byte text effect, or none when the shared info
       object's text id is NONE. */
    user_widget_init();
    M2C_FIELD(widget, M2C_UNK **, 0) = &user_button_widget_vtable;
    lerp_object_init((u8 *)widget + 44);
    widget_owner_reset_and_init_lerp((u8 *)widget + 88);
    M2C_FIELD(widget, s8 *, 40) = 1;
    M2C_FIELD(widget, s32 *, 36) = 0;
    M2C_FIELD(widget, s32 *, 84) = 0;
    M2C_FIELD(widget, void **, 12) = (void *)user_button_widget_hit_test;
    if (M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 24) != USER_BTN_TEXT_ID_NONE) {
        textEffect = effect_alloc(USER_BTN_TEXT_EFFECT_SIZE, &g_ui_widget_effect_tag, USER_BTN_TEXT_EFFECT_ID);
        if (textEffect != NULL) {
            textEffect = text_effect_init();
        }
        M2C_FIELD(widget, void **, 20) = textEffect;
        info = M2C_FIELD(textEffect, u8 **, 4);
        M2C_FIELD(info, u8 *, 0) = M2C_FIELD(spec, u8 *, 0);
        M2C_FIELD(info, u8 *, 1) = M2C_FIELD(spec, u8 *, 1);
        M2C_FIELD(info, u16 *, 2) = M2C_FIELD(spec, u16 *, 2);
        M2C_FIELD(info, s16 *, 4) = M2C_FIELD(spec, s16 *, 4);
        M2C_FIELD(info, s16 *, 6) = M2C_FIELD(spec, s16 *, 6);
        M2C_FIELD(info, s16 *, 8) = M2C_FIELD(spec, s16 *, 8);
        M2C_FIELD(info, s16 *, 10) = M2C_FIELD(spec, s16 *, 10);
        M2C_FIELD(info, u8 *, 12) = M2C_FIELD(spec, u8 *, 12);
        M2C_FIELD(info, u8 *, 13) = M2C_FIELD(spec, u8 *, 13);
        M2C_FIELD(info, u8 *, 14) = M2C_FIELD(spec, u8 *, 14);
        M2C_FIELD(info, u8 *, 15) = M2C_FIELD(spec, u8 *, 15);
        M2C_FIELD(info, u8 *, 16) = M2C_FIELD(spec, u8 *, 16);
        M2C_FIELD(info, u8 *, 17) = M2C_FIELD(spec, u8 *, 17);
        M2C_FIELD(info, u16 *, 18) = M2C_FIELD(spec, u16 *, 18);
        M2C_FIELD(info, u32 *, 20) = M2C_FIELD(spec, u32 *, 20);
        M2C_FIELD(info, u16 *, 24) = M2C_FIELD(spec, u16 *, 24);
        M2C_FIELD(info, u16 *, 26) = M2C_FIELD(spec, u16 *, 26);
        M2C_FIELD(info, u8 *, 28) = M2C_FIELD(spec, u8 *, 28);
        M2C_FIELD(info, u8 *, 29) = M2C_FIELD(spec, u8 *, 29);
        M2C_FIELD(info, u8 *, 30) = M2C_FIELD(spec, u8 *, 30);
        M2C_FIELD(info, u8 *, 31) = M2C_FIELD(spec, u8 *, 31);
        M2C_FIELD(M2C_FIELD(M2C_FIELD(widget, void **, 20), void **, 4), u8 *, 0) |= 8;
        M2C_FIELD(M2C_FIELD(M2C_FIELD(widget, void **, 20), void **, 4), s16 *, 4) += 8;
    } else {
        M2C_FIELD(widget, void **, 20) = NULL;
    }
    M2C_FIELD(widget, s32 *, 24) = 0;
    M2C_FIELD(widget, s32 *, 28) = 0;
    M2C_FIELD(widget, s32 *, 32) = 6;
    return widget;
}

#pragma thumb off
