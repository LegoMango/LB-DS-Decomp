/* 26 functions from 0x020C2F48 to 0x020C3DA8 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
struct Node_020c2f48 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual Node_020c2f48 *next();
};
#pragma cplusplus off

#pragma thumb on

#pragma cplusplus on
extern "C" void *func_020c2f48(int kind, void *menu) {
    /* Gets or builds the cached reward menu effect (cache slot 68, type 49),
     * then compares and links up to four levels of the effect's node chain
     * against the menu's node chain. Same execution as rewards_slideshow_setup,
     * get_or_create_dialog_screen, get_or_create_item19_screen and get_or_create_units_tab_screen. */
    void *effect_alloc(int, void *, int);
    void *reward_menu_effect_init(void *);
    void menu_tree_compare(void *, void *, int, int);
    void menu_tree_link_tail(void *, void *, int);
    extern u8 data_02157ebc[];
    extern u32 data_0214d3ec;
    void *menuNode1, *menuNode2, *menuNode3, *fxNode1, *fxNode2, *fxNode3, *fxNode4, *effect;
    effect = M2C_FIELD(data_02157ebc, void **, 68);
    if (!effect) {
        effect = effect_alloc(76, &data_0214d3ec, 40);
        if (effect)
            effect = reward_menu_effect_init(effect);
    }
    menu_tree_compare(menu, effect, M2C_FIELD(effect, u8 *, 16) == 0, 0);
    if (((Node_020c2f48 *)effect)->next()) {
        if (menu) {
            menuNode1 = ((Node_020c2f48 *)menu)->next();
            fxNode1 = ((Node_020c2f48 *)effect)->next();
            menu_tree_compare(menuNode1, fxNode1, M2C_FIELD(fxNode1, u8 *, 16) == 0, 0);
            if (((Node_020c2f48 *)fxNode1)->next()) {
                if (menuNode1) {
                    menuNode2 = ((Node_020c2f48 *)menuNode1)->next();
                    fxNode2 = ((Node_020c2f48 *)fxNode1)->next();
                    menu_tree_compare(menuNode2, fxNode2, M2C_FIELD(fxNode2, u8 *, 16) == 0, 0);
                    if (((Node_020c2f48 *)fxNode2)->next()) {
                        if (menuNode2) {
                            menuNode3 = ((Node_020c2f48 *)menuNode2)->next();
                            fxNode3 = ((Node_020c2f48 *)fxNode2)->next();
                            menu_tree_compare(menuNode3, fxNode3, M2C_FIELD(fxNode3, u8 *, 16) == 0, 0);
                            if (((Node_020c2f48 *)fxNode3)->next()) {
                                if (menuNode3) {
                                    fxNode4 = ((Node_020c2f48 *)fxNode3)->next();
                                    menu_tree_link_tail(fxNode4, ((Node_020c2f48 *)menuNode3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((Node_020c2f48 *)fxNode3)->next(), 0, 0);
                                }
                            }
                        } else {
                            fxNode3 = ((Node_020c2f48 *)fxNode2)->next();
                            menu_tree_compare(0, fxNode3, M2C_FIELD(fxNode3, u8 *, 16) == 0, 0);
                            if (((Node_020c2f48 *)fxNode3)->next()) {
                                menu_tree_link_tail(((Node_020c2f48 *)fxNode3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    fxNode2 = ((Node_020c2f48 *)fxNode1)->next();
                    menu_tree_compare(0, fxNode2, M2C_FIELD(fxNode2, u8 *, 16) == 0, 0);
                    if (((Node_020c2f48 *)fxNode2)->next()) {
                        fxNode3 = ((Node_020c2f48 *)fxNode2)->next();
                        menu_tree_compare(0, fxNode3, M2C_FIELD(fxNode3, u8 *, 16) == 0, 0);
                        if (((Node_020c2f48 *)fxNode3)->next()) {
                            menu_tree_link_tail(((Node_020c2f48 *)fxNode3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            fxNode1 = ((Node_020c2f48 *)effect)->next();
            menu_tree_compare(0, fxNode1, M2C_FIELD(fxNode1, u8 *, 16) == 0, 0);
            if (((Node_020c2f48 *)fxNode1)->next()) {
                fxNode2 = ((Node_020c2f48 *)fxNode1)->next();
                menu_tree_compare(0, fxNode2, M2C_FIELD(fxNode2, u8 *, 16) == 0, 0);
                if (((Node_020c2f48 *)fxNode2)->next()) {
                    fxNode3 = ((Node_020c2f48 *)fxNode2)->next();
                    menu_tree_compare(0, fxNode3, M2C_FIELD(fxNode3, u8 *, 16) == 0, 0);
                    if (((Node_020c2f48 *)fxNode3)->next()) {
                        menu_tree_link_tail(((Node_020c2f48 *)fxNode3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    M2C_FIELD(effect, s8 *, 72) = kind;
    return effect;
}
#pragma cplusplus off
/*
 * Writes the reward-screen (188) or item-19-screen (189) detail state into the
 * cached detail window's text id and flags that window for refresh, according
 * to the sub-screen's key-binding mode. No other function has the same execution.
 */
void rewards_detail_apply_highlight_state(u8 *detail) {
    if (detail[REWARDS_SCREEN_KEY_BINDING_MODE] != 0) {
        void **p = *(void ***)(detail + REWARDS_SCREEN_DETAIL_NODE);
        *(s16 *)((u8 *)p[1] + WINDOW_TEXT_ID) = REWARDS_DETAIL_STATE_REWARD;
        if (p[1] != NULL) {
            *(u8 *)p[1] |= WINDOW_FLAG_REFRESH;
        }
    } else {
        void **p = *(void ***)(detail + REWARDS_SCREEN_DETAIL_NODE);
        *(s16 *)((u8 *)p[1] + WINDOW_TEXT_ID) = REWARDS_DETAIL_STATE_ITEM19;
        if (p[1] != NULL) {
            *(u8 *)p[1] |= WINDOW_FLAG_REFRESH;
        }
    }
}

void user_red_brick_reward_slot_08(void *view) {
    M2C_UNK user_screen_type_slot_08(void);
    u32 index;
    s32 entryOffset;
    u16 widgetId;
    void *node;
    void *widget;
    u32 count;

    /* Build the red-brick reward screen's widgets, then walk the view's shared
     * menu-node list and cache the text-widget node at +60 and the detail node
     * at +68. NOTE (same execution): byte-identical walk-and-wire skeleton to
     * user_achievements_top_screen_slot_08, user_splash_screen_slot_08 and the
     * other *_slot_08 enter hooks; only the two widget ids and fields differ. */
    user_screen_type_slot_08();
    index = 0;
    count = M2C_FIELD(M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST), u8 *, MENU_LIST_COUNT);
    if (count <= index)
        return;
    entryOffset = 0;
    do {
        node = M2C_FIELD((M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST) + entryOffset), void **, MENU_LIST_ENTRIES);
        widget = M2C_FIELD(node, void **, WIDGET_PTR);
        if (widget != NULL)
            widgetId = M2C_FIELD(widget, u16 *, WIDGET_ID);
        else
            widgetId = WIDGET_ID_NONE;
        if (widgetId != WIDGET_ID_NONE) {
            switch (widgetId) {
            case RED_BRICK_REWARD_TEXT_WIDGET_ID:
                M2C_FIELD(view, void **, REWARDS_SCREEN_TEXT_WIDGET) = node;
                break;
            case RED_BRICK_REWARD_DETAIL_WIDGET_ID:
                M2C_FIELD(view, void **, REWARDS_SCREEN_DETAIL_NODE) = node;
                break;
            }
        }
        index += 1;
        entryOffset += 4;
    } while (index < (u32)M2C_FIELD(M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST), u8 *, MENU_LIST_COUNT));
}

/* Sets the selected catalog item's detail text: key-binding message id for the
 * reward screen, or an "owned/total" ratio for the item-19 screen, then applies
 * the matching highlight state.
 * NOTE (same execution): no byte-for-byte twin of this helper is known; the
 * kind-7 and kind-9 arms of rewards_slideshow_refresh_screen and the matching
 * cases of func_020c3884 call it with the two modes. */
void rewards_item_detail_set_text(void *detail, u8 keyBindingMode, void *item) {
    u32 get_owned_character_item_count();
    u32 get_total_character_item_count();
    void *get_item_key_binding(void *);
    void rewards_detail_apply_highlight_state(u8 *);
    M2C_UNK set_widget_text_id(void *, s32);
    M2C_UNK set_widget_text(void *, void *);
    M2C_UNK text_format(void *, M2C_UNK *, u32, u32);
    extern M2C_UNK fmt_item_count_ratio;
    s32 countText[2];
    u32 ownedCount;
    void *binding;
    void *textWidget;

    M2C_FIELD(detail, u8 *, REWARDS_SCREEN_KEY_BINDING_MODE) = keyBindingMode;
    if (M2C_FIELD(detail, u8 *, REWARDS_SCREEN_KEY_BINDING_MODE) != 0) {
        binding = get_item_key_binding(item);
        textWidget = M2C_FIELD(detail, void **, REWARDS_SCREEN_TEXT_WIDGET);
        if (textWidget != NULL) {
            set_widget_text_id(textWidget, M2C_FIELD(binding, s32 *, KEY_BINDING_MSG_ID));
        }
    } else {
        textWidget = M2C_FIELD(detail, void **, REWARDS_SCREEN_TEXT_WIDGET);
        if (textWidget != NULL) {
            ownedCount = get_owned_character_item_count();
            text_format(countText, &fmt_item_count_ratio, ownedCount, get_total_character_item_count());
            set_widget_text(M2C_FIELD(detail, void **, REWARDS_SCREEN_TEXT_WIDGET), countText);
        }
    }
    rewards_detail_apply_highlight_state(detail);
}

struct S_020c37f0_1c {
    u8 b0 : 1;
};

/* Red-brick reward vtable slot 12: on activation, refresh the detail window's
 * highlight state from the view's key-binding mode; on deactivation, clear the
 * reward menu row in g_game_state_root without releasing its effect.
 * NOTE (same execution): the activate/deactivate skeleton is shared with
 * user_campaign_setup_slot_12, user_multiplayer_menu_slot_12 and
 * user_objectives_screen_slot_12; they refresh different UIs and clear different
 * rows, so none is byte-identical. */
s32 user_red_brick_reward_slot_12(M2C_UNK screen, s32 active) {
    M2C_UNK menu_clear_row_if_visible(s32, M2C_UNK, M2C_UNK);
    void rewards_detail_apply_highlight_state(u8 *);
    extern s32 g_game_state_root;
    if (active != 0) {
        rewards_detail_apply_highlight_state((u8 *)screen);
    } else {
        menu_clear_row_if_visible(g_game_state_root, RED_BRICK_REWARD_MENU_ROW, 0);
    }
    return 1;
}

/* Vtable slot-01 destructor for the red-brick reward menu item: run the shared
 * item-object teardown, then free the item's effect block and return it.
 * NOTE (same execution): byte-identical to user_rewards_slideshow_slot_01,
 * user_units_tab_slot_01, user_score_tab_slot_01 and user_pause_menu_top_screen_slot_01. */
s32 user_red_brick_reward_slot_01(s32 item) {
    M2C_UNK item_object_base_cleanup();
    M2C_UNK effect_free(s32);
    item_object_base_cleanup();
    effect_free(item);
    return item;
}

s32 user_red_brick_reward_slot_00(s32 arg0) {
    M2C_UNK item_object_base_cleanup();
    item_object_base_cleanup();
    return arg0;
}

void *rewards_slideshow_effect_init(void *effect) {
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_rewards_slideshow_vtable;
    extern M2C_UNK rewards_slideshow_node_action;

    /* Initialise the cached rewards-slideshow effect: base-initialise it as an item
     * object, install its 13-slot vtable, clear the cached sub-screen and title text
     * widget, and link the node activation callback. */
    item_object_base_init(effect, REWARDS_SLIDESHOW_EFFECT_CLASS, REWARDS_SLIDESHOW_EFFECT_KIND);
    M2C_FIELD(effect, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_rewards_slideshow_vtable;
    M2C_FIELD(effect, s32 *, REWARDS_SLIDESHOW_SCREEN) = 0;
    M2C_FIELD(effect, s32 *, REWARDS_SLIDESHOW_TEXT_WIDGET) = 0;
    M2C_FIELD(effect, M2C_UNK **, ITEM_EVT_CALLBACK) = &rewards_slideshow_node_action;
    return effect;
}

s32 user_rewards_slideshow_slot_00(s32 itemObject) {
    M2C_UNK item_object_base_cleanup();
    /* Non-deleting destructor (vtable slot 00) of the rewards slideshow item object:
     * run the shared item-object base cleanup, then return the object unchanged.
     * NOTE (same execution): byte-identical 12-byte body to user_achievements_top_screen_slot_00
     * and user_campaign_briefing_item_dtor; the same clear-then-return-arg shape recurs
     * across the user_*_slot_00 destructors.
     * The no-arg call passes itemObject through in r0. */
    item_object_base_cleanup();
    return itemObject;
}

/* Vtable slot-01 destructor for the rewards-slideshow menu item: run the shared
 * item-object teardown, then free the item's effect block and return it.
 * NOTE (same execution): user_lego_store_top_slot_01, user_units_tab_slot_01,
 * user_score_tab_slot_01 and user_pause_menu_top_screen_slot_01 are byte-identical. */
s32 user_rewards_slideshow_slot_01(s32 item) {
    M2C_UNK item_object_base_cleanup();
    M2C_UNK effect_free(s32);
    item_object_base_cleanup();
    effect_free(item);
    return item;
}

/* Vtable slot 06 of the rewards-slideshow screen: loads the
 * "UI\FE\RewardsSlideshow.bin" title into a temporary TextBuffer, installs it on
 * the item object as its text effect and frees the temporary buffer.
 * NOTE (same execution): byte-identical load/install/free sequence to
 * user_profile_select_slot_06, user_cheat_keyboard_screen_slot_06 and
 * user_score_screen_slot_06; only the path differs. */
void user_rewards_slideshow_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_rewards_slideshow_text_path;
    TextBuffer titleText;

    text_load_from_string((M2C_UNK *)&titleText, &g_rewards_slideshow_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

#pragma cplusplus on
/* Gets or builds the cached rewards-slideshow effect (cache slot 76), advances
 * its state machine, then compares and links up to four levels of the effect's
 * node chain against the menu's node chain. Same execution as func_020c2f48,
 * get_or_create_dialog_screen, get_or_create_item19_screen and get_or_create_units_tab_screen. */
extern "C" void *rewards_slideshow_setup(int kind, void *menu) {
    void *effect_alloc(int, void *, int);
    void *rewards_slideshow_effect_init(void *);
    void menu_tree_compare(void *, void *, int, int);
    void func_020c35dc(void *);
    void menu_tree_link_tail(void *, void *, int);
    extern u8 data_02157ebc[];
    extern u32 data_0214d480;
    void *menuNode1, *menuNode2, *menuNode3, *fxNode1, *fxNode2, *fxNode3, *fxNode4, *effect;
    effect = M2C_FIELD(data_02157ebc, void **, 76);
    if (!effect) {
        effect = effect_alloc(80, &data_0214d480, 56);
        if (effect)
            effect = rewards_slideshow_effect_init(effect);
    }
    M2C_FIELD(effect, s32 *, 64) = 0;
    M2C_FIELD(effect, s8 *, 76) = kind;
    M2C_FIELD(effect, s32 *, 60) = 0;
    func_020c35dc(effect);
    menu_tree_compare(menu, effect, M2C_FIELD(effect, u8 *, 16) == 0, 0);
    if (((Node_020c2f48 *)effect)->next()) {
        if (menu) {
            menuNode1 = ((Node_020c2f48 *)menu)->next();
            fxNode1 = ((Node_020c2f48 *)effect)->next();
            menu_tree_compare(menuNode1, fxNode1, M2C_FIELD(fxNode1, u8 *, 16) == 0, 0);
            if (((Node_020c2f48 *)fxNode1)->next()) {
                if (menuNode1) {
                    menuNode2 = ((Node_020c2f48 *)menuNode1)->next();
                    fxNode2 = ((Node_020c2f48 *)fxNode1)->next();
                    menu_tree_compare(menuNode2, fxNode2, M2C_FIELD(fxNode2, u8 *, 16) == 0, 0);
                    if (((Node_020c2f48 *)fxNode2)->next()) {
                        if (menuNode2) {
                            menuNode3 = ((Node_020c2f48 *)menuNode2)->next();
                            fxNode3 = ((Node_020c2f48 *)fxNode2)->next();
                            menu_tree_compare(menuNode3, fxNode3, M2C_FIELD(fxNode3, u8 *, 16) == 0, 0);
                            if (((Node_020c2f48 *)fxNode3)->next()) {
                                if (menuNode3) {
                                    fxNode4 = ((Node_020c2f48 *)fxNode3)->next();
                                    menu_tree_link_tail(fxNode4, ((Node_020c2f48 *)menuNode3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((Node_020c2f48 *)fxNode3)->next(), 0, 0);
                                }
                            }
                        } else {
                            fxNode3 = ((Node_020c2f48 *)fxNode2)->next();
                            menu_tree_compare(0, fxNode3, M2C_FIELD(fxNode3, u8 *, 16) == 0, 0);
                            if (((Node_020c2f48 *)fxNode3)->next()) {
                                menu_tree_link_tail(((Node_020c2f48 *)fxNode3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    fxNode2 = ((Node_020c2f48 *)fxNode1)->next();
                    menu_tree_compare(0, fxNode2, M2C_FIELD(fxNode2, u8 *, 16) == 0, 0);
                    if (((Node_020c2f48 *)fxNode2)->next()) {
                        fxNode3 = ((Node_020c2f48 *)fxNode2)->next();
                        menu_tree_compare(0, fxNode3, M2C_FIELD(fxNode3, u8 *, 16) == 0, 0);
                        if (((Node_020c2f48 *)fxNode3)->next()) {
                            menu_tree_link_tail(((Node_020c2f48 *)fxNode3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            fxNode1 = ((Node_020c2f48 *)effect)->next();
            menu_tree_compare(0, fxNode1, M2C_FIELD(fxNode1, u8 *, 16) == 0, 0);
            if (((Node_020c2f48 *)fxNode1)->next()) {
                fxNode2 = ((Node_020c2f48 *)fxNode1)->next();
                menu_tree_compare(0, fxNode2, M2C_FIELD(fxNode2, u8 *, 16) == 0, 0);
                if (((Node_020c2f48 *)fxNode2)->next()) {
                    fxNode3 = ((Node_020c2f48 *)fxNode2)->next();
                    menu_tree_compare(0, fxNode3, M2C_FIELD(fxNode3, u8 *, 16) == 0, 0);
                    if (((Node_020c2f48 *)fxNode3)->next()) {
                        menu_tree_link_tail(((Node_020c2f48 *)fxNode3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    return effect;
}
#pragma cplusplus off

/* Same execution as the original; only instruction scheduling/register order in one block differs. */
void func_020c35dc(void *arg0) {
    void rewards_slideshow_set_achievements_screen(void *);
    s32 func_020c37f0(void *);
    M2C_UNK func_020c36e8(void *, s32);
    M2C_UNK func_020c397c(M2C_UNK);
    s32 get_skirmish_store_item();
    s32 func_020a709c();
    extern M2C_UNK data_021571a4;
    void *obj = arg0;

    switch (M2C_FIELD(obj, s32 *, 60)) {
    case 0:
        if (M2C_FIELD(&data_021571a4, u32 *, 32) != 0) {
            M2C_FIELD(obj, u32 *, 60) = 1;
            M2C_FIELD(obj, s32 *, 72) = 0;
            rewards_slideshow_set_achievements_screen(arg0);
            return;
        }
        if (M2C_FIELD(&data_021571a4, u32 *, 56) != 0) {
            M2C_FIELD(obj, u32 *, 60) = 2;
            M2C_FIELD(obj, s32 *, 72) = 0;
            func_020c36e8(obj, get_skirmish_store_item());
            return;
        }
        if (func_020a709c() != 0) {
            M2C_FIELD(obj, u32 *, 60) = 3;
            M2C_FIELD(obj, s32 *, 72) = 0;
            func_020c37f0(obj);
            return;
        }
        func_020c397c(obj);
        return;
    case 1:
        M2C_FIELD(obj, s32 *, 72) = M2C_FIELD(obj, s32 *, 72) + 1;
        if (M2C_FIELD(obj, s32 *, 72) < M2C_FIELD(&data_021571a4, u32 *, 32)) {
            rewards_slideshow_set_achievements_screen(arg0);
            return;
        }
        M2C_FIELD(obj, s32 *, 72) = -1;
        M2C_FIELD(obj, u32 *, 60) = 2;
    case 2:
        M2C_FIELD(obj, s32 *, 72) = M2C_FIELD(obj, s32 *, 72) + 1;
        if (M2C_FIELD(&data_021571a4, u32 *, 56) > M2C_FIELD(obj, s32 *, 72)) {
            func_020c36e8(obj, get_skirmish_store_item());
            return;
        }
        M2C_FIELD(obj, u32 *, 60) = 3;
        M2C_FIELD(obj, s32 *, 72) = -1;
    case 3:
        M2C_FIELD(obj, s32 *, 72) = M2C_FIELD(obj, s32 *, 72) + 1;
        if (M2C_FIELD(obj, s32 *, 72) < func_020a709c()) {
            func_020c37f0(obj);
            return;
        }
        M2C_FIELD(obj, u32 *, 60) = 0;
        break;
    }
}

void rewards_slideshow_set_achievements_screen(void *slideshow) {
    void *get_or_create_achievements_cursor(M2C_UNK);
    M2C_UNK menu_tree_transfer_request_checked(void *, M2C_UNK);
    M2C_UNK screenExpanded;
    M2C_UNK slideshowExpanded;
    void *screen;

    /* Achievements-tab handler for the rewards slideshow: lazily install the cached
     * achievements screen, otherwise refresh both its menu tree and the slideshow's.
     * NOTE (same execution): rewards_slideshow_set_reward_screen and
     * rewards_slideshow_set_units_screen share the collapsed-flag test followed by
     * menu_tree_transfer_request_checked, but install different screens; there is no
     * byte-identical whole-function twin. */
    screen = M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_SCREEN);
    if (screen == NULL) {
        M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_SCREEN) = get_or_create_achievements_cursor(0);
        return;
    }
    if (M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0) {
        screenExpanded = 1;
    } else {
        screenExpanded = 0;
    }
    menu_tree_transfer_request_checked(screen, screenExpanded);
    if (M2C_FIELD(slideshow, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0) {
        slideshowExpanded = 1;
    } else {
        slideshowExpanded = 0;
    }
    menu_tree_transfer_request_checked(slideshow, slideshowExpanded);
}

void rewards_slideshow_set_reward_screen(void *slideshow, s32 item) {
    /* State-2 step of the rewards slideshow: read the current catalog item's kind
     * and, when it calls for a different view, swap the sub-screen cached on the
     * slideshow effect and refresh both menu trees. Each kind maps to one of the
     * reward/item screens; unhandled kinds keep the current screen. NOTE: no other
     * function shares this exact execution — the sibling state handlers
     * rewards_slideshow_set_achievements_screen and rewards_slideshow_set_units_screen only share the refresh tail. */
    void *func_020c2f48(s32, void *);
    void *get_or_create_user_store_profile_card(void *);
    void *get_or_create_item59_screen(void *);
    s32 menu_tree_transfer_request_checked(void *, s32);
    u32 oldKind;
    s32 hadScreen;
    void *screen;
    void *oldDetail;
    void *newDetail;
    void *detail;
    s32 detailKind;
    screen = M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_SCREEN);
    if (screen)
        hadScreen = 1;
    else
        hadScreen = 0;
    oldKind = REWARDS_SCREEN_KIND_NONE;
    if (screen) {
        oldDetail = M2C_FIELD(screen, void **, ITEM_VIEW_NODE_DETAIL);
        if (oldDetail)
            oldKind = M2C_FIELD(oldDetail, u8 *, ITEM_VIEW_DETAIL_KIND);
        oldKind = (u16)oldKind;
    }
    switch (M2C_FIELD(M2C_FIELD(item, void **, CATALOG_ITEM_INFO), u8 *, CATALOG_ITEM_KIND)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 8:
    case 10:
        break;
    case REWARDS_KIND_REWARD:
        if (screen) {
            detail = M2C_FIELD(screen, void **, ITEM_VIEW_NODE_DETAIL);
            if (detail)
                detailKind = M2C_FIELD(detail, u8 *, ITEM_VIEW_DETAIL_KIND);
            else
                detailKind = REWARDS_SCREEN_KIND_NONE;
            if (detailKind == REWARDS_SCREEN_TYPE_REWARD)
                break;
        }
        M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_SCREEN) = func_020c2f48(1, screen);
        break;
    case REWARDS_KIND_ITEM47:
        if (screen) {
            detail = M2C_FIELD(screen, void **, ITEM_VIEW_NODE_DETAIL);
            if (detail)
                detailKind = M2C_FIELD(detail, u8 *, ITEM_VIEW_DETAIL_KIND);
            else
                detailKind = REWARDS_SCREEN_KIND_NONE;
            if (detailKind == REWARDS_SCREEN_TYPE_ITEM47)
                break;
        }
        M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_SCREEN) = get_or_create_user_store_profile_card(screen);
        break;
    case REWARDS_KIND_ITEM59:
        if (screen) {
            detail = M2C_FIELD(screen, void **, ITEM_VIEW_NODE_DETAIL);
            if (detail)
                detailKind = M2C_FIELD(detail, u8 *, ITEM_VIEW_DETAIL_KIND);
            else
                detailKind = REWARDS_SCREEN_KIND_NONE;
            if (detailKind == REWARDS_SCREEN_TYPE_ITEM59)
                break;
        }
        M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_SCREEN) = get_or_create_item59_screen(screen);
        break;
    case REWARDS_KIND_ITEM19:
        if (screen) {
            detail = M2C_FIELD(screen, void **, ITEM_VIEW_NODE_DETAIL);
            if (detail)
                detailKind = M2C_FIELD(detail, u8 *, ITEM_VIEW_DETAIL_KIND);
            else
                detailKind = REWARDS_SCREEN_KIND_NONE;
            if (detailKind == REWARDS_SCREEN_TYPE_ITEM19)
                break;
        }
        M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_SCREEN) = func_020c2f48(0, screen);
        break;
    }
    if (hadScreen) {
        screen = M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_SCREEN);
        if (screen) {
            newDetail = M2C_FIELD(screen, void **, ITEM_VIEW_NODE_DETAIL);
            if (newDetail)
                detailKind = M2C_FIELD(newDetail, u8 *, ITEM_VIEW_DETAIL_KIND);
            else
                detailKind = REWARDS_SCREEN_KIND_NONE;
            if (oldKind == detailKind)
                menu_tree_transfer_request_checked(screen, M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0);
        }
        menu_tree_transfer_request_checked(slideshow, M2C_FIELD(slideshow, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0);
    }
}

void rewards_slideshow_set_units_screen(void *slideshow) {
    u32 get_active_sim_unit_slot(s32);
    void *get_or_create_item19_screen();
    s32 menu_tree_refresh_node(void *, s32);
    s32 set_widget_text_id(void *, s32);
    void *screen;
    void *detail;
    u8 detailKind;
    s32 textId;
    /* Units-tab handler for the rewards slideshow: when the cached sub-screen is
     * the item-19 screen, show the active sim unit's title text in the slideshow's
     * text widget; otherwise install that screen and refresh the menu tree when
     * its detail node is flagged.  The get/create-item19-screen step and the
     * menu_tree_refresh_node tail are the same execution as in
     * rewards_slideshow_set_reward_screen and rewards_slideshow_set_achievements_screen (the achievements
     * sibling); the whole handler has no byte-for-byte twin. */
    screen = M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_SCREEN);
    if (screen != NULL) {
        detail = M2C_FIELD(screen, void **, ITEM_VIEW_NODE_DETAIL);
        if (detail != NULL)
            detailKind = M2C_FIELD(detail, u8 *, ITEM_VIEW_DETAIL_KIND);
        else
            detailKind = REWARDS_SCREEN_KIND_NONE;
        if (detailKind == REWARDS_SCREEN_TYPE_ITEM19)
            goto set_units_text;
    }
    M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_SCREEN) = get_or_create_item19_screen(screen);
    if (M2C_FIELD(slideshow, void **, ITEM_VIEW_NODE_DETAIL) != NULL) {
        if (((u32)(*(u8 *)*(void *volatile *)((u8 *)slideshow + ITEM_VIEW_NODE_DETAIL) << 31) >> 31) != 0) {
            s32 refresh = (M2C_FIELD(slideshow, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
            menu_tree_refresh_node(slideshow, refresh);
            return;
        }
    }
    return;
set_units_text:
    if (M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_TEXT_WIDGET) == NULL)
        return;
    textId = TEXT_ID_NONE;
    switch (get_active_sim_unit_slot(M2C_FIELD(slideshow, s32 *, REWARDS_SLIDESHOW_INDEX))) {
    case 1:
        textId = REWARDS_UNITS_TEXT_SLOT_1;
        break;
    case 2:
        textId = REWARDS_UNITS_TEXT_SLOT_2;
        break;
    case 3:
        textId = REWARDS_UNITS_TEXT_SLOT_3;
        break;
    case 4:
        textId = REWARDS_UNITS_TEXT_SLOT_4;
        break;
    case 5:
        textId = REWARDS_UNITS_TEXT_SLOT_5;
        break;
    case 0:
        break;
    }
    if (textId == TEXT_ID_NONE)
        return;
    set_widget_text_id(M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_TEXT_WIDGET), textId);
}

#pragma thumb on
/* Refreshes the active rewards-slideshow tab each frame: the achievements tab
 * updates its widgets, the item tab fills in the selected catalog item's detail
 * text (by kind), and the units tab delegates to the units-screen handler. The
 * kind-7 and kind-9 arms share the same widget/text-id execution apart from the
 * flag and text id; no byte-for-byte twin of this whole dispatcher is known. */
void rewards_slideshow_refresh_screen(void *slideshow) {
    void *get_skirmish_achievement_item(s32);
    s32 get_skirmish_store_item();
    M2C_UNK set_panel_text_from_overlay_item(s32, s32);
    M2C_UNK set_widget_text_id(void *, s32);
    void rewards_item_detail_set_text(void *, u8, void *);
    void profile_card_set_background(void *, void *, s32, s32, s32);
    void text_init(void *);
    void *get_item_catalog_id(void *);
    void message_text_load_id(void *, void *);
    void *find_mission_base_for_item(void *);
    void ui_screen_stage_pending_name(void *, void *, s32);
    s32 text_free(s32 *);
    s32 descText[3];
    void *item;
    void *detailItem;
    switch (*(s32 *)((u8 *)slideshow + REWARDS_SLIDESHOW_STATE)) {
    case REWARDS_STATE_ACHIEVEMENTS:
        item = get_skirmish_achievement_item(M2C_FIELD(slideshow, s32 *, REWARDS_SLIDESHOW_INDEX));
        set_panel_text_from_overlay_item(M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_SCREEN), M2C_FIELD(item, s32 *, 4));
        set_widget_text_id(M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_TEXT_WIDGET), REWARDS_TEXT_ACHIEVEMENTS);
        return;
    case REWARDS_STATE_ITEMS:
        item = (void *)get_skirmish_store_item(M2C_FIELD(slideshow, s32 *, REWARDS_SLIDESHOW_INDEX));
        switch (M2C_FIELD(M2C_FIELD(item, void **, CATALOG_ITEM_INFO), u8 *, CATALOG_ITEM_KIND)) {
        case REWARDS_KIND_REWARD:
            set_widget_text_id(M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_TEXT_WIDGET), REWARDS_TEXT_ITEM);
            rewards_item_detail_set_text(M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_SCREEN), 1, item);
            return;
        case REWARDS_KIND_ITEM47:
            set_widget_text_id(M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_TEXT_WIDGET), REWARDS_TEXT_ITEM);
            profile_card_set_background(M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_SCREEN), item, 0, 0, 1);
            return;
        case REWARDS_KIND_ITEM59:
            set_widget_text_id(M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_TEXT_WIDGET), REWARDS_TEXT_ITEM);
            text_init(descText);
            message_text_load_id(descText, get_item_catalog_id(item));
            detailItem = find_mission_base_for_item(item);
            ui_screen_stage_pending_name(M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_SCREEN), descText, M2C_FIELD(detailItem, s32 *, 352));
            text_free(descText);
            return;
        case REWARDS_KIND_ITEM19:
            set_widget_text_id(M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_TEXT_WIDGET), REWARDS_TEXT_ITEM19);
            rewards_item_detail_set_text(M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_SCREEN), 0, item);
            return;
        }
        break;
    case REWARDS_STATE_UNITS:
        rewards_slideshow_set_units_screen(slideshow);
        return;
    }
}

#pragma cplusplus on
extern "C" s32 rewards_chain_setup(s32 self) {
    /* Default reward-slideshow state action: advances the state machine, then either appends text or
     * links up to four levels of the node chain (reusing cached g_item_objects slot or a fresh node).
     * Same execution as multiplayer_menu_rebuild_chain, equipment_menu_rebuild_chain, score_menu_rebuild_chain and user_create_new_profile_menu_rebuild_chain: the four-level
     * {next, menu_tree_compare, next} walk and menu_tree_link_reverse tail are identical; only the setup
     * preamble (state dispatch, text check, reset_skirmish_state) and the trailing event id (2) differ. */
    void *node;
    void func_020c35dc(void *);
    s32 GetTextBuffer();
    s32 idle_line_text_effect_create();
    void AddText(s32, s32);
    void reset_skirmish_state();
    void *get_or_create_main_menu_screen(int);
    void menu_tree_compare(void *, void *, int, int);
    void menu_tree_link_reverse(void *, void *, int);
    s32 get_hud_context();
    void hud_set_effect_state_for_ui_state(s32, int);
    extern u8 g_item_objects[];
    void *obj;
    s32 cond;
    s32 idx;

    obj = (void *)self;
    func_020c35dc(obj);
    if (*(s32 *)((u8 *)obj + 60) != 0)
        goto done;
    if (*(u8 *)((u8 *)obj + 76)) {
        s32 textBuf = GetTextBuffer();
        AddText(textBuf, idle_line_text_effect_create());
        goto done;
    }
    reset_skirmish_state();
    idx = *(s32 *)((u8 *)obj + 24);
    if (idx < 98) {
        node = ((void **)g_item_objects)[idx];
    } else {
        node = NULL;
    }
    if (node == NULL) {
        node = get_or_create_main_menu_screen(0);
    }
    cond = (*(u8 *)((u8 *)obj + 16) == 0) ? 1 : 0;
    menu_tree_compare(obj, node, cond, 1);
    if (((Node_020c2f48 *)obj)->next() == 0) {
        goto done;
    }
    if (node == NULL) {
        goto walk_three;
    }
    node = ((Node_020c2f48 *)node)->next();
    obj = ((Node_020c2f48 *)obj)->next();
    cond = (*(u8 *)((u8 *)obj + 16) == 0) ? 1 : 0;
    menu_tree_compare(obj, node, cond, 1);
    if (((Node_020c2f48 *)obj)->next() == 0) {
        goto done;
    }
    if (node == NULL) {
        goto walk_two;
    }
    node = ((Node_020c2f48 *)node)->next();
    obj = ((Node_020c2f48 *)obj)->next();
    cond = (*(u8 *)((u8 *)obj + 16) == 0) ? 1 : 0;
    menu_tree_compare(obj, node, cond, 1);
    if (((Node_020c2f48 *)obj)->next() == 0) {
        goto done;
    }
    if (node == NULL) {
        goto walk_one;
    }
    node = ((Node_020c2f48 *)node)->next();
    obj = ((Node_020c2f48 *)obj)->next();
    cond = (*(u8 *)((u8 *)obj + 16) == 0) ? 1 : 0;
    menu_tree_compare(obj, node, cond, 1);
    if (((Node_020c2f48 *)obj)->next() == 0) {
        goto done;
    }
    if (node == NULL) {
        goto walk_final;
    }
    obj = ((Node_020c2f48 *)obj)->next();
    menu_tree_link_reverse(obj, ((Node_020c2f48 *)node)->next(), 1);
    goto done;

walk_final:
    obj = ((Node_020c2f48 *)obj)->next();
    menu_tree_link_reverse(obj, NULL, 1);
    goto done;

walk_one:
    node = ((Node_020c2f48 *)obj)->next();
    cond = (*(u8 *)((u8 *)node + 16) == 0) ? 1 : 0;
    menu_tree_compare(node, NULL, cond, 1);
    if (((Node_020c2f48 *)node)->next() == 0) {
        goto done;
    }
    menu_tree_link_reverse(((Node_020c2f48 *)node)->next(), NULL, 1);
    goto done;

walk_two:
    node = ((Node_020c2f48 *)obj)->next();
    cond = (*(u8 *)((u8 *)node + 16) == 0) ? 1 : 0;
    menu_tree_compare(node, NULL, cond, 1);
    if (((Node_020c2f48 *)node)->next() == 0) {
        goto done;
    }
    node = ((Node_020c2f48 *)node)->next();
    cond = (*(u8 *)((u8 *)node + 16) == 0) ? 1 : 0;
    menu_tree_compare(node, NULL, cond, 1);
    if (((Node_020c2f48 *)node)->next() == 0) {
        goto done;
    }
    menu_tree_link_reverse(((Node_020c2f48 *)node)->next(), NULL, 1);
    goto done;

walk_three:
    node = ((Node_020c2f48 *)obj)->next();
    cond = (*(u8 *)((u8 *)node + 16) == 0) ? 1 : 0;
    menu_tree_compare(node, NULL, cond, 1);
    if (((Node_020c2f48 *)node)->next() == 0) {
        goto done;
    }
    node = ((Node_020c2f48 *)node)->next();
    cond = (*(u8 *)((u8 *)node + 16) == 0) ? 1 : 0;
    menu_tree_compare(node, NULL, cond, 1);
    if (((Node_020c2f48 *)node)->next() == 0) {
        goto done;
    }
    node = ((Node_020c2f48 *)node)->next();
    cond = (*(u8 *)((u8 *)node + 16) == 0) ? 1 : 0;
    menu_tree_compare(node, NULL, cond, 1);
    if (((Node_020c2f48 *)node)->next() == 0) {
        goto done;
    }
    menu_tree_link_reverse(((Node_020c2f48 *)node)->next(), NULL, 1);

done:
    hud_set_effect_state_for_ui_state(get_hud_context(), 2);
}
#pragma cplusplus off

void user_rewards_slideshow_slot_08(void *view) {
    M2C_UNK user_screen_type_slot_08();
    void ui_manager_set_active_widget(void *);
    extern M2C_UNK rewards_slideshow_button_handler;
    u32 index;
    u32 entryOffset;
    u16 widgetId;
    u32 widgetKind;
    void *node;
    void *widget;

    /* Switch to the rewards-slideshow screen type, remember the title text
     * widget's node on the view and attach the reward button callback to
     * button-kind widgets, then make this view the active widget.  NOTE (same
     * execution): this menu-node walk is shared with user_credits_slot_08,
     * user_units_tab_slot_08 and user_score_tab_slot_08; only the widget id,
     * the stored slot and the callback installed differ. */
    user_screen_type_slot_08();
    index = 0;
    if (index < (u32)M2C_FIELD(M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST), u8 *, MENU_LIST_COUNT)) {
        entryOffset = 0;
        do {
            node = M2C_FIELD((M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST) + entryOffset), void **, MENU_LIST_ENTRIES);
            widget = M2C_FIELD(node, void **, WIDGET_PTR);
            if (widget != NULL) {
                widgetId = M2C_FIELD(widget, u16 *, WIDGET_ID);
            } else {
                widgetId = WIDGET_ID_NONE;
            }
            if (widgetId != WIDGET_ID_NONE) {
                if (widgetId == REWARDS_SLIDESHOW_TITLE_WIDGET_ID) {
                    M2C_FIELD(view, void **, REWARDS_SLIDESHOW_TEXT_WIDGET) = node;
                }
                node = M2C_FIELD((M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST) + entryOffset), void **, MENU_LIST_ENTRIES);
                widget = M2C_FIELD(node, void **, WIDGET_PTR);
                if (widget != NULL) {
                    widgetKind = (u32)(M2C_FIELD(widget, u8 *, 0) << 24) >> WIDGET_KIND_SHIFT;
                } else {
                    widgetKind = WIDGET_KIND_NONE;
                }
                if (widgetKind == WIDGET_KIND_BUTTON) {
                    M2C_FIELD(node, M2C_UNK **, NODE_CALLBACK) = &rewards_slideshow_button_handler;
                }
            }
            index += 1;
            entryOffset += 4;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST), u8 *, MENU_LIST_COUNT));
    }
    ui_manager_set_active_widget(view);
}

s32 rewards_slideshow_node_action(void *event, M2C_UNK selector) {
    M2C_UNK rewards_chain_setup(M2C_UNK);
    s32 handled;
    u8 flagB;
    u8 flagB2;

    /* Per-node activation callback for the rewards-slideshow effect: on a generic
     * menu event whose three modal flags are clear it runs the default reward chain
     * for commands 2 and 1 and returns 1, otherwise 0. The event's owner is passed
     * through as the slideshow effect.
     * NOTE (same execution): byte-identical with func_020c5c38,
     * campaign_score_node_action and user_campaign_result_node_action; only the
     * command names and the setup helper called differ. */
    handled = 0;
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == MENU_EVT_GENERIC_KIND) {
        if (M2C_FIELD(event, u8 *, MENU_EVT_FLAG_A) == 0) {
            flagB = M2C_FIELD(event, u8 *, MENU_EVT_FLAG_B);
            if ((flagB == 0) && ((flagB != 0) || (M2C_FIELD(event, u16 *, MENU_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == REWARDS_NODE_EVT_SHOW_REWARDS)) {
                rewards_chain_setup(selector);
                handled = 1;
            }
        }
        if (M2C_FIELD(event, u8 *, MENU_EVT_FLAG_A) == 0) {
            flagB2 = M2C_FIELD(event, u8 *, MENU_EVT_FLAG_B);
            if ((flagB2 == 0) && ((flagB2 != 0) || (M2C_FIELD(event, u16 *, MENU_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == REWARDS_NODE_EVT_CLEAR_SELECTION)) {
                rewards_chain_setup(selector);
                handled = 1;
            }
        }
    }
    return handled;
}

s32 user_rewards_slideshow_slot_12(void *slideshow, s32 refresh) {
    void rewards_slideshow_refresh_screen(void *);
    void *screen;
    /* Vtable slot 12 of the rewards slideshow: when a refresh is requested, veto it
     * (return 0) while the cached sub-screen has no widget descriptor yet; otherwise
     * refresh the slideshow and return 1. NOTE (same execution): no byte-identical
     * twin; user_world_view_top_screen_slot_04 shares the guard-then-delegate
     * skeleton with its own fields, and user_store_hints_top_slot_12 shares the
     * refresh-flag test around a cached-widget check. */
    if (refresh != 0) {
        screen = M2C_FIELD(slideshow, void **, REWARDS_SLIDESHOW_SCREEN);
        if ((screen != NULL) && (M2C_FIELD(screen, s32 *, ITEM_OBJECT_DESC) == 0)) {
            return 0;
        }
        rewards_slideshow_refresh_screen(slideshow);
    }
    return 1;
}

s32 rewards_slideshow_button_handler(void *widget, M2C_UNK unusedKind, M2C_UNK slideshow) {
    s32 user_button_widget_handle_input(void);
    s32 rewards_chain_setup(M2C_UNK);
    s32 handled = 0;
    /* Button-widget callback installed on the rewards-slideshow screen: after the shared
       user-button input pass reports an activation, read the clicked widget's descriptor
       id (USER_TAB_INVALID_ITEM_ID when absent) and rebuild the rewards menu tree on
       REWARDS_WID_REBUILD_CHAIN. Same execution as credits_widget_cancel_handler,
       user_start_screen_button_handler and score_screen_rebuild_button_callback; only the
       id and the callee differ. */
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        void *desc = M2C_FIELD(widget, void **, UI_ELEMENT_DESC_PTR);
        u32 widgetId;
        if (desc != NULL) {
            widgetId = M2C_FIELD(desc, u16 *, UI_DESC_ID);
        } else {
            widgetId = USER_TAB_INVALID_ITEM_ID;
        }
        if (widgetId == USER_TAB_INVALID_ITEM_ID) return 0;
        if (widgetId == REWARDS_WID_REBUILD_CHAIN) {
            rewards_chain_setup(slideshow);
            handled = 1;
        }
    }
    return handled;
}

void user_rewards_slideshow_slot_09(void *screen) {
    M2C_UNK user_achievements_top_screen_slot_09();
    u8 *flags;

    /* Per-frame tick for the rewards-slideshow screen: run the shared
       achievements-top-screen handler, then clear the menu node's dirty flag so
       the tree gets repainted. NOTE (same execution): byte-identical to
       user_credits_slot_09, user_campaign_score_slot_09 and
       user_achievements_slot_09. */
    user_achievements_top_screen_slot_09();
    flags = M2C_FIELD(screen, u8 **, MENU_NODE_STATE_FLAGS);
    *flags &= ~MENU_NODE_STATE_DIRTY;
}

/* Vtable slot 3 (child-node getter) of the rewards-slideshow screen: returns the
 * current sub-screen node cached at REWARDS_SLIDESHOW_SCREEN (+64).
 * NOTE (same execution): the other user-screen slot_03 child-node getters load
 * their own cached child/sub-screen field the same way; this screen keeps it at
 * +64 rather than the usual MENU_NODE_CHILD (+60), so none is byte-identical. */
s32 user_rewards_slideshow_get_child_node(void *screen) {
    return M2C_FIELD(screen, s32 *, REWARDS_SLIDESHOW_SCREEN);
}

/* Builds the single-player menu screen node: base-init as item-object class 54 /
 * kind 1, install the single-player vtable, clear the cached child/handle slots,
 * link the menu-child node and register single_player_menu_node_action as its
 * activation callback. NOTE (same execution): init_multiplayer_menu_screen runs
 * the same sequence with class 42 and a different vtable/callback; the other
 * node constructors share only the outline. */
void *init_single_player_menu_screen(void *node) {
    s32 get_or_create_menu_child();
    extern M2C_UNK g_single_player_menu_node_vtable;
    extern M2C_UNK single_player_menu_node_action;
    item_object_base_init(node, SINGLE_PLAYER_MENU_NODE_CLASS, SINGLE_PLAYER_MENU_NODE_KIND);
    M2C_FIELD(node, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_single_player_menu_node_vtable;
    M2C_FIELD(node, s32 *, MENU_NODE_CHILD) = 0;
    M2C_FIELD(node, s32 *, MENU_NODE_CACHED_HANDLE) = 0;
    M2C_FIELD(node, s32 *, MENU_NODE_CHILD) = get_or_create_menu_child();
    M2C_FIELD(node, M2C_UNK **, ITEM_EVT_CALLBACK) = &single_player_menu_node_action;
    return node;
}

/* Vtable slot 06 of the single-player menu screen: load "UI/FE/SinglePlayerMenu.bin"
 * into a temporary text buffer, install that text on the item object and free the buffer.
 * NOTE (same execution): user_campaign_faction_select_slot_06, user_score_screen_slot_06
 * and the other *_slot_06 text installers run this same load/install/free sequence,
 * differing only in the text-path global they read. */
void user_single_player_menu_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_single_player_menu_text_path;
    M2C_UNK text[3];

    text_load_from_string(text, &g_single_player_menu_text_path);
    item_object_install_text(itemObject, text);
    text_free(text);
}
