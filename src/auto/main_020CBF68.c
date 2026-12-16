/* 25 functions from 0x020CBF68 to 0x020CCEA4 (main), found by ds-decomp. */
#include "common.h"
#include "menu_node.h"

#pragma thumb on
#pragma cplusplus on
/* Get the user-store concept-art top screen from its g_item_objects slot,
 * creating and initializing it with effect_alloc when absent, then compare and
 * merge up to four next() child levels of the source tree into the screen's tree.
 * This tree walk has the same execution as get_or_create_item19_screen,
 * camera_options_screen_create, get_or_create_dialog_screen, get_or_create_units_tab_screen,
 * get_or_create_score_tab_screen and get_or_create_objectives_tab_screen; only
 * the screen class and the get/construct setup differ. */
extern "C" void *get_or_create_user_store_concept_art_top_screen(void **parent) {
    void *get_item_object(M2C_UNK);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *init_user_store_concept_art_top_screen(void *);
    M2C_UNK menu_tree_compare(void *, void *, M2C_UNK, M2C_UNK);
    M2C_UNK menu_tree_link_tail(s32, s32, M2C_UNK);
    extern M2C_UNK user_store_concept_art_top_screen_class;
    void *src_child, *src_grandchild, *src_leaf, *child, *grandchild, *leaf, *leaf_child, *screen;

    screen = get_item_object(USER_STORE_CONCEPT_ART_TOP_ITEM_ID);
    if (!screen) {
        screen = effect_alloc(76, &user_store_concept_art_top_screen_class, 32);
        if (screen) screen = init_user_store_concept_art_top_screen(screen);
    }
    menu_tree_compare(parent, screen, M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (((MenuNodeVtbl *)screen)->next()) {
        if (parent) {
            src_child = ((MenuNodeVtbl *)parent)->next();
            child = ((MenuNodeVtbl *)screen)->next();
            menu_tree_compare(src_child, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((MenuNodeVtbl *)child)->next()) {
                if (src_child) {
                    src_grandchild = ((MenuNodeVtbl *)src_child)->next();
                    grandchild = ((MenuNodeVtbl *)child)->next();
                    menu_tree_compare(src_grandchild, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuNodeVtbl *)grandchild)->next()) {
                        if (src_grandchild) {
                            src_leaf = ((MenuNodeVtbl *)src_grandchild)->next();
                            leaf = ((MenuNodeVtbl *)grandchild)->next();
                            menu_tree_compare(src_leaf, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((MenuNodeVtbl *)leaf)->next()) {
                                if (src_leaf) {
                                    leaf_child = ((MenuNodeVtbl *)leaf)->next();
                                    menu_tree_link_tail((s32)leaf_child, (s32)((MenuNodeVtbl *)src_leaf)->next(), 0);
                                } else {
                                    menu_tree_link_tail((s32)((MenuNodeVtbl *)leaf)->next(), 0, 0);
                                }
                            }
                        } else {
                            leaf = ((MenuNodeVtbl *)grandchild)->next();
                            menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((MenuNodeVtbl *)leaf)->next()) {
                                menu_tree_link_tail((s32)((MenuNodeVtbl *)leaf)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    grandchild = ((MenuNodeVtbl *)child)->next();
                    menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuNodeVtbl *)grandchild)->next()) {
                        leaf = ((MenuNodeVtbl *)grandchild)->next();
                        menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((MenuNodeVtbl *)leaf)->next()) {
                            menu_tree_link_tail((s32)((MenuNodeVtbl *)leaf)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            child = ((MenuNodeVtbl *)screen)->next();
            menu_tree_compare(0, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((MenuNodeVtbl *)child)->next()) {
                grandchild = ((MenuNodeVtbl *)child)->next();
                menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((MenuNodeVtbl *)grandchild)->next()) {
                    leaf = ((MenuNodeVtbl *)grandchild)->next();
                    menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuNodeVtbl *)leaf)->next()) {
                        menu_tree_link_tail((s32)((MenuNodeVtbl *)leaf)->next(), 0, 0);
                    }
                }
            }
        }
    }
    return screen;
}
#pragma cplusplus off

void user_store_concept_art_top_slot_08(void *screen) {
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK ui_manager_set_active_widget(void *);
    M2C_UNK set_widget_panel_text(s32, void *);
    s32 text_is_empty(void *);
    s32 textScratch[3];
    u32 index;
    u16 widgetId;
    u32 offset;
    void *itemInfo;
    void *descriptorList;
    void *textBuffer;

    /* Walk the shared USER_TAB_FLAGS_OBJ descriptor list and bind the single
     * id-44 item as the panel widget at +60; when the text at +64 is non-empty,
     * mirror it into that panel and flag the list for a UI refresh.  Same
     * execution as user_store_hints_top_slot_08 (ids 38/44) and
     * weapon_menu_bind_widgets_second_pass; no byte-identical twin. */
    user_screen_type_slot_08();
    index = 0;
    if (index < *(u8 *)(*(u8 **)((u8 *)screen + USER_TAB_FLAGS_OBJ) + USER_TAB_ITEM_COUNT)) {
        offset = index * 4;
        textBuffer = (u8 *)screen + STORE_CONCEPT_ART_TOP_TEXT;
        do {
            itemInfo = *(void **)((u8 *)*(void **)(*(u8 **)((u8 *)screen + USER_TAB_FLAGS_OBJ) + offset + USER_TAB_ITEM_ARRAY) + USER_TAB_ITEM_INFO);
            if (itemInfo != NULL) {
                widgetId = *(u16 *)((u8 *)itemInfo + USER_TAB_ITEM_ID);
            } else {
                widgetId = USER_TAB_INVALID_ITEM_ID;
            }
            if (widgetId != USER_TAB_INVALID_ITEM_ID) {
                text_init(textScratch);
                if (widgetId == STORE_CONCEPT_ART_BIND_TEXT_ID) {
                    *(void **)((u8 *)screen + STORE_CONCEPT_ART_TOP_TEXT_WIDGET) = *(void **)((u8 *)*(void **)((u8 *)screen + USER_TAB_FLAGS_OBJ) + offset + USER_TAB_ITEM_ARRAY);
                    if (text_is_empty(textBuffer) == 0) {
                        set_widget_panel_text(*(s32 *)((u8 *)screen + STORE_CONCEPT_ART_TOP_TEXT_WIDGET), textBuffer);
                        descriptorList = *(void **)((u8 *)screen + USER_TAB_FLAGS_OBJ);
                        if (descriptorList != NULL) {
                            *(u8 *)descriptorList |= USER_TAB_UI_REFRESH_BIT;
                        }
                    }
                }
                text_free(textScratch);
            }
            offset += 4;
            index++;
        } while (index < *(u8 *)(*(u8 **)((u8 *)screen + USER_TAB_FLAGS_OBJ) + USER_TAB_ITEM_COUNT));
    }
    ui_manager_set_active_widget(screen);
}

