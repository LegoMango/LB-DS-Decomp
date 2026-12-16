/* 19 functions from 0x020CEE4C to 0x020CFE24 (main), found by ds-decomp. */
#include "common.h"
#include "store_item_catalog_vtbl.h"

#pragma cplusplus on
typedef StoreItemCatalogVtbl VtblD1744;
#pragma cplusplus off

#pragma thumb on
void user_store_mini_figs_buy_item(void *storeTab) {
    extern s32 g_collection_manager;
    s32 get_spendable_points(void);
    void user_store_mini_figs_confirm_purchase(void *, void *);
    void set_widget_text_id(void *, int);
    extern char data_0214e798[], data_0214e7a0[], data_0214e7a4[], data_0214e7b0[];
    u32 choices[18], nameWidget[24], itemNameText[3], pathPrefix[3], pathArchive[3], pathHead[3], pathSuffix[3], bgPath[3];
    void *item, *catalog;
    u16 price;
    /* Open the yes/no "buy this item?" dialog for the highlighted mini-fig when it is
       for sale, not yet owned and affordable. Same execution as
       user_store_concept_art_buy_item, show_item_registration_dialog and user_store_tab_buy_item, which build
       the same dialog for the other store tabs with their own strings. */
    item = M2C_FIELD(M2C_FIELD(M2C_FIELD(storeTab, void **, MINI_FIGS_STORE_ENTRY_LIST), void **, (u32)(M2C_FIELD(storeTab, u32 *, MINI_FIGS_STORE_SELECTED_ID) << 24) >> 22), void **, MINI_FIGS_STORE_ENTRY_ITEM);
    if (item && M2C_FIELD(M2C_FIELD(item, void **, STORE_ITEM_INFO), u16 *, STORE_ITEM_PRICE) && collection_contains_item(g_collection_manager, item, 0)) {
        if (!is_object_registered(g_collection_manager, item)) {
            price = M2C_FIELD(M2C_FIELD(item, void **, STORE_ITEM_INFO), u16 *, STORE_ITEM_PRICE);
            if ((u32)price <= (u32)get_spendable_points()) {
                u32 cost;
                M2C_FIELD(storeTab, s32 *, MINI_FIGS_STORE_DIALOG_STATE) = 0;
                dialog_init(choices, storeTab, 65535);
                text_init(itemNameText);
                text_effect_init(nameWidget);
                catalog = get_item_catalog_object(item);
                set_widget_text_id(nameWidget, M2C_FIELD(M2C_FIELD(catalog, void **, 4), u16 *, 6));
                message_widget_load_text(nameWidget, itemNameText);
                cost = M2C_FIELD(M2C_FIELD(item, void **, STORE_ITEM_INFO), u16 *, STORE_ITEM_PRICE);
                M2C_FIELD(choices, u16 *, 24) = 65535;
                text_build_message(choices + 11, STORE_BUY_MESSAGE_ID, data_0214e798, text_get_data(itemNameText), cost);
                dialog_add_choice(choices, STORE_BUY_CHOICE_YES, 0, 0);
                dialog_add_choice(choices, STORE_BUY_CHOICE_NO, 1, 2);
                dialog_set_callback(choices, user_store_mini_figs_confirm_purchase);
                text_load_from_string(pathPrefix, data_0214e7a0);
                text_load_from_string(pathArchive, data_0214e7a4);
                text_concat(pathHead, pathPrefix, pathArchive);
                text_load_from_string(pathSuffix, data_0214e7b0);
                text_concat(bgPath, pathHead, pathSuffix);
                text_append(choices + 15, bgPath);
                text_free(bgPath);
                text_free(pathSuffix);
                text_free(pathHead);
                text_free(pathArchive);
                text_free(pathPrefix);
                M2C_FIELD(storeTab, s32 *, MINI_FIGS_STORE_DIALOG) = get_or_create_dialog_screen(choices);
                user_text_widget_slot_00(nameWidget);
                text_free(itemNameText);
                text_free(choices + 15);
                text_free(choices + 11);
            }
        }
    }
}

/* Buy-confirmation callback for the mini-figs store tab. On "yes" it registers the
 * highlighted mini-fig item and its catalogue object with the collection manager,
 * deducts the price from the spendable points, bumps the item's flag and commits the
 * changes, then refreshes the tab; on "no" (or any other answer) it only rebuilds the
 * menu chain.
 * NOTE (same execution): no byte-for-byte twin. user_store_maps_confirm_purchase,
 * user_store_concept_art_confirm_purchase and item_registration_confirm_callback do the
 * same job with their own tab/page offsets (85% similar), so they are not identical. */
void user_store_mini_figs_confirm_purchase(void *storeTab, void *dialog) {
    extern s32 g_collection_manager;
    void *item;
    s32 manager;
    u16 price;
    s32 manager2;
    u32 index;
    s32 selector;
    if (M2C_FIELD(dialog, s32 *, DIALOG_OWNER) != M2C_FIELD(storeTab, s32 *, MINI_FIGS_STORE_DIALOG))
        return;
    selector = M2C_FIELD(dialog, s32 *, DIALOG_SELECTION);
    switch (selector) {
    case 0:
        index = (u32)(M2C_FIELD(storeTab, u32 *, MINI_FIGS_STORE_SELECTED_ID) << 24) >> 22;
        item = M2C_FIELD(M2C_FIELD(storeTab, void **, MINI_FIGS_STORE_ENTRY_LIST), void **, index);
        item = M2C_FIELD(item, void **, MINI_FIGS_STORE_ENTRY_ITEM);
        mark_object_registered(g_collection_manager, item);
        manager = g_collection_manager;
        mark_object_registered(manager, get_item_catalog_object(item));
        price = M2C_FIELD(M2C_FIELD(item, void **, STORE_ITEM_INFO), u16 *, STORE_ITEM_PRICE);
        set_spendable_points((u16)(get_spendable_points() - price));
        manager2 = g_collection_manager;
        set_object_registered(manager2, item, (u8)(is_object_registered(manager2, item) + 1));
        collection_commit_flags(g_collection_manager);
        if (settings_reload_and_stop_stream(0) != 0 && show_default_bg_dialog(storeTab) != 0)
            return;
        user_store_mini_figs_refresh_tab(storeTab, 1);
        break;
    case 1:
    default:
        break;
    }
    item_menu_rebuild_chain(M2C_FIELD(storeTab, void **, MINI_FIGS_STORE_DIALOG));
    M2C_FIELD(storeTab, s32 *, MINI_FIGS_STORE_DIALOG) = 0;
}

