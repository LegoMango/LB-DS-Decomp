/* 19 functions from 0x020C1F68 to 0x020C2F48 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

void settings_select_save_slot(u8);
void user_profile_select_clear_key_flags();
extern s32 g_selected_language[];
void *get_game_settings_record();
s32 get_hud_context();
M2C_UNK get_or_create_main_menu_screen();
#pragma cplusplus on
struct MenuNodeC2890 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual MenuNodeC2890 *next();
};
#pragma cplusplus off

#pragma cplusplus on
/*
 * Reuses the cached user-profile-select screen (item object 48) or allocates a
 * fresh one, then reconciles its three-level menu-node chain with `parent` via
 * menu_tree_compare / menu_tree_link_tail. A reused screen also re-creates its
 * menu child and runs the user_profile_select_setup_from_settings setup when its +28 field is set.
 * NOTE (same execution): the three-level comparison walk is shared verbatim with
 * get_or_create_user_store_concept_art_top_screen,
 * get_or_create_user_store_hints_top_screen, get_or_create_menu_child and
 * get_or_create_dialog_screen, but their setup and tails differ, so none has identical
 * execution to this function.
 */
extern "C" void *get_or_create_user_profile_select_screen(void *parent) {
    void user_profile_select_setup_from_settings(void *);
    void *effect_alloc(s32, void *, s32);
    void *user_profile_select_item_construct(void *);
    void *get_item_object(s32);
    s32 get_or_create_menu_child(s32);
    M2C_UNK menu_tree_compare(void *, void **, M2C_UNK, M2C_UNK);
    void menu_tree_link_tail(void *, void *, s32);
    extern void *data_0214d348;
    void *parentChild1b, *parentChild2b, *parentChild3b, *screenChild1b, *screenChild2b, *screenChild3b, *screenChild4b, *parentChild1, *parentChild2, *parentChild3, *screenChild1, *screenChild2, *screenChild3, *screenChild4, *screen;
    screen = get_item_object(USER_PROFILE_SELECT_SCREEN_ITEM_ID);
    if (screen) {
        M2C_FIELD(screen, s32 *, MENU_NODE_CHILD) = get_or_create_menu_child(0);
        menu_tree_compare(parent, (void **)screen, M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
        if (((MenuNodeC2890 *)screen)->next()) {
            if (parent) {
                parentChild1 = ((MenuNodeC2890 *)parent)->next();
                screenChild1 = ((MenuNodeC2890 *)screen)->next();
                menu_tree_compare(parentChild1, (void **)screenChild1, M2C_FIELD(screenChild1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((MenuNodeC2890 *)screenChild1)->next()) {
                    if (parentChild1) {
                        parentChild2 = ((MenuNodeC2890 *)parentChild1)->next();
                        screenChild2 = ((MenuNodeC2890 *)screenChild1)->next();
                        menu_tree_compare(parentChild2, (void **)screenChild2, M2C_FIELD(screenChild2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((MenuNodeC2890 *)screenChild2)->next()) {
                            if (parentChild2) {
                                parentChild3 = ((MenuNodeC2890 *)parentChild2)->next();
                                screenChild3 = ((MenuNodeC2890 *)screenChild2)->next();
                                menu_tree_compare(parentChild3, (void **)screenChild3, M2C_FIELD(screenChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                                if (((MenuNodeC2890 *)screenChild3)->next()) {
                                    if (parentChild3) {
                                        screenChild4 = ((MenuNodeC2890 *)screenChild3)->next();
                                        menu_tree_link_tail(screenChild4, ((MenuNodeC2890 *)parentChild3)->next(), 0);
                                    } else {
                                        menu_tree_link_tail(((MenuNodeC2890 *)screenChild3)->next(), 0, 0);
                                    }
                                }
                            } else {
                                screenChild3 = ((MenuNodeC2890 *)screenChild2)->next();
                                menu_tree_compare(0, (void **)screenChild3, M2C_FIELD(screenChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                                if (((MenuNodeC2890 *)screenChild3)->next()) {
                                    menu_tree_link_tail(((MenuNodeC2890 *)screenChild3)->next(), 0, 0);
                                }
                            }
                        }
                    } else {
                        screenChild2 = ((MenuNodeC2890 *)screenChild1)->next();
                        menu_tree_compare(0, (void **)screenChild2, M2C_FIELD(screenChild2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((MenuNodeC2890 *)screenChild2)->next()) {
                            screenChild3 = ((MenuNodeC2890 *)screenChild2)->next();
                            menu_tree_compare(0, (void **)screenChild3, M2C_FIELD(screenChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((MenuNodeC2890 *)screenChild3)->next()) {
                                menu_tree_link_tail(((MenuNodeC2890 *)screenChild3)->next(), 0, 0);
                            }
                        }
                    }
                }
            } else {
                screenChild1 = ((MenuNodeC2890 *)screen)->next();
                menu_tree_compare(0, (void **)screenChild1, M2C_FIELD(screenChild1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((MenuNodeC2890 *)screenChild1)->next()) {
                    screenChild2 = ((MenuNodeC2890 *)screenChild1)->next();
                    menu_tree_compare(0, (void **)screenChild2, M2C_FIELD(screenChild2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuNodeC2890 *)screenChild2)->next()) {
                        screenChild3 = ((MenuNodeC2890 *)screenChild2)->next();
                        menu_tree_compare(0, (void **)screenChild3, M2C_FIELD(screenChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((MenuNodeC2890 *)screenChild3)->next()) {
                            menu_tree_link_tail(((MenuNodeC2890 *)screenChild3)->next(), 0, 0);
                        }
                    }
                }
            }
        }

        if (M2C_FIELD(screen, s32 *, 28))
            user_profile_select_setup_from_settings(screen);
    } else {
        screen = effect_alloc(92, &data_0214d348, 77);
        if (screen)
            screen = user_profile_select_item_construct(screen);
        menu_tree_compare(parent, (void **)screen, M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
        if (((MenuNodeC2890 *)screen)->next()) {
            if (parent) {
                parentChild1b = ((MenuNodeC2890 *)parent)->next();
                screenChild1b = ((MenuNodeC2890 *)screen)->next();
                menu_tree_compare(parentChild1b, (void **)screenChild1b, M2C_FIELD(screenChild1b, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((MenuNodeC2890 *)screenChild1b)->next()) {
                    if (parentChild1b) {
                        parentChild2b = ((MenuNodeC2890 *)parentChild1b)->next();
                        screenChild2b = ((MenuNodeC2890 *)screenChild1b)->next();
                        menu_tree_compare(parentChild2b, (void **)screenChild2b, M2C_FIELD(screenChild2b, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((MenuNodeC2890 *)screenChild2b)->next()) {
                            if (parentChild2b) {
                                parentChild3b = ((MenuNodeC2890 *)parentChild2b)->next();
                                screenChild3b = ((MenuNodeC2890 *)screenChild2b)->next();
                                menu_tree_compare(parentChild3b, (void **)screenChild3b, M2C_FIELD(screenChild3b, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                                if (((MenuNodeC2890 *)screenChild3b)->next()) {
                                    if (parentChild3b) {
                                        screenChild4b = ((MenuNodeC2890 *)screenChild3b)->next();
                                        menu_tree_link_tail(screenChild4b, ((MenuNodeC2890 *)parentChild3b)->next(), 0);
                                    } else {
                                        menu_tree_link_tail(((MenuNodeC2890 *)screenChild3b)->next(), 0, 0);
                                    }
                                }
                            } else {
                                screenChild3b = ((MenuNodeC2890 *)screenChild2b)->next();
                                menu_tree_compare(0, (void **)screenChild3b, M2C_FIELD(screenChild3b, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                                if (((MenuNodeC2890 *)screenChild3b)->next()) {
                                    menu_tree_link_tail(((MenuNodeC2890 *)screenChild3b)->next(), 0, 0);
                                }
                            }
                        }
                    } else {
                        screenChild2b = ((MenuNodeC2890 *)screenChild1b)->next();
                        menu_tree_compare(0, (void **)screenChild2b, M2C_FIELD(screenChild2b, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((MenuNodeC2890 *)screenChild2b)->next()) {
                            screenChild3b = ((MenuNodeC2890 *)screenChild2b)->next();
                            menu_tree_compare(0, (void **)screenChild3b, M2C_FIELD(screenChild3b, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((MenuNodeC2890 *)screenChild3b)->next()) {
                                menu_tree_link_tail(((MenuNodeC2890 *)screenChild3b)->next(), 0, 0);
                            }
                        }
                    }
                }
            } else {
                screenChild1b = ((MenuNodeC2890 *)screen)->next();
                menu_tree_compare(0, (void **)screenChild1b, M2C_FIELD(screenChild1b, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((MenuNodeC2890 *)screenChild1b)->next()) {
                    screenChild2b = ((MenuNodeC2890 *)screenChild1b)->next();
                    menu_tree_compare(0, (void **)screenChild2b, M2C_FIELD(screenChild2b, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuNodeC2890 *)screenChild2b)->next()) {
                        screenChild3b = ((MenuNodeC2890 *)screenChild2b)->next();
                        menu_tree_compare(0, (void **)screenChild3b, M2C_FIELD(screenChild3b, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((MenuNodeC2890 *)screenChild3b)->next()) {
                            menu_tree_link_tail(((MenuNodeC2890 *)screenChild3b)->next(), 0, 0);
                        }
                    }
                }
            }
        }
    }
    return screen;
}
#pragma cplusplus off

/* Snapshots the active settings save slot into USER_PROFILE_SELECT_ACTIVE_SLOT,
 * resyncs the profile-select slot rows and clears the confirm/changed flags.
 * NOTE (same execution): the trailing +89/+90 clear is the same two stores
 * user_profile_select_item_construct performs when it constructs the screen. */
void user_profile_select_setup_from_settings(void *screen) {
    void user_profile_select_sync_settings_slots(void *);
    extern u8 gGameSettingsState;
    M2C_FIELD(screen, u8 *, USER_PROFILE_SELECT_ACTIVE_SLOT) = *(volatile u8 *)&gGameSettingsState;
    user_profile_select_sync_settings_slots(screen);
    M2C_FIELD(screen, s8 *, USER_PROFILE_SELECT_CONFIRMED) = 0;
    M2C_FIELD(screen, s8 *, USER_PROFILE_SELECT_CHANGED) = 0;
}

s32 user_profile_select_slot_05(void *screen) {
    s32 callback_entry_create(M2C_UNK *, void *, M2C_UNK);
    M2C_UNK text_overlay_effect_destroy();
    M2C_UNK set_game_language(s32);
    void *get_game_settings_record();
    s32 user_screen_messages_free(void *);
    M2C_UNK text_overlay_set_icons(M2C_UNK, s32);
    extern M2C_UNK user_profile_select_redraw;

    /* On a selection change, adopt the language stored in the game settings,
       rebuild the text overlay and queue user_profile_select_redraw; while that
       callback's flag is set, hold off on the rest of the frame update.
       NOTE (same execution): no whole-function twin — item_view_update follows the
       same change/redraw/delegate shape but takes its language from the selected
       list entry instead of the game settings record. */
    if (M2C_FIELD(screen, u8 *, USER_PROFILE_SELECT_CHANGED) != 0) {
        M2C_FIELD(screen, u8 *, USER_PROFILE_SELECT_CONFIRMED) = 1U;
        set_game_language(M2C_FIELD(get_game_settings_record(), s32 *, 4));
        text_overlay_effect_destroy();
        text_overlay_set_icons(1, callback_entry_create(&user_profile_select_redraw, screen, 0));
        M2C_FIELD(screen, u8 *, USER_PROFILE_SELECT_CHANGED) = 0U;
    }
    if (M2C_FIELD(screen, u8 *, USER_PROFILE_SELECT_CONFIRMED) != 0) {
        return 0;
    }
    return user_screen_messages_free(screen);
}


#pragma opt_propagation off
void user_profile_select_sync_settings_slots(void *arg0) {
    /* Same execution as target: only remaining diff is bls vs beq on non-negative count check. */
    s32 settings_slot_count(void);
    u32 settings_save_all_slots(void);
    void *effect_alloc(s32, void *, s32);
    void effect_free(void *);
    void settings_select_save_slot(u8);
    void settings_notice_dialog_callback(void *, void *);
    s32 show_default_bg_dialog(void *);
    void show_message_dialog(void *, void *);
    void menu_tree_set_selected_child(void *, u8);
    s32 set_widget_text_id(s32, s32);
    void set_widget_text_object(void *, void *);
    s32 text_load_from_string(s32 *, s32 *);
    void text_init_copy(void *, void *, void *, s32);
    s32 text_free(s32 *);
    extern u8 gGameSettingsState;
    extern u8 g_settings_slot_none;
    extern void *data_0214d348;
    u8 str2[12];
    u8 str1[12];
    u8 old;
    u8 *buf;
    register void *tag = &data_0214d348;
    u32 offset;
    u32 i;
    void *entry;
    u8 *row;
    void *obj;
    void *text;
    u8 *flags;

    old = *(u8 *)&gGameSettingsState;
    buf = effect_alloc(48 * settings_slot_count(), tag, 129);
    switch (settings_save_all_slots()) {
    case 0:
        break;
    case 1:
    case 2:
        if (show_default_bg_dialog(arg0)) {
            return;
        }
        break;
    case 3:
        show_message_dialog(arg0, (void *)&settings_notice_dialog_callback);
        break;
    }
    i = 0;
    if (settings_slot_count() == 0U) {
    } else {
        row = buf;
        offset = i;
        do {
            entry = (u8 *)M2C_FIELD(arg0, void **, 76) + offset;
            obj = M2C_FIELD(entry, void **, 0);
            if (obj) {
                if (*row) {
                    text = M2C_FIELD(obj, void **, 20);
                    if (text) {
                        set_widget_text_id((s32)text, 177);
                    }
                    M2C_FIELD(entry, u8 *, 4) = 0;
                } else {
                    text_load_from_string((s32 *)str1, (s32 *)(row + 1));
                    text_init_copy(str2, str1, &data_0214d348, 166);
                    text_free((s32 *)str1);
                    text = M2C_FIELD(M2C_FIELD(entry, void **, 0), void **, 20);
                    if (text) {
                        set_widget_text_object(text, str2);
                    }
                    M2C_FIELD(entry, u8 *, 4) = *row == 0;
                    text_free((s32 *)str2);
                }
            }
            offset += 8;
            row += 48;
            i++;
        } while (i < settings_slot_count());
    }
    effect_free(buf);
    if (old != g_settings_slot_none) {
        settings_select_save_slot(old);
        menu_tree_set_selected_child(arg0, M2C_FIELD(M2C_FIELD(((void **)M2C_FIELD(arg0, void **, 76))[old * 2], void **, 4), u8 *, 1));
        flags = M2C_FIELD(M2C_FIELD(arg0, void **, 64), u8 **, 4);
        *flags &= ~2;
        return;
    }
    flags = M2C_FIELD(M2C_FIELD(arg0, void **, 64), u8 **, 4);
    *flags |= 2;
}
#pragma opt_propagation reset
#pragma cplusplus on
/*
 * Reconciles a menu view's node tree with the item-object table: walks the view's
 * three-level node tree (child via vtable slot m3) alongside the item tree rooted
 * at g_item_objects[itemIndex], emitting menu_tree_compare events for each pair
 * and linking leftover item nodes with menu_tree_link_reverse. The walk itself matches the
 * other menu-tree refresh helpers, but this function's setup and tail differ, so
 * none of them has identical execution to it.
 */
extern "C" void menu_tree_sync_items(void *view) {
    s32 settings_save_active_slot(M2C_UNK);
    M2C_UNK hud_set_effect_state_for_ui_state(s32, M2C_UNK);
    M2C_UNK menu_tree_link_reverse(s32, s32, M2C_UNK);
    M2C_UNK menu_tree_compare(void *, void **, M2C_UNK, M2C_UNK);
    M2C_UNK show_default_bg_dialog(void *);
    extern u8 g_settings_slot_none;
    extern u8 gGameSettingsState;
    extern M2C_UNK g_item_objects;
    void *itemNode;
    void *viewNode;
    s32 expanded;
    s32 itemIndex;

    viewNode = (void *)view;
    itemIndex = *(s32 *)((u8 *)viewNode + 24);
    if (itemIndex < 98) {
        itemNode = ((void **)&g_item_objects)[itemIndex];
    } else {
        itemNode = 0;
    }
    if (M2C_FIELD(view, u8 *, 88) != g_settings_slot_none && M2C_FIELD(view, u8 *, 88) != gGameSettingsState)
        settings_select_save_slot(M2C_FIELD(view, u8 *, 88));
    if (settings_save_active_slot(0)) {
        if (show_default_bg_dialog(view))
            return;
        return;
    }
    if (itemNode == 0)
        itemNode = (void *)get_or_create_main_menu_screen(0);
    expanded = (*(u8 *)((u8 *)viewNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, (void **)itemNode, expanded, 1);
    if (((MenuNodeC2890 *)viewNode)->next() == 0) {
        goto tail;
    }
    if (itemNode == 0) {
        goto nchain;
    }
    itemNode = ((MenuNodeC2890 *)itemNode)->next();
    viewNode = ((MenuNodeC2890 *)viewNode)->next();
    expanded = (*(u8 *)((u8 *)viewNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, (void **)itemNode, expanded, 1);
    if (((MenuNodeC2890 *)viewNode)->next() == 0) {
        goto tail;
    }
    if (itemNode == 0) {
        goto b6c;
    }
    itemNode = ((MenuNodeC2890 *)itemNode)->next();
    viewNode = ((MenuNodeC2890 *)viewNode)->next();
    expanded = (*(u8 *)((u8 *)viewNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, (void **)itemNode, expanded, 1);
    if (((MenuNodeC2890 *)viewNode)->next() == 0) {
        goto tail;
    }
    if (itemNode == 0) {
        goto b2c;
    }
    itemNode = ((MenuNodeC2890 *)itemNode)->next();
    viewNode = ((MenuNodeC2890 *)viewNode)->next();
    expanded = (*(u8 *)((u8 *)viewNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, (void **)itemNode, expanded, 1);
    if (((MenuNodeC2890 *)viewNode)->next() == 0) {
        goto tail;
    }
    if (itemNode == 0) {
        goto b1a;
    }
    viewNode = ((MenuNodeC2890 *)viewNode)->next();
    menu_tree_link_reverse((s32)viewNode, (s32)((MenuNodeC2890 *)itemNode)->next(), 1);
    goto tail;

b1a:
    viewNode = ((MenuNodeC2890 *)viewNode)->next();
    menu_tree_link_reverse((s32)viewNode, 0, 1);
    goto tail;

b2c:
    itemNode = ((MenuNodeC2890 *)viewNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (((MenuNodeC2890 *)itemNode)->next() == 0) {
        goto tail;
    }
    menu_tree_link_reverse((s32)((MenuNodeC2890 *)itemNode)->next(), 0, 1);
    goto tail;

b6c:
    itemNode = ((MenuNodeC2890 *)viewNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (((MenuNodeC2890 *)itemNode)->next() == 0) {
        goto tail;
    }
    itemNode = ((MenuNodeC2890 *)itemNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (((MenuNodeC2890 *)itemNode)->next() == 0) {
        goto tail;
    }
    menu_tree_link_reverse((s32)((MenuNodeC2890 *)itemNode)->next(), 0, 1);
    goto tail;

nchain:
    itemNode = ((MenuNodeC2890 *)viewNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (((MenuNodeC2890 *)itemNode)->next() == 0) {
        goto tail;
    }
    itemNode = ((MenuNodeC2890 *)itemNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (((MenuNodeC2890 *)itemNode)->next() == 0) {
        goto tail;
    }
    itemNode = ((MenuNodeC2890 *)itemNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (((MenuNodeC2890 *)itemNode)->next() == 0) {
        goto tail;
    }
    menu_tree_link_reverse((s32)((MenuNodeC2890 *)itemNode)->next(), 0, 1);

tail:
    M2C_FIELD(view, u8 *, 11) = 1;
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
}
extern "C" void user_profile_select_activate_item(void *screen) {
    /*
     * Activates the selected user-profile option (item ids 568..570 -> slots 0..2):
     * clears pending key flags, picks that entry from the screen's item table, plays
     * the confirmation cues, then — if the picked id differs from the global target
     * id — marks the selection changed and emits the four-level menu-tree comparison
     * walk; an inactive entry instead opens the inactive-item screen.
     * No other function has identical execution: this comparison walk is the same
     * pattern used by menu_tree_refresh, menu_tree_sync_items, get_or_create_main_menu_screen and
     * world_view_objectives_event, but their setup and teardown differ.
     */
    s32 settings_save_active_slot(M2C_UNK);
    void hud_set_value(s32);
    void hud_set_slot_value(u8);
    void hud_set_channel_value(u8);
    void menu_tree_link_tail(void *, s32, s32);
    void func_020b6aa4(void *);
    M2C_UNK menu_tree_compare(void *, void **, M2C_UNK, M2C_UNK);
    void *menu_tree_get_selected_child();
    s32 show_default_bg_dialog(void *);
    u32 itemIndex = 0;
    u32 itemId;
    u8 *selectedItem;
    void *itemEntry;
    MenuNodeC2890 *node;
    s32 targetId;
    u8 byteValue;
    s32 currentId;
    selectedItem = *(u8 **)((u8 *)menu_tree_get_selected_child() + 4);
    if (selectedItem)
        itemId = *(u16 *)(selectedItem + 2);
    else
        itemId = 65535;
    switch (itemId) {
    case USER_PROFILE_SELECT_ITEM_0:
        itemIndex = 0;
        break;
    case USER_PROFILE_SELECT_ITEM_1:
        itemIndex = 1;
        break;
    case USER_PROFILE_SELECT_ITEM_2:
        itemIndex = 2;
        break;
    }
    user_profile_select_clear_key_flags(screen);
    itemEntry = (u8 *)*(void **)((u8 *)screen + USER_PROFILE_SELECT_ENTRIES) + itemIndex * 8;
    settings_select_save_slot((u8)itemIndex);
    if (!itemEntry || !*(void **)itemEntry)
        return;
    if (!*((u8 *)itemEntry + USER_PROFILE_SELECT_ENTRY_ENABLED))
        goto inactive;
    if (settings_save_active_slot(0)) {
        if (show_default_bg_dialog(screen))
            return;
        return;
    }
    get_hud_context();
    hud_set_value(127);
    byteValue = *(u8 *)get_game_settings_record();
    get_hud_context();
    hud_set_channel_value(byteValue);
    byteValue = *((u8 *)get_game_settings_record() + 1);
    get_hud_context();
    hud_set_slot_value(byteValue);
    targetId = g_selected_language[0];
    currentId = *(s32 *)((u8 *)get_game_settings_record() + 4);
    if (currentId != targetId) {
        *((u8 *)screen + USER_PROFILE_SELECT_CHANGED) = 1;
        get_or_create_main_menu_screen(screen);
        node = *(MenuNodeC2890 **)((u8 *)screen + MENU_NODE_CHILD);
        menu_tree_compare(0, (void **)node, *((u8 *)node + MENU_NODE_COLLAPSED_FLAG) == 0, 0);
        if (node->next()) {
            node = node->next();
            menu_tree_compare(0, (void **)node, *((u8 *)node + MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (node->next()) {
                node = node->next();
                menu_tree_compare(0, (void **)node, *((u8 *)node + MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (node->next()) {
                    node = node->next();
                    menu_tree_compare(0, (void **)node, *((u8 *)node + MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (node->next())
                        menu_tree_link_tail(node->next(), 0, 0);
                }
            }
        }
    } else
        get_or_create_main_menu_screen(screen);
    *((u8 *)screen + MENU_NODE_DIRTY) = 1;
    return;
inactive:
    func_020b6aa4(screen);
}
#pragma cplusplus off
/* Dialog callback for the one-button settings-save notice raised by the profile-select
 * settings sync: rebuild the item-menu chain owned by the notice dialog and then
 * revalidate every settings slot. The owner-screen argument is unused.
 * NOTE (same execution): the two-call forwarder shape is shared with
 * hud_refresh_unit_icons and mission_get_active_param_blueprint_list (different callees),
 * and message_dialog_default_callback performs the same rebuild/validate pair plus HUD
 * and video-mode work; no byte-identical whole-function twin is known. */
void settings_notice_dialog_callback(void *itemView, void *dialogScreen) {
    M2C_UNK item_menu_rebuild_chain(s32);
    M2C_UNK settings_validate_all_slots();
    item_menu_rebuild_chain(M2C_FIELD(dialogScreen, s32 *, DIALOG_OWNER));
    settings_validate_all_slots();
}

/* Handles the menu event emitted by the "inactive entry" two-choice dialog opened
 * in user_profile_select_item_callback (MENU_ITEM_CMD_INACTIVE).  Only events whose
 * owner matches this screen's cached dialog handle are acted on: choice 0 restores
 * the highlighted option via func_020c2e7c, runs the shared settings/dialog guard
 * and rebuilds the option rows; choice 1 just rebuilds the item chain.  The cached
 * handle is cleared in both cases and the two scratch text buffers are always freed.
 * Shares the owner/selection dispatch of customize_army_confirm_result, but its case
 * bodies differ, so no function has identical execution. */
void user_profile_select_inactive_confirm_result(void *screen, void *dialogEvent) {
    void settings_reset_to_defaults(void);
    void settings_select_save_slot(u8);
    s32 settings_reload_and_stop_stream(s32);
    void dialog_init(void *, void *, s32);
    M2C_UNK item_menu_rebuild_chain(s32);
    void user_profile_select_sync_settings_slots(void *);
    void func_020c2e7c(void *);
    s32 show_default_bg_dialog(void *);
    M2C_UNK text_free(M2C_UNK *);
    extern u8 g_settings_slot_none;
    u8 unusedText[12];
    u8 message[16];
    u8 dialog[44];
    s32 settingsResult;

    dialog_init(dialog, screen, 65535);
    if (M2C_FIELD(dialogEvent, s32 *, DIALOG_OWNER) == M2C_FIELD(screen, s32 *, USER_PROFILE_SELECT_DIALOG_HANDLE)) {
        switch (M2C_FIELD(dialogEvent, s32 *, DIALOG_SELECTION)) {
        case 0:
            func_020c2e7c(screen);
            settings_reset_to_defaults();
            settingsResult = settings_reload_and_stop_stream(1);
            if (settingsResult != 0) {
                if (settingsResult == 1) {
                    if (show_default_bg_dialog(screen) != 0) {
                        text_free((M2C_UNK *)unusedText);
                        text_free((M2C_UNK *)message);
                        return;
                    }
                } else {
                    if (show_default_bg_dialog(screen) != 0) {
                        text_free((M2C_UNK *)unusedText);
                        text_free((M2C_UNK *)message);
                        return;
                    }
                }
            }
            settings_select_save_slot(g_settings_slot_none);
            user_profile_select_sync_settings_slots(screen);
            item_menu_rebuild_chain(M2C_FIELD(screen, s32 *, USER_PROFILE_SELECT_DIALOG_HANDLE));
            M2C_FIELD(screen, s32 *, USER_PROFILE_SELECT_DIALOG_HANDLE) = 0;
            break;
        case 1:
            item_menu_rebuild_chain(M2C_FIELD(screen, s32 *, USER_PROFILE_SELECT_DIALOG_HANDLE));
            M2C_FIELD(screen, s32 *, USER_PROFILE_SELECT_DIALOG_HANDLE) = 0;
            break;
        }
    }
    text_free((M2C_UNK *)unusedText);
    text_free((M2C_UNK *)message);
}

void user_profile_select_redraw(void *screen) {
    M2C_UNK get_or_create_main_menu_screen(M2C_UNK);
    M2C_UNK menu_tree_transfer_clear_primary();
    M2C_UNK menu_tree_transfer_clear_secondary();
    M2C_UNK ui_manager_clear_deferred_widgets();
    /* Clear the profile-select confirmation flag, reset both menu-tree focus
     * transfers and the UI manager's deferred widgets, put the sub-screen in BG
     * mode 7 and recreate the main-menu screen. SAME EXECUTION:
     * item_view_redraw_complete runs the same transfer reset, UI clear, mode-7
     * reprogramming and main-menu recreate chain; it clears a different flag and
     * also calls ui_state_effect_set_active at the end. */
    M2C_FIELD(screen, s8 *, USER_PROFILE_SELECT_CONFIRMED) = 0;
    menu_tree_transfer_clear_secondary();
    menu_tree_transfer_clear_primary();
    ui_manager_clear_deferred_widgets();
    *(s32 *)REG_DISPCNT_SUB = DISPCNT_BG_MODE_7 | (*(s32 *)REG_DISPCNT_SUB & DISPCNT_BG_MODE_CLEAR_MASK);
    get_or_create_main_menu_screen(0);
}

#pragma thumb on
void user_profile_select_slot_08(void *screen) {
    /* Bind the user-profile-select screen's child widgets: run the shared slot_08
     * setup, walk the descriptor list, cache the three profile-option widgets
     * and the inactive/activate/sync command widgets, and install
     * user_profile_select_item_callback on kind-1 items. Then refresh the node.
     * NOTE (same execution): the descriptor walk, id switch and kind-callback
     * install are the shared *_slot_08 pattern (closest is
     * user_campaign_score_slot_08); only the id table and cached widget fields
     * differ. */
    void user_screen_type_slot_08(void);
    void user_profile_select_setup_from_settings(void *);
    void ui_manager_set_active_widget(void *);
    extern s32 user_profile_select_item_callback(void *, void *, void *);
    u32 i;
    s32 idx;
    long offset;
    u16 id;
    u32 kind;
    void *p;
    void *q;
    void *fp;
    u32 zero;
    user_screen_type_slot_08();
    i = 0;
    zero = 0;
    if (M2C_FIELD(M2C_FIELD(screen, void **, MENU_NODE_STATE_FLAGS), u8 *, USER_TAB_ITEM_COUNT) <= zero) {
        /* skip */
    } else {
        fp = (void *)&user_profile_select_item_callback;
        offset = 0;
        do {
            p = M2C_FIELD((M2C_FIELD(screen, void **, MENU_NODE_STATE_FLAGS) + offset), void **, USER_TAB_ITEM_ARRAY);
            q = M2C_FIELD(p, void **, USER_TAB_ITEM_INFO);
            if (q)
                id = M2C_FIELD(q, u16 *, USER_TAB_ITEM_ID);
            else
                id = USER_TAB_INVALID_ITEM_ID;
            if (id != USER_TAB_INVALID_ITEM_ID) {
                idx = -1;
                switch (id) {
                case USER_PROFILE_SELECT_ITEM_0:
                    idx = 0;
                    break;
                case USER_PROFILE_SELECT_ITEM_1:
                    idx = 1;
                    break;
                case USER_PROFILE_SELECT_ITEM_2:
                    idx = 2;
                    break;
                case MENU_ITEM_CMD_INACTIVE:
                    M2C_FIELD(screen, void **, 68) = p;
                    break;
                case MENU_ITEM_CMD_ACTIVATE:
                    M2C_FIELD(screen, void **, 72) = p;
                    break;
                case MENU_ITEM_CMD_SYNC:
                    M2C_FIELD(screen, void **, 64) = p;
                    break;
                }
                if (idx >= 0)
                    M2C_FIELD(M2C_FIELD(screen, void **, USER_PROFILE_SELECT_ENTRIES), void **, idx * 8) =
                        M2C_FIELD((M2C_FIELD(screen, void **, MENU_NODE_STATE_FLAGS) + offset), void **, USER_TAB_ITEM_ARRAY);
                p = M2C_FIELD((M2C_FIELD(screen, void **, MENU_NODE_STATE_FLAGS) + offset), void **, USER_TAB_ITEM_ARRAY);
                q = M2C_FIELD(p, void **, USER_TAB_ITEM_INFO);
                if (q)
                    kind = (u32)(M2C_FIELD(q, u8 *, USER_TAB_ITEM_FLAGS) << 24) >> 28;
                else
                    kind = USER_TAB_ITEM_KIND_NONE;
                if (kind == USER_TAB_ITEM_KIND_CALLBACK)
                    M2C_FIELD(p, void **, USER_TAB_ITEM_CALLBACK) = fp;
            }
            i++;
            offset += 4;
        } while (i < M2C_FIELD(M2C_FIELD(screen, void **, MENU_NODE_STATE_FLAGS), u8 *, USER_TAB_ITEM_COUNT));
    }
    user_profile_select_setup_from_settings(screen);
    ui_manager_set_active_widget(screen);
}
#pragma thumb reset
s32 user_profile_select_item_event_handler(void *event, void *screen) {
    /*
     * Item-object activation handler installed at +56 of the user-profile-select
     * screen. Only kind-0 menu events with all three flag fields clear are handled:
     * command 2 resyncs the menu-tree items (unless an entity is flagged and no
     * sync item is bound), command 1 activates the highlighted profile option.
     * Returns 1 when a command was handled.
     * NOTE (same execution): no byte-identical twin. The kind/flag/command prefix
     * is shared verbatim with objectives_item_event_handler, menu_item_event_handler,
     * customize_army_faction_item_event_handler, customize_army_item_activation_handler and user_create_new_profile_node_action_dispatch, but each of them dispatches
     * different command ids to different helpers, so none has identical execution.
     */
    void menu_tree_sync_items(void *);
    void user_profile_select_activate_item(void *);
    s32 entity_is_flagged();
    s32 handled;
    s32 isSync;
    s32 flagsClear;
    s32 flagsABClear;
    s32 flagAClear;
    u8 flagBRead;

    handled = 0;
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == ITEM_EVT_KIND) {
        isSync = 0;
        flagsClear = 0;
        flagsABClear = 0;
        if (M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_A) == 0) {
            flagAClear = 1;
        } else {
            flagAClear = 0;
        }
        if ((flagAClear != 0) && (M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_B) == 0)) {
            flagsABClear = 1;
        }
        if ((flagsABClear != 0) && ((M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_B) != 0) || (M2C_FIELD(event, u16 *, ITEM_EVT_FLAG_C) == 0))) {
            flagsClear = 1;
        }
        if ((flagsClear != 0) && (M2C_FIELD(event, s32 *, ITEM_EVT_CMD) == USER_PROFILE_SELECT_ITEM_EVT_SYNC)) {
            isSync = 1;
        }
        if (isSync != 0) {
            if ((M2C_FIELD(screen, s32 *, USER_PROFILE_SELECT_SYNC_ITEM) != 0) && (entity_is_flagged() == 0)) {
                menu_tree_sync_items(screen);
            }
            handled = 1;
        } else if (flagAClear != 0) {
            flagBRead = M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_B);
            if ((flagBRead == 0) && ((flagBRead != 0) || (M2C_FIELD(event, u16 *, ITEM_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, ITEM_EVT_CMD) == USER_PROFILE_SELECT_ITEM_EVT_ACTIVATE)) {
                user_profile_select_activate_item(screen);
                handled = 1;
            }
        }
    }
    return handled;
}

/*
 * Per-item event callback registered on kind-1 menu nodes of the user-profile-select
 * screen (and its siblings). When the input gate allows it, dispatch the selected
 * item's id: the three profile ids select/confirm the highlighted option, 327
 * resyncs the menu tree, 326 activates the option, and 328 builds a two-choice
 * "inactive entry" dialog (message 348 formatted with the entry's text) whose result
 * is handled by user_profile_select_inactive_confirm_result. Returns 1 when an item was handled.
 * NOTE (same execution): the case-328 dialog build (dialog_init, two
 *   dialog_add_choice choices, dialog_set_callback, get_or_create_dialog_screen and the two text_free
 *   calls) is the same two-choice dialog execution as item_detail_open_select_dialog; only the
 *   message, the choice flag and the callback differ. The text_free of the
 *   uninitialised buffer is kept because the original emits it.
 */
s32 user_profile_select_item_callback(void *itemNode, void *event, void *screen) {
    extern u32 data_0214d364;
    void user_profile_select_inactive_confirm_result(void *, void *);
    void *menu_tree_get_selected_child();
    void menu_tree_set_selected_child(void *, u8);
    u8 unusedText[12];
    u8 message[16];
    u8 dialog[44];
    s32 handled;
    s32 itemId;
    s32 slot;
    void *info;
    handled = 0;
    if (user_button_widget_handle_input() == 1) {
        info = M2C_FIELD(itemNode, void **, 4);
        itemId = info ? M2C_FIELD(info, u16 *, 2) : 65535;
        switch (itemId) {
        case USER_PROFILE_SELECT_ITEM_0:
        case USER_PROFILE_SELECT_ITEM_1:
        case USER_PROFILE_SELECT_ITEM_2:
            if (M2C_FIELD(event, s32 *, 12) == 1) {
                if (menu_tree_get_selected_child(screen) == itemNode) {
                    user_profile_select_activate_item(screen);
                    handled = 1;
                } else
                    menu_tree_set_selected_child(screen, M2C_FIELD(M2C_FIELD(itemNode, void **, 4), u8 *, 1));
            }
            break;
        case MENU_ITEM_CMD_SYNC:
            menu_tree_sync_items(screen);
            handled = 1;
            break;
        case MENU_ITEM_CMD_ACTIVATE:
            user_profile_select_activate_item(screen);
            handled = 1;
            break;
        case MENU_ITEM_CMD_INACTIVE:
            slot = -1;
            info = M2C_FIELD(menu_tree_get_selected_child(screen), void **, 4);
            itemId = info ? M2C_FIELD(info, u16 *, 2) : 65535;
            switch (itemId) {
            case USER_PROFILE_SELECT_ITEM_0:
                slot = 0;
                break;
            case USER_PROFILE_SELECT_ITEM_1:
                slot = 1;
                break;
            case USER_PROFILE_SELECT_ITEM_2:
                slot = 2;
                break;
            }
            dialog_init(dialog, screen, 65535);
            info = M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, USER_PROFILE_SELECT_ENTRIES), void **, slot * 8), void **, 20);
            if (info) {
                if (!text_get_length(info + 20))
                    info = 0;
                else
                    info += 20;
            } else
                info = 0;
            *(u16 *)(dialog + 24) = 65535;
            text_build_message(message, 348, &data_0214d364, text_get_data(info));
            dialog_add_choice(dialog, 342, 0, 0);
            dialog_add_choice(dialog, 343, 1, 0);
            dialog_set_callback(dialog, user_profile_select_inactive_confirm_result);
            M2C_FIELD(screen, s32 *, 84) = get_or_create_dialog_screen(dialog);
            handled = 1;
            text_free(unusedText);
            text_free(message);
            break;
        }
    }
    return handled;
}

/* Per-frame hook for the user-profile-select screen: finds the highlighted
 * option's entry, greys out the "inactive" command and swaps the "activate"
 * command's label when that option is disabled, then runs the shared menu update
 * and clears the menu-tree dirty flag. NOTE (same execution): the trailing
 * user_achievements_top_screen_slot_09 + dirty-flag clear is shared by every
 * user_*_slot_09 hook, but no byte-identical whole-function twin is known.
 */
void user_profile_select_slot_09(void *screen) {
    void *menu_tree_get_selected_child(void);
    M2C_UNK user_achievements_top_screen_slot_09(void *);
    M2C_UNK set_widget_text_id(s32, s32);
    s32 slot = 0;
    u16 itemId;
    u8 *entry;
    u8 *activateItem;
    void *info;

    info = M2C_FIELD(menu_tree_get_selected_child(), void **, USER_TAB_ITEM_INFO);
    if (info)
        itemId = M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID);
    else
        itemId = USER_TAB_INVALID_ITEM_ID;
    switch (itemId) {
    case USER_PROFILE_SELECT_ITEM_0:
        slot = 0;
        break;
    case USER_PROFILE_SELECT_ITEM_1:
        slot = 1;
        break;
    case USER_PROFILE_SELECT_ITEM_2:
        slot = 2;
        break;
    }
    entry = (u8 *)((s32 *)M2C_FIELD(screen, void **, USER_PROFILE_SELECT_ENTRIES) + slot * 2);
    if (entry && *(s32 *)entry) {
        u8 *inactiveItem = M2C_FIELD(screen, void **, USER_PROFILE_SELECT_INACTIVE_ITEM);
        if (entry[USER_PROFILE_SELECT_ENTRY_ENABLED])
            **(volatile u8 **)(inactiveItem + USER_TAB_ITEM_INFO) &= ~USER_PROFILE_SELECT_GREY_FLAG;
        else
            **(volatile u8 **)(inactiveItem + USER_TAB_ITEM_INFO) |= USER_PROFILE_SELECT_GREY_FLAG;
        activateItem = M2C_FIELD(screen, void **, USER_PROFILE_SELECT_ACTIVATE_ITEM);
        if (activateItem) {
            if (entry[USER_PROFILE_SELECT_ENTRY_ENABLED]) {
                if (*(s32 *)(activateItem + USER_PROFILE_SELECT_TEXT_SLOT))
                    set_widget_text_id(*(s32 *)(activateItem + USER_PROFILE_SELECT_TEXT_SLOT), USER_PROFILE_SELECT_ENABLED_TEXT);
            } else {
                if (*(s32 *)(activateItem + USER_PROFILE_SELECT_TEXT_SLOT))
                    set_widget_text_id(*(s32 *)(activateItem + USER_PROFILE_SELECT_TEXT_SLOT), USER_PROFILE_SELECT_DISABLED_TEXT);
            }
        }
    }
    user_achievements_top_screen_slot_09(screen);
    **(u8 **)((u8 *)screen + MENU_NODE_STATE_FLAGS) &= ~MENU_NODE_STATE_DIRTY;
}

/* Maps the highlighted user-profile-select item id (568/569/570) to save slot 0/1/2
 * and writes it through settings_select_save_slot; a missing descriptor leaves the
 * default slot 0. NOTE (same execution): user_profile_select_item_callback reads the
 * same selected-child +4 -> +2 id and runs the same three-case mapping; there is no
 * byte-identical whole-function twin. */
void func_020c2e7c(void *menuTree) {
    void settings_select_save_slot(u8);
    void *menu_tree_get_selected_child(void);
    s32 slotIndex;
    u16 itemId;
    void *itemInfo;

    slotIndex = 0;
    itemInfo = M2C_FIELD(menu_tree_get_selected_child(), void **, WIDGET_GROUP_WIDGET_INFO);
    if (itemInfo != NULL) {
        itemId = M2C_FIELD(itemInfo, u16 *, WIDGET_ID);
    } else {
        itemId = WIDGET_ID_NONE;
    }
    switch ((s32)itemId) {
    case USER_PROFILE_SELECT_ITEM_0:
        slotIndex = 0;
        break;
    case USER_PROFILE_SELECT_ITEM_1:
        slotIndex = 1;
        break;
    case USER_PROFILE_SELECT_ITEM_2:
        slotIndex = 2;
        break;
    }
    settings_select_save_slot(slotIndex);
}

/* Vtable slot 12 (enter/leave lifecycle hook) of the user-profile-select screen:
 * the screen has no activation work of its own, so the hook does nothing and
 * reports success.
 * NOTE (same execution): byte-identical to the other no-op slot-12 hooks
 * (user_screen_type_slot_12, user_cheats_screen_slot_12,
 * user_pause_menu_slot_12, user_score_tab_slot_12, user_units_tab_slot_12,
 * user_stats_screen_slot_12 and user_store_concept_art_top_slot_12, all
 * `return 1;`); it is the do-nothing form of the activate/deactivate hooks
 * such as user_map_tab_slot_12. */
s32 user_profile_select_slot_12(void) {
    return 1;
}

/* Clears the pending input flags of the first 76 key bindings when a user-profile
 * entry is activated: records 0..17 come from g_key_bindings, records 18..75 from the
 * contiguous g_key_bindings_extra table, and each 16-byte record is passed to
 * clearKeyFlag with the cached UI manager. NOTE (same execution): key_config_set_mode
 * runs the same clearKeyFlag walk over all 155 bindings, and
 * cheats_menu_sync_key_flags_and_rebuild_chain dispatches setKeyFlag / clearKeyFlag
 * once per record. */
void user_profile_select_clear_key_flags(void) {
    s32 get_ui_manager();
    M2C_UNK clearKeyFlag(s32, void *);
    extern u8 g_key_bindings;
    extern u8 g_key_bindings_extra;
    s32 extraIndex;
    u8 *extraBinding;
    s32 index;
    u8 *binding;

    binding = &g_key_bindings;
    index = 0;
    do {
        clearKeyFlag(get_ui_manager(), binding);
        index += 1;
        binding += KEY_BINDING_STRIDE;
    } while (index <= KEY_BINDING_FIRST_GROUP_LAST);

    extraBinding = &g_key_bindings_extra;
    extraIndex = KEY_BINDING_FIRST_GROUP_LAST + 1;
    do {
        clearKeyFlag(get_ui_manager(), extraBinding);
        extraIndex += 1;
        extraBinding += KEY_BINDING_STRIDE;
    } while (extraIndex <= KEY_BINDING_CLEAR_LAST);
}

/* Vtable slot 03 (child-node getter) of the user-profile-select screen: returns
 * the child sub-tree handle cached at MENU_NODE_CHILD (+60).
 * NOTE (same execution): byte-identical to the other menu-node slot_03 getters
 * (user_options_get_child_node, user_campaign_score_get_child_node,
 * user_credits_get_child_node, user_create_new_profile_get_child_node,
 * user_campaign_setup_get_child_node and user_cheat_keyboard_screen_slot_03),
 * which load their own +60 child-node field the same way. */
s32 user_profile_select_slot_03(void *screen) {
    return M2C_FIELD(screen, s32 *, MENU_NODE_CHILD);
}

/* Initialises the cached class-49 reward-menu sub-screen: base-initialise it as
 * an item object, install its 13-slot vtable, and clear the shared sub-screen
 * text-widget, detail-node and key-binding-mode fields.
 * NOTE (same execution): the base-init / vtable-install / field-clear outline is
 * shared with rewards_slideshow_effect_init and the other item-object
 * constructors; the caller func_020c2f48 fills these same fields on its cached
 * reward-menu screen. */
void *reward_menu_effect_init(void *effect) {
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_reward_menu_effect_vtable;
    item_object_base_init(effect, REWARD_MENU_EFFECT_CLASS, 0);
    M2C_FIELD(effect, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_reward_menu_effect_vtable;
    M2C_FIELD(effect, s32 *, REWARDS_SCREEN_TEXT_WIDGET) = 0;
    M2C_FIELD(effect, s32 *, REWARDS_SCREEN_DETAIL_NODE) = 0;
    M2C_FIELD(effect, s8 *, REWARDS_SCREEN_KEY_BINDING_MODE) = 0;
    return effect;
}

/* Vtable slot 06 of the red-brick reward screen: loads the "UI\\FE\\RedBrickReward.bin"
 * title into a temporary TextBuffer, installs it on the item object as its text
 * effect and frees the temporary buffer.
 * NOTE (same execution): byte-identical to user_profile_select_slot_06,
 * user_score_screen_slot_06 and the other *_slot_06 text installers; only the
 * path differs. */
void user_red_brick_reward_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_red_brick_reward_screen_text_path;
    TextBuffer titleText;

    text_load_from_string((M2C_UNK *)&titleText, &g_red_brick_reward_screen_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}