/* Enter/leave hook (vtable slot 12) of the store concept-art top screen: refresh
 * the scene-mode text overlay (re-upload the font work buffer or palette as the
 * current scene mode requires) and report success. The screen and the
 * activate/deactivate flag are ignored.
 * NOTE (same execution): byte-identical to user_default_top_screen_slot_12; the
 * other user_*_top_screen_slot_12 hooks share this enter/leave skeleton but do
 * screen-specific work around the same text_overlay_refresh_for_scene_mode call. */
s32 user_store_concept_art_top_slot_12(void) {
    M2C_UNK text_overlay_refresh_for_scene_mode();
    text_overlay_refresh_for_scene_mode();
    return 1;
}

s32 user_store_set_top_screen_name_text(void *screen, M2C_UNK nameText) {
    M2C_UNK menu_tree_transfer_request_checked(void *, M2C_UNK);
    M2C_UNK set_widget_panel_text();
    M2C_UNK text_append(void *, M2C_UNK);
    s32 refreshMode;
    u8 *flags;

    /* Apply the selected item's name text to a store tab's top screen: when the
     * panel widget at STORE_CONCEPT_ART_TOP_TEXT_WIDGET is attached, mirror the
     * text into it, flag the descriptor list for a UI refresh, append the text to
     * the screen's text block and refresh its menu tree, returning 1; else return 0.
     * NOTE (same execution): the panel-text / flag-raise / menu-tree-refresh tail is
     * shared with ui_effect_set_panel_text and the other UI-effect panel setters. */
    if (M2C_FIELD(screen, s32 *, STORE_CONCEPT_ART_TOP_TEXT_WIDGET) != 0) {
        set_widget_panel_text(M2C_FIELD(screen, s32 *, STORE_CONCEPT_ART_TOP_TEXT_WIDGET));
        flags = M2C_FIELD(screen, u8 **, USER_TAB_FLAGS_OBJ);
        if (flags != NULL) {
            *flags |= USER_TAB_UI_REFRESH_BIT;
        }
        text_append(screen + STORE_CONCEPT_ART_TOP_TEXT, nameText);
        if (M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0) {
            refreshMode = 1;
        } else {
            refreshMode = 0;
        }
        menu_tree_transfer_request_checked(screen, refreshMode);
        return 1;
    }
    return 0;
}

/* Vtable slot_01 (deleting) destructor for the store concept-art top-screen item object:
 * free its embedded text buffer at +64, run the shared item-object teardown, then free
 * the effect-allocated object itself.
 * NOTE (same execution): byte-identical to user_campaign_briefing_top_screen_slot_01;
 * the slot_00 twin user_store_concept_art_top_slot_00 runs the same teardown without
 * the trailing effect_free. */
s32 user_store_concept_art_top_slot_01(s32 item) {
    M2C_UNK effect_free(s32);
    M2C_UNK item_object_base_cleanup(s32);
    M2C_UNK text_free();
    text_free(item + STORE_CONCEPT_ART_TOP_TEXT);
    item_object_base_cleanup(item);
    effect_free(item);
    return item;
}

s32 user_store_concept_art_top_slot_00(s32 item) {
    /* Plain (non-deleting) vtable slot_00 destructor for the store concept-art top-screen
     * item object: free its embedded text buffer at +64 and run the shared item-object
     * teardown without freeing the object itself. NOTE (same execution): byte-identical to
     * user_campaign_briefing_top_screen_slot_00; slot_01 adds a trailing effect_free. */
    text_free(item + STORE_CONCEPT_ART_TOP_TEXT);
    item_object_base_cleanup(item);
    return item;
}

void *init_user_store_hints_submenu(void *submenu) {
    s32 get_or_create_user_store_hints_top_screen(s32);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_user_store_hints_vtable;
    extern M2C_UNK user_store_hints_submenu_handler;

    /* Construct the hints-store submenu effect (item 67): install the hints slot
     * table and clear its STORE_TAB_* widgets/flags, cache the hints top screen
     * at +80 and install the activation handler at +56.  Same execution as
     * user_store_maps_effect_init (maps tab); only the item id, slot table, factory and handler
     * differ. */
    item_object_base_init(submenu, USER_STORE_HINTS_SUBMENU_ITEM_ID, 1);
    M2C_FIELD(submenu, M2C_UNK **, STORE_HINTS_EFFECT_VTABLE) = &g_user_store_hints_vtable;
    M2C_FIELD(submenu, s32 *, STORE_TAB_PAGE) = 0;
    M2C_FIELD(submenu, s32 *, STORE_TAB_TITLE_WIDGET) = 0;
    M2C_FIELD(submenu, s32 *, STORE_TAB_POINTS_WIDGET) = 0;
    M2C_FIELD(submenu, s32 *, STORE_TAB_PRICE_WIDGET) = 0;
    M2C_FIELD(submenu, s32 *, STORE_TAB_SHORTFALL_WIDGET) = 0;
    M2C_FIELD(submenu, s32 *, STORE_TAB_TOP_SCREEN) = 0;
    M2C_FIELD(submenu, s32 *, STORE_TAB_DIALOG) = 0;
    M2C_FIELD(submenu, s32 *, STORE_TAB_SELECTION) = 0;
    M2C_FIELD(submenu, s32 *, STORE_TAB_PARENT_NODE) = 0;
    M2C_FIELD(submenu, s8 *, STORE_TAB_NAME_TEXT_SET) = 0;
    M2C_FIELD(submenu, s8 *, STORE_TAB_DETAIL_SHOWN) = 0;
    M2C_FIELD(submenu, s8 *, STORE_TAB_REENTER_PENDING) = 0;
    M2C_FIELD(submenu, s32 *, STORE_TAB_AVAIL_WIDGET) = 0;
    M2C_FIELD(submenu, s16 *, STORE_TAB_CACHED_INDEX) = -1;
    M2C_FIELD(submenu, s32 *, STORE_TAB_TOP_SCREEN) = get_or_create_user_store_hints_top_screen(0);
    M2C_FIELD(submenu, M2C_UNK **, STORE_HINTS_EFFECT_HANDLER) = &user_store_hints_submenu_handler;
    return submenu;
}

