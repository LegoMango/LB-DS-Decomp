/* 24 functions from 0x020B74B0 to 0x020B84AC (main), found by ds-decomp. */
#include "common.h"
#include "menu_node.h"

/* item_view_cancel (0x020B77B8), get_or_create_credits_item_view, equipment_menu_create and get_or_create_main_menu_screen
 * are variants of the same three-level menu-tree walk; they only differ in the
 * effect they create up front and which side of the tree they unlink. */


void credits_view_randomize_hud(void *);

#pragma thumb on
void *get_or_create_credits_item_view(void *parentMenu) {
#pragma cplusplus on
    void *get_item_object(s32);
    void *effect_alloc(s32, void *, s32);
    void *init_credits_item_view(void *);
    void menu_tree_compare(void *, void *, s32, s32);
    s32 menu_tree_link_tail(void *, void *, s32);
    void credits_view_randomize_hud(void *);
    extern M2C_UNK credits_item_view_data_key;
    void *parentNext1, *parentNext2, *parentNext3;
    void *viewNext1, *viewNext2, *viewNext3, *viewNext4;
    void *creditsView;
    /* Get or build the credits item-view effect (credits callbacks in
     * g_credits_item_view_vtable), compare/graft up to four levels of its menu-node chain
     * against parentMenu's, then run the view's final setup pass.
     * Same execution as get_or_create_item19_screen, item_view_create
     * (func_020b5790), equipment_menu_create, get_or_create_main_menu_screen and item_view_cancel;
     * only the effect created up front and the tree side unlinked differ. */
    creditsView = get_item_object(14);
    if (!creditsView) {
        creditsView = effect_alloc(104, (void *)&credits_item_view_data_key, 158);
        if (creditsView)
            creditsView = init_credits_item_view(creditsView);
    }
    M2C_FIELD(creditsView, s32 *, 100) = 255;
    menu_tree_compare(parentMenu, creditsView, M2C_FIELD(creditsView, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (((MenuNodeVtbl *)creditsView)->next()) {
        if (parentMenu) {
            parentNext1 = ((MenuNodeVtbl *)parentMenu)->next();
            viewNext1 = ((MenuNodeVtbl *)creditsView)->next();
            menu_tree_compare(parentNext1, viewNext1, M2C_FIELD(viewNext1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((MenuNodeVtbl *)viewNext1)->next()) {
                if (parentNext1) {
                    parentNext2 = ((MenuNodeVtbl *)parentNext1)->next();
                    viewNext2 = ((MenuNodeVtbl *)viewNext1)->next();
                    menu_tree_compare(parentNext2, viewNext2, M2C_FIELD(viewNext2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuNodeVtbl *)viewNext2)->next()) {
                        if (parentNext2) {
                            parentNext3 = ((MenuNodeVtbl *)parentNext2)->next();
                            viewNext3 = ((MenuNodeVtbl *)viewNext2)->next();
                            menu_tree_compare(parentNext3, viewNext3, M2C_FIELD(viewNext3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((MenuNodeVtbl *)viewNext3)->next()) {
                                if (parentNext3) {
                                    viewNext4 = ((MenuNodeVtbl *)viewNext3)->next();
                                    menu_tree_link_tail(viewNext4, ((MenuNodeVtbl *)parentNext3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((MenuNodeVtbl *)viewNext3)->next(), 0, 0);
                                }
                            }
                        } else {
                            viewNext3 = ((MenuNodeVtbl *)viewNext2)->next();
                            menu_tree_compare(0, viewNext3, M2C_FIELD(viewNext3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((MenuNodeVtbl *)viewNext3)->next()) {
                                menu_tree_link_tail(((MenuNodeVtbl *)viewNext3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    viewNext2 = ((MenuNodeVtbl *)viewNext1)->next();
                    menu_tree_compare(0, viewNext2, M2C_FIELD(viewNext2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuNodeVtbl *)viewNext2)->next()) {
                        viewNext3 = ((MenuNodeVtbl *)viewNext2)->next();
                        menu_tree_compare(0, viewNext3, M2C_FIELD(viewNext3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((MenuNodeVtbl *)viewNext3)->next()) {
                            menu_tree_link_tail(((MenuNodeVtbl *)viewNext3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            viewNext1 = ((MenuNodeVtbl *)creditsView)->next();
            menu_tree_compare(0, viewNext1, M2C_FIELD(viewNext1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((MenuNodeVtbl *)viewNext1)->next()) {
                viewNext2 = ((MenuNodeVtbl *)viewNext1)->next();
                menu_tree_compare(0, viewNext2, M2C_FIELD(viewNext2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((MenuNodeVtbl *)viewNext2)->next()) {
                    viewNext3 = ((MenuNodeVtbl *)viewNext2)->next();
                    menu_tree_compare(0, viewNext3, M2C_FIELD(viewNext3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((MenuNodeVtbl *)viewNext3)->next()) {
                        menu_tree_link_tail(((MenuNodeVtbl *)viewNext3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    credits_view_randomize_hud(creditsView);
#pragma cplusplus off
    return creditsView;
}
#pragma thumb on
/* Clears the credits item-view's catalog-kind field and configures the HUD from a
 * time-seeded local LCG: a random HUD mode, graphic 0 and icon index 2 are requested,
 * then the unit icons are refreshed. The request/mode/icon/refresh tail has the same
 * execution as item_view_cancel's finish path (fixed mode 6, icon 0); no byte-identical
 * whole-function twin is known. */
void credits_view_randomize_hud(void *view) {
    s32 get_hud_context(void);
    void hud_request_graphic(s32, s32);
    void hud_refresh_unit_icons(s32);
    void hud_set_mode(s32, s32);
    void hud_set_icon_index(s32, s32);
    s32 rng_next_below(void *, s32);
    s32 get_time_ms(void);
    extern M2C_UNK g_sim_rng_vtable;
    u32 rng[7];
    s32 mode;

    M2C_FIELD(view, s16 *, 92) = -1;
    rng[0] = (u32)&g_sim_rng_vtable;
    *(u64 *)&rng[1] = 0;
    *(u64 *)&rng[3] = UASM_RNG_PARAMS_VAL;
    *(u64 *)&rng[5] = UASM_RNG_DRAW_VAL;
    *(u64 *)&rng[1] = (u32)get_time_ms();
    *(u64 *)&rng[3] = UASM_RNG_PARAMS_VAL;
    *(u64 *)&rng[5] = UASM_RNG_DRAW_VAL;
    mode = rng_next_below(rng, HUD_RANDOM_MODE_BOUND);
    hud_request_graphic(get_hud_context(), 0);
    hud_set_mode(get_hud_context(), mode);
    hud_set_icon_index(get_hud_context(), HUD_RANDOM_ICON_INDEX);
    hud_refresh_unit_icons(get_hud_context());
}
#pragma thumb reset
/* Stop an item view's detail timer: release the timer base embedded at
 * ITEM_VIEW_DETAIL_TIMER. Same execution as the other one-offset/one-tail-call
 * wrappers (resource_detail_widget_clear_slot, world_view_widget_blink_stop),
 * which differ only in the callee and offset. */
void item_view_stop_timer(s32 view) {
    timer_base_release(view + ITEM_VIEW_DETAIL_TIMER);
}

#pragma cplusplus on
extern "C" void item_view_stop_timer(s32);
extern "C" void *get_or_create_main_menu_screen(void *);
extern "C" void *equipment_menu_create(void *);
extern "C" void menu_tree_compare(void *, void *, s32, s32);
extern "C" void menu_tree_link_reverse(void *, void *, s32);
extern "C" s32 get_hud_context(void);
extern "C" void hud_request_graphic(s32, s32);
extern "C" void hud_set_mode(s32, s32);
extern "C" void hud_set_icon_index(s32, s32);
extern "C" void hud_refresh_unit_icons(s32);
extern "C" void hud_set_effect_state_for_ui_state(s32, s32);
extern "C" M2C_UNK g_item_objects;
#pragma cplusplus on
/* Cancel an item view: stop its detail timer, then either swap in a fresh
 * menu/message effect for the given state, or unlink the view's node chain
 * from the paired g_item_objects chain and destroy whatever is left over.
 * `view` walks the view chain; `other` is the paired item-table node while the
 * two chains advance together, then the remainder of the view chain. */
extern "C" s32 item_view_cancel(s32 viewArg) {
    void *other;
    void *view;
    s32 expanded;
    s32 itemIndex;

    view = (void *)viewArg;
    item_view_stop_timer(viewArg);
    itemIndex = *(s32 *)((u8 *)view + ITEM_VIEW_INDEX);
    if (itemIndex < ITEM_VIEW_ITEM_COUNT) {
        other = ((void **)&g_item_objects)[itemIndex];
    } else {
        other = NULL;
    }
    if (*(s32 *)((u8 *)view + ITEM_VIEW_STATE) != ITEM_VIEW_STATE_MENU) {
        if (*(s32 *)((u8 *)view + ITEM_VIEW_STATE) == ITEM_VIEW_STATE_MESSAGE) {
            *(s32 *)((u8 *)get_or_create_main_menu_screen(view) + ITEM_VIEW_INDEX) = ITEM_VIEW_NO_ITEM;
            goto finish;
        }
    } else {
        *(s32 *)((u8 *)equipment_menu_create(view) + ITEM_VIEW_INDEX) = ITEM_VIEW_NO_ITEM;
        goto finish;
    }
    if (other == NULL)
        goto no_item;
    expanded = (*(u8 *)((u8 *)view + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(view, other, expanded, 1);
    if (((MenuNodeVtbl *)view)->next() == 0) {
        goto finish;
    }
    if (other == NULL) {
        goto item_ends_1;
    }
    other = ((MenuNodeVtbl *)other)->next();
    view = ((MenuNodeVtbl *)view)->next();
    expanded = (*(u8 *)((u8 *)view + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(view, other, expanded, 1);
    if (((MenuNodeVtbl *)view)->next() == 0) {
        goto finish;
    }
    if (other == NULL) {
        goto item_ends_2;
    }
    other = ((MenuNodeVtbl *)other)->next();
    view = ((MenuNodeVtbl *)view)->next();
    expanded = (*(u8 *)((u8 *)view + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(view, other, expanded, 1);
    if (((MenuNodeVtbl *)view)->next() == 0) {
        goto finish;
    }
    if (other == NULL) {
        goto item_ends_3;
    }
    other = ((MenuNodeVtbl *)other)->next();
    view = ((MenuNodeVtbl *)view)->next();
    expanded = (*(u8 *)((u8 *)view + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(view, other, expanded, 1);
    if (((MenuNodeVtbl *)view)->next() == 0) {
        goto finish;
    }
    if (other == NULL) {
        goto item_ends_4;
    }
    view = ((MenuNodeVtbl *)view)->next();
    menu_tree_link_reverse(view, ((MenuNodeVtbl *)other)->next(), 1);
    goto finish;

item_ends_4:
    view = ((MenuNodeVtbl *)view)->next();
    menu_tree_link_reverse(view, NULL, 1);
    goto finish;

item_ends_3:
    other = ((MenuNodeVtbl *)view)->next();
    expanded = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, NULL, expanded, 1);
    if (((MenuNodeVtbl *)other)->next() == 0) {
        goto finish;
    }
    menu_tree_link_reverse(((MenuNodeVtbl *)other)->next(), NULL, 1);
    goto finish;

item_ends_2:
    other = ((MenuNodeVtbl *)view)->next();
    expanded = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, NULL, expanded, 1);
    if (((MenuNodeVtbl *)other)->next() == 0) {
        goto finish;
    }
    other = ((MenuNodeVtbl *)other)->next();
    expanded = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, NULL, expanded, 1);
    if (((MenuNodeVtbl *)other)->next() == 0) {
        goto finish;
    }
    menu_tree_link_reverse(((MenuNodeVtbl *)other)->next(), NULL, 1);
    goto finish;

item_ends_1:
    other = ((MenuNodeVtbl *)view)->next();
    expanded = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, NULL, expanded, 1);
    if (((MenuNodeVtbl *)other)->next() == 0) {
        goto finish;
    }
    other = ((MenuNodeVtbl *)other)->next();
    expanded = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, NULL, expanded, 1);
    if (((MenuNodeVtbl *)other)->next() == 0) {
        goto finish;
    }
    other = ((MenuNodeVtbl *)other)->next();
    expanded = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, NULL, expanded, 1);
    if (((MenuNodeVtbl *)other)->next() == 0) {
        goto finish;
    }
    menu_tree_link_reverse(((MenuNodeVtbl *)other)->next(), NULL, 1);

    goto finish;
no_item:
    *(s32 *)((u8 *)get_or_create_main_menu_screen(view) + ITEM_VIEW_INDEX) = ITEM_VIEW_NO_ITEM;
finish:
    hud_request_graphic(get_hud_context(), 0);
    hud_set_mode(get_hud_context(), 6);
    hud_set_icon_index(get_hud_context(), 0);
    hud_refresh_unit_icons(get_hud_context());
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
}
#pragma cplusplus off

#pragma thumb on
void user_credits_slot_08(void *view) {
    void user_screen_type_slot_08(void);
    void ui_manager_set_active_widget(void *);
    extern M2C_UNK credits_widget_cancel_handler;
    u32 index;
    u32 entryOffset;
    u16 widgetId;
    u32 widgetKind;
    void *node;
    void *widget;

    /* Switch to the credits screen type, remember the credits text widget's node
     * on the view and attach the cancel callback to button-kind widgets, then make
     * this view the active widget.  NOTE (same execution): the menu-node walk is
     * shared with user_rewards_slideshow_slot_08, user_units_tab_slot_08 and
     * user_score_tab_slot_08; only the widget id, the stored slot and the callback
     * installed differ. */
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
                if (widgetId == CREDITS_WIDGET_ID) {
                    M2C_FIELD(view, void **, CREDITS_VIEW_TEXT_WIDGET) = node;
                    widget = M2C_FIELD(node, void **, WIDGET_PTR);
                    M2C_FIELD(widget, u8 *, 0) |= WIDGET_FLAG_HIDDEN;
                }
                node = M2C_FIELD((M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST) + entryOffset), void **, MENU_LIST_ENTRIES);
                widget = M2C_FIELD(node, void **, WIDGET_PTR);
                if (widget != NULL) {
                    widgetKind = (u32)(M2C_FIELD(widget, u8 *, 0) << 24) >> WIDGET_KIND_SHIFT;
                } else {
                    widgetKind = WIDGET_KIND_NONE;
                }
                if (widgetKind == WIDGET_KIND_BUTTON) {
                    M2C_FIELD(node, M2C_UNK **, NODE_CALLBACK) = &credits_widget_cancel_handler;
                }
            }
            index += 1;
            entryOffset += 4;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST), u8 *, MENU_LIST_COUNT));
    }
    ui_manager_set_active_widget(view);
}
s32 credits_item_view_cancel_input(void *event, M2C_UNK view) {
    s32 menu_input_is_cancel();
    M2C_UNK item_view_cancel(M2C_UNK);
    s32 eventState;
    s32 cancelOnB;
    s32 noModifiers;
    s32 handled;
    s32 clearAB;
    s32 noFlagA;
    u8 flagB;

    /* Cancel callback installed on the credits item view at effect+56 (see
     * init_credits_item_view): returns 1 and runs item_view_cancel when the input
     * asks to back out - A or B with no modifier keys (state 0), or the
     * menu-input cancel state (1).  NOTE (same execution): the no-modifier A/B
     * gating is shared byte-for-byte with customize_army_faction_item_event_handler, menu_item_event_handler,
     * customize_army_item_activation_handler and user_create_new_profile_node_action_dispatch, and with the back predicate
     * user_pause_menu_node_back_predicate; only the extra state-1 arm and the
     * action called on a cancel differ. */
    eventState = M2C_FIELD(event, s32 *, USER_EVENT_STATE);
    handled = 0;
    switch (eventState) { /* irregular */
    case 0:
        cancelOnB = 0;
        noModifiers = 0;
        clearAB = 0;
        if (M2C_FIELD(event, u8 *, USER_EVENT_FLAG_A) == 0) {
            noFlagA = 1;
        } else {
            noFlagA = 0;
        }
        if ((noFlagA != 0) && (M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B) == 0)) {
            clearAB = 1;
        }
        if ((clearAB != 0) && ((M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B) != 0) || (M2C_FIELD(event, u16 *, USER_EVENT_FLAG_C) == 0))) {
            noModifiers = 1;
        }
        if ((noModifiers != 0) && (M2C_FIELD(event, s32 *, USER_EVENT_ACTION) == PAD_BUTTON_B)) {
            cancelOnB = 1;
        }
        if ((cancelOnB != 0) || ((noFlagA != 0) && (flagB = M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B), (flagB == 0)) &&
                              ((flagB != 0) || (M2C_FIELD(event, u16 *, USER_EVENT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, USER_EVENT_ACTION) == PAD_BUTTON_A))) {
            item_view_cancel(view);
            handled = 1;
        }
        break;
    case 1:
        if (menu_input_is_cancel() != 0) {
            item_view_cancel(view);
            handled = 1;
        }
        break;
    }
    return handled;
}

#pragma thumb on
s32 user_credits_slot_12(void *view, s32 refresh) {
    /* Show a credits card, or queue the next one: when refresh is set, set the
     * selected card's widget text (hiding the label for the no-text id) and arm a
     * timer that calls the credits-advance callback; with no card selected (-1)
     * first load the title string from the credits string table.  With refresh
     * clear just flag the view (byte +11) to be rebuilt.  SAME EXECUTION as the
     * other user-screen *_slot_12 enter/leave handlers (user_legal_slot_12,
     * user_logo_hb_slot_12, ...): the "if (refresh) {...} else { view+11 = 1 };
     * return 1" skeleton and timer-callback setup are shared, only the card/text
     * work differs. */
    s32 callback_entry_create(M2C_UNK *, void *, M2C_UNK);
    M2C_UNK ui_effect_set_panel_text(void *, M2C_UNK *);
    M2C_UNK menu_tree_transfer_request_checked(void *, M2C_UNK);
    M2C_UNK set_widget_text_id(void *, s32);
    M2C_UNK timer_message_arm(void *, s32, s32, M2C_UNK);
    extern M2C_UNK g_credits_string_table;
    extern M2C_UNK g_credits_entry_table;
    extern M2C_UNK credits_advance_step;
    M2C_UNK textBuf[3];
    u8 *credit;
    u8 *normalFlags;
    u8 *hiddenFlags;
    u8 *normalFlags2;
    u8 *hiddenFlags2;
    s16 index;
    s16 titleIndex;
    s32 textEmptyFlag;

    if (refresh != 0) {
        index = M2C_FIELD(view, s16 *, 92);
        if (index != -1) {
            credit = (u8 *)&g_credits_entry_table + (12 * index);
            if (((CreditsEntry *)credit)->textId != CREDITS_TEXT_ID_NONE) {
                normalFlags = M2C_FIELD(M2C_FIELD(view, void **, 96), u8 **, 4);
                *normalFlags &= ~2;
                set_widget_text_id(M2C_FIELD(view, void **, 96), ((CreditsEntry *)credit)->textId);
            } else {
                hiddenFlags = M2C_FIELD(M2C_FIELD(view, void **, 96), u8 **, 4);
                *hiddenFlags |= 2;
            }
            timer_message_arm((u8 *)view + 64, ((CreditsEntry *)credit)->duration, callback_entry_create(&credits_advance_step, view, 0), 0);
        } else {
            M2C_FIELD(view, s16 *, 92) = 0;
            titleIndex = M2C_FIELD(view, s16 *, 92);
            credit = (u8 *)&g_credits_entry_table + (12 * titleIndex);
            text_load_from_string(textBuf, M2C_FIELD(&g_credits_string_table, void **, ((CreditsEntry *)credit)->stringIndex * 4));
            ui_effect_set_panel_text(M2C_FIELD(view, void **, 60), textBuf);
            if (M2C_FIELD(M2C_FIELD(view, void **, 60), u8 *, 16) == 0) {
                textEmptyFlag = 1;
            } else {
                textEmptyFlag = 0;
            }
            menu_tree_transfer_request_checked(M2C_FIELD(view, void **, 60), textEmptyFlag);
            if (((CreditsEntry *)credit)->textId != CREDITS_TEXT_ID_NONE) {
                normalFlags2 = M2C_FIELD(M2C_FIELD(view, void **, 96), u8 **, 4);
                *normalFlags2 &= ~2;
                set_widget_text_id(M2C_FIELD(view, void **, 96), ((CreditsEntry *)credit)->textId);
            } else {
                hiddenFlags2 = M2C_FIELD(M2C_FIELD(view, void **, 96), u8 **, 4);
                *hiddenFlags2 |= 2;
            }
            timer_message_arm((u8 *)view + 64, ((CreditsEntry *)credit)->duration, callback_entry_create(&credits_advance_step, view, 0), 0);
            text_free(textBuf);
        }
    } else {
        M2C_FIELD(view, s8 *, 11) = 1;
    }
    return 1;
}
s32 credits_widget_cancel_handler(void *self, M2C_UNK arg1, M2C_UNK view) {
    s32 user_button_widget_handle_input(void);
    s32 item_view_cancel(M2C_UNK);
    s32 result = 0;
    /* Cancel callback installed on the credits-screen button widgets: on activation
     * it reads the clicked item's info id and, for the generic resync command,
     * cancels the credits item view; a missing info block means an invalid id.
     * NOTE (same execution): user_start_screen_button_handler and
     * rewards_slideshow_button_handler share this button-input / info-id / sentinel
     * / dispatch skeleton with it; only the id and the callee differ. */
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        void *info = M2C_FIELD(self, void **, USER_TAB_ITEM_INFO);
        u32 id;
        if (info != NULL) {
            id = M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID);
        } else {
            id = USER_TAB_INVALID_ITEM_ID;
        }
        if (id == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
        if (id == MENU_ITEM_CMD_SYNC) {
            item_view_cancel(view);
            result = 1;
        }
    }
    return result;
}

/* Slot_09 close hook of the credits screen: runs the shared top-screen
 * refresh/position pass, then clears the menu node's dirty flag (bit 5 of the
 * flags byte at MENU_NODE_STATE_FLAGS) so the tree is repainted.
 * NOTE (same execution): user_stats_screen_slot_09, user_achievements_slot_09,
 * user_campaign_score_slot_09 and user_rewards_slideshow_slot_09 have this
 * identical body. */
void user_credits_slot_09(void *screen) {
    M2C_UNK user_achievements_top_screen_slot_09();
    u8 *flags;

    user_achievements_top_screen_slot_09();
    flags = M2C_FIELD(screen, u8 **, MENU_NODE_STATE_FLAGS);
    *flags &= ~MENU_NODE_STATE_DIRTY;
}

/* Timer callback that advances the credits roll by one 12-byte CreditsEntry card:
 * bump the view's entry index and cancel the view once all CREDITS_ENTRY_COUNT
 * cards have played.  When the new card's string index differs from the previous
 * card's, load that string and set it as the panel text.  The flag-byte-or-32 plus
 * menu_tree_transfer_request_checked self-refresh tail is shared with ui_effect_set_panel_text and the
 * other panel setters (same execution), only the text source differs.  Installed
 * as the timer callback by user_credits_slot_12. */
void credits_advance_step(void *arg0) {
    s32 item_view_cancel(M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK ui_effect_set_panel_text(void *, M2C_UNK *);
    M2C_UNK menu_tree_transfer_request_checked(void *, M2C_UNK);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_credits_string_table;
    extern M2C_UNK g_credits_entry_table;
    M2C_UNK sp0[3];
    void *view;
    s32 indexOffset;
    s32 index;
    s32 entrySize;
    s32 entryOffset;
    void *entries;
    u8 *flags;
    void *panel;
    view = arg0;
    indexOffset = CREDITS_VIEW_INDEX;
    *(s16 *)((u8 *)view + CREDITS_VIEW_INDEX) = *(s16 *)((u8 *)view + indexOffset) + 1;
    index = *(s16 *)((u8 *)view + indexOffset);
    if ((u32)index >= CREDITS_ENTRY_COUNT) {
        item_view_cancel((s32)view);
        return;
    }
    entrySize = 12;
    entryOffset = index;
    entryOffset *= entrySize;
    entries = &g_credits_entry_table;
    if (index != 0) {
        index -= 1;
        if (*(u32 *)((u8 *)entries + entryOffset) == *(u32 *)((u8 *)entries + 12 * index))
            goto flags_update;
    }
    {
        u32 stringIndex = *(u32 *)((u8 *)entries + entryOffset);
        text_load_from_string(sp0, (M2C_UNK *)*(u32 *)((u8 *)&g_credits_string_table + (stringIndex << 2)));
        ui_effect_set_panel_text(M2C_FIELD(view, void **, 60), sp0);
        panel = M2C_FIELD(view, void **, 60);
        menu_tree_transfer_request_checked(panel, M2C_FIELD(panel, u8 *, 16) != 0 ? 0 : 1);
        text_free(sp0);
    }
flags_update:
    flags = M2C_FIELD(view, u8 **, 28);
    if (flags != NULL)
        *flags |= 32;
    menu_tree_transfer_request_checked(view, M2C_FIELD(view, u8 *, 16) != 0 ? 0 : 1);
}

/* Vtable slot 3 (child-node getter) of the user-credits screen: returns the child
 * sub-tree handle cached at MENU_NODE_CHILD (+60).
 * NOTE (same execution): the other user-screen slot_03 getters
 * (user_options_get_child_node, user_stats_screen_get_child_node and their siblings)
 * load their own +60 child-node field the same way. */
s32 user_credits_get_child_node(void *screen) {
    return M2C_FIELD(screen, s32 *, MENU_NODE_CHILD);
}

/* Construct a customize-army VRAM-transfer functor: run the shared list-item/functor
 * base ctor, install the customize-army callback table as its vtable, and cache the
 * owning screen effect at USER_VRAM_XFER_CALLBACK_SCREEN.  The data key and effect id
 * are forwarded to the base ctor only.
 * NOTE (same execution): init_user_store_mini_figs_vram_transfer_functor is this exact
 * three-step construction with the mini-figs callback table and effect id instead. */
void *init_customize_army_vram_transfer_functor(void *functor, s32 screenEffect, M2C_UNK dataKey, M2C_UNK effectId) {
    M2C_UNK list_item_base_ctor(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_customize_army_vram_transfer_callbacks;
    list_item_base_ctor(functor, dataKey, effectId);
    M2C_FIELD(functor, M2C_UNK **, VRAM_TRANSFER_FUNCTOR_VTABLE) = &g_customize_army_vram_transfer_callbacks;
    M2C_FIELD(functor, s32 *, USER_VRAM_XFER_CALLBACK_SCREEN) = screenEffect;
    return functor;
}

/* VRAM-transfer functor slot-00 (non-deleting) destructor for the customize-army
 * screen: drop the cached screen effect at USER_VRAM_XFER_CALLBACK_SCREEN.
 * NOTE (same execution): byte-identical to
 * user_store_mini_figs_vram_transfer_callback_slot_00, which clears the same
 * field of the mini-figs store functor. */
void user_customize_army_vram_transfer_callback_slot_00(void *functor) {
    M2C_FIELD(functor, s32 *, USER_VRAM_XFER_CALLBACK_SCREEN) = 0;
}

#pragma thumb on
/* VRAM-transfer functor slot-01 destructor for the customize-army screen: clear the
 * functor's cached screen effect at +12 and recycle the display-object node back onto
 * its free list, then return the node. NOTE (same execution): byte-identical to
 * user_store_mini_figs_vram_transfer_callback_slot_01, which clears the same field and
 * recycles a mini-figs data block instead. */
void *user_customize_army_vram_transfer_callback_slot_01(void *functor) {
    void customize_army_display_object_release(M2C_UNK);

    M2C_FIELD(functor, s32 *, USER_VRAM_XFER_CALLBACK_SCREEN) = 0;
    customize_army_display_object_release((M2C_UNK)functor);
    return functor;
}
/* VRAM-transfer callback slot 2: on a completion notification (phase 0/1) for the
 * cached customize-army screen, consume its one-shot refresh latch with a
 * selection-only refresh; otherwise put the screen into ARMY_SLOT_STATE_DISABLE_LIST.
 * NOTE (same execution): user_store_mini_figs_vram_transfer_callback_slot_02 is the
 * same phase-gated refresh with a plain state change (no latch), and
 * movie_vram_transfer_slot_02 gates on the same request phase word. */
void user_customize_army_vram_transfer_callback_slot_02(void *callback, void *transfer) {
    M2C_UNK set_customize_army_state(void *, M2C_UNK);
    M2C_UNK item_screen_refresh_selection(void *);
    s32 phase;
    s32 isCompletion;
    void *slot;

    phase = M2C_FIELD(transfer, s32 *, VRAM_XFER_REQUEST_PHASE);
    isCompletion = 1;
    if ((phase != 1) && (phase != 0)) {
        isCompletion = 0;
    }
    if ((isCompletion != 0) && (slot = M2C_FIELD(callback, void **, USER_VRAM_XFER_CALLBACK_SCREEN), (slot != NULL))) {
        if (M2C_FIELD(slot, u8 *, ARMY_SLOT_REFRESH_PENDING) != 0) {
            M2C_FIELD(slot, u8 *, ARMY_SLOT_REFRESH_PENDING) = 0U;
            item_screen_refresh_selection(M2C_FIELD(callback, void **, USER_VRAM_XFER_CALLBACK_SCREEN));
            return;
        }
        set_customize_army_state(slot, ARMY_SLOT_STATE_DISABLE_LIST);
    }
}

#pragma thumb on
void *customize_army_display_object_acquire(M2C_UNK size, M2C_UNK *fileTag, M2C_UNK line) {
    void *pooled_node_acquire(M2C_UNK *, M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_customize_army_display_object_list;
    /* Acquire a customize-army display-object node: pop a recycled node from
     * g_customize_army_display_object_list, or effect_alloc a fresh block with the
     * caller's file tag and line when the free list is empty. NOTE (same execution):
     * user_store_mini_figs_data_acquire is the matching pooled_node_acquire wrapper
     * for the mini-figs store free list. */
    return pooled_node_acquire(&g_customize_army_display_object_list, size, fileTag, line);
}
#pragma thumb reset

/* Recycle a customize-army display-object node: push it onto the front of the
 * customize-army display-object free list when it is nonzero. The paired acquire
 * wrapper is customize_army_display_object_acquire; the customize-army VRAM-transfer
 * functor's slot-01 destructor calls this with the instance being deleted.
 * NOTE (same execution): movie_xfer_deferred_functor_release and
 * display_object_size12_functor_release are the same guarded front-push with other
 * free lists. */
void customize_army_display_object_release(M2C_UNK displayObject) {
    M2C_UNK s_list_push_front_if_nonzero(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_customize_army_display_object_list;
    s_list_push_front_if_nonzero(&g_customize_army_display_object_list, displayObject);
}

void *init_customize_army_node(void *node) {
    void *customize_army_effect_acquire(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 get_or_create_user_store_profile_card(M2C_UNK);
    M2C_UNK clear_menu_node_state(void *);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_entry_init(void *);
    M2C_UNK user_list_set_disabled(void *);
    extern M2C_UNK customize_army_callbacks;
    extern M2C_UNK g_customize_army_data_key;
    extern M2C_UNK customize_army_input_handler;
    void *effectLink;

    /* Initialize a freshly allocated customize-army screen effect: install the slot
     * callbacks and input handler, clear the state fields and both user lists, then
     * acquire/refcount the backing data effect and graft in the shared menu node.
     * Same execution as user_store_mini_figs_effect_init: same init skeleton, only
     * the effect ids, callback tables and data key differ. */
    item_object_base_init(node, 16, 1);
    M2C_FIELD(node, M2C_UNK **, 0) = &customize_army_callbacks;
    M2C_FIELD(node, s32 *, 64) = 0;
    clear_menu_node_state(node + 68);
    M2C_FIELD(node, s32 *, ARMY_SLOT_CHILD_OBJ) = 0;
    user_list_entry_init(node + ARMY_SLOT_GROUP_LOW_LIST);
    user_list_entry_init(node + ARMY_SLOT_GROUP_HIGH_LIST);
    M2C_FIELD(node, s32 *, ARMY_SLOT_DIALOG_RESULT) = 0;
    M2C_FIELD(node, s32 *, ARMY_SLOT_WIDGET_237) = 0;
    M2C_FIELD(node, s32 *, ARMY_SLOT_WIDGET_260) = 0;
    M2C_FIELD(node, s32 *, ARMY_SLOT_WIDGET_241) = 0;
    M2C_FIELD(node, s32 *, ARMY_SLOT_WIDGET_238) = 0;
    M2C_FIELD(node, s8 *, 274) = -1;
    M2C_FIELD(node, s8 *, ARMY_SLOT_BG_REFRESH) = 0;
    M2C_FIELD(node, s8 *, 277) = 0;
    M2C_FIELD(node, s8 *, ARMY_SLOT_FLAG_CONFIRM) = 0;
    M2C_FIELD(node, s32 *, 280) = 0;
    M2C_FIELD(node, s8 *, 284) = 0;
    M2C_FIELD(node, s8 *, 285) = 0;
    M2C_FIELD(node, s8 *, 286) = 0;
    M2C_FIELD(node, s32 *, 288) = 0;
    effectLink = customize_army_effect_acquire(16, &g_customize_army_data_key, 186);
    if (effectLink != NULL) {
        effectLink = customize_army_effect_attach_owner(effectLink, node, &g_customize_army_data_key, 186);
    }
    M2C_FIELD(node, void **, ARMY_SLOT_DATA_REF) = effectLink;
    M2C_FIELD(effectLink, s32 *, 8) = (s32)(M2C_FIELD(effectLink, s32 *, 8) + 1);
    M2C_FIELD(node, s32 *, ARMY_SLOT_CHILD_OBJ) = get_or_create_user_store_profile_card(0);
    M2C_FIELD(node, M2C_UNK **, ARMY_SLOT_INPUT_HANDLER) = &customize_army_input_handler;
    user_list_set_disabled(node + ARMY_SLOT_GROUP_LOW_LIST);
    user_list_set_disabled(node + ARMY_SLOT_GROUP_HIGH_LIST);
    return node;
}

#pragma thumb on
/* Tears down a customize-army screen effect: reinstall its slot callbacks, release
 * the refcounted data effect (destroying it at zero refs), destroy both item lists
 * and the resource-detail widget, then reset the shared item-screen base.
 * NOTE (same execution): customize_army_destroy_and_free is this exact teardown
 * with a trailing effect_free, as with the other slot_00/slot_01 destructor pairs. */
void *user_customize_army_slot_00(void *self) {
    void resource_detail_widget_clear_thunk(void *);
    void item_object_base_cleanup(void *);
    void user_list_entry_destroy(void *);
    extern M2C_UNK customize_army_callbacks;
    void *dataRef;

    M2C_FIELD(self, M2C_UNK **, 0) = &customize_army_callbacks;
    dataRef = M2C_FIELD(self, void **, ARMY_SLOT_DATA_REF);
    if (dataRef != NULL) {
        void *dataObj;
        M2C_FIELD(dataRef, s32 *, EFFECT_REF_REFCOUNT) -= 1;
        dataObj = M2C_FIELD(self, void **, ARMY_SLOT_DATA_REF);
        ((void (*)(void *))(*(void ***)dataObj)[12 / 4])(dataObj);
        dataObj = M2C_FIELD(self, void **, ARMY_SLOT_DATA_REF);
        if (M2C_FIELD(dataObj, s32 *, EFFECT_REF_REFCOUNT) == 0 && dataObj != NULL) {
            ((void (*)(void *))(*(void ***)dataObj)[4 / 4])(dataObj);
        }
        M2C_FIELD(self, void **, ARMY_SLOT_DATA_REF) = NULL;
    }
    user_list_entry_destroy((u8 *)self + ARMY_SLOT_GROUP_HIGH_LIST);
    user_list_entry_destroy((u8 *)self + ARMY_SLOT_GROUP_LOW_LIST);
    resource_detail_widget_clear_thunk((u8 *)self + ARMY_SLOT_RESOURCE_DETAIL);
    item_object_base_cleanup(self);
    return self;
}
#pragma thumb reset

/* VRAM-transfer functor slot-03 callback for the customize-army screen: clear the
 * cached screen effect at USER_VRAM_XFER_CALLBACK_SCREEN.
 * NOTE (same execution): user_customize_army_vram_transfer_callback_slot_00 and the
 * mini-figs twin user_store_mini_figs_vram_transfer_callback_slot_03 are this exact
 * `mov r1, #0; str r1, [r0, #12]; bx lr` clear. */
void user_customize_army_vram_transfer_callback_slot_03(void *functor) {
    M2C_FIELD(functor, s32 *, USER_VRAM_XFER_CALLBACK_SCREEN) = 0;
}

#pragma thumb on
/* Tears down a customize-army screen effect: reinstalls its slot callbacks,
 * releases the refcounted data effect (destroying it at zero refs), destroys both
 * item lists and the icon widget, clears the screen object and finally frees it.
 * NOTE (same execution): user_customize_army_slot_00 is this same teardown without
 * the trailing effect_free, as with the other slot_00/slot_01 screen-destructor
 * pairs. */
void *customize_army_destroy_and_free(void *self) {
    void effect_free(void *);
    void resource_detail_widget_clear_thunk(void *);
    void item_object_base_cleanup(void *);
    void user_list_entry_destroy(void *);
    extern M2C_UNK customize_army_callbacks;
    void *dataRef;

    M2C_FIELD(self, M2C_UNK **, 0) = &customize_army_callbacks;
    dataRef = M2C_FIELD(self, void **, ARMY_SLOT_DATA_REF);
    if (dataRef != NULL) {
        void *dataObj;
        M2C_FIELD(dataRef, s32 *, EFFECT_REF_REFCOUNT) -= 1;
        dataObj = M2C_FIELD(self, void **, ARMY_SLOT_DATA_REF);
        ((void (*)(void *))(*(void ***)dataObj)[12 / 4])(dataObj);
        dataObj = M2C_FIELD(self, void **, ARMY_SLOT_DATA_REF);
        if (M2C_FIELD(dataObj, s32 *, EFFECT_REF_REFCOUNT) == 0 && dataObj != NULL) {
            ((void (*)(void *))(*(void ***)dataObj)[4 / 4])(dataObj);
        }
        M2C_FIELD(self, void **, ARMY_SLOT_DATA_REF) = NULL;
    }
    user_list_entry_destroy((u8 *)self + ARMY_SLOT_GROUP_HIGH_LIST);
    user_list_entry_destroy((u8 *)self + ARMY_SLOT_GROUP_LOW_LIST);
    resource_detail_widget_clear_thunk((u8 *)self + ARMY_SLOT_ICON_WIDGET);
    item_object_base_cleanup(self);
    effect_free(self);
    return self;
}
#pragma thumb reset

/* Load the customize-army screen title ("UI/FE/CustomizeArmy.bin") into a
 * temporary TextBuffer, install it on the item object as its deferred text effect
 * and free the temporary buffer.
 * NOTE (same execution): byte-identical to user_options_slot_06,
 * user_stats_screen_slot_06 and user_campaign_briefing_slot_06; only the path differs. */
void user_customize_army_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_customize_army_text_path;
    TextBuffer titleText;

    text_load_from_string((M2C_UNK *)&titleText, &g_customize_army_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

void *create_customize_army_node(s32 mode, s32 slotId, s8 subType, s32 screenId, void *idArray, void **parentNode) {
/* Creates a customize-army UI node: allocate/init it (or fall back to the object
 * loader), copy the two 10-entry id arrays and state fields from idArray, graft
 * its next() child chain into parentNode's scene tree, then set its initial state.
 * The graft executes the same unrolled traversal as get_or_create_credits_item_view/get_or_create_user_store_profile_card. */
#pragma cplusplus on
    void *get_item_object(s32);
    void *effect_alloc(s32, void *, s32);
    void *init_customize_army_node(void *);
    s32 get_or_create_user_store_profile_card(s32);
    void menu_tree_compare(void *, void *, s32, s32);
    s32 menu_tree_link_tail(void *, void *, s32);
    M2C_UNK set_customize_army_state(void *, M2C_UNK);
    extern M2C_UNK g_customize_army_data_key;
    void *parentChild, *parentGrandchild, *parentGreatGrandchild;
    void *nodeChild, *nodeGrandchild, *nodeGreatGrandchild, *nodeLeaf;
    void *node;
    node = get_item_object(16);
    if (!node) {
        node = effect_alloc(292, &g_customize_army_data_key, 221);
        if (node)
            node = init_customize_army_node(node);
        M2C_FIELD(node, u16 *, 100) = M2C_FIELD(idArray, u16 *, 0);
        M2C_FIELD(node, u16 *, 102) = M2C_FIELD(idArray, u16 *, 2);
        M2C_FIELD(node, u16 *, 104) = M2C_FIELD(idArray, u16 *, 4);
        M2C_FIELD(node, u16 *, 106) = M2C_FIELD(idArray, u16 *, 6);
        M2C_FIELD(node, u16 *, 108) = M2C_FIELD(idArray, u16 *, 8);
        M2C_FIELD(node, u16 *, 110) = M2C_FIELD(idArray, u16 *, 10);
        M2C_FIELD(node, u16 *, 112) = M2C_FIELD(idArray, u16 *, 12);
        M2C_FIELD(node, u16 *, 114) = M2C_FIELD(idArray, u16 *, 14);
        M2C_FIELD(node, u16 *, 116) = M2C_FIELD(idArray, u16 *, 16);
        M2C_FIELD(node, u8 *, 118) = M2C_FIELD(idArray, u8 *, 18);
        M2C_FIELD(node, u8 *, 119) = M2C_FIELD(idArray, u8 *, 19);
        M2C_FIELD(node, u16 *, 120) = M2C_FIELD(idArray, u16 *, 0);
        M2C_FIELD(node, u16 *, 122) = M2C_FIELD(idArray, u16 *, 2);
        M2C_FIELD(node, u16 *, 124) = M2C_FIELD(idArray, u16 *, 4);
        M2C_FIELD(node, u16 *, 126) = M2C_FIELD(idArray, u16 *, 6);
        M2C_FIELD(node, u16 *, 128) = M2C_FIELD(idArray, u16 *, 8);
        M2C_FIELD(node, u16 *, 130) = M2C_FIELD(idArray, u16 *, 10);
        M2C_FIELD(node, u16 *, 132) = M2C_FIELD(idArray, u16 *, 12);
        M2C_FIELD(node, u16 *, 134) = M2C_FIELD(idArray, u16 *, 14);
        M2C_FIELD(node, u16 *, 136) = M2C_FIELD(idArray, u16 *, 16);
        M2C_FIELD(node, u8 *, 138) = M2C_FIELD(idArray, u8 *, 18);
        M2C_FIELD(node, u8 *, 139) = M2C_FIELD(idArray, u8 *, 19);
        M2C_FIELD(node, s8 *, 285) = subType;
        M2C_FIELD(node, s32 *, 288) = screenId;
    } else {
        M2C_FIELD(node, s32 *, 96) = get_or_create_user_store_profile_card(0);
        M2C_FIELD(node, u16 *, 100) = M2C_FIELD(idArray, u16 *, 0);
        M2C_FIELD(node, u16 *, 102) = M2C_FIELD(idArray, u16 *, 2);
        M2C_FIELD(node, u16 *, 104) = M2C_FIELD(idArray, u16 *, 4);
        M2C_FIELD(node, u16 *, 106) = M2C_FIELD(idArray, u16 *, 6);
        M2C_FIELD(node, u16 *, 108) = M2C_FIELD(idArray, u16 *, 8);
        M2C_FIELD(node, u16 *, 110) = M2C_FIELD(idArray, u16 *, 10);
        M2C_FIELD(node, u16 *, 112) = M2C_FIELD(idArray, u16 *, 12);
        M2C_FIELD(node, u16 *, 114) = M2C_FIELD(idArray, u16 *, 14);
        M2C_FIELD(node, u16 *, 116) = M2C_FIELD(idArray, u16 *, 16);
        M2C_FIELD(node, u8 *, 118) = M2C_FIELD(idArray, u8 *, 18);
        M2C_FIELD(node, u8 *, 119) = M2C_FIELD(idArray, u8 *, 19);
        M2C_FIELD(node, u16 *, 120) = M2C_FIELD(idArray, u16 *, 0);
        M2C_FIELD(node, u16 *, 122) = M2C_FIELD(idArray, u16 *, 2);
        M2C_FIELD(node, u16 *, 124) = M2C_FIELD(idArray, u16 *, 4);
        M2C_FIELD(node, u16 *, 126) = M2C_FIELD(idArray, u16 *, 6);
        M2C_FIELD(node, u16 *, 128) = M2C_FIELD(idArray, u16 *, 8);
        M2C_FIELD(node, u16 *, 130) = M2C_FIELD(idArray, u16 *, 10);
        M2C_FIELD(node, u16 *, 132) = M2C_FIELD(idArray, u16 *, 12);
        M2C_FIELD(node, u16 *, 134) = M2C_FIELD(idArray, u16 *, 14);
        M2C_FIELD(node, u16 *, 136) = M2C_FIELD(idArray, u16 *, 16);
        M2C_FIELD(node, u8 *, 138) = M2C_FIELD(idArray, u8 *, 18);
        M2C_FIELD(node, u8 *, 139) = M2C_FIELD(idArray, u8 *, 19);
        M2C_FIELD(node, s8 *, 285) = subType;
        M2C_FIELD(node, s32 *, 288) = screenId;
    }
    M2C_FIELD(node, s8 *, 284) = 0;
    menu_tree_compare(parentNode, node, M2C_FIELD(node, u8 *, 16) == 0, 0);
    if (((MenuNodeVtbl *)node)->next()) {
        if (parentNode) {
            parentChild = ((MenuNodeVtbl *)parentNode)->next();
            nodeChild = ((MenuNodeVtbl *)node)->next();
            menu_tree_compare(parentChild, nodeChild, M2C_FIELD(nodeChild, u8 *, 16) == 0, 0);
            if (((MenuNodeVtbl *)nodeChild)->next()) {
                if (parentChild) {
                    parentGrandchild = ((MenuNodeVtbl *)parentChild)->next();
                    nodeGrandchild = ((MenuNodeVtbl *)nodeChild)->next();
                    menu_tree_compare(parentGrandchild, nodeGrandchild, M2C_FIELD(nodeGrandchild, u8 *, 16) == 0, 0);
                    if (((MenuNodeVtbl *)nodeGrandchild)->next()) {
                        if (parentGrandchild) {
                            parentGreatGrandchild = ((MenuNodeVtbl *)parentGrandchild)->next();
                            nodeGreatGrandchild = ((MenuNodeVtbl *)nodeGrandchild)->next();
                            menu_tree_compare(parentGreatGrandchild, nodeGreatGrandchild, M2C_FIELD(nodeGreatGrandchild, u8 *, 16) == 0, 0);
                            if (((MenuNodeVtbl *)nodeGreatGrandchild)->next()) {
                                if (parentGreatGrandchild) {
                                    nodeLeaf = ((MenuNodeVtbl *)nodeGreatGrandchild)->next();
                                    menu_tree_link_tail(nodeLeaf, ((MenuNodeVtbl *)parentGreatGrandchild)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((MenuNodeVtbl *)nodeGreatGrandchild)->next(), 0, 0);
                                }
                            }
                        } else {
                            nodeGreatGrandchild = ((MenuNodeVtbl *)nodeGrandchild)->next();
                            menu_tree_compare(0, nodeGreatGrandchild, M2C_FIELD(nodeGreatGrandchild, u8 *, 16) == 0, 0);
                            if (((MenuNodeVtbl *)nodeGreatGrandchild)->next()) {
                                menu_tree_link_tail(((MenuNodeVtbl *)nodeGreatGrandchild)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    nodeGrandchild = ((MenuNodeVtbl *)nodeChild)->next();
                    menu_tree_compare(0, nodeGrandchild, M2C_FIELD(nodeGrandchild, u8 *, 16) == 0, 0);
                    if (((MenuNodeVtbl *)nodeGrandchild)->next()) {
                        nodeGreatGrandchild = ((MenuNodeVtbl *)nodeGrandchild)->next();
                        menu_tree_compare(0, nodeGreatGrandchild, M2C_FIELD(nodeGreatGrandchild, u8 *, 16) == 0, 0);
                        if (((MenuNodeVtbl *)nodeGreatGrandchild)->next()) {
                            menu_tree_link_tail(((MenuNodeVtbl *)nodeGreatGrandchild)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            nodeChild = ((MenuNodeVtbl *)node)->next();
            menu_tree_compare(0, nodeChild, M2C_FIELD(nodeChild, u8 *, 16) == 0, 0);
            if (((MenuNodeVtbl *)nodeChild)->next()) {
                nodeGrandchild = ((MenuNodeVtbl *)nodeChild)->next();
                menu_tree_compare(0, nodeGrandchild, M2C_FIELD(nodeGrandchild, u8 *, 16) == 0, 0);
                if (((MenuNodeVtbl *)nodeGrandchild)->next()) {
                    nodeGreatGrandchild = ((MenuNodeVtbl *)nodeGrandchild)->next();
                    menu_tree_compare(0, nodeGreatGrandchild, M2C_FIELD(nodeGreatGrandchild, u8 *, 16) == 0, 0);
                    if (((MenuNodeVtbl *)nodeGreatGrandchild)->next()) {
                        menu_tree_link_tail(((MenuNodeVtbl *)nodeGreatGrandchild)->next(), 0, 0);
                    }
                }
            }
        }
    }
    M2C_FIELD(node, s8 *, 277) = 0;
    M2C_FIELD(node, s32 *, 256) = slotId;
    M2C_FIELD(node, s8 *, 279) = mode;
    set_customize_army_state(node, 0);
#pragma cplusplus off
    return node;
}
#pragma cplusplus off
/* Copies the default army settings record, tags it with the first part-blueprint
 * catalog id and, while its flag byte is clear, fills the nine halfword slots with
 * blueprint ids collected by category (0..4, 6, 5), then creates a customize-army
 * node from it.  NOTE (same execution): the 0/1/2/3/4/6/5 category collection order
 * is shared with magic_menu_build_icon_list; no byte-identical whole-function twin
 * of this builder is known. */
void customize_army_create_default_node(void *mode, s32 slotId, s32 parentNode) {
    M2C_UNK get_army_settings_record(s32);
    s32 catalog_get_blueprint_list(s32);
    M2C_UNK gfx_list_init(void *, M2C_UNK *, s32, s32);
    M2C_UNK gfx_list_clear(void *);
    M2C_UNK list_collect_by_category(s32, s32, void *, s32);
    M2C_UNK ptr_array_slot_00(void *);
    void *create_customize_army_node(s32, s32, s8, s32, void *, void **);
    extern M2C_UNK g_customize_army_data_key;
    u16 record[10];
    u8 partList[36];
    u16 *writePtr;
    u16 *savedRecord;
    u32 remaining;
    s32 index;
    u32 category;
    s32 blueprintList;
    u16 *dest;
    void **entries;

    savedRecord = (u16 *)get_army_settings_record(0);
    writePtr = record;
    remaining = 10;
    do {
        *writePtr++ = *savedRecord++;
    } while (--remaining);
    M2C_FIELD(record, u8 *, ARMY_SETTINGS_TAG_BYTE) = CATALOG_PART_BLUEPRINT_FIRST;
    if (M2C_FIELD(record, u8 *, ARMY_SETTINGS_FLAG_BYTE) == 0) {
        blueprintList = catalog_get_blueprint_list(M2C_FIELD(record, u8 *, ARMY_SETTINGS_TAG_BYTE));
        gfx_list_init(partList, &g_customize_army_data_key, 260, 1);
        for (category = 0; category < 5; category++) {
            gfx_list_clear(partList);
            list_collect_by_category(blueprintList, category, partList, 0);
            record[category + 4] = *(u16 *)((u8 *)M2C_FIELD(M2C_FIELD(M2C_FIELD(partList, void **, GFX_LIST_ENTRIES), void **, 0), void **, 4) + 4);
        }
        gfx_list_clear(partList);
        list_collect_by_category(blueprintList, 6, partList, 0);
        entries = M2C_FIELD(partList, void ***, GFX_LIST_ENTRIES);
        index = 0;
        dest = record;
        while ((u32)index < 3) {
            *dest = *(u16 *)((u8 *)M2C_FIELD(entries[(u32)index], void **, 4) + 4);
            index = index + 1;
            dest = dest + 1;
        }
        gfx_list_clear(partList);
        list_collect_by_category(blueprintList, 5, partList, 0);
        record[3] = *(u16 *)((u8 *)M2C_FIELD(M2C_FIELD(M2C_FIELD(partList, void **, GFX_LIST_ENTRIES), void **, 0), void **, 4) + 4);
        ptr_array_slot_00(partList);
    }
    create_customize_army_node((s32)mode, slotId, 0, CATALOG_PART_BLUEPRINT_FIRST, record, parentNode);
}
