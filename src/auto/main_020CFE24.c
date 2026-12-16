/* 23 functions from 0x020CFE24 to 0x020D0CF8 (main), found by ds-decomp. */
/* User store/build-tab UI: movie-still preview, tab widget binding and
 * callbacks, build-tab item lists, and the shared menu-tree helpers. */
#include "common.h"
#include "menu_node.h"
#include "store_item_catalog_vtbl.h"

struct Pair {
    u8 x;
    u8 y;
};
extern void *g_ui_effect_file_tag;

#pragma thumb on
#pragma cplusplus on
extern "C" u8 g_ui_state[];
extern "C" s32 user_store_movies_set_still_path(void *screen) {
    void *text_format(void *, void *, s32);
    void text_load_from_string(void *, void *);
    void ui_effect_set_panel_text(void *, void *);
    void text_free(void *);
    extern void *s_movie_still_intro_fmt;
    extern void *s_movie_still_flavour_fmt;
    extern void *s_movie_still_battle_fmt;
    extern void *s_movie_still_outro_fmt;
    u8 formattedPath[MOVIE_STILL_PATH_BUFFER];
    u8 stillPathText[12];
    void *itemInfo;
    s32 characterLetter;
    void *listWidget;
    u32 selectedIndex;
    void *item;
    s32 rank;

    /* Format the highlighted store item's movie-still image path
     * ("UI/MovieStills/<letter>_0<rank>_<Intro|Flavour|Battle|Outro>") into a text
     * buffer and apply it to the screen's panel.  NOTE (same execution): the
     * selected-entry / faction-letter lookup is the same as
     * user_store_set_item_widget_text; the path formatting itself is unique here. */
    listWidget = *(void **)((u8 *)screen + STORE_SCREEN_LIST_WIDGET);
    selectedIndex = *(u8 *)((u8 *)listWidget + USER_LIST_SELECTED_INDEX);
    if ((selectedIndex != USER_LIST_NONE) && (selectedIndex < (u8) * (s32 *)((u8 *)listWidget + USER_LIST_HIT_COUNT)))
        item = *(void **)(*(u8 **)((u8 *)listWidget + USER_LIST_ITEMS) + selectedIndex * 4);
    else
        item = 0;
    itemInfo = *(void **)((u8 *)item + USER_LIST_ENTRY_DATA);
    characterLetter = *(s8 *)(*(u8 **)((u8 *)itemInfo + MOVIE_STILL_INFO_RECORD) + 8);
    rank = ((StoreItemCatalogVtbl *)itemInfo)->m8();
    if ((*(u8 *)((u8 *)itemInfo + STORE_ITEM_FLAG_RANK_LABEL) != 0) && (rank == MOVIE_STILL_RANK_INTRO))
        text_format(formattedPath, &s_movie_still_intro_fmt, characterLetter);
    else if ((*(u8 *)((u8 *)itemInfo + STORE_ITEM_FLAG_RANK_LABEL) != 0) && (rank == MOVIE_STILL_RANK_FLAVOUR))
        text_format(formattedPath, &s_movie_still_flavour_fmt, characterLetter);
    else if ((*(u8 *)((u8 *)itemInfo + STORE_ITEM_FLAG_RANK_LABEL) != 0) && (rank == MOVIE_STILL_RANK_BATTLE))
        text_format(formattedPath, &s_movie_still_battle_fmt, characterLetter);
    else if ((*(u8 *)((u8 *)itemInfo + STORE_ITEM_FLAG_EXTRA_A) != 0) && (rank == MOVIE_STILL_RANK_BATTLE))
        text_format(formattedPath, &s_movie_still_outro_fmt, characterLetter);
    text_load_from_string(stillPathText, formattedPath);
    ui_effect_set_panel_text(*(void **)((u8 *)screen + UI_EFFECT_TEXT_PANEL), stillPathText);
    text_free(stillPathText);
    return;
}
#pragma cplusplus reset