/* Non-deleting destructor (vtable slot 00) of the hints-store submenu effect:
 * reinstall the hints vtable, deep-clear the item page at STORE_TAB_PAGE, run
 * the shared item-object teardown and return this without freeing it.
 * NOTE (same execution): byte-identical to user_store_maps_slot_00,
 * user_store_concept_art_slot_00 and user_opponent_setup_slot_00 (they differ
 * only in vtable/list offsets); user_store_hints_slot_01 runs this same
 * sequence plus a trailing effect_free. */
void *user_store_hints_slot_00(void *effect) {
    M2C_UNK user_list_clear_deep(s32);
    extern M2C_UNK g_user_store_hints_vtable;
    M2C_FIELD(effect, M2C_UNK **, STORE_HINTS_EFFECT_VTABLE) = &g_user_store_hints_vtable;
    user_list_clear_deep(M2C_FIELD(effect, s32 *, STORE_TAB_PAGE));
    item_object_base_cleanup(effect);
    return effect;
}

void *user_store_hints_slot_01(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK item_object_base_cleanup(void *);
    M2C_UNK user_list_clear_deep(s32);
    extern M2C_UNK g_user_store_hints_vtable;

    /* Slot 01 of the hints-store effect vtable: reinstall the hints vtable,
     * deep-clear the tab's item page, clean up the base item object and free
     * the effect itself. SAME EXECUTION as user_store_maps_slot_01,
     * user_store_concept_art_slot_01 and user_opponent_setup_slot_01; only the
     * vtable each one installs differs. */
    M2C_FIELD(effect, M2C_UNK **, STORE_HINTS_EFFECT_VTABLE) = &g_user_store_hints_vtable;
    user_list_clear_deep(M2C_FIELD(effect, s32 *, STORE_TAB_PAGE));
    item_object_base_cleanup(effect);
    effect_free(effect);
    return effect;
}

