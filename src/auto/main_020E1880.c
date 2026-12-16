/* 18 functions from 0x020E1880 to 0x020E2408 (main), found by ds-decomp. */
#include "common.h"
extern void *g_item_objects[];
void menu_tree_set_selected_child(void *, unsigned int);

#pragma cplusplus on
struct VtblAeca4 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
struct SubE1df0 {
    u8 b0 : 1;
};
struct VtblE1df0 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
    virtual s32 m4(); /* 0 = idle; gates activation and refresh */
    virtual void m5();
    virtual void m6(); /* slot 6: entered the active state from the initial state */
    virtual void m7(); /* slot 7: refresh a deactivated node before activating it */
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11(); /* slot 11: activation vetoed while a deactivated node is busy */
    virtual s32 m12(s32);
};
#pragma cplusplus off

#pragma thumb on
#pragma thumb on
#pragma thumb on
/* Same execution as the original: initializes/refreshes child screen slots from a descriptor list.
 * The only remaining diff under MWCC DS/2.0/sp2p2 is a stack-slot swap between the base pointer (sp10)
 * and the volatile skip flag (sp8); every instruction, call and literal is otherwise byte-exact. */
void user_screen_type_slot_08(void *arg0, u8 *arg1) {
    s32 func_0204c6e4(M2C_UNK, M2C_UNK *, s32);
    s32 sprite_effect_init_from_slot(s32, void *);
    s32 user_sliding_sprite_widget_init(s32, void *);
    s32 init_user_button_widget_alt(s32, void *);
    s32 init_user_radio_button_widget(s32, void *);
    s32 init_user_palette_button_widget(s32, void *);
    s32 user_background_widget_init(s32, void *);
    s32 user_text_widget_init(s32, void *);
    s32 user_list_widget_construct(s32, void *);
    s32 func_020e7b50(s32, void *);
    s32 init_user_combo_widget(s32, void *);
    s32 node_pool_take(s32, void *, s32, s32);
    extern s32 g_user_widget_node_pool, data_0215826c, data_02158268;
    extern M2C_UNK data_0214f3dc;
    extern s32 g_selected_language;
    volatile s32 sp8;
    s32 spC;
    void *sp10;
    s32 sp4;
    s32 sp0;
    s32 temp_r1_3;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r1;
    u16 temp_r3;
    u16 var_r2;
    u8 *temp_r0_2;
    u8 *temp_r2_2;
    u8 temp_r0;
    u8 temp_r1;
    u8 temp_r1_2;
    s32 var_r6;
    s32 var_r7;
    void **temp_r0_3;
    void *temp_r2;
    void *temp_r3_2;
    void *temp_r5;

    if (arg1 == NULL) {
        M2C_FIELD(arg0, s32 *, 20) = 0;
        return;
    }
    M2C_FIELD(arg0, u8 **, 28) = arg1;
    temp_r0 = M2C_FIELD(arg1, u8 *, 3);
    if ((u32) temp_r0 < 98U) {
        g_item_objects[temp_r0] = arg0;
    }
    temp_r0_2 = M2C_FIELD(arg0, u8 **, 28);
    var_r7 = 0;
    temp_r1 = M2C_FIELD(temp_r0_2, u8 *, 2);
    sp10 = temp_r0_2 + 12 + (temp_r1 * 4);
    spC = 0;
    if ((s32) temp_r1 <= 0) {

    } else {
        sp4 = 0;
loop_7:
        var_r6 = var_r7;
        temp_r5 = sp10 + M2C_FIELD((M2C_FIELD(arg0, u8 **, 28) + sp4), s32 *, 12);
        sp8 = 0;
        temp_r3 = M2C_FIELD(temp_r5, volatile u16 *, 18);
        if ((temp_r3 == 0) || (g_selected_language == 0) || ((1 << (g_selected_language - 1)) & temp_r3)) {
            temp_r1_2 = M2C_FIELD(temp_r5, u8 *, 1);
            if (temp_r1_2 != var_r7) {
                if (temp_r3 != 0) {
                    var_r6 = temp_r1_2;
                    temp_r1_3 = temp_r1_2 * 4;
                    temp_r0_3 = M2C_FIELD((M2C_FIELD(arg0, u8 **, 28) + temp_r1_3), void ***, 12);
                    sp0 = temp_r1_3;
                    if (temp_r0_3 != NULL) {
                        if (temp_r0_3 != NULL) {
                            M2C_FIELD(*temp_r0_3, void (**)(void *), 4)(temp_r0_3);
                        }
                        M2C_FIELD((M2C_FIELD(arg0, u8 **, 28) + sp0), s32 *, 12) = 0;
                    }
                } else {
                    var_r6 = temp_r1_2;
                    if (M2C_FIELD((M2C_FIELD(arg0, u8 **, 28) + (temp_r1_2 * 4)), s32 *, 12) != 0) {
                        sp8 = 1;
                    }
                }
            } else {
                var_r7 += 1;
            }
        } else {
            sp8 = 1;
            if (M2C_FIELD(temp_r5, u8 *, 1) == var_r7) {
                M2C_FIELD((M2C_FIELD(arg0, u8 **, 28) + (var_r7 * 4)), s32 *, 12) = 0;
                var_r7 += 1;
            }
        }
        if (sp8 != 0) {

        } else {
            switch (((u32) M2C_FIELD(temp_r5, u8 *, 0) << 24) >> 28) {
            case 5:
                var_r0 = func_0204c6e4(132, &data_0214f3dc, 1171);
                if (var_r0 != 0) var_r0 = sprite_effect_init_from_slot(var_r0, temp_r5);
                M2C_FIELD((M2C_FIELD(arg0, u8 **, 28) + (var_r6 * 4)), s32 *, 12) = var_r0;
                break;
            case 6:
                var_r0 = func_0204c6e4(104, &data_0214f3dc, 1174);
                if (var_r0 != 0) var_r0 = user_sliding_sprite_widget_init(var_r0, temp_r5);
                M2C_FIELD((M2C_FIELD(arg0, u8 **, 28) + (var_r6 * 4)), s32 *, 12) = var_r0;
                break;
            case 1:
                var_r0 = node_pool_take(144, &data_0214f3dc, 1177, g_user_widget_node_pool);
                if (var_r0 != 0) var_r0 = init_user_button_widget_alt(var_r0, temp_r5);
                M2C_FIELD((M2C_FIELD(arg0, u8 **, 28) + (var_r6 * 4)), s32 *, 12) = var_r0;
                break;
            case 9:
                var_r0 = node_pool_take(148, &data_0214f3dc, 1180, data_0215826c);
                if (var_r0 != 0) var_r0 = init_user_radio_button_widget(var_r0, temp_r5);
                M2C_FIELD((M2C_FIELD(arg0, u8 **, 28) + (var_r6 * 4)), s32 *, 12) = var_r0;
                break;
            case 4:
                var_r0 = node_pool_take(148, &data_0214f3dc, 1183, data_02158268);
                if (var_r0 != 0) var_r0 = init_user_palette_button_widget(var_r0, temp_r5);
                M2C_FIELD((M2C_FIELD(arg0, u8 **, 28) + (var_r6 * 4)), s32 *, 12) = var_r0;
                break;
            case 12:
                var_r0 = func_0204c6e4(32, &data_0214f3dc, 1186);
                if (var_r0 != 0) var_r0 = user_background_widget_init(var_r0, temp_r5);
                M2C_FIELD((M2C_FIELD(arg0, u8 **, 28) + (var_r6 * 4)), s32 *, 12) = var_r0;
                var_r0 = M2C_FIELD((M2C_FIELD(arg0, u8 **, 28) + (var_r6 * 4)), volatile s32 *, 12);
                if (M2C_FIELD(M2C_FIELD((void *)var_r0, void **, 4), u8 *, 24)) M2C_FIELD(arg0, s32 *, 44) = var_r0; else M2C_FIELD(arg0, s32 *, 40) = var_r0;
                break;
            case 11:
                var_r0 = func_0204c6e4(96, &data_0214f3dc, 1193);
                if (var_r0 != 0) var_r0 = user_text_widget_init(var_r0, temp_r5);
                M2C_FIELD((M2C_FIELD(arg0, u8 **, 28) + (var_r6 * 4)), s32 *, 12) = var_r0;
                break;
            case 13:
                var_r0 = func_0204c6e4(88, &data_0214f3dc, 1196);
                if (var_r0 != 0) var_r0 = user_list_widget_construct(var_r0, temp_r5);
                M2C_FIELD((M2C_FIELD(arg0, u8 **, 28) + (var_r6 * 4)), s32 *, 12) = var_r0;
                break;
            case 8:
                var_r0 = func_0204c6e4(92, &data_0214f3dc, 1199);
                if (var_r0 != 0) var_r0 = func_020e7b50(var_r0, temp_r5);
                M2C_FIELD((M2C_FIELD(arg0, u8 **, 28) + (var_r6 * 4)), s32 *, 12) = var_r0;
                break;
            case 3:
                var_r0 = func_0204c6e4(36, &data_0214f3dc, 1202);
                if (var_r0 != 0) var_r0 = init_user_combo_widget(var_r0, temp_r5);
                M2C_FIELD((M2C_FIELD(arg0, u8 **, 28) + (var_r6 * 4)), s32 *, 12) = var_r0;
                break;
            default:
                M2C_FIELD((M2C_FIELD(arg0, u8 **, 28) + (var_r6 * 4)), s32 *, 12) = 0;
                break;
            }
        }
        sp4 += 4;
        spC += 1;
        if (spC < (s32) M2C_FIELD(M2C_FIELD(arg0, u8 **, 28), u8 *, 2)) {
            goto loop_7;
        }
    }
    M2C_FIELD(M2C_FIELD(arg0, u8 **, 28), u8 *, 2) = var_r7;
    var_r0_2 = 0;
    M2C_FIELD(arg0, void **, 48) = NULL;
    if ((s32) M2C_FIELD(M2C_FIELD(arg0, u8 **, 28), u8 *, 2) > 0) {
        var_r1 = 0;
        do {
            temp_r3_2 = M2C_FIELD((M2C_FIELD(arg0, u8 **, 28) + var_r1), void **, 12);
            if (temp_r3_2 != NULL) {
                temp_r2 = M2C_FIELD(temp_r3_2, void **, 4);
                if (temp_r2 != NULL) {
                    var_r2 = M2C_FIELD(temp_r2, u16 *, 2);
                } else {
                    var_r2 = 65535;
                }
                if (var_r2 == 13) {
                    M2C_FIELD(arg0, void **, 48) = temp_r3_2;
                }
            }
            var_r0_2 += 1;
            var_r1 += 4;
        } while (var_r0_2 < (s32) M2C_FIELD(M2C_FIELD(arg0, u8 **, 28), u8 *, 2));
    }
    M2C_FIELD(M2C_FIELD(arg0, u8 **, 28), u8 *, 0) |= 8;
    temp_r2_2 = M2C_FIELD(arg0, u8 **, 28);
    M2C_FIELD(temp_r2_2, u8 *, 0) |= 32;
    if (M2C_FIELD(M2C_FIELD(arg0, u8 **, 28), u8 *, 4) != 255) {
        menu_tree_set_selected_child(arg0, M2C_FIELD(M2C_FIELD(arg0, u8 **, 28), u8 *, 4));
    }
    M2C_FIELD(arg0, s32 *, 20) = 3;
}

