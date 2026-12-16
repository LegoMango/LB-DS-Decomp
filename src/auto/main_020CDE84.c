/* 28 functions from 0x020CDE84 to 0x020CEE4C (main), found by ds-decomp. */
#include "common.h"
#include "menu_node.h"
#pragma cplusplus on
/* The user-store menu tree uses the shared menu-node vtable; the submenu builders
 * walk three levels of it comparing a freshly built menu against a supplied one.
 * Slot 3 is called m3() throughout the store units. */
typedef MenuNodeVtbl MenuTreeNode;
#define m3 next
#pragma cplusplus off
extern s32 g_collection_manager;
extern M2C_UNK g_item_objects;
extern M2C_UNK g_store_maps_number_format;
extern M2C_UNK g_store_mini_figs_number_format;
extern M2C_UNK g_user_store_mini_figs_vram_transfer_callbacks;
extern M2C_UNK g_mini_figs_pooled_node_free_list;
extern M2C_UNK g_mini_figs_data_key;
extern M2C_UNK user_store_mini_figs_effect_class;
extern M2C_UNK g_user_store_mini_figs_text_path;
extern M2C_UNK g_unit_icon_ids;

#pragma thumb on

void user_store_maps_confirm_purchase(void *storeTab, void *dialog) {
    void mark_object_registered(s32, void *);
    u32 get_spendable_points(void);
    void set_spendable_points(u16);
    s32 is_object_registered(s32, void *);
    void set_object_registered(s32, void *, u8);
    void collection_commit_flags(s32);
    int settings_reload_and_stop_stream(int);
    int show_default_bg_dialog(void *);
    M2C_UNK user_store_maps_refresh_tab(M2C_UNK, M2C_UNK);
    void item_menu_rebuild_chain(void *);
    void *itemPage, *selectedEntry, *catalogItem;
    s32 collectionManager;
    u32 selectedIndex;
    u16 itemPrice;

    /* Buy-confirmation callback for the maps store tab: on "yes" register the
     * highlighted catalogue item with the collection manager, deduct its price
     * from the spendable points, bump its flag and commit, then refresh the tab;
     * on "no" only rebuild the menu chain.  Either way the tab's cached dialog is cleared.
     * NOTE (same execution): no byte-for-byte twin, but
     * user_store_concept_art_confirm_purchase, user_store_mini_figs_confirm_purchase
     * and item_registration_confirm_callback do the same job with their own
     * tab/page offsets. */
    if (M2C_FIELD(dialog, void **, DIALOG_OWNER) != M2C_FIELD(storeTab, void **, STORE_TAB_DIALOG))
        return;
    switch (M2C_FIELD(dialog, s32 *, DIALOG_SELECTION)) {
    case 0:
        itemPage = M2C_FIELD(storeTab, void **, STORE_TAB_PAGE);
        selectedIndex = M2C_FIELD(itemPage, u8 *, STORE_PAGE_SELECTED_INDEX);
        if (selectedIndex != STORE_PAGE_NO_SELECTION && selectedIndex < (M2C_FIELD(itemPage, u32 *, STORE_PAGE_ENTRY_COUNT) & 255))
            selectedEntry = *(void **)(M2C_FIELD(itemPage, u32 *, STORE_PAGE_ENTRIES) + selectedIndex * 4);
        else
            selectedEntry = NULL;
        catalogItem = M2C_FIELD(selectedEntry, void **, STORE_ENTRY_ITEM);
        mark_object_registered(g_collection_manager, catalogItem);
        itemPrice = *(u16 *)((u8 *)*(void **)((u8 *)catalogItem + STORE_ITEM_INFO) + STORE_ITEM_PRICE);
        set_spendable_points((u16)(get_spendable_points() - itemPrice));
        collectionManager = g_collection_manager;
        set_object_registered(collectionManager, catalogItem, (u8)(is_object_registered(collectionManager, catalogItem) + 1));
        collection_commit_flags(g_collection_manager);
        if (settings_reload_and_stop_stream(0) && show_default_bg_dialog(storeTab))
            return;
        user_store_maps_refresh_tab((M2C_UNK)storeTab, (M2C_UNK)1);
        break;
    case 1:
    default:
        break;
    }
    item_menu_rebuild_chain(M2C_FIELD(storeTab, void **, STORE_TAB_DIALOG));
    M2C_FIELD(storeTab, void **, STORE_TAB_DIALOG) = NULL;
}

void user_store_maps_refresh_tab_callback(M2C_UNK storeTab) {
    M2C_UNK user_store_maps_refresh_tab(M2C_UNK, M2C_UNK);
    /* One-argument menu callback: refreshes the maps store tab in mode 0 (full
     * redraw, points text and item list) for the supplied tab object.
     * NOTE (same execution): user_store_mini_figs_rows_refresh_callback and
     * user_store_hints_rows_refresh_callback are the identical thunk with a
     * different tab-refresh callee. */
    user_store_maps_refresh_tab(storeTab, 0);
}

/*
 * Maps-store screen setup: routes each menu-tree element to a screen field by
 * its type tag, installs the purchase / selection / scroll input callback on
 * an item entry according to its item-kind nibble, then refreshes the linked
 * widgets and finalizes the screen. Same execution as
 * user_store_concept_art_slot_08 and user_store_hints_slot_08 -- only the three
 * callbacks and the finalizer differ.
 */
void user_store_maps_slot_08(void *arg0) {
    M2C_UNK user_list_set_selection(s32, u8, s32, s32);
    M2C_UNK user_list_install_selection_widget(s32, s32, M2C_UNK);
    M2C_UNK scroll_widget_set_linked_list(s32, s32);
    extern M2C_UNK maps_purchase_callback;
    extern M2C_UNK maps_selection_callback;
    extern M2C_UNK maps_scroll_callback;
    void *linked_widget;
    void *selected_item;
    int elem_index;
    long elem_offset;
    u16 elem_type;
    u32 nibble1, nibble2, nibble3;
    void *menu_elem;
    u8 *item_data;
    void *elem_info;
    user_screen_type_slot_08();
    linked_widget = NULL;
    selected_item = NULL;
    elem_index = 0;
    if (elem_index < (u32)M2C_FIELD(M2C_FIELD(arg0, void **, 28), u8 *, 2)) {
        elem_offset = 0;
        do {
            menu_elem = M2C_FIELD((M2C_FIELD(arg0, void **, 28) + elem_offset), void **, 12);
            elem_info = M2C_FIELD(menu_elem, void **, 4);
            if (elem_info != NULL)
                elem_type = M2C_FIELD(elem_info, u16 *, 2);
            else
                elem_type = 65535;
            if (elem_type != 65535) {
                switch (elem_type) {
                case 34:
                    M2C_FIELD(arg0, void **, 100) = menu_elem;
                    break;
                case 55:
                    M2C_FIELD(arg0, void **, 60) = menu_elem;
                    break;
                case 62:
                    linked_widget = menu_elem;
                    break;
                case 65:
                    selected_item = menu_elem;
                    break;
                case 27:
                    M2C_FIELD(arg0, void **, 64) = menu_elem;
                    break;
                case 36:
                    M2C_FIELD(arg0, void **, 68) = menu_elem;
                    break;
                case 45:
                    M2C_FIELD(arg0, void **, 72) = menu_elem;
                    break;
                case 46:
                    M2C_FIELD(arg0, void **, 76) = menu_elem;
                    break;
                }
                menu_elem = M2C_FIELD((M2C_FIELD(arg0, void **, 28) + elem_offset), void **, 12);
                item_data = M2C_FIELD(menu_elem, u8 **, 4);
                if (item_data != NULL)
                    nibble1 = (u32)(*item_data << 24) >> 28;
                else
                    nibble1 = 14;
                if (nibble1 == 1)
                    M2C_FIELD(menu_elem, M2C_UNK **, 8) = &maps_purchase_callback;
                menu_elem = M2C_FIELD((M2C_FIELD(arg0, void **, 28) + elem_offset), void **, 12);
                item_data = M2C_FIELD(menu_elem, u8 **, 4);
                if (item_data != NULL)
                    nibble2 = (u32)(*item_data << 24) >> 28;
                else
                    nibble2 = 14;
                if (nibble2 == 13)
                    M2C_FIELD(menu_elem, M2C_UNK **, 8) = &maps_selection_callback;
                menu_elem = M2C_FIELD((M2C_FIELD(arg0, void **, 28) + elem_offset), void **, 12);
                item_data = M2C_FIELD(menu_elem, u8 **, 4);
                if (item_data != NULL)
                    nibble3 = (u32)(*item_data << 24) >> 28;
                else
                    nibble3 = 14;
                if (nibble3 == 8)
                    M2C_FIELD(menu_elem, M2C_UNK **, 8) = &maps_scroll_callback;
            }
            elem_index++;
            elem_offset += 4;
        } while (elem_index < (u32)M2C_FIELD(M2C_FIELD(arg0, void **, 28), u8 *, 2));
    }
    if (linked_widget != NULL)
        scroll_widget_set_linked_list(linked_widget, M2C_FIELD(arg0, void **, 60));
    if (selected_item != NULL) {
        user_list_install_selection_widget(M2C_FIELD(arg0, void **, 60), selected_item, 31);
        user_list_set_selection(M2C_FIELD(arg0, void **, 60), 0, 0, 0);
    }
    user_store_maps_refresh_tab(arg0, 1);
    ui_manager_set_active_widget(arg0);
}