/* Forward a mini-figs detail-row refresh to the store tab with the deferred-update flag cleared.
 * NOTE (same execution): user_store_maps_refresh_tab_callback and user_store_hints_rows_refresh_callback
 * forward (tab, 0) to their own tab refresh functions; world_view_selection_bucket_init has the same shape. */
void user_store_mini_figs_rows_refresh_callback(M2C_UNK storeTab) {
    M2C_UNK user_store_mini_figs_refresh_tab(M2C_UNK, M2C_UNK);
    user_store_mini_figs_refresh_tab(storeTab, 0);
}

void user_store_mini_figs_slot_08(void *screen) {
    M2C_UNK user_screen_type_slot_08(void);
    M2C_UNK ui_manager_set_active_widget(void *);
    void widget_group_set_entry(void *, u8, void *, s32, s32);
    M2C_UNK user_store_mini_figs_refresh_tab(M2C_UNK, M2C_UNK);
    extern M2C_UNK user_store_mini_figs_item_action;

    /* Initialize page 8 ("slot 08") of the mini-figs store tab: run the shared
       screen setup, walk the tab's item list and route each item's widget into
       the group chosen by its item id; kind-1 items get user_store_mini_figs_item_action as their
       action callback, then the tab is finalized. Same execution as
       user_build_tab_slot_08, user_info_tab_slot_08 and
       user_customize_army_slot_08, which walk the same list with different ids. */
    void *group191;
    void *group184;
    u32 itemIndex;
    u32 byteOffset;
    void *item;
    void *itemInfo;
    u16 itemId;
    u32 itemKind;
    void *itemList;

    user_screen_type_slot_08();
    itemList = *(void **)((u8 *)screen + 28);
    itemIndex = 0;
    if (itemIndex < (u32) * (u8 *)((u8 *)itemList + 2)) {
        group191 = screen;
        group184 = screen;
        byteOffset = itemIndex;
        group191 = (u8 *)screen + 112;
        group184 = (u8 *)screen + 64;
        do {
            item = *(void **)((u8 *)itemList + byteOffset + 12);
            itemInfo = *(void **)((u8 *)item + 4);
            if (itemInfo != 0) {
                itemId = *(u16 *)((u8 *)itemInfo + 2);
            } else {
                itemId = 65535;
            }
            if (itemId != 65535) {
                switch (itemId) {
                case 34:
                    *(void **)((u8 *)screen + 220) = item;
                    break;
                case 238:
                    *(void **)((u8 *)screen + 164) = item;
                    break;
                case 542:
                    *(void **)((u8 *)screen + 160) = item;
                    break;
                case 45:
                    *(void **)((u8 *)screen + 184) = item;
                    break;
                case 46:
                    *(void **)((u8 *)screen + 192) = item;
                    break;
                case 36:
                    *(void **)((u8 *)screen + 188) = item;
                    break;
                case 184:
                case 185:
                case 186:
                case 187:
                case 188:
                case 189:
                case 190:
                    widget_group_set_entry(group184, (u8)(itemId - 184), item, itemId - 184, 0);
                    break;
                case 191:
                case 192:
                case 193:
                case 194:
                case 195:
                case 196:
                case 197:
                case 198:
                case 199:
                case 200:
                case 201:
                case 202:
                case 203:
                case 204:
                case 205:
                case 206:
                case 207:
                case 208:
                case 209:
                case 210:
                case 211:
                case 212:
                case 213:
                case 214:
                case 215:
                    widget_group_set_entry(group191, (u8)(itemId - 191), item, itemId - 191, 0);
                    break;
                }

                itemList = *(void **)((u8 *)screen + 28);
                item = *(void **)((u8 *)itemList + byteOffset + 12);
                itemInfo = *(void **)((u8 *)item + 4);
                if (itemInfo != 0) {
                    itemKind = (u32)(*(u8 *)itemInfo << 24) >> 28;
                } else {
                    itemKind = 14;
                }
                if (itemKind == 1) {
                    *(void **)((u8 *)item + 8) = &user_store_mini_figs_item_action;
                }
            }
            itemList = *(void **)((u8 *)screen + 28);
            itemIndex++;
            byteOffset += 4;
        } while (itemIndex < (u32) * (u8 *)((u8 *)M2C_FIELD(screen, void **, 28) + 2));
    }
    user_store_mini_figs_refresh_tab((M2C_UNK)screen, 1);
    ui_manager_set_active_widget(screen);
}

/*
 * Input/action callback installed at +56 on the mini-figs store effect: when a kind-0
 * menu event has its three gate flags clear and carries the relink command, it rebuilds
 * the tab's menu chain through user_store_mini_figs_link_menu_chain and reports handled.
 * NOTE (same execution): user_store_concept_art_input_handler, user_store_maps_node_action,
 * user_store_hints_submenu_handler, func_020d2a84 and func_020d7dbc use the identical
 * kind/flag/command gate with a different relink callback.
 */
s32 user_store_mini_figs_input_handler(void *event, M2C_UNK menuObj) {
    M2C_UNK user_store_mini_figs_link_menu_chain(M2C_UNK);
    s32 handled;
    u8 flagB;

    handled = 0;
    if ((M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == ITEM_EVT_KIND) && (M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_A) == 0)) {
        flagB = M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_B);
        if ((flagB == 0) && ((flagB != 0) || (M2C_FIELD(event, u16 *, ITEM_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, ITEM_EVT_CMD) == STORE_ACTION_RELINK)) {
            user_store_mini_figs_link_menu_chain(menuObj);
            handled = 1;
        }
    }
    return handled;
}