/* Shared user-screen vtable slot 11 / deactivation hook: drop the deferred-refresh tree,
 * put the node in the DEACTIVATED state, clear its activation progress, raise the
 * deactivated bit on the shared state object and, when an activation request is parked,
 * forward it to menu_tree_node_activate. NOTE (same execution): this handler is the
 * trailing call of user_skirmish_setup_top_screen_slot_11, user_world_view_screen_slot_11,
 * user_splash_screen_slot_11 and user_world_view_top_screen_slot_11; no byte-identical twin. */
void user_screen_slot_11_deactivate(void *node) {
    s32 menu_tree_node_activate(void *, u8);
    u8 *stateFlags;

    *(int *)((char *)node + ITEM_OBJECT_REFRESH_TREE) = 0;
    *(int *)((char *)node + MENU_NODE_STATE_WORD) = MENU_NODE_STATE_VAL_DEACTIVATED;
    *(char *)((char *)node + MENU_NODE_STATE_ACTIVE) = 0;
    stateFlags = *(u8 **)((char *)node + MENU_NODE_STATE_FLAGS);
    *stateFlags = *stateFlags | MENU_NODE_STATE_DEACTIVATED;
    if (*(u8 *)((char *)node + MENU_NODE_STATE_A) != 0) {
        menu_tree_node_activate(node, *(u8 *)((char *)node + MENU_NODE_STATE_B));
    }
}