void user_store_select_item(void *screen, void *itemInfo, s8 selectedRow) {
    s32 get_hud_context();
    M2C_UNK hud_set_effect_state_for_ui_state(s32, M2C_UNK);
    M2C_UNK ui_effect_create_for_item(M2C_UNK, void *, M2C_UNK, void *);
    M2C_UNK menu_tree_transfer_request_checked(void *, M2C_UNK);
    M2C_UNK linkMode;
    M2C_UNK useExtraFlags;
    void *childNode;

    /* Confirm the highlighted store item: remember the selected row, create and
     * link its UI/BlackBG effect, refresh the screen's menu tree and set the HUD
     * effect graphic. NOTE (same execution): the collapsed-flag test and
     * menu_tree_transfer_request_checked tail also appear in user_store_set_top_screen_name_text and
     * ui_effect_set_panel_text; the extra-label flags are the ones
     * ui_effect_create_for_item reads from the same item record. */
    if ((M2C_FIELD(itemInfo, u8 *, STORE_ITEM_FLAG_EXTRA_A) != 0) && (M2C_FIELD(itemInfo, u8 *, STORE_ITEM_FLAG_EXTRA_B) != 0)) {
        useExtraFlags = 1;
    } else {
        useExtraFlags = 0;
    }
    M2C_FIELD(screen, s8 *, STORE_SCREEN_SELECT_ROW) = selectedRow;
    ui_effect_create_for_item(0, itemInfo, useExtraFlags, screen);
    childNode = M2C_FIELD(screen, void **, MENU_NODE_CHILD);
    if (M2C_FIELD(childNode, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0) {
        linkMode = 1;
    } else {
        linkMode = 0;
    }
    menu_tree_transfer_request_checked(childNode, linkMode);
    hud_set_effect_state_for_ui_state(get_hud_context(), 2);
}

void user_store_movies_slot_08(void *screen) {
    /* Set up the store-movies screen: run the common hook, walk the screen's USER_TAB_*
     * item list caching the id-47/55 items and holding the id-62 item for the
     * trailing link, install the purchase/selection/scroll callbacks by the info
     * high-nibble kind, then rebuild the item list and activate the widgets. Same
     * execution as user_campaign_briefing_slot_08, user_objectives_tab_slot_08 and
     * user_stats_screen_slot_08 (same walk-and-wire skeleton; ids, destination slots
     * and callbacks differ). */
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK user_store_rebuild_item_list(void *);
    M2C_UNK ui_manager_set_active_widget(void *);
    M2C_UNK scroll_widget_set_linked_list(void *, void *);
    extern M2C_UNK user_store_movies_purchase_callback;
    extern M2C_UNK user_store_movies_selection_callback;
    extern M2C_UNK user_store_movies_scroll_callback;
    void *linkItem;
    u32 slotIndex;
    long slotByteOffset;
    u16 itemId;
    void *slot;
    u8 *itemInfo;
    u32 itemKind;

    user_screen_type_slot_08();
    linkItem = NULL;
    slotIndex = 0;
    if (slotIndex < M2C_FIELD(M2C_FIELD(screen, void **, USER_STORE_MOVIES_SCREEN_SLOT_LIST), u8 *, USER_TAB_ITEM_COUNT)) {
        slotByteOffset = 0;
        do {
            slot = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, USER_STORE_MOVIES_SCREEN_SLOT_LIST) + slotByteOffset, void **, USER_TAB_ITEM_ARRAY);
            itemInfo = M2C_FIELD(slot, u8 **, USER_TAB_ITEM_INFO);
            if (itemInfo != NULL) {
                itemId = M2C_FIELD(itemInfo, u16 *, USER_TAB_ITEM_ID);
            } else {
                itemId = USER_TAB_INVALID_ITEM_ID;
            }
            if (itemId != USER_TAB_INVALID_ITEM_ID) {
                switch (itemId) {
                case USER_STORE_MOVIES_ID_SELECT_SLOT:
                    M2C_FIELD(screen, void **, USER_STORE_MOVIES_SCREEN_SELECT_SLOT) = slot;
                    break;
                case USER_STORE_MOVIES_ID_LINK_SLOT:
                    M2C_FIELD(screen, void **, USER_STORE_MOVIES_SCREEN_LINK_SLOT) = slot;
                    break;
                case USER_STORE_MOVIES_ID_LINK_ITEM:
                    linkItem = slot;
                    break;
                }
                slot = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, USER_STORE_MOVIES_SCREEN_SLOT_LIST) + slotByteOffset, void **, USER_TAB_ITEM_ARRAY);
                itemInfo = M2C_FIELD(slot, u8 **, USER_TAB_ITEM_INFO);
                if (itemInfo != NULL) {
                    itemKind = (u32)(*itemInfo << 24) >> 28;
                } else {
                    itemKind = USER_STORE_MOVIES_KIND_NONE;
                }
                if (itemKind == USER_STORE_MOVIES_KIND_PURCHASE) {
                    M2C_FIELD(slot, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &user_store_movies_purchase_callback;
                }
                slot = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, USER_STORE_MOVIES_SCREEN_SLOT_LIST) + slotByteOffset, void **, USER_TAB_ITEM_ARRAY);
                itemInfo = M2C_FIELD(slot, u8 **, USER_TAB_ITEM_INFO);
                if (itemInfo != NULL) {
                    itemKind = (u32)(*itemInfo << 24) >> 28;
                } else {
                    itemKind = USER_STORE_MOVIES_KIND_NONE;
                }
                if (itemKind == USER_STORE_MOVIES_KIND_SELECTION) {
                    M2C_FIELD(slot, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &user_store_movies_selection_callback;
                }
                slot = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, USER_STORE_MOVIES_SCREEN_SLOT_LIST) + slotByteOffset, void **, USER_TAB_ITEM_ARRAY);
                itemInfo = M2C_FIELD(slot, u8 **, USER_TAB_ITEM_INFO);
                if (itemInfo != NULL) {
                    itemKind = (u32)(*itemInfo << 24) >> 28;
                } else {
                    itemKind = USER_STORE_MOVIES_KIND_NONE;
                }
                if (itemKind == USER_STORE_MOVIES_KIND_SCROLL) {
                    M2C_FIELD(slot, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &user_store_movies_scroll_callback;
                }
            }
            slotIndex += 1;
            slotByteOffset += 4;
        } while (slotIndex < M2C_FIELD(M2C_FIELD(screen, void **, USER_STORE_MOVIES_SCREEN_SLOT_LIST), u8 *, USER_TAB_ITEM_COUNT));
    }
    if (linkItem != NULL) {
        scroll_widget_set_linked_list(linkItem, M2C_FIELD(screen, void **, USER_STORE_MOVIES_SCREEN_LINK_SLOT));
    }
    user_store_rebuild_item_list(screen);
    ui_manager_set_active_widget(screen);
}

void func_020cff30(void *arg0) {
    M2C_UNK user_store_rebuild_item_list(void *);
    M2C_UNK func_020e1880();
    M2C_UNK ui_manager_set_active_widget(void *);
    M2C_UNK scroll_widget_set_linked_list(void *, void *);
    extern M2C_UNK user_store_movies_purchase_callback;
    extern M2C_UNK user_store_movies_selection_callback;
    extern M2C_UNK user_store_movies_scroll_callback;
    u32 nib;
    s32 off;
    void *found;
    u16 type;
    u32 i;
    void *elem;
    u8 *p;

    /* Same execution as intended target logic per prior analysis; objdiff cannot compare in this environment. */
    func_020e1880();
    found = NULL;
    i = 0;
    if (i < M2C_FIELD(M2C_FIELD(arg0, void **, 28), u8 *, 2)) {
        off = 0;
        do {
            register elem = M2C_FIELD((u8 *) M2C_FIELD(arg0, void **, 28) + off, void **, 12);
            p = M2C_FIELD(elem, u8 **, 4);
            if (p != NULL) {
                type = M2C_FIELD(p, u16 *, 2);
            } else {
                type = 65535;
            }
            if (type != 65535) {
                switch (type) {
                case 47:
                    M2C_FIELD(arg0, void **, 72) = elem;
                    break;
                case 55:
                    M2C_FIELD(arg0, void **, 68) = elem;
                    break;
                case 62:
                    found = elem;
                    break;
                }
                elem = M2C_FIELD((u8 *) M2C_FIELD(arg0, void **, 28) + off, void **, 12);
                p = M2C_FIELD(elem, u8 **, 4);
                if (p != NULL) {
                    nib = (u32) (*p << 24) >> 28;
                } else {
                    nib = 14;
                }
                if (nib == 1) {
                    M2C_FIELD(elem, M2C_UNK **, 8) = &user_store_movies_purchase_callback;
                }
                elem = M2C_FIELD((u8 *) M2C_FIELD(arg0, void **, 28) + off, void **, 12);
                p = M2C_FIELD(elem, u8 **, 4);
                if (p != NULL) {
                    nib = (u32) (*p << 24) >> 28;
                } else {
                    nib = 14;
                }
                if (nib == 13) {
                    M2C_FIELD(elem, M2C_UNK **, 8) = &user_store_movies_selection_callback;
                }
                elem = M2C_FIELD((u8 *) M2C_FIELD(arg0, void **, 28) + off, void **, 12);
                p = M2C_FIELD(elem, u8 **, 4);
                if (p != NULL) {
                    nib = (u32) (*p << 24) >> 28;
                } else {
                    nib = 14;
                }
                if (nib == 8) {
                    M2C_FIELD(elem, M2C_UNK **, 8) = &user_store_movies_scroll_callback;
                }
            }
            i += 1;
            off += 4;
        } while (i < (u32) M2C_FIELD(M2C_FIELD(arg0, void **, 28), u8 *, 2));
    }
    if (found != NULL) {
        scroll_widget_set_linked_list(found, M2C_FIELD(arg0, void **, 68));
    }
    user_store_rebuild_item_list(arg0);
    ui_manager_set_active_widget(arg0);
}

/* Handle a store-screen input event: relink the menu tree (B), confirm the
 * highlighted item (A), or step the item list's scroll thumb back/forward.
 * Returns 1 when an action was consumed, 0 otherwise.  No byte-identical twin
 * exists; the event gating and dispatch skeleton is shared with the other store
 * tabs (user_store_mini_figs_item_action, user_achievements_item_action), which
 * install their own confirm/relink callbacks. */
