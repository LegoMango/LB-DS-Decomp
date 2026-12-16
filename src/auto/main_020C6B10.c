/* 26 functions from 0x020C6B10 to 0x020C7A7C (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
struct Tail68 {
    void *f68;
    s8 f6c;
};
struct VtblC7610 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual s32 m12(s32);
};
struct VtblC6B10 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
#pragma cplusplus off
extern u8 g_item_objects[];

struct Flags {
    u8 b0 : 1;
    u8 unk1 : 4;
    u8 b5 : 1;
    u8 unk6 : 2;
};

#pragma thumb on

#pragma cplusplus on
/* Same execution as the matched menu-item-create family: customize_army_menu_item_create,
   get_or_create_item28_screen, menu_clone_node_chain, func_020b0f88, func_020c769c and equipment_menu_create.
   Unrolled 3-level next()-walk with menu_tree_compare and menu_tree_link_tail. */
extern "C" void *func_020c6b10(s32 arg0, void *arg1, void **arg2) {
    void *func_020e1488(M2C_UNK);
    void *func_0204c6e4(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *func_020c6a50(void *);
    void *func_020c769c(void *);
    M2C_UNK func_020e0e10(void **, void *, M2C_UNK, M2C_UNK);
    void func_020accfc(void *, void *, s32);
    void ui_screen_stage_pending_name(void *, void *, s32);
    extern M2C_UNK g_skirmish_setup_menu_alloc_desc;
    s32 sp0;
    void *q1, *q2, *q3, *p1, *p2, *p3, *p4, *result;
    sp0 = arg0;
    result = func_020e1488(58);
    if (!result) {
        result = func_0204c6e4(112, &g_skirmish_setup_menu_alloc_desc, 76);
        if (result) result = func_020c6a50(result);
    } else {
        M2C_FIELD(result, s32 *, 60) = (s32) func_020c769c(0);
    }
    func_020e0e10(arg2, result, M2C_FIELD(result, u8 *, 16) == 0, 0);
    if (((VtblC6B10 *)result)->m3()) {
        if (arg2) {
            q1 = ((VtblC6B10 *)arg2)->m3();
            p1 = ((VtblC6B10 *)result)->m3();
            func_020e0e10((void **)q1, p1, M2C_FIELD(p1, u8 *, 16) == 0, 0);
            if (((VtblC6B10 *)p1)->m3()) {
                if (q1) {
                    q2 = ((VtblC6B10 *)q1)->m3();
                    p2 = ((VtblC6B10 *)p1)->m3();
                    func_020e0e10((void **)q2, p2, M2C_FIELD(p2, u8 *, 16) == 0, 0);
                    if (((VtblC6B10 *)p2)->m3()) {
                        if (q2) {
                            q3 = ((VtblC6B10 *)q2)->m3();
                            p3 = ((VtblC6B10 *)p2)->m3();
                            func_020e0e10((void **)q3, p3, M2C_FIELD(p3, u8 *, 16) == 0, 0);
                            if (((VtblC6B10 *)p3)->m3()) {
                                if (q3) {
                                    p4 = ((VtblC6B10 *)p3)->m3();
                                    func_020accfc(p4, ((VtblC6B10 *)q3)->m3(), 0);
                                } else {
                                    func_020accfc(((VtblC6B10 *)p3)->m3(), 0, 0);
                                }
                            }
                        } else {
                            p3 = ((VtblC6B10 *)p2)->m3();
                            func_020e0e10(0, p3, M2C_FIELD(p3, u8 *, 16) == 0, 0);
                            if (((VtblC6B10 *)p3)->m3()) {
                                func_020accfc(((VtblC6B10 *)p3)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    p2 = ((VtblC6B10 *)p1)->m3();
                    func_020e0e10(0, p2, M2C_FIELD(p2, u8 *, 16) == 0, 0);
                    if (((VtblC6B10 *)p2)->m3()) {
                        p3 = ((VtblC6B10 *)p2)->m3();
                        func_020e0e10(0, p3, M2C_FIELD(p3, u8 *, 16) == 0, 0);
                        if (((VtblC6B10 *)p3)->m3()) {
                            func_020accfc(((VtblC6B10 *)p3)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            p1 = ((VtblC6B10 *)result)->m3();
            func_020e0e10(0, p1, M2C_FIELD(p1, u8 *, 16) == 0, 0);
            if (((VtblC6B10 *)p1)->m3()) {
                p2 = ((VtblC6B10 *)p1)->m3();
                func_020e0e10(0, p2, M2C_FIELD(p2, u8 *, 16) == 0, 0);
                if (((VtblC6B10 *)p2)->m3()) {
                    p3 = ((VtblC6B10 *)p2)->m3();
                    func_020e0e10(0, p3, M2C_FIELD(p3, u8 *, 16) == 0, 0);
                    if (((VtblC6B10 *)p3)->m3()) {
                        func_020accfc(((VtblC6B10 *)p3)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    M2C_FIELD(result, s8 *, 108) = (s8) sp0;
    M2C_FIELD(result, void **, 104) = arg1;
    if (arg1) {
        ui_screen_stage_pending_name((void *)M2C_FIELD(result, void **, 60), (char *)arg1 + 28, M2C_FIELD(arg1, s32 *, 352));
    }
    return result;
}
#pragma cplusplus off

SkirmishSetupOption skirmish_setup_get_selected_option(void *screen) {
    /* Returns which of the three skirmish-setup option widgets is selected:
     * +72 -> 0, +76 -> 2, +80 -> 1, and 0 when none is.  NOTE (same execution):
     * skirmish_setup_get_confirm_option maps its three ids the same 0/1/2 way. */
    if (M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_72), u8 *, SKIRMISH_SETUP_WIDGET_SELECTED) != 0) {
        return SKIRMISH_SETUP_OPTION_0;
    }
    if (M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_76), u8 *, SKIRMISH_SETUP_WIDGET_SELECTED) != 0) {
        return SKIRMISH_SETUP_OPTION_2;
    }
    if (M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_80), u8 *, SKIRMISH_SETUP_WIDGET_SELECTED) != 0) {
        return SKIRMISH_SETUP_OPTION_1;
    }
    return SKIRMISH_SETUP_OPTION_0;
}

s32 skirmish_setup_get_confirm_option(void *screen) {
    u16 confirmOptionId;

    /* Maps the confirm widget's 3-state result id (held at its info block +36) to
     * the 0/1/2 option index. NOTE (same execution): same selector shape as
     * skirmish_setup_get_selected_option; only the source field differs (the
     * confirm item's id instead of the three option widgets' selected flags). */
    confirmOptionId = M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_92), void **, 4), u16 *, SKIRMISH_SETUP_CONFIRM_OPTION_ID);
    switch (confirmOptionId) { /* irregular */
    case SKIRMISH_SETUP_CONFIRM_OPTION_0:
        return SKIRMISH_SETUP_OPTION_0;
    case SKIRMISH_SETUP_CONFIRM_OPTION_1:
        return SKIRMISH_SETUP_OPTION_1;
    case SKIRMISH_SETUP_CONFIRM_OPTION_2:
        return SKIRMISH_SETUP_OPTION_2;
    default:
        return SKIRMISH_SETUP_OPTION_0;
    }
}

void skirmish_setup_customize_dialog_callback(void *screen, void *event) {
    void *get_or_create_item_screen(s32, void *);
    M2C_UNK msg_trigger_setup_from_settings(s32);
    extern s8 g_skirmish_setup_customize_active;
    u8 *state_flags;

    /* Called when the customize-army dialog closes (kind-8 menu event): drop the
     * cached menu entry, flag the menu node for refresh, prepare the message
     * trigger from the skirmish settings, open the item screen with item 42
     * selected and clear the customize-active flag.
     * NOTE (same execution): the release-and-clear-entry pair also appears in
     * user_skirmish_setup_slot_12; no byte-identical whole-function twin exists. */
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == SKIRMISH_SETUP_CUSTOMIZE_MENU_KIND) {
        if (M2C_FIELD(screen, s32 *, SKIRMISH_SETUP_MENU_ENTRY) != 0) {
            ref_handle_mark_release(screen + SKIRMISH_SETUP_MENU_ENTRY);
            M2C_FIELD(screen, s32 *, SKIRMISH_SETUP_MENU_ENTRY) = 0;
        }
        state_flags = M2C_FIELD(screen, u8 **, MENU_NODE_STATE_FLAGS);
        if (state_flags != NULL) {
            *state_flags |= MENU_NODE_STATE_FLAG_2;
        }
        msg_trigger_setup_from_settings(M2C_FIELD(screen, s32 *, SKIRMISH_SETUP_RECORD));
        M2C_FIELD(get_or_create_item_screen(M2C_FIELD(screen, s32 *, SKIRMISH_SETUP_RECORD), screen), s32 *, ITEM_SCREEN_SELECTED_ITEM) = SKIRMISH_SETUP_CUSTOMIZE_START_ITEM;
        g_skirmish_setup_customize_active = 0;
    }
}

void skirmish_setup_refresh_on_activate(void *screen) {
    M2C_UNK menu_tree_set_selected_child(void *, u8);
    void skirmish_setup_update_option_text(void *);
    void *widget;
    u8 *flags;

    /* On activation, fall back to the first option when none of the three option
     * widgets is selected (mark it selected and point the menu tree at its child),
     * refresh the option label, then show the extra widget in customize mode and
     * hide it otherwise. SAME EXECUTION: the default-selection block repeats the
     * option-0 arm of skirmish_setup_option_selected, and the hidden-bit toggle is
     * the enter/leave idiom shared with user_opponent_setup_slot_12 and
     * user_skirmish_faction_select_slot_12; no byte-identical whole-function twin. */
    widget = M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_72);
    if (M2C_FIELD(widget, u8 *, SKIRMISH_SETUP_WIDGET_SELECTED) == 0 &&
        M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_76), u8 *, SKIRMISH_SETUP_WIDGET_SELECTED) == 0 &&
        M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_80), u8 *, SKIRMISH_SETUP_WIDGET_SELECTED) == 0) {
        M2C_FIELD(widget, u8 *, SKIRMISH_SETUP_WIDGET_SELECTED) = 1;
        menu_tree_set_selected_child(screen, M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_72), void **, USER_TAB_ITEM_INFO), u8 *, MENU_TREE_SELECTED_CHILD));
    }
    skirmish_setup_update_option_text(screen);
    widget = M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_96);
    if (M2C_FIELD(screen, u8 *, SKIRMISH_SETUP_APPLY_MODE) != 0) {
        flags = M2C_FIELD(widget, u8 **, USER_TAB_ITEM_INFO);
        *flags &= ~WIDGET_FLAG_HIDDEN;
        return;
    }
    flags = M2C_FIELD(widget, u8 **, USER_TAB_ITEM_INFO);
    *flags |= WIDGET_FLAG_HIDDEN;
}