void user_screen_deactivate_callback(void *screen) {
    void (**vtable)(void *) = (void (**)(void *))M2C_FIELD(screen, void **, USER_SCREEN_SLOT_VTABLE);

    /* Deferred callback armed by the user-screen slot_07 hook: run the screen's
     * slot-11 deactivation handler so the screen tears down once its deferred
     * effects finish.
     * NOTE (same execution): user_job_action_bind_unit_and_commit reaches its
     * commit slot through the same object-vtable indirection (with an extra field
     * write first); no byte-identical whole-function twin is known. */
    vtable[USER_SCREEN_DEACTIVATE_SLOT](screen);
}

#pragma thumb on
/* Default callback installed by show_message_dialog when the caller supplies none:
 * rebuild the item-menu chain owned by the dialog, switch to video mode 4, request
 * HUD graphic 0, revalidate every settings slot, refresh HUD unit icons and restore
 * the previous video mode. The standalone get_hud_context() before the icon refresh
 * is kept because the original emits it (its return value stays live in r0).
 * NOTE (same execution): main_menu_message_dialog_callback runs the same rebuild / video-mode / HUD tail
 * but omits settings_validate_all_slots. */
void message_dialog_default_callback(void *itemView, void *dialogScreen) {
    void set_video_mode(int mode);
    void reset_video_mode(void);
    void settings_validate_all_slots(void);
    void *get_hud_context(void);
    void hud_request_graphic(void *hud, int graphicId);
    void hud_refresh_unit_icons(void);
    void item_menu_rebuild_chain(void *menu);

    item_menu_rebuild_chain(*(void **)((char *)dialogScreen + DIALOG_OWNER));
    set_video_mode(4);
    hud_request_graphic(get_hud_context(), 0);
    settings_validate_all_slots();
    get_hud_context();
    hud_refresh_unit_icons();
    reset_video_mode();
}

/* Clear a menu node's pending-activation byte (MENU_NODE_STATE_A) and then put the
 * node into the ACTIVE state through ui_widget_set_state.
 * NOTE (same execution): menu_tree_node_activate also clears MENU_NODE_STATE_A on
 * its immediate-activation path; this wrapper does the same clear before forcing
 * the state word to ACTIVE, as used when the world-view objectives menu is built. */
void menu_node_clear_pending_and_activate(void *node) {
    M2C_UNK ui_widget_set_state(void *, M2C_UNK);
    M2C_FIELD(node, s8 *, MENU_NODE_STATE_A) = 0;
    ui_widget_set_state(node, MENU_NODE_STATE_VAL_ACTIVE);
}

/* Refreshes a user-menu screen: walks the child-widget list at +28, lets each
 * eligible child repaint through vtbl[3], shows any queued message on the +40/+44
 * widgets, then clears the tree's bit-5 forward-update flag.  This is the shared
 * tail of every user_*_slot_09 screen hook (same execution in
 * user_main_menu_slot_09, skirmish_setup_on_selection_changed, user_store_*_slot_09, ...);
 * those hooks only add screen-specific work before calling it. */