s32 user_store_movies_input_handler(void *event, s32 screen) {
    void user_store_refresh_menu_tree(void *);
    M2C_UNK user_store_movies_set_still_path();
    M2C_UNK user_store_set_item_widget_text(M2C_UNK);
    void scroll_thumb_step_back(void *, s32, s32);
    void scroll_thumb_step_forward(void *, s32, s32);
    s32 get_hud_context();
    M2C_UNK hud_set_effect_state_for_ui_state(s32, M2C_UNK);
    s32 handled;
    u32 itemIndex;
    void *item;
    u8 inputFlag;
    u8 inputFlag2;
    u8 inputFlag3;
    u8 inputFlag4;
    void *screenObj;
    void *listWidget;

    handled = 0;
    if (M2C_FIELD(event, s32 *, USER_EVENT_STATE) == 0) {
        screenObj = screen;
        if (M2C_FIELD(event, u8 *, USER_EVENT_FLAG_A) == 0) {
            inputFlag = M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B);
            if ((inputFlag == 0) && ((inputFlag != 0) || (M2C_FIELD(event, u16 *, USER_EVENT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, USER_EVENT_ACTION) == STORE_ACTION_RELINK)) {
                user_store_refresh_menu_tree(screen);
                handled = 1;
            }
        }
        if (M2C_FIELD(event, u8 *, USER_EVENT_FLAG_A) == 0) {
            inputFlag2 = M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B);
            if ((inputFlag2 == 0) && ((inputFlag2 != 0) || (M2C_FIELD(event, u16 *, USER_EVENT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, USER_EVENT_ACTION) == STORE_ACTION_CONFIRM)) {
                listWidget = *(void **)((u8 *)screenObj + STORE_SCREEN_LIST_WIDGET);
                itemIndex = *(u8 *)((u8 *)listWidget + 80);
                if ((itemIndex != 255) && (itemIndex < (u8) * (s32 *)((u8 *)listWidget + 36))) {
                    item = *(void **)(*(u8 **)((u8 *)listWidget + 32) + (itemIndex * 4));
                } else {
                    item = NULL;
                }
                ((void (*)(void *, void *, u32))user_store_select_item)(screenObj, *(void **)((u8 *)item + 52), itemIndex);
                handled = 1;
            }
        }
        if (M2C_FIELD(event, u8 *, USER_EVENT_FLAG_A) == 0) {
            inputFlag3 = M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B);
            if ((inputFlag3 == 0) && ((inputFlag3 != 0) || (M2C_FIELD(event, u16 *, USER_EVENT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, USER_EVENT_ACTION) == STORE_ACTION_SCROLL_BACK)) {
                scroll_thumb_step_back(M2C_FIELD(screenObj, void **, STORE_SCREEN_LIST_WIDGET), 1, 0);
                user_store_movies_set_still_path(screenObj);
                user_store_set_item_widget_text(screenObj);
                handled = 1;
                hud_set_effect_state_for_ui_state(get_hud_context(), 0);
            }
        }
        if (M2C_FIELD(event, u8 *, USER_EVENT_FLAG_A) == 0) {
            inputFlag4 = M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B);
            if ((inputFlag4 == 0) && ((inputFlag4 != 0) || (M2C_FIELD(event, u16 *, USER_EVENT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, USER_EVENT_ACTION) == STORE_ACTION_SCROLL_FWD)) {
                scroll_thumb_step_forward(M2C_FIELD(screenObj, void **, STORE_SCREEN_LIST_WIDGET), 1, 0);
                user_store_movies_set_still_path(screenObj);
                user_store_set_item_widget_text(screenObj);
                handled = 1;
                hud_set_effect_state_for_ui_state(get_hud_context(), 0);
            }
        }
    }
    return handled;
}

s32 user_store_movies_slot_12(void *screen, s32 active) {
    M2C_UNK user_store_set_item_widget_text(M2C_UNK);
    M2C_UNK user_store_movies_set_still_path();
    /* Movies-store vtable slot 12: on activation, refresh the highlighted item's
     * movie still and its widget label, then report the hook as handled (always 1).
     * The still-path setter is called with no explicit argument because screen is
     * still in r0 at that point. NOTE (same execution): no byte-identical twin;
     * the `if (active) ... return 1` shape is the common slot-12 activation hook,
     * but the still-path / label-text refresh pair is unique to this tab. */
    if (active != 0) {
        user_store_movies_set_still_path();
        user_store_set_item_widget_text(screen);
    }
    return 1;
}

s32 user_store_movies_purchase_callback(void *widget, s32 unused, void *screen) {
    s32 user_button_widget_handle_input(void);
    void user_store_refresh_menu_tree(void *);
    s32 handled;
    u32 itemId;
    u8 *info;
    u8 selectedIndex;
    void *listWidget;
    void *item;

    /* React to an activated movies-store button widget: after the shared user-button
     * input pass, read the widget's info id. The buy id forwards the highlighted list
     * entry to user_store_select_item; the sync id rebuilds the menu tree. The
     * selected-entry lookup and select call have the same execution as the confirm
     * branch of user_store_movies_input_handler; the id-34/327 dispatch skeleton is
     * shared with maps_purchase_callback, user_store_hints_purchase_callback and
     * concept_art_purchase_callback (each with its own action helpers). */
    handled = 0;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        info = *(u8 **)((u8 *)widget + USER_TAB_ITEM_INFO);
        if (info != NULL) {
            itemId = *(u16 *)(info + USER_TAB_ITEM_ID);
        } else {
            itemId = USER_TAB_INVALID_ITEM_ID;
        }
        if (itemId == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
        switch (itemId) {
        case STORE_ITEM_CMD_BUY:
            listWidget = *(void **)((u8 *)screen + STORE_SCREEN_LIST_WIDGET);
            selectedIndex = *(u8 *)((u8 *)listWidget + USER_LIST_SELECTED_INDEX);
            if ((selectedIndex != USER_LIST_NONE) && ((u32)selectedIndex < (u8) * (s32 *)((u8 *)listWidget + USER_LIST_HIT_COUNT))) {
                item = *(void **)(*(u8 **)((u8 *)listWidget + USER_LIST_ITEMS) + (selectedIndex * 4));
            } else {
                item = NULL;
            }
            ((void (*)(void *, void *))user_store_select_item)(screen, *(void **)((u8 *)item + USER_LIST_ENTRY_DATA));
            handled = 1;
            break;
        case MENU_ITEM_CMD_SYNC:
            user_store_refresh_menu_tree(screen);
            handled = 1;
            break;
        }
    }
    return handled;
}