s32 user_store_mini_figs_slot_12(void *effect, s32 active) {
    M2C_UNK menu_clear_row_if_visible(s32, M2C_UNK, M2C_UNK);
    M2C_UNK resource_detail_widget_clear(s32);
    extern s32 g_game_state_root;
    extern M2C_UNK g_item_objects;

    /* Deactivate the mini-figs store effect: clear the dialog answer, tear down the
     * shared resource-detail widget when an exit reset is pending, and clear this
     * tab's menu row; always returns 1. NOTE (same execution): no byte-identical
     * twin; user_store_hints_slot_12 and user_store_maps_slot_12 run the same clear
     * / detail-teardown skeleton with their own field offsets and no menu-row clear. */
    if (active == 0) {
        M2C_FIELD(effect, s32 *, MINI_FIGS_STORE_DIALOG_STATE) = 0;
        if (M2C_FIELD(effect, u8 *, MINI_FIGS_EFFECT_EXIT_RESET_FLAG) != 0) {
            resource_detail_widget_clear(M2C_FIELD(&g_item_objects, s32 *, STORE_SCREEN_CONTAINER) + STORE_DETAIL_WIDGET);
        }
        menu_clear_row_if_visible(g_game_state_root, MINI_FIGS_STORE_DEACTIVATE_ROW, 1);
    }
    return 1;
}

/* Handle a confirmed selection on a mini-figs store item: when menu input reports
 * a selection, read the highlighted item's catalogue id and open its buy dialog,
 * relink the menu, or select an entry in one of the two panel groups (the second
 * group also swaps the profile card's background art). NOTE (same execution):
 * no byte-for-byte twin is known; the menu-input / id-switch skeleton is shared
 * with user_achievements_item_action, which uses the same input status and 327 = relink case for
 * the achievements menu with its own id ranges. */
s32 user_store_mini_figs_item_action(void *item, s32 unusedArg, void *screen) {
    s32 user_button_widget_handle_input();
    void user_store_mini_figs_buy_item(void *);
    M2C_UNK user_store_mini_figs_link_menu_chain(s32);
    void user_store_mini_figs_position_group_panels(void *);
    void user_store_mini_figs_refresh_price_and_availability(void *);
    u8 profile_card_set_background(void *, void *, s32, s32, s32);
    s32 result, itemId;
    void *itemInfo, *entry;
    result = 0;
    if (user_button_widget_handle_input() == 1) {
        itemInfo = M2C_FIELD(item, void **, 4);
        itemId = itemInfo ? M2C_FIELD(itemInfo, u16 *, 2) : 65535;
        if (itemId == 65535)
            return 0;
        switch (itemId) {
        case MINI_FIGS_STORE_ITEM_BUY_ID:
            user_store_mini_figs_buy_item(screen);
            result = 1;
            break;
        case MINI_FIGS_STORE_ITEM_RELINK_ID:
            user_store_mini_figs_link_menu_chain((s32)screen);
            result = 1;
            break;
        case MINI_FIGS_STORE_GROUP_A_FIRST:
        case 185:
        case 186:
        case 187:
        case 188:
        case 189:
        case MINI_FIGS_STORE_GROUP_A_LAST:
            M2C_FIELD(screen, s32 *, MINI_FIGS_STORE_GROUP_A_INDEX) = itemId - MINI_FIGS_STORE_GROUP_A_FIRST;
            user_store_mini_figs_position_group_panels(screen);
            break;
        case MINI_FIGS_STORE_GROUP_B_FIRST:
        case 192:
        case 193:
        case 194:
        case 195:
        case 196:
        case 197:
        case 198:
        case 199:
        case 200:
        case 201:
        case 202:
        case 203:
        case 204:
        case 205:
        case 206:
        case 207:
        case 208:
        case 209:
        case 210:
        case 211:
        case 212:
        case 213:
        case 214:
        case MINI_FIGS_STORE_GROUP_B_LAST:
            M2C_FIELD(screen, s32 *, MINI_FIGS_STORE_SELECTED_ID) = itemId - MINI_FIGS_STORE_GROUP_B_FIRST;
            M2C_FIELD(screen, s32 *, MINI_FIGS_STORE_GROUP_B_CONFIRMED) = M2C_FIELD(screen, s32 *, MINI_FIGS_STORE_SELECTED_ID);
            if (M2C_FIELD(screen, void **, MINI_FIGS_STORE_PROFILE_CARD) != NULL) {
                entry = M2C_FIELD(M2C_FIELD(screen, void **, MINI_FIGS_STORE_ENTRY_LIST), void **, (u32)(M2C_FIELD(screen, u32 *, MINI_FIGS_STORE_SELECTED_ID) << 24) >> 22);
                M2C_FIELD(screen, u8 *, MINI_FIGS_STORE_CARD_ART_RESULT) = profile_card_set_background(M2C_FIELD(screen, void **, MINI_FIGS_STORE_PROFILE_CARD), M2C_FIELD(entry, void **, MINI_FIGS_STORE_ENTRY_ITEM), 0, 0, 0);
            }
            user_store_mini_figs_position_group_panels(screen);
            user_store_mini_figs_refresh_price_and_availability(screen);
            break;
        }
    }
    return result;
}