/*
 * Handles the maps store tab's menu activation event: for a kind-0 event with the
 * three gate flags clear, a STORE_ACTION_RELINK command relinks the tab's menu-tree
 * chain through user_store_link_menu_chain and reports the action as handled (1),
 * otherwise 0.
 * NOTE (same execution): user_store_concept_art_input_handler,
 * user_store_hints_submenu_handler, user_store_mini_figs_input_handler, cheats_menu_node_action and func_020d7dbc
 * use this identical kind/flag/command gating with a different relink callback.
 */
s32 user_store_maps_node_action(void *event, M2C_UNK menuObj) {
    M2C_UNK user_store_link_menu_chain(M2C_UNK);
    s32 handled;
    u8 flagB;

    handled = 0;
    if ((M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == ITEM_EVT_KIND) && (M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_A) == 0)) {
        flagB = M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_B);
        if ((flagB == 0) && ((flagB != 0) || (M2C_FIELD(event, u16 *, ITEM_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, ITEM_EVT_CMD) == STORE_ACTION_RELINK)) {
            user_store_link_menu_chain(menuObj);
            handled = 1;
        }
    }
    return handled;
}

s32 user_store_maps_slot_12(void *tab, s32 active) {
    M2C_UNK user_skirmish_screen_reset();
    M2C_UNK resource_detail_widget_clear(s32);

    /* Deactivate the maps store tab: when no buy dialog is cached, tear down the shared
     * resource-detail widget if the tab's name text was appended and reset the maps top
     * screen if one exists; always returns 1. NOTE (same execution): no byte-identical
     * twin; user_store_hints_slot_12 and user_store_mini_figs_slot_12 run the same
     * clear / detail-teardown skeleton with their own field offsets (the mini-figs tab
     * additionally clears a menu row). */
    if ((active == 0) && (M2C_FIELD(tab, s32 *, STORE_TAB_DIALOG) == 0)) {
        if (M2C_FIELD(tab, u8 *, STORE_TAB_NAME_TEXT_SET) != 0) {
            resource_detail_widget_clear(M2C_FIELD(&g_item_objects, s32 *, STORE_SCREEN_CONTAINER) + STORE_DETAIL_WIDGET);
        }
        if (M2C_FIELD(tab, s32 *, STORE_TAB_TOP_SCREEN) != 0) {
            user_skirmish_screen_reset();
        }
    }
    return 1;
}

s32 maps_purchase_callback(void *widget, M2C_UNK unusedKind, void *storeTab) {
    s32 user_button_widget_handle_input(void);
    M2C_UNK user_store_tab_buy_item(M2C_UNK);
    M2C_UNK user_store_link_menu_chain(M2C_UNK);
    s32 handled;
    s32 itemId;

    /* Maps-store button-widget click handler: after the shared user-button input pass,
     * reads the clicked widget's info id; the buy id opens the highlighted entry's buy
     * dialog and the sync id relinks the store menu, while a missing info block is ignored.
     * NOTE (same execution): concept_art_purchase_callback, user_store_hints_purchase_callback
     * and user_store_movies_purchase_callback run the same button-input / info-id / sentinel /
     * buy-or-sync dispatch with the other tabs' action helpers; skirmish_score_action_callback,
     * campaign_score_button_callback, score_screen_rebuild_button_callback and rewards_slideshow_button_handler
     * share the same skeleton with their own ids and callees. */
    handled = 0;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        u8 *info = M2C_FIELD(widget, u8 **, USER_TAB_ITEM_INFO);
        itemId = (info != NULL) ? M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID) : USER_TAB_INVALID_ITEM_ID;
        if (itemId == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
        switch (itemId) {
        case STORE_ITEM_CMD_BUY:
            user_store_tab_buy_item(storeTab);
            handled = 1;
            break;
        case MENU_ITEM_CMD_SYNC:
            user_store_link_menu_chain(storeTab);
            handled = 1;
            break;
        }
    }
    return handled;
}

/* Maps-store item-list selection callback: runs the list-widget input handler, shows the
 * highlighted catalogue item's name in the tab title widget, refreshes the price labels,
 * then maps the input result to the buy dialog / HUD effect state and reports whether the
 * event was handled.  NOTE (same execution): concept_art_selection_callback does the same
 * job for the concept-art tab, and maps_scroll_callback shares this skeleton with the
 * scroll-widget input handler. */
s32 maps_selection_callback(s32 sourceWidget, s32 eventKind, void *storeTab) {
    s32 get_item_catalog_id(s32);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    s32 user_store_tab_buy_item(s32);
    void user_store_maps_refresh_price_and_availability(void *);
    s32 user_list_widget_handle_input(void);
    void set_widget_text_id(s32, s32);
    s32 inputResult;
    u32 selectedIndex;
    void *page;
    void *selectedEntry;

    inputResult = user_list_widget_handle_input();
    if (M2C_FIELD(storeTab, s32 *, STORE_TAB_TITLE_WIDGET) != 0) {
        page = M2C_FIELD(storeTab, void **, STORE_TAB_PAGE);
        selectedIndex = M2C_FIELD(page, u8 *, STORE_PAGE_SELECTED_INDEX);
        if ((selectedIndex != STORE_PAGE_NO_SELECTION) && (selectedIndex < (M2C_FIELD(page, u32 *, STORE_PAGE_ENTRY_COUNT) & 255))) {
            selectedEntry = *(void **)(M2C_FIELD(page, s32 *, STORE_PAGE_ENTRIES) + selectedIndex * 4);
        } else {
            selectedEntry = NULL;
        }
        set_widget_text_id(M2C_FIELD(storeTab, s32 *, STORE_TAB_TITLE_WIDGET), get_item_catalog_id(M2C_FIELD(selectedEntry, s32 *, STORE_ENTRY_ITEM)));
    }
    user_store_maps_refresh_price_and_availability(storeTab);
    if (inputResult == 9)
        hud_set_effect_state_for_ui_state(get_hud_context(), 2);
    if ((inputResult == 1) && (sourceWidget == (s32)M2C_FIELD(storeTab, void **, STORE_TAB_PAGE)))
        user_store_tab_buy_item((s32)storeTab);
    if ((u32)(inputResult - 5) <= 3)
        hud_set_effect_state_for_ui_state(get_hud_context(), 0);
    if (inputResult != 0)
        return 1;
    return 0;
}