s32 user_store_movies_selection_callback(void *sourceWidget, s32 eventKind, void *storeScreen) {
    s32 user_list_widget_handle_input(void);
    s32 inputResult;
    void *listWidget;
    u32 selectedIndex;
    void *selectedEntry;

    /* Selection callback installed on the store-movies list widget: after the shared
     * list-widget input pass, if the activated widget is this screen's list widget and
     * an entry is highlighted, forwards that entry's item info to user_store_select_item.
     * Returns 1 when the input was handled, 0 otherwise.
     * NOTE (same execution): the highlighted-entry lookup and user_store_select_item
     * call are shared with the confirm branch of user_store_movies_input_handler and
     * the buy branch of user_store_movies_purchase_callback. */
    inputResult = user_list_widget_handle_input();
    if (inputResult == UI_BTN_RESULT_ACTIVATE) {
        listWidget = *(void **)((u8 *)storeScreen + STORE_SCREEN_LIST_WIDGET);
        if (sourceWidget == listWidget) {
            selectedIndex = *(u8 *)((u8 *)listWidget + USER_LIST_SELECTED_INDEX);
            if ((selectedIndex != USER_LIST_NONE) && (selectedIndex < (u8) * (s32 *)((u8 *)listWidget + USER_LIST_HIT_COUNT))) {
                selectedEntry = *(void **)(*(u8 **)((u8 *)listWidget + USER_LIST_ITEMS) + (selectedIndex * 4));
            } else {
                selectedEntry = NULL;
            }
            ((void (*)(void *, void *, u32))user_store_select_item)(storeScreen, *(void **)((u8 *)selectedEntry + USER_LIST_ENTRY_DATA), selectedIndex);
        }
    }
    if (inputResult != 0) {
        return 1;
    }
    return 0;
}

s32 user_store_movies_scroll_callback(s32 sourceWidget, s32 eventKind, void *storeScreen) {
    s32 get_hud_context();
    M2C_UNK hud_set_effect_state_for_ui_state(s32, M2C_UNK);
    M2C_UNK user_store_set_item_widget_text(M2C_UNK);
    M2C_UNK user_store_movies_set_still_path();
    s32 scroll_widget_handle_input();
    s32 inputResult;

    /* Movies-store scroll callback: run the shared scroll-widget input pass; on a
     * real change (result 1) refresh the highlighted item's still image and widget
     * text and reset the HUD effect state, then report whether input was handled.
     * NOTE (same execution): the handle-input / nonzero-result return skeleton is
     * shared with concept_art_scroll_callback and user_store_movies_selection_callback;
     * the activation-time HUD reset also appears in user_store_select_item. */
    inputResult = scroll_widget_handle_input();
    if (inputResult == 1) {
        user_store_movies_set_still_path(storeScreen);
        user_store_set_item_widget_text(storeScreen);
        hud_set_effect_state_for_ui_state(get_hud_context(), 0);
    }
    if (inputResult != 0) {
        return 1;
    }
    return 0;
}

s32 user_store_movies_slot_01(s32 item) {
    M2C_UNK item_object_base_cleanup();
    M2C_UNK effect_free(s32);
    /* Vtable slot 01 of the store-movies item object: the deleting destructor runs the
     * shared non-deleting item-object teardown, frees the associated UI effect and
     * returns the object pointer. NOTE (same execution): byte-identical to the other
     * *_slot_01 destructors (user_main_menu_slot_01, user_units_tab_slot_01,
     * user_score_tab_slot_01, user_pause_menu_top_screen_slot_01,
     * user_single_player_menu_slot_01, user_rewards_slideshow_slot_01,
     * user_red_brick_reward_slot_01, user_multiplayer_menu_slot_01,
     * user_movie_screen_slot_01, user_lobby_settings_slot_01,
     * user_lego_store_top_slot_01, user_language_select_slot_01). */
    item_object_base_cleanup();
    effect_free(item);
    return item;
}

/* Vtable slot 03 (child-node getter) of the store-movies screen: returns the
 * child sub-tree handle cached at MENU_NODE_CHILD (+60).
 * NOTE (same execution): byte-identical to the other menu-node slot_03 getters
 * (user_options_get_child_node, user_campaign_score_get_child_node,
 * user_credits_get_child_node, user_create_new_profile_get_child_node,
 * user_campaign_setup_get_child_node and user_cheat_keyboard_screen_slot_03),
 * which load their own +60 child-node field the same way. */
s32 user_store_movies_get_child_node(void *screen) {
    return M2C_FIELD(screen, s32 *, MENU_NODE_CHILD);
}

s32 user_store_movies_slot_00(s32 itemObject) {
    M2C_UNK item_object_base_cleanup();
    /* Non-deleting vtable-slot-00 destructor for the store-movies screen's item object:
     * run the shared item-object base cleanup, then return the object unchanged.
     * NOTE (same execution): byte-identical to user_language_select_slot_00, user_units_tab_slot_00,
     * user_score_tab_slot_00, user_pause_menu_top_screen_slot_00, user_single_player_menu_slot_00,
     * user_rewards_slideshow_slot_00, user_lego_store_top_slot_00, user_achievements_top_screen_slot_00
     * and user_campaign_briefing_item_dtor. The no-arg call passes itemObject through in r0. */
    item_object_base_cleanup();
    return itemObject;
}

/* Initialize the user "BuildTab" screen cached at UI slot 64: install the tab
 * builder table and dynamic widget lists, seed the six default word fields and
 * the seven user-list entries, then load the screen title from
 * UI\Game\BuildTab.bin.  No function has identical execution; the closest
 * relative is init_slot_72_screen, which shares the init skeleton (slot
 * registration, ref-counted wrapper, two ref lists, nine-element list, six-step
 * seed loop and title load) but differs in slot id, tables, offsets and title. */
void *init_slot_64_screen(void *screen) {
    M2C_UNK palette_ref_block_init(void *, M2C_UNK);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK item_object_install_text(void *, M2C_UNK *);
    M2C_UNK user_list_entry_init(void *);
    M2C_UNK user_list_set_disabled(void *);
    M2C_UNK magic_ref_list_init(void *, M2C_UNK);
    void text_load_from_string(void *, void *);
    void text_free(void *);
    M2C_UNK cxx_construct_array(void *, M2C_UNK, M2C_UNK, M2C_UNK (*)(void *), M2C_UNK *);
    extern M2C_UNK g_build_tab_slots, g_build_tab_text_path, user_list_entry_destroy;
    M2C_UNK titleText[3];
    s32 i;
    void *slotPtr;
    item_object_base_init(screen, 80, 0);
    M2C_FIELD(screen, M2C_UNK **, 0) = &g_build_tab_slots;
    palette_ref_block_init(screen + 60, 0);
    M2C_FIELD(screen, s32 *, 72) = 0;
    M2C_FIELD(screen, s32 *, 100) = 0;
    M2C_FIELD(screen, s32 *, 104) = 0;
    magic_ref_list_init(screen + 108, 1);
    magic_ref_list_init(screen + 132, 1);
    cxx_construct_array(screen + 156, 9, 48, user_list_entry_init, &user_list_entry_destroy);
    user_list_entry_init(screen + 588);
    user_list_entry_init(screen + 636);
    user_list_entry_init(screen + 684);
    user_list_entry_init(screen + 732);
    user_list_entry_init(screen + 780);
    user_list_entry_init(screen + 828);
    user_list_entry_init(screen + 876);
    M2C_FIELD(screen, s32 *, 924) = 0;
    M2C_FIELD(screen, s32 *, 928) = 0;
    M2C_FIELD(screen, s32 *, 932) = 0;
    M2C_FIELD(screen, s32 *, 936) = 0;
    M2C_FIELD(screen, s32 *, 940) = 0;
    M2C_FIELD(screen, s32 *, 944) = 0;
    M2C_FIELD(screen, s32 *, 948) = 0;
    i = 0;
    slotPtr = screen;
    do {
        M2C_FIELD(slotPtr, s32 *, 76) = 551;
        i++;
        slotPtr += 4;
    } while (i < 6);
    M2C_FIELD(screen, s8 *, 590) = 1;
    M2C_FIELD(screen, s8 *, 782) = 1;
    M2C_FIELD(screen, s8 *, 830) = 1;
    M2C_FIELD(screen, s8 *, 686) = 1;
    M2C_FIELD(screen, s8 *, 734) = 1;
    M2C_FIELD(screen, s8 *, 638) = 1;
    M2C_FIELD(screen, s8 *, 878) = 1;
    user_list_set_disabled(screen + 876);
    text_load_from_string(titleText, &g_build_tab_text_path);
    item_object_install_text(screen, titleText);
    text_free(titleText);
    return screen;
}

