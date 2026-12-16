/* User store screens (0x020CCEA4-0x020CDE84): the hints tab (item preview and
 * refresh, top screen and its text widgets) and the maps tab (tab effect, item
 * list, resource-detail panel, buy dialog and submenu chain). */
#include "common.h"
#include "menu_node.h"

#pragma thumb on

/* Rebuilds the store-hints screen when the highlighted item changes: checks
 * whether that item is owned/unlocked, toggles bit 2 of the button flag byte,
 * and loads the item's background art (or a blank-placeholder path) into the
 * details panel before refreshing it. The "get selected item" block is repeated
 * verbatim three times; this handler has the same execution shape as
 * user_store_concept_art_slot_09 (which resolves text names instead of ids). */
void user_store_hints_slot_09(void *screen) {
    s32 collection_contains_item(s32, void *, s32);
    int get_spendable_points(void);
    void text_format(void *, void *, void *);
    u32 get_item_catalog_id_hints(void *);
    int text_load_from_string(int *, int *);
    int user_store_hints_set_top_screen_name_text(void *, int);
    void menu_tree_transfer_request_checked(void *, s32);
    int text_free(int *);
    void item_slot_list_refresh(void *, void *);
    void user_achievements_top_screen_slot_09(void *);
    extern s32 g_collection_manager;
    extern u8 g_store_hints_bg_path_format;
    extern u8 path_all_in_one;
    extern u8 g_store_hints_blank_art_path_format;
    extern M2C_UNK g_item_objects;

    int textBuf[10];
    int textObj[3];
    void *list;
    void *itemData;
    int available;
    u8 *listObj;
    u8 selectedIndex;
    void *selectedItem;
    u8 *flags;
    u8 flagByte;
    u32 temp;

    listObj = *(void **)((u8 *)screen + STORE_TAB_PAGE);
    selectedIndex = *(u8 *)((u8 *)listObj + STORE_PAGE_SELECTED_INDEX);
    if ((selectedIndex != STORE_PAGE_NO_SELECTION) && (selectedIndex < (u8) * (u32 *)((u8 *)listObj + STORE_PAGE_ENTRY_COUNT))) {
        selectedItem = *(void **)(*(u8 **)((u8 *)listObj + STORE_PAGE_ENTRIES) + (selectedIndex << 2));
    } else {
        selectedItem = NULL;
    }
    itemData = *(void **)((u8 *)selectedItem + STORE_ENTRY_ITEM);

    available = 0;
    if (collection_contains_item(g_collection_manager, itemData, available) == 0) {
        temp = (u32) * (u16 *)(*(u8 **)((u8 *)itemData + STORE_ITEM_INFO) + STORE_ITEM_PRICE);
        if ((u32)get_spendable_points() >= temp) {
            available = 1;
        }
    }

    temp = *(u32 *)((u8 *)screen + STORE_TAB_AVAIL_WIDGET);
    if (available == 0) {
        goto set_bit;
    }
    flags = *(u8 **)((u8 *)temp + STORE_WIDGET_FLAGS);
    flagByte = *flags;
    temp = STORE_AVAIL_GREY_FLAG;
    flagByte &= ~temp;
    *flags = flagByte;
    goto cont;

set_bit:
    flags = *(u8 **)((u8 *)temp + STORE_WIDGET_FLAGS);
    *flags = STORE_AVAIL_GREY_FLAG | *flags;

cont:
    listObj = *(void **)((u8 *)screen + STORE_TAB_PAGE);
    selectedIndex = *(u8 *)((u8 *)listObj + STORE_PAGE_SELECTED_INDEX);
    if ((selectedIndex != STORE_PAGE_NO_SELECTION) && (selectedIndex < (u8) * (u32 *)((u8 *)listObj + STORE_PAGE_ENTRY_COUNT))) {
        selectedItem = *(void **)(*(u8 **)((u8 *)listObj + STORE_PAGE_ENTRIES) + (selectedIndex << 2));
    } else {
        selectedItem = NULL;
    }

    if (*(void **)((u8 *)screen + STORE_TAB_SELECTION) == selectedItem) {
        if (*(u8 *)((u8 *)screen + STORE_TAB_NAME_TEXT_SET) != 0) {
            goto end;
        }
    }

    if ((selectedIndex != STORE_PAGE_NO_SELECTION) && (selectedIndex < (u8) * (u32 *)((u8 *)listObj + STORE_PAGE_ENTRY_COUNT))) {
        selectedItem = *(void **)(*(u8 **)((u8 *)listObj + STORE_PAGE_ENTRIES) + (selectedIndex << 2));
    } else {
        selectedItem = NULL;
    }
    *(void **)((u8 *)screen + STORE_TAB_SELECTION) = selectedItem;
    *(u16 *)((u8 *)screen + STORE_TAB_CACHED_INDEX) = *(u8 *)((u8 *)*(void **)((u8 *)screen + STORE_TAB_PAGE) + STORE_PAGE_SELECTED_INDEX);
    *(u8 *)((u8 *)screen + STORE_TAB_NAME_TEXT_SET) = 0;

    if (*(void **)((u8 *)screen + STORE_TAB_TOP_SCREEN) != NULL) {
        listObj = *(void **)((u8 *)screen + STORE_TAB_PAGE);
        selectedIndex = *(u8 *)((u8 *)listObj + STORE_PAGE_SELECTED_INDEX);
        if ((selectedIndex != STORE_PAGE_NO_SELECTION) && (selectedIndex < (u8) * (u32 *)((u8 *)listObj + STORE_PAGE_ENTRY_COUNT))) {
            selectedItem = *(void **)(*(u8 **)((u8 *)listObj + STORE_PAGE_ENTRIES) + (selectedIndex << 2));
        } else {
            selectedItem = NULL;
        }
        itemData = *(void **)((u8 *)selectedItem + STORE_ENTRY_ITEM);

        if (collection_contains_item(g_collection_manager, itemData, 0) != 0) {
            text_format(textBuf, &g_store_hints_bg_path_format, &path_all_in_one);
            *(u32 *)((u8 *)*(void **)((u8 *)screen + STORE_TAB_TOP_SCREEN) + STORE_TAB_POINTS_WIDGET) = get_item_catalog_id_hints(itemData);
        } else {
            text_format(textBuf, &g_store_hints_blank_art_path_format, &path_all_in_one);
            *(u32 *)((u8 *)*(void **)((u8 *)screen + STORE_TAB_TOP_SCREEN) + STORE_TAB_POINTS_WIDGET) = 3064;
        }

        text_load_from_string(textObj, textBuf);
        *(u8 *)((u8 *)screen + STORE_TAB_NAME_TEXT_SET) = user_store_hints_set_top_screen_name_text(*(void **)((u8 *)screen + STORE_TAB_TOP_SCREEN), (int)textObj);
        menu_tree_transfer_request_checked(*(void **)((u8 *)screen + STORE_TAB_TOP_SCREEN), *(u8 *)((u8 *)*(void **)((u8 *)screen + STORE_TAB_TOP_SCREEN) + MENU_NODE_COLLAPSED_FLAG) == 0);
        text_free(textObj);
    }

    item_slot_list_refresh(*(void **)((u8 *)&g_item_objects + STORE_SCREEN_CONTAINER) + STORE_DETAIL_WIDGET, *(void **)((u8 *)screen + STORE_TAB_PAGE));

end:
    user_achievements_top_screen_slot_09(screen);
    *(u8 *)*(void **)((u8 *)screen + USER_TAB_FLAGS_OBJ) &= ~USER_TAB_UI_REFRESH_BIT;
}