s32 skirmish_setup_node_action(void *event, M2C_UNK screen) {
    M2C_UNK refresh_skirmish_setup_menu_tree(M2C_UNK);
    void skirmish_setup_apply_selections(void *, s32);
    s32 handled;
    u8 flagB;
    u8 flagBAgain;

    /* Menu-item action installed on the skirmish-setup screen: a generic menu event
     * with all three modal flag fields clear stores the chosen options (command 1) or
     * rebuilds the menu tree (command 2), reporting 1 when an action ran.
     * NOTE (same execution): byte-identical with func_020c5c38,
     * campaign_score_node_action, rewards_slideshow_node_action and
     * user_campaign_result_node_action; only the command constants and the two
     * callees differ. */
    handled = 0;
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == MENU_EVT_GENERIC_KIND) {
        if (M2C_FIELD(event, u8 *, MENU_EVT_FLAG_A) == 0) {
            flagB = M2C_FIELD(event, u8 *, MENU_EVT_FLAG_B);
            if ((flagB == 0) && ((flagB != 0) || (M2C_FIELD(event, u16 *, MENU_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == SKIRMISH_SETUP_EVT_APPLY)) {
                skirmish_setup_apply_selections(screen, 0);
                handled = 1;
            }
        }
        if (M2C_FIELD(event, u8 *, MENU_EVT_FLAG_A) == 0) {
            flagBAgain = M2C_FIELD(event, u8 *, MENU_EVT_FLAG_B);
            if ((flagBAgain == 0) && ((flagBAgain != 0) || (M2C_FIELD(event, u16 *, MENU_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == SKIRMISH_SETUP_EVT_REFRESH)) {
                refresh_skirmish_setup_menu_tree(screen);
                handled = 1;
            }
        }
    }
    return handled;
}

s32 user_skirmish_setup_slot_12(void *screen, s32 active) {
    M2C_UNK ref_handle_mark_release(void *);
    void skirmish_setup_refresh_on_activate(void *);
    void user_skirmish_screen_reset(void *);
    void *top_screen;

    /* Refresh the option widgets on activation; on deactivation reset the cached
     * item-59 top screen and release the cached customize-army menu entry.
     * SAME EXECUTION: the +60 reset guard is shared with user_opponent_setup_slot_12
     * and user_skirmish_faction_select_slot_12, and the +64 release-then-clear pair
     * repeats skirmish_setup_customize_dialog_callback. */
    if (active != 0) {
        skirmish_setup_refresh_on_activate(screen);
    } else {
        top_screen = M2C_FIELD(screen, void **, SKIRMISH_SETUP_NODE_SCREEN);
        if (top_screen != NULL) {
            user_skirmish_screen_reset(top_screen);
        }
        if (M2C_FIELD(screen, s32 *, SKIRMISH_SETUP_MENU_ENTRY) != 0) {
            ref_handle_mark_release(screen + SKIRMISH_SETUP_MENU_ENTRY);
            M2C_FIELD(screen, s32 *, SKIRMISH_SETUP_MENU_ENTRY) = 0;
        }
    }
    return 1;
}

/* Caches the skirmish-setup screen's child widgets from the shared USER_TAB_*
 * descriptor list and installs each item's kind-specific callback, then activates
 * the menu.  Same execution as user_world_view_top_screen_slot_08 and the other
 * *_slot_08 hooks: only the id table and destination widget fields differ. */
void user_skirmish_setup_slot_08(void *menu) {
    void user_screen_type_slot_08(void);
    s32 ui_manager_set_active_widget(void *);
    s32 skirmish_setup_item_activated(void *, void *, void *);
    s32 skirmish_setup_option_selected(void *, void *, void *);
    int i;
    long offset;
    u16 id;
    long kind;
    void *item;
    void *info;

    user_screen_type_slot_08();
    i = 0;
    if (i < (u32)M2C_FIELD(M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT)) {
        offset = 0;
        do {
            item = M2C_FIELD((M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ) + offset), void **, USER_TAB_ITEM_ARRAY);
            info = M2C_FIELD(item, void **, USER_TAB_ITEM_INFO);
            if (info != NULL) {
                id = M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID);
            } else {
                id = USER_TAB_INVALID_ITEM_ID;
            }
            if (id != USER_TAB_INVALID_ITEM_ID) {
                switch (id) {
                case SKIRMISH_SETUP_ITEM_PREVIEW:
                    M2C_FIELD(menu, void **, SKIRMISH_SETUP_PREVIEW_WIDGET) = item;
                    M2C_FIELD(M2C_FIELD(item, void **, USER_TAB_ITEM_INFO), u8 *, SKIRMISH_SETUP_FORCE_FLAG) = 2;
                    break;
                case SKIRMISH_SETUP_ITEM_SLOT_68:
                    M2C_FIELD(menu, void **, SKIRMISH_SETUP_WIDGET_68) = item;
                    break;
                case SKIRMISH_SETUP_ITEM_OPTION_0:
                    M2C_FIELD(menu, void **, SKIRMISH_SETUP_WIDGET_72) = item;
                    M2C_FIELD(item, u8 *, SKIRMISH_SETUP_ITEM_FLAG) = 0;
                    break;
                case SKIRMISH_SETUP_ITEM_OPTION_1:
                    M2C_FIELD(menu, void **, SKIRMISH_SETUP_WIDGET_76) = item;
                    M2C_FIELD(item, u8 *, SKIRMISH_SETUP_ITEM_FLAG) = 0;
                    break;
                case SKIRMISH_SETUP_ITEM_OPTION_2:
                    M2C_FIELD(menu, void **, SKIRMISH_SETUP_WIDGET_80) = item;
                    M2C_FIELD(item, u8 *, SKIRMISH_SETUP_ITEM_FLAG) = 0;
                    break;
                case SKIRMISH_SETUP_ITEM_TOGGLE_0:
                    M2C_FIELD(menu, void **, SKIRMISH_SETUP_WIDGET_84) = item;
                    M2C_FIELD(item, u8 *, SKIRMISH_SETUP_ITEM_FLAG) = 1;
                    break;
                case SKIRMISH_SETUP_ITEM_TOGGLE_1:
                    M2C_FIELD(menu, void **, SKIRMISH_SETUP_WIDGET_88) = item;
                    M2C_FIELD(item, u8 *, SKIRMISH_SETUP_ITEM_FLAG) = 1;
                    break;
                case SKIRMISH_SETUP_ITEM_CONFIRM:
                    M2C_FIELD(menu, void **, SKIRMISH_SETUP_WIDGET_92) = item;
                    break;
                case SKIRMISH_SETUP_ITEM_EXTRA:
                    M2C_FIELD(menu, void **, SKIRMISH_SETUP_WIDGET_96) = item;
                    break;
                }
                item = M2C_FIELD((M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ) + offset), void **, USER_TAB_ITEM_ARRAY);
                info = M2C_FIELD(item, void **, USER_TAB_ITEM_INFO);
                if (info != NULL) {
                    kind = (u32)(M2C_FIELD(info, u8 *, 0) << 24) >> 28;
                } else {
                    kind = USER_TAB_ITEM_KIND_NONE;
                }
                if (kind == USER_TAB_ITEM_KIND_CALLBACK) {
                    M2C_FIELD(item, void **, USER_TAB_ITEM_CALLBACK) = (void *)&skirmish_setup_item_activated;
                }
                item = M2C_FIELD((M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ) + offset), void **, USER_TAB_ITEM_ARRAY);
                info = M2C_FIELD(item, void **, USER_TAB_ITEM_INFO);
                if (info != NULL) {
                    kind = (u32)(M2C_FIELD(info, u8 *, 0) << 24) >> 28;
                } else {
                    kind = USER_TAB_ITEM_KIND_NONE;
                }
                if ((unsigned)kind == SKIRMISH_SETUP_KIND_OPTION) {
                    M2C_FIELD(item, void **, USER_TAB_ITEM_CALLBACK) = (void *)&skirmish_setup_option_selected;
                }
            }
            i++;
            offset += 4;
        } while (i < (u32)M2C_FIELD(M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT));
    }
    ui_manager_set_active_widget(menu);
}

