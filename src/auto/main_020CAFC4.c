/* 27 functions from 0x020CAFC4 to 0x020CBF68 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
/* Readable name for the menu-tree node interface: slot 3 returns the next child. */
class MenuTreeNodeVtbl {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *next();
};
#pragma cplusplus off

/*
 * Slot_09 close hook of the user-stats screen: runs the shared top-screen
 * refresh/position pass, then clears the menu node's dirty flag (bit 5 of the
 * flags byte at MENU_NODE_STATE_FLAGS) so the tree is repainted.
 * NOTE (same execution): user_achievements_slot_09, user_campaign_score_slot_09,
 * user_credits_slot_09 and user_rewards_slideshow_slot_09 have this identical body.
 */
void user_stats_screen_slot_09(void *screen) {
    M2C_UNK user_achievements_top_screen_slot_09();
    u8 *flags;

    user_achievements_top_screen_slot_09(screen);
    flags = M2C_FIELD(screen, u8 **, MENU_NODE_STATE_FLAGS);
    *flags &= ~MENU_NODE_STATE_DIRTY;
}

/* Vtable slot 3 (child-node getter) of the user-stats screen: returns the cached
 * child sub-tree handle at USER_STATS_NODE_CHILD.
 * NOTE (same execution): the other user-screen slot_03 getters (user_credits_get_child_node,
 * user_profile_select_slot_03 and their siblings) return their own +60 field the
 * same way. */
s32 user_stats_screen_get_child_node(void *screen) {
    return M2C_FIELD(screen, s32 *, USER_STATS_NODE_CHILD);
}

#pragma thumb on
/*
 * Initializes the concept-art store tab effect (item-object slot 70): installs the
 * slot-callback vtable, zeroes the tab widgets and cached state, links the top-screen
 * node and installs the menu input handler.
 * NOTE (same execution): init_user_store_hints_submenu (hints tab) and user_store_maps_effect_init (maps tab) build
 * the same skeleton with different ids, vtables and callbacks;
 * user_store_mini_figs_effect_init and init_customize_army_node share the wider
 * base-init / vtable / field-clear skeleton with different offsets and ids.
 */
void *user_store_concept_art_effect_init(void *effect) {
    s32 get_or_create_user_store_concept_art_top_screen(u32);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_user_store_concept_art_vtable;
    extern M2C_UNK user_store_concept_art_input_handler;
    item_object_base_init(effect, USER_STORE_CONCEPT_ART_EFFECT_ITEM_ID, 1);
    M2C_FIELD(effect, M2C_UNK **, STORE_CONCEPT_ART_EFFECT_VTABLE) = &g_user_store_concept_art_vtable;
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
    M2C_FIELD(effect, u8 *, STORE_TAB_DETAIL_SHOWN) = 0;
    M2C_FIELD(effect, u8 *, STORE_TAB_REENTER_PENDING) = 0;
    M2C_FIELD(effect, s32 *, STORE_TAB_AVAIL_WIDGET) = 0;
    M2C_FIELD(effect, s16 *, STORE_TAB_CACHED_INDEX) = -1;
    M2C_FIELD(effect, s32 *, STORE_TAB_TOP_SCREEN) = get_or_create_user_store_concept_art_top_screen(0);
    M2C_FIELD(effect, M2C_UNK **, STORE_CONCEPT_ART_EFFECT_HANDLER) = &user_store_concept_art_input_handler;
    return effect;
}

void *user_store_concept_art_slot_00(void *effect) {
    M2C_UNK user_list_clear_deep(s32);
    extern M2C_UNK g_user_store_concept_art_vtable;
    /* Plain (non-deleting) destructor (vtable slot 0) of the concept-art store effect:
     * reinstall its slot table, deep-clear the item page at STORE_TAB_PAGE, then run the
     * shared item-object teardown without freeing the effect. SAME EXECUTION: byte-identical
     * with user_store_maps_slot_00, user_store_hints_slot_00 and user_opponent_setup_slot_00. */
    M2C_FIELD(effect, M2C_UNK **, STORE_CONCEPT_ART_EFFECT_VTABLE) = &g_user_store_concept_art_vtable;
    user_list_clear_deep(M2C_FIELD(effect, s32 *, STORE_TAB_PAGE));
    item_object_base_cleanup(effect);
    return effect;
}

void *user_store_concept_art_slot_01(void *effect) {
    M2C_UNK effect_free(void *);
    M2C_UNK item_object_base_cleanup(void *);
    M2C_UNK user_list_clear_deep(s32);
    extern M2C_UNK g_user_store_concept_art_vtable;
    /* Deleting destructor (vtable slot 1) of the concept-art store effect: reinstall its
       slot table, deep-clear the item page at STORE_TAB_PAGE, run the shared item-object
       teardown, then free the effect. SAME EXECUTION: byte-identical with
       user_store_maps_slot_01, user_store_hints_slot_01 and user_opponent_setup_slot_01
       (same statement sequence with different vtables and list offsets); slot_00 is the
       same teardown without the final effect_free. */
    M2C_FIELD(effect, M2C_UNK **, STORE_CONCEPT_ART_EFFECT_VTABLE) = &g_user_store_concept_art_vtable;
    user_list_clear_deep(M2C_FIELD(effect, s32 *, STORE_TAB_PAGE));
    item_object_base_cleanup(effect);
    effect_free(effect);
    return effect;
}

void user_store_concept_art_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_user_store_concept_art_text_path;
    TextBuffer titleText;

    /* Load the "UI\\FE\\StoreConceptArt.bin" title into a stack buffer, install it on
     * the item object, then free the buffer. NOTE (same execution): the title-install
     * slot_06 hooks of the other user screens (user_profile_select_slot_06,
     * user_store_concept_art_top_slot_06, user_cheat_keyboard_screen_slot_06) run this
     * identical body with their own path strings. */
    text_load_from_string((M2C_UNK *)&titleText, &g_user_store_concept_art_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK)&titleText);
}

#pragma cplusplus on
/*
 * Builds (or reuses cached item object 70) the store's concept-art submenu
 * effect, initializes it on allocation, hangs it off the supplied menu node
 * when the node is a kind-28 entry, and walks three levels of both menu trees
 * emitting mode-0 menu_tree_compare events.
 * NOTE (same execution): user_store_build_mini_figs_submenu, func_020cc39c,
 * user_store_maps_build_submenu and user_store_build_movies_submenu build the same skeleton with different
 * effect ids and data tables.
 */