void user_achievements_top_screen_slot_09(void *screen) {
    s32 entity_is_flagged(void);
    s32 widget_list_entry_flag2_set(void *);
    void show_message_window(void *, void *);
    extern MenuTreeTransferNodes g_menu_tree_transfer_nodes;

    char *list = *(char **)((char *)screen + UI_SCREEN_ELEMENT_LIST);
    s32 i = 0;
    if ((s32)*(u8 *)(list + UI_LIST_COUNT) > 0) {
        s32 byteOffset = 0;
        do {
            /* entity_is_flagged() takes no explicit argument: the child pointer is
             * still live in r0 from the NULL test, which is the flag it inspects. */
            if (*(void **)(list + byteOffset + UI_LIST_ELEMENT_PTR) != NULL && entity_is_flagged() == 0 && widget_list_entry_flag2_set(*(void **)(*(char **)((char *)screen + UI_SCREEN_ELEMENT_LIST) + byteOffset + UI_LIST_ELEMENT_PTR)) == 0) {
                list = *(char **)((char *)screen + UI_SCREEN_ELEMENT_LIST);
                ((void (*)(void *, u32, void *))(*(void (***)(void *, u32, void *))*(void **)(list + byteOffset + UI_LIST_ELEMENT_PTR))[3])(
                    *(void **)(list + byteOffset + UI_LIST_ELEMENT_PTR),
                    ((u32)*(u8 *)list << 26) >> 31,
                    screen
                );
            }
            list = *(char **)((char *)screen + UI_SCREEN_ELEMENT_LIST);
            i++;
            byteOffset += 4;
        } while (i < *(u8 *)(list + UI_LIST_COUNT));
    }

    /* Queued messages on the primary (+40) and secondary (+44) widgets: a widget
     * with its dirty bit set asks for its message, unless this screen is a source
     * of an in-flight menu focus transfer. */
    {
        void *primaryMsg = *(void **)((char *)screen + 40);
        if (primaryMsg != NULL) {
            u8 *flags = *(u8 **)((char *)primaryMsg + 4);
            if ((((u32)*flags << 29) >> 31) != 0 && g_menu_tree_transfer_nodes.srcPrimary != screen && g_menu_tree_transfer_nodes.srcSecondary != screen) {
                show_message_window(primaryMsg, screen);
                primaryMsg = *(void **)((char *)screen + 40);
                flags = *(u8 **)((char *)primaryMsg + 4);
                *flags &= ~WIDGET_FLAG_DIRTY;
            }
        }
    }

    {
        void *secondaryMsg = *(void **)((char *)screen + 44);
        if (secondaryMsg != NULL) {
            u8 *flags = *(u8 **)((char *)secondaryMsg + 4);
            if ((((u32)*flags << 29) >> 31) != 0 && g_menu_tree_transfer_nodes.srcPrimary != screen && g_menu_tree_transfer_nodes.srcSecondary != screen) {
                show_message_window(secondaryMsg, screen);
                secondaryMsg = *(void **)((char *)screen + 44);
                flags = *(u8 **)((char *)secondaryMsg + 4);
                *flags &= ~WIDGET_FLAG_DIRTY;
            }
        }
    }

    *(u8 *)*(char **)((char *)screen + UI_SCREEN_ELEMENT_LIST) &= ~32;
}

/* On splash-screen teardown, put the DISPCNT BG-mode field saved by
 * splash_save_dispcnt back into the selected 2D engine: clear bits 8-12 of
 * DISPCNT and OR the cached field back in. NOTE (same execution): no
 * byte-identical twin; this save/restore DISPCNT lifecycle is shared with the
 * other top-screen slot_12 hooks (user_splash_screen_slot_12,
 * user_world_view_top_screen_slot_12 and the campaign-briefing/pause/
 * skirmish-setup/movie counterparts); splash_save_dispcnt is the inverse half. */
void splash_restore_dispcnt(void *screen) {
    u32 clearMask = DISPCNT_BG_MODE_CLEAR_MASK;
    u32 keptBits, savedModeBits;
    if (M2C_FIELD(screen, u8 *, SPLASH_DISPCNT_MAIN_FLAG)) {
        keptBits = *(volatile u32 *)REG_DISPCNT_MAIN & clearMask;
        savedModeBits = M2C_FIELD(screen, volatile u32 *, SPLASH_SAVED_BG_MODE_FIELD);
        *(volatile u32 *)REG_DISPCNT_MAIN = keptBits | (savedModeBits << DISPCNT_BG_MODE_SHIFT);
        return;
    }
    savedModeBits = M2C_FIELD(screen, u32 *, SPLASH_SAVED_BG_MODE_FIELD) << DISPCNT_BG_MODE_SHIFT;
    keptBits = *(volatile u32 *)REG_DISPCNT_SUB & clearMask;
    *(volatile u32 *)REG_DISPCNT_SUB = savedModeBits | keptBits;
}

/* On splash-screen setup, cache the DISPCNT BG-mode field (bits 8-12) of the
 * selected 2D engine into the screen node, shifted down into bits 0-4; the
 * flag byte at +16 selects the main engine (nonzero) or the sub engine (zero).
 * NOTE (same execution): no byte-identical twin; this half is the inverse of
 * splash_restore_dispcnt and shares its save/restore DISPCNT lifecycle with
 * the other top-screen slot_12 hooks. */
void splash_save_dispcnt(void *screen) {
    if (M2C_FIELD(screen, u8 *, SPLASH_DISPCNT_MAIN_FLAG) != 0) {
        M2C_FIELD(screen, u32 *, SPLASH_SAVED_BG_MODE_FIELD) = (u32) ((u32) (DISPCNT_BG_MODE_MASK & *(s32 *)REG_DISPCNT_MAIN) >> DISPCNT_BG_MODE_SHIFT);
        return;
    }
    M2C_FIELD(screen, u32 *, SPLASH_SAVED_BG_MODE_FIELD) = (u32) ((u32) (DISPCNT_BG_MODE_MASK & *(s32 *)REG_DISPCNT_SUB) >> DISPCNT_BG_MODE_SHIFT);
}