s32 skirmish_setup_item_activated(void *item, void *unused, void *screen) {
    s32 user_button_widget_handle_input(void);
    s32 skirmish_setup_get_confirm_option(void *);
    M2C_UNK refresh_skirmish_setup_menu_tree(M2C_UNK);
    void skirmish_setup_apply_selections(void *, s32);
    void set_widget_text_id(s32, s32);
    s32 handled = 0;
    u16 id;
    void *node;
    void *info;
    s32 option;
    u16 nextId;

    /* Callback installed on a skirmish-setup item: once its button widget reports an
     * activate, read the item's info id and dispatch on it.  MENU_ITEM_CMD_SYNC relinks
     * the menu tree, MENU_ITEM_CMD_ACTIVATE applies the current selections, and
     * SKIRMISH_SETUP_ITEM_CONFIRM cycles the confirm widget's 3-state result id
     * (91 -> 92 -> 93 -> 91), then relabels the screen's text widget.  Missing info
     * (USER_TAB_INVALID_ITEM_ID) returns 0.  Same activate/input-id switch skeleton as
     * skirmish_setup_option_selected, user_skirmish_faction_select_item_callback, user_opponent_setup_item_callback and user_single_player_menu_button_handler;
     * only the handled ids and actions differ. */
    if (user_button_widget_handle_input() == 1) {
        node = M2C_FIELD(item, void **, USER_TAB_ITEM_INFO);
        if (node) {
            id = M2C_FIELD(node, u16 *, USER_TAB_ITEM_ID);
        } else {
            id = USER_TAB_INVALID_ITEM_ID;
        }
        if (id == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
        switch (id) {
        case MENU_ITEM_CMD_SYNC:
            refresh_skirmish_setup_menu_tree(screen);
            handled = 1;
            break;
        case MENU_ITEM_CMD_ACTIVATE:
            skirmish_setup_apply_selections(screen, 0);
            handled = 1;
            break;
        case SKIRMISH_SETUP_ITEM_CONFIRM:
            option = skirmish_setup_get_confirm_option(screen);
            switch (option) {
            case 0:
                node = M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_92);
                nextId = SKIRMISH_SETUP_CONFIRM_OPTION_1;
                *(u16 *)((u8 *)M2C_FIELD(node, void **, 4) + SKIRMISH_SETUP_CONFIRM_OPTION_ID) = nextId;
                info = M2C_FIELD(node, void **, 4);
                if (info)
                    *(u8 *)info |= 4;
                break;
            case 1:
                node = M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_92);
                nextId = SKIRMISH_SETUP_CONFIRM_OPTION_2;
                *(u16 *)((u8 *)M2C_FIELD(node, void **, 4) + SKIRMISH_SETUP_CONFIRM_OPTION_ID) = nextId;
                info = M2C_FIELD(node, void **, 4);
                if (info)
                    *(u8 *)info |= 4;
                break;
            case 2:
                node = M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_92);
                nextId = SKIRMISH_SETUP_CONFIRM_OPTION_0;
                *(u16 *)((u8 *)M2C_FIELD(node, void **, 4) + SKIRMISH_SETUP_CONFIRM_OPTION_ID) = nextId;
                info = M2C_FIELD(node, void **, 4);
                if (info)
                    *(u8 *)info |= 4;
                break;
            }
            set_widget_text_id(M2C_FIELD(screen, s32 *, SKIRMISH_SETUP_WIDGET_68), SKIRMISH_SETUP_TEXT_CONFIRM);
            handled = 1;
            break;
        }
    }
    return handled;
}