void user_store_hints_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_user_store_hints_text_path;
    TextBuffer titleText;

    /* Load the "UI\\FE\\StoreHints.bin" title into a stack text buffer, install it on
     * the item object, then free the buffer. NOTE (same execution): the title-install
     * slot_06 hooks of the other user screens (user_profile_select_slot_06,
     * user_cheat_keyboard_screen_slot_06, user_score_screen_slot_06) run this identical
     * body with their own path strings. */
    text_load_from_string((M2C_UNK *)&titleText, &g_user_store_hints_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

#pragma cplusplus on
/*
 * Builds (or reuses) the store submenu effect for menu id 49 and hangs it off menuNode,
 * then walks three levels of both menu trees emitting comparison events.
 * Same execution as user_store_build_mini_figs_submenu, func_020cb0ac, user_store_maps_build_submenu,
 * user_store_build_movies_submenu and get_or_create_user_store_concept_art_top_screen -- only the effect ids and data tables differ.
 */
extern "C" void *user_store_build_submenu_49(void **menuNode) {
    void *get_item_object(M2C_UNK);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *init_user_store_hints_submenu(void *);
    M2C_UNK get_or_create_user_store_hints_top_screen(M2C_UNK);
    void user_store_mark_item_list_dirty(s32, s32);
    M2C_UNK menu_tree_compare(void *, void *, M2C_UNK, M2C_UNK);
    M2C_UNK menu_tree_link_tail(s32, s32, M2C_UNK);
    extern M2C_UNK user_store_hints_submenu_class;
    void *srcChild1, *srcChild2, *srcChild3, *menuChild1, *menuChild2, *menuChild3, *menuChild4, *nodeInfo, *menuEffect;
    menuEffect = get_item_object(67);
    if (!menuEffect) {
        menuEffect = effect_alloc(108, &user_store_hints_submenu_class, 96);
        if (menuEffect) menuEffect = init_user_store_hints_submenu(menuEffect);
    } else {
        M2C_FIELD(menuEffect, s32 *, STORE_TAB_TOP_SCREEN) = get_or_create_user_store_hints_top_screen(0);
        user_store_mark_item_list_dirty((s32)menuEffect, 1);
    }
    if (menuNode) {
        nodeInfo = M2C_FIELD(menuNode, void **, USER_TAB_FLAGS_OBJ);
        if ((nodeInfo ? M2C_FIELD(nodeInfo, u8 *, 3) : 255) == 28) M2C_FIELD(menuEffect, void **, STORE_TAB_PARENT_NODE) = menuNode;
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
                                    menu_tree_link_tail((s32)menuChild4, (s32)((MenuNodeVtbl *)srcChild3)->next(), 0);
                                } else {
                                    menu_tree_link_tail((s32)((MenuNodeVtbl *)menuChild3)->next(), 0, 0);
                                }
                            }
                        } else {
                            menuChild3 = ((MenuNodeVtbl *)menuChild2)->next();
                            menu_tree_compare(0, menuChild3, M2C_FIELD(menuChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((MenuNodeVtbl *)menuChild3)->next()) {
                                menu_tree_link_tail((s32)((MenuNodeVtbl *)menuChild3)->next(), 0, 0);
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
                            menu_tree_link_tail((s32)((MenuNodeVtbl *)menuChild3)->next(), 0, 0);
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
                        menu_tree_link_tail((s32)((MenuNodeVtbl *)menuChild3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    return menuEffect;
}
#pragma cplusplus off
/* Mark the hints-store tab's item list dirty: when markDirty is set, clear the
 * resource-detail flag and flag the tab for re-entry so the list is rebuilt on
 * the next pass; otherwise rebuild the list now from the tab's current page.
 * NOTE (same execution): the mark-or-rebuild skeleton matches
 * user_store_maps_refresh_tab; only the state-byte offsets differ. */
void user_store_mark_item_list_dirty(s32 tab, s32 markDirty) {
    void user_store_hints_rebuild_item_list(s32, s32);
    if (markDirty != 0) {
        *(u8 *)(tab + STORE_TAB_DETAIL_SHOWN) = 0;
        *(u8 *)(tab + STORE_TAB_REENTER_PENDING) = 1;
        return;
    }
    if (*(s32 *)(tab + STORE_TAB_PAGE) != 0) {
        user_store_hints_rebuild_item_list(tab, *(s32 *)(tab + STORE_TAB_PAGE));
    }
}

/* Rebuilds the hints-store tab's user list: clears it, adds every catalog item of
 * category 2 / kind 2, restores the cached selection, sets the title widget from the
 * highlighted entry, then refreshes price/availability text and the icon slots.
 * NOTE (same execution): user_store_maps_rebuild_item_list and
 * user_store_concept_art_rebuild_item_list rebuild the maps / concept-art lists the
 * same way, differing only in the kind filter and the title-text source. */
void user_store_hints_rebuild_item_list(s32 screen, s32 list) {
    void *get_catalog_object(s32);
    M2C_UNK user_store_hints_refresh_price_and_availability(s32);
    M2C_UNK item_slot_list_refresh(s32, s32);
    M2C_UNK user_list_add_sprite_item(s32, void *, M2C_UNK, s32);
    M2C_UNK user_list_clear_deep(s32);
    M2C_UNK user_list_set_selection(s32, u8, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_set_selection_flag(s32);
    M2C_UNK set_widget_text_id(s32, u16);
    extern M2C_UNK g_item_objects;

    s16 selectedIndex;
    s32 titleWidget;
    s32 catalogIndex;
    u32 index;
    void *catalogItem;
    void *selectedEntry;

    user_list_clear_deep(list);
    catalogIndex = 0;
    do {
        catalogItem = get_catalog_object(catalogIndex);
        if ((M2C_FIELD(M2C_FIELD(catalogItem, void **, CATALOG_INFO), u8 *, CATALOG_CATEGORY) == CATALOG_CATEGORY_STORE_ITEM) &&
            (M2C_FIELD(M2C_FIELD(catalogItem, void **, CATALOG_ITEM_INFO), u8 *, CATALOG_ITEM_KIND) == CATALOG_SUBTYPE_HINTS)) {
            user_list_add_sprite_item(list, catalogItem, 0, USER_LIST_APPEND);
        }
        catalogIndex += 1;
    } while (catalogIndex < CATALOG_OBJECT_COUNT);
    selectedIndex = *(s16 *)(screen + STORE_TAB_CACHED_INDEX);
    if (selectedIndex != -1) {
        user_list_set_selection(list, (u8) selectedIndex, 0, 0);
    } else {
        user_list_set_selection(list, 0, 0, 0);
    }
    titleWidget = *(s32 *)(screen + STORE_TAB_TITLE_WIDGET);
    if (titleWidget != 0) {
        index = *(u8 *)(list + STORE_PAGE_SELECTED_INDEX);
        if ((index != USER_LIST_NONE) && (index < (*(u32 *)(list + STORE_PAGE_ENTRY_COUNT) & 255))) {
            selectedEntry = *(void **)(*(s32 *)(list + STORE_PAGE_ENTRIES) + (index * 4));
        } else {
            selectedEntry = NULL;
        }
        set_widget_text_id(titleWidget, M2C_FIELD(M2C_FIELD(M2C_FIELD(selectedEntry, void **, STORE_ENTRY_ITEM), void **, CATALOG_INFO), u16 *, CATALOG_NAME_TEXT_ID));
    }
    *(u8 *)(*(s32 *)(list + USER_LIST_HIT_INFO) + USER_LIST_WIDGET_WRAP_INDEX) = 1;
    user_list_set_selection_flag(list);
    *(s32 *)(screen + STORE_TAB_PAGE) = list;
    user_store_hints_refresh_price_and_availability(screen);
    item_slot_list_refresh(M2C_FIELD(&g_item_objects, s32 *, STORE_SCREEN_CONTAINER) + STORE_DETAIL_WIDGET, *(s32 *)(screen + STORE_TAB_PAGE));
}

s32 user_store_hints_slot_04(void *tab) {
    s32 user_achievements_top_screen_slot_04(void *);
    /* Vtable slot 04 of the hints store tab: while a tab re-entry is pending
       (STORE_TAB_REENTER_PENDING) skip the base handler and fail this frame;
       otherwise run the shared top-screen slot_04 handler. NOTE (same execution):
       byte-identical in shape with user_store_concept_art_slot_04 and matches
       user_store_maps_slot_04, user_store_mini_figs_slot_04 and
       user_achievements_slot_04, which test the same deferred-refresh byte at
       different offsets for their own tab. */
    if (M2C_FIELD(tab, u8 *, STORE_TAB_REENTER_PENDING) != 0) {
        return 0;
    }
    return user_achievements_top_screen_slot_04(tab);
}

/* Rebuilds the hints store tab's resource-detail widget on re-entry: clears the old
 * rows, builds new ones with the hints refresh callback, seeds the item-id count,
 * the hints id table and the icon animation base, clears the re-entry flag, then
 * runs the shared top-screen tail.
 * NOTE (same execution): the clear / rows-build / seed / clear-flag / tail sequence
 * matches user_store_concept_art_slot_07 byte for byte, and has the same execution
 * as user_store_maps_slot_07 and user_store_mini_figs_slot_07; only the counts,
 * id tables, animation bases and callbacks differ. */
void user_store_hints_slot_07(void *tab) {
    s32 callback_entry_create(M2C_UNK *callback, void *userData, M2C_UNK link);
    M2C_UNK resource_detail_rows_build(s32 widget, M2C_UNK rowCount, s32 callback);
    M2C_UNK resource_detail_widget_clear(s32 widget);
    M2C_UNK user_achievements_top_screen_slot_07(void *screen);
    extern M2C_UNK g_store_hints_item_ids;
    extern M2C_UNK g_item_objects;
    extern M2C_UNK user_store_hints_rows_refresh_callback;
    s32 detailWidget;
    void *detailWidgetSeed;

    if (M2C_FIELD(tab, u8 *, STORE_TAB_REENTER_PENDING) != 0) {
        resource_detail_widget_clear(M2C_FIELD(&g_item_objects, s32 *, STORE_SCREEN_CONTAINER) + STORE_DETAIL_WIDGET);
        detailWidget = M2C_FIELD(&g_item_objects, s32 *, STORE_SCREEN_CONTAINER) + STORE_DETAIL_WIDGET;
        resource_detail_rows_build(detailWidget, HINTS_DETAIL_ROW_COUNT, callback_entry_create(&user_store_hints_rows_refresh_callback, tab, 0));
        detailWidgetSeed = M2C_FIELD(&g_item_objects, s32 *, STORE_SCREEN_CONTAINER) + STORE_DETAIL_WIDGET;
        M2C_FIELD(detailWidgetSeed, s16 *, RESOURCE_DETAIL_ICON_COUNT) = HINTS_DETAIL_ICON_COUNT;
        M2C_FIELD(detailWidgetSeed, M2C_UNK **, RESOURCE_DETAIL_ICON_IDS) = &g_store_hints_item_ids;
        M2C_FIELD(detailWidgetSeed, s32 *, RESOURCE_DETAIL_ANIM_BASE) = HINTS_DETAIL_ANIM_BASE;
        M2C_FIELD(tab, u8 *, STORE_TAB_REENTER_PENDING) = 0U;
    }
    user_achievements_top_screen_slot_07(tab);
}

#pragma cplusplus on
/* Rebuilds the user-store concept-art top screen's menu tree from the item node
 * linked at menuObj+MENU_NODE_TARGET: walks four next() levels emitting comparison
 * events, links the surviving tail with menu_tree_link_reverse, then marks the screen
 * applied/dirty together with its child object. The same three-level tree walk
 * appears in user_store_refresh_menu_tree, user_store_concept_art_link_menu_chain, user_store_mini_figs_link_menu_chain, menu_tree_link_chain
 * and user_store_link_menu_chain, but each uses a different node lookup and/or
 * tail, so none of them has identical execution to this function. */
extern "C" M2C_UNK user_store_concept_art_top_refresh_menu_tree(M2C_UNK self) {
    M2C_UNK menu_tree_compare(void **, void *, M2C_UNK, M2C_UNK);
    void menu_tree_link_reverse(void *, void *, s32);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    void *menuObj = (void *)self;
    void *menuNode = menuObj;
    void *itemNode = M2C_FIELD(menuObj, void **, MENU_NODE_TARGET);
    s32 expanded;
    expanded = (*(u8 *)((u8 *)menuNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)menuNode, itemNode, expanded, 1);
    if (((MenuNodeVtbl *)menuNode)->next() == 0) goto tail;
    if (itemNode == 0) goto nchain;
    itemNode = ((MenuNodeVtbl *)itemNode)->next();
    menuNode = ((MenuNodeVtbl *)menuNode)->next();
    expanded = (*(u8 *)((u8 *)menuNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)menuNode, itemNode, expanded, 1);
    if (((MenuNodeVtbl *)menuNode)->next() == 0) goto tail;
    if (itemNode == 0) goto b6c;
    itemNode = ((MenuNodeVtbl *)itemNode)->next();
    menuNode = ((MenuNodeVtbl *)menuNode)->next();
    expanded = (*(u8 *)((u8 *)menuNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)menuNode, itemNode, expanded, 1);
    if (((MenuNodeVtbl *)menuNode)->next() == 0) goto tail;
    if (itemNode == 0) goto b2c;
    itemNode = ((MenuNodeVtbl *)itemNode)->next();
    menuNode = ((MenuNodeVtbl *)menuNode)->next();
    expanded = (*(u8 *)((u8 *)menuNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)menuNode, itemNode, expanded, 1);
    if (((MenuNodeVtbl *)menuNode)->next() == 0) goto tail;
    if (itemNode == 0) goto b1a;
    menuNode = ((MenuNodeVtbl *)menuNode)->next();
    menu_tree_link_reverse(menuNode, ((MenuNodeVtbl *)itemNode)->next(), 1);
    goto tail;
b1a:
    menuNode = ((MenuNodeVtbl *)menuNode)->next();
    menu_tree_link_reverse(menuNode, 0, 1);
    goto tail;
b2c:
    itemNode = ((MenuNodeVtbl *)menuNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)itemNode, 0, expanded, 1);
    if (((MenuNodeVtbl *)itemNode)->next() == 0) goto tail;
    menu_tree_link_reverse(((MenuNodeVtbl *)itemNode)->next(), 0, 1);
    goto tail;
b6c:
    itemNode = ((MenuNodeVtbl *)menuNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)itemNode, 0, expanded, 1);
    if (((MenuNodeVtbl *)itemNode)->next() == 0) goto tail;
    itemNode = ((MenuNodeVtbl *)itemNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)itemNode, 0, expanded, 1);
    if (((MenuNodeVtbl *)itemNode)->next() == 0) goto tail;
    menu_tree_link_reverse(((MenuNodeVtbl *)itemNode)->next(), 0, 1);
    goto tail;
nchain:
    itemNode = ((MenuNodeVtbl *)menuNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)itemNode, 0, expanded, 1);
    if (((MenuNodeVtbl *)itemNode)->next() == 0) goto tail;
    itemNode = ((MenuNodeVtbl *)itemNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)itemNode, 0, expanded, 1);
    if (((MenuNodeVtbl *)itemNode)->next() == 0) goto tail;
    itemNode = ((MenuNodeVtbl *)itemNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)itemNode, 0, expanded, 1);
    if (((MenuNodeVtbl *)itemNode)->next() == 0) goto tail;
    menu_tree_link_reverse(((MenuNodeVtbl *)itemNode)->next(), 0, 1);
