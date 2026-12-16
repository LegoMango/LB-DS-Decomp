/* 23 functions from 0x020B486C to 0x020B5790 (main), found by ds-decomp. */
/* Weapon-menu UI element: widget binding, text/icon refresh, item selection
 * callbacks, chained sub-object management and object lifetime. */
#include "common.h"

void weapon_menu_append_text(s32 headerWidget);
void weapon_menu_set_text_mode(s32 widget, s32 mode);

#pragma thumb on
#pragma cplusplus on
/* Menu-node vtable: m3() is `next()`, the child/sibling link walked by the
 * three-level tree reconciliation in weapon_menu_create and its sibling builders. */
struct VtblB486C {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
/* Returns the weapon menu singleton, creating it on demand with effect_alloc and
 * weapon_menu_init (or rebinding and refreshing a cached one), then links `parent`
 * under it. The remainder reconciles the three-level `next()` chain of the menu
 * with the parent's via menu_tree_compare and detaches leftover tails with
 * menu_tree_link_tail.
 * NOTE: the tree-reconciliation tail here is execution-identical to that of
 * get_or_create_user_pause_menu_node, item_info_node_add, score_screen_node_add and get_or_create_objectives_tab_screen; only the cache
 * lookup and per-menu setup differ. */
extern "C" void *weapon_menu_create(void *parent) {
    void *get_item_object(M2C_UNK);       /* cached item object by index (8 = weapon menu) */
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *weapon_menu_init(void *);        /* initialise a fresh weapon menu */
    void *weapon_menu_create_sub(void *);
    void weapon_menu_reset_text(void *);
    void weapon_menu_update_highlight_visibility(void *);
    void weapon_menu_set_widget_text_ids(void *);
    M2C_UNK menu_tree_compare(void **, void *, M2C_UNK, M2C_UNK);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK g_weapon_menu_alloc_tag;
    void *otherChild1, *otherChild2, *otherChild3;
    void *newChild1, *newChild2, *newChild3, *newChild4;
    void *weaponMenu;
    weaponMenu = get_item_object(8);
    if (!weaponMenu) {
        weaponMenu = effect_alloc(204, &g_weapon_menu_alloc_tag, 120);
        if (weaponMenu)
            weaponMenu = weapon_menu_init(weaponMenu);
    } else {
        M2C_FIELD(weaponMenu, void **, 60) = weapon_menu_create_sub(0);
        weapon_menu_reset_text(weaponMenu);
        M2C_FIELD(weaponMenu, s8 *, 65) = 1;
        M2C_FIELD(weaponMenu, s8 *, 64) = 1;
        weapon_menu_update_highlight_visibility(weaponMenu);
        weapon_menu_set_widget_text_ids(weaponMenu);
    }
    menu_tree_compare((void **)parent, weaponMenu, M2C_FIELD(weaponMenu, u8 *, 16) == 0, 0);
    if (((VtblB486C *)weaponMenu)->m3()) {
        if (parent) {
            otherChild1 = ((VtblB486C *)parent)->m3();
            newChild1 = ((VtblB486C *)weaponMenu)->m3();
            menu_tree_compare((void **)otherChild1, newChild1, M2C_FIELD(newChild1, u8 *, 16) == 0, 0);
            if (((VtblB486C *)newChild1)->m3()) {
                if (otherChild1) {
                    otherChild2 = ((VtblB486C *)otherChild1)->m3();
                    newChild2 = ((VtblB486C *)newChild1)->m3();
                    menu_tree_compare((void **)otherChild2, newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                    if (((VtblB486C *)newChild2)->m3()) {
                        if (otherChild2) {
                            otherChild3 = ((VtblB486C *)otherChild2)->m3();
                            newChild3 = ((VtblB486C *)newChild2)->m3();
                            menu_tree_compare((void **)otherChild3, newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                            if (((VtblB486C *)newChild3)->m3()) {
                                if (otherChild3) {
                                    newChild4 = ((VtblB486C *)newChild3)->m3();
                                    menu_tree_link_tail(newChild4, ((VtblB486C *)otherChild3)->m3(), 0);
                                } else {
                                    menu_tree_link_tail(((VtblB486C *)newChild3)->m3(), 0, 0);
                                }
                            }
                        } else {
                            newChild3 = ((VtblB486C *)newChild2)->m3();
                            menu_tree_compare(0, newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                            if (((VtblB486C *)newChild3)->m3()) {
                                menu_tree_link_tail(((VtblB486C *)newChild3)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    newChild2 = ((VtblB486C *)newChild1)->m3();
                    menu_tree_compare(0, newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                    if (((VtblB486C *)newChild2)->m3()) {
                        newChild3 = ((VtblB486C *)newChild2)->m3();
                        menu_tree_compare(0, newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                        if (((VtblB486C *)newChild3)->m3()) {
                            menu_tree_link_tail(((VtblB486C *)newChild3)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            newChild1 = ((VtblB486C *)weaponMenu)->m3();
            menu_tree_compare(0, newChild1, M2C_FIELD(newChild1, u8 *, 16) == 0, 0);
            if (((VtblB486C *)newChild1)->m3()) {
                newChild2 = ((VtblB486C *)newChild1)->m3();
                menu_tree_compare(0, newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                if (((VtblB486C *)newChild2)->m3()) {
                    newChild3 = ((VtblB486C *)newChild2)->m3();
                    menu_tree_compare(0, newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                    if (((VtblB486C *)newChild3)->m3()) {
                        menu_tree_link_tail(((VtblB486C *)newChild3)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    M2C_FIELD(weaponMenu, s8 *, 65) = 1;
    M2C_FIELD(weaponMenu, s8 *, 64) = 1;
    return weaponMenu;
}
#pragma cplusplus off

/* Bind the weapon menu's widgets: walk the USER_TAB_FLAGS_OBJ item list, cache
 * each widget in its menu slot (573..601) or in the text-mirror/highlight fields
 * (571/572), force the info flag on for ids 592/601/602, install
 * weapon_menu_on_widget_event as the callback of kind-1 items, then refresh text
 * ids, highlight state and the active screen.  NOTE (same execution): no
 * byte-for-byte twin exists; user_create_new_profile_slot_08 and the other
 * *_slot_08 binders share the list walk but differ in the special ids, callback
 * and tail refresh helpers. */
void weapon_menu_bind_widgets(void *menu) {
    s32 user_screen_type_slot_08();
    M2C_UNK set_widget_text_object(void *, void *);
    void weapon_menu_set_widget_text_ids(void *);
    void weapon_menu_update_highlight_visibility(void *);
    s32 ui_manager_set_active_widget(void *);
    extern M2C_UNK weapon_menu_on_widget_event;

    u32 index;
    u32 offset;
    u16 widgetId;
    void *widget;
    void *linkedWidget;
    void *callbackWidget;
    u8 *node;
    u8 *nodeFlags;
    u32 kind;

    user_screen_type_slot_08();
    index = 0;
    if (index < (u32)M2C_FIELD(M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT)) {
        offset = 0;
        do {
            widget = M2C_FIELD((u8 *)M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ) + offset, void **, USER_TAB_ITEM_ARRAY);
            node = M2C_FIELD(widget, u8 **, USER_TAB_ITEM_INFO);
            if (node != NULL) {
                widgetId = M2C_FIELD(node, u16 *, USER_TAB_ITEM_ID);
            } else {
                widgetId = USER_TAB_INVALID_ITEM_ID;
            }
            if (widgetId != USER_TAB_INVALID_ITEM_ID) {
                if (widgetId == WEAPON_MENU_WIDGET_FORCE_592) {
                    M2C_FIELD(node, u8 *, USER_TAB_ITEM_FLAGS) |= USER_TAB_ITEM_FORCE_FLAG;
                } else if (widgetId == WEAPON_MENU_WIDGET_LAST) {
                    M2C_FIELD(node, u8 *, USER_TAB_ITEM_FLAGS) |= USER_TAB_ITEM_FORCE_FLAG;
                } else if (widgetId == WEAPON_MENU_WIDGET_FORCE_602) {
                    M2C_FIELD(node, u8 *, USER_TAB_ITEM_FLAGS) |= USER_TAB_ITEM_FORCE_FLAG;
                }
                if (widgetId >= WEAPON_MENU_WIDGET_FIRST && widgetId <= WEAPON_MENU_WIDGET_LAST) {
                    M2C_FIELD((u8 *)menu + (widgetId << 2) - WEAPON_MENU_WIDGET_ARRAY_BIAS, void **, 0) =
                        M2C_FIELD((u8 *)M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ) + offset, void **, USER_TAB_ITEM_ARRAY);
                } else if (widgetId == WEAPON_MENU_WIDGET_LINK_TEXT) {
                    linkedWidget = M2C_FIELD((u8 *)M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ) + offset, void **, USER_TAB_ITEM_ARRAY);
                    M2C_FIELD(menu, void **, WEAPON_MENU_LINK_TEXT_WIDGET) = linkedWidget;
                    set_widget_text_object(linkedWidget, (u8 *)menu + WEAPON_MENU_TEXT_WIDGET);
                } else if (widgetId == WEAPON_MENU_WIDGET_CONFIRM) {
                    M2C_FIELD(menu, void **, WEAPON_MENU_HIGHLIGHT_WIDGET) = M2C_FIELD((u8 *)M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ) + offset, void **, USER_TAB_ITEM_ARRAY);
                }

                callbackWidget = M2C_FIELD((u8 *)M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ) + offset, void **, USER_TAB_ITEM_ARRAY);
                nodeFlags = M2C_FIELD(callbackWidget, u8 **, USER_TAB_ITEM_INFO);
                if (nodeFlags != NULL) {
                    kind = (u32)(*nodeFlags << 24) >> 28;
                } else {
                    kind = USER_TAB_ITEM_KIND_NONE;
                }
                if (kind == USER_TAB_ITEM_KIND_CALLBACK) {
                    M2C_FIELD(callbackWidget, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &weapon_menu_on_widget_event;
                }
            }
            index += 1;
            offset += 4;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT));
    }
    weapon_menu_set_widget_text_ids(menu);
    weapon_menu_update_highlight_visibility(menu);
    ui_manager_set_active_widget(menu);
}

#pragma cplusplus on
/* Likely name: WeaponMenu_RebuildChain
 * Refresh the weapon menu's widget chain from the cached node table after a
 * popup closes, then update the sound state.  NOTE: the three-level `next()`
 * reconciliation below executes identically to score_menu_rebuild_chain, user_create_new_profile_menu_rebuild_chain,
 * item_menu_rebuild_chain, score_screen_node_add and get_or_create_objectives_tab_screen; only this menu's
 * setup (weapon_menu_set_text_mode / g_item_objects lookup) differs. */
extern "C" void weapon_menu_rebuild_chain(void *self) {
    void *other;
    void *menu;
    s32 collapsed;
    s32 itemIndex;
    void *get_hud_context(void);
    void weapon_menu_set_text_mode(s32, s32);
    void hud_set_effect_state_for_ui_state(void *, s32);
    M2C_UNK menu_tree_link_reverse(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK menu_tree_compare(void **, void *, M2C_UNK, M2C_UNK);
    extern void *g_item_objects[];
    menu = self;
    weapon_menu_set_text_mode(*(s32 *)((u8 *)menu + MENU_NODE_CHILD), WEAPON_MENU_REBUILD_MODE);
    itemIndex = *(s32 *)((u8 *)menu + ITEM_VIEW_INDEX);
    if (itemIndex < ITEM_VIEW_ITEM_COUNT)
        other = g_item_objects[itemIndex];
    else
        other = NULL;
    if (other == NULL)
        return;
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)menu, other, collapsed, 1);
    if (((VtblB486C *)menu)->m3() == 0)
        goto done;
    if (other == NULL)
        goto detach3;
    other = ((VtblB486C *)other)->m3();
    menu = ((VtblB486C *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)menu, other, collapsed, 1);
    if (((VtblB486C *)menu)->m3() == 0)
        goto done;
    if (other == NULL)
        goto detach2;
    other = ((VtblB486C *)other)->m3();
    menu = ((VtblB486C *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)menu, other, collapsed, 1);
    if (((VtblB486C *)menu)->m3() == 0)
        goto done;
    if (other == NULL)
        goto detach1;
    other = ((VtblB486C *)other)->m3();
    menu = ((VtblB486C *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)menu, other, collapsed, 1);
    if (((VtblB486C *)menu)->m3() == 0)
        goto done;
    if (other == NULL)
        goto detach0;
    menu = ((VtblB486C *)menu)->m3();
    menu_tree_link_reverse((M2C_UNK)menu, (M2C_UNK)((VtblB486C *)other)->m3(), 1);
    goto done;
detach0:
    menu = ((VtblB486C *)menu)->m3();
    menu_tree_link_reverse((M2C_UNK)menu, 0, 1);
    goto done;
detach1:
    other = ((VtblB486C *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)other, NULL, collapsed, 1);
    if (((VtblB486C *)other)->m3() == 0)
        goto done;
    menu_tree_link_reverse((M2C_UNK)((VtblB486C *)other)->m3(), 0, 1);
    goto done;
detach2:
    other = ((VtblB486C *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)other, NULL, collapsed, 1);
    if (((VtblB486C *)other)->m3() == 0)
        goto done;
    other = ((VtblB486C *)other)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)other, NULL, collapsed, 1);
    if (((VtblB486C *)other)->m3() == 0)
        goto done;
    menu_tree_link_reverse((M2C_UNK)((VtblB486C *)other)->m3(), 0, 1);
    goto done;
detach3:
    other = ((VtblB486C *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)other, NULL, collapsed, 1);
    if (((VtblB486C *)other)->m3() == 0)
        goto done;
    other = ((VtblB486C *)other)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)other, NULL, collapsed, 1);
    if (((VtblB486C *)other)->m3() == 0)
        goto done;
    other = ((VtblB486C *)other)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)other, NULL, collapsed, 1);
    if (((VtblB486C *)other)->m3() == 0)
        goto done;
    menu_tree_link_reverse((M2C_UNK)((VtblB486C *)other)->m3(), 0, 1);
done:
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
}

/* Weapon-menu confirm callback: resolves the typed text against the key bindings,
 * formats the matched name into the header widget's text buffer, picks a HUD
 * effect state and requests a menu-tree transfer.  No byte-identical twin exists;
 * the other widget handlers on this screen share the widget schema but not this
 * confirm action. */
extern "C" void weapon_menu_on_confirm(void *menu) {
    s32 get_ui_manager();
    s32 key_config_apply_binding_by_name(s32 keyConfig, void *nameText, void *messageText);
    M2C_UNK text_build_message(void *dest, s32 messageId, void *format, s32 value);
    s32 settings_reload_and_stop_stream(s32 unused);
    void *get_hud_context(void);
    void hud_set_effect_state_for_ui_state(void *hud, s32 stateId);
    void weapon_menu_reset_text(void *menu);
    void menu_tree_transfer_request_checked(void *node, s32 transferMode);
    void show_default_bg_dialog(void *owner);
    M2C_UNK text_init(void *text);
    void text_copy(void *dst, void *src);
    M2C_UNK text_free(M2C_UNK *text);
    s32 text_get_data(void *text);
    extern char g_weapon_menu_confirm_format[4];
    u8 keyNameText[12];
    u8 formatText[12];
    u8 formattedText[12];
    s32 effectState;
    void *headerWidget;

    text_init(keyNameText);
    if (key_config_apply_binding_by_name(get_ui_manager(), (u8 *)menu + WEAPON_MENU_TEXT_WIDGET, keyNameText) != 0) {
        weapon_menu_reset_text(menu);
        text_init(formatText);
        text_build_message(formatText, WEAPON_MENU_CONFIRM_MSG_ID, &g_weapon_menu_confirm_format, text_get_data(keyNameText));
        text_copy(formattedText, formatText);
        ((void (*)(void *, void *))weapon_menu_append_text)(*(void **)((u8 *)menu + WEAPON_MENU_HEADER_WIDGET), formattedText);
        text_free((M2C_UNK *)formattedText);
        if (settings_reload_and_stop_stream(0) != 0) {
            show_default_bg_dialog(menu);
            effectState = WEAPON_MENU_EFFECT_DIALOG;
        } else {
            effectState = WEAPON_MENU_EFFECT_CONFIRMED;
        }
        text_free((M2C_UNK *)formatText);
    } else {
        weapon_menu_set_text_mode(*(s32 *)((u8 *)menu + WEAPON_MENU_HEADER_WIDGET), WEAPON_MENU_BIND_TEXT_MODE);
        effectState = WEAPON_MENU_EFFECT_NO_BIND;
    }
    if (effectState != WEAPON_MENU_EFFECT_DIALOG) {
        hud_set_effect_state_for_ui_state(get_hud_context(), effectState);
    }
    text_free((M2C_UNK *)keyNameText);
    headerWidget = *(void **)((u8 *)menu + WEAPON_MENU_HEADER_WIDGET);
    menu_tree_transfer_request_checked(headerWidget, (*(u8 *)((u8 *)headerWidget + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0);
}

#pragma cplusplus off

/* Tail-call alias that appends the caller's source text (passed through in r1) into
 * the weapon menu header widget's embedded text buffer at WEAPON_MENU_SUB_TEXT.
 * NOTE (same execution): ai_unit_text_append and
 * user_army_squad_order_effect_append_text are the same add-offset / tail-call thunks
 * into text_append, differing only in the embedded-text offset. */
void weapon_menu_append_text(s32 headerWidget) {
    M2C_UNK text_append(s32);
    text_append(headerWidget + WEAPON_MENU_SUB_TEXT);
}

/* Toggles the weapon menu's highlight widget visibility from its text-empty mode
 * flag: with MENU_NODE_FLAG_41 set, WIDGET_FLAG_HIDDEN is raised on the widget's
 * flag byte; otherwise it is cleared.
 * NOTE (same execution): byte-identical to
 * user_create_new_profile_apply_highlight_state. */
void weapon_menu_update_highlight_visibility(void *menu) {
    if (*(u8 *)((u8 *)menu + MENU_NODE_FLAG_41) != 0) {
        if (*(void **)((u8 *)menu + WEAPON_MENU_HIGHLIGHT_WIDGET) != 0) {
            u8 *flags = *(u8 **)(*(u8 **)((u8 *)menu + WEAPON_MENU_HIGHLIGHT_WIDGET) + WEAPON_MENU_WIDGET_FLAGS);
            *flags |= WIDGET_FLAG_HIDDEN;
        }
    } else {
        if (*(void **)((u8 *)menu + WEAPON_MENU_HIGHLIGHT_WIDGET) != 0) {
            u8 *flags = *(u8 **)(*(u8 **)((u8 *)menu + WEAPON_MENU_HIGHLIGHT_WIDGET) + WEAPON_MENU_WIDGET_FLAGS);
            *flags &= ~WIDGET_FLAG_HIDDEN;
        }
    }
}

/* Activation callback installed at +56 of the weapon-menu item object: for a gated
 * input event with the modal flags clear, action 2 rebuilds the menu's widget chain
 * and action 8 is acknowledged (the confirm work runs in weapon_menu_on_confirm).
 * NOTE (same execution): no byte-identical whole-function twin; the gate/flag/action
 * prefix is shared verbatim with user_create_new_profile_node_action_dispatch and
 * the other item-node handlers, differing only in the callee and the action-8 body. */
s32 weapon_menu_item_event_handler(void *node, M2C_UNK screen) {
    void weapon_menu_rebuild_chain(void *);
    s32 handled;
    s32 rebuild;
    s32 flagsClear;
    s32 flag29Clear;
    s32 flag28Clear;
    u8 flag29;

    handled = 0;
    if (M2C_FIELD(node, s32 *, WEAPON_MENU_ITEM_GATE) == 0) {
        rebuild = 0;
        flagsClear = 0;
        flag29Clear = 0;
        if (M2C_FIELD(node, u8 *, WEAPON_MENU_ITEM_FLAG28) == 0) {
            flag28Clear = 1;
        } else {
            flag28Clear = 0;
        }
        if ((flag28Clear != 0) && (M2C_FIELD(node, u8 *, WEAPON_MENU_ITEM_FLAG29) == 0)) {
            flag29Clear = 1;
        }
        if ((flag29Clear != 0) && ((M2C_FIELD(node, u8 *, WEAPON_MENU_ITEM_FLAG29) != 0) || (M2C_FIELD(node, u16 *, WEAPON_MENU_ITEM_FLAG30) == 0))) {
            flagsClear = 1;
        }
        if ((flagsClear != 0) && (M2C_FIELD(node, s32 *, WEAPON_MENU_ITEM_ACTION) == WEAPON_MENU_ACT_REBUILD_MENU)) {
            rebuild = 1;
        }
        if (rebuild != 0) {
            weapon_menu_rebuild_chain(screen);
            handled = 1;
        } else if (flag28Clear != 0) {
            flag29 = M2C_FIELD(node, u8 *, WEAPON_MENU_ITEM_FLAG29);
            if ((flag29 == 0) && ((flag29 != 0) || (M2C_FIELD(node, u16 *, WEAPON_MENU_ITEM_FLAG30) == 0)) && (M2C_FIELD(node, s32 *, WEAPON_MENU_ITEM_ACTION) == WEAPON_MENU_ACT_CONFIRM)) {
                handled = 1;
            }
        }
    }
    return handled;
}

/* Weapon-menu widget event handler: routes ids 572/550/600/327 to their
 * dedicated actions, otherwise rebuilds the clicked widget's text from the
 * per-menu message-id tables and refreshes the tree selection.
 * NOTE: not execution-identical to user_create_new_profile_widget_handler —
 * that handler swaps 550 for 592, allows 10 characters instead of 7, and
 * clears the +64 flag where this one sets it. */
u32 weapon_menu_on_widget_event(void *self, s32 unusedA, void *ctx, s32 unusedB) {
    u32 user_button_widget_handle_input();
    s32 text_is_empty(void *);
    void text_remove_last_char(void *);
    M2C_UNK set_widget_text_object(void *, void *);
    void weapon_menu_update_highlight_visibility(void *);
    void menu_tree_set_selected_child(void *, u32);
    void weapon_menu_rebuild_chain(void *);
    s32 text_get_length(void *);
    M2C_UNK text_init(void *);
    void text_set_tail(void *, void *);
    M2C_UNK message_text_load_id(s32);
    void text_append_bytes(void *, void *);
    void weapon_menu_set_widget_text_ids(void *);
    M2C_UNK text_free(M2C_UNK *);
    void *get_hud_context(void);
    void hud_set_effect_state_for_ui_state(void *, s32);
    extern u8 weapon_menu_widget_text_id_table[];
    extern u8 g_weapon_menu_widget_text_ids_clear[];
    extern u8 s_weapon_menu_last_widget_text[];

    u32 statusCopy;
    u8 text[12];
    void *item = self;
    void *menu = ctx;
    u32 handled = 0;
    u32 status;
    void *node;
    s32 widgetId;
    s32 clickedId;
    void *widget;
    void *textId;

    status = user_button_widget_handle_input();
    statusCopy = status;
    if (status == 1) {
        node = *(void **)((u8 *)item + USER_TAB_ITEM_INFO);
        if (node != NULL) {
            widgetId = *(u16 *)((u8 *)node + USER_TAB_ITEM_ID);
        } else {
            widgetId = USER_TAB_INVALID_ITEM_ID;
        }

        switch (widgetId) {
        case WEAPON_MENU_WIDGET_CONFIRM:
            weapon_menu_on_confirm(menu);
            handled = 1;
            goto end;
        case WEAPON_MENU_WIDGET_IGNORED:
            handled = 1;
            goto end;
        case WEAPON_MENU_WIDGET_APPLY:
            if (!text_is_empty((u8 *)menu + WEAPON_MENU_TEXT_WIDGET)) {
                text_remove_last_char((u8 *)menu + WEAPON_MENU_TEXT_WIDGET);
            }
            if (*(void **)((u8 *)menu + WEAPON_MENU_LINK_TEXT_WIDGET) != NULL) {
                set_widget_text_object(*(void **)((u8 *)menu + WEAPON_MENU_LINK_TEXT_WIDGET), (u8 *)menu + WEAPON_MENU_TEXT_WIDGET);
            }
            if (text_is_empty((u8 *)menu + WEAPON_MENU_TEXT_WIDGET)) {
                *(u8 *)((u8 *)menu + MENU_NODE_FLAG_41) = 1;
            }
            weapon_menu_update_highlight_visibility(menu);
            menu_tree_set_selected_child(menu, *(u8 *)((u8 *)*(void **)((u8 *)item + USER_TAB_ITEM_INFO) + 1));
            handled = 1;
            goto end;
        case WEAPON_MENU_WIDGET_REBUILD_CHAIN:
            weapon_menu_rebuild_chain((M2C_UNK)menu);
            handled = 1;
            goto end;
        default:
            break;
        }

        widget = *(void **)((u8 *)menu + (widgetId << 2) - WEAPON_MENU_WIDGET_ARRAY_BIAS);
        if (widget != NULL) {
            if (widgetId == WEAPON_MENU_WIDGET_LAST && *(u8 *)((u8 *)menu + MENU_NODE_FLAG_41) != 0) {
                goto end;
            }
            if (text_get_length((u8 *)menu + WEAPON_MENU_TEXT_WIDGET) >= WEAPON_MENU_TEXT_LIMIT) {
                goto end;
            }
            text_init(text);
            if (*(u8 *)((u8 *)menu + MENU_NODE_FLAG_40) != 0) {
                node = *(void **)((u8 *)item + USER_TAB_ITEM_INFO);
                if (node != NULL) {
                    clickedId = *(u16 *)((u8 *)node + USER_TAB_ITEM_ID);
                } else {
                    clickedId = USER_TAB_INVALID_ITEM_ID;
                }
                textId = *(void **)(weapon_menu_widget_text_id_table + ((clickedId - WEAPON_MENU_WIDGET_FIRST) << 3));
            } else {
                node = *(void **)((u8 *)item + USER_TAB_ITEM_INFO);
                if (node != NULL) {
                    clickedId = *(u16 *)((u8 *)node + USER_TAB_ITEM_ID);
                } else {
                    clickedId = USER_TAB_INVALID_ITEM_ID;
                }
                textId = *(void **)(g_weapon_menu_widget_text_ids_clear + ((clickedId - WEAPON_MENU_WIDGET_FIRST) << 3));
            }

            if (widgetId == WEAPON_MENU_WIDGET_LAST) {
                text_set_tail(text, s_weapon_menu_last_widget_text);
            } else {
                ((void (*)(void *, void *))message_text_load_id)(text, textId);
            }
            text_append_bytes((u8 *)menu + WEAPON_MENU_TEXT_WIDGET, text);
            if (*(void **)((u8 *)menu + WEAPON_MENU_LINK_TEXT_WIDGET) != NULL) {
                set_widget_text_object(*(void **)((u8 *)menu + WEAPON_MENU_LINK_TEXT_WIDGET), (u8 *)menu + WEAPON_MENU_TEXT_WIDGET);
            }
            if (*(u8 *)((u8 *)menu + MENU_NODE_FLAG_41) != 0) {
                *(u8 *)((u8 *)menu + MENU_NODE_FLAG_40) = 1;
                *(u8 *)((u8 *)menu + MENU_NODE_FLAG_41) = 0;
                weapon_menu_update_highlight_visibility(menu);
                weapon_menu_set_widget_text_ids(menu);
            }
            menu_tree_set_selected_child(menu, *(u8 *)((u8 *)*(void **)((u8 *)item + USER_TAB_ITEM_INFO) + 1));
            text_free((M2C_UNK *)text);
        }
    }

end:
    if (statusCopy - 5 <= 3) {
        hud_set_effect_state_for_ui_state(get_hud_context(), 0);
    }
    return handled;
}

/* Refreshes the text of the 29 cached widget slots (widget ids 573..601) from
 * the per-widget text-id table: each item's info u16 id picks a table row, and
 * the menu's setup flag at MENU_NODE_FLAG_40 picks the flag-set or flag-clear
 * half.  The resolved id is written through the item's text widget by
 * set_widget_text_id.
 * NOTE (same execution): byte-identical (at a different table address) to
 * user_create_new_profile_set_widget_text_ids, which uses
 * new_profile_widget_text_id_table for the same per-widget table role. */
void weapon_menu_set_widget_text_ids(void *self) {
    void set_widget_text_id(void *, void *);
    extern u8 weapon_menu_widget_text_id_table[];
    u8 *menu = (u8 *)self;
    u8 *textIdTable = weapon_menu_widget_text_id_table;
    u32 i = 0;
    u8 *slot = menu;

    for (; i < WEAPON_MENU_WIDGET_SLOT_COUNT; i++, slot += 4) {
        void *widget = *(void **)(slot + WEAPON_MENU_WIDGET_SLOT_BASE);
        if (widget != NULL) {
            u8 *info;
            u32 widgetId;
            u8 *textIdEntry;
            u8 *textId;

            if (*(u8 *)(menu + MENU_NODE_FLAG_40) != 0) {
                info = *(u8 **)((u8 *)widget + USER_TAB_ITEM_INFO);
                if (info != NULL) {
                    widgetId = *(u16 *)(info + USER_TAB_ITEM_ID);
                } else {
                    widgetId = USER_TAB_INVALID_ITEM_ID;
                }
                textIdEntry = textIdTable + (widgetId << 3);
                textId = *(u8 **)(textIdEntry - WEAPON_MENU_TEXT_ID_SET_BIAS);
            } else {
                info = *(u8 **)((u8 *)widget + USER_TAB_ITEM_INFO);
                if (info != NULL) {
                    widgetId = *(u16 *)(info + USER_TAB_ITEM_ID);
                } else {
                    widgetId = USER_TAB_INVALID_ITEM_ID;
                }
                textIdEntry = textIdTable + (widgetId << 3);
                textId = *(u8 **)(textIdEntry - WEAPON_MENU_TEXT_ID_CLEAR_BIAS);
            }

            widget = *(void **)((u8 *)widget + USER_TAB_ITEM_TEXT_WIDGET);
            if (widget != NULL) {
                set_widget_text_id(widget, textId);
            }
        }
    }
}

/* Enables or disables the cheat-keyboard key-config mode on this user screen: when
 * enabled set mode 8 (cheat keyboard on); when disabled reset to mode 4 (reload) and
 * mark both the cached child menu node (MENU_NODE_CHILD) and this screen dirty
 * (MENU_NODE_DIRTY) so their chains are rebuilt. Always returns 1.
 * NOTE (same execution): no byte-for-byte twin is known. The mode-8/4 switch shares
 * the key_config_set_mode(get_ui_manager(), ...) skeleton with the key-config UI
 * handlers in main_02006D9C.c, and the child/self dirty marking is the same two-byte
 * pattern used by the other menu-node refresh handlers. */
s32 user_cheat_keyboard_screen_slot_12(void *screen, s32 enabled) {
    s32 get_ui_manager();
    M2C_UNK key_config_set_mode(s32, M2C_UNK);
    void *childNode;

    if (enabled != 0) {
        key_config_set_mode(get_ui_manager(), 8);
    } else {
        key_config_set_mode(get_ui_manager(), 4);
        childNode = M2C_FIELD(screen, void **, MENU_NODE_CHILD);
        if (childNode != NULL) {
            M2C_FIELD(childNode, s8 *, MENU_NODE_DIRTY) = 1;
        }
        M2C_FIELD(screen, s8 *, MENU_NODE_DIRTY) = 1;
    }
    return 1;
}

/* Menu-node vtable slot 03 (the node's next()/child accessor) of the
 * cheat-keyboard screen item object: return the child node stored at
 * MENU_NODE_CHILD (+60).
 * NOTE (same execution): the other menu-node slot_03 getters are the same
 * single node load, differing only in the class's child offset (e.g.
 * user_campaign_faction_select_slot_03, also +60). */
s32 user_cheat_keyboard_screen_slot_03(void *self) {
    return M2C_FIELD(self, s32 *, MENU_NODE_CHILD);
}

/* Constructs the cached weapon-menu sub-object: base-init as item class 9,
 * install its widget-binding vtable, clear the three cached widget fields and
 * initialise the header/secondary texts (clearing the secondary one).
 * NOTE (same execution): the constructor outline is shared with
 * init_item19_screen and init_user_store_concept_art_top_screen; this object
 * has two embedded texts and two extra widget fields. */
void *weapon_menu_sub_ctor(void *self) {
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK text_init(void *);
    extern M2C_UNK weapon_menu_sub_vtable;
    item_object_base_init(self, WEAPON_MENU_SUB_ITEM_CLASS, 0);
    M2C_FIELD(self, M2C_UNK **, 0) = &weapon_menu_sub_vtable;
    M2C_FIELD(self, s32 *, WEAPON_MENU_HEADER_WIDGET) = 0;
    M2C_FIELD(self, s32 *, WEAPON_MENU_SECOND_WIDGET) = 0;
    M2C_FIELD(self, s32 *, WEAPON_MENU_TEXT_WIDGET) = 0;
    text_init(self + WEAPON_MENU_SUB_TEXT);
    text_init(self + WEAPON_MENU_SECOND_TEXT);
    text_clear(self + WEAPON_MENU_SECOND_TEXT);
    return self;
}

/* Initialise the weapon menu's text from its resource path: load the string
 * into a temporary buffer, install it on the item object, then free it.
 * NOTE (same execution): user_profile_select_slot_06 and the other slot_06
 * text initialisers run the same load/install/free sequence with a different
 * path string. */
void weapon_menu_init_text(M2C_UNK self) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_weapon_menu_text_path;
    M2C_UNK text[3];

    text_load_from_string(text, &g_weapon_menu_text_path);
    item_object_install_text(self, text);
    text_free(text);
}

#pragma cplusplus on
/* Returns the weapon-menu sub-object (cached item 9), constructing it with
 * weapon_menu_sub_ctor if absent, then reconciles `parent`'s `next()` chain
 * with the sub-menu's.  NOTE: the three-level chain reconciliation below
 * executes identically to the weapon-menu factory above, get_or_create_user_store_hints_top_screen,
 * get_or_create_user_store_concept_art_top_screen and get_or_create_user_store_profile_card; only the cache index, allocation size/type
 * and constructor differ. */
extern "C" void *weapon_menu_create_sub(void *parent) {
    void *get_item_object(M2C_UNK);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *weapon_menu_sub_ctor(void *);
    M2C_UNK menu_tree_compare(void **, void *, M2C_UNK, M2C_UNK);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK g_weapon_menu_sub_alloc_tag;
    void *otherChild1, *otherChild2, *otherChild3, *newChild1, *newChild2, *newChild3, *newChild4, *subMenu;

    subMenu = get_item_object(9);
    if (!subMenu) {
        subMenu = effect_alloc(96, &g_weapon_menu_sub_alloc_tag, 36);
        if (subMenu)
            subMenu = weapon_menu_sub_ctor(subMenu);
    }
    menu_tree_compare((void **)parent, subMenu, M2C_FIELD(subMenu, u8 *, 16) == 0, 0);
    if (((VtblB486C *)subMenu)->m3()) {
        if (parent) {
            otherChild1 = ((VtblB486C *)parent)->m3();
            newChild1 = ((VtblB486C *)subMenu)->m3();
            menu_tree_compare((void **)otherChild1, newChild1, M2C_FIELD(newChild1, u8 *, 16) == 0, 0);
            if (((VtblB486C *)newChild1)->m3()) {
                if (otherChild1) {
                    otherChild2 = ((VtblB486C *)otherChild1)->m3();
                    newChild2 = ((VtblB486C *)newChild1)->m3();
                    menu_tree_compare((void **)otherChild2, newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                    if (((VtblB486C *)newChild2)->m3()) {
                        if (otherChild2) {
                            otherChild3 = ((VtblB486C *)otherChild2)->m3();
                            newChild3 = ((VtblB486C *)newChild2)->m3();
                            menu_tree_compare((void **)otherChild3, newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                            if (((VtblB486C *)newChild3)->m3()) {
                                if (otherChild3) {
                                    newChild4 = ((VtblB486C *)newChild3)->m3();
                                    menu_tree_link_tail(newChild4, ((VtblB486C *)otherChild3)->m3(), 0);
                                } else {
                                    menu_tree_link_tail(((VtblB486C *)newChild3)->m3(), 0, 0);
                                }
                            }
                        } else {
                            newChild3 = ((VtblB486C *)newChild2)->m3();
                            menu_tree_compare(0, newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                            if (((VtblB486C *)newChild3)->m3()) {
                                menu_tree_link_tail(((VtblB486C *)newChild3)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    newChild2 = ((VtblB486C *)newChild1)->m3();
                    menu_tree_compare(0, newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                    if (((VtblB486C *)newChild2)->m3()) {
                        newChild3 = ((VtblB486C *)newChild2)->m3();
                        menu_tree_compare(0, newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                        if (((VtblB486C *)newChild3)->m3()) {
                            menu_tree_link_tail(((VtblB486C *)newChild3)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            newChild1 = ((VtblB486C *)subMenu)->m3();
            menu_tree_compare(0, newChild1, M2C_FIELD(newChild1, u8 *, 16) == 0, 0);
            if (((VtblB486C *)newChild1)->m3()) {
                newChild2 = ((VtblB486C *)newChild1)->m3();
                menu_tree_compare(0, newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                if (((VtblB486C *)newChild2)->m3()) {
                    newChild3 = ((VtblB486C *)newChild2)->m3();
                    menu_tree_compare(0, newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                    if (((VtblB486C *)newChild3)->m3()) {
                        menu_tree_link_tail(((VtblB486C *)newChild3)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    return subMenu;
}
#pragma cplusplus off
/* Second widget-binding pass for the weapon menu (vtable slot 08): walk the
 * shared USER_TAB_FLAGS_OBJ descriptor list, cache the header/secondary/text
 * widgets (ids 38/39/44) on the screen, and push the embedded text into the
 * panel widget when it is non-empty. SAME EXECUTION: no byte-identical twin;
 * it repeats the descriptor-list walk of weapon_menu_bind_widgets with this
 * screen's own small widget ids. */
void weapon_menu_bind_widgets_second_pass(void *self) {
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK ui_manager_set_active_widget(void *);
    M2C_UNK set_widget_panel_text(s32, void *);
    s32 text_is_empty(void *);
    s32 textScratch[3];
    u32 index;
    u16 widgetId;
    u32 offset;
    u8 *itemFlags;
    void *itemInfo;
    void *widget;
    void *descriptorList;
    void *textBuffer;

    user_screen_type_slot_08();
    index = 0;
    if (index < *(u8 *)(*(u8 **)((u8 *)self + USER_TAB_FLAGS_OBJ) + USER_TAB_ITEM_COUNT)) {
        do {
            offset = index * 4;
            textBuffer = (u8 *)self + WEAPON_MENU_SECOND_TEXT;
            itemInfo = *(void **)((u8 *)*(void **)(*(u8 **)((u8 *)self + USER_TAB_FLAGS_OBJ) + offset + USER_TAB_ITEM_ARRAY) + USER_TAB_ITEM_INFO);
            if (itemInfo != NULL) {
                widgetId = *(u16 *)((u8 *)itemInfo + USER_TAB_ITEM_ID);
            } else {
                widgetId = USER_TAB_INVALID_ITEM_ID;
            }
            if (widgetId != USER_TAB_INVALID_ITEM_ID) {
                text_init(textScratch);
                switch (widgetId) {
                case WEAPON_MENU_BIND_HEADER_ID:
                    widget = *(void **)((u8 *)*(void **)((u8 *)self + USER_TAB_FLAGS_OBJ) + offset + USER_TAB_ITEM_ARRAY);
                    *(void **)((u8 *)self + WEAPON_MENU_HEADER_WIDGET) = widget;
                    itemFlags = *(u8 **)((u8 *)widget + USER_TAB_ITEM_INFO);
                    *itemFlags |= USER_TAB_ITEM_FORCE_FLAG;
                    break;
                case WEAPON_MENU_BIND_SECOND_ID:
                    *(void **)((u8 *)self + WEAPON_MENU_SECOND_WIDGET) = *(void **)((u8 *)*(void **)((u8 *)self + USER_TAB_FLAGS_OBJ) + offset + USER_TAB_ITEM_ARRAY);
                    break;
                case WEAPON_MENU_BIND_TEXT_ID:
                    *(void **)((u8 *)self + WEAPON_MENU_TEXT_WIDGET) = *(void **)((u8 *)*(void **)((u8 *)self + USER_TAB_FLAGS_OBJ) + offset + USER_TAB_ITEM_ARRAY);
                    if (text_is_empty(textBuffer) == 0) {
                        set_widget_panel_text(*(s32 *)((u8 *)self + WEAPON_MENU_TEXT_WIDGET), textBuffer);
                        descriptorList = *(void **)((u8 *)self + USER_TAB_FLAGS_OBJ);
                        if (descriptorList != NULL) {
                            *(u8 *)descriptorList |= USER_TAB_UI_REFRESH_BIT;
                        }
                    }
                    break;
                }
                text_free((s32)textScratch);
            }
            index++;
        } while (index < *(u8 *)(*(u8 **)((u8 *)self + USER_TAB_FLAGS_OBJ) + USER_TAB_ITEM_COUNT));
    }
    ui_manager_set_active_widget(self);
}

/* Likely name: WeaponMenu_SetTextMode
 * Resets or rebuilds the embedded text buffer depending on the mode id 3064. */
void weapon_menu_set_text_mode(s32 widget, s32 mode) {
    M2C_UNK message_text_load_id(s32);
    M2C_UNK text_clear(s32);
    /* Set the widget's embedded TextBuffer at +72: load the localised message
     * whose id is `mode` (kept live in r1 at the call, hence the one-argument
     * prototype), or flush the buffer when mode is the WEAPON_MENU_REBUILD_MODE
     * sentinel. NOTE (same execution): no byte-identical twin; other text setters
     * only load a message or only clear, never branch on this sentinel. */
    if (mode != WEAPON_MENU_REBUILD_MODE) {
        message_text_load_id(widget + WEAPON_MENU_SUB_TEXT);
        return;
    }
    text_clear(widget + WEAPON_MENU_SUB_TEXT);
}

/* Weapon-menu sub-object refresh slot: push the embedded text into the cached
 * header widget; a non-empty text shows the header and hides the secondary
 * widget, an empty text hides the header and shows the secondary one instead.
 * NOTE (same execution): no byte-identical whole-function twin;
 * user_store_hints_top_slot_12 shares the refresh guard, text push and hidden
 * flag toggle, but sets a text id on one widget instead of an object on two. */
s32 weapon_menu_sync_text(void *menu, s32 refresh) {
    M2C_UNK set_widget_text_object(void *, void *);
    s32 text_is_empty(void *);
    u8 *flags;

    if (refresh != 0 && *(void **)((u8 *)menu + WEAPON_MENU_HEADER_WIDGET) != NULL) {
        if (text_is_empty((u8 *)menu + WEAPON_MENU_SUB_TEXT) == 0) {
            set_widget_text_object(*(void **)((u8 *)menu + WEAPON_MENU_HEADER_WIDGET), (u8 *)menu + WEAPON_MENU_SUB_TEXT);
            flags = *(u8 **)(*(u8 **)((u8 *)menu + WEAPON_MENU_HEADER_WIDGET) + WEAPON_MENU_WIDGET_FLAGS);
            *flags &= ~WIDGET_FLAG_HIDDEN;
            if (*(void **)((u8 *)menu + WEAPON_MENU_SECOND_WIDGET) != NULL) {
                flags = *(u8 **)(*(u8 **)((u8 *)menu + WEAPON_MENU_SECOND_WIDGET) + WEAPON_MENU_WIDGET_FLAGS);
                *flags |= WIDGET_FLAG_HIDDEN;
            }
        } else {
            flags = *(u8 **)(*(u8 **)((u8 *)menu + WEAPON_MENU_HEADER_WIDGET) + WEAPON_MENU_WIDGET_FLAGS);
            *flags |= WIDGET_FLAG_HIDDEN;
            if (*(void **)((u8 *)menu + WEAPON_MENU_SECOND_WIDGET) != NULL) {
                flags = *(u8 **)(*(u8 **)((u8 *)menu + WEAPON_MENU_SECOND_WIDGET) + WEAPON_MENU_WIDGET_FLAGS);
                *flags &= ~WIDGET_FLAG_HIDDEN;
            }
        }
    }
    return 1;
}

/* Weapon-menu vtable slot 01 (deleting) destructor: free the two embedded text
 * objects (second-pass text at +84, header source text at +72), run the item-object
 * base cleanup, then free the menu effect itself. NOTE (same execution):
 * user_cheat_keyboard_top_screen_slot_00 runs the same two text_free calls plus
 * item_object_base_cleanup without the trailing effect_free; user_text_widget_slot_01,
 * legal_screen_destroy and user_format_dialog_slot_01 share the slot-01 deleting
 * destructor skeleton with different embedded helpers. */
s32 user_cheat_keyboard_top_screen_slot_01(s32 self) {
    M2C_UNK effect_free(s32);
    text_free(self + WEAPON_MENU_SECOND_TEXT);
    text_free(self + WEAPON_MENU_SUB_TEXT);
    item_object_base_cleanup(self);
    effect_free(self);
    return self;
}

/* Non-deleting destructor (vtable slot 00) of the weapon-menu / cheat-keyboard top
 * screen: free the two embedded text objects (second-pass text at +84, header source
 * text at +72) and run the item-object base cleanup without freeing the menu itself.
 * SAME EXECUTION: byte-identical to user_text_widget_slot_00, user_legal_slot_00 and
 * user_format_dialog_slot_00, which free embedded text and clean the base the same way;
 * user_cheat_keyboard_top_screen_slot_01 adds a trailing effect_free to this body. */
s32 user_cheat_keyboard_top_screen_slot_00(s32 self) {
    M2C_UNK item_object_base_cleanup(s32);
    M2C_UNK text_free(s32);
    text_free(self + WEAPON_MENU_SECOND_TEXT);
    text_free(self + WEAPON_MENU_SUB_TEXT);
    item_object_base_cleanup(self);
    return self;
}

/* Initialise a freshly allocated item detail-view effect: install its vtable and
 * item-action callback, clear its widget handles and state words, construct the
 * three user-list rows and link a fresh menu cursor node.
 * NOTE (same execution): no byte-for-byte twin, but the base-init + vtable-install
 * + field-clear skeleton is shared with init_item_screen, objectives_menu_node_init
 * and user_pause_menu_node_init; the exact field set differs. */
void *item_detail_view_init(void *self) {
    void *menu_create_item_node_chain(void *);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK cxx_construct_array(void *, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK *);
    extern M2C_UNK item_detail_view_vtable;
    extern M2C_UNK item_detail_view_item_action;
    extern M2C_UNK user_list_entry_init;
    extern M2C_UNK user_list_entry_destroy;

    item_object_base_init(self, ITEM_VIEW_DETAIL_SLOT, 1);
    M2C_FIELD(self, void **, ITEM_VIEW_DETAIL_VTABLE) = &item_detail_view_vtable;
    M2C_FIELD(self, s32 *, ITEM_VIEW_DETAIL_TIMER) = 0;
    M2C_FIELD(self, s32 *, ITEM_VIEW_DETAIL_TEXT) = 0;
    M2C_FIELD(self, s32 *, ITEM_VIEW_DETAIL_DIALOG) = 0;
    M2C_FIELD(self, s32 *, ITEM_VIEW_DETAIL_LIST_A) = 0;
    M2C_FIELD(self, s32 *, ITEM_VIEW_DETAIL_LIST_B) = 0;
    M2C_FIELD(self, s32 *, 92) = 0;
    M2C_FIELD(self, s32 *, 100) = 0;
    cxx_construct_array(self + ITEM_VIEW_DETAIL_ROW_ARRAY, ITEM_VIEW_DETAIL_ROWS, ITEM_VIEW_DETAIL_ROW_STRIDE,
                        &user_list_entry_init, &user_list_entry_destroy);
    M2C_FIELD(self, s16 *, ITEM_VIEW_DETAIL_STATE) = 0;
    M2C_FIELD(self, s8 *, ITEM_VIEW_DETAIL_DIRTY) = 1;
    M2C_FIELD(self, void **, ITEM_VIEW_DETAIL_CURSOR) = menu_create_item_node_chain(0);
    M2C_FIELD(self, s32 *, ITEM_VIEW_DETAIL_MENU_ENTRY) = 0;
    M2C_FIELD(self, M2C_UNK **, ITEM_VIEW_DETAIL_CALLBACK) = &item_detail_view_item_action;
    return self;
}

#pragma thumb on
/* Installs the client-lobby screen's initial UI text: wrap the
 * "UI\FE\ClientLobby.bin" path in a temporary Text, hand it to the item object as
 * a deferred text effect, then free the temporary.  NOTE (same execution):
 * byte-identical to user_profile_select_slot_06, user_cheat_keyboard_screen_slot_06,
 * user_score_screen_slot_06 and user_cheat_keyboard_top_screen_slot_06. */
void user_client_lobby_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free();
    extern M2C_UNK s_client_lobby_ui_path;
    M2C_UNK text[3];

    text_load_from_string(text, &s_client_lobby_ui_path);
    item_object_install_text(itemObject, text);
    text_free(text);
}

/* Item detail-view's non-deleting destructor (slot 0 of item_detail_view_vtable):
 * reinstall the detail-view vtable, release the menu-entry handle, clear the
 * cached widget handles, deep-free the two owned user lists, destroy the three
 * embedded list rows and reset the shared item-screen base.  NOTE (same
 * execution): identical to item_detail_view_destroy (slot 1) without its
 * trailing effect_free. */
void *item_detail_view_dtor(void *self) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK item_detail_view_clear_widgets(void *);
    M2C_UNK user_list_clear_deep();
    M2C_UNK cxx_destroy_array(void *, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK item_detail_view_vtable;
    extern M2C_UNK user_list_entry_destroy;
    M2C_FIELD(self, M2C_UNK **, ITEM_VIEW_DETAIL_VTABLE) = &item_detail_view_vtable;
    ref_handle_mark_release(self + ITEM_VIEW_DETAIL_MENU_ENTRY);
    M2C_FIELD(self, s32 *, ITEM_VIEW_DETAIL_MENU_ENTRY) = 0;
    item_detail_view_clear_widgets(self);
    if (M2C_FIELD(self, s32 *, ITEM_VIEW_DETAIL_LIST_B) != 0) {
        user_list_clear_deep();
    }
    if (M2C_FIELD(self, s32 *, ITEM_VIEW_DETAIL_LIST_A) != 0) {
        user_list_clear_deep();
    }
    cxx_destroy_array(self + ITEM_VIEW_DETAIL_ROW_ARRAY, ITEM_VIEW_DETAIL_ROWS, ITEM_VIEW_DETAIL_ROW_STRIDE, &user_list_entry_destroy);
    item_screen_base_cleanup(self);
    return self;
}

/* Item detail-view deleting destructor: reinstall the detail-view vtable, release
 * the menu-entry handle, clear the cached widget handles, deep-free the two owned
 * user lists, destroy the three embedded list rows, reset the shared item-screen
 * base and return the effect block to the arena.
 * NOTE (same execution): item_detail_view_dtor runs this exact teardown
 * without the trailing effect_free. */
void *item_detail_view_destroy(void *self) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK effect_free(s32);
    M2C_UNK item_detail_view_clear_widgets(void *);
    M2C_UNK item_object_base_cleanup(s32);
    M2C_UNK user_list_clear_deep();
    M2C_UNK cxx_destroy_array(void *, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK item_detail_view_vtable;
    extern M2C_UNK user_list_entry_destroy;
    M2C_FIELD(self, M2C_UNK **, ITEM_VIEW_DETAIL_VTABLE) = &item_detail_view_vtable;
    ref_handle_mark_release(self + ITEM_VIEW_DETAIL_MENU_ENTRY);
    M2C_FIELD(self, s32 *, ITEM_VIEW_DETAIL_MENU_ENTRY) = 0;
    item_detail_view_clear_widgets(self);
    if (M2C_FIELD(self, s32 *, ITEM_VIEW_DETAIL_LIST_B) != 0) {
        user_list_clear_deep();
    }
    if (M2C_FIELD(self, s32 *, ITEM_VIEW_DETAIL_LIST_A) != 0) {
        user_list_clear_deep();
    }
    cxx_destroy_array(self + ITEM_VIEW_DETAIL_ROW_ARRAY, ITEM_VIEW_DETAIL_ROWS, ITEM_VIEW_DETAIL_ROW_STRIDE, &user_list_entry_destroy);
    item_screen_base_cleanup((s32)self);
    effect_free((s32)self);
    return self;
}