void menu_tree_set_selected_child(void *menuTree, u32 childIndex) {
    void *menu_tree_get_selected_child(void *);
    void set_widget_text_id(s32, u32);
    extern void *g_current_menu_node;

    /* Mark the current child dirty, switch the tree to childIndex (clamped to the
     * element-list length), mark the new child dirty and, when the screen has an
     * info widget, copy the selected child's descriptor text id into it. NOTE
     * (same execution): the two dirty-mark blocks are identical to each other
     * and to the descriptor-dirty idiom in item_slot_list_refresh; the function
     * as a whole has no byte-identical twin. */
    void *child = menu_tree_get_selected_child(menuTree);
    if (child != NULL && g_current_menu_node == menuTree) {
        u8 *flags = *(u8 **)((char *)child + UI_ELEMENT_DESC_PTR);
        if (flags != NULL) {
            *flags |= WIDGET_FLAG_DIRTY;
        }
    }

    {
        char *list = *(char **)((char *)menuTree + UI_SCREEN_ELEMENT_LIST);
        if (list != NULL) {
            if (childIndex < *(u8 *)(list + UI_LIST_COUNT)) {
                list[MENU_TREE_SELECTED_CHILD] = childIndex;
                child = menu_tree_get_selected_child(menuTree);
                if (g_current_menu_node == menuTree) {
                    u8 *flags = *(u8 **)((char *)child + UI_ELEMENT_DESC_PTR);
                    if (flags != NULL) {
                        *flags |= WIDGET_FLAG_DIRTY;
                    }
                }
                {
                    s32 infoWidget = *(s32 *)((char *)menuTree + MENU_TREE_INFO_WIDGET);
                    if (infoWidget != 0) {
                        void *desc = *(void **)((char *)child + UI_ELEMENT_DESC_PTR);
                        u32 textId = TEXT_ID_NONE;
                        u32 kind = (desc != NULL) ? (((u32)*(u8 *)desc << 24) >> 28) : UI_WIDGET_KIND_NONE;
                        switch (kind) {
                        case UI_WIDGET_KIND_ACTION:
                            textId = *(u16 *)((char *)*(void * volatile *)((char *)child + UI_ELEMENT_DESC_PTR) + UI_DESC_TEXT_ID);
                            break;
                        case UI_WIDGET_KIND_COMBO:
                            textId = *(u16 *)((char *)*(void * volatile *)((char *)child + UI_ELEMENT_DESC_PTR) + UI_DESC_TEXT_ID);
                            break;
                        }
                        set_widget_text_id(infoWidget, textId);
                        return;
                    }
                }
                return;
            }
            list[MENU_TREE_SELECTED_CHILD] = *(u8 *)(list + UI_LIST_COUNT);
        }
    }
}

#pragma cplusplus on
extern "C" s32 ui_widget_set_state(void *widget, s32 newState) {
    s32 state = *(s32 *)((char *)widget + MENU_NODE_STATE_WORD);
    /* Move a menu node to newState: from INITIAL to ACTIVE fires slot 6 and marks
     * the widget initialized; from DEACTIVATED it refreshes (slot 7) when idle,
     * else slot 11 vetoes and the node stays deactivated. SAME EXECUTION: no
     * byte-identical whole-function twin is known. */
    if (newState != state) {
        if (newState == MENU_NODE_STATE_VAL_ACTIVE) {
            if (state != MENU_NODE_STATE_VAL_DEACTIVATED) {
                if (state == MENU_NODE_STATE_VAL_INITIAL) {
                    ((VtblE1df0 *)widget)->m6();
                }
                *(u8 *)((char *)widget + UI_WIDGET_INITIALIZED) = 1;
                return 1;
            }
            if (((VtblE1df0 *)widget)->m4() == 0) {
                ((VtblE1df0 *)widget)->m7();
                goto end;
            }
            ((VtblE1df0 *)widget)->m11();
            *(s32 *)((char *)widget + MENU_NODE_STATE_WORD) = MENU_NODE_STATE_VAL_DEACTIVATED;
            return MENU_NODE_STATE_VAL_DEACTIVATED;
        }
end:
        *(s32 *)((char *)widget + MENU_NODE_STATE_WORD) = newState;
    }
}
/* Activates a menu-tree node: defers with the request parked in its state bytes when it
 * has no flags object or is still idle/busy, otherwise marks it busy and hands it to
 * ui_manager_set_active_widget. NOTE (same execution): no byte-identical twin. */
extern "C" s32 menu_tree_node_activate(void *node, u8 activateArg) {
    void ui_manager_set_active_widget(void *);

    if (*(void **)((char *)node + MENU_NODE_STATE_FLAGS) != NULL) {
        if (((VtblE1df0 *)node)->m4() == 0) {
            if (*(s32 *)((char *)node + MENU_NODE_STATE_WORD) != 2) {
                ((VtblE1df0 *)node)->m7();
            }
            *(u8 *)((char *)node + MENU_NODE_STATE_A) = 1;
            *(u8 *)((char *)node + MENU_NODE_STATE_B) = activateArg;
            return 0;
        }

        if (((SubE1df0 *)*(void **)((char *)node + MENU_NODE_STATE_FLAGS))->b0 == 0 && ((VtblE1df0 *)node)->m12(1) == 0) {
            return 0;
        }

        ((SubE1df0 *)*(void **)((char *)node + MENU_NODE_STATE_FLAGS))->b0 = 1;
        *(u8 *)((char *)node + MENU_NODE_STATE_ACTIVE) = 0;
        *(u8 *)((char *)node + MENU_NODE_STATE_A) = 0;
        if (*(u8 *)((char *)node + MENU_NODE_STATE_B) != 0 || activateArg != 0) {
            ui_manager_set_active_widget(node);
        }
        *(u8 *)((char *)node + MENU_NODE_STATE_B) = 0;
    } else {
        *(u8 *)((char *)node + MENU_NODE_STATE_ACTIVE) = 1;
        *(u8 *)((char *)node + MENU_NODE_STATE_A) = 1;
        *(u8 *)((char *)node + MENU_NODE_STATE_B) = activateArg;
    }
    return 1;
}
#pragma cplusplus off
/* Shows a one-button notice dialog owned by ownerScreen: loads message 380 into
 * a scratch text, adds the OK choice, installs callback (or the default
 * item-menu / HUD refresh hook) and runs it. NOTE (same execution): the dialog
 * setup, run and text-free tail is shared with show_default_bg_dialog and the
 * other dialog builders; only the message id, choices and trailing bookkeeping differ. */