tail:
    *(u8 *)((u8 *)menuObj + STORE_ITEM_FLAG_APPLIED) = 1;
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
    *(u8 *)((u8 *)menuObj + ARMY_SLOT_SELECTED_FLAG) = 1;
    itemNode = M2C_FIELD(menuObj, void **, STORE_ITEM_CHILD_OBJ);
    if (itemNode != 0) *(u8 *)((u8 *)itemNode + ARMY_SLOT_SELECTED_FLAG) = 1;
    return (M2C_UNK)itemNode;
}
#pragma cplusplus off
/* Build and show the store's "register item" confirmation dialog: if the
 * highlighted item has a price, is not already in the collection and is
 * affordable, format its name and price, add yes/no choices with the
 * registration callback, set the dialog background path, create its screen and
 * post the open state; otherwise post the rejected state.
 * Has the same execution as user_store_tab_buy_item,
 * user_store_concept_art_buy_item and user_store_mini_figs_buy_item - only the
 * message, background path and confirm callback differ. */
void show_item_registration_dialog(void *store) {
    s32 text_build_message(M2C_UNK *, s32, void *, s32, s32);
    u32 get_spendable_points(void);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    void dialog_init(void *, void *, s32);
    void dialog_add_choice(void *, s32, s32, s32);
    void dialog_set_callback(void *, void *);
    s32 get_or_create_dialog_screen(void *);
    void message_widget_load_text(s32, void *);
    s32 collection_contains_item(s32, void *, s32);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_init(void *);
    M2C_UNK text_free(M2C_UNK *);
    void text_concat(void *, void *, void *);
    M2C_UNK text_append(void *, M2C_UNK);
    s32 text_get_data(void *);
    extern void *fmt_item_name_value;
    extern M2C_UNK path_ui_dir, path_all_in_one, path_default_bg;
    extern s32 g_collection_manager;
    extern void item_registration_confirm_callback(void *, void *);
    M2C_UNK dialogText[3], messageText[4];
    u8 dialog[44];
    M2C_UNK itemNameText[3], uiPathText[3], allInOneText[3], bgPathPrefix[3], defaultBgText[3], bgPathText[3];
    u16 priceValue;
    void *item;
    u16 price;
    void *screen;
    u8 selectedIndex;
    void *itemList;
    void *selectedEntry;

    screen = store;
    itemList = *(void **)((u8 *)screen + STORE_TAB_PAGE);
    selectedIndex = *(u8 *)((u8 *)itemList + STORE_PAGE_SELECTED_INDEX);
    if ((selectedIndex != STORE_PAGE_NO_SELECTION) && (selectedIndex < (u8)*(u32 *)((u8 *)itemList + STORE_PAGE_ENTRY_COUNT)))
        selectedEntry = *(void **)(*(u8 **)((u8 *)itemList + STORE_PAGE_ENTRIES) + selectedIndex * 4);
    else
        selectedEntry = NULL;
    item = *(void **)((u8 *)selectedEntry + STORE_ENTRY_ITEM);
    if ((*(u16 *)(*(u8 **)((u8 *)item + STORE_ITEM_INFO) + STORE_ITEM_PRICE) != 0) &&
        collection_contains_item(g_collection_manager, item, 0) == 0) {
        price = *(u16 *)(*(u8 **)((u8 *)item + STORE_ITEM_INFO) + STORE_ITEM_PRICE);
        if (price <= get_spendable_points()) {
            dialog_init(dialog, screen, DIALOG_MSG_NONE);
            text_init(itemNameText);
            message_widget_load_text(*(s32 *)((u8 *)screen + STORE_TAB_TITLE_WIDGET), itemNameText);
            priceValue = *(u16 *)(*(u8 **)((u8 *)item + STORE_ITEM_INFO) + STORE_ITEM_PRICE);
            *(u16 *)(dialog + DIALOG_MESSAGE_ID) = DIALOG_MSG_NONE;
            text_build_message(messageText, STORE_BUY_MESSAGE_ID, &fmt_item_name_value, text_get_data(itemNameText), (s32)priceValue);
            dialog_add_choice(dialog, STORE_BUY_CHOICE_YES, 0, 0);
            dialog_add_choice(dialog, STORE_BUY_CHOICE_NO, 1, 2);
            dialog_set_callback(dialog, item_registration_confirm_callback);
            text_load_from_string(uiPathText, &path_ui_dir);
            text_load_from_string(allInOneText, &path_all_in_one);
            text_concat(bgPathPrefix, uiPathText, allInOneText);
            text_load_from_string(defaultBgText, &path_default_bg);
            text_concat(bgPathText, bgPathPrefix, defaultBgText);
            text_append(dialogText, (M2C_UNK)bgPathText);
            text_free(bgPathText);
            text_free(defaultBgText);
            text_free(bgPathPrefix);
            text_free(allInOneText);
            text_free(uiPathText);
            *(s32 *)((u8 *)screen + STORE_TAB_DIALOG) = get_or_create_dialog_screen(dialog);
            hud_set_effect_state_for_ui_state(get_hud_context(), 2);
            text_free(itemNameText);
            text_free(dialogText);
            text_free(messageText);
            return;
        }
        hud_set_effect_state_for_ui_state(get_hud_context(), 6);
        return;
    }
    hud_set_effect_state_for_ui_state(get_hud_context(), 6);
}