/* Scroll callback for the maps store tab: feeds the shared scroll-widget input handler,
 * puts the highlighted catalogue item's name in the tab title widget, refreshes the price
 * labels, clears the HUD effect on a page step and reports whether the event was handled.
 * NOTE (same execution): user_store_hints_scroll_callback is the hints-store twin -- same input/refresh/HUD/
 * return tail, but it reads the name text ID directly instead of via get_item_catalog_id.
 * concept_art_scroll_callback and user_store_movies_scroll_callback share that tail. */
s32 maps_scroll_callback(void *unusedWidget, M2C_UNK unusedKind, void *storeTab) {
    s32 get_item_catalog_id(s32);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    void user_store_maps_refresh_price_and_availability(void *);
    s32 scroll_widget_handle_input(void);
    void set_widget_text_id(s32, s32);
    s32 inputResult;
    u32 selectedIndex;
    void *page;
    void *selectedEntry;

    inputResult = scroll_widget_handle_input();
    if (M2C_FIELD(storeTab, s32 *, STORE_TAB_TITLE_WIDGET) != 0) {
        page = M2C_FIELD(storeTab, void **, STORE_TAB_PAGE);
        selectedIndex = M2C_FIELD(page, u8 *, STORE_PAGE_SELECTED_INDEX);
        if ((selectedIndex != STORE_PAGE_NO_SELECTION) && (selectedIndex < (M2C_FIELD(page, u32 *, STORE_PAGE_ENTRY_COUNT) & 255))) {
            selectedEntry = *(void **)(M2C_FIELD(page, s32 *, STORE_PAGE_ENTRIES) + selectedIndex * 4);
        } else {
            selectedEntry = NULL;
        }
        set_widget_text_id(M2C_FIELD(storeTab, s32 *, STORE_TAB_TITLE_WIDGET), get_item_catalog_id(M2C_FIELD(selectedEntry, s32 *, STORE_ENTRY_ITEM)));
    }
    user_store_maps_refresh_price_and_availability(storeTab);
    if (inputResult == 1)
        hud_set_effect_state_for_ui_state(get_hud_context(), 0);
    if (inputResult != 0)
        return 1;
    return 0;
}

/* Refresh the maps store tab's highlighted-entry state: clear the availability
 * widget's grey-out bit when the entry is already collected or affordable, and
 * when the selection changed load the new map's name/preview into the top screen
 * and refresh the slot list. Then run the shared top-screen/refresh tail.
 * NOTE (same execution): no byte-identical twin; the parallel concept-art and
 * hints slot_09 handlers share this shape but resolve names differently and
 * refresh different widgets. */
void user_store_maps_slot_09(void *tab) {
    s32 collection_contains_item(s32, s32, s32);
    s32 find_mission_base_for_item(s32);
    void ui_screen_stage_pending_name(s32, s32, s32);
    void item_slot_list_refresh(s32, s32);
    void user_achievements_top_screen_slot_09(void *);
    void *page;
    void *entry;
    s32 item;
    s32 available;
    u8 selected_index;
    s32 detail;
    u16 price;
    void *avail_widget;

    page = M2C_FIELD(tab, void **, STORE_TAB_PAGE);
    selected_index = M2C_FIELD(page, u8 *, STORE_PAGE_SELECTED_INDEX);
    if ((selected_index != USER_LIST_NONE) && (selected_index < (M2C_FIELD(page, u32 *, STORE_PAGE_ENTRY_COUNT) & 255))) {
        entry = *(void **)(M2C_FIELD(page, s32 *, STORE_PAGE_ENTRIES) + selected_index * 4);
    } else {
        entry = NULL;
    }
    item = M2C_FIELD(entry, s32 *, STORE_ENTRY_ITEM);
    available = 0;
    if (collection_contains_item(g_collection_manager, item, available) == 0) {
        price = M2C_FIELD(M2C_FIELD(item, void **, STORE_ITEM_INFO), u16 *, STORE_ITEM_PRICE);
        if ((u32)get_spendable_points() >= price) {
            available = 1;
        }
    }
    avail_widget = M2C_FIELD(tab, void **, STORE_TAB_AVAIL_WIDGET);
    if (available != 0) {
        volatile u8 *grey_flags = *(volatile u8 **)((u8 *)avail_widget + 4);
        *grey_flags &= ~STORE_AVAIL_GREY_FLAG;
    } else {
        volatile u8 *grey_flags = *(volatile u8 **)((u8 *)avail_widget + 4);
        *grey_flags |= STORE_AVAIL_GREY_FLAG;
    }
    page = M2C_FIELD(tab, void **, STORE_TAB_PAGE);
    selected_index = M2C_FIELD(page, u8 *, STORE_PAGE_SELECTED_INDEX);

    if (M2C_FIELD(tab, s16 *, STORE_TAB_SELECTION) != (s16)selected_index) {
        if ((selected_index != USER_LIST_NONE) && (selected_index < (M2C_FIELD(page, u32 *, STORE_PAGE_ENTRY_COUNT) & 255))) {
            entry = *(void **)(M2C_FIELD(page, s32 *, STORE_PAGE_ENTRIES) + selected_index * 4);
        } else {
            entry = NULL;
        }

        detail = find_mission_base_for_item(M2C_FIELD(entry, s32 *, STORE_ENTRY_ITEM));

        ui_screen_stage_pending_name(M2C_FIELD(tab, s32 *, STORE_TAB_TOP_SCREEN), detail + 28, M2C_FIELD(detail, s32 *, 352));

        M2C_FIELD(tab, s16 *, STORE_TAB_SELECTION) = M2C_FIELD(M2C_FIELD(tab, u8 **, STORE_TAB_PAGE), u8 *, STORE_PAGE_SELECTED_INDEX);

        M2C_FIELD(tab, s16 *, STORE_TAB_CACHED_INDEX) = M2C_FIELD(tab, s16 *, STORE_TAB_SELECTION);

        item_slot_list_refresh(M2C_FIELD(&g_item_objects, s32 *, 112) + 60, M2C_FIELD(tab, s32 *, STORE_TAB_PAGE));
    }

    user_achievements_top_screen_slot_09(tab);

    *M2C_FIELD(tab, u8 **, USER_TAB_FLAGS_OBJ) &= ~USER_TAB_UI_REFRESH_BIT;
}

/* Refresh the maps store tab's purchase UI: read the highlighted item's price
 * from its info block, show it in the price widget, grey out the price and
 * shortfall widgets according to whether the item is affordable/owned, and show
 * the remaining-points message when the player cannot afford it.
 * Same execution as user_store_concept_art_refresh_price_and_availability and
 * user_store_hints_refresh_price_and_availability; only the message-format table
 * and the tab widgets differ. */