/* Refresh the hints store tab's purchase UI: read the highlighted item's price
 * from its info block, show it in the price widget, grey out the price and
 * shortfall widgets according to whether the item is affordable/owned, and show
 * the remaining-points message when the player cannot afford it.
 * Same execution as user_store_concept_art_refresh_price_and_availability and
 * user_store_maps_refresh_price_and_availability (mini-figs store); only the message-format table and the tab
 * widgets differ. */
void user_store_hints_refresh_price_and_availability(void *tab) {
    int text_init(void *);
    void text_build_message(s32, s32, void *, s32, ...);
    void set_widget_text_object(s32, s32);
    int text_free(int *);
    int get_spendable_points(void);
    s32 collection_contains_item(s32, void *, s32);
    extern M2C_UNK g_store_hints_number_format;
    extern s32 g_collection_manager;
    int priceText[3];
    int shortfallText[3];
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
        ((void (*)(void *, s32, void *, s32))text_build_message)(priceText, STORE_MSG_PRICE, &g_store_hints_number_format, (s32) * (u16 *)(*(s32 *)((u8 *)item + STORE_ITEM_INFO) + STORE_ITEM_PRICE));
        ((void (*)(s32, void *))set_widget_text_object)(*(s32 *)(tabBytes + STORE_TAB_PRICE_WIDGET), priceText);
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
            ((void (*)(void *, s32, void *, s32))text_build_message)(shortfallText, (pointsMissing == 1) ? STORE_MSG_SHORTFALL_ONE : STORE_MSG_SHORTFALL, &g_store_hints_number_format, pointsMissing);
            ((void (*)(s32, void *))set_widget_text_object)(*(s32 *)(tabBytes + STORE_TAB_SHORTFALL_WIDGET), shortfallText);
            text_free(shortfallText);
        }
    }
}

/* Vtable slot 03 (top-screen getter) of the store-hints effect: return the cached
 * shared top-screen object at STORE_TAB_TOP_SCREEN.
 * NOTE (same execution): user_store_maps_slot_03 and
 * user_store_concept_art_get_top_screen are byte-identical and return their own
 * shared top screen the same way. */
s32 user_store_hints_get_top_screen(void *effect) {
    return M2C_FIELD(effect, s32 *, STORE_TAB_TOP_SCREEN);
}