#pragma thumb on
void user_store_mini_figs_slot_09(M2C_UNK screen) {
    void user_store_mini_figs_update_state(void *);
    M2C_UNK user_achievements_top_screen_slot_09(M2C_UNK *);
    M2C_UNK user_list_items_forward_update(M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK is_object_registered(M2C_UNK, M2C_UNK);
    M2C_UNK collection_contains_item(M2C_UNK, M2C_UNK, M2C_UNK);
    extern s32 g_collection_manager;
    s32 available;
    s32 owned;
    s32 affordable;
    s32 refreshFlag;
    void *item;
    u16 price;

    /* Redraw the mini-figs store tab: advance the highlight state machine, draw both
       item panels, grey the availability widget unless the selected fig is owned and
       not yet registered, then run the shared top-screen pass and clear the refresh bit.
       The top-screen pass + refresh-bit clear is the same execution as the concept-art,
       hints and maps store tab slot_09 routines and as user_achievements_top_screen_slot_09. */
    user_store_mini_figs_update_state(screen);
    if (M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) != NULL) {
        refreshFlag = (u32)(*(u8 *)M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) << 26) >> 31;
    } else {
        refreshFlag = 1;
    }
    user_list_items_forward_update((u8 *)screen + MINI_FIGS_STORE_SELECT_LIST_A, refreshFlag, screen);
    if (M2C_FIELD(screen, u8 *, MINI_FIGS_STORE_LIST_B_GATE) == 0) {
        if (M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) != NULL) {
            refreshFlag = (u32)(*(u8 *)M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) << 26) >> 31;
        } else {
            refreshFlag = 1;
        }
        user_list_items_forward_update((u8 *)screen + MINI_FIGS_STORE_SELECT_LIST_B, refreshFlag, screen);
    }
    item = *(void **)((u8 *)*(void **)((u8 *)screen + MINI_FIGS_STORE_ENTRY_LIST) + (((u32) * (u32 *)((u8 *)screen + MINI_FIGS_STORE_SELECTED_ID) << 24) >> 22));
    item = *(void **)((u8 *)item + MINI_FIGS_STORE_ENTRY_ITEM);
    available = 0;
    owned = 0;
    affordable = *(volatile s32 *)&available;
    if (item != NULL) {
        price = *(u16 *)((u8 *)M2C_FIELD(item, void **, STORE_ITEM_INFO) + STORE_ITEM_PRICE);
        if ((u32)((u32 (*)(void))get_spendable_points)() >= (u32)price) {
            affordable = 1;
        }
    }
    if (affordable != 0) {
        if (collection_contains_item(g_collection_manager, item, 0) != 0) {
            owned = 1;
        }
    }
    if (*(volatile s32 *)&owned != 0) {
        if (is_object_registered(g_collection_manager, item) == 0) {
            *(volatile s32 *)&available = 1;
        }
    }
    {
        void *availabilityWidget = M2C_FIELD(screen, void **, MINI_FIGS_STORE_AVAIL_WIDGET);
        if (*(volatile s32 *)&available != 0) {
            M2C_FIELD(M2C_FIELD(availabilityWidget, void **, 4), u8 *, 0) &= ~STORE_AVAIL_GREY_FLAG;
        } else {
            M2C_FIELD(M2C_FIELD(availabilityWidget, void **, 4), u8 *, 0) |= STORE_AVAIL_GREY_FLAG;
        }
    }
    user_achievements_top_screen_slot_09(screen);
    *(u8 *)*(void **)((u8 *)screen + USER_TAB_FLAGS_OBJ) &= ~USER_TAB_UI_REFRESH_BIT;
}
/* Applies a refresh command to the mini-figs store effect and records it at
 * MINI_FIGS_EFFECT_STATE: 1 enables the second list and greys the availability
 * widget, 2 confirms the first group's selection and registers the "store
 * minifigs" display object, 3 disables the second list and clears the grey flag.
 * NOTE (same execution): the state-machine shape is shared with
 * set_customize_army_state, customize_army_update_state and destroy_units_objective_check_query_entity (different offsets). */
void user_store_mini_figs_set_state(void *effect, s32 command) {
    M2C_UNK display_object_register(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32, M2C_UNK *);
    void store_mini_figs_refresh_item_list(void *);
    M2C_UNK user_list_set_enabled(void *);
    M2C_UNK user_list_set_disabled(s32);
    extern M2C_UNK g_store_mini_figs_display_name;
    u8 *grey_flag;
    u8 *grey_flag_2;
    switch (command) {
    case 1:
        user_list_set_enabled(effect + MINI_FIGS_STORE_SELECT_LIST_B);
        grey_flag = M2C_FIELD(M2C_FIELD(effect, void **, MINI_FIGS_STORE_GROUP_B_PANEL), u8 **, 4);
        *grey_flag |= STORE_AVAIL_GREY_FLAG;
        break;
    case 2:
        M2C_FIELD(effect, s32 *, MINI_FIGS_STORE_GROUP_A_CONFIRMED) = M2C_FIELD(effect, s32 *, MINI_FIGS_STORE_GROUP_A_INDEX);
        store_mini_figs_refresh_item_list(effect);
        display_object_register(5, 0, 0, 0, 0, M2C_FIELD(effect, s32 *, MINI_FIGS_EFFECT_DATA), &g_store_mini_figs_display_name);
        break;
    case 3:
        user_list_set_disabled(effect + MINI_FIGS_STORE_SELECT_LIST_B);
        grey_flag_2 = M2C_FIELD(M2C_FIELD(effect, void **, MINI_FIGS_STORE_GROUP_B_PANEL), u8 **, 4);
        *grey_flag_2 &= ~STORE_AVAIL_GREY_FLAG;
        break;
    }
    M2C_FIELD(effect, s32 *, MINI_FIGS_EFFECT_STATE) = command;
}