void *user_build_tab_slot_00(void *self) {
    M2C_UNK deferred_refresh_tree_clear();
    M2C_UNK palette_ref_drop(void *);
    M2C_UNK user_list_entry_destroy(void *);
    M2C_UNK magic_ref_list_destroy(void *);
    M2C_UNK cxx_destroy_array(void *, M2C_UNK, M2C_UNK, M2C_UNK (*)(void *));
    extern M2C_UNK g_build_tab_slots;

    /* Release the objects owned by a user "BuildTab" screen (vtable slot_00):
     * drop the palette ref when dirty, clear the deferred-refresh tree, destroy
     * the seven list widgets, nine strip rows, two magic-influence refs and the
     * palette pointer, then hand the base object to item_object_base_cleanup. NOTE (same
     * execution): identical teardown walk to user_build_tab_slot_01 (which only
     * adds a final effect_free) and to the user_info_tab_slot_00/_01 pair. */
    M2C_FIELD(self, M2C_UNK **, BUILD_TAB_SCREEN_VTABLE) = &g_build_tab_slots;
    if (M2C_FIELD(self, s32 *, BUILD_TAB_PALETTE_DIRTY_FLAG) != 0) {
        palette_cycle_release(self + BUILD_TAB_SCREEN_PALETTE);
        palette_ref_set(self + BUILD_TAB_SCREEN_PALETTE, 0);
    }
    if (M2C_FIELD(self, s32 *, BUILD_TAB_REFRESH_HANDLE) != 0) {
        deferred_refresh_tree_clear();
        M2C_FIELD(self, s32 *, BUILD_TAB_REFRESH_HANDLE) = 0;
    }
    user_list_entry_destroy(self + BUILD_TAB_WIDGET_EXTRA);
    user_list_entry_destroy(self + BUILD_TAB_WIDGET_CAT_SUB);
    user_list_entry_destroy(self + BUILD_TAB_WIDGET_CAT_GRP);
    user_list_entry_destroy(self + BUILD_TAB_WIDGET_SPEC_GRP);
    user_list_entry_destroy(self + BUILD_TAB_WIDGET_ICON_GRP);
    user_list_entry_destroy(self + BUILD_TAB_WIDGET_GROUP_B);
    user_list_entry_destroy(self + BUILD_TAB_WIDGET_GROUP_A);
    cxx_destroy_array(self + BUILD_TAB_STRIP_ROWS, BUILD_TAB_STRIP_ROW_COUNT, BUILD_TAB_STRIP_ROW_SIZE, user_list_entry_destroy);
    magic_ref_list_destroy(self + BUILD_TAB_MAGIC_REF_LIST_1);
    magic_ref_list_destroy(self + BUILD_TAB_MAGIC_REF_LIST_0);
    palette_ref_drop(self + BUILD_TAB_SCREEN_PALETTE);
    item_object_base_cleanup(self);
    return self;
}

void *user_build_tab_slot_01(void *self) {
    M2C_UNK deferred_refresh_tree_clear();
    M2C_UNK palette_ref_drop(void *);
    M2C_UNK palette_ref_set(void *, M2C_UNK);
    M2C_UNK palette_cycle_release(void *);
    M2C_UNK effect_free(s32);
    M2C_UNK item_object_base_cleanup(void *);
    M2C_UNK user_list_entry_destroy(void *);
    M2C_UNK magic_ref_list_destroy(void *);
    M2C_UNK cxx_destroy_array(void *, M2C_UNK, M2C_UNK, M2C_UNK (*)(void *));
    extern M2C_UNK g_build_tab_slots;

    /* Destroy-and-free twin of user_build_tab_slot_00: drops the screen's palette
     * ref and deferred-refresh handle, destroys its list widgets, strip rows, magic
     * refs and palette pointer, then frees the screen with effect_free (the single
     * step slot_00 skips). NOTE (same execution): identical teardown walk to
     * user_build_tab_slot_00 and to the user_info_tab_slot_00/_01 pair. */
    M2C_FIELD(self, M2C_UNK **, BUILD_TAB_SCREEN_VTABLE) = &g_build_tab_slots;
    if (M2C_FIELD(self, s32 *, BUILD_TAB_PALETTE_DIRTY_FLAG) != 0) {
        palette_cycle_release(self + BUILD_TAB_SCREEN_PALETTE);
        palette_ref_set(self + BUILD_TAB_SCREEN_PALETTE, 0);
    }
    if (M2C_FIELD(self, s32 *, BUILD_TAB_REFRESH_HANDLE) != 0) {
        deferred_refresh_tree_clear();
        M2C_FIELD(self, s32 *, BUILD_TAB_REFRESH_HANDLE) = 0;
    }
    user_list_entry_destroy(self + BUILD_TAB_WIDGET_EXTRA);
    user_list_entry_destroy(self + BUILD_TAB_WIDGET_CAT_SUB);
    user_list_entry_destroy(self + BUILD_TAB_WIDGET_CAT_GRP);
    user_list_entry_destroy(self + BUILD_TAB_WIDGET_SPEC_GRP);
    user_list_entry_destroy(self + BUILD_TAB_WIDGET_ICON_GRP);
    user_list_entry_destroy(self + BUILD_TAB_WIDGET_GROUP_B);
    user_list_entry_destroy(self + BUILD_TAB_WIDGET_GROUP_A);
    cxx_destroy_array(self + BUILD_TAB_STRIP_ROWS, BUILD_TAB_STRIP_ROW_COUNT, BUILD_TAB_STRIP_ROW_SIZE, user_list_entry_destroy);
    magic_ref_list_destroy(self + BUILD_TAB_MAGIC_REF_LIST_1);
    magic_ref_list_destroy(self + BUILD_TAB_MAGIC_REF_LIST_0);
    palette_ref_drop(self + BUILD_TAB_SCREEN_PALETTE);
    item_object_base_cleanup(self);
    effect_free((s32)self);
    return self;
}