/* Dialog confirmation callback for the store's "register item" dialog: on Yes,
 * marks the selected catalogue item registered, debits its price from the
 * spendable points, bumps its registration flag, saves the collection and then
 * refreshes the store item list.  Only the dialog-owner check gates the action.
 * SAME EXECUTION as user_store_tab_confirm_purchase and
 * user_store_concept_art_confirm_purchase: the three differ only in the tail
 * refresh helper (here user_store_mark_item_list_dirty).  The mini-figs confirm
 * callback follows the same scheme with an extra catalogue lookup. */
void item_registration_confirm_callback(void *screen, void *dialog) {
    extern s32 g_collection_manager;
    void mark_object_registered(s32, void *);
    u32 get_spendable_points(void);
    void set_spendable_points(u16);
    u8 is_object_registered(s32, void *);
    void set_object_registered(s32, void *, u8);
    void collection_commit_flags(s32);
    int settings_reload_and_stop_stream(int);
    int show_default_bg_dialog(void *);
    void user_store_mark_item_list_dirty(s32, s32);
    void item_menu_rebuild_chain(void *);
    void *page, *item, *obj;
    s32 manager;
    u32 index;
    u32 value;
    if (M2C_FIELD(dialog, void **, DIALOG_OWNER) != M2C_FIELD(screen, void **, STORE_TAB_DIALOG)) return;
    switch (M2C_FIELD(dialog, s32 *, DIALOG_SELECTION)) {
    case 0:
        page = M2C_FIELD(screen, void **, STORE_TAB_PAGE);
        index = M2C_FIELD(page, u8 *, STORE_PAGE_SELECTED_INDEX);
        if (index != 255 && index < (M2C_FIELD(page, u32 *, STORE_PAGE_ENTRY_COUNT) & 255))
            item = *(void **)(M2C_FIELD(page, u32 *, STORE_PAGE_ENTRIES) + index * 4);
        else item = NULL;
        obj = M2C_FIELD(item, void **, STORE_ENTRY_ITEM);
        mark_object_registered(g_collection_manager, obj);
        value = (u16)*(u16 *)((u8 *)*(void **)((u8 *)obj + STORE_ITEM_INFO) + STORE_ITEM_PRICE);
        set_spendable_points((u16)(get_spendable_points() - value));
        manager = g_collection_manager;
        set_object_registered(manager, obj, (u8)(is_object_registered(manager, obj) + 1));
        collection_commit_flags(g_collection_manager);
        if (settings_reload_and_stop_stream(0) && show_default_bg_dialog(screen)) return;
        user_store_mark_item_list_dirty((s32)screen, 1);
        break;
    case 1:
    default: break;
    }
    item_menu_rebuild_chain(M2C_FIELD(screen, void **, STORE_TAB_DIALOG));
    M2C_FIELD(screen, void **, STORE_TAB_DIALOG) = NULL;
}

/* Detail-list row refresh callback for the hints store: forwards (tab, 0) to
 * user_store_mark_item_list_dirty, which rebuilds the tab's item list from its
 * current page. SAME EXECUTION as user_store_mini_figs_rows_refresh_callback and
 * user_store_maps_refresh_tab_callback - all are 12-byte tail-call thunks that
 * pass (tab, 0) to their own mark/refresh helper; only the callee differs. */
void user_store_hints_rows_refresh_callback(s32 tab) {
    void user_store_mark_item_list_dirty(s32, s32);
    user_store_mark_item_list_dirty(tab, 0);
}