s32 skirmish_setup_option_selected(void *item, void *unused, void *screen) {
    void skirmish_setup_update_option_text(void *);
    M2C_UNK menu_tree_set_selected_child(void *, u8);
    s32 user_radio_button_widget_slot_02(void *);
    void set_widget_text_id(s32, s32);
    s32 input;
    s32 handled;
    u16 id;
    void *info;

    /* Option-callback skeleton shared with skirmish_setup_item_activated and the
     * other option-selected callbacks (user_options_flag_toggle_callback, opponent_setup_scroll_item_callback): consume the
     * button press, read the item's info id (65535 when absent), refresh the menu
     * tree selection, then switch on that id.  The three option ids pick exactly
     * one of the screen's 72/76/80 widgets; the two toggle ids relabel widget +68. */
    handled = 0;
    input = user_radio_button_widget_slot_02(item);
    info = M2C_FIELD(item, void **, USER_TAB_ITEM_INFO);
    if (info != NULL) {
        id = M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID);
    } else {
        id = USER_TAB_INVALID_ITEM_ID;
    }
    if (input == 1) {
        if (id == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
        menu_tree_set_selected_child(screen, M2C_FIELD(M2C_FIELD(item, void *volatile *, USER_TAB_ITEM_INFO), u8 *, 1));
        switch (id) {
        case SKIRMISH_SETUP_ITEM_OPTION_0:
            M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_72), s8 *, SKIRMISH_SETUP_WIDGET_SELECTED) = 1;
            M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_76), s8 *, SKIRMISH_SETUP_WIDGET_SELECTED) = 0;
            M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_80), s8 *, SKIRMISH_SETUP_WIDGET_SELECTED) = 0;
            skirmish_setup_update_option_text(screen);
            handled = 1;
            break;
        case SKIRMISH_SETUP_ITEM_OPTION_1:
            M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_72), s8 *, SKIRMISH_SETUP_WIDGET_SELECTED) = 0;
            M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_76), s8 *, SKIRMISH_SETUP_WIDGET_SELECTED) = 1;
            M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_80), s8 *, SKIRMISH_SETUP_WIDGET_SELECTED) = 0;
            skirmish_setup_update_option_text(screen);
            handled = 1;
            break;
        case SKIRMISH_SETUP_ITEM_OPTION_2:
            M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_72), s8 *, SKIRMISH_SETUP_WIDGET_SELECTED) = 0;
            M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_76), s8 *, SKIRMISH_SETUP_WIDGET_SELECTED) = 0;
            M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_80), s8 *, SKIRMISH_SETUP_WIDGET_SELECTED) = 1;
            skirmish_setup_update_option_text(screen);
            handled = 1;
            break;
        case SKIRMISH_SETUP_ITEM_TOGGLE_0:
            set_widget_text_id(M2C_FIELD(screen, s32 *, SKIRMISH_SETUP_WIDGET_68), SKIRMISH_SETUP_TEXT_TOGGLE_0);
            handled = 1;
            break;
        case SKIRMISH_SETUP_ITEM_TOGGLE_1:
            set_widget_text_id(M2C_FIELD(screen, s32 *, SKIRMISH_SETUP_WIDGET_68), SKIRMISH_SETUP_TEXT_TOGGLE_1);
            handled = 1;
            break;
        }
    }
    return handled;
}

#pragma cplusplus on
extern "C" s32 refresh_skirmish_setup_menu_tree(s32 view) {
    /* Refresh the skirmish-setup view's menu tree: find its screen by index in
     * g_item_objects (creating one with get_or_create_single_player_menu_screen when absent), emit four
     * levels of m3() child comparisons, link the surviving leaves with
     * menu_tree_link_reverse, and mark the view and its child dirty.
     * refresh_view_menu_tree, multiplayer_menu_rebuild_chain, equipment_menu_rebuild_chain and menu_tree_link_chain
     * run the same tree walk with a different screen lookup and tail. */
    void *get_or_create_single_player_menu_screen(s32);
    M2C_UNK menu_tree_compare(void **, void *, s32, s32);
    void menu_tree_link_reverse(void *, void *, s32);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    void *itemNode;
    void *viewNode;
    s32 expanded;
    s32 itemIndex;

    viewNode = (void *)view;
    itemIndex = *(s32 *)((u8 *)viewNode + ITEM_VIEW_INDEX);
    if (itemIndex < ITEM_VIEW_ITEM_COUNT) {
        itemNode = ((void **)g_item_objects)[itemIndex];
    } else {
        itemNode = NULL;
    }
    if (itemNode == NULL) {
        itemNode = get_or_create_single_player_menu_screen(0);
    }
    expanded = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)viewNode, itemNode, expanded, 1);
    if (((VtblC6B10 *)viewNode)->m3() == 0) {
        goto tail;
    }
    if (itemNode == NULL) {
        goto no_item_0;
    }
    itemNode = ((VtblC6B10 *)itemNode)->m3();
    viewNode = ((VtblC6B10 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)viewNode, itemNode, expanded, 1);
    if (((VtblC6B10 *)viewNode)->m3() == 0) {
        goto tail;
    }
    if (itemNode == NULL) {
        goto no_item_1;
    }
    itemNode = ((VtblC6B10 *)itemNode)->m3();
    viewNode = ((VtblC6B10 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)viewNode, itemNode, expanded, 1);
    if (((VtblC6B10 *)viewNode)->m3() == 0) {
        goto tail;
    }
    if (itemNode == NULL) {
        goto no_item_2;
    }
    itemNode = ((VtblC6B10 *)itemNode)->m3();
    viewNode = ((VtblC6B10 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)viewNode, itemNode, expanded, 1);
    if (((VtblC6B10 *)viewNode)->m3() == 0) {
        goto tail;
    }
    if (itemNode == NULL) {
        goto no_item_3;
    }
    viewNode = ((VtblC6B10 *)viewNode)->m3();
    menu_tree_link_reverse(viewNode, ((VtblC6B10 *)itemNode)->m3(), 1);
    goto tail;