void user_store_maps_refresh_price_and_availability(void *tab) {
    M2C_UNK text_build_message(s32, M2C_UNK, M2C_UNK *, s32);
    s32 get_spendable_points();
    M2C_UNK set_widget_text_object(s32, s32);
    s32 collection_contains_item();
    M2C_UNK text_init(void *);
    M2C_UNK text_free(M2C_UNK *);
    M2C_UNK priceText[3];
    M2C_UNK shortfallText[3];
    u8 *page;
    u8 selectedIndex;
    void *entry;
    void *item;
    u16 price;
    volatile u8 *tabBytes;
    s32 affordable;
    s32 needsMorePoints;
    volatile u8 *flagByte;
    u32 widget;
    u16 priceCopy;
    s32 pointsMissing;
    tabBytes = (volatile u8 *)tab;
    page = *(u8 **)(tabBytes + STORE_TAB_PAGE);
    selectedIndex = page[STORE_PAGE_SELECTED_INDEX];
    if ((selectedIndex != 255) && ((u32)selectedIndex < (u32)(u8) * (s32 *)(page + STORE_PAGE_ENTRY_COUNT))) {
        entry = *(void **)(*(u8 **)(page + STORE_PAGE_ENTRIES) + (selectedIndex * 4));
    } else {
        entry = NULL;
    }
    item = *(void **)((u8 *)entry + STORE_ENTRY_ITEM);
    if (*(s32 *)(tabBytes + STORE_TAB_PRICE_WIDGET) != 0) {
        text_init(priceText);
        ((M2C_UNK (*)(void *, M2C_UNK, M2C_UNK *, s32))text_build_message)(priceText, STORE_MSG_PRICE, &g_store_maps_number_format,
                                                                        (s32) * (u16 *)(*(s32 *)((u8 *)item + STORE_ITEM_INFO) + STORE_ITEM_PRICE));
        ((M2C_UNK (*)(s32, void *))set_widget_text_object)(*(s32 *)(tabBytes + STORE_TAB_PRICE_WIDGET), priceText);
        text_free(priceText);
    }
    if (*(s32 *)(tabBytes + STORE_TAB_SHORTFALL_WIDGET) != 0) {
        affordable = 0;
        price = *(u16 *)(*(s32 *)((u8 *)item + STORE_ITEM_INFO) + STORE_ITEM_PRICE);
        if (((u32)get_spendable_points() >= (u32)price) && (collection_contains_item(g_collection_manager, item, affordable) == 0))
            affordable = 1;
        widget = *(u32 *)(tabBytes + STORE_TAB_PRICE_WIDGET);
        if (affordable != 0) {
            flagByte = *(volatile u8 **)((u8 *)widget + STORE_WIDGET_FLAGS);
            *flagByte &= ~STORE_AVAIL_GREY_FLAG;
        } else {
            flagByte = *(volatile u8 **)((u8 *)widget + STORE_WIDGET_FLAGS);
            *flagByte |= STORE_AVAIL_GREY_FLAG;
        }
        needsMorePoints = 0;
        price = *(u16 *)(*(s32 *)((u8 *)item + STORE_ITEM_INFO) + STORE_ITEM_PRICE);
        if (((u32)get_spendable_points() < (u32)price) && (collection_contains_item(g_collection_manager, item, needsMorePoints) == 0))
            needsMorePoints = 1;
        widget = *(u32 *)(tabBytes + STORE_TAB_SHORTFALL_WIDGET);
        if (needsMorePoints != 0) {
            flagByte = *(volatile u8 **)((u8 *)widget + STORE_WIDGET_FLAGS);
            *flagByte &= ~STORE_AVAIL_GREY_FLAG;
        } else {
            flagByte = *(volatile u8 **)((u8 *)widget + STORE_WIDGET_FLAGS);
            *flagByte |= STORE_AVAIL_GREY_FLAG;
        }
        price = *(u16 *)(*(s32 *)((u8 *)item + STORE_ITEM_INFO) + STORE_ITEM_PRICE);
        if ((u32)get_spendable_points() < (u32)price) {
            text_init(shortfallText);
            priceCopy = *(u16 *)(*(s32 *)((u8 *)item + STORE_ITEM_INFO) + STORE_ITEM_PRICE);
            pointsMissing = priceCopy - get_spendable_points();
            ((M2C_UNK (*)(void *, M2C_UNK, M2C_UNK *, s32))text_build_message)(shortfallText, (pointsMissing == 1) ? STORE_MSG_SHORTFALL_ONE : STORE_MSG_SHORTFALL, &g_store_maps_number_format, pointsMissing);
            ((M2C_UNK (*)(s32, void *))set_widget_text_object)(*(s32 *)(tabBytes + STORE_TAB_SHORTFALL_WIDGET), shortfallText);
            text_free(shortfallText);
        }
    }
}

/* Vtable slot 3 (top-screen getter) of the maps store effect: returns the
 * cached shared top-screen object at STORE_TAB_TOP_SCREEN.
 * NOTE (same execution): user_store_concept_art_get_top_screen and
 * user_store_hints_get_top_screen are byte-identical and return their own shared top
 * screen the same way. */
s32 user_store_maps_get_top_screen(void *effect) {
    return M2C_FIELD(effect, s32 *, STORE_TAB_TOP_SCREEN);
}

void *init_user_store_mini_figs_vram_transfer_functor(void *functor, s32 owner, M2C_UNK archive, M2C_UNK tag) {
    M2C_UNK list_item_base_ctor(void *, M2C_UNK, M2C_UNK);

    /* Construct the mini-figs store VRAM-transfer deferred functor: run the
     * shared list-item base ctor (archive key, tag), install the mini-figs
     * callback vtable, store the owning effect at +12 and return the functor.
     * NOTE (same execution): init_customize_army_vram_transfer_functor runs
     * this same body with g_customize_army_vram_transfer_callbacks instead. */
    list_item_base_ctor(functor, archive, tag);
    M2C_FIELD(functor, M2C_UNK **, 0) = &g_user_store_mini_figs_vram_transfer_callbacks;
    M2C_FIELD(functor, s32 *, 12) = owner;
    return functor;
}

/* VRAM-transfer functor slot-00 (non-deleting) destructor for the mini-figs
 * store: drop the cached owning store effect at USER_VRAM_XFER_CALLBACK_SCREEN.
 * NOTE (same execution): byte-identical to
 * user_customize_army_vram_transfer_callback_slot_00 and to the slot-03 twin
 * user_store_mini_figs_vram_transfer_callback_slot_03 in this file. */
void user_store_mini_figs_vram_transfer_callback_slot_00(void *functor) {
    M2C_FIELD(functor, s32 *, USER_VRAM_XFER_CALLBACK_SCREEN) = 0;
}

/* Vtable slot-01 (deleting) destructor for the mini-figs store VRAM-transfer functor:
 * clear the cached store-screen effect at USER_VRAM_XFER_CALLBACK_SCREEN, recycle the
 * functor's data block back to the mini-figs pool, and return the functor handle.
 * NOTE (same execution): byte-identical to user_customize_army_vram_transfer_callback_slot_01,
 * which clears the same field and recycles its own display-object data block. */
void *user_store_mini_figs_vram_transfer_callback_slot_01(void *functor) {
    void user_store_mini_figs_data_release(M2C_UNK);

    M2C_FIELD(functor, s32 *, USER_VRAM_XFER_CALLBACK_SCREEN) = 0;
    user_store_mini_figs_data_release((M2C_UNK)functor);
    return functor;
}

/* VRAM-transfer functor slot-02 callback for the mini-figs store: on a completion
 * notice (request phase 0 or 1) put the cached store effect into the disable-list
 * state. NOTE (same execution): user_customize_army_vram_transfer_callback_slot_02
 * gates on this same request phase but consumes a refresh latch first;
 * movie_vram_transfer_slot_02 also gates on the same phase word. */
void user_store_mini_figs_vram_transfer_callback_slot_02(void *callback, void *transfer) {
    M2C_UNK user_store_mini_figs_set_state(s32, M2C_UNK);
    s32 phase;
    s32 isCompletion;
    s32 storeEffect;

    phase = M2C_FIELD(transfer, s32 *, VRAM_XFER_REQUEST_PHASE);
    isCompletion = 1;
    if ((phase != 1) && (phase != 0)) {
        isCompletion = 0;
    }
    if (isCompletion != 0) {
        storeEffect = M2C_FIELD(callback, s32 *, USER_VRAM_XFER_CALLBACK_SCREEN);
        if (storeEffect != 0) {
            user_store_mini_figs_set_state(storeEffect, MINI_FIGS_STATE_DISABLE_LIST);
        }
    }
}