s32 magic_influence_list_has_tile_kind(void *unused, void *list, void *effect) {
    void *magic_influence_find_or_current(s32);
    s32 index;
    volatile s32 found;
    s32 offset;

    /* Return 1 when the two-byte ref list already holds a magic influence whose
     * tile-kind tag matches effect's, 0 otherwise; each ref is resolved through the
     * pool before its tag is read. NOTE (same execution):
     * magic_influence_list_contains_tag runs this same scan with byte-identical
     * code; only its call site differs. */
    index = 0;
    found = index;
    if (*(volatile s32 *)((u8 *)list + GROW_ARRAY_COUNT) > 0) {
        offset = found;
    loop_2:
        {
            void *influence = magic_influence_find_or_current(*(s32 *)((u8 *)list + GROW_ARRAY_ITEMS) + offset);
            s32 influenceKind = *(s32 *)((u8 *)influence + MAGIC_INFLUENCE_ENTRY_TAG);
            s32 targetKind = *(s32 *)((u8 *)effect + MAGIC_INFLUENCE_ENTRY_TAG);
            if (influenceKind == targetKind) {
                found = 1;
            } else {
                index += 1;
                offset += PAIR_VECTOR_ENTRY_SIZE;
                if (index < *(volatile s32 *)((u8 *)list + GROW_ARRAY_COUNT)) {
                    goto loop_2;
                }
            }
        }
    }
    return found;
}

#pragma cplusplus on
extern "C" void *get_or_create_slot_64_screen(void *parent) {
    /* Get or create the menu screen cached in the UI state block at slot +64:
     * allocate and set it up with init_slot_64_screen when absent, then reconcile
     * parent's next() chain with the screen's down to four levels, emitting
     * menu-tree comparisons and detaching leftover tails. Same execution as
     * get_or_create_world_view_top_screen, get_or_create_item10_screen,
     * get_or_create_multiplayer_menu_screen, get_or_create_item19_screen,
     * get_or_create_slot_72_screen, get_or_create_units_tab_screen, get_or_create_score_tab_screen and get_or_create_single_player_menu_screen; only
     * the cached slot, effect type and initializer differ. */
    void *effect_alloc(int, void *, int);
    void *init_slot_64_screen(void *);
    int menu_tree_compare(void *, void *, int, int);
    int menu_tree_link_tail(void *, void *, int);
    void *src_child, *src_grandchild, *src_leaf;
    void *child, *grandchild, *leaf, *leaf_child, *screen;
    screen = *(void **)(g_ui_state + 64);
    if (!screen) {
        screen = effect_alloc(952, &g_ui_effect_file_tag, 109);
        if (screen)
            screen = init_slot_64_screen(screen);
    }
    menu_tree_compare(parent, screen, M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (((TreeNode *)screen)->next()) {
        if (parent) {
            src_child = ((TreeNode *)parent)->next();
            child = ((TreeNode *)screen)->next();
            menu_tree_compare(src_child, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((TreeNode *)child)->next()) {
                if (src_child) {
                    src_grandchild = ((TreeNode *)src_child)->next();
                    grandchild = ((TreeNode *)child)->next();
                    menu_tree_compare(src_grandchild, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((TreeNode *)grandchild)->next()) {
                        if (src_grandchild) {
                            src_leaf = ((TreeNode *)src_grandchild)->next();
                            leaf = ((TreeNode *)grandchild)->next();
                            menu_tree_compare(src_leaf, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((TreeNode *)leaf)->next()) {
                                if (src_leaf) {
                                    leaf_child = ((TreeNode *)leaf)->next();
                                    menu_tree_link_tail(leaf_child, ((TreeNode *)src_leaf)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((TreeNode *)leaf)->next(), 0, 0);
                                }
                            }
                        } else {
                            leaf = ((TreeNode *)grandchild)->next();
                            menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((TreeNode *)leaf)->next())
                                menu_tree_link_tail(((TreeNode *)leaf)->next(), 0, 0);
                        }
                    }
                } else {
                    grandchild = ((TreeNode *)child)->next();
                    menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((TreeNode *)grandchild)->next()) {
                        leaf = ((TreeNode *)grandchild)->next();
                        menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((TreeNode *)leaf)->next())
                            menu_tree_link_tail(((TreeNode *)leaf)->next(), 0, 0);
                    }
                }
            }
        } else {
            child = ((TreeNode *)screen)->next();
            menu_tree_compare(0, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((TreeNode *)child)->next()) {
                grandchild = ((TreeNode *)child)->next();
                menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((TreeNode *)grandchild)->next()) {
                    leaf = ((TreeNode *)grandchild)->next();
                    menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((TreeNode *)leaf)->next())
                        menu_tree_link_tail(((TreeNode *)leaf)->next(), 0, 0);
                }
            }
        }
    }
    return screen;
}
#pragma cplusplus reset

/* Build the slot-08 tab UI: regenerate the screen's child widgets from its item
 * descriptor list, routing each valid item by id into its matching widget slot,
 * install the kind-1 click callback, then activate the finished screen.
 * Same execution as user_info_tab_slot_08, user_customize_army_slot_08 and
 * user_store_mini_figs_slot_08; only the widget offsets and callback differ. */
void user_build_tab_slot_08(void *screen) {
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK ui_manager_set_active_widget(void *);
    void widget_group_set_entry(void *, u8, void *, int, int);
    void widget_attach_effect(void *, void *, int, int);
    extern M2C_UNK user_build_tab_category_button_callback;
    u32 itemIndex;
    s32 byteOffset;
    u16 itemId;
    u32 itemKind;
    void *item;
    void *itemInfo;
    u8 *base = (u8 *)screen;
    user_screen_type_slot_08();
    itemIndex = 0;
    if (itemIndex < *(u8 *)(*(s32 *)(base + 28) + 2)) {
        byteOffset = 0;
        do {
            item = *(void **)(*(s32 *)(base + 28) + byteOffset + 12);
            itemInfo = *(void **)((u8 *)item + 4);
            if (itemInfo)
                itemId = *(u16 *)((u8 *)itemInfo + 2);
            else
                itemId = 65535;
            if (itemId != 65535) {
                switch (itemId) {
                case 712:
                    *(void **)(base + 928) = item;
                    *(u8 *)((u8 *)*(void **)(base + 928) + 17) = 2;
                    break;
                case 751:
                    *(void **)(base + 936) = item;
                    break;
                case 752:
                    *(void **)(base + 940) = item;
                    break;
                case 753:
                    *(void **)(base + 932) = item;
                    break;
                case 806:
                    *(void **)(base + 924) = item;
                    break;
                case 725:
                case 726:
                    widget_group_set_entry(base + 684, (u8)(itemId - 725), item, 0, 0);
                    break;
                case 727:
                case 728:
                case 729:
                    *(u8 *)((u8 *)item + 17) = 1;
                    widget_group_set_entry(base + 732, (u8)(itemId - 727), *(void **)(*(s32 *)(base + 28) + byteOffset + 12), 0, 0);
                    break;
                case 713:
                case 714:
                case 715:
                case 716:
                case 717:
                case 718:
                case 719:
                case 720:
                case 721:
                case 722:
                case 723:
                case 724:
                    widget_group_set_entry(base + 588, (u8)(itemId - 713), item, 0, 0);
                    break;
                case 730:
                case 731:
                case 732:
                case 733:
                case 734:
                case 735:
                    widget_group_set_entry(base + 780, (u8)(itemId - 730), item, 0, 0);
                    break;
                case 736:
                case 737:
                case 738:
                    widget_group_set_entry(base + 828, (u8)(itemId - 736), item, 0, 0);
                    break;
                case 739:
                case 740:
                case 741:
                case 742:
                case 743:
                case 744:
                case 745:
                case 746:
                case 747:
                case 748:
                case 749:
                case 750:
                    widget_group_set_entry(base + 636, (u8)(itemId - 739), item, 0, 0);
                    break;
                case 761:
                case 762:
                case 763:
                case 764:
                case 765:
                case 766:
                case 767:
                case 768:
                case 769:
                case 770:
                case 771:
                case 772:
                case 773:
                case 774:
                case 775:
                case 776:
                    widget_attach_effect(base + 876, item, 0, 0);
                    break;
                }
                item = *(void **)(*(s32 *)(base + 28) + byteOffset + 12);
                itemInfo = *(void **)((u8 *)item + 4);
                if (itemInfo)
                    itemKind = (u32)(*(u8 *)itemInfo << 24) >> 28;
                else
                    itemKind = 14;
                if (itemKind == 1)
                    *(void **)((u8 *)item + 8) = &user_build_tab_category_button_callback;
            }
            itemIndex++;
            byteOffset += 4;
        } while (itemIndex < *(u8 *)(*(s32 *)(base + 28) + 2));
    }
    ui_manager_set_active_widget(screen);
}