no_item_3:
    viewNode = ((VtblC6B10 *)viewNode)->m3();
    menu_tree_link_reverse(viewNode, NULL, 1);
    goto tail;

no_item_2:
    itemNode = ((VtblC6B10 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)itemNode, NULL, expanded, 1);
    if (((VtblC6B10 *)itemNode)->m3() == 0) {
        goto tail;
    }
    menu_tree_link_reverse(((VtblC6B10 *)itemNode)->m3(), NULL, 1);
    goto tail;

no_item_1:
    itemNode = ((VtblC6B10 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)itemNode, NULL, expanded, 1);
    if (((VtblC6B10 *)itemNode)->m3() == 0) {
        goto tail;
    }
    itemNode = ((VtblC6B10 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)itemNode, NULL, expanded, 1);
    if (((VtblC6B10 *)itemNode)->m3() == 0) {
        goto tail;
    }
    menu_tree_link_reverse(((VtblC6B10 *)itemNode)->m3(), NULL, 1);
    goto tail;

no_item_0:
    itemNode = ((VtblC6B10 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)itemNode, NULL, expanded, 1);
    if (((VtblC6B10 *)itemNode)->m3() == 0) {
        goto tail;
    }
    itemNode = ((VtblC6B10 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)itemNode, NULL, expanded, 1);
    if (((VtblC6B10 *)itemNode)->m3() == 0) {
        goto tail;
    }
    itemNode = ((VtblC6B10 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)itemNode, NULL, expanded, 1);
    if (((VtblC6B10 *)itemNode)->m3() == 0) {
        goto tail;
    }
    menu_tree_link_reverse(((VtblC6B10 *)itemNode)->m3(), NULL, 1);

tail:
    *(u8 *)((u8 *)view + 11) = 1;
    if (*(void **)((u8 *)view + MENU_NODE_CHILD) != NULL)
        *(u8 *)((u8 *)*(void **)((u8 *)view + MENU_NODE_CHILD) + 11) = 1;
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
}
#pragma cplusplus off

void skirmish_setup_on_selection_changed(void *screen) {
    s32 menu_tree_get_selected_child(void *);
    void user_achievements_top_screen_slot_09(void *);
    void menu_element_get_screen_point(s32, void *);
    void point2d_init(void *);
    u32 point[2];
    void **previewWidget;

    /* When a preview widget and a highlighted menu child exist, fill a screen point
     * from that child and move the preview there through its set-position method,
     * then run the shared top-screen tail. NOTE (same execution): the point setup,
     * vtable+16 move and shared tail match user_single_player_menu_slot_09 /
     * user_multiplayer_menu_slot_09 and the other *_slot_09 hooks; only the cached
     * widget slot differs. */
    if (M2C_FIELD(screen, void **, SKIRMISH_SETUP_PREVIEW_WIDGET) != 0 && menu_tree_get_selected_child(screen) != 0) {
        point2d_init(point);
        menu_element_get_screen_point(menu_tree_get_selected_child(screen), point);
        previewWidget = M2C_FIELD(screen, void ***, SKIRMISH_SETUP_PREVIEW_WIDGET);
        M2C_FIELD(*previewWidget, void (**)(void *, void *), UI_WIDGET_VT_SET_POSITION)(previewWidget, point);
    }
    user_achievements_top_screen_slot_09(screen);
}

void skirmish_setup_apply_selections(void *screen, s32 unused) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    s32 get_hud_context();
    void hud_set_effect_state_for_ui_state(s32, M2C_UNK);
    M2C_UNK customize_army_create_default_node(M2C_UNK, void *, void *);
    M2C_UNK customize_army_reset_layout_and_start_comm(M2C_UNK);
    extern M2C_UNK g_skirmish_setup_menu_alloc_desc;
    extern s8 g_skirmish_setup_customize_active;
    extern s8 gMsgState;
    /* Copy the screen's selected option, confirm option and two toggle flags into
     * its settings record, then create the default army node or open the
     * customize-army dialog; both paths finish by setting HUD effect state 2.
     * NOTE (same execution): no byte-identical twin; the create_menu_entry +
     * hud_set_effect_state_for_ui_state tail is shared with score_screen_menu_init,
     * random_event_result_open_query_menu and query_result_menu_init, but the record writes and branch differ. */
    M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_RECORD), s32 *, SKIRMISH_SETUP_RECORD_STATE) = skirmish_setup_get_selected_option(screen);
    M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_RECORD), s32 *, SKIRMISH_SETUP_RECORD_CONFIRM) = skirmish_setup_get_confirm_option(screen);
    M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_RECORD), u8 *, SKIRMISH_SETUP_RECORD_FLAG_A) = M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_88), u8 *, SKIRMISH_SETUP_WIDGET_SELECTED);
    M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_RECORD), u8 *, SKIRMISH_SETUP_RECORD_FLAG_B) = M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_WIDGET_84), u8 *, SKIRMISH_SETUP_WIDGET_SELECTED);
    M2C_FIELD(M2C_FIELD(screen, void **, SKIRMISH_SETUP_RECORD), s8 *, SKIRMISH_SETUP_RECORD_CLEAR) = 0;
    if (M2C_FIELD(screen, u8 *, SKIRMISH_SETUP_APPLY_MODE) == 0) {
        customize_army_create_default_node(0, M2C_FIELD(screen, void **, SKIRMISH_SETUP_RECORD), screen);
    } else {
        g_skirmish_setup_customize_active = 1;
        M2C_FIELD(screen, s32 *, SKIRMISH_SETUP_MENU_ENTRY) = create_menu_entry(GetTextBuffer(), SKIRMISH_SETUP_CUSTOMIZE_MENU_KIND, (M2C_UNK *)&skirmish_setup_customize_dialog_callback, screen, &g_skirmish_setup_menu_alloc_desc, SKIRMISH_SETUP_CUSTOMIZE_MENU_LINE);
        gMsgState = 0;
        customize_army_reset_layout_and_start_comm(2);
    }
    hud_set_effect_state_for_ui_state(get_hud_context(), 2);
}