/* Acquire a 16-byte mini-figs store data block: pop a recycled node from the
 * shared g_mini_figs_pooled_node_free_list, or effect_alloc one with the caller's
 * file tag and line when the free list is empty. NOTE (same execution):
 * customize_army_display_object_acquire is the same pooled_node_acquire wrapper for the customize-army
 * display-object free list. */
void *user_store_mini_figs_data_acquire(M2C_UNK size, M2C_UNK *fileTag, M2C_UNK line) {
    void *pooled_node_acquire(M2C_UNK *, M2C_UNK, M2C_UNK *, M2C_UNK);
    return pooled_node_acquire(&g_mini_figs_pooled_node_free_list, size, fileTag, line);
}

/* Recycle a mini-figs store data block: push the given nonzero node onto the front
 * of g_mini_figs_pooled_node_free_list. NOTE (same execution): the slot-01 release
 * hook of user_store_mini_figs_vram_transfer_callbacks; user_store_mini_figs_data_acquire
 * pops from the same list, and other classes use the same guarded-push recycle hook. */
void user_store_mini_figs_data_release(M2C_UNK node) {
    M2C_UNK s_list_push_front_if_nonzero(M2C_UNK *, M2C_UNK);
    s_list_push_front_if_nonzero(&g_mini_figs_pooled_node_free_list, node);
}

/*
 * Initialize the mini-figs store screen effect (item-object slot 63): install
 * the class vtable, zero the two item lists and the selection/dialog state,
 * acquire the shared g_mini_figs_data_key block and take a reference to it, then
 * bind the profile-card top screen and the input callback. Same execution
 * skeleton as init_customize_army_node, with different field offsets, ids and
 * callbacks, so it is not byte-identical.
 */
void *user_store_mini_figs_effect_init(void *effect) {
    s32 get_or_create_user_store_profile_card(M2C_UNK);
    void *user_store_mini_figs_data_acquire(M2C_UNK, M2C_UNK *, s32);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_entry_init(void *);
    extern M2C_UNK user_store_mini_figs_input_handler;
    void *data;
    void *figsData;

    item_object_base_init(effect, 63, 1);
    M2C_FIELD(effect, M2C_UNK **, MINI_FIGS_EFFECT_VTABLE) = &user_store_mini_figs_effect_class;
    M2C_FIELD(effect, s32 *, STORE_TAB_PAGE) = 0;
    user_list_entry_init(effect + MINI_FIGS_STORE_SELECT_LIST_A);
    user_list_entry_init(effect + MINI_FIGS_STORE_SELECT_LIST_B);
    M2C_FIELD(effect, s32 *, MINI_FIGS_STORE_GROUP_A_INDEX) = 0;
    M2C_FIELD(effect, s32 *, MINI_FIGS_STORE_SELECTED_ID) = 0;
    M2C_FIELD(effect, s32 *, MINI_FIGS_STORE_GROUP_A_CONFIRMED) = -1;
    M2C_FIELD(effect, s32 *, MINI_FIGS_STORE_GROUP_B_CONFIRMED) = -1;
    M2C_FIELD(effect, s32 *, 184) = 0;
    M2C_FIELD(effect, s32 *, MINI_FIGS_EFFECT_POINTS_WIDGET) = 0;
    M2C_FIELD(effect, s32 *, 192) = 0;
    M2C_FIELD(effect, s32 *, MINI_FIGS_STORE_PROFILE_CARD) = 0;
    M2C_FIELD(effect, s32 *, MINI_FIGS_STORE_DIALOG) = 0;
    M2C_FIELD(effect, s32 *, MINI_FIGS_STORE_DIALOG_STATE) = 0;
    M2C_FIELD(effect, s8 *, MINI_FIGS_STORE_CARD_ART_RESULT) = 0;
    M2C_FIELD(effect, s32 *, MINI_FIGS_EFFECT_TOP_SCREEN_NODE) = 0;
    M2C_FIELD(effect, s8 *, MINI_FIGS_EFFECT_EXIT_RESET_FLAG) = 0;
    M2C_FIELD(effect, s8 *, MINI_FIGS_EFFECT_DRAW_GATE) = 0;
    M2C_FIELD(effect, s32 *, MINI_FIGS_STORE_AVAIL_WIDGET) = 0;
    figsData = user_store_mini_figs_data_acquire(16, &g_mini_figs_data_key, 278);
    if (figsData != NULL) {
        figsData = init_user_store_mini_figs_vram_transfer_functor(figsData, effect, &g_mini_figs_data_key, 278);
    }
    M2C_FIELD(effect, void **, MINI_FIGS_EFFECT_DATA) = figsData;
    data = M2C_FIELD(effect, void **, MINI_FIGS_EFFECT_DATA);
    M2C_FIELD(data, s32 *, MINI_FIGS_EFFECT_DATA_REFCOUNT) = (s32)(M2C_FIELD(data, s32 *, MINI_FIGS_EFFECT_DATA_REFCOUNT) + 1);
    M2C_FIELD(effect, s32 *, MINI_FIGS_STORE_PROFILE_CARD) = get_or_create_user_store_profile_card(0);
    M2C_FIELD(effect, M2C_UNK **, MINI_FIGS_EFFECT_REBUILD_CALLBACK) = &user_store_mini_figs_input_handler;
    return effect;
}

void *user_store_mini_figs_slot_00(void *effect) {
    void item_object_base_cleanup(void *);
    void user_list_entry_destroy(void *);
    void *data;

    /* Reinstall the effect class vtable, drop the shared mini-figs data block's
     * refcount and destroy it on the last reference, then tear down both widget
     * lists and run the item-object cleanup. NOTE (same execution): the teardown
     * is identical to user_store_mini_figs_slot_01, which also frees the effect. */
    M2C_FIELD(effect, M2C_UNK **, MINI_FIGS_EFFECT_VTABLE) = &user_store_mini_figs_effect_class;
    data = M2C_FIELD(effect, void **, MINI_FIGS_EFFECT_DATA);
    if (data != NULL) {
        M2C_FIELD(data, s32 *, MINI_FIGS_EFFECT_DATA_REFCOUNT) -= 1;
        data = M2C_FIELD(effect, void **, MINI_FIGS_EFFECT_DATA);
        ((void (*)(void *))(*(void ***)data)[3])(data);
        data = M2C_FIELD(effect, void **, MINI_FIGS_EFFECT_DATA);
        if ((M2C_FIELD(data, s32 *, MINI_FIGS_EFFECT_DATA_REFCOUNT) == 0) && (data != NULL)) {
            ((void (*)(void *))(*(void ***)data)[1])(data);
        }
        M2C_FIELD(effect, void **, MINI_FIGS_EFFECT_DATA) = NULL;
    }
    user_list_entry_destroy((u8 *)effect + MINI_FIGS_STORE_SELECT_LIST_B);
    user_list_entry_destroy((u8 *)effect + MINI_FIGS_STORE_SELECT_LIST_A);
    item_object_base_cleanup(effect);
    return effect;
}

/* VRAM-transfer functor slot-03 (non-deleting) destructor for the mini-figs
 * store: drop the cached owning store effect at USER_VRAM_XFER_CALLBACK_SCREEN.
 * NOTE (same execution): byte-identical to
 * user_customize_army_vram_transfer_callback_slot_03 and to the slot-00 twin
 * user_store_mini_figs_vram_transfer_callback_slot_00 in this file. */