void *init_user_store_hints_top_screen(void *screen) {
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK text_init(void *);
    M2C_UNK text_clear(void *);
    extern M2C_UNK g_user_store_hints_top_vtable;
    /* Construct the cached user-store hints top screen (item-object slot 68):
     * base-init it, install the top-screen slot table, clear the item page and
     * text widget, hide the header label (TEXT_ID_NONE) and initialise the
     * embedded text object at STORE_HINTS_TOP_TEXT.
     * NOTE (same execution): init_user_store_concept_art_top_screen, init_item19_screen
     * and weapon_menu_sub_ctor share this base-init / vtable / clear / text-init /
     * text-clear skeleton; only the item id, slot table and cleared fields differ. */
    item_object_base_init(screen, USER_STORE_HINTS_TOP_SCREEN_ITEM_ID, 0);
    M2C_FIELD(screen, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_user_store_hints_top_vtable;
    M2C_FIELD(screen, s32 *, STORE_TAB_PAGE) = 0;
    M2C_FIELD(screen, s32 *, STORE_HINTS_TOP_TEXT_WIDGET) = 0;
    M2C_FIELD(screen, s32 *, STORE_HINTS_TOP_HEADER_TEXT_ID) = TEXT_ID_NONE;
    text_init(screen + STORE_HINTS_TOP_TEXT);
    text_clear(screen + STORE_HINTS_TOP_TEXT);
    return screen;
}

void user_store_hints_top_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_user_store_hints_top_text_path;
    TextBuffer titleText;

    /* Load the "UI\\FE\\StoreHintsTop.bin" title into a stack buffer, install it on
     * the item object, then free the buffer. NOTE (same execution): the title-install
     * slot_06 hooks of the other user screens run this identical body with their own
     * path strings (e.g. user_profile_select_slot_06, user_store_concept_art_slot_06). */
    text_load_from_string((M2C_UNK *)&titleText, &g_user_store_hints_top_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

#pragma cplusplus on
/*
 * Get or create the cached item-68 "user store hints" top screen, then compare
 * and reconnect up to three levels of next() children of parent and the screen.
 * Same execution as get_or_create_user_store_concept_art_top_screen,
 * get_or_create_item59_screen, get_or_create_user_store_profile_card and weapon_menu_create_sub; only
 * the cached item id, effect class/size and constructor differ.
 */
extern "C" void *get_or_create_user_store_hints_top_screen(void **parent) {
    void *get_item_object(s32);
    void *effect_alloc(s32, void *, s32);
    void *init_user_store_hints_top_screen(void *);
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK user_store_hints_top_screen_class;
    void *parentChild1, *parentChild2, *parentChild3, *screenChild1, *screenChild2, *screenChild3, *screenChild4, *screen;

    screen = get_item_object(68);
    if (!screen) {
        screen = effect_alloc(84, &user_store_hints_top_screen_class, 35);
        if (screen)
            screen = init_user_store_hints_top_screen(screen);
    }
    menu_tree_compare(parent, screen, M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (((MenuNodeVtbl *)screen)->next()) {
        if (parent) {
            parentChild1 = ((MenuNodeVtbl *)parent)->next();
            screenChild1 = ((MenuNodeVtbl *)screen)->next();
            menu_tree_compare(parentChild1, screenChild1, M2C_FIELD(screenChild1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((MenuNodeVtbl *)screenChild1)->next()) {
                if (parentChild1) {
                    parentChild2 = ((MenuNodeVtbl *)parentChild1)->next();
                    screenChild2 = ((MenuNodeVtbl *)screenChild1)->next();
                    menu_tree_compare(parentChild2, screenChild2, M2C_FIELD(screenChild2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuNodeVtbl *)screenChild2)->next()) {
                        if (parentChild2) {
                            parentChild3 = ((MenuNodeVtbl *)parentChild2)->next();
                            screenChild3 = ((MenuNodeVtbl *)screenChild2)->next();
                            menu_tree_compare(parentChild3, screenChild3, M2C_FIELD(screenChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((MenuNodeVtbl *)screenChild3)->next()) {
                                if (parentChild3) {
                                    screenChild4 = ((MenuNodeVtbl *)screenChild3)->next();
                                    menu_tree_link_tail(screenChild4, ((MenuNodeVtbl *)parentChild3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((MenuNodeVtbl *)screenChild3)->next(), 0, 0);
                                }
                            }
                        } else {
                            screenChild3 = ((MenuNodeVtbl *)screenChild2)->next();
                            menu_tree_compare(0, screenChild3, M2C_FIELD(screenChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((MenuNodeVtbl *)screenChild3)->next()) {
                                menu_tree_link_tail(((MenuNodeVtbl *)screenChild3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    screenChild2 = ((MenuNodeVtbl *)screenChild1)->next();
                    menu_tree_compare(0, screenChild2, M2C_FIELD(screenChild2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuNodeVtbl *)screenChild2)->next()) {
                        screenChild3 = ((MenuNodeVtbl *)screenChild2)->next();
                        menu_tree_compare(0, screenChild3, M2C_FIELD(screenChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((MenuNodeVtbl *)screenChild3)->next()) {
                            menu_tree_link_tail(((MenuNodeVtbl *)screenChild3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            screenChild1 = ((MenuNodeVtbl *)screen)->next();
            menu_tree_compare(0, screenChild1, M2C_FIELD(screenChild1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((MenuNodeVtbl *)screenChild1)->next()) {
                screenChild2 = ((MenuNodeVtbl *)screenChild1)->next();
                menu_tree_compare(0, screenChild2, M2C_FIELD(screenChild2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((MenuNodeVtbl *)screenChild2)->next()) {
                    screenChild3 = ((MenuNodeVtbl *)screenChild2)->next();
                    menu_tree_compare(0, screenChild3, M2C_FIELD(screenChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuNodeVtbl *)screenChild3)->next()) {
                        menu_tree_link_tail(((MenuNodeVtbl *)screenChild3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    return screen;
}
#pragma cplusplus off
void user_store_hints_top_slot_08(void *screen) {
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK ui_manager_set_active_widget(void *);
    s32 text_is_empty(void *);
    s32 textScratch[3];
    u32 index;
    u16 widgetId;
    u32 offset;
    void *itemInfo;
    void *descriptorList;
    void *textBuffer;

    /* Bind the store-hints top screen's header/text widgets from the descriptor
     * list: ids 38 and 44 cache their element into +60/+64, and id 44 also mirrors
     * the embedded text into the panel and flags the list for a UI refresh.
     * NOTE (same execution): no byte-identical twin; the walk is shared with
     * weapon_menu_bind_widgets_second_pass and user_store_concept_art_top_slot_08. */
    user_screen_type_slot_08();
    index = 0;
    if (index < *(u8 *)(*(u8 **)((u8 *)screen + USER_TAB_FLAGS_OBJ) + USER_TAB_ITEM_COUNT)) {
        offset = index * 4;
        textBuffer = (u8 *)screen + STORE_HINTS_TOP_TEXT;
        do {
            itemInfo = *(void **)((u8 *)*(void **)(*(u8 **)((u8 *)screen + USER_TAB_FLAGS_OBJ) + offset + USER_TAB_ITEM_ARRAY) + USER_TAB_ITEM_INFO);
            if (itemInfo != NULL) {
                widgetId = *(u16 *)((u8 *)itemInfo + USER_TAB_ITEM_ID);
            } else {
                widgetId = USER_TAB_INVALID_ITEM_ID;
            }
            if (widgetId != USER_TAB_INVALID_ITEM_ID) {
                text_init(textScratch);
                switch (widgetId) {
                case STORE_HINTS_BIND_HEADER_ID:
                    *(void **)((u8 *)screen + STORE_HINTS_TOP_HEADER_WIDGET) = *(void **)((u8 *)*(void **)((u8 *)screen + USER_TAB_FLAGS_OBJ) + offset + USER_TAB_ITEM_ARRAY);
                    break;
                case STORE_HINTS_BIND_TEXT_ID:
                    *(void **)((u8 *)screen + STORE_HINTS_TOP_TEXT_WIDGET) = *(void **)((u8 *)*(void **)((u8 *)screen + USER_TAB_FLAGS_OBJ) + offset + USER_TAB_ITEM_ARRAY);
                    if (text_is_empty(textBuffer) == 0) {
                        set_widget_panel_text(*(s32 *)((u8 *)screen + STORE_HINTS_TOP_TEXT_WIDGET), textBuffer);
                        descriptorList = *(void **)((u8 *)screen + USER_TAB_FLAGS_OBJ);
                        if (descriptorList != NULL) {
                            *(u8 *)descriptorList |= USER_TAB_UI_REFRESH_BIT;
                        }
                    }
                    break;
                }
                text_free(textScratch);
            }
            offset += 4;
            index++;
        } while (index < *(u8 *)(*(u8 **)((u8 *)screen + USER_TAB_FLAGS_OBJ) + USER_TAB_ITEM_COUNT));
    }
    ui_manager_set_active_widget(screen);
}

s32 user_store_hints_top_slot_12(void *screen, s32 refresh) {
    M2C_UNK set_widget_text_id();
    u8 *flags;
    void *widget;
    s32 messageId;

    /* Vtable slot 12 of the item-68 "user store hints" top screen: when entered,
     * sync the cached header widget with the screen's chosen message id: a real
     * id is shown and its grey flag cleared, while TEXT_ID_NONE greys the label.
     * NOTE (same execution): user_credits_slot_12 applies the same
     * TEXT_ID_NONE/grey-flag test around set_widget_text_id on its credits card. */
    if (refresh != 0) {
        widget = M2C_FIELD(screen, void **, STORE_HINTS_TOP_HEADER_WIDGET);
        if (widget != NULL) {
            messageId = M2C_FIELD(screen, s32 *, STORE_HINTS_TOP_HEADER_TEXT_ID);
            if (messageId != TEXT_ID_NONE) {
                set_widget_text_id(widget, messageId);
                flags = M2C_FIELD(M2C_FIELD(screen, void **, STORE_HINTS_TOP_HEADER_WIDGET), u8 **, STORE_WIDGET_FLAGS);
                *flags &= ~STORE_AVAIL_GREY_FLAG;
            } else {
                flags = M2C_FIELD(widget, u8 **, STORE_WIDGET_FLAGS);
                *flags |= STORE_AVAIL_GREY_FLAG;
            }
        }
    }
    return 1;
}

s32 user_store_hints_set_top_screen_name_text(void *screen, M2C_UNK nameText) {
    M2C_UNK set_widget_panel_text(s32, M2C_UNK);
    M2C_UNK text_append(void *, M2C_UNK);
    s32 panel;
    u8 *flags;

    /* Apply the selected item's name text to the store-hints top screen: raise the
     * tab's UI-refresh bit, append the text to the screen's text block and mirror it
     * into the cached panel widget when one is attached, returning 1 on success.
     * NOTE (same execution): no whole-function twin; the flag-raise / text-append /
     * set_widget_panel_text tail is shared with user_store_set_top_screen_name_text (which
     * additionally refreshes the menu tree) and ui_effect_set_panel_text. */
    flags = M2C_FIELD(screen, u8 **, USER_TAB_FLAGS_OBJ);
    if (flags != NULL) {
        *flags |= USER_TAB_UI_REFRESH_BIT;
    }
    text_append(screen + STORE_HINTS_TOP_TEXT, nameText);
    panel = M2C_FIELD(screen, s32 *, STORE_HINTS_TOP_TEXT_WIDGET);
    if (panel != 0) {
        set_widget_panel_text(panel, nameText);
        return 1;
    }
    return 0;
}

/* Deleting destructor (vtable slot 01) for the user-store hints top screen: free the
 * cached text buffer at STORE_HINTS_TOP_TEXT, run the shared item-object base cleanup,
 * then free the effect allocation itself. NOTE (same execution): user_store_hints_top_slot_00 does
 * the same teardown but omits the trailing effect_free; user_create_new_profile_slot_01,
 * user_cheat_keyboard_screen_slot_01, user_store_concept_art_top_slot_01 and
 * user_profile_card_slot_01 use the same free-text / cleanup / free-effect shape with
 * their own text-buffer offsets. */
s32 user_store_hints_top_slot_01(s32 itemObject) {
    M2C_UNK effect_free(s32);
    text_free(itemObject + STORE_HINTS_TOP_TEXT);
    item_object_base_cleanup(itemObject);
    effect_free(itemObject);
    return itemObject;
}

s32 user_store_hints_top_slot_00(s32 screen) {
    M2C_UNK item_object_base_cleanup(s32);
    M2C_UNK text_free(s32);
    /* Slot 00 destructor for the user-store hints top screen: release the
     * embedded text object and restore the item-object vtable via the base
     * cleanup, then hand the screen back unchanged.
     * NOTE (same execution): user_store_concept_art_top_slot_00,
     * user_cheat_keyboard_screen_slot_00 and user_background_widget_slot_00
     * share this free-text-at-offset + base-cleanup + return-self skeleton;
     * only the text offset and the cleanup helper differ. */
    text_free(screen + STORE_HINTS_TOP_TEXT);
    item_object_base_cleanup(screen);
    return screen;
}

void *user_store_maps_effect_init(void *effect) {
    s32 get_or_create_item59_screen(s32);
    M2C_UNK item_object_base_init(void *, s32, s32);
    extern M2C_UNK g_user_store_maps_vtable;
    extern M2C_UNK user_store_maps_node_action;

    /* Initializes the maps-store tab effect: installs its slot vtable, clears the
     * shared store-tab widgets/state, links the item-59 top screen and installs the
     * activation handler. NOTE (same execution): user_store_concept_art_effect_init
     * and init_user_store_hints_submenu build the same vtable / clear-fields /
     * create-top-screen / install-handler skeleton; only the item id, slot table,
     * factory and handler differ. */
    item_object_base_init(effect, USER_STORE_MAPS_EFFECT_ITEM_ID, 1);
    M2C_FIELD(effect, M2C_UNK **, STORE_MAPS_EFFECT_VTABLE) = &g_user_store_maps_vtable;
    M2C_FIELD(effect, s32 *, STORE_TAB_PAGE) = 0;
    M2C_FIELD(effect, s32 *, STORE_TAB_TITLE_WIDGET) = 0;
    M2C_FIELD(effect, s32 *, STORE_TAB_POINTS_WIDGET) = 0;
    M2C_FIELD(effect, s32 *, STORE_TAB_PRICE_WIDGET) = 0;
    M2C_FIELD(effect, s32 *, STORE_TAB_SHORTFALL_WIDGET) = 0;
    M2C_FIELD(effect, s32 *, STORE_TAB_TOP_SCREEN) = 0;
    M2C_FIELD(effect, s32 *, STORE_TAB_DIALOG) = 0;
    M2C_FIELD(effect, s16 *, STORE_TAB_SELECTION) = -1;
    M2C_FIELD(effect, s32 *, STORE_TAB_PARENT_NODE) = 0;
    M2C_FIELD(effect, u8 *, STORE_TAB_NAME_TEXT_SET) = 0;
    M2C_FIELD(effect, u8 *, STORE_TAB_REENTER_FLAG) = 0;
    M2C_FIELD(effect, s32 *, STORE_TAB_AVAIL_WIDGET) = 0;
    M2C_FIELD(effect, s16 *, STORE_TAB_CACHED_INDEX) = -1;
    M2C_FIELD(effect, s32 *, STORE_TAB_TOP_SCREEN) = get_or_create_item59_screen(0);
    M2C_FIELD(effect, M2C_UNK **, STORE_MAPS_EFFECT_HANDLER) = &user_store_maps_node_action;
    return effect;
}

/* Non-deleting destructor (vtable slot 00) of the maps-store tab effect:
 * reinstall the maps vtable, deep-clear the embedded user list at
 * STORE_MAPS_SCREEN_LIST, run the shared item-object teardown and return this
 * without freeing it. NOTE (same execution): byte-identical to
 * user_store_hints_slot_00, user_store_concept_art_slot_00 and
 * user_opponent_setup_slot_00 (only the vtable/list offsets differ);
 * user_store_maps_slot_01 runs this same sequence plus a trailing effect_free. */
void *user_store_maps_slot_00(void *effect) {
    M2C_UNK user_list_clear_deep(s32);
    extern M2C_UNK g_user_store_maps_vtable;
    M2C_FIELD(effect, M2C_UNK **, STORE_MAPS_EFFECT_VTABLE) = &g_user_store_maps_vtable;
    user_list_clear_deep(M2C_FIELD(effect, s32 *, STORE_MAPS_SCREEN_LIST));
    item_object_base_cleanup(effect);
    return effect;
}

M2C_UNK *user_store_maps_slot_01(M2C_UNK *screen) {
    M2C_UNK effect_free();
    M2C_UNK item_object_base_cleanup();
    M2C_UNK user_list_clear_deep(s32);
    extern M2C_UNK g_user_store_maps_vtable;

    /* Deleting destructor (vtable slot 1) of the maps-store tab: reinstall its slot
     * table, deep-clear the embedded user list, run the shared item-object teardown
     * and free the object. NOTE (same execution): user_store_hints_slot_01,
     * user_store_concept_art_slot_01 and user_opponent_setup_slot_01 run this same
     * sequence with different vtables/list offsets; slot_00 omits the final free. */
    M2C_FIELD(screen, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_user_store_maps_vtable;
    user_list_clear_deep(M2C_FIELD(screen, s32 *, STORE_MAPS_SCREEN_LIST));
    item_object_base_cleanup(screen);
    effect_free(screen);
    return screen;
}

#pragma thumb on
void user_store_maps_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free();
    extern M2C_UNK g_user_store_maps_text_path;
    TextBuffer titleText;

    /* Load the "UI\\FE\\StoreMaps.bin" text into a stack buffer, install it on the
     * item object, then free the buffer. NOTE (same execution): the title-install
     * slot_06 hooks of the other user screens (user_profile_select_slot_06,
     * user_store_concept_art_top_slot_06, user_score_screen_slot_06) run this
     * identical body with their own path strings. */
    text_load_from_string((M2C_UNK *)&titleText, &g_user_store_maps_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK)&titleText);
}

#pragma cplusplus on
/*
 * Builds (or reuses cached item object 65) the store submenu effect for menu
 * node 51, initializes it on allocation, hangs it off the supplied menu node
 * when that node is a type-28 entry, and walks three levels of both menu trees
 * emitting mode-0 menu_tree_compare events.
 * Same execution as user_store_build_concept_art_submenu,
 * user_store_build_submenu_49, user_store_build_mini_figs_submenu and
 * user_store_build_movies_submenu -- only the effect ids and data tables differ.
 */
extern "C" void *user_store_maps_build_submenu(void *menuNode) {
    void *get_item_object(int);
    void *effect_alloc(int, void *, int);
    void *user_store_maps_effect_init(void *);
    int get_or_create_item59_screen(int);
    void user_store_maps_refresh_tab(void *, int);
    void menu_tree_compare(void *, void *, int, int);
    void menu_tree_link_tail(void *, void *, int);
    extern M2C_UNK g_store_maps_effect_info;
    void *srcChild1, *srcChild2, *srcChild3, *menuChild1, *menuChild2, *menuChild3, *menuChild4, *nodeInfo, *menuEffect;

    menuEffect = get_item_object(65);
    if (!menuEffect) {
        menuEffect = effect_alloc(108, &g_store_maps_effect_info, 107);
        if (menuEffect)
            menuEffect = user_store_maps_effect_init(menuEffect);
    } else {
        M2C_FIELD(menuEffect, int *, STORE_TAB_TOP_SCREEN) = get_or_create_item59_screen(0);
        user_store_maps_refresh_tab(menuEffect, 1);
    }
    if (menuNode) {
        nodeInfo = M2C_FIELD(menuNode, void **, MENU_NODE_STATE_FLAGS);
        if ((nodeInfo ? M2C_FIELD(nodeInfo, u8 *, 3) : 255) == 28)
            M2C_FIELD(menuEffect, void **, STORE_TAB_PARENT_NODE) = menuNode;
    }
    menu_tree_compare(menuNode, menuEffect, M2C_FIELD(menuEffect, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (((MenuNodeVtbl *)menuEffect)->next()) {
        if (menuNode) {
            srcChild1 = ((MenuNodeVtbl *)menuNode)->next();
            menuChild1 = ((MenuNodeVtbl *)menuEffect)->next();
            menu_tree_compare(srcChild1, menuChild1, M2C_FIELD(menuChild1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((MenuNodeVtbl *)menuChild1)->next()) {
                if (srcChild1) {
                    srcChild2 = ((MenuNodeVtbl *)srcChild1)->next();
                    menuChild2 = ((MenuNodeVtbl *)menuChild1)->next();
                    menu_tree_compare(srcChild2, menuChild2, M2C_FIELD(menuChild2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuNodeVtbl *)menuChild2)->next()) {
                        if (srcChild2) {
                            srcChild3 = ((MenuNodeVtbl *)srcChild2)->next();
                            menuChild3 = ((MenuNodeVtbl *)menuChild2)->next();
                            menu_tree_compare(srcChild3, menuChild3, M2C_FIELD(menuChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((MenuNodeVtbl *)menuChild3)->next()) {
                                if (srcChild3) {
                                    menuChild4 = ((MenuNodeVtbl *)menuChild3)->next();
                                    menu_tree_link_tail(menuChild4, ((MenuNodeVtbl *)srcChild3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((MenuNodeVtbl *)menuChild3)->next(), 0, 0);
                                }
                            }
                        } else {
                            menuChild3 = ((MenuNodeVtbl *)menuChild2)->next();
                            menu_tree_compare(0, menuChild3, M2C_FIELD(menuChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((MenuNodeVtbl *)menuChild3)->next()) {
                                menu_tree_link_tail(((MenuNodeVtbl *)menuChild3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    menuChild2 = ((MenuNodeVtbl *)menuChild1)->next();
                    menu_tree_compare(0, menuChild2, M2C_FIELD(menuChild2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuNodeVtbl *)menuChild2)->next()) {
                        menuChild3 = ((MenuNodeVtbl *)menuChild2)->next();
                        menu_tree_compare(0, menuChild3, M2C_FIELD(menuChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((MenuNodeVtbl *)menuChild3)->next()) {
                            menu_tree_link_tail(((MenuNodeVtbl *)menuChild3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            menuChild1 = ((MenuNodeVtbl *)menuEffect)->next();
            menu_tree_compare(0, menuChild1, M2C_FIELD(menuChild1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((MenuNodeVtbl *)menuChild1)->next()) {
                menuChild2 = ((MenuNodeVtbl *)menuChild1)->next();
                menu_tree_compare(0, menuChild2, M2C_FIELD(menuChild2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((MenuNodeVtbl *)menuChild2)->next()) {
                    menuChild3 = ((MenuNodeVtbl *)menuChild2)->next();
                    menu_tree_compare(0, menuChild3, M2C_FIELD(menuChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuNodeVtbl *)menuChild3)->next()) {
                        menu_tree_link_tail(((MenuNodeVtbl *)menuChild3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    return menuEffect;
}
#pragma cplusplus off

/* Reopens or refreshes the maps-store tab. With mode != 0 (the tab is being
 * revisited) it clears the name-text flag and raises the pending-reset flag;
 * otherwise it allocates a scratch text, formats the player's spendable points
 * into the points widget, clears the cached selection and rebuilds the entry
 * list. Same execution as user_store_concept_art_refresh_tab (concept-art tab) and the non-list part
 * of user_store_mini_figs_refresh_tab; only the effect key, flags and widgets
 * differ. */
void user_store_maps_refresh_tab(void *tab, s32 mode) {
    void text_build_message(s32, s32, void *, s32, ...);
    s32 effect_arena_alloc(s32, void *, s32);
    s32 get_spendable_points(void);
    void user_store_maps_rebuild_item_list();
    void set_widget_text_object(s32, s32);
    s32 text_init_alias(s32, void *, s32);
    extern M2C_UNK g_store_maps_effect_info;
    extern M2C_UNK g_store_maps_number_format;
    s32 pointsText;
    if (mode != 0) {
        *(u8 *)((u8 *)tab + STORE_TAB_NAME_TEXT_SET) = 0;
        *(u8 *)((u8 *)tab + STORE_TAB_REENTER_FLAG) = 1;
        return;
    }
    pointsText = effect_arena_alloc(12, &g_store_maps_effect_info, 139);
    if (pointsText != 0)
        pointsText = text_init_alias(pointsText, &g_store_maps_effect_info, 139);
    text_build_message(pointsText, STORE_MSG_POINTS, &g_store_maps_number_format, get_spendable_points());
    set_widget_text_object(*(s32 *)((u8 *)tab + STORE_TAB_POINTS_WIDGET), pointsText);
    *(s16 *)((u8 *)tab + STORE_TAB_SELECTION) = -1;
    if (*(s32 *)((u8 *)tab + STORE_TAB_PAGE) != 0)
        user_store_maps_rebuild_item_list(tab, *(s32 *)((u8 *)tab + STORE_TAB_PAGE));
}

/* Rebuilds the maps-store tab's user list: clears it, adds every catalog map
 * (category 2 / kind 5 / id 255..268), restores the cached selection and title,
 * then refreshes price/status text and the icon slots.
 * NOTE (same execution): both arms of the hide-entry if/else are identical;
 * user_store_concept_art_rebuild_item_list / user_store_hints_rebuild_item_list rebuild the concept-art / mini-figs lists the
 * same way with a different kind filter, and catalog_id_is_map has the same
 * execution as catalog_id_is_collectible_map. */
void user_store_maps_rebuild_item_list(void *screen, void *list) {
    void *get_catalog_object(s32);
    s32 catalog_id_is_map(u16);
    void *user_list_add_sprite_item(s32, void *, s32, s32);
    s32 user_list_clear_deep(s32);
    s32 collection_contains_item(s32, void *, s32);
    void user_list_set_selection(void *, s32, s32, s32);
    s32 get_item_catalog_id(void *);
    s32 set_widget_text_id();
    void user_list_set_selection_flag(s32);
    void user_store_maps_refresh_price_and_availability(void *);
    void item_slot_list_refresh(void *, void *);
    extern s32 g_collection_manager;
    extern M2C_UNK g_item_objects;
    void *storeScreen;
    s16 selectedIndex;
    s32 catalogIndex;
    void *catalogItem;
    void *listEntry;
    void *flags;
    void *flags2;
    void *selectedEntry;
    u8 index;
    storeScreen = screen;
    user_list_clear_deep((s32)list);
    catalogIndex = 0;
    do {
        catalogItem = get_catalog_object(catalogIndex);
        if (M2C_FIELD(M2C_FIELD(catalogItem, void **, CATALOG_INFO), u8 *, CATALOG_CATEGORY) == 2 &&
            M2C_FIELD(M2C_FIELD(catalogItem, void **, CATALOG_ITEM_INFO), u8 *, CATALOG_ITEM_KIND) == CATALOG_SUBTYPE_MAPS &&
            catalog_id_is_map(M2C_FIELD(M2C_FIELD(catalogItem, void **, CATALOG_INFO), u16 *, CATALOG_ID)) != 0) {
            listEntry = user_list_add_sprite_item((s32)list, catalogItem, 0, USER_LIST_APPEND);
            if (M2C_FIELD(M2C_FIELD(catalogItem, void **, CATALOG_ITEM_INFO), u16 *, STORE_ITEM_PRICE) == 0 &&
                collection_contains_item(g_collection_manager, catalogItem, 0) != 0) {
                M2C_FIELD(M2C_FIELD(listEntry, void **, 4), s16 *, ITEM_SLOT_WIDGET_TAG) = ITEM_SLOT_HIDDEN_TAG;
                flags = M2C_FIELD(listEntry, void **, 4);
                if (flags != NULL)
                    M2C_FIELD(flags, u8 *, 0) = (u8)(WIDGET_FLAG_DIRTY | M2C_FIELD(flags, u8 *, 0));
            } else {
                collection_contains_item(g_collection_manager, catalogItem, 0);
                M2C_FIELD(M2C_FIELD(listEntry, void **, 4), s16 *, ITEM_SLOT_WIDGET_TAG) = ITEM_SLOT_HIDDEN_TAG;
                flags2 = M2C_FIELD(listEntry, void **, 4);
                if (flags2 != NULL)
                    M2C_FIELD(flags2, u8 *, 0) = (u8)(WIDGET_FLAG_DIRTY | M2C_FIELD(flags2, u8 *, 0));
            }
        }
        catalogIndex++;
    } while (catalogIndex < CATALOG_OBJECT_COUNT);
    selectedIndex = M2C_FIELD(storeScreen, s16 *, STORE_TAB_CACHED_INDEX);
    if (selectedIndex != -1)
        user_list_set_selection(list, (u8)selectedIndex, 0, 0);
    else
        user_list_set_selection(list, 0, 0, 0);
    if (M2C_FIELD(storeScreen, void **, STORE_TAB_TITLE_WIDGET) != NULL) {
        index = M2C_FIELD(list, u8 *, STORE_PAGE_SELECTED_INDEX);
        if (index != USER_LIST_NONE && index < (u8)M2C_FIELD(list, u32 *, STORE_PAGE_ENTRY_COUNT))
            selectedEntry = M2C_FIELD(M2C_FIELD(list, u8 **, STORE_PAGE_ENTRIES) + (index << 2), void **, 0);
        else
            selectedEntry = NULL;
        set_widget_text_id(M2C_FIELD(storeScreen, void **, STORE_TAB_TITLE_WIDGET), get_item_catalog_id(M2C_FIELD(selectedEntry, void **, STORE_ENTRY_ITEM)));
    }
    M2C_FIELD(M2C_FIELD(list, void **, 4), s8 *, 30) = 1;
    user_list_set_selection_flag((s32)list);
    M2C_FIELD(storeScreen, void **, STORE_TAB_PAGE) = list;
    user_store_maps_refresh_price_and_availability(storeScreen);
    item_slot_list_refresh((void *)(M2C_FIELD(&g_item_objects, s32 *, 112) + 60), M2C_FIELD(storeScreen, void **, STORE_TAB_PAGE));
}

/* Slot-04 readiness gate of the maps store tab: while its re-entry flag
 * (STORE_TAB_REENTER_FLAG at +97) is set the tab is not ready and returns 0;
 * otherwise defer to the shared top-screen resource/message gate.
 * NOTE (same execution): user_store_hints_slot_04, user_store_concept_art_slot_04
 * and user_store_mini_figs_slot_04 run this same gate with their own flag byte. */
s32 user_store_maps_slot_04(void *tab) {
    s32 user_achievements_top_screen_slot_04(void *);
    if (M2C_FIELD(tab, u8 *, STORE_TAB_REENTER_FLAG) != 0) {
        return 0;
    }
    return user_achievements_top_screen_slot_04(tab);
}

/* Rebuilds the maps store tab's resource-detail widget when the tab is re-opened:
 * clears the old rows, builds new rows with a refresh callback, seeds the widget's
 * item-id count, id table and icon animation base, then clears the re-open flag and
 * runs the shared top-screen tail. The clear/build/seed/tail sequence has the same
 * execution as user_store_mini_figs_slot_07 and user_store_concept_art_slot_07;
 * only the row counts, id tables and animation bases differ. */
void user_store_maps_slot_07(void *tab) {
    s32 callback_entry_create(M2C_UNK *callback, void *userData, M2C_UNK link);
    M2C_UNK resource_detail_rows_build(s32 widget, M2C_UNK rowCount, s32 callback);
    M2C_UNK resource_detail_widget_clear(s32 widget);
    M2C_UNK user_achievements_top_screen_slot_07(void *screen);
    extern M2C_UNK g_store_maps_item_ids;
    extern M2C_UNK g_item_objects;
    extern M2C_UNK user_store_maps_refresh_tab_callback;
    s32 detailWidget;
    void *detailWidgetSeed;

    if (M2C_FIELD(tab, u8 *, STORE_TAB_REENTER_FLAG) != 0) {
        resource_detail_widget_clear(M2C_FIELD(&g_item_objects, s32 *, STORE_SCREEN_CONTAINER) + STORE_DETAIL_WIDGET);
        detailWidget = M2C_FIELD(&g_item_objects, s32 *, STORE_SCREEN_CONTAINER) + STORE_DETAIL_WIDGET;
        resource_detail_rows_build(detailWidget, MAPS_DETAIL_ROW_COUNT, callback_entry_create(&user_store_maps_refresh_tab_callback, tab, 0));
        detailWidgetSeed = M2C_FIELD(&g_item_objects, s32 *, STORE_SCREEN_CONTAINER) + STORE_DETAIL_WIDGET;
        M2C_FIELD(detailWidgetSeed, s16 *, RESOURCE_DETAIL_ICON_COUNT) = MAPS_DETAIL_ICON_COUNT;
        M2C_FIELD(detailWidgetSeed, M2C_UNK **, RESOURCE_DETAIL_ICON_IDS) = &g_store_maps_item_ids;
        M2C_FIELD(detailWidgetSeed, s32 *, RESOURCE_DETAIL_ANIM_BASE) = MAPS_DETAIL_ANIM_BASE;
        M2C_FIELD(tab, u8 *, STORE_TAB_REENTER_FLAG) = 0U;
    }
    user_achievements_top_screen_slot_07(tab);
}

/* Rebuilds the user-store submenu's node chain from the cached g_item_objects
 * entry, walking four next() levels and linking the surviving tail with
 * menu_tree_link_reverse, then marks the submenu view active and dirty. The same
 * three-level tree walk appears in menu_tree_link_chain, user_store_concept_art_top_refresh_menu_tree,
 * refresh_skirmish_setup_menu_tree and the equipment/weapon chain builders,
 * but their view lookups and tails differ, so none has identical execution. */
void user_store_link_menu_chain(void *view) {
    void *itemNode;
    void *viewNode;
    s32 collapsed;
    s32 itemIndex;
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    void menu_tree_link_reverse(void *, void *, s32);
    void menu_tree_compare(void *, void *, s32, s32);
    extern M2C_UNK g_item_objects;

    viewNode = view;
    itemIndex = *(s32 *)((u8 *)viewNode + ITEM_VIEW_INDEX);
    itemNode = itemIndex < ITEM_VIEW_ITEM_COUNT ? *(void **)((u8 *)&g_item_objects + itemIndex * 4) : NULL;
    collapsed = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, itemNode, collapsed, 1);
    if (((struct MenuNodeVtbl *)viewNode)->next() == 0)
        goto tail;
    if (itemNode == NULL)
        goto nchain;
    itemNode = ((struct MenuNodeVtbl *)itemNode)->next();
    viewNode = ((struct MenuNodeVtbl *)viewNode)->next();
    collapsed = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, itemNode, collapsed, 1);
    if (((struct MenuNodeVtbl *)viewNode)->next() == 0)
        goto tail;
    if (itemNode == NULL)
        goto b6c;
    itemNode = ((struct MenuNodeVtbl *)itemNode)->next();
    viewNode = ((struct MenuNodeVtbl *)viewNode)->next();
    collapsed = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, itemNode, collapsed, 1);
    if (((struct MenuNodeVtbl *)viewNode)->next() == 0)
        goto tail;
    if (itemNode == NULL)
        goto b2c;
    itemNode = ((struct MenuNodeVtbl *)itemNode)->next();
    viewNode = ((struct MenuNodeVtbl *)viewNode)->next();
    collapsed = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, itemNode, collapsed, 1);
    if (((struct MenuNodeVtbl *)viewNode)->next() == 0)
        goto tail;
    if (itemNode == NULL)
        goto b1a;
    viewNode = ((struct MenuNodeVtbl *)viewNode)->next();
    menu_tree_link_reverse(viewNode, ((struct MenuNodeVtbl *)itemNode)->next(), 1);
    goto tail;
b1a:
    viewNode = ((struct MenuNodeVtbl *)viewNode)->next();
    menu_tree_link_reverse(viewNode, NULL, 1);
    goto tail;
b2c:
    itemNode = ((struct MenuNodeVtbl *)viewNode)->next();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, collapsed, 1);
    if (((struct MenuNodeVtbl *)itemNode)->next() == 0)
        goto tail;
    menu_tree_link_reverse(((struct MenuNodeVtbl *)itemNode)->next(), NULL, 1);
    goto tail;
b6c:
    itemNode = ((struct MenuNodeVtbl *)viewNode)->next();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, collapsed, 1);
    if (((struct MenuNodeVtbl *)itemNode)->next() == 0)
        goto tail;
    itemNode = ((struct MenuNodeVtbl *)itemNode)->next();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, collapsed, 1);
    if (((struct MenuNodeVtbl *)itemNode)->next() == 0)
        goto tail;
    menu_tree_link_reverse(((struct MenuNodeVtbl *)itemNode)->next(), NULL, 1);
    goto tail;
nchain:
    itemNode = ((struct MenuNodeVtbl *)viewNode)->next();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, collapsed, 1);
    if (((struct MenuNodeVtbl *)itemNode)->next() == 0)
        goto tail;
    itemNode = ((struct MenuNodeVtbl *)itemNode)->next();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, collapsed, 1);
    if (((struct MenuNodeVtbl *)itemNode)->next() == 0)
        goto tail;
    itemNode = ((struct MenuNodeVtbl *)itemNode)->next();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, collapsed, 1);
    if (((struct MenuNodeVtbl *)itemNode)->next() == 0)
        goto tail;
    menu_tree_link_reverse(((struct MenuNodeVtbl *)itemNode)->next(), NULL, 1);
tail:
    *(u8 *)((u8 *)view + 96) = 1;
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
    *(u8 *)((u8 *)view + MENU_NODE_DIRTY) = 1;
}

/* Opens the store tab's buy-confirmation dialog for the highlighted item. It only
 * offers a catalogue item that has a price, is not already collected and is
 * affordable; otherwise it raises the store's cancel state (6). The "%s%d" message
 * is the item name plus price, and "UI/" "AllInOne" "/DefaultBG" are joined into
 * the dialog's background path.
 * Same execution as show_item_registration_dialog, user_store_concept_art_buy_item
 * and user_store_mini_figs_buy_item (the other tabs' buy dialogs): only the
 * message/background strings and the callback differ. */
void user_store_tab_buy_item(void *storeTab) {
    void text_build_message(s32, s32, void *, s32, ...);
    s32 get_spendable_points(void);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    void dialog_init(void *, void *, s32);
    void dialog_add_choice(void *, s32, s32, s32);
    void dialog_set_callback(void *, void *);
    s32 get_or_create_dialog_screen(void *);
    void message_widget_load_text(s32, void *);
    s32 collection_contains_item(s32, void *, s32);
    s32 text_load_from_string(s32 *, s32 *);
    s32 text_init(void *);
    s32 text_free(s32);
    void text_concat(void *, void *, void *);
    s32 text_append(void *, s32);
    s32 text_get_data(void *);
    extern void *g_store_maps_buy_message_format;
    extern s32 g_store_maps_bg_path_prefix;
    extern s32 g_store_maps_name_archive;
    extern s32 g_store_maps_bg_path_suffix;
    extern s32 g_collection_manager;
    extern void user_store_maps_confirm_purchase(void);
    s32 bgPathText[3];
    s32 messageText[4];
    u8 choices[44];
    s32 itemNameText[3];
    s32 pathPrefix[3];
    s32 pathArchive[3];
    s32 pathHead[3];
    s32 pathSuffix[3];
    s32 bgPath[3];
    u16 messagePrice;
    void *item;
    u8 selectedIndex;
    void *tab;
    u16 price;
    void *page;
    void *selectedEntry;

    tab = storeTab;
    page = *(void **)((u8 *)tab + STORE_TAB_PAGE);
    selectedIndex = *(u8 *)((u8 *)page + STORE_PAGE_SELECTED_INDEX);
    if ((selectedIndex != STORE_PAGE_NO_SELECTION) && (selectedIndex < (u8) * (u32 *)((u8 *)page + STORE_PAGE_ENTRY_COUNT))) {
        selectedEntry = *(void **)(*(u8 **)((u8 *)page + STORE_PAGE_ENTRIES) + (selectedIndex * 4));
    } else {
        selectedEntry = NULL;
    }
    item = *(void **)((u8 *)selectedEntry + STORE_ENTRY_ITEM);
    if ((*(u16 *)(*(u8 **)((u8 *)item + STORE_ITEM_INFO) + STORE_ITEM_PRICE) != 0) && (collection_contains_item(g_collection_manager, (int)item, 0) == 0)) {
        price = *(u16 *)(*(u8 **)((u8 *)item + STORE_ITEM_INFO) + STORE_ITEM_PRICE);
        if (price <= (u32)get_spendable_points()) {
            dialog_init(choices, tab, DIALOG_MSG_NONE);
            text_init(itemNameText);
            message_widget_load_text(*(s32 *)((u8 *)tab + STORE_TAB_TITLE_WIDGET), itemNameText);
            messagePrice = *(u16 *)(*(u8 **)((u8 *)item + STORE_ITEM_INFO) + STORE_ITEM_PRICE);
            *(u16 *)(choices + DIALOG_MESSAGE_ID) = DIALOG_MSG_NONE;
            ((s32 (*)(s32 *, s32, void *, s32, s32))text_build_message)(messageText, STORE_BUY_MESSAGE_ID, &g_store_maps_buy_message_format, text_get_data(itemNameText), messagePrice);
            dialog_add_choice(choices, STORE_BUY_CHOICE_YES, 0, 0);
            dialog_add_choice(choices, STORE_BUY_CHOICE_NO, 1, 2);
            dialog_set_callback(choices, user_store_maps_confirm_purchase);
            text_load_from_string(pathPrefix, &g_store_maps_bg_path_prefix);
            text_load_from_string(pathArchive, &g_store_maps_name_archive);
            text_concat(pathHead, pathPrefix, pathArchive);
            text_load_from_string(pathSuffix, &g_store_maps_bg_path_suffix);
            text_concat(bgPath, pathHead, pathSuffix);
            text_append(bgPathText, (s32)bgPath);
            ((s32 (*)(void *))text_free)(bgPath);
            ((s32 (*)(void *))text_free)(pathSuffix);
            ((s32 (*)(void *))text_free)(pathHead);
            ((s32 (*)(void *))text_free)(pathArchive);
            ((s32 (*)(void *))text_free)(pathPrefix);
            *(s32 *)((u8 *)tab + STORE_TAB_DIALOG) = get_or_create_dialog_screen(choices);
            hud_set_effect_state_for_ui_state(get_hud_context(), 2);
            ((s32 (*)(void *))text_free)(itemNameText);
            ((s32 (*)(void *))text_free)(bgPathText);
            ((s32 (*)(void *))text_free)(messageText);
            return;
        }
        hud_set_effect_state_for_ui_state(get_hud_context(), 6);
        return;
    }
    hud_set_effect_state_for_ui_state(get_hud_context(), 6);
}