/* Deferred user-store catalog-card row refresh, run as a callback_entry_create effect
 * after the highlighted catalog item changes. Each pass decrements the refresh
 * counter on the shared UI-animation state; once it hits zero the query widget's
 * info byte is re-flagged (dirty bit cleared, active bit set) and the function
 * returns. Otherwise it looks up the category-0 catalog object at the state's
 * held index and installs a player-card text row, re-arming itself while the tab
 * is selected or handing off to the info-tab variant, then resets the counter
 * (1 on success, 0 when no object is available).
 * NOTE (same execution): this is the same refresh body as
 * user_info_catalog_row_refresh; it only drops the mode==1 guard and reads its
 * query widget at CATALOG_PREVIEW_QUERY_WIDGET_STORE instead of
 * CATALOG_PREVIEW_QUERY_WIDGET, and hands off through g_ui_state's store slot. */
void user_store_catalog_row_refresh(void *screen) {
    s32 catalog_unit_by_id(s32);
    void *callback_entry_create(void *, void *, s32);
    void menu_add_category_text_row(void *, void *, s32, void *);
    void user_info_catalog_row_refresh(void *);
    extern void *g_game_state_root;
    void *animState;
    void *menuRootForStore;
    void *menuRootForInfo;
    void *catalogItem;
    u8 *widgetFlags;
    u8 *widgetFlagsCheck;

    animState = *(void **)&g_ui_state[UI_STATE_ANIM_OBJ];
    M2C_FIELD(animState, u8 *, UI_ANIM_REFRESH_COUNT) -= 1;
    if (M2C_FIELD(animState, u8 *, UI_ANIM_REFRESH_COUNT) == 0) {
        widgetFlags = *(u8 **)(*(u8 **)((u8 *)screen + CATALOG_PREVIEW_QUERY_WIDGET_STORE) + 4);
        *widgetFlags &= ~CATALOG_PREVIEW_INFO_DIRTY;
        widgetFlagsCheck = *(u8 **)(*(u8 **)((u8 *)screen + CATALOG_PREVIEW_QUERY_WIDGET_STORE) + 4);
        if (widgetFlagsCheck != NULL) {
            *widgetFlagsCheck |= CATALOG_PREVIEW_INFO_ACTIVE;
        }
        return;
    }
    catalogItem = (void *)catalog_unit_by_id(M2C_FIELD(animState, s32 *, UI_ANIM_CATALOG_INDEX));
    if (catalogItem != NULL) {
        if ((M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) != NULL) && (M2C_FIELD(*(void *volatile *)((u8 *)screen + USER_TAB_FLAGS_OBJ), CatalogRowFlags *, 0).selected != 0)) {
            menuRootForStore = g_game_state_root;
            menu_add_category_text_row(menuRootForStore, catalogItem, 0, callback_entry_create(user_store_catalog_row_refresh, screen, 0));
        } else {
            menuRootForInfo = g_game_state_root;
            menu_add_category_text_row(menuRootForInfo, catalogItem, 0, callback_entry_create(user_info_catalog_row_refresh, *(void **)&g_ui_state[UI_STATE_STORETAB_SCREEN], 0));
        }
        M2C_FIELD(animState, u8 *, UI_ANIM_REFRESH_COUNT) = 1;
    } else {
        M2C_FIELD(animState, u8 *, UI_ANIM_REFRESH_COUNT) = 0;
    }
}

s32 user_build_tab_slot_12(void *screen, s32 enable) {
    M2C_UNK palette_ref_set(void *, M2C_UNK);
    M2C_UNK palette_cycle_release(void *);

    /* Build-tab screen activation callback (vtable slot 12): on activation refresh
     * the magic/build menu; on deactivation drop the cached palette reference when
     * its dirty flag is set. NOTE (same execution): user_info_tab_slot_12 runs the
     * same palette-release-on-deactivate tail (it seeds default widgets instead of
     * refreshing on activation), and user_skirmish_setup_slot_12 shares the
     * activate/deactivate skeleton. */
    if (enable != 0) {
        magic_menu_refresh();
    } else if (M2C_FIELD(screen, s32 *, BUILD_TAB_PALETTE_DIRTY_FLAG) != 0) {
        palette_cycle_release(screen + BUILD_TAB_SCREEN_PALETTE);
        palette_ref_set(screen + BUILD_TAB_SCREEN_PALETTE, 0);
    }
    return 1;
}