void user_store_mini_figs_vram_transfer_callback_slot_03(void *functor) {
    M2C_FIELD(functor, s32 *, USER_VRAM_XFER_CALLBACK_SCREEN) = 0;
}

void *user_store_mini_figs_slot_01(void *effect) {
    void effect_free(void *);
    void item_object_base_cleanup(void *);
    void user_list_entry_destroy(void *);
    void *data;

    /* Reinstall the effect class vtable, drop the shared mini-figs data block's
     * refcount and destroy it on the last reference, tear down both widget lists,
     * run the item-object cleanup and free the effect. NOTE (same execution): the
     * teardown is identical to user_store_mini_figs_slot_00; this slot alone frees
     * the effect object at the end. */
    M2C_FIELD(effect, M2C_UNK **, MINI_FIGS_EFFECT_VTABLE) = &user_store_mini_figs_effect_class;
    data = M2C_FIELD(effect, void **, MINI_FIGS_EFFECT_DATA);
    if (data != NULL) {
        M2C_FIELD(data, s32 *, MINI_FIGS_EFFECT_DATA_REFCOUNT) -= 1;
        data = M2C_FIELD(effect, void **, MINI_FIGS_EFFECT_DATA);
        ((void (*)(void *))(*(void ***)data)[3])(data);
        data = M2C_FIELD(effect, void **, MINI_FIGS_EFFECT_DATA);
        if ((M2C_FIELD(data, s32 *, MINI_FIGS_EFFECT_DATA_REFCOUNT) == 0) && (data != NULL)) {
            ((void (*)(void *))(*(void ***)data)[1])(data);
        }
        M2C_FIELD(effect, void **, MINI_FIGS_EFFECT_DATA) = NULL;
    }
    user_list_entry_destroy((u8 *)effect + MINI_FIGS_STORE_SELECT_LIST_B);
    user_list_entry_destroy((u8 *)effect + MINI_FIGS_STORE_SELECT_LIST_A);
    item_object_base_cleanup(effect);
    effect_free(effect);
    return effect;
}

void user_store_mini_figs_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    TextBuffer titleText;

    /* Load the "UI\\FE\\StoreMiniFigs.bin" title into a stack buffer, install it on
     * the item object, then free the buffer. NOTE (same execution): the title-install
     * slot_06 hooks of the other user screens run this identical body with their own
     * path strings (e.g. user_profile_select_slot_06, user_cheat_keyboard_screen_slot_06). */
    text_load_from_string((M2C_UNK *)&titleText, &g_user_store_mini_figs_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK)&titleText);
}