// Same execution as user_store_maps_refresh_price_and_availability / user_store_concept_art_refresh_price_and_availability: price/cost check, then the
// two enable-flag updates on arg0+184 and arg0+192, then the shortfall text.
void user_store_mini_figs_refresh_price_and_availability(void *arg0)
{
  extern s32 g_collection_manager;
  extern char g_store_mini_figs_number_format[];
  u8 str1[12];
  s32 *new_var;
  u8 str2[12];
  s32 enabled1;
  s32 enabled2;
  s32 check1;
  s32 check2;
  u32 cost;
  u32 diff;
  u32 c;
  volatile u8 *p;
  void *item;
  item = *((void **) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 128)))) + (((u32) ((*((u32 *) (((s8 *) arg0) + 172))) << 24)) >> 22))))) + 4));
  if (*((void **) (((s8 *) arg0) + 184)))
  {
    text_init(str1);
    text_build_message(str1, 179, g_store_mini_figs_number_format, *((u16 *) (((s8 *) (*((void **) (((s8 *) item) + 8)))) + 104)));
    set_widget_text_object(*((s32 *) (((s8 *) arg0) + 184)), str1);
    text_free(str1);
  }
  if (*((void **) (((s8 *) arg0) + 192)))
  {
    enabled1 = 0;
    check1 = 0;
    cost = *((u16 *) (((s8 *) (*((void **) (((s8 *) item) + 8)))) + 104));
    if (((u32) get_spendable_points() >= cost) && collection_contains_item(g_collection_manager, item, check1))
    {
      check1 = 1;
    }
    new_var = &enabled1;
    if (check1 && (!is_object_registered(g_collection_manager, item)))
    {
      enabled1 = 1;
    }
    c = *((u32 *) (((s8 *) arg0) + 184));
    if (*new_var)
    {
      p = *((u8 **) (((s8 *) c) + 4));
      *p &= ~2;
    }
    else
    {
      p = *((u8 **) (((s8 *) c) + 4));
      *p |= 2;
    }
    new_var = &enabled2;
    enabled2 = 0;
    check2 = 0;
    cost = *((u16 *) (((s8 *) (*((void **) (((s8 *) item) + 8)))) + 104));
    if ((((u32) get_spendable_points()) < cost) && collection_contains_item(g_collection_manager, item, check2))
    {
      check2 = 1;
    }
    if (check2 && (!is_object_registered(g_collection_manager, item)))
    {
      enabled2 = 1;
    }
    c = *((u32 *) (((s8 *) arg0) + 192));
    if (*new_var)
    {
      p = *((u8 **) (((s8 *) c) + 4));
      *p &= ~2;
    }
    else
    {
      p = *((u8 **) (((s8 *) c) + 4));
      *p |= 2;
    }
    cost = *((u16 *) (((s8 *) (*((void **) (((s8 *) item) + 8)))) + 104));
    if ((u32) get_spendable_points() < cost)
    {
      text_init(str2);
      cost = *((u16 *) (((s8 *) (*((void **) (((s8 *) item) + 8)))) + 104));
      diff = cost - ((u32) get_spendable_points());
      text_build_message(str2, (diff == 1) ? (181) : (180), g_store_mini_figs_number_format, diff);
      set_widget_text_object(*((s32 *) (((s8 *) arg0) + 192)), str2);
      text_free(str2);
    }
  }
}

/* Place each of the mini-figs store tab's two group panels at the screen position
 * of its currently selected item, nudged two pixels up-left. The selected menu
 * element's screen point is read into a point2d via menu_element_get_screen_point,
 * both coordinates are decremented, and the result is passed to the panel widget's
 * set-position virtual method (vtable slot +16).
 * NOTE (same execution): the point2d_init -> menu_element_get_screen_point ->
 * vtable+16 position pattern is also used by the user pause-menu layout in
 * main_020D6184.c (user_pause_menu_node_refresh and its slot_09); this routine is
 * distinct in that it subtracts 2 from both coordinates and drives the store tab's
 * two group panels, so it is not byte-identical to those. */
void user_store_mini_figs_position_group_panels(void *storeTab) {
    void point2d_init(void *);
    int menu_element_get_screen_point(void *, void *);
    s16 screenPoint[4];
    point2d_init(screenPoint);
    if (M2C_FIELD(storeTab, void **, MINI_FIGS_STORE_GROUP_A_PANEL) != 0) {
        menu_element_get_screen_point(
            M2C_FIELD(M2C_FIELD(M2C_FIELD(storeTab, void **, MINI_FIGS_STORE_GROUP_A_LIST), void **, ((u32)M2C_FIELD(storeTab, u32 *, MINI_FIGS_STORE_GROUP_A_INDEX) << 24) >> 22), void **, 0), screenPoint);
        screenPoint[2] -= 2;
        screenPoint[3] -= 2;
        ((int (*)(void *, void *))M2C_FIELD(*(void **)M2C_FIELD(storeTab, void **, MINI_FIGS_STORE_GROUP_A_PANEL), void **, 16))(M2C_FIELD(storeTab, void **, MINI_FIGS_STORE_GROUP_A_PANEL), screenPoint);
    }
    if (M2C_FIELD(storeTab, void **, MINI_FIGS_STORE_GROUP_B_PANEL) != 0) {
        menu_element_get_screen_point(
            M2C_FIELD(M2C_FIELD(M2C_FIELD(storeTab, void **, MINI_FIGS_STORE_ENTRY_LIST), void **, ((u32)M2C_FIELD(storeTab, u32 *, MINI_FIGS_STORE_SELECTED_ID) << 24) >> 22), void **, 0), screenPoint);
        screenPoint[2] -= 2;
        screenPoint[3] -= 2;
        ((int (*)(void *, void *))M2C_FIELD(*(void **)M2C_FIELD(storeTab, void **, MINI_FIGS_STORE_GROUP_B_PANEL), void **, 16))(M2C_FIELD(storeTab, void **, MINI_FIGS_STORE_GROUP_B_PANEL), screenPoint);
    }
}

void user_store_mini_figs_update_state(void *storeEffect) {
    void user_store_mini_figs_set_state(void *, s32);
    s32 confirmedIndex;

    /* Drives the mini-figs store refresh state machine: from the initial or disabled
     * state it enables the second selection list unless a valid group-A item is already
     * confirmed (-1 means none), from the enabled state it confirms the selection, and
     * the confirmed state waits. NOTE (same execution): customize_army_update_state and
     * destroy_units_objective_check_query_entity run this same state-machine skeleton
     * with different offsets and widgets, so no byte-identical whole-function twin exists. */
    switch (M2C_FIELD(storeEffect, u32 *, MINI_FIGS_EFFECT_STATE)) {
    case MINI_FIGS_STATE_INITIAL:
    case MINI_FIGS_STATE_DISABLE_LIST:
        confirmedIndex = M2C_FIELD(storeEffect, s32 *, MINI_FIGS_STORE_GROUP_A_CONFIRMED);
        if (M2C_FIELD(storeEffect, s32 *, MINI_FIGS_STORE_GROUP_A_INDEX) == confirmedIndex) {
            if (confirmedIndex != -1)
                return;
        }
        user_store_mini_figs_set_state(storeEffect, MINI_FIGS_STATE_ENABLE_LIST);
        break;
    case MINI_FIGS_STATE_ENABLE_LIST:
        user_store_mini_figs_set_state(storeEffect, MINI_FIGS_STATE_CONFIRM);
        break;
    case MINI_FIGS_STATE_CONFIRM:
        break;
    }
}