void user_store_hints_slot_08(void *menu) {
    /*
     * Bind the user-store hints screen's items: walk the USER_TAB_FLAGS_OBJ
     * descriptor list, cache each item in a menu widget slot by its info id, and
     * install a callback (purchase / selection / scroll) by the info high nibble.
     * Ids 62 and 65 are held for the trailing activate and scroll calls.
     * NOTE (same execution): user_store_concept_art_slot_08 and
     * user_store_maps_slot_08 run the same walk with different callbacks/slots.
     */
    M2C_UNK user_list_set_selection(s32, u8, s32, s32);
    M2C_UNK user_list_install_selection_widget(s32, s32, M2C_UNK);
    M2C_UNK scroll_widget_set_linked_list(s32, s32);
    extern M2C_UNK user_store_hints_purchase_callback;
    extern M2C_UNK user_store_hints_selection_callback;
    extern M2C_UNK user_store_hints_scroll_callback;
    void *activateItem;
    void *scrollItem;
    int i;
    long offset;
    u16 tag;
    u32 kind1, kind2, kind3;
    void *item;
    u8 *info;
    void *infoObj;
    user_screen_type_slot_08();
    activateItem = NULL;
    scrollItem = NULL;
    i = 0;
    if (i < (u32) M2C_FIELD(M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT)) {
        offset = 0;
        do {
            item = M2C_FIELD((M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ) + offset), void **, USER_TAB_ITEM_ARRAY);
            infoObj = M2C_FIELD(item, void **, USER_TAB_ITEM_INFO);
            if (infoObj != NULL) tag = M2C_FIELD(infoObj, u16 *, USER_TAB_ITEM_ID);
            else tag = USER_TAB_INVALID_ITEM_ID;
            if (tag != USER_TAB_INVALID_ITEM_ID) {
                switch (tag) {
                case USER_HINTS_ITEM_INFO: M2C_FIELD(menu, void **, STORE_TAB_AVAIL_WIDGET) = item; break;
                case USER_HINTS_ITEM_PANEL: M2C_FIELD(menu, void **, STORE_TAB_PAGE) = item; break;
                case USER_HINTS_ITEM_ACTIVATE: activateItem = item; break;
                case USER_HINTS_ITEM_SCROLL: scrollItem = item; break;
                case USER_HINTS_ITEM_SLOT_64: M2C_FIELD(menu, void **, STORE_TAB_TITLE_WIDGET) = item; break;
                case USER_HINTS_ITEM_SLOT_68: M2C_FIELD(menu, void **, STORE_TAB_POINTS_WIDGET) = item; break;
                case USER_HINTS_ITEM_SLOT_72: M2C_FIELD(menu, void **, STORE_TAB_PRICE_WIDGET) = item; break;
                case USER_HINTS_ITEM_SLOT_76: M2C_FIELD(menu, void **, STORE_TAB_SHORTFALL_WIDGET) = item; break;
                }
                item = M2C_FIELD((M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ) + offset), void **, USER_TAB_ITEM_ARRAY);
                info = M2C_FIELD(item, u8 **, USER_TAB_ITEM_INFO);
                if (info != NULL) kind1 = (u32)(*info << 24) >> 28;
                else kind1 = USER_HINTS_KIND_NONE;
                if (kind1 == USER_HINTS_KIND_PURCHASE) M2C_FIELD(item, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &user_store_hints_purchase_callback;
                item = M2C_FIELD((M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ) + offset), void **, USER_TAB_ITEM_ARRAY);
                info = M2C_FIELD(item, u8 **, USER_TAB_ITEM_INFO);
                if (info != NULL) kind2 = (u32)(*info << 24) >> 28;
                else kind2 = USER_HINTS_KIND_NONE;
                if (kind2 == USER_HINTS_KIND_SELECTION) M2C_FIELD(item, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &user_store_hints_selection_callback;
                item = M2C_FIELD((M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ) + offset), void **, USER_TAB_ITEM_ARRAY);
                info = M2C_FIELD(item, u8 **, USER_TAB_ITEM_INFO);
                if (info != NULL) kind3 = (u32)(*info << 24) >> 28;
                else kind3 = USER_HINTS_KIND_NONE;
                if (kind3 == USER_HINTS_KIND_SCROLL) M2C_FIELD(item, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &user_store_hints_scroll_callback;
            }
            i++;
            offset += 4;
        } while (i < (u32) M2C_FIELD(M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT));
    }
    if (activateItem != NULL) scroll_widget_set_linked_list(activateItem, M2C_FIELD(menu, void **, STORE_TAB_PAGE));
    if (scrollItem != NULL) {
        user_list_install_selection_widget(M2C_FIELD(menu, void **, STORE_TAB_PAGE), scrollItem, 31);
        user_list_set_selection(M2C_FIELD(menu, void **, STORE_TAB_PAGE), 0, 0, 0);
    }
    user_store_mark_item_list_dirty(menu, 1);
    ui_manager_set_active_widget(menu);
}

s32 user_store_hints_submenu_handler(void *node, M2C_UNK submenu) {
    M2C_UNK user_store_concept_art_top_refresh_menu_tree(M2C_UNK);
    s32 handled;
    u8 flag29;

    /* Relink the hints top screen's menu chain when this node's action gate and
     * modal flags are clear and its action code is STORE_HINTS_ACT_RELINK.
     * Same execution as user_store_maps_node_action, user_store_mini_figs_input_handler, cheats_menu_node_action
     * and func_020d7dbc; only the relink helper differs. */
    handled = 0;
    if ((M2C_FIELD(node, s32 *, STORE_HINTS_NODE_GATE) == 0) && (M2C_FIELD(node, u8 *, STORE_HINTS_NODE_FLAG28) == 0)) {
        flag29 = M2C_FIELD(node, u8 *, STORE_HINTS_NODE_FLAG29);
        if ((flag29 == 0) && ((flag29 != 0) || (M2C_FIELD(node, u16 *, STORE_HINTS_NODE_FLAG30) == 0)) && (M2C_FIELD(node, s32 *, STORE_HINTS_NODE_ACTION) == STORE_HINTS_ACT_RELINK)) {
            user_store_concept_art_top_refresh_menu_tree(submenu);
            handled = 1;
        }
    }
    return handled;
}