#pragma cplusplus on
extern "C" void *user_store_build_mini_figs_submenu(void *menuNode) {
    /*
     * Builds (or reuses) the mini-figs submenu effect for the given menu node:
     * allocates and initializes the effect, hangs it off the supplied node, then
     * walks three levels of both menu trees emitting comparison events.
     * Same execution as user_store_build_concept_art_submenu, user_store_build_submenu_49, user_store_maps_build_submenu and
     * user_store_build_movies_submenu -- only the effect ids and data tables differ.
     */
    void *get_item_object(int);
    void *effect_alloc(int, void *, int);
    void *user_store_mini_figs_effect_init(void *);
    int get_or_create_user_store_profile_card(int);
    void user_store_mini_figs_refresh_tab(void *, int);
    void menu_tree_compare(void *, void *, int, int);
    void menu_tree_link_tail(void *, void *, int);
    void *srcChild1, *srcChild2, *srcChild3, *menuChild1, *menuChild2, *menuChild3, *menuChild4, *nodeInfo, *menuEffect;
    menuEffect = get_item_object(63);
    if (!menuEffect) {
        menuEffect = effect_alloc(228, &g_mini_figs_data_key, 312);
        if (menuEffect)
            menuEffect = user_store_mini_figs_effect_init(menuEffect);
    } else {
        M2C_FIELD(menuEffect, int *, 196) = get_or_create_user_store_profile_card(0);
        user_store_mini_figs_refresh_tab(menuEffect, 1);
    }
    if (menuNode) {
        nodeInfo = M2C_FIELD(menuNode, void **, 28);
        if ((nodeInfo ? M2C_FIELD(nodeInfo, u8 *, 3) : 255) == 28)
            M2C_FIELD(menuEffect, void **, 212) = menuNode;
    }
    menu_tree_compare(menuNode, menuEffect, M2C_FIELD(menuEffect, u8 *, 16) == 0, 0);
    if (((MenuTreeNode *)menuEffect)->m3()) {
        if (menuNode) {
            srcChild1 = ((MenuTreeNode *)menuNode)->m3();
            menuChild1 = ((MenuTreeNode *)menuEffect)->m3();
            menu_tree_compare(srcChild1, menuChild1, M2C_FIELD(menuChild1, u8 *, 16) == 0, 0);
            if (((MenuTreeNode *)menuChild1)->m3()) {
                if (srcChild1) {
                    srcChild2 = ((MenuTreeNode *)srcChild1)->m3();
                    menuChild2 = ((MenuTreeNode *)menuChild1)->m3();
                    menu_tree_compare(srcChild2, menuChild2, M2C_FIELD(menuChild2, u8 *, 16) == 0, 0);
                    if (((MenuTreeNode *)menuChild2)->m3()) {
                        if (srcChild2) {
                            srcChild3 = ((MenuTreeNode *)srcChild2)->m3();
                            menuChild3 = ((MenuTreeNode *)menuChild2)->m3();
                            menu_tree_compare(srcChild3, menuChild3, M2C_FIELD(menuChild3, u8 *, 16) == 0, 0);
                            if (((MenuTreeNode *)menuChild3)->m3()) {
                                if (srcChild3) {
                                    menuChild4 = ((MenuTreeNode *)menuChild3)->m3();
                                    menu_tree_link_tail(menuChild4, ((MenuTreeNode *)srcChild3)->m3(), 0);
                                } else {
                                    menu_tree_link_tail(((MenuTreeNode *)menuChild3)->m3(), 0, 0);
                                }
                            }
                        } else {
                            menuChild3 = ((MenuTreeNode *)menuChild2)->m3();
                            menu_tree_compare(0, menuChild3, M2C_FIELD(menuChild3, u8 *, 16) == 0, 0);
                            if (((MenuTreeNode *)menuChild3)->m3()) {
                                menu_tree_link_tail(((MenuTreeNode *)menuChild3)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    menuChild2 = ((MenuTreeNode *)menuChild1)->m3();
                    menu_tree_compare(0, menuChild2, M2C_FIELD(menuChild2, u8 *, 16) == 0, 0);
                    if (((MenuTreeNode *)menuChild2)->m3()) {
                        menuChild3 = ((MenuTreeNode *)menuChild2)->m3();
                        menu_tree_compare(0, menuChild3, M2C_FIELD(menuChild3, u8 *, 16) == 0, 0);
                        if (((MenuTreeNode *)menuChild3)->m3()) {
                            menu_tree_link_tail(((MenuTreeNode *)menuChild3)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            menuChild1 = ((MenuTreeNode *)menuEffect)->m3();
            menu_tree_compare(0, menuChild1, M2C_FIELD(menuChild1, u8 *, 16) == 0, 0);
            if (((MenuTreeNode *)menuChild1)->m3()) {
                menuChild2 = ((MenuTreeNode *)menuChild1)->m3();
                menu_tree_compare(0, menuChild2, M2C_FIELD(menuChild2, u8 *, 16) == 0, 0);
                if (((MenuTreeNode *)menuChild2)->m3()) {
                    menuChild3 = ((MenuTreeNode *)menuChild2)->m3();
                    menu_tree_compare(0, menuChild3, M2C_FIELD(menuChild3, u8 *, 16) == 0, 0);
                    if (((MenuTreeNode *)menuChild3)->m3()) {
                        menu_tree_link_tail(((MenuTreeNode *)menuChild3)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    return menuEffect;
}
#pragma cplusplus off
/*
 * Refresh the mini-figs store screen.  When mode is nonzero only the two exit
 * flags are reset and the lists are enabled/disabled; otherwise rebuild the
 * remaining-points message from the shared data key, install it in the points
 * widget and advance the screen state to 1 then 2.
 * NOTE (same execution): no function has identical execution.  The closest
 * relatives are user_store_maps_refresh_tab and user_store_concept_art_refresh_tab (concept-art tab),
 * which share the points-message construction but use different offsets, data
 * keys and follow-up state handling.
 */
void user_store_mini_figs_refresh_tab(void *storeTab, s32 mode) {
    M2C_UNK text_build_message(s32, M2C_UNK, M2C_UNK *, s32);
    s32 effect_arena_alloc(M2C_UNK, M2C_UNK *, s32);
    s32 get_spendable_points();
    M2C_UNK user_list_set_enabled(void *);
    M2C_UNK user_list_set_disabled(void *);
    M2C_UNK set_widget_text_object(s32, s32);
    s32 text_init_alias(s32, M2C_UNK *, s32);
    s32 textBuffer;
    s32 messageText;
    s32 spendablePoints;
    s32 pointsWidget;

    M2C_FIELD(storeTab, s32 *, MINI_FIGS_EFFECT_STATE) = 0;
    user_list_set_enabled(storeTab + MINI_FIGS_STORE_SELECT_LIST_B);
    user_list_set_disabled(storeTab + MINI_FIGS_STORE_SELECT_LIST_A);
    if (mode != 0) {
        M2C_FIELD(storeTab, s8 *, MINI_FIGS_EFFECT_EXIT_RESET_FLAG) = 0;
        M2C_FIELD(storeTab, s8 *, MINI_FIGS_EFFECT_DRAW_GATE) = 1;
        return;
    }
    textBuffer = effect_arena_alloc(12, &g_mini_figs_data_key, 347);
    messageText = textBuffer;
    if (messageText != 0) {
        messageText = text_init_alias(textBuffer, &g_mini_figs_data_key, 347);
    }
    spendablePoints = get_spendable_points();
    text_build_message(messageText, 233, &g_store_mini_figs_number_format, spendablePoints);
    pointsWidget = M2C_FIELD(storeTab, s32 *, MINI_FIGS_EFFECT_POINTS_WIDGET);
    if (pointsWidget != 0) {
        set_widget_text_object(pointsWidget, messageText);
    }
    user_store_mini_figs_set_state(storeTab, 1);
    user_store_mini_figs_set_state(storeTab, 2);
}

/* Rebuilds the mini-fig store item list: marks the current menu entries stale,
 * scans all 551 catalog objects for items of the selected kind, fills the menu
 * entries with their icons, labels and ownership state, then clamps the
 * selection and refreshes the detail panel. */
void store_mini_figs_refresh_item_list(void *arg0) {
    void *get_catalog_object(s32);
    void *get_item_catalog_object(void *);
    s32 profile_game_is_featured_thunk(u16);
    s32 profile_game_is_special(u16);
    s32 get_profile_game_group_id(u16);
    s32 collection_contains_item(s32, s32, s32);
    void catalog_icon_draw_at_slot(void *, u16, u8);
    s32 is_object_registered(s32, void *);
    u16 item_slot_tag_for_game_id(u16);
    void user_store_mini_figs_refresh_price_and_availability(void *);
    void user_store_mini_figs_position_group_panels(void *);
    void menu_tree_set_selected_child(void *, u8);
    u8 profile_card_set_background(void *, void *, s32, s32, s32);
    s32 i;
    s16 shownCount;
    void *catalogItem, *catalogRecord, *widget, *entry;
    s32 kind;
    u8 *flags;
    shownCount = 0;
    for (i = 0; i < (u8)M2C_FIELD(arg0, u32 *, 132); i++) {
        flags = M2C_FIELD(M2C_FIELD(((void **)M2C_FIELD(arg0, void **, 128))[(u8)i], void **, 0), void **, 4);
        *flags |= 2;
    }
    for (i = 0; i < 551; i++) {
        catalogItem = get_catalog_object(i);
        if (M2C_FIELD(M2C_FIELD(catalogItem, void **, 4), u8 *, 8) == 2 && M2C_FIELD(M2C_FIELD(catalogItem, void **, 8), u8 *, 92) == 11) {
            catalogRecord = get_item_catalog_object(catalogItem);
            if (!profile_game_is_featured_thunk(M2C_FIELD(M2C_FIELD(catalogRecord, void **, 4), u16 *, 4)))
                continue;
            kind = 0;
            if (profile_game_is_special(M2C_FIELD(M2C_FIELD(catalogRecord, void **, 4), u16 *, 4)))
                kind = 6;
            else
                switch (get_profile_game_group_id(M2C_FIELD(M2C_FIELD(catalogRecord, void **, 4), u16 *, 4))) {
                case 124:
                    kind = 0;
                    break;
                case 125:
                    kind = 1;
                    break;
                case 126:
                    kind = 2;
                    break;
                case 127:
                    kind = 3;
                    break;
                case 128:
                    kind = 4;
                    break;
                case 129:
                    kind = 5;
                    break;
                }
            if (kind != M2C_FIELD(arg0, s32 *, 168))
                continue;
            entry = ((void **)M2C_FIELD(arg0, void **, 128))[(u8)shownCount];
            widget = M2C_FIELD(entry, void **, 0);
            M2C_FIELD(entry, void **, 4) = catalogItem;
            M2C_FIELD(M2C_FIELD(widget, void **, 4), u8 *, 12) = 31;
            if (!M2C_FIELD(M2C_FIELD(catalogItem, void **, 8), u16 *, 104) || collection_contains_item(g_collection_manager, (s32)catalogItem, 0)) {
                catalog_icon_draw_at_slot((u8 *)M2C_FIELD(&g_item_objects, void **, 112) + 60, M2C_FIELD(M2C_FIELD(catalogRecord, void **, 4), u16 *, 4),
                              (u8)shownCount);
                M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 36) = shownCount + 940;
                flags = M2C_FIELD(widget, void **, 4);
                if (flags)
                    *flags |= 4;
                if (!is_object_registered(g_collection_manager, catalogItem))
                    M2C_FIELD(M2C_FIELD(widget, void **, 4), u8 *, 12) = 10;
            } else {
                M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 36) = item_slot_tag_for_game_id(M2C_FIELD(M2C_FIELD(catalogRecord, void **, 4), u16 *, 4));
                flags = M2C_FIELD(widget, void **, 4);
                if (flags)
                    *flags |= 4;
            }
            flags = M2C_FIELD(widget, void **, 4);
            *flags &= ~2;
            shownCount++;
        }
    }
    if (M2C_FIELD(arg0, s32 *, 172) >= shownCount)
        M2C_FIELD(arg0, s32 *, 172) = shownCount - 1;
    user_store_mini_figs_refresh_price_and_availability(arg0);
    user_store_mini_figs_position_group_panels(arg0);
    entry = ((void **)M2C_FIELD(arg0, void **, 80))[(u8)M2C_FIELD(arg0, u32 *, 168)];
    menu_tree_set_selected_child(arg0, M2C_FIELD(M2C_FIELD(M2C_FIELD(entry, void **, 0), void **, 4), u8 *, 1));
    if (M2C_FIELD(arg0, void **, 196)) {
        entry = ((void **)M2C_FIELD(arg0, void **, 128))[(u8)M2C_FIELD(arg0, u32 *, 172)];
        M2C_FIELD(arg0, u8 *, 208) = profile_card_set_background(M2C_FIELD(arg0, void **, 196), M2C_FIELD(entry, void **, 4), 0, 0, 0);
    }
}

s32 user_store_mini_figs_slot_04(void *screen) {
    s32 user_achievements_top_screen_slot_04(void *screen);
    /* Vtable slot 04 of the mini-figs store screen: while the second-pass draw
     * gate (MINI_FIGS_EFFECT_DRAW_GATE) is set the screen is not ready and this
     * frame fails; otherwise defer to the shared top-screen resource/message
     * gate.
     * NOTE (same execution): user_store_maps_slot_04, user_store_hints_slot_04
     * and user_store_concept_art_slot_04 run this same gate with a re-entry flag
     * at their own tab offsets, all forwarding to the same
     * user_achievements_top_screen_slot_04 readiness walk. */
    if (M2C_FIELD(screen, u8 *, MINI_FIGS_EFFECT_DRAW_GATE) != 0) {
        return 0;
    }
    return user_achievements_top_screen_slot_04(screen);
}

void user_store_mini_figs_slot_07(void *storeEffect) {
    s32 func_0200302c(M2C_UNK *, void *, M2C_UNK);
    M2C_UNK resource_detail_rows_build(s32, M2C_UNK, s32);
    M2C_UNK resource_detail_widget_clear(s32);
    M2C_UNK user_achievements_top_screen_slot_07(void *);
    extern M2C_UNK user_store_mini_figs_rows_refresh_callback;
    s32 widgetBase;
    void *iconWidget;

    /* Regenerate the mini-figs store's unit-icon widget when the draw gate is set:
     * clear it, build RESOURCE_DETAIL_ROW_COUNT rows over the store effect, then
     * seed the unit-id count, the g_unit_icon_ids table and the icon anim base;
     * clear the gate and run the shared achievements top-screen tail either way.
     * NOTE (same execution): the clear / rows-build / count / ids / anim-base
     * sequence is the same as customize_army_unit_icon_menu_init (main_020B84AC),
     * which adds a two-handle guard and a one-shot flag and omits the tail. */
    if (M2C_FIELD(storeEffect, u8 *, MINI_FIGS_EFFECT_DRAW_GATE) != 0) {
        resource_detail_widget_clear(M2C_FIELD(&g_item_objects, s32 *, 112) + 60);
        widgetBase = M2C_FIELD(&g_item_objects, s32 *, 112) + 60;
        resource_detail_rows_build(widgetBase, RESOURCE_DETAIL_ROW_COUNT, func_0200302c(&user_store_mini_figs_rows_refresh_callback, storeEffect, 0));
        iconWidget = M2C_FIELD(&g_item_objects, s32 *, 112) + 60;
        M2C_FIELD(iconWidget, s16 *, RESOURCE_DETAIL_ICON_COUNT) = UNIT_ICON_ID_COUNT;
        M2C_FIELD(iconWidget, M2C_UNK **, RESOURCE_DETAIL_ICON_IDS) = &g_unit_icon_ids;
        M2C_FIELD(iconWidget, s32 *, RESOURCE_DETAIL_ANIM_BASE) = UNIT_ICON_ANIM_BASE;
        M2C_FIELD(storeEffect, u8 *, MINI_FIGS_EFFECT_DRAW_GATE) = 0U;
    }
    user_achievements_top_screen_slot_07(storeEffect);
}

#pragma cplusplus on
/* Links up to four menu nodes from the g_item_objects table into the chain headed
 * by self, comparing the two chains level by level with menu_tree_compare and
 * menu_tree_link_reverse, then marks self (+216, +11) and the node at self+196 dirty.
 * The four-level {m3(), menu_tree_compare, m3()} walk is the same execution as
 * menu_tree_link_chain (Menu_LinkNodes), menu_tree_refresh and the shop-menu family
 * (user_store_concept_art_link_menu_chain, ...): only the vtable node class and the dirty-flag field
 * offsets (+216/+196 here vs +11/+92 there) differ, so none is byte-identical. */
extern "C" void user_store_mini_figs_link_menu_chain(void *self) {
    void *itemNode;
    void *selfNode;
    s32 expanded;
    s32 itemIndex;
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_reverse(void *, void *, s32);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    selfNode = self;
    itemIndex = *(s32 *)((u8 *)selfNode + 24);
    itemNode = itemIndex < 98 ? *(void **)((u8 *)&g_item_objects + itemIndex * 4) : NULL;
    expanded = (*(u8 *)((u8 *)selfNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(selfNode, itemNode, expanded, 1);
    if (((MenuTreeNode *)selfNode)->m3() == 0)
        goto tail;
    if (itemNode == NULL)
        goto nchain;
    itemNode = ((MenuTreeNode *)itemNode)->m3();
    selfNode = ((MenuTreeNode *)selfNode)->m3();
    expanded = (*(u8 *)((u8 *)selfNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(selfNode, itemNode, expanded, 1);
    if (((MenuTreeNode *)selfNode)->m3() == 0)
        goto tail;
    if (itemNode == NULL)
        goto b6c;
    itemNode = ((MenuTreeNode *)itemNode)->m3();
    selfNode = ((MenuTreeNode *)selfNode)->m3();
    expanded = (*(u8 *)((u8 *)selfNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(selfNode, itemNode, expanded, 1);
    if (((MenuTreeNode *)selfNode)->m3() == 0)
        goto tail;
    if (itemNode == NULL)
        goto b2c;
    itemNode = ((MenuTreeNode *)itemNode)->m3();
    selfNode = ((MenuTreeNode *)selfNode)->m3();
    expanded = (*(u8 *)((u8 *)selfNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(selfNode, itemNode, expanded, 1);
    if (((MenuTreeNode *)selfNode)->m3() == 0)
        goto tail;
    if (itemNode == NULL)
        goto b1a;
    selfNode = ((MenuTreeNode *)selfNode)->m3();
    menu_tree_link_reverse(selfNode, ((MenuTreeNode *)itemNode)->m3(), 1);
    goto tail;
b1a:
    selfNode = ((MenuTreeNode *)selfNode)->m3();
    menu_tree_link_reverse(selfNode, NULL, 1);
    goto tail;
b2c:
    itemNode = ((MenuTreeNode *)selfNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuTreeNode *)itemNode)->m3() != 0)
        menu_tree_link_reverse(((MenuTreeNode *)itemNode)->m3(), NULL, 1);
    goto tail;
b6c:
    itemNode = ((MenuTreeNode *)selfNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuTreeNode *)itemNode)->m3() == 0)
        goto tail;
    itemNode = ((MenuTreeNode *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuTreeNode *)itemNode)->m3() == 0)
        goto tail;
    menu_tree_link_reverse(((MenuTreeNode *)itemNode)->m3(), NULL, 1);
    goto tail;
nchain:
    itemNode = ((MenuTreeNode *)selfNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuTreeNode *)itemNode)->m3() == 0)
        goto tail;
    itemNode = ((MenuTreeNode *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuTreeNode *)itemNode)->m3() == 0)
        goto tail;
    itemNode = ((MenuTreeNode *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuTreeNode *)itemNode)->m3() == 0)
        goto tail;
    menu_tree_link_reverse(((MenuTreeNode *)itemNode)->m3(), NULL, 1);
tail:
    *(u8 *)((u8 *)self + 216) = 1;
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
    *(u8 *)((u8 *)self + 11) = 1;
    itemNode = *(void **)((u8 *)self + 196);
    if (itemNode != NULL)
        *(u8 *)((u8 *)itemNode + 11) = 1;
}
#pragma cplusplus off