/* Vtable slot 03: return the mini-figs store tab's profile-card object. */
void *user_store_mini_figs_slot_03(void *storeTab) {
    return M2C_FIELD(storeTab, void **, MINI_FIGS_STORE_PROFILE_CARD);
}

/* Initialize the movies-store submenu effect: base-init it as item-object 72,
 * install its slot-callback table, clear the top-screen/menu-node/widget slots and
 * the selected row, link a freshly created item-19 top screen, and install the
 * movies input handler. NOTE (same execution): the base-init / vtable / clear-fields /
 * create-top-screen / install-handler skeleton is shared with
 * user_store_concept_art_effect_init, user_store_maps_effect_init and
 * init_user_store_hints_submenu (different ids, vtables and handlers); no
 * byte-identical twin. */
void *user_store_movies_effect_init(void *effect) {
    s32 get_or_create_item19_screen(s32);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK user_store_movies_effect_class;
    extern M2C_UNK user_store_movies_input_handler;
    item_object_base_init(effect, USER_STORE_MOVIES_EFFECT_ITEM_ID, 1);
    M2C_FIELD(effect, M2C_UNK **, STORE_MOVIES_EFFECT_VTABLE) = &user_store_movies_effect_class;
    M2C_FIELD(effect, s32 *, STORE_MOVIES_EFFECT_TOP_SCREEN) = 0;
    M2C_FIELD(effect, s32 *, MENU_NODE_LINK_CHAIN) = 0;
    M2C_FIELD(effect, s32 *, STORE_SCREEN_LIST_WIDGET) = 0;
    M2C_FIELD(effect, s32 *, STORE_MOVIES_EFFECT_WIDGET) = 0;
    M2C_FIELD(effect, s8 *, STORE_SCREEN_SELECT_ROW) = 0;
    M2C_FIELD(effect, s32 *, STORE_MOVIES_EFFECT_TOP_SCREEN) = get_or_create_item19_screen(0);
    M2C_FIELD(effect, M2C_UNK **, STORE_MOVIES_EFFECT_HANDLER) = &user_store_movies_input_handler;
    return effect;
}