extern "C" void *user_store_build_concept_art_submenu(void *menuNode) {
    void *get_item_object(int);
    void *effect_alloc(int, void *, int);
    void *user_store_concept_art_effect_init(void *);
    int get_or_create_user_store_concept_art_top_screen(u32);
    void user_store_concept_art_refresh_tab(void *, int);
    void menu_tree_compare(void *, void *, int, int);
    void menu_tree_link_tail(void *, void *, int);
    extern M2C_UNK g_concept_art_effect_info;
    void *srcChild1, *srcChild2, *srcChild3, *menuChild1, *menuChild2, *menuChild3, *menuChild4, *nodeDescriptor, *menuEffect;

    menuEffect = get_item_object(70);
    if (!menuEffect) {
        menuEffect = effect_alloc(108, &g_concept_art_effect_info, 148);
        if (menuEffect)
            menuEffect = user_store_concept_art_effect_init(menuEffect);
    } else {
        M2C_FIELD(menuEffect, int *, 80) = get_or_create_user_store_concept_art_top_screen(0);
        user_store_concept_art_refresh_tab(menuEffect, 1);
    }
    if (menuNode) {
        nodeDescriptor = M2C_FIELD(menuNode, void **, 28);
        if ((nodeDescriptor ? M2C_FIELD(nodeDescriptor, u8 *, 3) : 255) == 28)
            M2C_FIELD(menuEffect, void **, 92) = menuNode;
    }
    menu_tree_compare(menuNode, menuEffect, M2C_FIELD(menuEffect, u8 *, 16) == 0, 0);
    if (((MenuTreeNodeVtbl *)menuEffect)->next()) {
        if (menuNode) {
            srcChild1 = ((MenuTreeNodeVtbl *)menuNode)->next();
            menuChild1 = ((MenuTreeNodeVtbl *)menuEffect)->next();
            menu_tree_compare(srcChild1, menuChild1, M2C_FIELD(menuChild1, u8 *, 16) == 0, 0);
            if (((MenuTreeNodeVtbl *)menuChild1)->next()) {
                if (srcChild1) {
                    srcChild2 = ((MenuTreeNodeVtbl *)srcChild1)->next();
                    menuChild2 = ((MenuTreeNodeVtbl *)menuChild1)->next();
                    menu_tree_compare(srcChild2, menuChild2, M2C_FIELD(menuChild2, u8 *, 16) == 0, 0);
                    if (((MenuTreeNodeVtbl *)menuChild2)->next()) {
                        if (srcChild2) {
                            srcChild3 = ((MenuTreeNodeVtbl *)srcChild2)->next();
                            menuChild3 = ((MenuTreeNodeVtbl *)menuChild2)->next();
                            menu_tree_compare(srcChild3, menuChild3, M2C_FIELD(menuChild3, u8 *, 16) == 0, 0);
                            if (((MenuTreeNodeVtbl *)menuChild3)->next()) {
                                if (srcChild3) {
                                    menuChild4 = ((MenuTreeNodeVtbl *)menuChild3)->next();
                                    menu_tree_link_tail(menuChild4, ((MenuTreeNodeVtbl *)srcChild3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((MenuTreeNodeVtbl *)menuChild3)->next(), 0, 0);
                                }
                            }
                        } else {
                            menuChild3 = ((MenuTreeNodeVtbl *)menuChild2)->next();
                            menu_tree_compare(0, menuChild3, M2C_FIELD(menuChild3, u8 *, 16) == 0, 0);
                            if (((MenuTreeNodeVtbl *)menuChild3)->next()) {
                                menu_tree_link_tail(((MenuTreeNodeVtbl *)menuChild3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    menuChild2 = ((MenuTreeNodeVtbl *)menuChild1)->next();
                    menu_tree_compare(0, menuChild2, M2C_FIELD(menuChild2, u8 *, 16) == 0, 0);
                    if (((MenuTreeNodeVtbl *)menuChild2)->next()) {
                        menuChild3 = ((MenuTreeNodeVtbl *)menuChild2)->next();
                        menu_tree_compare(0, menuChild3, M2C_FIELD(menuChild3, u8 *, 16) == 0, 0);
                        if (((MenuTreeNodeVtbl *)menuChild3)->next()) {
                            menu_tree_link_tail(((MenuTreeNodeVtbl *)menuChild3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            menuChild1 = ((MenuTreeNodeVtbl *)menuEffect)->next();
            menu_tree_compare(0, menuChild1, M2C_FIELD(menuChild1, u8 *, 16) == 0, 0);
            if (((MenuTreeNodeVtbl *)menuChild1)->next()) {
                menuChild2 = ((MenuTreeNodeVtbl *)menuChild1)->next();
                menu_tree_compare(0, menuChild2, M2C_FIELD(menuChild2, u8 *, 16) == 0, 0);
                if (((MenuTreeNodeVtbl *)menuChild2)->next()) {
                    menuChild3 = ((MenuTreeNodeVtbl *)menuChild2)->next();
                    menu_tree_compare(0, menuChild3, M2C_FIELD(menuChild3, u8 *, 16) == 0, 0);
                    if (((MenuTreeNodeVtbl *)menuChild3)->next()) {
                        menu_tree_link_tail(((MenuTreeNodeVtbl *)menuChild3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    return menuEffect;
}
#pragma cplusplus off
/* Refreshes the concept-art store tab. On re-entry it clears the detail-widget flag
 * and marks the tab for a list rebuild; otherwise it resets the selection, builds
 * the spendable-points message into the points widget and refreshes the item list.
 * NOTE (same execution): user_store_maps_refresh_tab and
 * user_store_mini_figs_refresh_tab refresh their tabs the same way, with different
 * effect ids and number-format tables. */
void user_store_concept_art_refresh_tab(void *tab, s32 mode) {
    M2C_UNK text_build_message(s32, M2C_UNK, M2C_UNK *, s32);
    s32 effect_arena_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 get_spendable_points();
    void user_store_concept_art_rebuild_item_list(void *, void *);
    M2C_UNK set_widget_text_object(s32, s32);
    s32 text_init_alias(s32, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_concept_art_effect_info;
    extern M2C_UNK g_store_number_format;
    s32 pointsText;
    s32 messageText;
    void *itemPage;
    if (mode != 0) {
        M2C_FIELD(tab, s8 *, STORE_TAB_DETAIL_SHOWN) = 0;
        M2C_FIELD(tab, s8 *, STORE_TAB_REENTER_PENDING) = 1;
        return;
    }
    M2C_FIELD(tab, s16 *, STORE_TAB_SELECTION) = -1;
    pointsText = effect_arena_alloc(12, &g_concept_art_effect_info, 183);
    messageText = pointsText;
    if (messageText != 0)
        messageText = text_init_alias(pointsText, &g_concept_art_effect_info, 183);
    text_build_message(messageText, STORE_MSG_POINTS, &g_store_number_format, get_spendable_points());
    set_widget_text_object(M2C_FIELD(tab, s32 *, STORE_TAB_POINTS_WIDGET), messageText);
    itemPage = M2C_FIELD(tab, void **, STORE_TAB_PAGE);
    if (itemPage != 0)
        user_store_concept_art_rebuild_item_list(tab, itemPage);
}

/* Rebuilds the concept-art store tab's user list: clears it, adds every catalog
 * concept art (category 2 / kind 4), restores the cached selection and title via
 * user_store_concept_art_set_item_widget_text, then refreshes price/status text and the icon slots.
 * NOTE (same execution): user_store_maps_rebuild_item_list and user_store_hints_rebuild_item_list
 * rebuild the maps / mini-figs lists the same way with a different kind filter. */
void user_store_concept_art_rebuild_item_list(void *screen, void *list) {
    void *get_catalog_object(s32);
    void user_store_concept_art_refresh_price_and_availability(void *);
    void user_store_concept_art_set_item_widget_text(void *);
    M2C_UNK item_slot_list_refresh(s32, s32);
    M2C_UNK user_list_add_sprite_item(s32, void *, M2C_UNK, s32);
    M2C_UNK user_list_clear_deep(s32);
    void user_list_set_selection(void *, s32, s32, s32);
    M2C_UNK user_list_set_selection_flag(s32);
    s32 collection_contains_item(s32, void *, M2C_UNK);
    extern M2C_UNK g_item_objects;
    extern M2C_UNK g_collection_manager;
    void *storeScreen;
    s16 selectedIndex;
    s32 catalogIndex;
    void *catalogItem;
    void *listEntry;
    void *flags;
    void *flags2;
    storeScreen = screen;
    user_list_clear_deep((s32)list);
    catalogIndex = 0;
    do {
        catalogItem = get_catalog_object(catalogIndex);
        if ((M2C_FIELD(M2C_FIELD(catalogItem, void **, CATALOG_INFO), u8 *, CATALOG_CATEGORY) == 2) &&
            (M2C_FIELD(M2C_FIELD(catalogItem, void **, CATALOG_ITEM_INFO), u8 *, CATALOG_ITEM_KIND) == CATALOG_SUBTYPE_CONCEPT_ART)) {
            listEntry = user_list_add_sprite_item((s32)list, catalogItem, 0, USER_LIST_APPEND);
            if ((M2C_FIELD(M2C_FIELD(catalogItem, void **, CATALOG_ITEM_INFO), u16 *, STORE_ITEM_PRICE) == 0) &&
                (collection_contains_item(g_collection_manager, catalogItem, 0) != 0)) {
                M2C_FIELD(M2C_FIELD(listEntry, void **, ITEM_SLOT_WIDGET), s16 *, ITEM_SLOT_WIDGET_TAG) = ITEM_SLOT_HIDDEN_TAG;
                flags = M2C_FIELD(listEntry, void **, ITEM_SLOT_WIDGET);
                if (flags != NULL) {
                    M2C_FIELD(flags, u8 *, 0) = (u8)(WIDGET_FLAG_DIRTY | M2C_FIELD(flags, u8 *, 0));
                }
            } else {
                collection_contains_item(g_collection_manager, catalogItem, 0);
                M2C_FIELD(M2C_FIELD(listEntry, void **, ITEM_SLOT_WIDGET), s16 *, ITEM_SLOT_WIDGET_TAG) = ITEM_SLOT_HIDDEN_TAG;
                flags2 = M2C_FIELD(listEntry, void **, ITEM_SLOT_WIDGET);
                if (flags2 != NULL) {
                    M2C_FIELD(flags2, u8 *, 0) = (u8)(WIDGET_FLAG_DIRTY | M2C_FIELD(flags2, u8 *, 0));
                }
            }
        }
        catalogIndex += 1;
    } while (catalogIndex < CATALOG_OBJECT_COUNT);
    selectedIndex = M2C_FIELD(storeScreen, s16 *, STORE_TAB_CACHED_INDEX);
    if (selectedIndex != -1) {
        user_list_set_selection(list, (s32)(u8)selectedIndex, 0, 0);
    } else {
        user_list_set_selection(list, 0, 0, 0);
    }
    user_store_concept_art_set_item_widget_text(storeScreen);
    M2C_FIELD(M2C_FIELD(list, void **, 4), s8 *, 30) = 1;
    user_list_set_selection_flag((s32)list);
    M2C_FIELD(storeScreen, void **, STORE_TAB_PAGE) = list;
    user_store_concept_art_refresh_price_and_availability(storeScreen);
    item_slot_list_refresh((s32)(M2C_FIELD(&g_item_objects, s32 *, 112) + 60), (s32)M2C_FIELD(storeScreen, void **, STORE_TAB_PAGE));
}

s32 user_store_concept_art_slot_04(void *tab) {
    s32 user_achievements_top_screen_slot_04(void *screen);
    /* Slot-04 readiness gate of the concept-art store tab: while its re-entry
     * flag (STORE_TAB_REENTER_PENDING) is set the tab is not ready and returns 0;
     * otherwise defer to the shared top-screen resource/message gate. NOTE
     * (same execution): user_store_mini_figs_slot_04, user_store_maps_slot_04
     * and user_store_hints_slot_04 run this same gate with their own flag. */
    if (M2C_FIELD(tab, u8 *, STORE_TAB_REENTER_PENDING) != 0) {
        return 0;
    }
    return user_achievements_top_screen_slot_04(tab);
}

/* Rebuilds the concept-art store tab's resource-detail widget on re-entry: clears the old
 * rows, builds new ones with the concept-art refresh callback, seeds the item-id count,
 * the concept-art id table and the icon animation base, clears the re-entry flag, then
 * runs the shared top-screen tail.
 * NOTE (same execution): user_store_hints_slot_07 has the same execution apart from the
 * counts, id table, animation base and callback; user_store_maps_slot_07 and
 * user_store_mini_figs_slot_07 share the clear / rows-build / seed / clear-flag / tail
 * sequence. */
void user_store_concept_art_slot_07(void *tab) {
    s32 callback_entry_create(M2C_UNK *callback, void *userData, M2C_UNK link);
    M2C_UNK resource_detail_rows_build(s32 widget, M2C_UNK rowCount, s32 callback);
    M2C_UNK resource_detail_widget_clear(s32 widget);
    M2C_UNK user_achievements_top_screen_slot_07(void *screen);
    extern M2C_UNK g_store_concept_art_item_ids;
    extern M2C_UNK g_item_objects;
    extern M2C_UNK user_store_concept_art_refresh_tab_callback;
    s32 detailWidget;
    void *detailWidgetSeed;

    if (M2C_FIELD(tab, u8 *, STORE_TAB_REENTER_PENDING) != 0) {
        resource_detail_widget_clear(M2C_FIELD(&g_item_objects, s32 *, STORE_SCREEN_CONTAINER) + STORE_DETAIL_WIDGET);
        detailWidget = M2C_FIELD(&g_item_objects, s32 *, STORE_SCREEN_CONTAINER) + STORE_DETAIL_WIDGET;
        resource_detail_rows_build(detailWidget, CONCEPT_ART_DETAIL_ROW_COUNT, callback_entry_create(&user_store_concept_art_refresh_tab_callback, tab, 0));
        detailWidgetSeed = M2C_FIELD(&g_item_objects, s32 *, STORE_SCREEN_CONTAINER) + STORE_DETAIL_WIDGET;
        M2C_FIELD(detailWidgetSeed, s16 *, RESOURCE_DETAIL_ICON_COUNT) = CONCEPT_ART_DETAIL_ICON_COUNT;
        M2C_FIELD(detailWidgetSeed, M2C_UNK **, RESOURCE_DETAIL_ICON_IDS) = &g_store_concept_art_item_ids;
        M2C_FIELD(detailWidgetSeed, s32 *, RESOURCE_DETAIL_ANIM_BASE) = CONCEPT_ART_DETAIL_ANIM_BASE;
        M2C_FIELD(tab, u8 *, STORE_TAB_REENTER_PENDING) = 0U;
    }
    user_achievements_top_screen_slot_07(tab);
}

#pragma cplusplus on
/*
 * Applies the selected item in the store's item-preview menu: looks up
 * g_item_objects[itemIndex], walks up to four levels of the menu tree emitting
 * mode-1 menu_tree_compare events, then marks the menu applied/selected and
 * raises a menu-state event. The b1a/b2c/b6c/nchain blocks are this same walk
 * with fewer levels left to visit; campaign_setup_apply_item, campaign_equipment_menu_rebuild_chain
 * and menu_tree_refresh share the walk but differ in setup/tail, so none has
 * byte-identical execution to this function.
 */
extern "C" void user_store_concept_art_link_menu_chain(void *menuObj) {
    void *itemNode;
    void *menuNode;
    s32 expanded;
    s32 itemIndex;
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_reverse(void *, void *, s32);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    extern M2C_UNK g_item_objects;
    menuNode = menuObj;
    itemIndex = *(s32 *)((u8 *)menuNode + ARMY_SLOT_ITEM_INDEX);
    itemNode = itemIndex < ARMY_ITEM_COUNT ? *(void **)((u8 *)&g_item_objects + itemIndex * 4) : NULL;
    expanded = (*(u8 *)((u8 *)menuNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menuNode, itemNode, expanded, 1);
    if (((MenuTreeNodeVtbl *)menuNode)->next() == 0)
        goto tail;
    if (itemNode == NULL)
        goto nchain;
    itemNode = ((MenuTreeNodeVtbl *)itemNode)->next();
    menuNode = ((MenuTreeNodeVtbl *)menuNode)->next();
    expanded = (*(u8 *)((u8 *)menuNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menuNode, itemNode, expanded, 1);
    if (((MenuTreeNodeVtbl *)menuNode)->next() == 0)
        goto tail;
    if (itemNode == NULL)
        goto b6c;
    itemNode = ((MenuTreeNodeVtbl *)itemNode)->next();
    menuNode = ((MenuTreeNodeVtbl *)menuNode)->next();
    expanded = (*(u8 *)((u8 *)menuNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menuNode, itemNode, expanded, 1);
    if (((MenuTreeNodeVtbl *)menuNode)->next() == 0)
        goto tail;
    if (itemNode == NULL)
        goto b2c;
    itemNode = ((MenuTreeNodeVtbl *)itemNode)->next();
    menuNode = ((MenuTreeNodeVtbl *)menuNode)->next();
    expanded = (*(u8 *)((u8 *)menuNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menuNode, itemNode, expanded, 1);
    if (((MenuTreeNodeVtbl *)menuNode)->next() == 0)
        goto tail;
    if (itemNode == NULL)
        goto b1a;
    menuNode = ((MenuTreeNodeVtbl *)menuNode)->next();
    menu_tree_link_reverse(menuNode, ((MenuTreeNodeVtbl *)itemNode)->next(), 1);
    goto tail;
b1a:
    menuNode = ((MenuTreeNodeVtbl *)menuNode)->next();
    menu_tree_link_reverse(menuNode, NULL, 1);
    goto tail;
b2c:
    itemNode = ((MenuTreeNodeVtbl *)menuNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuTreeNodeVtbl *)itemNode)->next() != 0)
        menu_tree_link_reverse(((MenuTreeNodeVtbl *)itemNode)->next(), NULL, 1);
    goto tail;
b6c:
    itemNode = ((MenuTreeNodeVtbl *)menuNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuTreeNodeVtbl *)itemNode)->next() == 0)
        goto tail;
    itemNode = ((MenuTreeNodeVtbl *)itemNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuTreeNodeVtbl *)itemNode)->next() == 0)
        goto tail;
    menu_tree_link_reverse(((MenuTreeNodeVtbl *)itemNode)->next(), NULL, 1);
    goto tail;
nchain:
    itemNode = ((MenuTreeNodeVtbl *)menuNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuTreeNodeVtbl *)itemNode)->next() == 0)
        goto tail;
    itemNode = ((MenuTreeNodeVtbl *)itemNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuTreeNodeVtbl *)itemNode)->next() == 0)
        goto tail;
    itemNode = ((MenuTreeNodeVtbl *)itemNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuTreeNodeVtbl *)itemNode)->next() == 0)
        goto tail;
    menu_tree_link_reverse(((MenuTreeNodeVtbl *)itemNode)->next(), NULL, 1);
tail:
    *(u8 *)((u8 *)menuObj + STORE_ITEM_FLAG_APPLIED) = 1;
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
    *(u8 *)((u8 *)menuObj + ARMY_SLOT_SELECTED_FLAG) = 1;
    itemNode = *(void **)((u8 *)menuObj + STORE_ITEM_CHILD_OBJ);
    if (itemNode != NULL)
        *(u8 *)((u8 *)itemNode + ARMY_SLOT_SELECTED_FLAG) = 1;
}

#pragma cplusplus off
/*
 * Opens the concept-art store's "buy" confirmation dialog for the highlighted
 * catalogue item: it proceeds only when the item has a price, is not already
 * collected and is affordable, otherwise the store's cancel state (6) is
 * raised. user_store_concept_art_confirm_purchase is the confirm callback.
 * Same execution as show_item_registration_dialog, user_store_tab_buy_item and user_store_mini_figs_buy_item (the other
 * store tabs' buy dialogs) -- only the message and background-path strings and
 * the field the dialog is hung off differ. g_store_buy_message_format is "%s%d" (name plus
 * price); g_store_bg_path_prefix "UI/", g_concept_art_name_archive "AllInOne" and g_store_bg_path_suffix
 * "/DefaultBG" are concatenated into the dialog's background path.
 */
void user_store_concept_art_buy_item(M2C_UNK storeTab) {
    extern s32 g_collection_manager;
    extern M2C_UNK g_store_buy_message_format, g_store_bg_path_prefix, g_store_bg_path_suffix;
    extern char g_concept_art_name_archive[];
    M2C_UNK get_spendable_points();
    s32 get_hud_context();
    void hud_set_effect_state_for_ui_state(s32, M2C_UNK);
    void user_store_concept_art_confirm_purchase(void *, void *);
    M2C_UNK collection_contains_item(s32, void *, s32);
    M2C_UNK dialog_init(void *, void *, s32);
    M2C_UNK text_init(void *);
    M2C_UNK message_widget_load_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_get_data(M2C_UNK *);
    M2C_UNK text_build_message(M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK dialog_add_choice(void *, s32, s32, s32);
    M2C_UNK dialog_set_callback(void *, void *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_concat(M2C_UNK *, M2C_UNK *, M2C_UNK *);
    M2C_UNK text_append(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    M2C_UNK get_or_create_dialog_screen(void *);
    M2C_UNK bgPathText[3], messageText[4], choices[11], itemNameText[3], pathPrefix[3], pathArchive[3], pathHead[3], pathSuffix[3], bgPath[3];
    void *page, *entry;
    u16 price;
    void *item;
    u32 index;
    page = M2C_FIELD(storeTab, void **, STORE_TAB_PAGE);
    index = M2C_FIELD(page, u8 *, STORE_PAGE_SELECTED_INDEX);
    if (index != 255 && index < (u8)M2C_FIELD(page, u32 *, STORE_PAGE_ENTRY_COUNT))
        entry = M2C_FIELD(page, void ***, STORE_PAGE_ENTRIES)[index];
    else
        entry = NULL;
    item = M2C_FIELD(entry, void **, STORE_ENTRY_ITEM);
    if (M2C_FIELD(M2C_FIELD(item, void **, STORE_ITEM_INFO), u16 *, STORE_ITEM_PRICE) != 0) {
        if (!collection_contains_item(g_collection_manager, item, 0)) {
            price = M2C_FIELD(M2C_FIELD(item, void **, STORE_ITEM_INFO), u16 *, STORE_ITEM_PRICE);
            if (price <= (u32)get_spendable_points()) {
                M2C_FIELD(storeTab, s16 *, STORE_TAB_SELECTION) = 0;
                dialog_init(choices, (void *)storeTab, 65535);
                text_init(itemNameText);
                message_widget_load_text(M2C_FIELD(storeTab, M2C_UNK *, 64), itemNameText);
                price = M2C_FIELD(M2C_FIELD(item, void **, STORE_ITEM_INFO), u16 *, STORE_ITEM_PRICE);
                M2C_FIELD(choices, u16 *, 24) = 65535;
                ((M2C_UNK (*)(M2C_UNK *, s32, M2C_UNK *, M2C_UNK, s32))text_build_message)(messageText, STORE_BUY_MESSAGE_ID, &g_store_buy_message_format, text_get_data(itemNameText), price);
                dialog_add_choice(choices, STORE_BUY_CHOICE_YES, 0, 0);
                dialog_add_choice(choices, STORE_BUY_CHOICE_NO, 1, 2);
                dialog_set_callback(choices, (void *)user_store_concept_art_confirm_purchase);
                text_load_from_string(pathPrefix, &g_store_bg_path_prefix);
                text_load_from_string(pathArchive, (M2C_UNK *)g_concept_art_name_archive);
                text_concat(pathHead, pathPrefix, pathArchive);
                text_load_from_string(pathSuffix, &g_store_bg_path_suffix);
                text_concat(bgPath, pathHead, pathSuffix);
                text_append(bgPathText, bgPath);
                text_free(bgPath);
                text_free(pathSuffix);
                text_free(pathHead);
                text_free(pathArchive);
                text_free(pathPrefix);
                M2C_FIELD(storeTab, M2C_UNK *, STORE_TAB_DIALOG) = get_or_create_dialog_screen(choices);
                hud_set_effect_state_for_ui_state(get_hud_context(), 2);
                text_free(itemNameText);
                text_free(bgPathText);
                text_free(messageText);
                return;
            }
            hud_set_effect_state_for_ui_state(get_hud_context(), 6);
            return;
        }
    }
    hud_set_effect_state_for_ui_state(get_hud_context(), 6);
    return;
}
s32 settings_reload_and_stop_stream(s32);
void set_spendable_points(u16);
void item_menu_rebuild_chain(s32);
s32 show_default_bg_dialog(void *);
s32 is_object_registered(s32, void *);
void set_object_registered(s32, void *, u8);
void mark_object_registered(s32, void *);
void collection_commit_flags(s32);
/*
 * Buy-confirmation callback for the concept-art store tab. Only acts when the
 * dialog belongs to this tab: on "yes" it registers the highlighted catalogue
 * item with the collection manager, deducts its price from the spendable points,
 * bumps its flag and commits, then either refreshes the tab (user_store_concept_art_refresh_tab) and
 * rebuilds the menu chain or, on "no"/default, just rebuilds and clears the
 * cached dialog.
 * NOTE (same execution): no byte-for-byte twin. user_store_maps_confirm_purchase,
 * user_store_mini_figs_confirm_purchase and item_registration_confirm_callback do
 * the same job with their own tab/page offsets, so none is identical.
 */
void user_store_concept_art_confirm_purchase(void *storeTab, void *dialog) {
    extern s32 g_collection_manager;
    u16 price;
    void *item;
    s32 manager;
    u8 selectedIndex;
    void *page;
    void *entry;

    if (*(s32 *)((u8 *)dialog + DIALOG_OWNER) == *(s32 *)((u8 *)storeTab + STORE_TAB_DIALOG)) {
        switch (*(s32 *)((u8 *)dialog + DIALOG_SELECTION)) {
        case 0:
            page = *(void **)((u8 *)storeTab + STORE_TAB_PAGE);
            selectedIndex = *(u8 *)((u8 *)page + STORE_PAGE_SELECTED_INDEX);
            if ((selectedIndex != 255) && ((u32)selectedIndex < (u32)(u8) * (s32 *)((u8 *)page + STORE_PAGE_ENTRY_COUNT))) {
                entry = *(void **)(*(u8 **)((u8 *)page + STORE_PAGE_ENTRIES) + (selectedIndex * 4));
            } else {
                entry = NULL;
            }
            item = *(void **)((u8 *)entry + STORE_ENTRY_ITEM);
            mark_object_registered(g_collection_manager, item);
            price = *(u16 *)(*(u8 **)((u8 *)item + STORE_ITEM_INFO) + STORE_ITEM_PRICE);
            set_spendable_points((u16)(get_spendable_points() - price));
            manager = g_collection_manager;
            set_object_registered(manager, item, (u8)(is_object_registered(manager, item) + 1));
            collection_commit_flags(g_collection_manager);
            if ((settings_reload_and_stop_stream(0) == 0) || (show_default_bg_dialog(storeTab) == 0)) {
                user_store_concept_art_refresh_tab(storeTab, 1);
            } else {
                break;
            }
        default:
        case 1:
            item_menu_rebuild_chain(*(s32 *)((u8 *)storeTab + STORE_TAB_DIALOG));
            *(s32 *)((u8 *)storeTab + STORE_TAB_DIALOG) = 0;
            break;
        }
    }
}

/*
 * Resource-detail row refresh callback for the concept-art store tab: the callback
 * user data is the tab itself, so forward it to a full (mode-0) tab refresh.
 * NOTE (same execution): user_store_maps_refresh_tab_callback,
 * user_store_mini_figs_rows_refresh_callback and user_store_hints_rows_refresh_callback run
 * this identical tail-call body, differing only in the refresh function called.
 */
void user_store_concept_art_refresh_tab_callback(void *tab) {
    user_store_concept_art_refresh_tab(tab, 0);
}

/*
 * Concept-art store screen setup: routes each menu-tree element to a screen
 * field by its type tag, installs the purchase / selection / scroll input
 * callback on an item entry according to its item-kind nibble, then refreshes
 * the linked widgets and finalizes the screen. Same execution as
 * user_store_hints_slot_08 and user_store_maps_slot_08 -- only the three
 * callbacks and the finalizer differ.
 */
void user_store_concept_art_slot_08(void *arg0) {
    void user_store_concept_art_refresh_tab(void *, s32);
    void user_screen_type_slot_08(void);
    void ui_manager_set_active_widget(void *);
    void user_list_set_selection(void *, s32, s32, s32);
    void user_list_install_selection_widget(void *, void *, s32);
    void scroll_widget_set_linked_list(void *, void *);
    s32 concept_art_purchase_callback(void *, s32, void *);
    s32 concept_art_selection_callback(s32, s32, s32);
    s32 concept_art_scroll_callback(s32, s32, s32);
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
                    M2C_FIELD(menu_elem, void **, 8) = (void *)concept_art_purchase_callback;
                menu_elem = M2C_FIELD((M2C_FIELD(arg0, void **, 28) + elem_offset), void **, 12);
                item_data = M2C_FIELD(menu_elem, u8 **, 4);
                if (item_data != NULL)
                    nibble2 = (u32)(*item_data << 24) >> 28;
                else
                    nibble2 = 14;
                if (nibble2 == 13)
                    M2C_FIELD(menu_elem, void **, 8) = (void *)concept_art_selection_callback;
                menu_elem = M2C_FIELD((M2C_FIELD(arg0, void **, 28) + elem_offset), void **, 12);
                item_data = M2C_FIELD(menu_elem, u8 **, 4);
                if (item_data != NULL)
                    nibble3 = (u32)(*item_data << 24) >> 28;
                else
                    nibble3 = 14;
                if (nibble3 == 8)
                    M2C_FIELD(menu_elem, void **, 8) = (void *)concept_art_scroll_callback;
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
    user_store_concept_art_refresh_tab(arg0, 1);
    ui_manager_set_active_widget(arg0);
}

/*
 * Handles the concept-art store tab's menu activation event: for a kind-0 event
 * with the three gate flags clear, a STORE_ACTION_RELINK command relinks the tab's
 * menu-tree chain through user_store_concept_art_link_menu_chain and reports the
 * action as handled (1), otherwise 0.
 * NOTE (same execution): user_store_hints_submenu_handler, user_store_maps_node_action,
 * user_store_mini_figs_input_handler, cheats_menu_node_action and func_020d7dbc use this identical kind/flag/command
 * gating with a different relink callback.
 */
s32 user_store_concept_art_input_handler(void *event, M2C_UNK menuObj) {
    void user_store_concept_art_link_menu_chain(void *);
    s32 handled;
    u8 flagB;

    handled = 0;
    if ((M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == ITEM_EVT_KIND) && (M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_A) == 0)) {
        flagB = M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_B);
        if ((flagB == 0) && ((flagB != 0) || (M2C_FIELD(event, u16 *, ITEM_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, ITEM_EVT_CMD) == STORE_ACTION_RELINK)) {
            user_store_concept_art_link_menu_chain((void *)menuObj);
            handled = 1;
        }
    }
    return handled;
}

M2C_UNK skirmish_overlay_items_select_defaults();
M2C_UNK reset_skirmish_state();
s32 get_active_sim_unit_count();
M2C_UNK rewards_slideshow_setup(M2C_UNK, void *);
M2C_UNK menu_tree_transfer_clear_primary();
M2C_UNK menu_tree_transfer_clear_secondary();
/*
 * Concept-art store tab slot-12 handler. On activation it resets the skirmish
 * session, refreshes the skirmish overlay items, and when the earned reward items
 * (+56) plus earned achievements (+32) plus the live sim units are nonzero it
 * clears the pending menu transfers and opens the rewards slideshow for this tab.
 * On deactivation it clears the resource-detail widget when open and resets the
 * highlighted selection.
 * NOTE (same execution): the tally/slideshow check is the reward block used by
 * user_main_menu_slot_12 and user_campaign_group_result_select_callback (those
 * functions reach it through a different setup); the deactivation branch is the
 * same as user_store_hints_slot_12, with the identical detail-widget clear and
 * selection reset on the same tab offsets.
 */
s32 user_store_concept_art_slot_12(void *tab, s32 active) {
    extern M2C_UNK g_skirmish_session_state;
    extern M2C_UNK g_item_objects;
    s32 rewardItemCount;
    s32 achievementCount;
    s32 totalEarned;

    if (active != 0) {
        reset_skirmish_state();
        skirmish_overlay_items_select_defaults();
        rewardItemCount = *(s32 *)((u8 *)&g_skirmish_session_state + SKIRMISH_SESSION_REWARD_ITEM_COUNT);
        achievementCount = *(s32 *)((u8 *)&g_skirmish_session_state + SKIRMISH_SESSION_ACHIEVEMENT_COUNT);
        totalEarned = get_active_sim_unit_count();
        totalEarned += achievementCount + rewardItemCount;
        if (totalEarned != 0) {
            menu_tree_transfer_clear_secondary();
            menu_tree_transfer_clear_primary();
            rewards_slideshow_setup(0, tab);
        }
    } else {
        if (*(u8 *)((u8 *)tab + STORE_TAB_DETAIL_SHOWN) != 0) {
            resource_detail_widget_clear(*(s32 *)((u8 *)&g_item_objects + STORE_SCREEN_CONTAINER) + STORE_DETAIL_WIDGET);
        }
        *(s16 *)((u8 *)tab + STORE_TAB_SELECTION) = 0;
    }
    return 1;
}

/*
 * Concept-art store button callback: once the button widget reports an activation,
 * reads the clicked item's info-block id (USER_TAB_INVALID_ITEM_ID when there is no
 * info block) and dispatches STORE_ITEM_CMD_BUY to the concept-art buy helper or
 * MENU_ITEM_CMD_SYNC to the tab's menu-tree relink helper, returning whether the
 * event was handled. NOTE (same execution, not byte-identical): maps_purchase_callback
 * and user_store_hints_purchase_callback use the same input/info-id/dispatch skeleton
 * with their own callees. This rewrite is byte-identical to the original, so it has
 * the same execution.
 */
s32 concept_art_purchase_callback(void *sourceWidget, M2C_UNK eventKind, void *storeTab) {
    s32 user_button_widget_handle_input(void);
    void user_store_concept_art_buy_item(M2C_UNK);
    void user_store_concept_art_link_menu_chain(void *);
    s32 handled;
    s32 itemId;

    handled = 0;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        u8 *info = M2C_FIELD(sourceWidget, u8 **, USER_TAB_ITEM_INFO);
        itemId = (info != NULL) ? M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID) : USER_TAB_INVALID_ITEM_ID;
        if (itemId == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
        switch (itemId) {
        case STORE_ITEM_CMD_BUY:
            user_store_concept_art_buy_item(storeTab);
            handled = 1;
            break;
        case MENU_ITEM_CMD_SYNC:
            user_store_concept_art_link_menu_chain(storeTab);
            handled = 1;
            break;
        }
    }
    return handled;
}

void user_store_concept_art_set_item_widget_text(void *);
s32 user_list_widget_handle_input();
void user_store_concept_art_refresh_price_and_availability(void *);
/*
 * Selection callback installed on the concept-art store tab's item widgets: after the
 * shared list-widget input handler runs it refreshes the highlighted item's name and
 * price/availability labels, then maps the input result to the buy dialog and HUD
 * effect state and reports whether the event was handled (1 for any non-idle result).
 * NOTE (same execution): maps_selection_callback and user_store_hints_selection_callback run
 * the same input/refresh/HUD/return skeleton with the other tabs' name lookups;
 * concept_art_scroll_callback shares this refresh/HUD tail with a scroll-widget input source.
 */
s32 concept_art_selection_callback(M2C_UNK sourceWidget, M2C_UNK eventKind, M2C_UNK storeTab) {
    s32 inputResult;

    inputResult = user_list_widget_handle_input();
    user_store_concept_art_set_item_widget_text(storeTab);
    user_store_concept_art_refresh_price_and_availability(storeTab);
    if (inputResult == 9) {
        hud_set_effect_state_for_ui_state(get_hud_context(), 2);
    }
    if ((inputResult == 1) && (sourceWidget == *(s32 *)((u8 *)storeTab + STORE_TAB_PAGE))) {
        user_store_concept_art_buy_item(storeTab);
    }
    if ((u32)(inputResult - 5) <= 3U) {
        hud_set_effect_state_for_ui_state(get_hud_context(), 0);
    }
    if (inputResult != 0) {
        return 1;
    }
    return 0;
}

s32 get_hud_context();
M2C_UNK hud_set_effect_state_for_ui_state(s32, M2C_UNK);
void user_store_concept_art_refresh_price_and_availability(void *);
void user_store_concept_art_set_item_widget_text(void *);
s32 scroll_widget_handle_input();
/*
 * Scroll callback installed on the concept-art store tab's kind-8 item widgets: feeds the
 * shared scroll-widget input handler, refreshes the highlighted item's name and price/
 * availability labels, clears the HUD effect on a page step (input result 1), and reports
 * whether the event was handled.
 * NOTE (same execution): maps_scroll_callback, user_store_hints_scroll_callback and
 * user_store_movies_scroll_callback run the same scroll-input/refresh/HUD/return tail.
 */
s32 concept_art_scroll_callback(s32 sourceWidget, s32 eventKind, M2C_UNK storeTab) {
    s32 inputResult;

    inputResult = scroll_widget_handle_input();
    user_store_concept_art_set_item_widget_text(storeTab);
    user_store_concept_art_refresh_price_and_availability(storeTab);
    if (inputResult == 1) {
        hud_set_effect_state_for_ui_state(get_hud_context(), 0);
    }
    if (inputResult != 0) {
        return 1;
    }
    return 0;
}

/* Refresh the concept-art store tab's highlighted-entry state: clear the
 * availability widget's grey-out bit only when the entry is already collected or
 * affordable, rebuild the name text when the selection (or its text) changed, then
 * refresh the slot list and run the shared top-screen/refresh tail.
 * NOTE (same execution): no other function is byte-identical to this one; the
 * parallel maps/hints slot_09 handlers and func_020cbc38 share this same shape but
 * use different collection managers, points getters, name strings and tail calls.
 */
void user_store_concept_art_slot_09(void *tab) {
    extern M2C_UNK g_collection_manager, g_item_objects;
    extern char g_concept_art_owned_name_fmt[], g_concept_art_blank_name_fmt[], g_concept_art_name_archive[];
    M2C_UNK collection_contains_item(M2C_UNK, void *, int);
    M2C_UNK get_spendable_points();
    void *get_item_asset_name_entry(void *);
    int text_format(char *, const char *, ...);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    int user_store_set_top_screen_name_text(void *, void *);
    M2C_UNK item_slot_list_refresh(M2C_UNK, M2C_UNK);
    M2C_UNK text_free(M2C_UNK *);
    M2C_UNK user_achievements_top_screen_slot_09();
    void *page, *item, *entry;
    u32 index;
    int available;
    u16 price;
    u32 availabilityWidget;
    volatile u8 *greyFlags;
    char nameBuffer[40];
    M2C_UNK nameText[3];
    page = M2C_FIELD(tab, void **, STORE_TAB_PAGE);
    index = M2C_FIELD(page, u8 *, STORE_PAGE_SELECTED_INDEX);
    if (index != 255 && index < (u8)M2C_FIELD(page, u32 *, STORE_PAGE_ENTRY_COUNT))
        entry = M2C_FIELD(page, void ***, STORE_PAGE_ENTRIES)[index];
    else
        entry = NULL;
    item = M2C_FIELD(entry, void **, STORE_ENTRY_ITEM);
    available = 0;
    if (!collection_contains_item(g_collection_manager, item, 0)) {
        price = M2C_FIELD(M2C_FIELD(item, void **, STORE_ITEM_INFO), u16 *, STORE_ITEM_PRICE);
        if ((unsigned)get_spendable_points() >= price)
            available = 1;
    }
    availabilityWidget = M2C_FIELD(tab, u32 *, STORE_TAB_AVAIL_WIDGET);
    if (available) {
        greyFlags = *(volatile u8 **)((u8 *)availabilityWidget + 4);
        *greyFlags &= ~STORE_AVAIL_GREY_FLAG;
    } else {
        greyFlags = *(volatile u8 **)((u8 *)availabilityWidget + 4);
        *greyFlags |= STORE_AVAIL_GREY_FLAG;
    }
    page = M2C_FIELD(tab, void **, STORE_TAB_PAGE);
    if (M2C_FIELD(tab, s16 *, STORE_TAB_SELECTION) != M2C_FIELD(page, u8 *, STORE_PAGE_SELECTED_INDEX) || !M2C_FIELD(tab, u8 *, STORE_TAB_NAME_TEXT_SET)) {
        M2C_FIELD(tab, u8 *, STORE_TAB_NAME_TEXT_SET) = 0;
        page = M2C_FIELD(tab, void **, STORE_TAB_PAGE);
        index = M2C_FIELD(page, u8 *, STORE_PAGE_SELECTED_INDEX);
        if (index != 255 && index < (u8)M2C_FIELD(page, u32 *, STORE_PAGE_ENTRY_COUNT))
            entry = M2C_FIELD(page, void ***, STORE_PAGE_ENTRIES)[index];
        else
            entry = NULL;
        entry = M2C_FIELD(entry, void **, STORE_ENTRY_ITEM);
        if (collection_contains_item(g_collection_manager, entry, 0))
            text_format(nameBuffer, g_concept_art_owned_name_fmt, M2C_FIELD(get_item_asset_name_entry(entry), void **, 4));
        else
            text_format(nameBuffer, g_concept_art_blank_name_fmt, g_concept_art_name_archive);
        text_load_from_string(nameText, (M2C_UNK *)nameBuffer);
        if (M2C_FIELD(tab, void **, STORE_TAB_TOP_SCREEN))
            M2C_FIELD(tab, u8 *, STORE_TAB_NAME_TEXT_SET) = user_store_set_top_screen_name_text(M2C_FIELD(tab, void **, STORE_TAB_TOP_SCREEN), nameText);
        M2C_FIELD(tab, s16 *, STORE_TAB_SELECTION) = M2C_FIELD(M2C_FIELD(tab, void **, STORE_TAB_PAGE), u8 *, STORE_PAGE_SELECTED_INDEX);
        M2C_FIELD(tab, s16 *, STORE_TAB_CACHED_INDEX) = M2C_FIELD(tab, s16 *, STORE_TAB_SELECTION);
        item_slot_list_refresh(M2C_FIELD(&g_item_objects, M2C_UNK *, 112) + 60, M2C_FIELD(tab, M2C_UNK *, STORE_TAB_PAGE));
        text_free(nameText);
    }
    user_achievements_top_screen_slot_09(tab);
    *M2C_FIELD(tab, u8 **, 28) &= ~32;
}

/* Vtable slot 3 (top-screen getter) of the concept-art store effect: returns the
 * cached shared top-screen object at STORE_TAB_TOP_SCREEN.
 * NOTE (same execution): user_store_hints_get_top_screen and user_store_maps_get_top_screen
 * are byte-identical and return their own shared top screen the same way. */
s32 user_store_concept_art_get_top_screen(void *effect) {
    return M2C_FIELD(effect, s32 *, STORE_TAB_TOP_SCREEN);
}

void *init_user_store_concept_art_top_screen(void *screen) {
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK text_init(void *);
    M2C_UNK text_clear(void *);
    extern M2C_UNK g_user_store_concept_art_top_vtable;

    /* Base-init the concept-art store top screen (item class 71), install its
     * 13-slot callback table, clear the cached panel-text widget and arm the
     * embedded text object empty. NOTE (same execution):
     * init_user_store_hints_top_screen, init_item19_screen and weapon_menu_sub_ctor
     * share this base-init / vtable / clear / text-init / text-clear skeleton;
     * only the item id, slot table and cleared fields differ. */
    item_object_base_init(screen, USER_STORE_CONCEPT_ART_TOP_ITEM_ID, 0);
    M2C_FIELD(screen, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_user_store_concept_art_top_vtable;
    M2C_FIELD(screen, s32 *, STORE_CONCEPT_ART_TOP_TEXT_WIDGET) = 0;
    text_init(screen + STORE_CONCEPT_ART_TOP_TEXT);
    text_clear(screen + STORE_CONCEPT_ART_TOP_TEXT);
    return screen;
}

void user_store_concept_art_top_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_user_store_concept_art_top_text_path;
    TextBuffer titleText;

    /* Load the "UI\\FE\\StoreConceptArtTop.bin" text into a stack buffer, install it on
     * the item object, then free the buffer. NOTE (same execution): the title-install
     * slot_06 hooks of the other user screens (user_profile_select_slot_06,
     * user_cheat_keyboard_screen_slot_06, user_score_screen_slot_06) run this identical
     * body with their own path strings. */
    text_load_from_string((M2C_UNK *)&titleText, &g_user_store_concept_art_top_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK)&titleText);
}
/* Refresh the concept-art store tab's purchase UI: read the highlighted item's
 * price from its info block, show it in the price widget, grey out the price and
 * shortfall widgets according to whether the item is affordable/owned, and show
 * the remaining-points message when the player cannot afford it.
 * Same execution as user_store_hints_refresh_price_and_availability (hints/maps store) and user_store_maps_refresh_price_and_availability
 * (mini-figs store); only the message-format table and tab widgets differ. */
void user_store_concept_art_refresh_price_and_availability(void *tab) {
    M2C_UNK text_build_message(s32, M2C_UNK, M2C_UNK *, s32);
    s32 get_spendable_points();
    M2C_UNK set_widget_text_object(s32, s32);
    s32 collection_contains_item(M2C_UNK, void *, M2C_UNK);
    M2C_UNK text_init(void *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_store_number_format;
    extern s32 g_collection_manager;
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
        ((M2C_UNK (*)(void *, M2C_UNK, M2C_UNK *, s32))text_build_message)(priceText, STORE_MSG_PRICE, &g_store_number_format,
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
            ((M2C_UNK (*)(void *, M2C_UNK, M2C_UNK *, s32))text_build_message)(shortfallText, (pointsMissing == 1) ? STORE_MSG_SHORTFALL_ONE : STORE_MSG_SHORTFALL, &g_store_number_format, pointsMissing);
            ((M2C_UNK (*)(s32, void *))set_widget_text_object)(*(s32 *)(tabBytes + STORE_TAB_SHORTFALL_WIDGET), shortfallText);
            text_free(shortfallText);
        }
    }
}

#pragma thumb on
/* Updates the concept-art store tab's title widget from the highlighted item: an
 * owned item shows its name text id, an unowned one shows message 225 ("%d") with
 * its row number. NOTE (same execution): no byte-identical twin exists -- the maps
 * tab's title update (main_020CCEA4.c) uses func_02000d00, and
 * user_store_set_item_widget_text / user_store_movies_set_still_path format the
 * highlighted item's label differently. */
void user_store_concept_art_set_item_widget_text(void *screen) {
    M2C_UNK text_init(void *);
    M2C_UNK text_free(M2C_UNK *);
    M2C_UNK text_build_message(s32, M2C_UNK, M2C_UNK *, s32);
    M2C_UNK set_widget_text_id(s32, u16);
    M2C_UNK set_widget_text_object(s32, s32);
    M2C_UNK collection_contains_item(M2C_UNK, void *, int);
    extern M2C_UNK g_collection_manager, g_store_number_format;
    M2C_UNK numberText[3];
    void *page, *item, *entry;
    u32 selectedIndex;

    if (M2C_FIELD(screen, s32 *, STORE_TAB_TITLE_WIDGET) != 0) {
        page = M2C_FIELD(screen, void **, STORE_TAB_PAGE);
        selectedIndex = M2C_FIELD(page, u8 *, STORE_PAGE_SELECTED_INDEX);
        if (selectedIndex != STORE_PAGE_NO_SELECTION && selectedIndex < (u8)M2C_FIELD(page, u32 *, STORE_PAGE_ENTRY_COUNT))
            entry = M2C_FIELD(page, void ***, STORE_PAGE_ENTRIES)[selectedIndex];
        else
            entry = NULL;
        item = M2C_FIELD(entry, void **, STORE_ENTRY_ITEM);
        if (collection_contains_item(g_collection_manager, item, 0)) {
            set_widget_text_id(M2C_FIELD(screen, s32 *, STORE_TAB_TITLE_WIDGET), M2C_FIELD(M2C_FIELD(item, void **, 4), u16 *, 6));
            return;
        }
        text_init(numberText);
        ((M2C_UNK (*)(void *, M2C_UNK, M2C_UNK *, s32))text_build_message)(numberText, STORE_MSG_ITEM_NUMBER, &g_store_number_format,
                                                                          M2C_FIELD(M2C_FIELD(screen, void **, STORE_TAB_PAGE), u8 *, STORE_PAGE_SELECTED_INDEX) + 1);
        ((M2C_UNK (*)(s32, void *))set_widget_text_object)(M2C_FIELD(screen, s32 *, STORE_TAB_TITLE_WIDGET), numberText);
        text_free(numberText);
    }
}
#pragma thumb off