s32 show_message_dialog(M2C_UNK ownerScreen, M2C_UNK *callback) {
    M2C_UNK message_text_load_id(M2C_UNK *, s32);
    M2C_UNK dialog_init(M2C_UNK *, M2C_UNK, s32);
    M2C_UNK dialog_add_choice(M2C_UNK *, s32, M2C_UNK, M2C_UNK);
    M2C_UNK dialog_set_callback(M2C_UNK *, void *);
    s32 get_or_create_dialog_screen(M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);

    u8 dialogStorage[72];
    s32 result;

    dialog_init((M2C_UNK *)dialogStorage, ownerScreen, DIALOG_MSG_NONE);
    *(u16 *)&dialogStorage[24] = DIALOG_MSG_NONE;
    message_text_load_id((M2C_UNK *)&dialogStorage[44], MESSAGE_DIALOG_MSG_ID);
    dialog_add_choice((M2C_UNK *)dialogStorage, DIALOG_CHOICE_OK, 1, 1);
    if (callback != NULL) {
        dialog_set_callback((M2C_UNK *)dialogStorage, callback);
    } else {
        dialog_set_callback((M2C_UNK *)dialogStorage, (void *)message_dialog_default_callback);
    }
    result = get_or_create_dialog_screen((M2C_UNK *)dialogStorage);
    text_free((M2C_UNK *)&dialogStorage[60]);
    text_free((M2C_UNK *)&dialogStorage[44]);
    return result;
}

/* Shows a modal dialog owned by ownerScreen with the fixed
 * "UI/AllInOne/DefaultBG" background and a preloaded message, then locks menu
 * transfers, refreshes HUD sounds and restarts the secondary UI timer.
 * NOTE (same execution): the dialog set-up and background-path tail is shared
 * verbatim with item_detail_view_action's CONFIRM case and the user-store
 * buy-item dialogs; only the message source and trailing bookkeeping differ. */
s32 show_default_bg_dialog(M2C_UNK ownerScreen) {
    M2C_UNK brightness_fade_to_black_init(M2C_UNK *, M2C_UNK);
    M2C_UNK message_text_load_id(M2C_UNK *, s32);
    M2C_UNK dialog_init(M2C_UNK *, M2C_UNK, s32);
    M2C_UNK get_or_create_dialog_screen(M2C_UNK *);
    M2C_UNK menu_tree_transfer_clear_primary();
    M2C_UNK menu_tree_transfer_clear_secondary();
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    M2C_UNK text_concat(M2C_UNK *, M2C_UNK *, M2C_UNK *);
    M2C_UNK text_append(M2C_UNK *, M2C_UNK *);
    M2C_UNK msg_ui_refresh();
    extern M2C_UNK g_default_bg_prefix;
    extern M2C_UNK g_default_bg_archive;
    extern M2C_UNK g_default_bg_suffix;
    extern M2C_UNK data_021510e8;
    extern s8 g_menu_tree_transfer_lock;
    M2C_UNK fullBgPath[3];
    M2C_UNK messageText[4];
    M2C_UNK dialog[11];
    M2C_UNK bgPrefix[3];
    M2C_UNK bgArchive[3];
    M2C_UNK bgHead[3];
    M2C_UNK bgSuffix[3];
    M2C_UNK bgPath[3];

    msg_ui_refresh();
    menu_tree_transfer_clear_secondary();
    menu_tree_transfer_clear_primary();
    dialog_init(dialog, ownerScreen, DIALOG_MSG_NONE);
    M2C_FIELD(dialog, u16 *, 24) = DIALOG_MSG_NONE;
    message_text_load_id(messageText, DEFAULT_BG_DIALOG_MSG_ID);
    text_load_from_string(bgPrefix, &g_default_bg_prefix);
    text_load_from_string(bgArchive, &g_default_bg_archive);
    text_concat(bgHead, bgPrefix, bgArchive);
    text_load_from_string(bgSuffix, &g_default_bg_suffix);
    text_concat(bgPath, bgHead, bgSuffix);
    text_append(fullBgPath, bgPath);
    text_free(bgPath);
    text_free(bgSuffix);
    text_free(bgHead);
    text_free(bgArchive);
    text_free(bgPrefix);
    get_or_create_dialog_screen(dialog);
    g_menu_tree_transfer_lock = 1;
    hud_request_graphic(get_hud_context(), 0);
    brightness_fade_to_black_init(&data_021510e8, 4);
    text_free(fullBgPath);
    text_free(messageText);
    return 1;
}

#pragma cplusplus on
/*
 * menu_tree_compare_item
 * Emits comparison events (menu_tree_compare) while walking the three-level
 * menu-node tree of the given item against g_current_menu_node and the
 * focused node returned by get_focused_widget; the walk follows vtable slot m3.
 * This is the unrolled entry point: it has the same execution as the recursive
 * menu_tree_link_reverse and its sibling menu_tree_link_tail.
 */