#pragma thumb on
s32 user_build_tab_category_button_callback(void *button, M2C_UNK inputMode, void *screen) {
    s32 create_build_category_order(s32, s32, s32);
    s32 get_selected_unit(struct Pair *);
    void *get_query_state();
    s32 user_button_widget_handle_input();
    M2C_UNK query_enqueue_pending_effect();
    extern u8 g_selected_board_pos[3];
    struct Pair boardPos;
    s32 categoryIndex;
    s32 selectedUnit;
    s32 handled;
    u16 buttonId;
    void *info;

    /* Handle a click on one of the build tab's category buttons: when activated
     * and resolved to one of the first three category ids (730..732), submit a
     * build-category order for the unit under the global board position and
     * enqueue its script effect. No byte-identical twin; the activate/input and
     * info-id switch prefix is the user-button callback skeleton shared with
     * equipment_menu_on_widget_click and user_main_menu_button_handler, which
     * dispatch buttons instead of submitting a build order. */
    handled = 0;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        info = M2C_FIELD(button, void **, USER_TAB_ITEM_INFO);
        if (info != NULL) {
            buttonId = M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID);
        } else {
            buttonId = USER_TAB_INVALID_ITEM_ID;
        }
        if (buttonId == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
        switch (buttonId) {
        case 730:
        case 731:
        case 732:
            if (M2C_FIELD(screen, u8 *, BUILD_TAB_CAT_SUB_GATE) == 0) {
                categoryIndex = buttonId - BUILD_TAB_CAT_BTN_FIRST;
                if (categoryIndex < M2C_FIELD(screen, s32 *, BUILD_TAB_CAT_COUNT)) {
                    boardPos = *(struct Pair *)&g_selected_board_pos;
                    selectedUnit = get_selected_unit(&boardPos);
                    if (selectedUnit != 0) {
                        create_build_category_order(M2C_FIELD(get_query_state(), s32 *, QUERY_STATE_ID), selectedUnit + SIM_ENT_UNIT_REF, categoryIndex);
                        query_enqueue_pending_effect();
                        handled = 1;
                    }
                }
            }
            break;
        }
    }
    return handled;
}
/* Draw pass for the user "build" tab screen: refresh the panel, category,
 * special and extra widget groups by calling each widget's virtual draw() with
 * a highlight flag, then run the shared top-screen pass and clear the global
 * refresh bit. NOTE (same execution): the build, info and map tab slot_09
 * routines walk their widget arrays identically (see the USER_TAB_* notes). */
void user_build_tab_slot_09(void *arg0) {
    void func_020d1744(void *);
    void user_achievements_top_screen_slot_09(void *);

    u8 *screen = (u8 *)arg0;
    int index;
    void *entry;
    void *widget;
    s32 highlighted;

    func_020d1744(screen);

    for (index = 0; index < *(u32 *)(screen + BUILD_TAB_GROUPS_COUNT); index++) {
        entry = (*(void ***)(screen + BUILD_TAB_GROUPS_LIST_A))[(u8)index];
        if (*(u8 *)(screen + BUILD_TAB_GROUPS_GATE) == 0) {
            if (entry != NULL) {
                widget = *(void **)entry;
                if (widget != NULL) {
                    highlighted = (((u32) * (u8 *)(*(u32 *)(screen + USER_TAB_FLAGS_OBJ)) << 26) >> 31) || *(u8 *)(screen + BUILD_TAB_GROUPS_FORCE);
                    (*(void (**)(void *, s32, void *))(*(u32 *)widget + USER_TAB_VT_DRAW))(widget, highlighted, screen);
                }
            }
            entry = (*(void ***)(screen + BUILD_TAB_GROUPS_LIST_B))[(u8)index];
            if (entry != NULL) {
                widget = *(void **)entry;
                if (widget != NULL) {
                    highlighted = (((u32) * (u8 *)(*(u32 *)(screen + USER_TAB_FLAGS_OBJ)) << 26) >> 31) || *(u8 *)(screen + BUILD_TAB_GROUPS_FORCE);
                    (*(void (**)(void *, s32, void *))(*(u32 *)widget + USER_TAB_VT_DRAW))(widget, highlighted, screen);
                }
            }
        }
    }

    if (*(u8 *)(screen + BUILD_TAB_CAT_GATE) == 0) {
        for (index = 0; index < *(s32 *)(screen + BUILD_TAB_CAT_COUNT); index++) {
            highlighted = (((u32) * (u8 *)(*(u32 *)(screen + USER_TAB_FLAGS_OBJ)) << 26) >> 31) || *(u8 *)(screen + BUILD_TAB_CAT_FORCE);
            widget = *(void **)((*(void ***)(screen + BUILD_TAB_CAT_LIST))[(u8)index]);
            (*(void (**)(void *, s32, void *))(*(u32 *)widget + USER_TAB_VT_DRAW))(widget, highlighted, screen);
            if (index < 3 && *(u8 *)(screen + BUILD_TAB_CAT_SUB_GATE) == 0) {
                highlighted = (((u32) * (u8 *)(*(u32 *)(screen + USER_TAB_FLAGS_OBJ)) << 26) >> 31) || *(u8 *)(screen + BUILD_TAB_CAT_FORCE);
                widget = *(void **)((*(void ***)(screen + BUILD_TAB_CAT_SUB_LIST))[(u8)index]);
                (*(void (**)(void *, s32, void *))(*(u32 *)widget + USER_TAB_VT_DRAW))(widget, highlighted, screen);
            }
        }
    }

    if (*(u8 *)(screen + BUILD_TAB_SPEC_GATE) == 0) {
        for (index = 0; index < *(s32 *)(screen + BUILD_TAB_SPEC_COUNT); index++) {
            highlighted = (((u32) * (u8 *)(*(u32 *)(screen + USER_TAB_FLAGS_OBJ)) << 26) >> 31) || *(u8 *)(screen + BUILD_TAB_SPEC_FORCE);
            widget = *(void **)((*(void ***)(screen + BUILD_TAB_SPEC_LIST))[(u8)index]);
            (*(void (**)(void *, s32, void *))(*(u32 *)widget + USER_TAB_VT_DRAW))(widget, highlighted, screen);
        }
    }

    if (*(u8 *)(screen + BUILD_TAB_EXTRA_GATE) == 0) {
        for (index = 0; index < (s32)(*(u32 *)(screen + BUILD_TAB_EXTRA_COUNT) & 255); index++) {
            highlighted = (((u32) * (u8 *)(*(u32 *)(screen + USER_TAB_FLAGS_OBJ)) << 26) >> 31) || *(u8 *)(screen + BUILD_TAB_EXTRA_FORCE);
            widget = *(void **)((*(void ***)(screen + BUILD_TAB_EXTRA_LIST))[(u8)index]);
            (*(void (**)(void *, s32, void *))(*(u32 *)widget + USER_TAB_VT_DRAW))(widget, highlighted, screen);
        }
    }

    user_achievements_top_screen_slot_09(screen);
    *(u8 *)(*(u32 *)(screen + USER_TAB_FLAGS_OBJ)) &= ~USER_TAB_UI_REFRESH_BIT;
}

/* Vtable slot 03 of the user background/info widget: intentionally empty no-op.
   NOTE (same execution): the other empty vtable slot-03 methods are a bare bx lr too,
   e.g. earth_quake_effect_slot_03 and draw_box_effect_noop_slot_03. */
void user_background_widget_slot_03(void) {
}

/* Point a command menu at a new battle magic list and rebuild the menu when the
 * pointer actually changes: the callee redraws the spell icons and mode buttons.
 * NOTE (same execution): magic_menu_refresh's icon/mode-button rebuild is the same
 * pattern as user_info_tab_refresh and the other mode-driven menu updates, and its
 * list-pointer check is shared with magic_menu_setup; no byte-identical twin of
 * this set-and-refresh pair is known. */
void magic_menu_set_list(void *menu, void *list) {
    M2C_UNK magic_menu_refresh();
    if (M2C_FIELD(menu, void **, MAGIC_MENU_LIST) != list) {
        M2C_FIELD(menu, void **, MAGIC_MENU_LIST) = list;
        magic_menu_refresh();
    }
}

#pragma thumb off