s32 user_store_hints_slot_12(void *tab, s32 active) {
    M2C_UNK resource_detail_widget_clear(s32);
    extern M2C_UNK g_item_objects;

    /* Deactivate the hints store tab: clear the cached selection and tear down the
     * shared resource-detail widget when its open flag is set; always returns 1.
     * NOTE (same execution): this clear / detail-teardown skeleton is shared with
     * user_store_maps_slot_12, user_store_mini_figs_slot_12 and the deactivation
     * branch of user_store_concept_art_slot_12, with different field offsets and
     * extra checks; no byte-identical twin is known. */
    if (active == 0) {
        M2C_FIELD(tab, s32 *, STORE_TAB_SELECTION) = 0;
        if (M2C_FIELD(tab, u8 *, STORE_TAB_DETAIL_SHOWN) != 0) {
            resource_detail_widget_clear(M2C_FIELD(&g_item_objects, s32 *, STORE_SCREEN_CONTAINER) + STORE_DETAIL_WIDGET);
        }
    }
    return 1;
}

s32 user_store_hints_purchase_callback(void *item, M2C_UNK event, void *store) {
    s32 user_button_widget_handle_input(void);
    void show_item_registration_dialog(void *);
    M2C_UNK user_store_concept_art_top_refresh_menu_tree(M2C_UNK);
    s32 ret;
    s32 itemId;

    /* On an activated hints-store button, read the clicked item's info id and dispatch:
     * STORE_ITEM_CMD_BUY opens the item registration dialog, MENU_ITEM_CMD_SYNC relinks
     * the store's menu tree. SAME EXECUTION: the maps and concept-art purchase callbacks
     * use this identical skeleton with their own buy/link callees. */
    ret = 0;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        u8 *info = M2C_FIELD(item, u8 **, USER_TAB_ITEM_INFO);
        itemId = (info != NULL) ? M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID) : USER_TAB_INVALID_ITEM_ID;
        if (itemId == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
        switch (itemId) {
        case STORE_ITEM_CMD_BUY:
            show_item_registration_dialog(store);
            ret = 1;
            break;
        case MENU_ITEM_CMD_SYNC:
            user_store_concept_art_top_refresh_menu_tree(store);
            ret = 1;
            break;
        }
    }
    return ret;
}

/* Selection callback installed on the user-store hints tab's items: after the
 * list input handler runs, it sets the title widget from the selected item's
 * catalogue text id, refreshes prices/availability and maps the input result to
 * HUD effect states.  Returns whether the event was handled.
 * NOTE (same execution): user_store_hints_scroll_callback is the hints tab's scroll twin (same
 * title/price refresh, different input source and HUD states), and
 * maps_selection_callback runs the same skeleton with the maps tab's lookup. */
s32 user_store_hints_selection_callback(void *sourceWidget, s32 eventKind, void *storeTab) {
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    M2C_UNK user_store_hints_refresh_price_and_availability(s32);
    s32 user_list_widget_handle_input(void);
    M2C_UNK set_widget_text_id(s32, u16);

    s32 inputResult;
    s32 titleWidget;
    u32 selectedIndex;
    void *page;
    void *selectedEntry;

    inputResult = user_list_widget_handle_input();
    titleWidget = M2C_FIELD(storeTab, s32 *, STORE_TAB_TITLE_WIDGET);
    if (titleWidget != 0) {
        page = M2C_FIELD(storeTab, void **, STORE_TAB_PAGE);
        selectedIndex = M2C_FIELD(page, u8 *, STORE_PAGE_SELECTED_INDEX);
        if ((selectedIndex != STORE_PAGE_NO_SELECTION) && (selectedIndex < (M2C_FIELD(page, u32 *, STORE_PAGE_ENTRY_COUNT) & 255))) {
            selectedEntry = *(void **)(M2C_FIELD(page, s32 *, STORE_PAGE_ENTRIES) + selectedIndex * 4);
        } else {
            selectedEntry = NULL;
        }
        set_widget_text_id(titleWidget, M2C_FIELD(M2C_FIELD(M2C_FIELD(selectedEntry, void **, STORE_ENTRY_ITEM), void **, CATALOG_INFO), u16 *, CATALOG_NAME_TEXT_ID));
    }
    user_store_hints_refresh_price_and_availability((s32)storeTab);
    if (inputResult == 9) {
        hud_set_effect_state_for_ui_state(get_hud_context(), 2);
    }
    if ((u32)(inputResult - 5) <= 3U) {
        hud_set_effect_state_for_ui_state(get_hud_context(), 0);
    }
    if (inputResult != 0) {
        return 1;
    }
    return 0;
}

s32 user_store_hints_scroll_callback(void *sourceWidget, s32 eventKind, void *storeTab) {
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    M2C_UNK user_store_hints_refresh_price_and_availability(s32);
    s32 scroll_widget_handle_input(void);
    M2C_UNK set_widget_text_id(s32, u16);

    s32 inputResult;
    s32 titleWidget;
    u32 selectedIndex;
    void *page;
    void *selectedEntry;

    /* Scroll-widget callback installed on the user-store hints tab's items. Like
     * user_store_hints_selection_callback it sets the title widget from the
     * selected catalogue item's name and refreshes prices/availability, but reads
     * its input from the scroll widget and resets the HUD effect only on accept.
     * Returns whether the event was handled.
     * NOTE (same execution): user_store_hints_selection_callback and
     * maps_selection_callback run the same title/price refresh with a different
     * input source and HUD mapping; no byte-identical whole-function twin. */
    inputResult = scroll_widget_handle_input();
    titleWidget = M2C_FIELD(storeTab, s32 *, STORE_TAB_TITLE_WIDGET);
    if (titleWidget != 0) {
        page = M2C_FIELD(storeTab, void **, STORE_TAB_PAGE);
        selectedIndex = M2C_FIELD(page, u8 *, STORE_PAGE_SELECTED_INDEX);
        if ((selectedIndex != STORE_PAGE_NO_SELECTION) && (selectedIndex < (M2C_FIELD(page, u32 *, STORE_PAGE_ENTRY_COUNT) & 255))) {
            selectedEntry = *(void **)(M2C_FIELD(page, s32 *, STORE_PAGE_ENTRIES) + selectedIndex * 4);
        } else {
            selectedEntry = NULL;
        }
        set_widget_text_id(titleWidget, M2C_FIELD(M2C_FIELD(M2C_FIELD(selectedEntry, void **, STORE_ENTRY_ITEM), void **, CATALOG_INFO), u16 *, CATALOG_NAME_TEXT_ID));
    }
    user_store_hints_refresh_price_and_availability((s32)storeTab);
    if (inputResult == UI_BTN_RESULT_ACTIVATE) {
        hud_set_effect_state_for_ui_state(get_hud_context(), 0);
    }
    if (inputResult != 0) {
        return 1;
    }
    return 0;
}