extern "C" void menu_tree_compare_item(void *item) {
    void menu_tree_link_reverse(void *, void *, s32);
    void menu_tree_compare(void *, void *, s32, s32);
    void *get_focused_widget(void);
    extern void *g_current_menu_node;

    void *focusNode;
    void *itemNode;
    s32 notCollapsed;

    itemNode = item;
    notCollapsed = (*(u8 *)((char *)*(void * volatile *)&g_current_menu_node + 16) == 0) ? 1 : 0;
    menu_tree_compare(g_current_menu_node, itemNode, notCollapsed, 1);
    focusNode = get_focused_widget();
    if (focusNode != NULL) {
        if (itemNode != NULL) {
            itemNode = ((VtblAeca4 *)itemNode)->m3();
            notCollapsed = (*(u8 *)((char *)focusNode + 16) == 0) ? 1 : 0;
            menu_tree_compare(focusNode, itemNode, notCollapsed, 1);
            if (((VtblAeca4 *)focusNode)->m3() == NULL) return;

            if (itemNode != NULL) {
                itemNode = ((VtblAeca4 *)itemNode)->m3();
                focusNode = ((VtblAeca4 *)focusNode)->m3();
                notCollapsed = (*(u8 *)((char *)focusNode + 16) == 0) ? 1 : 0;
                menu_tree_compare(focusNode, itemNode, notCollapsed, 1);
                if (((VtblAeca4 *)focusNode)->m3() == NULL) return;

                if (itemNode != NULL) {
                    itemNode = ((VtblAeca4 *)itemNode)->m3();
                    focusNode = ((VtblAeca4 *)focusNode)->m3();
                    notCollapsed = (*(u8 *)((char *)focusNode + 16) == 0) ? 1 : 0;
                    menu_tree_compare(focusNode, itemNode, notCollapsed, 1);
                    if (((VtblAeca4 *)focusNode)->m3() == NULL) return;

                    if (itemNode != NULL) {
                        itemNode = ((VtblAeca4 *)itemNode)->m3();
                        focusNode = ((VtblAeca4 *)focusNode)->m3();
                        notCollapsed = (*(u8 *)((char *)focusNode + 16) == 0) ? 1 : 0;
                        menu_tree_compare(focusNode, itemNode, notCollapsed, 1);
                        if (((VtblAeca4 *)focusNode)->m3() == NULL) return;

                        if (itemNode != NULL) {
                            focusNode = ((VtblAeca4 *)focusNode)->m3();
                            menu_tree_link_reverse(focusNode, ((VtblAeca4 *)itemNode)->m3(), 1);
                            return;
                        }
                        menu_tree_link_reverse(((VtblAeca4 *)focusNode)->m3(), NULL, 1);
                        return;
                    } else {
                        itemNode = ((VtblAeca4 *)focusNode)->m3();
                        notCollapsed = (*(u8 *)((char *)itemNode + 16) == 0) ? 1 : 0;
                        menu_tree_compare(itemNode, NULL, notCollapsed, 1);
                        if (((VtblAeca4 *)itemNode)->m3() != NULL) {
                            menu_tree_link_reverse(((VtblAeca4 *)itemNode)->m3(), NULL, 1);
                            return;
                        }
                    }
                } else {
                    itemNode = ((VtblAeca4 *)focusNode)->m3();
                    notCollapsed = (*(u8 *)((char *)itemNode + 16) == 0) ? 1 : 0;
                    menu_tree_compare(itemNode, NULL, notCollapsed, 1);
                    if (((VtblAeca4 *)itemNode)->m3() != NULL) {
                        itemNode = ((VtblAeca4 *)itemNode)->m3();
                        notCollapsed = (*(u8 *)((char *)itemNode + 16) == 0) ? 1 : 0;
                        menu_tree_compare(itemNode, NULL, notCollapsed, 1);
                        if (((VtblAeca4 *)itemNode)->m3() != NULL) {
                            menu_tree_link_reverse(((VtblAeca4 *)itemNode)->m3(), NULL, 1);
                            return;
                        }
                    }
                }
            } else {
                itemNode = ((VtblAeca4 *)focusNode)->m3();
                notCollapsed = (*(u8 *)((char *)itemNode + 16) == 0) ? 1 : 0;
                menu_tree_compare(itemNode, NULL, notCollapsed, 1);
                if (((VtblAeca4 *)itemNode)->m3() != NULL) {
                    itemNode = ((VtblAeca4 *)itemNode)->m3();
                    notCollapsed = (*(u8 *)((char *)itemNode + 16) == 0) ? 1 : 0;
                    menu_tree_compare(itemNode, NULL, notCollapsed, 1);
                    if (((VtblAeca4 *)itemNode)->m3() != NULL) {
                        itemNode = ((VtblAeca4 *)itemNode)->m3();
                        notCollapsed = (*(u8 *)((char *)itemNode + 16) == 0) ? 1 : 0;
                        menu_tree_compare(itemNode, NULL, notCollapsed, 1);
                        if (((VtblAeca4 *)itemNode)->m3() != NULL) {
                            menu_tree_link_reverse(((VtblAeca4 *)itemNode)->m3(), NULL, 1);
                            return;
                        }
                    }
                }
            }
        } else {
            notCollapsed = (*(u8 *)((char *)focusNode + 16) == 0) ? 1 : 0;
            menu_tree_compare(focusNode, NULL, notCollapsed, 1);
            if (((VtblAeca4 *)focusNode)->m3() != NULL) {
                itemNode = ((VtblAeca4 *)focusNode)->m3();
                notCollapsed = (*(u8 *)((char *)itemNode + 16) == 0) ? 1 : 0;
                menu_tree_compare(itemNode, NULL, notCollapsed, 1);
                if (((VtblAeca4 *)itemNode)->m3() != NULL) {
                    itemNode = ((VtblAeca4 *)itemNode)->m3();
                    notCollapsed = (*(u8 *)((char *)itemNode + 16) == 0) ? 1 : 0;
                    menu_tree_compare(itemNode, NULL, notCollapsed, 1);
                    if (((VtblAeca4 *)itemNode)->m3() != NULL) {
                        itemNode = ((VtblAeca4 *)itemNode)->m3();
                        notCollapsed = (*(u8 *)((char *)itemNode + 16) == 0) ? 1 : 0;
                        menu_tree_compare(itemNode, NULL, notCollapsed, 1);
                        if (((VtblAeca4 *)itemNode)->m3() != NULL) {
                            menu_tree_link_reverse(((VtblAeca4 *)itemNode)->m3(), NULL, 1);
                            return;
                        }
                    }
                }
            }
        }
    } else {
        if (itemNode != NULL) {
            if (((VtblAeca4 *)itemNode)->m3() != NULL) {
                menu_tree_compare(NULL, ((VtblAeca4 *)itemNode)->m3(), 1, 1);
            }
        }
    }
}
#pragma cplusplus off

