/* 31 functions from 0x020BF0A0 to 0x020C0094 (main), found by ds-decomp. */
#include "common.h"
#pragma cplusplus on
struct VtblBF0A0 {
    virtual void m0();
    virtual void m1(); // release/deactivate this UI effect
    virtual void m2();
    virtual void *m3(); // next effect in the linked child chain (NULL at the end)
};
struct BF804Virtual {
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
#pragma cplusplus off
struct BF804Flags {
    unsigned char bit0 : 1;
    unsigned char rest : 7;
};
extern u8 data_0214d058[];
extern void *g_collection_manager, *g_current_menu_node;
extern M2C_UNK data_02157ebc, g_game_state_root;
extern u8 g_skirmish_session_state[], g_item_objects[];
static inline void *func_vcall_0xc(void *obj) {
    void *r0 = obj;
    return ((void *(*)(void *))(*(void ***)r0)[3])(r0);
}

#pragma thumb on

s32 user_main_menu_slot_12(u8 *menu, s32 active) {
    s32 get_hud_context(void);
    void hud_set_mode(s32, s32);
    void hud_set_icon_index(s32, s32);
    void hud_refresh_unit_icons(s32);
    void menu_tree_transfer_clear_primary(void);
    void dialog_init(void *, void *, s32);
    void dialog_add_choice(void *, s32, s32, s32);
    void dialog_set_callback(void *, void *);
    s32 get_or_create_dialog_screen(void *);
    void show_message_dialog(void *, void *);
    s32 collection_owns_catalog_item(void *, s32, s32);
    s32 date_time_input_read_date(void *);
    void *get_catalog_object(s32);
    void reset_skirmish_state(void);
    void skirmish_register_reward_item(s32);
    void collection_commit_flags(void *);
    s32 settings_reload_and_stop_stream(s32);
    void show_default_bg_dialog(void *);
    void func_020a6820(void);
    s32 get_active_sim_unit_count(void);
    void rewards_slideshow_setup(s32, void *);
    s32 menu_clear_row_if_visible(s32, s32, s32);
    extern void main_menu_dialog_rebuild_items(void);
    extern void main_menu_message_dialog_callback(void);
    u32 choiceText[3], scratchText[4], dialog[11], enteredDate[4], bgText[3];
    void *item;
    s32 unitCountA, unitCountB;
    /* Main-menu slot-12 tick: when active it refreshes the HUD status sounds,
     * services a pending choice-dialog (flag 96) or message-dialog (flag 97),
     * grants secret catalog item 440 when the date entered is 12/25, and marks
     * three item views dirty; when inactive it clears menu row 73. The dialog
     * build shares its execution with item_detail_view_action case 4 and show_default_bg_dialog;
     * the reward-count check shares its execution with user_store_concept_art_slot_12. */
    if (active) {
        hud_set_mode(get_hud_context(), 6);
        hud_set_icon_index(get_hud_context(), 0);
        hud_refresh_unit_icons(get_hud_context());
        if (menu[96]) {
            menu[96] = 0;
            menu_tree_transfer_clear_primary();
            dialog_init(dialog, menu, 65535);
            *(u16 *)((u8 *)dialog + 24) = 363;
            dialog_add_choice(dialog, 341, 1, 0);
            dialog_set_callback(dialog, main_menu_dialog_rebuild_items);
            text_load_from_string(bgText, data_0214d058);
            text_append(choiceText, bgText);
            text_free(bgText);
            *(s32 *)(menu + 88) = get_or_create_dialog_screen(dialog);
            text_free(choiceText);
            text_free(scratchText);
            return 1;
        }
        if (menu[97]) {
            menu[97] = 0;
            show_message_dialog(menu, main_menu_message_dialog_callback);
            return 1;
        }
        if (!collection_owns_catalog_item(g_collection_manager, 440, 0) && !date_time_input_read_date(enteredDate) && enteredDate[1] == 12 && enteredDate[2] == 25) {
            item = get_catalog_object(440);
            if (item) {
                reset_skirmish_state();
                skirmish_register_reward_item(*(u16 *)(*(u8 **)((u8 *)item + 4) + 4));
                collection_commit_flags(g_collection_manager);
                if (settings_reload_and_stop_stream(0)) {
                    show_default_bg_dialog(g_current_menu_node);
                } else {
                    func_020a6820();
                    unitCountA = *(s32 *)(g_skirmish_session_state + 56);
                    unitCountB = *(s32 *)(g_skirmish_session_state + 32);
                    {
                        s32 totalUnits = get_active_sim_unit_count();
                        totalUnits += unitCountB + unitCountA;
                        if (totalUnits != 0)
                            rewards_slideshow_setup(0, menu);
                    }
                }
            }
        }
        item = *(void **)((u8 *)&data_02157ebc + 64);
        if (item)
            ((u8 *)item)[11] = 1;
        item = *(void **)(g_item_objects + 48);
        if (item)
            ((u8 *)item)[11] = 1;
        item = *(void **)(g_item_objects + 104);
        if (item)
            ((u8 *)item)[11] = 1;
    } else {
        menu_clear_row_if_visible(g_game_state_root, 73, 1);
    }
    return 1;
}

/* Per-frame main-menu tick: when both preview cursors exist, place them at the
 * highlighted entry's screen point, then show the second preview and hide the
 * first only for the single-player/multiplayer commands; every other selection
 * shows the first and hides the second. Finally runs the shared top-screen tail.
 * NOTE (same execution): no byte-identical twin. skirmish_setup_on_selection_changed and
 * the other *_slot_09 hooks share the point setup and the shared tail, but this is
 * the only one that drives two preview cursors from the selected element id. */
void user_main_menu_slot_09(void *menu) {
    u32 point[2];
    u16 selectedId;
    u8 *flags;
    void *previewA;
    void *previewB;
    void *info;

    if (*(void **)((u8 *)menu + MAIN_MENU_SLOT_A) != NULL && *(void **)((u8 *)menu + MAIN_MENU_SLOT_B) != NULL) {
        point2d_init(&point[0]);
        menu_element_get_screen_point(menu_tree_get_selected_child(menu), &point[0]);
        previewA = *(void **)((u8 *)menu + MAIN_MENU_SLOT_A);
        (*(void (***)(void *, void *))previewA)[CURSOR_WIDGET_SET_POS_SLOT](previewA, &point[0]);
        previewB = *(void **)((u8 *)menu + MAIN_MENU_SLOT_B);
        (*(void (***)(void *, void *))previewB)[CURSOR_WIDGET_SET_POS_SLOT](previewB, &point[0]);

        info = *(void **)((u8 *)menu_tree_get_selected_child(menu) + UI_ELEMENT_DESC_PTR);
        if (info != NULL)
            selectedId = *(u16 *)((u8 *)info + UI_DESC_ID);
        else
            selectedId = MAIN_MENU_INVALID_ID;

        if (selectedId == MAIN_MENU_CMD_17 ||
            ((info = *(void **)((u8 *)menu_tree_get_selected_child(menu) + UI_ELEMENT_DESC_PTR)) != NULL ? *(u16 *)((u8 *)info + UI_DESC_ID) : MAIN_MENU_INVALID_ID) == MAIN_MENU_CMD_18) {
            flags = *(u8 **)((u8 *)*(void **)((u8 *)menu + MAIN_MENU_SLOT_A) + CURSOR_WIDGET_FLAGS);
            *flags = (u8)(*flags | CURSOR_WIDGET_HIDDEN);
            flags = *(u8 **)((u8 *)*(void **)((u8 *)menu + MAIN_MENU_SLOT_B) + CURSOR_WIDGET_FLAGS);
            *flags = (u8)(*flags & ~CURSOR_WIDGET_HIDDEN);
        } else {
            flags = *(u8 **)((u8 *)*(void **)((u8 *)menu + MAIN_MENU_SLOT_A) + CURSOR_WIDGET_FLAGS);
            *flags = (u8)(*flags & ~CURSOR_WIDGET_HIDDEN);
            flags = *(u8 **)((u8 *)*(void **)((u8 *)menu + MAIN_MENU_SLOT_B) + CURSOR_WIDGET_FLAGS);
            *flags = (u8)(*flags | CURSOR_WIDGET_HIDDEN);
        }
    }
    user_achievements_top_screen_slot_09(menu);
}

s32 user_main_menu_slot_01(s32 item) {
    M2C_UNK item_object_base_cleanup();
    M2C_UNK effect_free(s32);
    /* Vtable slot 01 of the main-menu item object: the deleting destructor runs the
     * shared non-deleting item-object teardown, frees the associated UI effect and
     * returns the object pointer. NOTE (same execution): byte-identical to the other
     * *_slot_01 destructors (user_units_tab_slot_01, user_score_tab_slot_01,
     * user_pause_menu_top_screen_slot_01, user_store_movies_slot_01,
     * user_single_player_menu_slot_01, user_rewards_slideshow_slot_01,
     * user_red_brick_reward_slot_01, user_multiplayer_menu_slot_01,
     * user_movie_screen_slot_01, user_lobby_settings_slot_01,
     * user_lego_store_top_slot_01, user_language_select_slot_01). */
    item_object_base_cleanup();
    effect_free(item);
    return item;
}

/* Vtable slot 03 (the node's next()/child accessor) of the main-menu item object:
 * return the child node stored at MENU_NODE_CHILD (+60).
 * NOTE (same execution): the other menu-node slot_03 getters are the same single node load. */
void *user_main_menu_slot_03(void *self) {
    return M2C_FIELD(self, void **, MENU_NODE_CHILD);
}

/* Main-menu vtable slot 00 (destructor entry): run the shared item-object base cleanup on the
 * menu object (reinstall the item-object vtable, drop any cached deferred-refresh tree, clear
 * the item object), then return the object unchanged so the caller can chain.
 * NOTE (same execution): same call-then-return-arg shape as widget_owner_reset_state_thunk,
 * user_radio_button_widget_slot_00, selection_changed_event_slot_01, timer1_irq_thunk and
 * resource_detail_widget_clear_thunk, but those call a different cleanup; no byte-identical
 * twin calls item_object_base_cleanup. */
s32 user_main_menu_slot_00(s32 menu) {
    M2C_UNK item_object_base_cleanup();
    item_object_base_cleanup(menu);
    return menu;
}

void *movie_screen_item_init(void *item, s32 kind, s32 source, s8 useAltFlags) {
    s32 get_or_create_item19_screen(s32);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_movie_screen_item_vtable;
    extern M2C_UNK movie_screen_item_event_handler;
    /* Constructor for the movie-screen item object: base-initialize class 41, install
     * the movie-screen vtable, seed the source/kind, phase, close countdown and
     * alt-flag fields, cache the item-19 panel and install the activation handler.
     * NOTE (same execution, not byte-identical): customize_army_menu_item_init,
     * func_020c6a50, camera_options_screen_item_init and init_item_screen share this
     * constructor skeleton with different classes, vtables, handlers and field sets. */
    item_object_base_init(item, MOVIE_SCREEN_ITEM_CLASS, 1);
    M2C_FIELD(item, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_movie_screen_item_vtable;
    M2C_FIELD(item, s32 *, MOVIE_SCREEN_PANEL) = 0;
    M2C_FIELD(item, s32 *, UI_EFFECT_SOURCE) = source;
    M2C_FIELD(item, s32 *, UI_EFFECT_KIND) = kind;
    M2C_FIELD(item, s32 *, MOVIE_SCREEN_PHASE) = MOVIE_SCREEN_PHASE_START;
    M2C_FIELD(item, s32 *, MOVIE_SCREEN_COUNTDOWN) = MOVIE_SCREEN_CLOSE_DELAY;
    M2C_FIELD(item, s8 *, UI_EFFECT_ALT_FLAGS) = useAltFlags;
    M2C_FIELD(item, s32 *, MOVIE_SCREEN_PANEL) = get_or_create_item19_screen(0);
    M2C_FIELD(item, M2C_UNK **, ITEM_EVT_CALLBACK) = &movie_screen_item_event_handler;
    return item;
}

/* Initialise the movie-screen item's text from its resource path: load the
 * string into a temporary buffer, install it on the item object, then free it.
 * NOTE (same execution): user_multiplayer_menu_slot_06 and the other slot_06
 * text initialisers run the same load/install/free sequence with a different
 * path string. */
void movie_screen_init_text(M2C_UNK item) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_movie_screen_text_path;
    M2C_UNK text[3];

    text_load_from_string(text, &g_movie_screen_text_path);
    item_object_install_text(item, text);
    text_free(text);
}

#pragma thumb on
#pragma cplusplus on
extern "C" void *ui_effect_create_for_item(s32 kind, void *source, s8 useAltFlags, void *parentEffect) {
    /* Creates the "UI/BlackBG" effect for a screen entry, links it under parentEffect
     * and reparents up to four levels of its child chain. The same creation/linking
     * execution appears in get_or_create_main_menu_screen, get_or_create_multiplayer_menu_screen, func_020bd814, splash_effect_create,
     * menu_item_create_and_link, get_or_create_item10_screen, get_or_create_user_pause_menu_node and score_screen_node_add. */
    void *get_item_object(s32);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 get_or_create_item19_screen(M2C_UNK);
    void ui_effect_request_hud_graphic(void *);
    M2C_UNK menu_tree_compare(void **, void *, s32, s32);
    M2C_UNK menu_tree_link_tail(s32, s32, s32);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    void ui_effect_set_panel_text(s32, void *);
    M2C_UNK text_free(M2C_UNK *);
    extern u8 g_stage_flags[], g_skirmish_flags[];
    extern M2C_UNK s_ui_effect_alloc_tag, s_ui_effect_panel_text;
    s32 textBuf[3];
    void *effect, *parentChain, *chainEffect;
    s32 linkMode, shouldCreate = 0;
    if (M2C_FIELD(source, s32 *, UI_EFFECT_SOURCE_STATE) == 0) {
        if (!useAltFlags) {
            if (M2C_FIELD(source, u8 *, STORE_ITEM_FLAG_RANK_LABEL))
                shouldCreate = 1;
        } else if (M2C_FIELD(source, u8 *, STORE_ITEM_FLAG_EXTRA_A) && M2C_FIELD(source, u8 *, STORE_ITEM_FLAG_EXTRA_B) &&
                   ((kind == 0 && parentEffect != 0) || (g_stage_flags[g_skirmish_session_state[SKIRMISH_SESSION_FLAG] * SKIRMISH_UNIT_STAT_STRIDE] == SKIRMISH_STAGE_FLAG_CLEARED && g_skirmish_flags[SKIRMISH_RESULT_FLAG])))
            shouldCreate = 1;
    }
    if (!shouldCreate)
        return NULL;
    effect = get_item_object(41);
    if (effect) {
        if ((volatile void *)effect != NULL)
            ((VtblBF0A0 *)effect)->m1();
        effect = NULL;
    }
    if (!effect) {
        effect = effect_alloc(84, &s_ui_effect_alloc_tag, 84);
        if (effect)
            effect = movie_screen_item_init(effect, kind, (s32)source, useAltFlags);
    } else {
        M2C_FIELD(effect, s32 *, UI_EFFECT_TEXT_PANEL) = get_or_create_item19_screen(0);
        M2C_FIELD(effect, void **, UI_EFFECT_SOURCE) = source;
        M2C_FIELD(effect, s32 *, UI_EFFECT_KIND) = kind;
        M2C_FIELD(effect, u8 *, UI_EFFECT_ALT_FLAGS) = useAltFlags;
        ui_effect_request_hud_graphic(effect);
    }
    if (M2C_FIELD(effect, u8 *, 16) == 0)
        linkMode = 1;
    else
        linkMode = 0;
    menu_tree_compare((void **)parentEffect, effect, linkMode, 0);
    if (((VtblBF0A0 *)effect)->m3()) {
        if (parentEffect) {
            void *parentChild;
            void *effectChild;
            parentChild = ((VtblBF0A0 *)parentEffect)->m3();
            effectChild = ((VtblBF0A0 *)effect)->m3();
            if (M2C_FIELD(effectChild, u8 *, 16) == 0)
                linkMode = 1;
            else
                linkMode = 0;
            menu_tree_compare((void **)parentChild, effectChild, linkMode, 0);
            parentChain = parentChild;
            chainEffect = effectChild;
            if (((VtblBF0A0 *)chainEffect)->m3()) {
                if (parentChain) {
                    parentChain = ((VtblBF0A0 *)parentChain)->m3();
                    chainEffect = ((VtblBF0A0 *)chainEffect)->m3();
                    if (M2C_FIELD(chainEffect, u8 *, 16) == 0)
                        linkMode = 1;
                    else
                        linkMode = 0;
                    menu_tree_compare((void **)parentChain, chainEffect, linkMode, 0);
                    if (((VtblBF0A0 *)chainEffect)->m3()) {
                        if (parentChain) {
                            parentChain = ((VtblBF0A0 *)parentChain)->m3();
                            chainEffect = ((VtblBF0A0 *)chainEffect)->m3();
                            if (M2C_FIELD(chainEffect, u8 *, 16) == 0)
                                linkMode = 1;
                            else
                                linkMode = 0;
                            menu_tree_compare((void **)parentChain, chainEffect, linkMode, 0);
                            if (((VtblBF0A0 *)chainEffect)->m3()) {
                                if (parentChain) {
                                    chainEffect = ((VtblBF0A0 *)chainEffect)->m3();
                                    menu_tree_link_tail((s32)chainEffect, (s32)((VtblBF0A0 *)parentChain)->m3(), 0);
                                } else
                                    menu_tree_link_tail((s32)((VtblBF0A0 *)chainEffect)->m3(), 0, 0);
                            }
                        } else {
                            chainEffect = ((VtblBF0A0 *)chainEffect)->m3();
                            if (M2C_FIELD(chainEffect, u8 *, 16) == 0)
                                linkMode = 1;
                            else
                                linkMode = 0;
                            menu_tree_compare((void **)NULL, chainEffect, linkMode, 0);
                            if (((VtblBF0A0 *)chainEffect)->m3()) {
                                menu_tree_link_tail((s32)((VtblBF0A0 *)chainEffect)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    chainEffect = ((VtblBF0A0 *)chainEffect)->m3();
                    if (M2C_FIELD(chainEffect, u8 *, 16) == 0)
                        linkMode = 1;
                    else
                        linkMode = 0;
                    menu_tree_compare((void **)NULL, chainEffect, linkMode, 0);
                    if (((VtblBF0A0 *)chainEffect)->m3()) {
                        chainEffect = ((VtblBF0A0 *)chainEffect)->m3();
                        if (M2C_FIELD(chainEffect, u8 *, 16) == 0)
                            linkMode = 1;
                        else
                            linkMode = 0;
                        menu_tree_compare((void **)NULL, chainEffect, linkMode, 0);
                        if (((VtblBF0A0 *)chainEffect)->m3()) {
                            menu_tree_link_tail((s32)((VtblBF0A0 *)chainEffect)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            chainEffect = ((VtblBF0A0 *)effect)->m3();
            if (M2C_FIELD(chainEffect, u8 *, 16) == 0)
                linkMode = 1;
            else
                linkMode = 0;
            menu_tree_compare((void **)NULL, chainEffect, linkMode, 0);
            if (((VtblBF0A0 *)chainEffect)->m3()) {
                chainEffect = ((VtblBF0A0 *)chainEffect)->m3();
                if (M2C_FIELD(chainEffect, u8 *, 16) == 0)
                    linkMode = 1;
                else
                    linkMode = 0;
                menu_tree_compare((void **)NULL, chainEffect, linkMode, 0);
                if (((VtblBF0A0 *)chainEffect)->m3()) {
                    chainEffect = ((VtblBF0A0 *)chainEffect)->m3();
                    if (M2C_FIELD(chainEffect, u8 *, 16) == 0)
                        linkMode = 1;
                    else
                        linkMode = 0;
                    menu_tree_compare((void **)NULL, chainEffect, linkMode, 0);
                    if (((VtblBF0A0 *)chainEffect)->m3()) {
                        menu_tree_link_tail((s32)((VtblBF0A0 *)chainEffect)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    text_load_from_string(textBuf, &s_ui_effect_panel_text);
    ui_effect_set_panel_text(M2C_FIELD(effect, s32 *, UI_EFFECT_TEXT_PANEL), textBuf);
    M2C_FIELD(effect, u8 *, UI_EFFECT_PARENT_IS_NULL) = parentEffect == NULL;
    text_free(textBuf);
    return effect;
}
#pragma cplusplus off
/* Vtable slot 1 (deleting destructor) for the movie-screen UI effect: run the shared
 * item-object base cleanup, then free the effect block itself and return it.
 * NOTE (same execution): byte-identical to user_units_tab_slot_01, user_score_tab_slot_01,
 * user_pause_menu_top_screen_slot_01 and user_store_movies_slot_01. */
s32 user_movie_screen_slot_01(s32 effect) {
    M2C_UNK item_object_base_cleanup();
    M2C_UNK effect_free(s32);
    item_object_base_cleanup();
    effect_free(effect);
    return effect;
}

void user_movie_screen_slot_08(void *menu) {
    void ui_effect_request_hud_graphic(void *);
    void user_screen_type_slot_08();
    extern M2C_UNK user_movie_screen_button_handler;
    u32 index, entryOffset, kind;
    u16 descId;
    void *element, *desc;

    /* Rebuilds the movie screen's child widgets, binds the movie-button callback to
     * every action widget whose descriptor is one of the four movie controls, then
     * requests the screen's HUD graphic.
     * NOTE (same execution): user_units_tab_slot_08, user_score_tab_slot_08 and
     * user_logo_wb_slot_08 walk the same element list with the same high-nibble
     * widget check and bind a different callback, so they are not byte-identical;
     * user_multiplayer_menu_slot_08 shares the binder but adds id-specific setup. */
    user_screen_type_slot_08();
    index = 0;
    if (index < (u32)M2C_FIELD(M2C_FIELD(menu, void **, UI_SCREEN_ELEMENT_LIST), u8 *, UI_LIST_COUNT)) {
        entryOffset = 0;
        do {
            element = M2C_FIELD((M2C_FIELD(menu, void **, UI_SCREEN_ELEMENT_LIST) + entryOffset), void **, UI_LIST_ELEMENT_PTR);
            desc = M2C_FIELD(element, void **, UI_ELEMENT_DESC_PTR);
            if (desc != NULL)
                descId = M2C_FIELD(desc, u16 *, UI_DESC_ID);
            else
                descId = MAIN_MENU_INVALID_ID;
            if (descId != MAIN_MENU_INVALID_ID) {
                switch (descId) {
                case MOVIE_SCREEN_BTN_PAUSE:
                case MOVIE_SCREEN_BTN_PLAY:
                case MOVIE_SCREEN_BTN_SKIP:
                case MOVIE_SCREEN_BTN_LOOP:
                    if (desc != NULL)
                        kind = (u32)(M2C_FIELD(desc, u8 *, UI_DESC_KIND) << 24) >> 28;
                    else
                        kind = UI_WIDGET_KIND_NONE;
                    if (kind == UI_WIDGET_KIND_ACTION)
                        M2C_FIELD(element, M2C_UNK **, 8) = &user_movie_screen_button_handler;
                    break;
                }
            }
            index++;
            entryOffset += 4;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(menu, void **, UI_SCREEN_ELEMENT_LIST), u8 *, UI_LIST_COUNT));
    }
    ui_effect_request_hud_graphic(menu);
}

s32 movie_screen_item_event_handler(void *event) {
    M2C_UNK movie_xfer_flags_set(M2C_UNK);
    s32 handled;

    /* Activation callback installed at ITEM_EVT_CALLBACK on the movie-screen item:
     * a kind-0 event whose flag A is set and whose command is
     * MENU_ITEM_EVT_APPLY_EFFECT suppresses the per-frame palette flush by setting
     * MOVIE_XFER_FLAG_SKIP_FLUSH on the movie transfer, and reports handled (1).
     * NOTE (same execution): no byte-identical twin. The kind/flag/command gate is
     * shared with menu_item_event_handler and customize_army_faction_item_event_handler,
     * but this one requires flag A set instead of clear and dispatches the transfer helper. */
    handled = 0;
    if ((M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == ITEM_EVT_KIND) && (M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_A) != 0) && (M2C_FIELD(event, s32 *, ITEM_EVT_CMD) == MENU_ITEM_EVT_APPLY_EFFECT)) {
        movie_xfer_flags_set(MOVIE_XFER_FLAG_SKIP_FLUSH);
        handled = 1;
    }
    return handled;
}

s32 user_movie_screen_button_handler(void *button, s32 unused, void *screen) {
    s32 user_button_widget_handle_input(void);
    s32 movie_xfer_flags_set(s32);
    s32 handled;
    u16 buttonId;
    void *ptr;

    /* Button callback installed by user_movie_screen_slot_08: on activation it reads the
     * clicked control's descriptor id and sets the movie VRAM transfer mode (pause, resume,
     * skip palette flush while clearing the node state flag, or loop); id 65535 is ignored.
     * NOTE (same execution): no byte-identical twin. user_main_menu_button_handler,
     * language_select_option_click, customize_army_tab_widget_click and
     * equipment_menu_on_widget_click share the input-dispatch / u16-id switch skeleton but
     * dispatch different widgets. */
    (void)unused;
    handled = UI_BTN_RESULT_NONE;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        ptr = *(void **)((u8 *)button + UI_ELEMENT_DESC_PTR);
        if (ptr != NULL) {
            buttonId = *(u16 *)((u8 *)ptr + UI_DESC_ID);
        } else {
            buttonId = MAIN_MENU_INVALID_ID;
        }
        if (buttonId == MAIN_MENU_INVALID_ID) {
            return UI_BTN_RESULT_NONE;
        }
        switch (buttonId) {
        case MOVIE_SCREEN_BTN_PAUSE:
            movie_xfer_flags_set(MOVIE_XFER_FLAG_PAUSE);
            handled = UI_BTN_RESULT_ACTIVATE;
            break;
        case MOVIE_SCREEN_BTN_PLAY:
            movie_xfer_flags_set(0);
            handled = UI_BTN_RESULT_ACTIVATE;
            break;
        case MOVIE_SCREEN_BTN_SKIP:
            movie_xfer_flags_set(MOVIE_XFER_FLAG_SKIP_FLUSH);
            ptr = *(void **)((u8 *)screen + MOVIE_SCREEN_FLAGS_PTR);
            handled = UI_BTN_RESULT_ACTIVATE;
            if (ptr != NULL)
                *(u8 *)ptr &= ~MENU_NODE_STATE_FLAG_2;
            break;
        case MOVIE_SCREEN_BTN_LOOP:
            movie_xfer_flags_set(MOVIE_XFER_FLAG_LOOP);
            handled = UI_BTN_RESULT_ACTIVATE;
            break;
        }
    }
    return handled;
}

/* Requests a HUD graphic fade-out for a UI effect: forwards the effect's fade-step count
 * (UI_EFFECT_HUD_FADE_STEPS) to hud_request_graphic together with the current HUD context.
 * NOTE (same execution): hud_request_graphic is a one-argument tail-call forwarder also
 * called with a literal fade count in main_020A2194.c and main_02087C08.c; no byte-identical
 * whole-function twin exists. */
void ui_effect_request_hud_graphic(void *effect) {
    s32 get_hud_context(void);
    M2C_UNK hud_request_graphic(s32, s32);
    hud_request_graphic(get_hud_context(), M2C_FIELD(effect, s32 *, UI_EFFECT_HUD_FADE_STEPS));
}

s32 user_movie_screen_slot_12(void *screen, s32 active) {
    M2C_UNK text_overlay_refresh_for_scene_mode();
    M2C_UNK splash_restore_dispcnt(void *);
    M2C_UNK splash_save_dispcnt();
    M2C_UNK message_windows_clear(M2C_UNK, M2C_UNK);
    /* Movie-screen activate/deactivate hook: when activated, saves DISPCNT and refreshes the
       scene-mode text overlay; when deactivated, refreshes the overlay, clears the message
       windows, restores DISPCNT and marks the screen node dirty. Always reports success.
       NOTE (same execution): no byte-identical twin; the other user_*_slot_12 hooks share this
       activate/deactivate skeleton but call screen-specific helpers. */
    if (active != 0) {
        splash_save_dispcnt();
        text_overlay_refresh_for_scene_mode();
    } else {
        text_overlay_refresh_for_scene_mode();
        message_windows_clear(1, 1);
        splash_restore_dispcnt(screen);
        M2C_FIELD(screen, s8 *, MENU_NODE_DIRTY) = 1;
    }
    return 1;
}

#pragma cplusplus on
/* Slot-09 tick for the movie screen: a four-phase sequence that starts the movie
 * VRAM transfer, waits for it to report done, counts down, then shuts the transfer
 * down, clears the HUD graphics and hands off to a follow-up menu or result text.
 * NOTE (same execution): no byte-identical twin exists (find_similar found none);
 * other screen teardown handlers share only the final sound/text tail, not this
 * movie-specific phase sequence. */
extern "C" void user_movie_screen_slot_09(void *self) {
    s32 movie_xfer_get_state(void);
    void func_02027858(s32, s32);
    s32 menu_clear_row_if_visible(s32, s32, s32);
    void movie_vram_transfer_shutdown(void);
    s32 get_hud_context(void);
    void hud_refresh_unit_icons(s32);
    s32 GetTextBuffer(void);
    s32 idle_line_text_effect_create(void);
    void AddText(s32, s32);
    void user_store_build_movies_submenu(void *);
    void menu_tree_transfer_request_checked(void *, s32);
    void get_or_create_item_info_menu(s32, s32, void *);
    u8 *flags;
    s32 index;
    user_achievements_top_screen_slot_09(self);
    flags = M2C_FIELD(self, u8 **, MOVIE_SCREEN_FLAGS_PTR);
    *flags &= ~MOVIE_SCREEN_FLAG_END;
    switch (M2C_FIELD(self, s32 *, MOVIE_SCREEN_PHASE)) {
    case MOVIE_SCREEN_PHASE_START:
        M2C_FIELD(self, s32 *, MOVIE_SCREEN_PHASE) = MOVIE_SCREEN_PHASE_TRANSFER;
    case MOVIE_SCREEN_PHASE_TRANSFER:
        func_02027858(M2C_FIELD(self, u8 *, MOVIE_SCREEN_MOVIE_ID), M2C_FIELD(self, s32 *, MOVIE_SCREEN_ITEM_ID));
        M2C_FIELD(self, s32 *, MOVIE_SCREEN_PHASE) = MOVIE_SCREEN_PHASE_WAIT;
        break;
    case MOVIE_SCREEN_PHASE_WAIT:
        if (movie_xfer_get_state()) {
            M2C_FIELD(self, s32 *, MOVIE_SCREEN_COUNTDOWN) = MOVIE_SCREEN_CLOSE_DELAY;
            M2C_FIELD(self, s32 *, MOVIE_SCREEN_PHASE) = MOVIE_SCREEN_PHASE_CLOSE;
        }
        break;
    case MOVIE_SCREEN_PHASE_CLOSE:
        M2C_FIELD(self, s32 *, MOVIE_SCREEN_COUNTDOWN)--;
        if (M2C_FIELD(self, s32 *, MOVIE_SCREEN_COUNTDOWN) == 0) {
            for (index = 0; index < MOVIE_SCREEN_HUD_SLOTS; index++)
                menu_clear_row_if_visible(g_game_state_root, index, 1);
            movie_vram_transfer_shutdown();
            hud_refresh_unit_icons(get_hud_context());
            if (M2C_FIELD(self, u8 *, MOVIE_SCREEN_MOVIE_ID) != 0 && M2C_FIELD(self, u8 *, MOVIE_SCREEN_RESULT_FLAG) != 0) {
                flags = M2C_FIELD(self, u8 **, MOVIE_SCREEN_FLAGS_PTR);
                if (flags != 0) {
                    if (((struct BF804Flags *)flags)->bit0 != 0 && !((BF804Virtual *)self)->m12(0)) {
                        goto skip_clear;
                    }
                    *M2C_FIELD(self, u8 **, MOVIE_SCREEN_FLAGS_PTR) &= ~MOVIE_SCREEN_FLAG_CLEAR;
                    *M2C_FIELD(self, u8 **, MOVIE_SCREEN_FLAGS_PTR) |= MOVIE_SCREEN_FLAG_END;
                }
                M2C_FIELD(self, u8 *, 9) = 0;
                M2C_FIELD(self, u8 *, 10) = 0;
            skip_clear:
                index = GetTextBuffer();
                AddText(index, idle_line_text_effect_create());
            } else if (M2C_FIELD(self, s32 *, MOVIE_SCREEN_MENU_KIND) == 0) {
                user_store_build_movies_submenu(self);
                menu_tree_transfer_request_checked(M2C_FIELD(self, void **, MOVIE_SCREEN_PANEL), M2C_FIELD(M2C_FIELD(self, void **, MOVIE_SCREEN_PANEL), u8 *, 16) == 0);
            } else {
                get_or_create_item_info_menu(M2C_FIELD(self, s32 *, MOVIE_SCREEN_MENU_KIND), M2C_FIELD(self, s32 *, MOVIE_SCREEN_ITEM_ID), self);
            }
        }
        break;
    }
}
#pragma cplusplus off
/* Vtable slot 03 (the node's next()/child accessor) of the movie-screen item object:
 * return the child node stored at MENU_NODE_CHILD (+60).
 * NOTE (same execution): the other menu-node slot_03 getters are the same single node load. */
void *user_movie_screen_slot_03(void *self) {
    return M2C_FIELD(self, void **, MENU_NODE_CHILD);
}

s32 user_movie_screen_slot_00(s32 arg0) {
    M2C_UNK item_object_base_cleanup();
    item_object_base_cleanup();
    return arg0;
}

/* Construct the multiplayer-menu item-object node: base-init class 42 / kind 1,
 * install g_multiplayer_menu_node_vtable (the user_multiplayer_menu_slot_00..12
 * table), clear the child node and cached showcase element, link a fresh
 * get_or_create_menu_child node and install multiplayer_menu_input_handler as
 * the activation callback.
 * NOTE (same execution): func_020c3d58 (the single-player-menu node) and
 * init_credits_item_view use the same construction outline; only the class id,
 * vtable, handler and child differ. */
void *init_multiplayer_menu_screen(void *menu) {
    s32 get_or_create_menu_child(M2C_UNK);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_multiplayer_menu_node_vtable;
    extern M2C_UNK multiplayer_menu_input_handler;

    item_object_base_init(menu, MULTIPLAYER_MENU_NODE_CLASS, MULTIPLAYER_MENU_NODE_KIND);
    M2C_FIELD(menu, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_multiplayer_menu_node_vtable;
    M2C_FIELD(menu, s32 *, MENU_NODE_CHILD) = 0;
    M2C_FIELD(menu, s32 *, MULTIPLAYER_MENU_SHOWCASE_ELEMENT) = 0;
    M2C_FIELD(menu, s32 *, MENU_NODE_CHILD) = get_or_create_menu_child(0);
    M2C_FIELD(menu, M2C_UNK **, ITEM_EVT_CALLBACK) = &multiplayer_menu_input_handler;
    return menu;
}

void user_multiplayer_menu_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_multiplayer_menu_text_path;
    TextBuffer titleText;

    /* Load the multiplayer-menu title text from "UI\\FE\\MultiplayerMenu.bin" into
     * a temporary TextBuffer, install it on the item object as its deferred text
     * effect and free the temporary buffer.
     * NOTE (same execution): byte-identical to user_options_slot_06,
     * user_stats_screen_slot_06, user_campaign_briefing_slot_06 and
     * user_achievements_slot_06; only the path differs. */
    text_load_from_string((M2C_UNK *)&titleText, &g_multiplayer_menu_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

#pragma cplusplus on
extern "C" void *get_or_create_multiplayer_menu_screen(void *parent) {
    /* Get or create the cached multiplayer-menu screen at data_02157ebc+40,
     * attach it under parent and walk up to four levels of m3() child chains
     * emitting menu-tree comparisons, then refresh the HUD text buffers.
     * This same {next, compare, next} walk appears in get_or_create_single_player_menu_screen,
     * get_or_create_menu_child, get_or_create_world_view_top_screen, get_or_create_item19_screen,
     * get_or_create_item_screen, get_or_create_main_menu_screen and get_or_create_item28_screen; only the
     * cached slot, effect size/type and initializer differ. */
    void *effect_alloc(int, void *, int);
    void *init_multiplayer_menu_screen(void *);
    void menu_tree_compare(void *, void *, int, int);
    void menu_tree_link_tail(void *, void *, int);
    s32 get_or_create_menu_child(M2C_UNK);
    void *get_default_ui_text(void);
    void msg_copy_default_ui_text(void *);
    extern int data_0214d188;
    void *src_child, *src_grandchild, *src_leaf, *child, *grandchild, *leaf, *leaf_child, *screen;
    screen = M2C_FIELD(&data_02157ebc, void **, 40);
    if (!screen) {
        screen = effect_alloc(68, &data_0214d188, 45);
        if (screen)
            screen = init_multiplayer_menu_screen(screen);
    } else {
        M2C_FIELD(screen, int *, 60) = get_or_create_menu_child(0);
    }
    menu_tree_compare(parent, screen, M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (((VtblBF0A0 *)screen)->m3()) {
        if (parent) {
            src_child = ((VtblBF0A0 *)parent)->m3();
            child = ((VtblBF0A0 *)screen)->m3();
            menu_tree_compare(src_child, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((VtblBF0A0 *)child)->m3()) {
                if (src_child) {
                    src_grandchild = ((VtblBF0A0 *)src_child)->m3();
                    grandchild = ((VtblBF0A0 *)child)->m3();
                    menu_tree_compare(src_grandchild, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblBF0A0 *)grandchild)->m3()) {
                        if (src_grandchild) {
                            src_leaf = ((VtblBF0A0 *)src_grandchild)->m3();
                            leaf = ((VtblBF0A0 *)grandchild)->m3();
                            menu_tree_compare(src_leaf, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((VtblBF0A0 *)leaf)->m3()) {
                                if (src_leaf) {
                                    leaf_child = ((VtblBF0A0 *)leaf)->m3();
                                    menu_tree_link_tail(leaf_child, ((VtblBF0A0 *)src_leaf)->m3(), 0);
                                } else {
                                    menu_tree_link_tail(((VtblBF0A0 *)leaf)->m3(), 0, 0);
                                }
                            }
                        } else {
                            leaf = ((VtblBF0A0 *)grandchild)->m3();
                            menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((VtblBF0A0 *)leaf)->m3()) {
                                menu_tree_link_tail(((VtblBF0A0 *)leaf)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    grandchild = ((VtblBF0A0 *)child)->m3();
                    menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblBF0A0 *)grandchild)->m3()) {
                        leaf = ((VtblBF0A0 *)grandchild)->m3();
                        menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((VtblBF0A0 *)leaf)->m3()) {
                            menu_tree_link_tail(((VtblBF0A0 *)leaf)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            child = ((VtblBF0A0 *)screen)->m3();
            menu_tree_compare(0, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((VtblBF0A0 *)child)->m3()) {
                grandchild = ((VtblBF0A0 *)child)->m3();
                menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((VtblBF0A0 *)grandchild)->m3()) {
                    leaf = ((VtblBF0A0 *)grandchild)->m3();
                    menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblBF0A0 *)leaf)->m3()) {
                        menu_tree_link_tail(((VtblBF0A0 *)leaf)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    msg_copy_default_ui_text(get_default_ui_text());
    return screen;
}
#pragma cplusplus off
s32 multiplayer_menu_input_handler(void *event, s32 screen) {
    void multiplayer_menu_rebuild_chain(s32 screen);
    s32 handled;
    u8 inputFlag;

    /* Input-event callback installed on the multiplayer menu screen effect at +56.
     * Runs only when the event's generic state and its three flag fields are clear and the
     * button bitmask is STORE_ACTION_RELINK: rebuilds the multiplayer menu chain from
     * `screen` and returns 1. NOTE (same execution): the state/flag/button gating is
     * byte-identical to achievements_menu_input_handler, func_020d7dbc (score menu),
     * cheats_menu_node_action (cheats menu), user_store_mini_figs_input_handler (mini-figs store) and
     * user_store_maps_node_action; only the chain-rebuild callback differs. */
    handled = 0;
    if ((M2C_FIELD(event, s32 *, USER_EVENT_STATE) == 0) && (M2C_FIELD(event, u8 *, USER_EVENT_FLAG_A) == 0)) {
        inputFlag = M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B);
        if ((inputFlag == 0) && ((inputFlag != 0) || (M2C_FIELD(event, u16 *, USER_EVENT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, USER_EVENT_ACTION) == STORE_ACTION_RELINK)) {
            multiplayer_menu_rebuild_chain(screen);
            handled = 1;
        }
    }
    return handled;
}

/* Slot-08 (init) hook for the multiplayer menu. Runs the shared screen init,
 * then walks the menu's descriptor list (UI_SCREEN_ELEMENT_LIST: UI_LIST_COUNT
 * records of 4 bytes, element pointer at UI_LIST_ELEMENT_PTR), reads each
 * element's descriptor id at UI_DESC_ID and: the start/join-wifi command ids
 * begin the 450/20/100 action widget, the showcase id caches the element at
 * MULTIPLAYER_MENU_SHOWCASE_ELEMENT and forces descriptor flag 13 to 2, and
 * action-kind elements get the button callback installed at +8. Finishes by
 * activating the screen through ui_manager_set_active_widget.
 * NOTE (same execution): user_single_player_menu_slot_08 shares this entire
 * list-walk / id-dispatch / kind-callback skeleton; only the command ids
 * (376/377 vs 255/257) and the installed handler differ. user_credits_slot_08
 * and user_rewards_slideshow_slot_08 use the same skeleton with their own ids. */
void user_multiplayer_menu_slot_08(void *menu) {
    void user_screen_type_slot_08(void);
    void ui_manager_set_active_widget(void *);
    void start_widget_scaled_transition(void *, s32, s32, s32);
    extern M2C_UNK user_multiplayer_menu_button_handler;
    u32 index;
    u32 entryOffset;
    u16 descId;
    u32 kind;
    void *element;
    void *desc;

    user_screen_type_slot_08();
    index = 0;
    if (index < (u32)M2C_FIELD(M2C_FIELD(menu, void **, UI_SCREEN_ELEMENT_LIST), u8 *, UI_LIST_COUNT)) {
        entryOffset = 0;
        do {
            element = M2C_FIELD((M2C_FIELD(menu, void **, UI_SCREEN_ELEMENT_LIST) + entryOffset), void **, UI_LIST_ELEMENT_PTR);
            desc = M2C_FIELD(element, void **, UI_ELEMENT_DESC_PTR);
            if (desc != NULL)
                descId = M2C_FIELD(desc, u16 *, UI_DESC_ID);
            else
                descId = MULTIPLAYER_MENU_INVALID_ID;
            if (descId != MULTIPLAYER_MENU_INVALID_ID) {
                if (descId == MULTIPLAYER_MENU_CMD_START || descId == MULTIPLAYER_MENU_CMD_JOIN_WIFI)
                    goto start_transition;
                if (descId != MULTIPLAYER_MENU_SHOWCASE_ID)
                    goto after_dispatch;
                M2C_FIELD(menu, void **, MULTIPLAYER_MENU_SHOWCASE_ELEMENT) = element;
                desc = M2C_FIELD(element, void **, UI_ELEMENT_DESC_PTR);
                M2C_FIELD(desc, u8 *, MULTIPLAYER_MENU_FORCE_FLAG) = MULTIPLAYER_MENU_FORCE_VALUE;
                goto after_dispatch;
            start_transition:
                start_widget_scaled_transition(element, MAIN_MENU_ACTION_WIDGET_ID, 20, 100);
            after_dispatch:
                element = M2C_FIELD((M2C_FIELD(menu, void **, UI_SCREEN_ELEMENT_LIST) + entryOffset), void **, UI_LIST_ELEMENT_PTR);
                desc = M2C_FIELD(element, void **, UI_ELEMENT_DESC_PTR);
                if (desc != NULL)
                    kind = (u32)(M2C_FIELD(desc, u8 *, UI_DESC_KIND) << 24) >> 28;
                else
                    kind = UI_WIDGET_KIND_NONE;
                if (kind == UI_WIDGET_KIND_ACTION)
                    M2C_FIELD(element, M2C_UNK **, 8) = &user_multiplayer_menu_button_handler;
            }
            index++;
            entryOffset += 4;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(menu, void **, UI_SCREEN_ELEMENT_LIST), u8 *, UI_LIST_COUNT));
    }
    ui_manager_set_active_widget(menu);
}

s32 user_multiplayer_menu_button_handler(void *node, s32 event, M2C_UNK screen) {
    s32 user_join_wifi_game_build_menu(M2C_UNK);
    void multiplayer_menu_rebuild_chain(M2C_UNK);
    s32 menu_item_create_and_link(s32, s32, M2C_UNK);
    s32 user_button_widget_handle_input(void);
    M2C_UNK msg_state_reset_for_multiplayer(void);
    extern u8 gMsgStateFlag2;
    s32 handled;
    u16 itemId;
    void *info;

    /* Button callback for the multiplayer menu: on activation, read the clicked
     * item's u16 descriptor id and dispatch start/join-wifi (reset message state
     * and open the menu), acknowledge id 259, or rebuild the chain on SYNC.
     * NOTE (same execution): user_single_player_menu_button_handler, user_opponent_setup_item_callback
     * and user_skirmish_faction_select_item_callback share this info-block / u16-id
     * switch skeleton; none is byte-identical (the ids and callees differ). */
    handled = 0;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        info = *(void **)((u8 *)node + USER_TAB_ITEM_INFO);
        if (info != NULL) {
            itemId = *(u16 *)((u8 *)info + USER_TAB_ITEM_ID);
        } else {
            itemId = MULTIPLAYER_MENU_INVALID_ID;
        }
        if (itemId == MULTIPLAYER_MENU_INVALID_ID) {
            return 0;
        }
        switch (itemId) {
        case MULTIPLAYER_MENU_CMD_START:
            msg_state_reset_for_multiplayer();
            gMsgStateFlag2 = 0;
            menu_item_create_and_link(1, 0, screen);
            handled = 1;
            break;
        case MULTIPLAYER_MENU_CMD_JOIN_WIFI:
            msg_state_reset_for_multiplayer();
            gMsgStateFlag2 = 0;
            user_join_wifi_game_build_menu(screen);
            handled = 1;
            break;
        case MULTIPLAYER_MENU_CMD_ACK_ONLY:
            handled = 1;
            break;
        case MENU_ITEM_CMD_SYNC:
            multiplayer_menu_rebuild_chain(screen);
            handled = 1;
            break;
        }
    }
    return handled;
}

#pragma cplusplus on
extern "C" s32 get_hud_context(void);
extern "C" M2C_UNK hud_set_effect_state_for_ui_state(s32, M2C_UNK);
extern "C" void menu_tree_link_reverse(void *, void *, s32);
extern "C" void *get_or_create_main_menu_screen(s32);
extern "C" void menu_tree_compare(void *, void *, s32, s32);
extern "C" void multiplayer_menu_rebuild_chain(s32 self) {
    /* Rebuild the multiplayer menu's widget chain from the cached g_item_objects
     * table (creating the main-menu effect with get_or_create_main_menu_screen when the slot is
     * empty): reconcile up to five nodes with menu_tree_compare, detach the
     * remaining tail with menu_tree_link_reverse, then refresh the HUD.
     * Same execution as equipment_menu_rebuild_chain, rewards_chain_setup,
     * refresh_skirmish_setup_menu_tree, refresh_view_menu_tree, score_menu_rebuild_chain
     * and user_create_new_profile_menu_rebuild_chain; only the node lookup and fresh-node factory differ. */
    void *itemNode;
    void *menu;
    s32 collapsed;
    s32 itemIndex;

    menu = (void *)self;
    itemIndex = *(s32 *)((u8 *)menu + ITEM_VIEW_INDEX);
    if (itemIndex < ITEM_VIEW_ITEM_COUNT) {
        itemNode = ((void **)g_item_objects)[itemIndex];
    } else {
        itemNode = NULL;
    }
    if (itemNode == NULL) {
        itemNode = get_or_create_main_menu_screen(0);
    }
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, itemNode, collapsed, 1);
    if (((VtblBF0A0 *)menu)->m3() == 0) {
        goto done;
    }
    if (itemNode == NULL) {
        goto detach3;
    }
    itemNode = ((VtblBF0A0 *)itemNode)->m3();
    menu = ((VtblBF0A0 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, itemNode, collapsed, 1);
    if (((VtblBF0A0 *)menu)->m3() == 0) {
        goto done;
    }
    if (itemNode == NULL) {
        goto detach2;
    }
    itemNode = ((VtblBF0A0 *)itemNode)->m3();
    menu = ((VtblBF0A0 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, itemNode, collapsed, 1);
    if (((VtblBF0A0 *)menu)->m3() == 0) {
        goto done;
    }
    if (itemNode == NULL) {
        goto detach1;
    }
    itemNode = ((VtblBF0A0 *)itemNode)->m3();
    menu = ((VtblBF0A0 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, itemNode, collapsed, 1);
    if (((VtblBF0A0 *)menu)->m3() == 0) {
        goto done;
    }
    if (itemNode == NULL) {
        goto detach0;
    }
    menu = ((VtblBF0A0 *)menu)->m3();
    menu_tree_link_reverse(menu, ((VtblBF0A0 *)itemNode)->m3(), 1);
    goto done;

detach0:
    menu = ((VtblBF0A0 *)menu)->m3();
    menu_tree_link_reverse(menu, NULL, 1);
    goto done;

detach1:
    itemNode = ((VtblBF0A0 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, collapsed, 1);
    if (((VtblBF0A0 *)itemNode)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse(((VtblBF0A0 *)itemNode)->m3(), NULL, 1);
    goto done;

detach2:
    itemNode = ((VtblBF0A0 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, collapsed, 1);
    if (((VtblBF0A0 *)itemNode)->m3() == 0) {
        goto done;
    }
    itemNode = ((VtblBF0A0 *)itemNode)->m3();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, collapsed, 1);
    if (((VtblBF0A0 *)itemNode)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse(((VtblBF0A0 *)itemNode)->m3(), NULL, 1);
    goto done;

detach3:
    itemNode = ((VtblBF0A0 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, collapsed, 1);
    if (((VtblBF0A0 *)itemNode)->m3() == 0) {
        goto done;
    }
    itemNode = ((VtblBF0A0 *)itemNode)->m3();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, collapsed, 1);
    if (((VtblBF0A0 *)itemNode)->m3() == 0) {
        goto done;
    }
    itemNode = ((VtblBF0A0 *)itemNode)->m3();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, collapsed, 1);
    if (((VtblBF0A0 *)itemNode)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse(((VtblBF0A0 *)itemNode)->m3(), NULL, 1);

done:
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
}
#pragma cplusplus off

s32 user_multiplayer_menu_slot_12(M2C_UNK screen, s32 active) {
    M2C_UNK menu_clear_row_if_visible(s32, M2C_UNK, M2C_UNK);
    M2C_UNK msg_ui_refresh();
    extern s32 g_game_state_root;

    /* On activation refresh the message UI; on deactivation clear the
     * multiplayer menu row from g_game_state_root and release its effect.
     * NOTE (same execution): user_single_player_menu_slot_12,
     * user_main_menu_slot_12 and user_red_brick_reward_slot_12 use this same
     * active/deactivate skeleton with a different refresh call and row id. */
    if (active != 0) {
        msg_ui_refresh();
    } else {
        menu_clear_row_if_visible(g_game_state_root, MULTIPLAYER_MENU_ROW, 1);
    }
    return 1;
}

void user_multiplayer_menu_slot_09(void *menu) {
    s32 menu_tree_get_selected_child(void *);
    M2C_UNK user_achievements_top_screen_slot_09(void *);
    M2C_UNK menu_element_get_screen_point(s32, M2C_UNK *);
    M2C_UNK point2d_init(M2C_UNK *);
    M2C_UNK point[2];
    void **showcase;

    /* Per-frame multiplayer-menu tick: if the slot-08 binder cached a showcase
     * element at MULTIPLAYER_MENU_SHOWCASE_ELEMENT, place it at the screen point of
     * the selected menu child via its set-position vtable slot, then run the shared
     * top-screen tail. NOTE (same execution): user_single_player_menu_slot_09 is
     * byte-identical to this function. */
    if (M2C_FIELD(menu, void ***, MULTIPLAYER_MENU_SHOWCASE_ELEMENT) != NULL) {
        point2d_init(point);
        menu_element_get_screen_point(menu_tree_get_selected_child(menu), point);
        showcase = M2C_FIELD(menu, void ***, MULTIPLAYER_MENU_SHOWCASE_ELEMENT);
        M2C_FIELD(*showcase, M2C_UNK(**)(void **, M2C_UNK *), 16)(showcase, point);
    }
    user_achievements_top_screen_slot_09(menu);
}

s32 user_multiplayer_menu_slot_01(s32 menuItem) {
    M2C_UNK item_object_base_cleanup();
    M2C_UNK effect_free(s32);

    /* Deleting destructor (vtable slot 01) for the multiplayer-menu item object: run the
     * shared non-deleting item-object teardown, free the object's effect, and return it.
     * NOTE (same execution): byte-identical to user_campaign_briefing_slot_01,
     * user_campaign_score_slot_01, user_units_tab_slot_01, user_score_tab_slot_01,
     * user_pause_menu_top_screen_slot_01 and user_store_movies_slot_01;
     * user_screen_type_slot_01 inlines the same base cleanup before its effect_free. */
    item_object_base_cleanup();
    effect_free(menuItem);
    return menuItem;
}

/* Vtable slot 03 (the node's next()/child accessor) of the multiplayer-menu item
 * object: return the child node stored at MENU_NODE_CHILD (+60).
 * NOTE (same execution): the other menu-node slot_03 getters are the same single node load. */
void *user_multiplayer_menu_slot_03(void *self) {
    return M2C_FIELD(self, void **, MENU_NODE_CHILD);
}

/* Vtable slot-00 (non-deleting destructor) for the multiplayer-menu item object:
 * run the shared item-object base cleanup, then return the object unchanged.
 * NOTE (same execution): byte-identical to user_main_menu_slot_00,
 * user_movie_screen_slot_00 and user_units_tab_slot_00. */
s32 user_multiplayer_menu_slot_00(s32 item) {
    M2C_UNK item_object_base_cleanup();
    item_object_base_cleanup();
    return item;
}

/*
 * Constructor for the customize-army menu item node: base-initializes g_item_objects
 * slot 45, installs the shared opponent-setup node vtable, links the skirmish-setup
 * top screen at +60, seeds the item-definition/cursor/ready fields, and installs
 * customize_army_faction_item_event_handler as its activation callback.
 * NOTE (same execution): no byte-identical twin; movie_screen_item_init, func_020c6a50,
 * camera_options_screen_item_init and init_item_screen share the init skeleton but
 * use different classes, vtables, handlers and field sets.
 */
void *customize_army_menu_item_init(void *item) {
    s32 get_or_create_item59_screen(s32);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_opponent_setup_menu_node_vtable;
    extern M2C_UNK customize_army_faction_item_event_handler;

    item_object_base_init(item, CUSTOMIZE_ARMY_MENU_ITEM_CLASS, 1);
    M2C_FIELD(item, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_opponent_setup_menu_node_vtable;
    M2C_FIELD(item, s32 *, CUSTOMIZE_ARMY_ITEM_TOP_SCREEN) = 0;
    M2C_FIELD(item, s32 *, CUSTOMIZE_ARMY_ITEM_TEXT_WIDGET) = 0;
    M2C_FIELD(item, s32 *, CUSTOMIZE_ARMY_ITEM_DEF) = 0;
    M2C_FIELD(item, s8 *, CUSTOMIZE_ARMY_ITEM_CURSOR_A) = -1;
    M2C_FIELD(item, s8 *, CUSTOMIZE_ARMY_ITEM_CURSOR_B) = 0;
    M2C_FIELD(item, s8 *, CUSTOMIZE_ARMY_ITEM_READY) = 0;
    M2C_FIELD(item, s32 *, CUSTOMIZE_ARMY_ITEM_TOP_SCREEN) = get_or_create_item59_screen(0);
    M2C_FIELD(item, M2C_UNK **, ITEM_EVT_CALLBACK) = &customize_army_faction_item_event_handler;
    return item;
}

/* Plain destructor (vtable slot 0) of the opponent-setup menu node: reinstall its
 * vtable, deep-clear the bound icon list widget at OPP_SETUP_WIDGET_524, run the
 * shared item-object teardown and return this without freeing it. NOTE (same
 * execution): user_opponent_setup_slot_01 runs this same sequence plus a trailing
 * effect_free; user_store_maps_slot_00, user_store_hints_slot_00 and
 * user_store_concept_art_slot_00 are byte-identical with different vtables/list offsets. */
void *user_opponent_setup_slot_00(void *node) {
    M2C_UNK user_list_clear_deep(s32);
    extern M2C_UNK g_opponent_setup_menu_node_vtable;
    M2C_FIELD(node, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_opponent_setup_menu_node_vtable;
    user_list_clear_deep(M2C_FIELD(node, s32 *, OPP_SETUP_WIDGET_524));
    item_object_base_cleanup(node);
    return node;
}