void skirmish_setup_update_option_text(void *screen) {
    s32 option;
    void set_widget_text_id(s32, s32);

    /* Relabels the skirmish-setup screen's text widget at +68 from the selected option:
     * selector 0/1/2 uses the TEXT_OPTION_0/_2/_1 id respectively (the ids are named
     * after the bound item, not the selector index). NOTE (same execution): no
     * byte-identical whole-function twin; the same widget relabel is done inline by
     * skirmish_setup_option_selected and skirmish_setup_item_activated for the toggle
     * and confirm items. */
    option = skirmish_setup_get_selected_option(screen);
    switch (option) {
    case SKIRMISH_SETUP_OPTION_0:
        set_widget_text_id(M2C_FIELD(screen, s32 *, SKIRMISH_SETUP_WIDGET_68), SKIRMISH_SETUP_TEXT_OPTION_0);
        return;
    case SKIRMISH_SETUP_OPTION_2:
        set_widget_text_id(M2C_FIELD(screen, s32 *, SKIRMISH_SETUP_WIDGET_68), SKIRMISH_SETUP_TEXT_OPTION_1);
        return;
    case SKIRMISH_SETUP_OPTION_1:
        set_widget_text_id(M2C_FIELD(screen, s32 *, SKIRMISH_SETUP_WIDGET_68), SKIRMISH_SETUP_TEXT_OPTION_2);
        return;
    }
}

/* Vtable slot 03 (the node's next()/child accessor) of the user-skirmish-setup
 * top screen: return its child menu node at USER_SKIRMISH_TOP_MENU_NODE (+60).
 * NOTE (same execution): it is the same single node load as the other menu-node
 * slot_03 getters (user_campaign_faction_select_slot_03 and siblings), differing
 * only in the class's child offset. */
s32 user_skirmish_setup_slot_03(void *screen) {
    return M2C_FIELD(screen, s32 *, USER_SKIRMISH_TOP_MENU_NODE);
}

/* Construct the item-59 user-skirmish-setup top screen: run the base item-object init,
 * install this screen's vtable, set up its palette reference and two embedded texts,
 * and clear the state/flag fields. NOTE (same execution): the install-vtable /
 * clear-fields / text_init skeleton is shared with the other list-item screen
 * constructors (equipment_menu_ctor, error_text_state_init, init_score_screen_node);
 * no byte-identical whole-function twin is known. */
void *user_skirmish_setup_top_screen_init(void *screen) {
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK text_init(void *);
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK data_02143fb0;
    extern M2C_UNK user_skirmish_setup_top_screen_vtable;
    void *paletteRef;

    item_object_base_init(screen, USER_SKIRMISH_TOP_ITEM_CLASS, 0);
    M2C_FIELD(screen, M2C_UNK **, 0) = &user_skirmish_setup_top_screen_vtable;
    M2C_FIELD(screen, s32 *, USER_SKIRMISH_TOP_MENU_NODE) = 0;
    M2C_FIELD(screen, s32 *, USER_SKIRMISH_TOP_ROW_ID) = 0;
    M2C_FIELD(screen, M2C_UNK **, USER_SKIRMISH_TOP_PALETTE_PTR) = &g_list_item_vtable;
    paletteRef = screen + USER_SKIRMISH_TOP_PALETTE_PTR;
    M2C_FIELD(paletteRef, s32 *, 4) = 0;
    M2C_FIELD(screen, M2C_UNK **, USER_SKIRMISH_TOP_PALETTE_PTR) = &data_02143fb0;
    M2C_FIELD(paletteRef, s32 *, 8) = 0;
    text_init(screen + USER_SKIRMISH_TOP_TEXT_A);
    text_init(screen + USER_SKIRMISH_TOP_TEXT_B);
    M2C_FIELD(screen, s8 *, USER_SKIRMISH_TOP_FLAG_A) = 0;
    M2C_FIELD(screen, s32 *, 100) = 0;
    M2C_FIELD(screen, s8 *, USER_SKIRMISH_TOP_FLAG_B) = 0;
    M2C_FIELD(screen, s32 *, USER_SKIRMISH_TOP_STATE) = 0;
    return screen;
}