/* Destroy an item object: walk its widget descriptor, calling vtable slot 1 on
 * every child and clearing its slot, clear the object's g_item_objects registry
 * entry, free the descriptor, then unregister the object from the menu-tree
 * transfer nodes and the widget manager. NOTE (same execution): no byte-identical
 * twin; the child-destruction loop is the same idiom as user_scroll_widget_slot_00
 * and the slot-08 screen refresh, but their surrounding teardown differs. */
void item_object_clear(void *item) {
    void effect_free(void *);
    void item_object_clear_menu_tree_transfer(void *);
    extern void *g_item_objects[];
    void widget_manager_remove_item_object(void *);

    s32 i;
    char *desc;
    register void *self;
    unsigned offset;
    unsigned int zero;

    self = item;
    desc = *(char **)((char *)self + ITEM_OBJECT_DESC);
    if (desc != NULL) {
        register i = 0;
        if ((s32)*(u8 *)(desc + ITEM_DESC_CHILD_COUNT) > 0) {
            offset = i;
            zero = i;
            do {
                void *child = *(void **)(desc + offset + ITEM_DESC_CHILDREN);
                if (child != NULL) {
                    if (child != NULL) {
                        ((void (*)(void *))(*(void (***)(void *))child)[1])(child);
                    }
                    *(s32 *)(*(char **)((char *)self + ITEM_OBJECT_DESC) + offset + ITEM_DESC_CHILDREN) = (int)zero;
                }
                desc = *(char **)((char *)self + ITEM_OBJECT_DESC);
                offset += 4;
                ++i;
            } while (i < *(u8 *)(desc + ITEM_DESC_CHILD_COUNT));
        }
        if (*(u8 *)(desc + ITEM_DESC_ITEM_INDEX) < ARMY_ITEM_COUNT) {
            g_item_objects[*(u8 *)(desc + ITEM_DESC_ITEM_INDEX)] = NULL;
        }
        effect_free(*(void **)((char *)self + ITEM_OBJECT_DESC));
        *(void **)((char *)self + ITEM_OBJECT_DESC) = NULL;
    }
    item_object_clear_menu_tree_transfer(self);
    widget_manager_remove_item_object(self);
}

void world_view_clear_all_selection_lists(void) {
    M2C_UNK finalize_selection(M2C_UNK);
    void entity_ref_list_clear(void *);
    extern u8 g_world_view_selection_scratch;
    extern M2C_UNK selected_positions;
    extern char g_world_view_selection_buckets;
    s32 bucketIndex;
    char *bucket;

    /* Empty every world-view board-tile selection list (the shared selected tiles,
     * scratch vec and all four selection buckets), then finalise the now-empty
     * selection as changed. NOTE (same execution): world_view_clear_selection_order
     * and func_020e3518 share this clear-then-finalize_selection(1) shape;
     * clear_query_entity_refs clears only the scratch list. */
    entity_ref_list_clear(&selected_positions);
    entity_ref_list_clear(&g_world_view_selection_scratch);
    bucket = &g_world_view_selection_buckets;
    bucketIndex = 0;
    do {
        entity_ref_list_clear(bucket);
        bucketIndex++;
        bucket += WORLD_VIEW_SEL_BUCKET_STRIDE;
    } while (bucketIndex < WORLD_VIEW_SEL_BUCKET_COUNT);
    finalize_selection(1);
}

void clear_query_entity_refs(void) {
    void entity_ref_list_clear(void *);
    extern u8 g_world_view_selection_scratch;

    /* Empty only the 24-byte scratch pair vector that holds entity refs while a
     * world-view selection command runs, leaving the shared tile list and the
     * selection buckets untouched. SAME EXECUTION: world_view_clear_all_selection_lists
     * clears this same scratch vector along with the other lists, and the one-call
     * tail is shared with the other list-clearing wrappers; no whole-function twin
     * is byte-identical. */
    entity_ref_list_clear(&g_world_view_selection_scratch);
}

/* Handle world-view order 5, clear selection.  When the order's four-word action-state
 * filter at WV_CLEAR_ORDER_FILTER_OFFSET carries WV_CLEAR_ORDER_FILTER_BIT (the
 * "contextKey 512" ready state), switch to the alternate camera view and, if a tile
 * selection is pending, clear its flag and return without touching the tiles.
 * Otherwise empty selected_positions, dispatch the cancel dialog event and finalise
 * a changed selection.
 * NOTE (same execution): no byte-identical twin of the whole handler is known; its
 * clear-tiles / dispatch-cancel / finalize_selection(1) tail is shared with
 * world_view_clear_all_selection_lists and world_view_select_units_in_query_box, which differ only in how they pick the units. */
void world_view_clear_selection_order(s32 order) {
    M2C_UNK overlay_dispatch_cancel_event();
    M2C_UNK filter_set_bit(M2C_UNK *, M2C_UNK);
    M2C_UNK filter_clear(M2C_UNK *);
    s32 filter_matches(M2C_UNK *, s32);
    M2C_UNK camera_enter_alternate_view(M2C_UNK, M2C_UNK);
    void entity_ref_list_clear(void *);
    M2C_UNK finalize_selection(M2C_UNK);
    extern u8 g_selection_tile_state;
    extern M2C_UNK selected_positions;
    M2C_UNK orderFilter[5];

    filter_clear(orderFilter);
    filter_clear(orderFilter);
    filter_set_bit(orderFilter, WV_CLEAR_ORDER_FILTER_BIT);
    if (filter_matches(orderFilter, order + WV_CLEAR_ORDER_FILTER_OFFSET) != 0) {
        camera_enter_alternate_view(0, 0);
        if (g_selection_tile_state != 0) {
            g_selection_tile_state = 0;
            return;
        }
    }
    entity_ref_list_clear(&selected_positions);
    overlay_dispatch_cancel_event();
    finalize_selection(1);
}