void user_store_movies_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_user_store_movies_text_path;
    TextBuffer titleText;

    /* Load "UI\\FE\\StoreMovies.bin" into a temporary TextBuffer, install it as
     * itemObject's deferred text, then free the temporary. NOTE (same execution):
     * the *_slot_06 title installers of the other user screens (e.g.
     * user_profile_card_slot_06, user_profile_select_slot_06,
     * user_cheat_keyboard_screen_slot_06) run this identical body with their own
     * path strings. */
    text_load_from_string((M2C_UNK *)&titleText, &g_user_store_movies_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

#pragma cplusplus on
extern "C" void *user_store_build_movies_submenu(void *menuNode) {
    /*
     * Movies-store submenu builder.
     * Builds or reuses item-object slot 72 as the movies submenu effect (dispensed from
     * the movie screen / menu node 52), hangs it off menuNode when the node detail asks
     * for a rebuild, then walks three levels of both menu trees emitting comparison events.
     * Same execution as user_store_build_mini_figs_submenu, user_store_build_concept_art_submenu,
     * user_store_build_submenu_49 and user_store_maps_build_submenu -- only the effect ids and data tables differ.
     */
    void *get_item_object(int);
    void *effect_alloc(int, void *, int);
    void *user_store_movies_effect_init(void *);
    int get_or_create_item19_screen(int);
    void user_store_rebuild_item_list(void *);
    void menu_tree_compare(void *, void *, int, int);
    void menu_tree_link_tail(void *, void *, int);
    extern u32 g_store_item_list_data;
    void *srcChild1, *srcChild2, *srcChild3, *menuChild1, *menuChild2, *menuChild3, *menuChild4, *nodeInfo, *menuEffect;
    menuEffect = get_item_object(72);
    if (!menuEffect) {
        menuEffect = effect_alloc(80, &g_store_item_list_data, 57);
        if (menuEffect)
            menuEffect = user_store_movies_effect_init(menuEffect);
    } else {
        M2C_FIELD(menuEffect, int *, 60) = get_or_create_item19_screen(0);
        user_store_rebuild_item_list(menuEffect);
    }
    if (menuNode) {
        nodeInfo = M2C_FIELD(menuNode, void **, 28);
        if ((nodeInfo ? M2C_FIELD(nodeInfo, u8 *, 3) : 255) == 28)
            M2C_FIELD(menuEffect, void **, 64) = menuNode;
    }
    menu_tree_compare(menuNode, menuEffect, M2C_FIELD(menuEffect, u8 *, 16) == 0, 0);
    if (((VtblD1744 *)menuEffect)->m3()) {
        if (menuNode) {
            srcChild1 = ((VtblD1744 *)menuNode)->m3();
            menuChild1 = ((VtblD1744 *)menuEffect)->m3();
            menu_tree_compare(srcChild1, menuChild1, M2C_FIELD(menuChild1, u8 *, 16) == 0, 0);
            if (((VtblD1744 *)menuChild1)->m3()) {
                if (srcChild1) {
                    srcChild2 = ((VtblD1744 *)srcChild1)->m3();
                    menuChild2 = ((VtblD1744 *)menuChild1)->m3();
                    menu_tree_compare(srcChild2, menuChild2, M2C_FIELD(menuChild2, u8 *, 16) == 0, 0);
                    if (((VtblD1744 *)menuChild2)->m3()) {
                        if (srcChild2) {
                            srcChild3 = ((VtblD1744 *)srcChild2)->m3();
                            menuChild3 = ((VtblD1744 *)menuChild2)->m3();
                            menu_tree_compare(srcChild3, menuChild3, M2C_FIELD(menuChild3, u8 *, 16) == 0, 0);
                            if (((VtblD1744 *)menuChild3)->m3()) {
                                if (srcChild3) {
                                    menuChild4 = ((VtblD1744 *)menuChild3)->m3();
                                    menu_tree_link_tail(menuChild4, ((VtblD1744 *)srcChild3)->m3(), 0);
                                } else {
                                    menu_tree_link_tail(((VtblD1744 *)menuChild3)->m3(), 0, 0);
                                }
                            }
                        } else {
                            menuChild3 = ((VtblD1744 *)menuChild2)->m3();
                            menu_tree_compare(0, menuChild3, M2C_FIELD(menuChild3, u8 *, 16) == 0, 0);
                            if (((VtblD1744 *)menuChild3)->m3()) {
                                menu_tree_link_tail(((VtblD1744 *)menuChild3)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    menuChild2 = ((VtblD1744 *)menuChild1)->m3();
                    menu_tree_compare(0, menuChild2, M2C_FIELD(menuChild2, u8 *, 16) == 0, 0);
                    if (((VtblD1744 *)menuChild2)->m3()) {
                        menuChild3 = ((VtblD1744 *)menuChild2)->m3();
                        menu_tree_compare(0, menuChild3, M2C_FIELD(menuChild3, u8 *, 16) == 0, 0);
                        if (((VtblD1744 *)menuChild3)->m3()) {
                            menu_tree_link_tail(((VtblD1744 *)menuChild3)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            menuChild1 = ((VtblD1744 *)menuEffect)->m3();
            menu_tree_compare(0, menuChild1, M2C_FIELD(menuChild1, u8 *, 16) == 0, 0);
            if (((VtblD1744 *)menuChild1)->m3()) {
                menuChild2 = ((VtblD1744 *)menuChild1)->m3();
                menu_tree_compare(0, menuChild2, M2C_FIELD(menuChild2, u8 *, 16) == 0, 0);
                if (((VtblD1744 *)menuChild2)->m3()) {
                    menuChild3 = ((VtblD1744 *)menuChild2)->m3();
                    menu_tree_compare(0, menuChild3, M2C_FIELD(menuChild3, u8 *, 16) == 0, 0);
                    if (((VtblD1744 *)menuChild3)->m3()) {
                        menu_tree_link_tail(((VtblD1744 *)menuChild3)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    return menuEffect;
}
#pragma cplusplus off

extern u32 g_store_item_list_data;
#pragma cplusplus on
extern "C" void user_store_rebuild_item_list(void *screen) {
    void user_list_clear(void *list);
    void gfx_list_init(void *, const void *, int, int);
    void gfx_list_clear(void *);
    void list_populate_from_global(void *);
    int build_item_group_list(void *, void *);
    void *is_item_selectable(void *);
    void *user_list_add_text_item(void *, void *, int, int);
    void set_widget_text_id(void *, int);
    void user_list_set_selection(void *, int, int, int);
    void ptr_array_slot_00(void *);
    u8 groupList[36], itemList[36];
    int groupIndex, itemIndex;
    void *item, *text;
    /* Rebuild a store screen's item-list widget: clear it, walk every catalog group
       and its items, append a text entry carrying each item's status label, then set
       the row selected at +76.  NOTE: no other function has this execution; the other
       two-level catalog walks only count items or pick a best one. */
    if (*(void **)((u8 *)screen + STORE_SCREEN_LIST_WIDGET)) {
        user_list_clear(*(void **)((u8 *)screen + STORE_SCREEN_LIST_WIDGET));
        gfx_list_init(groupList, &g_store_item_list_data, STORE_GROUP_LIST_KIND, 1);
        gfx_list_init(itemList, &g_store_item_list_data, STORE_ITEM_LIST_KIND, 1);
        gfx_list_clear(groupList);
        list_populate_from_global(groupList);
        groupIndex = 0;
        while (groupIndex < *(int *)(groupList + 8)) {
            item = *(void **)((u8 *)*(void **)(groupList + 4) + groupIndex * 4);
            gfx_list_clear(itemList);
            build_item_group_list(item, itemList);
            itemIndex = 0;
            while (itemIndex < *(int *)(itemList + 8)) {
                item = *(void **)((u8 *)*(void **)(itemList + 4) + itemIndex * 4);
                if (*(u8 *)((u8 *)item + STORE_ITEM_FLAG_RANK_LABEL) && is_item_selectable(item)) {
                    text = user_list_add_text_item(*(void **)((u8 *)screen + STORE_SCREEN_LIST_WIDGET), item, 0, -1);
                    switch (((VtblD1744 *)item)->m8()) {
                    case 1:
                        set_widget_text_id(text, STORE_ITEM_TEXT_RANK_1);
                        break;
                    case 2:
                        set_widget_text_id(text, STORE_ITEM_TEXT_RANK_2);
                        break;
                    case 3:
                        set_widget_text_id(text, STORE_ITEM_TEXT_RANK_3);
                        break;
                    }
                }
                if (*(u8 *)((u8 *)item + STORE_ITEM_FLAG_EXTRA_B) && *(u8 *)((u8 *)item + STORE_ITEM_FLAG_EXTRA_A) && ((VtblD1744 *)item)->m2()) {
                    text = user_list_add_text_item(*(void **)((u8 *)screen + STORE_SCREEN_LIST_WIDGET), item, 0, -1);
                    set_widget_text_id(text, STORE_ITEM_TEXT_EXTRA);
                }
                itemIndex++;
            }
            groupIndex++;
        }
        user_list_set_selection(*(void **)((u8 *)screen + STORE_SCREEN_LIST_WIDGET), *(u8 *)((u8 *)screen + STORE_SCREEN_SELECT_ROW), 0, 0);
        ptr_array_slot_00(itemList);
        ptr_array_slot_00(groupList);
    }
}
#pragma cplusplus off

#pragma cplusplus on
/* Rebuilds a user-store screen's menu tree from the linked node at +MENU_NODE_LINK_CHAIN:
 * walks up to four m3() levels emitting comparison events, links the surviving
 * tail with menu_tree_link_reverse, then marks the screen dirty and refreshes its state.
 * The three-level comparison walk has the same execution as the one in
 * user_store_concept_art_top_refresh_menu_tree, user_store_concept_art_link_menu_chain, user_store_mini_figs_link_menu_chain,
 * menu_tree_link_chain and user_store_link_menu_chain; this one differs in its
 * node lookup (+64) and in setting only the screen's MENU_NODE_DIRTY flag. */
extern "C" void user_store_refresh_menu_tree(void *arg0) {
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_reverse(void *, void *, s32);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    void *viewNode = arg0;
    void *itemNode = M2C_FIELD(arg0, void **, MENU_NODE_LINK_CHAIN);
    s32 expanded;

    expanded = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, itemNode, expanded, 1);
    if (((VtblD1744 *)viewNode)->m3() == 0)
        goto tail;
    if (itemNode == 0)
        goto chain3;
    itemNode = ((VtblD1744 *)itemNode)->m3();
    viewNode = ((VtblD1744 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, itemNode, expanded, 1);
    if (((VtblD1744 *)viewNode)->m3() == 0)
        goto tail;
    if (itemNode == 0)
        goto chain2;
    itemNode = ((VtblD1744 *)itemNode)->m3();
    viewNode = ((VtblD1744 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, itemNode, expanded, 1);
    if (((VtblD1744 *)viewNode)->m3() == 0)
        goto tail;
    if (itemNode == 0)
        goto chain1;
    itemNode = ((VtblD1744 *)itemNode)->m3();
    viewNode = ((VtblD1744 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, itemNode, expanded, 1);
    if (((VtblD1744 *)viewNode)->m3() == 0)
        goto tail;
    if (itemNode == 0)
        goto chain0;
    viewNode = ((VtblD1744 *)viewNode)->m3();
    menu_tree_link_reverse(viewNode, ((VtblD1744 *)itemNode)->m3(), 1);
    goto tail;
chain0:
    viewNode = ((VtblD1744 *)viewNode)->m3();
    menu_tree_link_reverse(viewNode, 0, 1);
    goto tail;
chain1:
    itemNode = ((VtblD1744 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (((VtblD1744 *)itemNode)->m3() == 0)
        goto tail;
    menu_tree_link_reverse(((VtblD1744 *)itemNode)->m3(), 0, 1);
    goto tail;
chain2:
    itemNode = ((VtblD1744 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (((VtblD1744 *)itemNode)->m3() == 0)
        goto tail;
    itemNode = ((VtblD1744 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (((VtblD1744 *)itemNode)->m3() == 0)
        goto tail;
    menu_tree_link_reverse(((VtblD1744 *)itemNode)->m3(), 0, 1);
    goto tail;
chain3:
    itemNode = ((VtblD1744 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (((VtblD1744 *)itemNode)->m3() == 0)
        goto tail;
    itemNode = ((VtblD1744 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (((VtblD1744 *)itemNode)->m3() == 0)
        goto tail;
    itemNode = ((VtblD1744 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (((VtblD1744 *)itemNode)->m3() == 0)
        goto tail;
    menu_tree_link_reverse(((VtblD1744 *)itemNode)->m3(), 0, 1);
tail:
    *(u8 *)((u8 *)arg0 + MENU_NODE_DIRTY) = 1;
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
}
#pragma cplusplus off

/* Sets the movies-store letter label from the highlighted item's faction/character
 * letter: look up the selected list entry, read the letter from its info record and
 * map the six recognised letters to a text id on the screen's label widget.
 * NOTE (same execution): the selected-entry and letter lookup is the same as
 * user_store_movies_set_still_path; only the label mapping differs. */
void user_store_set_item_widget_text(void *screen) {
    void set_widget_text_id(void *, s32);
    u8 selectedIndex;
    void *listWidget;
    void *item;
    s8 characterLetter;

    listWidget = M2C_FIELD(screen, void **, STORE_SCREEN_LIST_WIDGET);
    selectedIndex = M2C_FIELD(listWidget, u8 *, USER_LIST_SELECTED_INDEX);
    if (selectedIndex != USER_LIST_NONE && selectedIndex < (u32)(u8)M2C_FIELD(listWidget, u32 *, USER_LIST_HIT_COUNT))
        item = *(void **)((u8 *)M2C_FIELD(listWidget, void **, USER_LIST_ITEMS) + (selectedIndex * 4));
    else
        item = NULL;
    characterLetter = *(s8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)item + USER_LIST_ENTRY_DATA) + MOVIE_STILL_INFO_RECORD) + MOVIE_STILL_CHARACTER_LETTER);

    if (characterLetter <= STORE_LETTER_K) {
        if (characterLetter >= STORE_LETTER_I) {
            if (characterLetter == STORE_LETTER_I)
                goto c49;
            if (characterLetter == STORE_LETTER_K)
                goto c4b;
            return;
        }
        if (characterLetter <= STORE_LETTER_E) {
            if (characterLetter >= STORE_LETTER_A) {
                if (characterLetter == STORE_LETTER_A)
                    goto c41;
                if (characterLetter == STORE_LETTER_E)
                    goto c45;
            }
        }
        return;
    }
    if (characterLetter <= STORE_LETTER_P) {
        if (characterLetter == STORE_LETTER_P)
            goto c50;
        return;
    }
    if (characterLetter == STORE_LETTER_W)
        goto c57;
    return;
c4b:
    set_widget_text_id(M2C_FIELD(screen, void **, MOVIE_STILL_LABEL_WIDGET), STORE_LETTER_TEXT_K);
    return;
c57:
    set_widget_text_id(M2C_FIELD(screen, void **, MOVIE_STILL_LABEL_WIDGET), STORE_LETTER_TEXT_W);
    return;
c50:
    set_widget_text_id(M2C_FIELD(screen, void **, MOVIE_STILL_LABEL_WIDGET), STORE_LETTER_TEXT_P);
    return;
c49:
    set_widget_text_id(M2C_FIELD(screen, void **, MOVIE_STILL_LABEL_WIDGET), STORE_LETTER_TEXT_I);
    return;
c45:
    set_widget_text_id(M2C_FIELD(screen, void **, MOVIE_STILL_LABEL_WIDGET), STORE_LETTER_TEXT_E);
    return;
c41:
    set_widget_text_id(M2C_FIELD(screen, void **, MOVIE_STILL_LABEL_WIDGET), STORE_LETTER_TEXT_A);
    return;
}