#pragma cplusplus on
extern "C" M2C_UNK text_free(M2C_UNK *);
extern "C" M2C_UNK palette_ref_drop(void *);
extern "C" M2C_UNK item_object_base_cleanup(void *);
extern "C" void *user_skirmish_setup_top_screen_slot_00(void *screen) {
    extern M2C_UNK user_skirmish_setup_top_screen_vtable;

    /* Destructor for the user-skirmish-setup top screen: reinstall its vtable, clear
     * the shared menu-node busy/dirty flags unless m12(0) vetoes, free both embedded
     * texts and the palette pointer, then run the base item-object cleanup.
     * NOTE (same execution): identical to user_skirmish_setup_top_screen_slot_01
     * except that slot_00 omits the trailing effect_free. */
    M2C_FIELD(screen, M2C_UNK **, 0) = &user_skirmish_setup_top_screen_vtable;
    if (M2C_FIELD(screen, void **, MENU_NODE_STATE_FLAGS) != NULL) {
        if ((*(struct Flags *)M2C_FIELD(screen, void **, MENU_NODE_STATE_FLAGS)).b0) {
            if (((VtblC7610 *)screen)->m12(0) == 0)
                goto after;
        }
        (*(struct Flags *)M2C_FIELD(screen, void **, MENU_NODE_STATE_FLAGS)).b0 = 0;
        (*(struct Flags *)M2C_FIELD(screen, void **, MENU_NODE_STATE_FLAGS)).b5 = 1;
    }
    M2C_FIELD(screen, u8 *, MENU_NODE_STATE_A) = 0;
    M2C_FIELD(screen, u8 *, MENU_NODE_STATE_B) = 0;
after:
    text_free((M2C_UNK *)((char *)screen + USER_SKIRMISH_TOP_TEXT_B));
    text_free((M2C_UNK *)((char *)screen + USER_SKIRMISH_TOP_TEXT_A));
    palette_ref_drop((char *)screen + USER_SKIRMISH_TOP_PALETTE_PTR);
    item_object_base_cleanup(screen);
    return screen;
}
#pragma cplusplus off
void effect_free(void *);
#pragma cplusplus on
extern "C" void *user_skirmish_setup_top_screen_slot_01(void *screen) {
    extern M2C_UNK user_skirmish_setup_top_screen_vtable;

    /* Destructor for the user-skirmish-setup top screen: reinstall its vtable, clear
     * the shared menu-node busy/dirty flags unless m12(0) vetoes, free both embedded
     * texts and the palette pointer, run the base item-object cleanup, then free the
     * screen itself.  NOTE (same execution): identical to
     * user_skirmish_setup_top_screen_slot_00 except for the trailing effect_free. */
    M2C_FIELD(screen, M2C_UNK **, 0) = &user_skirmish_setup_top_screen_vtable;
    if (M2C_FIELD(screen, void **, MENU_NODE_STATE_FLAGS) != NULL) {
        if ((*(struct Flags *)M2C_FIELD(screen, void **, MENU_NODE_STATE_FLAGS)).b0) {
            if (((VtblC7610 *)screen)->m12(0) == 0)
                goto after;
        }
        (*(struct Flags *)M2C_FIELD(screen, void **, MENU_NODE_STATE_FLAGS)).b0 = 0;
        (*(struct Flags *)M2C_FIELD(screen, void **, MENU_NODE_STATE_FLAGS)).b5 = 1;
    }
    M2C_FIELD(screen, u8 *, MENU_NODE_STATE_A) = 0;
    M2C_FIELD(screen, u8 *, MENU_NODE_STATE_B) = 0;
after:
    text_free((M2C_UNK *)((char *)screen + USER_SKIRMISH_TOP_TEXT_B));
    text_free((M2C_UNK *)((char *)screen + USER_SKIRMISH_TOP_TEXT_A));
    palette_ref_drop((char *)screen + USER_SKIRMISH_TOP_PALETTE_PTR);
    item_object_base_cleanup(screen);
    effect_free(screen);
    return screen;
}
#pragma cplusplus off
void user_skirmish_setup_top_screen_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_skirmish_setup_top_screen_text_path;
    TextBuffer titleText;

    /* Load the "UI\\FE\\SkirmishSetupTopScreen.bin" title into a stack buffer,
     * install it on the item object, then free the buffer. NOTE (same execution):
     * user_profile_select_slot_06, user_cheat_keyboard_screen_slot_06 and
     * user_score_screen_slot_06 run this identical body with their own paths. */
    text_load_from_string((M2C_UNK *)&titleText, &g_skirmish_setup_top_screen_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

#pragma cplusplus on
extern "C" void *get_or_create_item59_screen(void *parent) {
    /* Get or create the cached item-59 screen (vtable g_screen_effect_pool), then
     * compare and merge up to four levels of m3() children of parent and the
     * screen, detaching the leftover tail; finally clear the screen's byte 96.
     * The unrolled tree walk has the same execution as func_020c6b10,
     * customize_army_menu_item_create, get_or_create_item19_screen,
     * get_or_create_item28_screen, menu_clone_node_chain, equipment_menu_create and
     * build_achievements_menu; only the screen class and setup/tail differ. */
    void *get_item_object(M2C_UNK);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *user_skirmish_setup_top_screen_init(void *);
    M2C_UNK menu_tree_compare(void **, void *, M2C_UNK, M2C_UNK);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK g_screen_effect_pool;
    void *src_child, *src_grandchild, *src_leaf;
    void *child, *grandchild, *leaf, *leaf_child, *screen;

    screen = get_item_object(59);
    if (!screen) {
        screen = effect_alloc(128, &g_screen_effect_pool, 56);
        if (screen)
            screen = user_skirmish_setup_top_screen_init(screen);
    }
    menu_tree_compare((void **)parent, screen, M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (((VtblC6B10 *)screen)->m3()) {
        if (parent) {
            src_child = ((VtblC6B10 *)parent)->m3();
            child = ((VtblC6B10 *)screen)->m3();
            menu_tree_compare((void **)src_child, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((VtblC6B10 *)child)->m3()) {
                if (src_child) {
                    src_grandchild = ((VtblC6B10 *)src_child)->m3();
                    grandchild = ((VtblC6B10 *)child)->m3();
                    menu_tree_compare((void **)src_grandchild, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblC6B10 *)grandchild)->m3()) {
                        if (src_grandchild) {
                            src_leaf = ((VtblC6B10 *)src_grandchild)->m3();
                            leaf = ((VtblC6B10 *)grandchild)->m3();
                            menu_tree_compare((void **)src_leaf, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((VtblC6B10 *)leaf)->m3()) {
                                if (src_leaf) {
                                    leaf_child = ((VtblC6B10 *)leaf)->m3();
                                    menu_tree_link_tail(leaf_child, ((VtblC6B10 *)src_leaf)->m3(), 0);
                                } else {
                                    menu_tree_link_tail(((VtblC6B10 *)leaf)->m3(), 0, 0);
                                }
                            }
                        } else {
                            leaf = ((VtblC6B10 *)grandchild)->m3();
                            menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((VtblC6B10 *)leaf)->m3()) {
                                menu_tree_link_tail(((VtblC6B10 *)leaf)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    grandchild = ((VtblC6B10 *)child)->m3();
                    menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblC6B10 *)grandchild)->m3()) {
                        leaf = ((VtblC6B10 *)grandchild)->m3();
                        menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((VtblC6B10 *)leaf)->m3()) {
                            menu_tree_link_tail(((VtblC6B10 *)leaf)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            child = ((VtblC6B10 *)screen)->m3();
            menu_tree_compare(0, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((VtblC6B10 *)child)->m3()) {
                grandchild = ((VtblC6B10 *)child)->m3();
                menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((VtblC6B10 *)grandchild)->m3()) {
                    leaf = ((VtblC6B10 *)grandchild)->m3();
                    menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblC6B10 *)leaf)->m3()) {
                        menu_tree_link_tail(((VtblC6B10 *)leaf)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    M2C_FIELD(screen, s8 *, 96) = 0;
    return screen;
}
#pragma cplusplus off
/* Refresh the skirmish-setup top-screen preview: when the screen is enabled and
 * both preview pointers are present, redraw its tilemap, install the palette
 * template selected at +116 and release the temporary reference, then set the
 * phase to 3 (or 0 when a pointer is missing).  Always finishes with the shared
 * achievements top-screen handler.
 * NOTE (same execution): the fill/install/release switch is byte-for-byte the
 * one in skirmish_faction_select_palette_preview (which fills the descriptor via palette_ref_init_from_root); the
 * trailing user_screen_slot_11_deactivate call is shared by the other slot_NN builders. */
void user_skirmish_setup_top_screen_slot_11(void *setupScreen) {
    M2C_UNK palette_ref_drop(void *);
    void palette_ref_set_template(void *, s32, void *);
    void draw_tilemap_anim(void *, s32, s32, s32, s32, s32, s32, s32);
    void palette_ref_init_from_screen(M2C_UNK, s32);
    void user_screen_slot_11_deactivate(void *);
    extern void *g_floor_palette_templates;
    extern void *g_alt_palette_table_a;
    extern void *g_alt_palette_table_b;
    u8 paletteRefFloor[12];
    u8 paletteRefAltA[12];
    u8 paletteRefAltB[12];

    if (M2C_FIELD(setupScreen, u8 *, SKIRMISH_SCREEN_ENABLED) != 0) {
        if (M2C_FIELD(setupScreen, void **, SKIRMISH_PREVIEW_TILEMAP_CTX) != NULL &&
            M2C_FIELD(setupScreen, void **, SKIRMISH_PREVIEW_ENTITY) != NULL) {
            draw_tilemap_anim(M2C_FIELD(setupScreen, void **, SKIRMISH_PREVIEW_TILEMAP_CTX), 0, 96, 128, 32,
                              M2C_FIELD(setupScreen, void **, SKIRMISH_PREVIEW_ENTITY), 0, 0);
            switch (M2C_FIELD(setupScreen, s32 *, SKIRMISH_PREVIEW_PALETTE_OPT)) {
            case 0:
                palette_ref_init_from_screen((M2C_UNK)paletteRefFloor, M2C_FIELD(setupScreen, s32 *, SKIRMISH_PREVIEW_TILEMAP_CTX));
                palette_ref_set_template(*(void **)(paletteRefFloor + 8), SKIRMISH_PREVIEW_TEMPLATE_IDX, &g_floor_palette_templates);
                palette_ref_drop(paletteRefFloor);
                break;
            case 1:
                palette_ref_init_from_screen((M2C_UNK)paletteRefAltA, M2C_FIELD(setupScreen, s32 *, SKIRMISH_PREVIEW_TILEMAP_CTX));
                palette_ref_set_template(*(void **)(paletteRefAltA + 8), SKIRMISH_PREVIEW_TEMPLATE_IDX, &g_alt_palette_table_a);
                palette_ref_drop(paletteRefAltA);
                break;
            case 2:
                palette_ref_init_from_screen((M2C_UNK)paletteRefAltB, M2C_FIELD(setupScreen, s32 *, SKIRMISH_PREVIEW_TILEMAP_CTX));
                palette_ref_set_template(*(void **)(paletteRefAltB + 8), SKIRMISH_PREVIEW_TEMPLATE_IDX, &g_alt_palette_table_b);
                palette_ref_drop(paletteRefAltB);
                break;
            }
            M2C_FIELD(setupScreen, s32 *, SKIRMISH_SCREEN_PHASE) = 3;
        } else {
            M2C_FIELD(setupScreen, s32 *, SKIRMISH_SCREEN_PHASE) = 0;
        }
    }
    user_screen_slot_11_deactivate(setupScreen);
}

void palette_ref_init_from_screen_ctx(M2C_UNK refBlock, s32 screen) {
    M2C_UNK palette_ref_block_init_from_holder(M2C_UNK, s32);

    /* Initialise a 12-byte palette-reference block from the palette holder embedded
     * at +52 of a screen/tilemap context (the context's +8 is the palette object).
     * NOTE (same execution): palette_ref_init and palette_ref_init_from_game_state
     * are the same holder-based wrapper with a different holder offset (76, the
     * sprite manager's). */
    palette_ref_block_init_from_holder(refBlock, screen + SCREEN_PALETTE_HOLDER_OFF);
}

#pragma thumb on
/* Skirmish-setup top screen's slot-08 enter hook: build the screen from its
 * descriptor list. This screen needs no extra widget binding, so the whole hook
 * is the shared user_screen_type_slot_08 build.
 * NOTE (same execution): identical to the build-only form of the other
 * *_top_screen_slot_08 enter hooks; they just continue with their own bindings. */
void user_skirmish_setup_top_screen_slot_08(void) {
    void user_screen_type_slot_08(void);
    user_screen_type_slot_08();
}
/* Activate or deactivate the top screen for the skirmish setup menu.
   Activation saves the splash DISPCNT for later restoration, switches the sub
   engine to BG mode 0 and rewrites the sub DISPCNT BG-mode field to the 2048
   setup value; deactivation resets the skirmish screen, switches the sub engine
   to BG mode 3 and restores the saved DISPCNT. Always returns 1.
   NOTE (same execution): the other user_*_slot_12 hooks share this
   activate/deactivate skeleton, but each calls screen-specific helpers; this
   screen has no byte-identical twin. */
s32 user_skirmish_setup_top_screen_slot_12(M2C_UNK screen, s32 active) {
    void user_skirmish_screen_reset();
    M2C_UNK splash_restore_dispcnt(M2C_UNK);
    M2C_UNK splash_save_dispcnt();
    M2C_UNK gfx_set_sub_bg_mode(M2C_UNK);
    if (active != 0) {
        splash_save_dispcnt();
        gfx_set_sub_bg_mode(0);
        *(s32 *)REG_DISPCNT_SUB = (REG_DISPCNT_SUB >> 15) | (*(s32 *)REG_DISPCNT_SUB & DISPCNT_BG_MODE_CLEAR_MASK);
    } else {
        user_skirmish_screen_reset();
        gfx_set_sub_bg_mode(3);
        splash_restore_dispcnt(screen);
    }
    return 1;
}

s32 user_skirmish_setup_top_screen_slot_04(void *screen) {
    s32 user_achievements_top_screen_slot_04(void *);

    /* Veto the readiness gate while the skirmish-setup screen is enabled and in
     * phase 1 or 2 (graphics bound / minimap ready, before the preview is
     * released); otherwise forward to the achievements top-screen readiness
     * gate. SAME EXECUTION: the two-flag-then-forward slot_04 shape is shared
     * with user_customize_army_slot_04, user_store_mini_figs_slot_04 and the
     * other user_*_slot_04 hooks. */
    if ((M2C_FIELD(screen, u8 *, SKIRMISH_SCREEN_ENABLED) != 0) &&
        ((u32)(M2C_FIELD(screen, s32 *, SKIRMISH_SCREEN_PHASE) - 1) <= 1U)) {
        return 0;
    }
    return user_achievements_top_screen_slot_04(screen);
}

/* Tear down a user-skirmish top screen: release the cached message-window
 * effect and empty its slot, clear the cached HUD menu row and message id, and
 * drop an enabled phase-3 screen back to phase 0. SAME EXECUTION: the field-60
 * release-then-null idiom also appears in user_map_tab_screen_close and
 * user_combo_widget_slot_00; the row clear is shared with the other teardowns. */
void user_skirmish_screen_reset(void *screen) {
    M2C_UNK menu_clear_row_if_visible(s32, M2C_UNK, M2C_UNK);
    extern s32 g_game_state_root;
    void **window;
    void (**destroyVtable)(void *);

    window = M2C_FIELD(screen, void ***, SKIRMISH_SCREEN_WINDOW);
    if (window != NULL) {
        if (window != NULL) {
            destroyVtable = (void (**)(void *))*window;
            destroyVtable[1](window);
        }
        M2C_FIELD(screen, void ***, SKIRMISH_SCREEN_WINDOW) = NULL;
    }
    if (M2C_FIELD(screen, s32 *, SKIRMISH_SCREEN_TEXT_ID) != 0) {
        menu_clear_row_if_visible(g_game_state_root, SKIRMISH_SCREEN_HUD_MESSAGE_ID, 1);
        M2C_FIELD(screen, s32 *, SKIRMISH_SCREEN_TEXT_ID) = 0;
    }
    if (M2C_FIELD(screen, u8 *, SKIRMISH_SCREEN_ENABLED) != 0 && M2C_FIELD(screen, s32 *, SKIRMISH_SCREEN_PHASE) == 3) {
        M2C_FIELD(screen, s32 *, SKIRMISH_SCREEN_PHASE) = 0;
    }
}
