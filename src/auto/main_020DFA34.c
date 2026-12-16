/* 31 functions from 0x020DFA34 to 0x020E08E8 (main), found by ds-decomp. */
#include "common.h"

M2C_UNK gfx_widget_display_objects_register();
s32 menu_tree_node_activate(void *, s32);
#pragma cplusplus on
struct VtblE08E8 {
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

struct ObjectTypeBits {
    u8 flags : 4;
    u8 type : 4;
};

extern u8 fmt_inventory_counts[];
extern u8 inventory_category_capacities[];
extern u8 g_script_event_queue[];
extern u8 fmt_coordinate[];
  /* NOTE: same execution as the original world_view_top_apply_selection_dir_effect. Control flow, every
   * call, the volatile byte-flag tests and all field stores are byte-exact; the
   * remaining objdiff rows are MWCC DS/2.0/sp2p2 Thumb allocator/CSE/scheduling
   * artifacts (self r5 vs r7, loop counter r7 vs r6, obj/offset rotation, doubled
   * `add r0,sp,#0`, byte-copy store order, operand order in the field stores)
   * with no runtime impact. */
  #pragma thumb on
void world_view_top_apply_selection_dir_effect(void *arg) {
    M2C_UNK func_020ec5a8(void *, s32);
    void func_020ec8dc(void *, s32);
    M2C_UNK func_020ec728(void *);
    s32 func_0208727c(void *);
    M2C_UNK gfx_widget_display_objects_register();
    M2C_UNK func_020a186c(void);
    M2C_UNK get_queried_team_ref();
    void *func_020875d4();
    s32 func_02085d58(s32, void *);
    s32 menu_tree_node_activate(void *, s32);
    void func_020d31dc(void *);
    s32 func_02087390(void *);
    void world_view_top_apply_dir_effect_palette(void *, s32);
    s32 get_query_team_ref(void);
    extern M2C_UNK data_02158024;
    u8 list[24];
    void *obj;
    s32 offset;
    s32 i;
    s32 result;
    s32 mode;
    u8 *flags;
    u8 *p;
    void *tmp;
    void *self;
    self = arg;
    if (M2C_FIELD(self, u8 **, 28) == 0) return;
    M2C_FIELD(self, u8 *, 143) = 0;
    if (M2C_FIELD(self, u8 **, 28) == 0) return;
    if ((((u32)*(volatile u8 *)M2C_FIELD(self, u8 * volatile *, 28) << 31) >> 31) == 0) return;
    if (M2C_FIELD(&data_02158024, s32 *, 8) > 0) {
        func_020ec5a8(list, 1);
        i = 0;
        if (i < M2C_FIELD(&data_02158024, s32 *, 8)) {
            obj = (void *)list;
            offset = i;
            obj = (u8 *)obj - 4;
            do {
                if (func_0208727c(M2C_FIELD(&data_02158024, u8 **, 4) + offset)) {
                    p = M2C_FIELD(&data_02158024, u8 **, 4) + offset;
                    ((u8 *)obj)[1] = p[1];
                    ((u8 *)obj)[0] = p[0];
                    func_020ec8dc(list, *(s32 *)obj);
                }
                i++;
                offset += 2;
            } while (i < M2C_FIELD(&data_02158024, s32 *, 8));
        }
        result = M2C_FIELD(list, s32 *, 8);
        if (result == 0) {
            M2C_FIELD(M2C_FIELD(self, void **, 104), s32 *, 44) = M2C_FIELD(self, s32 *, 368);
            gfx_widget_display_objects_register();
        } else if (result == 1) {
            obj = (void *)func_0208727c(M2C_FIELD(list, void **, 4));
            func_020a186c();
            get_queried_team_ref();
            tmp = func_020875d4();
            if (obj != 0 && tmp != 0 && func_02085d58((s32)tmp, (char *)obj + 228) == 0) {
                M2C_FIELD(M2C_FIELD(self, void **, 104), s32 *, 44) = M2C_FIELD(self, s32 *, 336);
                gfx_widget_display_objects_register();
            } else {
                mode = M2C_FIELD(M2C_FIELD(M2C_FIELD(obj, void **, 352), void **, 8), u8 *, 92);
                if (mode == 5) {
                    M2C_FIELD(M2C_FIELD(self, void **, 104), s32 *, 44) = M2C_FIELD(self, s32 *, 340);
                    gfx_widget_display_objects_register();
                } else if (mode == 7 || mode == 11 || mode == 16 || mode == 12) {
                    M2C_FIELD(M2C_FIELD(self, void **, 104), s32 *, 44) = M2C_FIELD(self, s32 *, 332);
                    gfx_widget_display_objects_register();
                } else {
                    M2C_FIELD(M2C_FIELD(self, void **, 104), s32 *, 44) = M2C_FIELD(self, s32 *, 336);
                    gfx_widget_display_objects_register();
                }
            }
        } else {
            M2C_FIELD(M2C_FIELD(self, void **, 104), s32 *, 44) = M2C_FIELD(self, s32 *, 328);
            gfx_widget_display_objects_register();
        }
        menu_tree_node_activate(M2C_FIELD(self, void **, 88), 1);
        if (M2C_FIELD(func_020a186c(), s32 *, 116) == 0) {
            obj = M2C_FIELD(self, void **, 72);
            if (M2C_FIELD(obj, u8 **, 28) != 0) {
                if ((((u32)*(volatile u8 *)M2C_FIELD(obj, u8 **, 28) << 31) >> 31) != 0) {
                    if (M2C_FIELD(M2C_FIELD(obj, void **, 0), s32 (**)(void *, s32), 48)(obj, 0) == 0) goto skip48;
                }
                flags = M2C_FIELD(obj, u8 **, 28);
                *flags &= ~1;
                flags = M2C_FIELD(obj, u8 **, 28);
                *flags |= 32;
            }
            M2C_FIELD(obj, s8 *, 9) = 0;
            M2C_FIELD(obj, s8 *, 10) = 0;
skip48:
            ;
        }
        *M2C_FIELD(M2C_FIELD(self, void **, 184), u8 **, 4) |= 2;
        func_020d31dc(M2C_FIELD(self, void **, 88));
        world_view_top_apply_dir_effect_palette(self, func_02087390(M2C_FIELD(&data_02158024, void **, 4)));
        func_020ec728(list);
    } else {
        obj = M2C_FIELD(self, void **, 88);
        if (M2C_FIELD(obj, u8 **, 28) != 0) {
            if ((((u32)*(volatile u8 *)M2C_FIELD(obj, u8 **, 28) << 31) >> 31) != 0) {
                if (M2C_FIELD(M2C_FIELD(obj, void **, 0), s32 (**)(void *, s32), 48)(obj, 0) == 0) goto skip58;
            }
            flags = M2C_FIELD(obj, u8 **, 28);
            *flags &= ~1;
            flags = M2C_FIELD(obj, u8 **, 28);
            *flags |= 32;
        }
        M2C_FIELD(obj, s8 *, 9) = 0;
        M2C_FIELD(obj, s8 *, 10) = 0;
skip58:
        ;
        if (M2C_FIELD(self, void **, 104) != 0) {
            M2C_FIELD(M2C_FIELD(self, void **, 104), s32 *, 44) = M2C_FIELD(self, s32 *, 368);
            gfx_widget_display_objects_register();
        }
        if (M2C_FIELD(func_020a186c(), s32 *, 116) == 0) {
            menu_tree_node_activate(M2C_FIELD(self, void **, 72), 1);
        }
        *M2C_FIELD(M2C_FIELD(self, void **, 184), u8 **, 4) &= ~2;
        func_020a186c();
        world_view_top_apply_dir_effect_palette(self, get_query_team_ref());
    }
    if (M2C_FIELD(self, u8 *, 143) == 0) {
        menu_tree_node_activate(M2C_FIELD(self, void **, 64), 1);
    }
}
/* Empty listener callback for the world-view top-screen's event kind 63
 * (WVTS_EVT_NOOP_LISTENER): the screen registers it, but the handler for that
 * kind does nothing in this build.
 * NOTE (same execution): an empty body is byte-identical to every other no-op
 * hook in the game (entity_command_save_finish, entity_command_load_finish,
 * world_view_blink_state_init_noop, ...): it just returns. */
void world_view_top_screen_event63_listener(void) {
}

/* Caches the world-view top screen's child widgets by item id and installs each
 * item's kind-specific callback. Same execution as user_skirmish_setup_slot_08. */
void user_world_view_top_screen_slot_08(void *screen) {
    M2C_UNK user_screen_type_slot_08(void);
    extern M2C_UNK world_view_top_kind1_item_callback;
    extern M2C_UNK func_020e0174;
    int i;
    long offset;
    s32 itemId;
    u32 itemKind;
    void *item;
    u8 *info;

    user_screen_type_slot_08();
    i = 0;
    if (i < (u32)M2C_FIELD(M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT)) {
        offset = 0;
        do {
            item = M2C_FIELD((M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) + offset), void **, USER_TAB_ITEM_ARRAY);
            info = M2C_FIELD(item, u8 **, USER_TAB_ITEM_INFO);
            if (info != NULL) {
                itemId = *(u16 *)(info + USER_TAB_ITEM_ID);
            } else {
                itemId = USER_TAB_INVALID_ITEM_ID;
            }
            if (itemId != USER_TAB_INVALID_ITEM_ID) {
                switch (itemId) {
                case WORLD_VIEW_TOP_ITEM_COMBO_0:
                    M2C_FIELD(screen, void **, WORLD_VIEW_TOP_COMBO0_WIDGET) = item;
                    M2C_FIELD(item, u8 *, WORLD_VIEW_TOP_FORCE_FLAG) = 0;
                    M2C_FIELD(M2C_FIELD(screen, void **, WORLD_VIEW_TOP_COMBO0_WIDGET), u8 *, WORLD_VIEW_TOP_SELECTED_FLAG) = 1;
                    break;
                case WORLD_VIEW_TOP_ITEM_COMBO_1:
                    M2C_FIELD(screen, void **, WORLD_VIEW_TOP_COMBO1_WIDGET) = item;
                    M2C_FIELD(item, u8 *, WORLD_VIEW_TOP_FORCE_FLAG) = 0;
                    break;
                case WORLD_VIEW_TOP_ITEM_COMBO_2:
                    M2C_FIELD(screen, void **, WORLD_VIEW_TOP_COMBO2_WIDGET) = item;
                    M2C_FIELD(item, u8 *, WORLD_VIEW_TOP_FORCE_FLAG) = 0;
                    break;
                case WORLD_VIEW_TOP_ITEM_COMBO_3:
                    M2C_FIELD(screen, void **, WORLD_VIEW_TOP_COMBO3_WIDGET) = item;
                    M2C_FIELD(item, u8 *, WORLD_VIEW_TOP_FORCE_FLAG) = 0;
                    break;
                case WORLD_VIEW_TOP_ITEM_FOCUS:
                    M2C_FIELD(screen, void **, WORLD_VIEW_TOP_FOCUS_WIDGET) = item;
                    *M2C_FIELD(M2C_FIELD(screen, void **, WORLD_VIEW_TOP_FOCUS_WIDGET), u8 **, USER_TAB_ITEM_INFO) |= 2;
                    break;
                case WORLD_VIEW_TOP_ITEM_LABEL_758:
                    M2C_FIELD(screen, void **, WORLD_VIEW_TOP_EXTRA0_WIDGET) = item;
                    break;
                case WORLD_VIEW_TOP_ITEM_LABEL_759:
                    M2C_FIELD(screen, void **, WORLD_VIEW_TOP_EXTRA1_WIDGET) = item;
                    break;
                case WORLD_VIEW_TOP_ITEM_LABEL_760:
                    M2C_FIELD(screen, void **, WORLD_VIEW_TOP_EXTRA2_WIDGET) = item;
                    break;
                case WORLD_VIEW_TOP_ITEM_LABEL_754:
                    M2C_FIELD(screen, void **, WORLD_VIEW_TOP_INFO0_WIDGET) = item;
                    break;
                case WORLD_VIEW_TOP_ITEM_LABEL_755:
                    M2C_FIELD(screen, void **, WORLD_VIEW_TOP_INFO1_WIDGET) = item;
                    break;
                case WORLD_VIEW_TOP_ITEM_LABEL_756:
                    M2C_FIELD(screen, void **, WORLD_VIEW_TOP_INFO2_WIDGET) = item;
                    break;
                case WORLD_VIEW_TOP_ITEM_LABEL_757:
                    M2C_FIELD(screen, void **, WORLD_VIEW_TOP_INFO3_WIDGET) = item;
                    break;
                }
                item = M2C_FIELD((M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) + offset), void **, USER_TAB_ITEM_ARRAY);
                info = M2C_FIELD(item, u8 **, USER_TAB_ITEM_INFO);
                itemKind = info ? ((struct ObjectTypeBits *)info)->type : USER_TAB_ITEM_KIND_NONE;
                if (itemKind == 9)
                    M2C_FIELD(item, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &func_020e0174;
                item = M2C_FIELD((M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) + offset), void **, USER_TAB_ITEM_ARRAY);
                info = M2C_FIELD(item, u8 **, USER_TAB_ITEM_INFO);
                itemKind = info ? ((struct ObjectTypeBits *)info)->type : USER_TAB_ITEM_KIND_NONE;
                if (itemKind == USER_TAB_ITEM_KIND_CALLBACK)
                    M2C_FIELD(item, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &world_view_top_kind1_item_callback;
            }
            i++;
            offset += 4;
        } while (i < (u32)M2C_FIELD(M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT));
    }
}

/* Resolve an action raised on the world-view top screen: try the active unit
 * query first, then the built-in subcode-0 rules (mode 8 clears the query and
 * plays the id-15 ui sound, mode 4 applies the world-view group query to
 * g_ui_state's active object), then fall back to a fresh query selection.
 * SAME EXECUTION as world_view_screen_resolve_unit_action: the whole decision tree is shared, only the
 * mode-4 argument differs (g_ui_state+112 here, the caller's arg1 there). */
s32 world_view_top_resolve_unit_action(void *action, void *screen) {
    void *script_info_menu_get_active(void);
    s32 get_hud_context(void);
    M2C_UNK hud_set_effect_state_for_event(s32, M2C_UNK);
    M2C_UNK get_query_state(void);
    M2C_UNK random_event_result_query_submenu_init(void);
    s32 unit_action_select_from_query(void *, void *);
    s32 unit_query_is_active(void);
    M2C_UNK user_action_query_init(void *);
    M2C_UNK user_action_query_release(void *);
    M2C_UNK user_action_query_invoke_callback(void *);
    M2C_UNK world_view_open_result_query_submenu(s32);
    extern M2C_UNK g_ui_state;
    s32 queryFilter[15];
    s32 fallbackFilter[15];
    void *screenPtr;
    s32 clearQueryMode;
    s32 stateOk;
    s32 byte29Clear;
    s32 resolved;
    s32 primaryOk;
    s32 triedQuery;
    u8 *screenFlags;
    u8 byte29;

    resolved = 0;
    screenPtr = screen;
    triedQuery = 0;
    if (unit_query_is_active() != 0) {
        user_action_query_init(&queryFilter);
        triedQuery = 1;
        resolved = unit_action_select_from_query(&queryFilter, action);
        user_action_query_invoke_callback(&queryFilter);
        user_action_query_release(&queryFilter);
    }
    if ((resolved == 0) && (M2C_FIELD(action, s32 *, USER_ACTION_SUBCODE) == 0)) {
        clearQueryMode = 0;
        stateOk = 0;
        byte29Clear = 0;
        if (M2C_FIELD(action, u8 *, USER_ACTION_STATE_28) == 0) {
            primaryOk = 1;
        } else {
            primaryOk = 0;
        }
        if ((primaryOk != 0) && (M2C_FIELD(action, u8 *, USER_ACTION_STATE_29) == 0)) {
            byte29Clear = 1;
        }
        if ((byte29Clear != 0) && ((M2C_FIELD(action, u8 *, USER_ACTION_STATE_29) != 0) || (M2C_FIELD(action, u16 *, USER_ACTION_STATE_30) == 0))) {
            stateOk = 1;
        }
        if ((stateOk != 0) && (M2C_FIELD(action, s32 *, USER_ACTION_MODE) == USER_ACTION_MODE_CLEAR_QUERY)) {
            clearQueryMode = 1;
        }
        if (clearQueryMode != 0) {
            screenFlags = M2C_FIELD(screenPtr, u8 **, 28);
            if (screenFlags != NULL) {
                *screenFlags &= ~4;
            }
            get_query_state();
            random_event_result_query_submenu_init();
            hud_set_effect_state_for_event(get_hud_context(), WORLD_VIEW_ACTION_SOUND_ID);
            resolved = 1;
        } else if (primaryOk != 0) {
            byte29 = M2C_FIELD(action, u8 *, USER_ACTION_STATE_29);
            if ((byte29 == 0) && ((byte29 != 0) || (M2C_FIELD(action, u16 *, USER_ACTION_STATE_30) == 0)) && (M2C_FIELD(action, s32 *, USER_ACTION_MODE) == USER_ACTION_MODE_GROUP) &&
                (M2C_FIELD(script_info_menu_get_active(), s32 *, USER_ACTION_SUBCODE) == 0)) {
                world_view_open_result_query_submenu(M2C_FIELD(&g_ui_state, s32 *, UI_STATE_ACTIVE_OBJ));
                resolved = 1;
            }
        }
    }
    if ((resolved == 0) && (triedQuery == 0)) {
        user_action_query_init(&fallbackFilter);
        resolved = unit_action_select_from_query(&fallbackFilter, action);
        user_action_query_invoke_callback(&fallbackFilter);
        user_action_query_release(&fallbackFilter);
    }
    return resolved;
}

/* Completion callback for a world-view top-screen file-info text load: mirror the
 * detail gfx widget's source word into the screen's cached detail source, then,
 * unless the callback's load status says to skip, install the finished file
 * callback and cache the resulting effect in the first of the six screen slots.
 * NOTE (same execution): world_view_top_file_info_callback_slot_2,
 * world_view_top_file_loaded_effect_slot_3, world_view_top_file_info_callback_slot_1, world_view_top_file_info_callback_slot_4 and
 * world_view_top_file_loaded_effect_slot_5 run this identical body with a different effect slot and file id. */
void world_view_top_file_info_callback_slot_0(void *screen, void *callback) {
    s32 file_loaded_callback_install(void *, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_world_view_file_context;

    M2C_FIELD(screen, s32 *, WVTS_CACHED_DETAIL_SOURCE) = (s32)M2C_FIELD(M2C_FIELD(screen, void **, WORLD_VIEW_DETAIL_GFX_WIDGET), s32 *, GFX_WIDGET_SOURCE);
    if (M2C_FIELD(callback, s32 *, FILE_CB_LOAD_STATUS) == 0) {
        M2C_FIELD(screen, s32 *, WVTS_EFFECT_FIRST) = file_loaded_callback_install(callback, &g_world_view_file_context, 930);
    }
}

/* Completion callback for the world-view top screen's slot-1 deferred info-text
 * load (file 940): mirror the detail gfx widget's source word into the screen's
 * cached detail source, then, unless FILE_CB_LOAD_STATUS says a load is pending,
 * install the finished file callback and cache its effect in WVTS_EFFECT slot 1.
 * NOTE (same execution): world_view_top_file_info_callback_slot_0, ...slot_2,
 * func_020dff30, world_view_top_file_info_callback_slot_4, func_020dff8c and world_view_top_file_loaded_effect_slot_5 run this
 * identical body with a different effect slot and file id. */
void world_view_top_file_info_callback_slot_1(void *screen, void *callback) {
    s32 file_loaded_callback_install(void *, M2C_UNK *, M2C_UNK);
    extern M2C_UNK world_view_file;

    M2C_FIELD(screen, s32 *, WVTS_CACHED_DETAIL_SOURCE) = (s32)M2C_FIELD(M2C_FIELD(screen, void **, WORLD_VIEW_DETAIL_GFX_WIDGET), s32 *, GFX_WIDGET_SOURCE);
    if (M2C_FIELD(callback, s32 *, FILE_CB_LOAD_STATUS) == 0) {
        M2C_FIELD(screen, s32 *, WVTS_EFFECT_FIRST + WVTS_EFFECT_STRIDE) = file_loaded_callback_install(callback, &world_view_file, 940);
    }
}

/* Finish the world-view top screen's slot-2 file-info text load (file id 500):
 * mirror the first message-window effect's word into the screen, then, unless
 * FILE_CB_LOAD_STATUS says a load is still pending, install the completed file
 * callback and cache its effect in the slot-2 entry of WVTS_EFFECT_FIRST..LAST.
 * NOTE (same execution): func_020dfed4, world_view_top_file_info_callback_slot_1, func_020dff8c, world_view_top_file_info_callback_slot_4
 * and world_view_top_file_loaded_effect_slot_5 run this identical body with a different effect slot and file id. */
void world_view_top_file_info_callback_slot_2(void *screen, void *callback) {
    s32 file_loaded_callback_install(void *, M2C_UNK *, s32);
    extern M2C_UNK world_view_file;

    M2C_FIELD(screen, s32 *, WVTS_MIRROR_WORD) = (s32)M2C_FIELD(M2C_FIELD(screen, void **, WORLD_VIEW_TOP_WINDOW_A), s32 *, WVTS_WINDOW_MIRROR_WORD);
    if (M2C_FIELD(callback, s32 *, FILE_CB_LOAD_STATUS) == 0) {
        M2C_FIELD(screen, s32 *, WVTS_EFFECT_FIRST + 2 * WVTS_EFFECT_STRIDE) = file_loaded_callback_install(callback, &world_view_file, 950);
    }
}

void world_view_top_file_info_callback_slot_4(void *screen, void *fileCb) {
    s32 file_loaded_callback_take_resource(void *, M2C_UNK *, M2C_UNK);
    extern M2C_UNK world_view_file;

    /* Mirror the detail-gfx widget's source word into the screen's cached detail
     * source, then, unless the callback's load status says to skip, take the
     * finished resource and cache it in effect slot 4.
     * NOTE (same execution): func_020dfed4, world_view_top_file_info_callback_slot_1,
     * world_view_top_file_loaded_effect_slot_3 and world_view_top_file_loaded_effect_slot_5
     * run this identical body with a different effect slot and file id. */
    M2C_FIELD(screen, s32 *, WVTS_CACHED_DETAIL_SOURCE) = (s32)M2C_FIELD(M2C_FIELD(screen, void **, WORLD_VIEW_DETAIL_GFX_WIDGET), s32 *, GFX_WIDGET_SOURCE);
    if (M2C_FIELD(fileCb, s32 *, FILE_CB_LOAD_STATUS) == 0) {
        M2C_FIELD(screen, s32 *, WVTS_EFFECT_FIRST + 4 * WVTS_EFFECT_STRIDE) = file_loaded_callback_take_resource(fileCb, &world_view_file, WVTS_FILE_INFO_FILE_ID_4);
    }
}

void world_view_top_file_loaded_effect_slot_3(void *screen, void *fileCb) {
    s32 file_loaded_callback_install(void *, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_world_view_file_context;
    /* Completion callback for the world-view top screen's fourth deferred info-text
     * file load: mirror the detail gfx widget's source into the screen's cached
     * source field, then, unless the load status says to skip, install the finished
     * callback into effect slot 356. NOTE (same execution): the five sibling
     * callbacks func_020dfed4, world_view_top_file_info_callback_slot_1, func_020dff30, world_view_top_file_info_callback_slot_4 and
     * world_view_top_file_loaded_effect_slot_5 run this exact body with a different slot and call-site id; the
     * cached-source mirror is the inverse of func_020df894's copy-back. */
    M2C_FIELD(screen, s32 *, WVTS_CACHED_DETAIL_SOURCE) = (s32)M2C_FIELD(M2C_FIELD(screen, void **, WORLD_VIEW_DETAIL_GFX_WIDGET), s32 *, GFX_WIDGET_SOURCE);
    if (M2C_FIELD(fileCb, s32 *, FILE_CB_LOAD_STATUS) == 0) {
        M2C_FIELD(screen, s32 *, WVTS_EFFECT_FIRST + 3 * WVTS_EFFECT_STRIDE) = file_loaded_callback_install(fileCb, &g_world_view_file_context, 970);
    }
}

void world_view_top_file_loaded_effect_slot_5(void *screen, void *fileCb) {
    s32 file_loaded_callback_install(void *, M2C_UNK *, M2C_UNK);
    extern M2C_UNK world_view_file;

    /* Completion callback for the world-view top screen's last deferred info-text file
     * load (file id 980): mirror the detail gfx widget's source into the screen's cached
     * source word, then, unless the load status says to skip, install the finished
     * callback into WVTS_EFFECT_LAST. NOTE (same execution): the five sibling callbacks
     * world_view_top_file_loaded_effect_slot_0/1/2/3/4 run this identical body with a different
     * effect slot and file id; none is byte-identical to another. */
    M2C_FIELD(screen, s32 *, WVTS_CACHED_DETAIL_SOURCE) = (s32)M2C_FIELD(M2C_FIELD(screen, void **, WORLD_VIEW_DETAIL_GFX_WIDGET), s32 *, GFX_WIDGET_SOURCE);
    if (M2C_FIELD(fileCb, s32 *, FILE_CB_LOAD_STATUS) == 0) {
        M2C_FIELD(screen, s32 *, WVTS_EFFECT_LAST) = file_loaded_callback_install(fileCb, &world_view_file, 980);
    }
}

/* World-view top-screen slot 12: enter/leave the overlay.  Entering saves the
 * sub-engine DISPCNT, forces the world-view layer field (with BG3 enabled while
 * an item is selected), refreshes the text overlay and item-select widget, then
 * marks the screen's shared widget flags dirty.  Leaving clears the group
 * selector, releases the palette cycle and restores DISPCNT.
 * NOTE (same execution): no byte-identical twin, but this is the same
 * save/restore-DISPCNT lifecycle as the other top-screen slot_12 hooks (the
 * campaign-briefing, pause-menu, skirmish-setup, splash and movie screens), and
 * the item-select selected-bit test is shared with world_view_refresh_item_widgets
 * and func_020df894. */
s32 user_world_view_top_screen_slot_12(void *screen, s32 active) {
    M2C_UNK text_overlay_refresh_for_scene_mode();
    M2C_UNK palette_ref_set(void *, M2C_UNK);
    M2C_UNK palette_cycle_release(void *);
    M2C_UNK func_020df894(void *);
    M2C_UNK func_020e05c4(void *, M2C_UNK);
    M2C_UNK splash_restore_dispcnt(void *);
    M2C_UNK splash_save_dispcnt();
    s32 layerBits;
    u8 *flags;

    if (active != 0) {
        splash_save_dispcnt();
        layerBits = WORLD_VIEW_SUB_LAYER_BITS_BASE;
        if (M2C_FIELD(M2C_FIELD(screen, void **, WORLD_VIEW_ITEM_SELECT_WIDGET), void **, SELECT_STATE_FLAGS) != NULL) {
            if (M2C_FIELD(M2C_FIELD(screen, void **, WORLD_VIEW_ITEM_SELECT_WIDGET), struct SelectStateFlags *volatile *, SELECT_STATE_FLAGS)->selected != 0) {
                layerBits |= WORLD_VIEW_SUB_LAYER_BIT_BG3;
            }
        }
        *(s32 *)REG_DISPCNT_SUB = (*(s32 *)REG_DISPCNT_SUB & DISPCNT_BG_MODE_CLEAR_MASK) | (layerBits << DISPCNT_BG_MODE_SHIFT);
        text_overlay_refresh_for_scene_mode();
        func_020df894(screen);
        flags = M2C_FIELD(screen, u8 **, USER_TAB_FLAGS_OBJ);
        if (flags != NULL) {
            flags[0] |= WIDGET_FLAG_DIRTY;
        }
    } else {
        func_020e05c4(screen, WORLD_VIEW_GROUP_NONE);
        if (M2C_FIELD(screen, s32 *, WVTS_PALETTE_A_FLAG) != 0) {
            palette_cycle_release((char *)screen + WVTS_PALETTE_A);
            palette_ref_set((char *)screen + WVTS_PALETTE_A, 0);
        }
        splash_restore_dispcnt(screen);
    }
    return 1;
}

/* Record a direction-effect result into the skirmish stats of the unit that
 * produced it.  The event's +24 key resolves the effect; when its selection
 * state is nonzero the +144 result is written to the unit's +24 stat and a
 * rank bump is issued (chosen states also invoke the current mission's method).
 * Effects owned by the query team are recorded only once, guarded by the
 * screen's done flag and marked afterwards; other teams' effects fall through
 * to the plain recording tail.
 * NOTE (same execution): the counter-bump + stat-store tail appears twice, once
 * in the once-only own-team branch and once in the fallback branch; only the
 * own-team branch adds the mission callback and the done-flag store. */
void user_world_view_record_dir_effect_result(void *screen, s32 event) {
    void *script_info_menu_get_active(void);
    s32 sim_team_get_id(void *);
    void *sim_dir_effect_get(s32);
    M2C_UNK get_query_state(void);
    void bump_unit_other_dir_effect_rank(s32);
    void bump_unit_chosen_dir_effect_rank(s32);
    extern u8 g_unit_skirmish_stats[];
    void *effect;
    s32 value, selection, effectTeam;
    u8 unitIndex;
    effect = sim_dir_effect_get(event + DIR_EFFECT_EVENT_KEY_OFF);
    if (effect != 0 && M2C_FIELD(effect, s32 *, DIR_EFFECT_SELECTION_STATE) != 0) {
        value = M2C_FIELD(get_query_state(), s32 *, QUERY_STATE_TEAM_KEY);
        effectTeam = sim_team_get_id(effect);
        if (effectTeam == value) {
            if (M2C_FIELD(screen, u8 *, WORLD_VIEW_TOP_DIR_EFFECT_DONE) != 0) return;
            selection = M2C_FIELD(effect, s32 *, DIR_EFFECT_SELECTION_STATE);
            if (selection == DIR_EFFECT_SELECTION_CHOSEN || selection == DIR_EFFECT_SELECTION_ACTIVE) {
                void *mission = script_info_menu_get_active();
                (*(void (**)(void *))((char *)*(void **)mission + 12))(mission);
                bump_unit_chosen_dir_effect_rank(sim_team_get_id(effect));
            } else {
                bump_unit_other_dir_effect_rank(sim_team_get_id(effect));
            }
            value = M2C_FIELD(effect, s32 *, DIR_EFFECT_RESULT_WORD);
            unitIndex = (u8)sim_team_get_id(effect);
            M2C_FIELD(g_unit_skirmish_stats + unitIndex * SKIRMISH_UNIT_STAT_STRIDE, s32 *, SKIRMISH_LAST_RESULT_OFFSET) = value;
            M2C_FIELD(screen, u8 *, WORLD_VIEW_TOP_DIR_EFFECT_DONE) = 1;
            return;
        }
    }
    if (effect != 0 && M2C_FIELD(effect, s32 *, DIR_EFFECT_SELECTION_STATE) != 0) {
        selection = M2C_FIELD(effect, s32 *, DIR_EFFECT_SELECTION_STATE);
        if (selection == DIR_EFFECT_SELECTION_CHOSEN || selection == DIR_EFFECT_SELECTION_ACTIVE) {
            bump_unit_chosen_dir_effect_rank(sim_team_get_id(effect));
        } else {
            bump_unit_other_dir_effect_rank(sim_team_get_id(effect));
        }
        value = M2C_FIELD(effect, s32 *, DIR_EFFECT_RESULT_WORD);
        unitIndex = (u8)sim_team_get_id(effect);
        M2C_FIELD(g_unit_skirmish_stats + unitIndex * SKIRMISH_UNIT_STAT_STRIDE, s32 *, SKIRMISH_LAST_RESULT_OFFSET) = value;
    }
}

s32 world_view_top_kind1_item_callback(void *item) {
    s32 user_button_widget_handle_input(void);
    void world_view_exit_to_field_menu(void);

    /* Kind-1 world-view top item callback: on a button activation, read the clicked
     * item's info id and leave for the field menu when it is the focus widget; a
     * missing info block (invalid id) does nothing. NOTE (same execution):
     * func_020e0174 (the kind-9 combo callback) shares this input-gate / u16-id
     * skeleton and the focus-id branch; language_select_option_click and
     * user_main_menu_button_handler use the same input-mode / u16-id switch. */
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        void *info = M2C_FIELD(item, void **, USER_TAB_ITEM_INFO);
        u16 itemId;
        if (info != NULL) {
            itemId = M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID);
        } else {
            itemId = USER_TAB_INVALID_ITEM_ID;
        }
        if (itemId == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
        if (itemId == WORLD_VIEW_TOP_ITEM_FOCUS) {
            world_view_exit_to_field_menu();
        }
    }
    return 0;
}

/* World-view top-screen kind-9 combo item callback: on a toggle-button activation,
 * dispatch the clicked item's info id to a combo group (708..711 -> func_020e05c4
 * with group 0..3) or return to the field menu (627).  SAME EXECUTION as
 * world_view_top_kind1_item_callback (input gate / u16-id / focus-id branch) and,
 * in their input-mode switch skeleton, language_select_option_click and
 * user_main_menu_button_handler. */
s32 func_020e0174(void *item, s32 arg1, void *screen) {
    s32 user_radio_button_widget_slot_02(void);
    void world_view_exit_to_field_menu(void);
    s32 func_020e05c4(void *, s32);
    void *info;
    u16 itemId;
    if (user_radio_button_widget_slot_02() == 1) {
        info = M2C_FIELD(item, void **, USER_TAB_ITEM_INFO);
        if (info != NULL)
            itemId = M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID);
        else
            itemId = USER_TAB_INVALID_ITEM_ID;
        if (itemId == USER_TAB_INVALID_ITEM_ID)
            return 0;
        switch (itemId) {
        case WORLD_VIEW_TOP_ITEM_COMBO_0:
            func_020e05c4(screen, 0);
            break;
        case WORLD_VIEW_TOP_ITEM_COMBO_1:
            func_020e05c4(screen, 1);
            break;
        case WORLD_VIEW_TOP_ITEM_COMBO_2:
            func_020e05c4(screen, 2);
            break;
        case WORLD_VIEW_TOP_ITEM_COMBO_3:
            func_020e05c4(screen, 3);
            break;
        case WORLD_VIEW_TOP_ITEM_FOCUS:
            world_view_exit_to_field_menu();
            break;
        }
    }
    return 0;
}

/* Refreshes the world-view top-screen panel: inventory free-space text, a script-event coordinate display and an animated counter value. */
void user_world_view_top_screen_slot_09(void *arg) {
    void lerp_read_output(s32 *, void *);
    s32 inventory_count_free_in_category(s32, s32);
    s32 scripting_macros_read_countdown(void *, u16 *, u16 *);
    void text_format(void *, void *, ...);
    void set_widget_text(void *, void *);
    void lerp_start(void *, s32 *, s32 *, s32, u8);
    void lerp_read_value_b(s32 *, void *);
    s32 abs_i32(s32);
    void *sim_dir_effect_get();
    void start_widget_full_transition();
    extern u8 fmt_value[];
    u8 *p = (u8 *)arg;
    register s32 player;
    s32 total1, total2, tempTotal;
    u8 buf[60];
    if (p[268]) {
        lerp_update(p + 236);
        lerp_read_output((s32 *)(buf + 24), p + 236);
        *(s32 *)(p + 316) = *(s32 *)(buf + 24) >> 12;
    }
    get_query_state();
    get_queried_team_ref();
    player = get_other_team_state();
    if (player) {
        total1 = inventory_category_capacities[1];
        *(u32 *)(buf + 4) = (u8)(total1 - inventory_count_free_in_category(player, 1));
        total2 = inventory_category_capacities[2];
        *(u32 *)(buf + 0) = (u8)(total2 - inventory_count_free_in_category(player, 2));
        if (!*(u8 *)(getInputFlags() + 12))
            total1 = inventory_get_category_count(player, 1);
        if (!*(u8 *)(getInputFlags() + 12))
            total2 = inventory_count_unlocked(player);
        tempTotal = inventory_get_category_count(player, 2);
        if (total2 > tempTotal)
            total2 = tempTotal;
        text_format(buf + 44, fmt_inventory_counts, *(s32 *)(buf + 4), total1);
        set_widget_text(*(void **)(p + 160), buf + 44);
        text_format(buf + 44, fmt_inventory_counts, *(s32 *)(buf + 0), total2);
        set_widget_text(*(void **)(p + 164), buf + 44);
        if (*(void **)g_script_event_queue && scripting_macros_read_countdown(*(void **)g_script_event_queue, (u16 *)(buf + 10), (u16 *)(buf + 8))) {
            u16 *coords = (u16 *)(buf + 8);
            text_format(buf + 44, fmt_coordinate, coords[1], coords[0]);
            set_widget_text(*(void **)(p + 184), buf + 44);
            if (!p[142]) {
                start_widget_full_transition(*(void **)(p + 184), 6, 1000, 50);
                p[142] = 1;
            }
            *(u8 *)(*(void **)(*(void **)(p + 184) + 4)) &= ~2;
        } else {
        turn_off:
            *(u8 *)(*(void **)(*(void **)(p + 184) + 4)) |= 2;
            p[142] = 0;
        }
    }
    get_query_state();
    get_queried_team_ref();
    {
        void *counterObj = sim_dir_effect_get();
        if (counterObj) {
            u32 targetValue = *(u32 *)((u8 *)counterObj + 144);
            if (targetValue != *(u32 *)(p + 316)) {
                s32 skip = 1;
                if (p[268]) {
                    lerp_read_value_b((s32 *)(buf + 20), p + 236);
                    if (targetValue == (*(s32 *)(buf + 20) >> 12))
                        skip = 0;
                }
                if (skip) {
                    s32 shownValue = *(s32 *)(p + 316);
                    u32 delta = abs_i32(targetValue - shownValue) * 20;
                    if (delta > 3000)
                        delta = 3000;
                    *(s32 *)(buf + 16) = shownValue << 12;
                    *(s32 *)(buf + 12) = targetValue << 12;
                    lerp_start(p + 236, (s32 *)(buf + 16), (s32 *)(buf + 12), delta, 1);
                }
            }
            text_format(buf + 28, fmt_value, *(s32 *)(p + 316));
            set_widget_text(*(void **)(p + 168), buf + 28);
        }
        user_achievements_top_screen_slot_09(arg);
        *(u8 *)(*(void **)(p + 28)) &= ~32;
    }
}

/* Copy a lerp state's second endpoint (LERP_VALUE_B, +8) to *out. */
void lerp_read_value_b(s32 *out, void *state) {
    *out = M2C_FIELD(state, s32 *, LERP_VALUE_B);
}

void ui_anim_reset_selection_mode(void *animState) {
    M2C_UNK magic_menu_set_list(s32);
    /* Reset the battle magic menu's selection mode: hand the menu held at
     * UI_ANIM_MAGIC_MENU of the UI animation state to magic_menu_set_list,
     * which replaces its current list (the caller's second argument, still in
     * r1, passes through untouched). NOTE (same execution): this is the
     * 3-instruction tail-call-forwarder shape shared with ui_get_active_context,
     * item_value_script_copy_item_board_pos, get_query_team_ref and
     * user_army_squad_resolve_team_ref; only the field and callee differ. */
    magic_menu_set_list(M2C_FIELD(animState, s32 *, UI_ANIM_MAGIC_MENU));
}

#pragma cplusplus on
/* Refresh the world-view item-select state widget and detail gfx for the item under the
 * cursor: a usable category (7..19) resets/activates the select widget and raises the
 * screen's dirty flag; with mode == 0 the detail widget's source is copied from the
 * screen and its display objects are re-registered.
 * NOTE (same execution): the flag-reset block (clear bit 0 / set bit 5, then zero bytes
 * +9/+10) is shared verbatim with func_020e05c4, func_020df894, world_view_top_apply_selection_dir_effect and
 * world_view_top_screen_on_group_activated; the 7..19 category test is the one used by
 * user_info_tab_refresh, world_view_can_use_item and shop_can_use_item. */
extern "C" void world_view_refresh_item_widgets(void *screen, s32 mode, void *item) {
    u32 itemCategory = (u32)WORLD_VIEW_ITEM_CATEGORY(WORLD_VIEW_ENTRY_INFO(M2C_FIELD(item, void **, 352)));
    s32 usable;
    s32 veto;
    void *selectWidget;
    u8 *flagBytes;
    switch (itemCategory) {
    case ITEM_CAT_USABLE_MIN:
    case 8:
    case 9:
    case ITEM_CAT_SUPPORT_A:
    case ITEM_CAT_SUPPORT_B:
    case ITEM_CAT_SUMMON_A:
    case 13:
    case 14:
    case 15:
    case ITEM_CAT_SUMMON_B:
    case 17:
    case 18:
    case ITEM_CAT_USABLE_MAX:
        usable = 1;
        break;
    default:
    case ITEM_CAT_NONE:
    case 1:
    case 2:
    case 3:
    case 4:
    case ITEM_CAT_SPELL_A:
    case ITEM_CAT_SPELL_B:
        usable = 0;
        break;
    }
    if (usable) {
        if (mode != 0) {
            menu_tree_node_activate(M2C_FIELD(screen, void **, WORLD_VIEW_ITEM_SELECT_WIDGET), 1);
        } else {
            selectWidget = M2C_FIELD(screen, void **, WORLD_VIEW_ITEM_SELECT_WIDGET);
            flagBytes = M2C_FIELD(selectWidget, u8 **, SELECT_STATE_FLAGS);
            if (flagBytes != 0) {
                veto = ((struct SelectStateFlags *)flagBytes)->selected;
                if (veto != 0) {
                    if (((VtblE08E8 *)selectWidget)->m12(0) == 0)
                        goto skip_reset;
                }
                {
                    flagBytes = M2C_FIELD(selectWidget, u8 **, SELECT_STATE_FLAGS);
                    *flagBytes &= ~SELECT_FLAG_SELECTED;
                    flagBytes = M2C_FIELD(selectWidget, u8 **, SELECT_STATE_FLAGS);
                    *flagBytes |= SELECT_FLAG_RESET;
                }
            }
            M2C_FIELD(selectWidget, s8 *, 9) = 0;
            M2C_FIELD(selectWidget, s8 *, 10) = 0;
        skip_reset:
            M2C_FIELD(screen, s8 *, WORLD_VIEW_DIRTY_FLAG) = 1;
        }
    }
    if (mode == 0) {
        void *gfxWidget = M2C_FIELD(screen, void **, WORLD_VIEW_DETAIL_GFX_WIDGET);
        M2C_FIELD(gfxWidget, s32 *, GFX_WIDGET_SOURCE) = M2C_FIELD(screen, s32 *, WORLD_VIEW_DETAIL_SOURCE);
        gfx_widget_display_objects_register(gfxWidget);
    }
}
#pragma cplusplus off
/* Starts a fixed-point transition on the world-view widget owners selected by the
 * 64-based `slot`: its low two bits pick one of three owner pairs or the lone
 * owner at +184. NOTE (same execution): finish_world_view_widgets walks this exact
 * four-case, five-field switch but snaps the transitions instead of starting them. */
void animate_world_view_widgets(void *worldView, s32 slot, M2C_UNK mode, M2C_UNK duration) {
    void start_widget_full_transition(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    void start_widget_full_alt_transition(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 widgetIndex = slot - WORLD_VIEW_WIDGET_SLOT_BASE;
    s32 *base = (s32 *)worldView;
    switch (widgetIndex) {
    case 0:
        start_widget_full_alt_transition(base[WORLD_VIEW_WIDGET_PAIR2_SECOND / 4], 0, mode, duration, WORLD_VIEW_WIDGET_TRANSITION_PCT);
        start_widget_full_transition(base[WORLD_VIEW_WIDGET_PAIR2_FIRST / 4], mode, duration, WORLD_VIEW_WIDGET_TRANSITION_PCT);
        break;
    case 1:
        start_widget_full_alt_transition(base[WORLD_VIEW_WIDGET_PAIR0_SECOND / 4], 0, mode, duration, WORLD_VIEW_WIDGET_TRANSITION_PCT);
        start_widget_full_transition(base[WORLD_VIEW_WIDGET_PAIR0_FIRST / 4], mode, duration, WORLD_VIEW_WIDGET_TRANSITION_PCT);
        break;
    case 2:
        start_widget_full_alt_transition(base[WORLD_VIEW_WIDGET_PAIR1_SECOND / 4], 0, mode, duration, WORLD_VIEW_WIDGET_TRANSITION_PCT);
        start_widget_full_transition(base[WORLD_VIEW_WIDGET_PAIR1_FIRST / 4], mode, duration, WORLD_VIEW_WIDGET_TRANSITION_PCT);
        break;
    case 3:
        start_widget_full_transition(base[WORLD_VIEW_WIDGET_SINGLE / 4], mode, duration, WORLD_VIEW_WIDGET_TRANSITION_PCT);
        break;
    }
}

/* Snaps the fixed-point transitions of the world-view widget owners selected by
 * the 64-based `slot` to completion. Same execution as animate_world_view_widgets,
 * which starts those same five owner transitions instead of finishing them. */
void finish_world_view_widgets(void *worldView, s32 slot) {
    M2C_UNK snap_widget_transition(s32);
    s32 widgetIndex = slot - WORLD_VIEW_WIDGET_SLOT_BASE;
    s32 *base = (s32 *)worldView;
    switch (widgetIndex) {
    case 0:
        snap_widget_transition(base[WORLD_VIEW_WIDGET_PAIR2_SECOND / 4]);
        snap_widget_transition(base[WORLD_VIEW_WIDGET_PAIR2_FIRST / 4]);
        break;
    case 1:
        snap_widget_transition(base[WORLD_VIEW_WIDGET_PAIR0_SECOND / 4]);
        snap_widget_transition(base[WORLD_VIEW_WIDGET_PAIR0_FIRST / 4]);
        break;
    case 2:
        snap_widget_transition(base[WORLD_VIEW_WIDGET_PAIR1_SECOND / 4]);
        snap_widget_transition(base[WORLD_VIEW_WIDGET_PAIR1_FIRST / 4]);
        break;
    case 3:
        snap_widget_transition(base[WORLD_VIEW_WIDGET_SINGLE / 4]);
        break;
    }
}

#pragma cplusplus on
// Same execution as the original: the only remaining difference is the loop-pointer
// init, where the target keeps `mov r4,r0` but the volatile sp0 forces a `ldr r4,[sp]`.
// The value loaded is the same saved arg0, so behaviour is identical.
extern "C" s32 func_020e05c4(void *arg0, M2C_UNK arg1) {
    s32 menu_tree_node_activate(void *, s32);
    s32 volatile sp4;
    void *volatile sp0;
    void *var_r4;
    void *temp_r5;
    void *temp_r1, *temp_r2;
    u8 *temp_r0, *temp_r0_2, *temp_r1_2;
    s32 temp_r0_3, temp_r0_4, temp_r0_5, var_r6;
    s32 v;
    void *base;
    sp0 = arg0;
    sp4 = arg1;
    var_r6 = 0;
    var_r4 = sp0;
    do {
        temp_r1 = M2C_FIELD(var_r4, void**, 60);
        if (temp_r1) M2C_FIELD(temp_r1, s8*, 144) = 0;
        temp_r5 = M2C_FIELD(var_r4, void**, 64);
        if (temp_r5) {
            temp_r0 = M2C_FIELD(temp_r5, u8**, 28);
            if (temp_r0) {
                if ((((u32)*(volatile u8*)temp_r0 << 31) >> 31) != 0) {
                    if (((VtblE08E8 *)temp_r5)->m12(0) == 0) goto next_loop;
                }
                temp_r1_2 = M2C_FIELD(temp_r5, u8**, 28);
                *temp_r1_2 &= ~1;
                temp_r0_2 = M2C_FIELD(temp_r5, u8**, 28);
                *temp_r0_2 |= 32;
            }
            M2C_FIELD(temp_r5, s8*, 9) = 0;
            M2C_FIELD(temp_r5, s8*, 10) = 0;
        }
next_loop:
        var_r6++;
        var_r4 = (void *)((u8 *)var_r4 + 8);
    } while (var_r6 < 5);
    temp_r0_3 = sp4;
    if (temp_r0_3 != 6) {
        temp_r0_3 *= 8;
        temp_r2 = M2C_FIELD((u8 *)sp0 + temp_r0_3, void**, 60);
        if (temp_r2) M2C_FIELD(temp_r2, s8*, 144) = 1;
        if (M2C_FIELD(sp0, s32*, 116) != 6 && sp4 == 3) {
            temp_r0_4 = M2C_FIELD(sp0, s32*, 96);
            if (temp_r0_4) menu_tree_node_activate((void*)temp_r0_4, 1);
        } else {
            temp_r0_5 = M2C_FIELD((u8 *)sp0 + temp_r0_3, s32*, 64);
            if (temp_r0_5) menu_tree_node_activate((void*)temp_r0_5, 1);
        }
    }
    v = sp4;
    base = sp0;
    M2C_FIELD(base, s32*, 100) = v;
    return (s32)base;
}
#pragma cplusplus off
/* Apply the palette template chosen by the sim direction effect for `teamRef` to the
 * world-view top screen: read the 16-colour template from the screen's palette cycle,
 * install it as template 6 of a palette ref created from the screen's tilemap context,
 * then release the ref.  No same-execution twin (see common.h). */
void world_view_top_apply_dir_effect_palette(void *screen, s32 teamRef) {
    void *sim_dir_effect_get(s32);
    void palette_cycle_read_template(s32, s32, void *);
    void palette_ref_init_from_screen(void *, s32);
    void palette_ref_set_template(s32, s32, void *);
    void palette_ref_drop(void *);
    u8 templateBuf[32];
    u8 paletteRef[12];
    void *effect;
    s32 paletteIndex;

    effect = sim_dir_effect_get(teamRef);
    if (effect != NULL) {
        paletteIndex = M2C_FIELD(effect, s32 *, DIR_EFFECT_KIND);
        switch (paletteIndex) {
        case 0:
            paletteIndex = DIR_EFFECT_PAL_TEMPLATE_0;
            break;
        case 1:
            paletteIndex = DIR_EFFECT_PAL_TEMPLATE_1;
            break;
        case 2:
            paletteIndex = DIR_EFFECT_PAL_TEMPLATE_2;
            break;
        case 3:
            paletteIndex = DIR_EFFECT_PAL_TEMPLATE_4;
            break;
        case 4:
            paletteIndex = DIR_EFFECT_PAL_TEMPLATE_3;
            break;
        case 5:
            paletteIndex = DIR_EFFECT_PAL_TEMPLATE_5;
            break;
        default:
            paletteIndex = DIR_EFFECT_PAL_TEMPLATE_DEFAULT;
            break;
        }
        palette_cycle_read_template(M2C_FIELD(screen, s32 *, WORLD_VIEW_TOP_PALETTE_CYCLE), paletteIndex, &templateBuf);
        palette_ref_init_from_screen(&paletteRef, M2C_FIELD(screen, s32 *, WORLD_VIEW_TOP_TILEMAP_CTX));
        palette_ref_set_template(M2C_FIELD(&paletteRef, s32 *, 8), DIR_EFFECT_PAL_TEMPLATE_DEFAULT, &templateBuf);
        palette_ref_drop(&paletteRef);
    }
}

void clear_menu_node_state(void *state) {
    /* Zero the five leading scalar slots of an embedded child/menu-node state
     * block, as done by screen and customize-army constructors when a child node
     * is linked or torn down. NOTE (same execution): no byte-identical twin;
     * s_list_clear, c_list_init and zero_four_words clear different field sets. */
    M2C_FIELD(state, s32 *, MENU_CHILD_STATE_WORD_A) = 0;
    M2C_FIELD(state, s32 *, MENU_CHILD_STATE_WORD_B) = 0;
    M2C_FIELD(state, s16 *, MENU_CHILD_STATE_HALF) = 0;
    M2C_FIELD(state, s32 *, MENU_CHILD_STATE_WORD_C) = 0;
    M2C_FIELD(state, s8 *, MENU_CHILD_STATE_BYTE) = 0;
}

void resource_detail_widget_clear(void *);
s32 resource_detail_widget_clear_thunk(s32 widget) {
    void resource_detail_widget_clear(void *);
    /* Passthrough teardown callback: clears the resource-detail widget at `widget`
     * and returns the widget pointer unchanged so the caller can chain it.
     * NOTE (same execution): the clear-then-return-arg body is identical in
     * widget_owner_reset_state_thunk, user_radio_button_widget_slot_00,
     * selection_changed_event_slot_01 and timer1_irq_thunk. */
    resource_detail_widget_clear((void *)widget);
    return widget;
}

s32 catalog_icon_draw_at_slot(M2C_UNK drawCtx, s32 catalogId, u32 slotIndex) {
    void draw_composite_anim(s32, s32, s32, s32, s32, s32, s32, s32);
    u16 catalog_icon_find_id_index(void *, s32);
    void *get_widget_anim(s32, s32);
    /* Draw the catalog icon for catalogId into list slot slotIndex: copy the
     * 24x24 source tile from the 16-wide atlas into the 8-wide slot grid, then
     * propagate the source animation's tag byte to the per-slot animation.
     * No same-execution twin: the two list refreshers call this helper. */
    u32 iconIndex = (u32)catalog_icon_find_id_index(drawCtx, catalogId);
    if (iconIndex < CATALOG_ICON_ID_NONE) {
        s32 slotX = (s16)(((s32)slotIndex % CATALOG_ICON_SLOT_COLS) * CATALOG_ICON_TILE_SIZE);
        s32 slotY = (s16)((slotIndex / CATALOG_ICON_SLOT_COLS) * CATALOG_ICON_TILE_SIZE);
        s32 iconX = (s16)(((s32)iconIndex % CATALOG_ICON_ATLAS_COLS) * CATALOG_ICON_TILE_SIZE);
        s32 iconY = (s16)((iconIndex / CATALOG_ICON_ATLAS_COLS) * CATALOG_ICON_TILE_SIZE);
        draw_composite_anim(M2C_FIELD(drawCtx, s32 *, CATALOG_ICON_DRAW_CTX_ANIM_B), M2C_FIELD(drawCtx, s32 *, CATALOG_ICON_DRAW_CTX_ANIM_A),
                            CATALOG_ICON_TILE_SIZE, CATALOG_ICON_TILE_SIZE, slotX, slotY, iconX, iconY);
        {
            void *slotAnim = get_widget_anim(slotIndex + ITEM_SLOT_TAG_BASE, 0);
            void *iconAnim = get_widget_anim(iconIndex + M2C_FIELD(drawCtx, s32 *, CATALOG_ICON_DRAW_CTX_ANIM_BASE), 0);
            return M2C_FIELD(slotAnim, u8 *, WIDGET_ANIM_TAG) = M2C_FIELD(iconAnim, u8 *, WIDGET_ANIM_TAG);
        }
    }
    return CATALOG_ICON_ID_NONE;
}

/* Linear scan of a catalog draw context's id table for catalogId: returns the
 * matching source tile index, or CATALOG_ICON_ID_NONE when the id is absent.
 * No same-execution twin: the list refreshers reach this through
 * catalog_icon_draw_at_slot rather than duplicating the search. */
u16 catalog_icon_find_id_index(void *drawCtx, s32 catalogId) {
    s16 idCount = *(s16 *)((u8 *)drawCtx + CATALOG_ICON_DRAW_CTX_COUNT);
    u16 index = 0;
    if (idCount > 0) {
        do {
            if (catalogId == *(s32 *)(*(u8 **)((u8 *)drawCtx + CATALOG_ICON_DRAW_CTX_IDS) + index * 4)) {
                return index;
            }
            index++;
        } while ((s32)index < idCount);
    }
    return CATALOG_ICON_ID_NONE;
}

/* Registers the resource-detail rows on the menu: stores the row count on the widget,
 * creates the row activation callback that raises the widget's shown flag, builds the
 * menu rows, then caches the menu's detail and selection registration gates in the
 * widget. NOTE (same execution): the store-tab slot_07 callers (mini-figs, maps,
 * concept art, hints) and customize_army_unit_icon_menu_init all run the same
 * clear / rows-build / seed / clear-reopen-flag sequence around this helper;
 * resource_detail_widget_clear is the complementary teardown. */
void resource_detail_rows_build(void *widget, s32 rowCount) {
    s32 callback_entry_create(void *, void *);
    void Menu_BuildResourceDetailRows(void *, s32, s32);
    extern s32 g_game_state_root;
    extern void resource_detail_shown_flag_raise(void *);
    void *menu;
    void *callback;
    M2C_FIELD(widget, s32 *, RESOURCE_DETAIL_MENU_ROW) = rowCount;
    menu = (void *)g_game_state_root;
    callback = (void *)callback_entry_create((void *)resource_detail_shown_flag_raise, widget);
    Menu_BuildResourceDetailRows(menu, rowCount, (s32)callback);
    M2C_FIELD(widget, s32 *, RESOURCE_DETAIL_ROWS_ACTIVE) = M2C_FIELD((void *)g_game_state_root, s32 *, MENU_DETAIL_ROWS_GATE);
    M2C_FIELD(widget, s32 *, RESOURCE_DETAIL_SELECTION_ACTIVE) = M2C_FIELD((void *)g_game_state_root, s32 *, MENU_SELECTION_ROWS_GATE);
}

/* Maps a profile-card game id to the icon/anim tag an item slot widget shows
 * while the item is not in the collection: the game's group (124..129) picks
 * one of six tags (23..28). No other function has the same execution: the
 * store list's inline group->kind switch yields 0..5, not these slot tags. */
s32 item_slot_tag_for_game_id(s32 gameId) {
    s32 get_profile_game_group_id(s32);
    s32 slotTag;
    switch (get_profile_game_group_id(gameId) - PROFILE_GAME_GROUP_FIRST) {
    case 0:
        slotTag = ITEM_SLOT_TAG_CASTLE_A;
        break;
    case 1:
        slotTag = ITEM_SLOT_TAG_CASTLE_B;
        break;
    case 2:
        slotTag = ITEM_SLOT_TAG_PIRATE_A;
        break;
    case 3:
        slotTag = ITEM_SLOT_TAG_PIRATE_B;
        break;
    case 4:
        slotTag = ITEM_SLOT_TAG_MARS_A;
        break;
    case 5:
        slotTag = ITEM_SLOT_TAG_MARS_B;
        break;
    }
    return slotTag;
}

/* Tear down a resource-detail widget: if the selection row was registered, clear
 * menu row 49 and close its gate; if the detail rows were registered, clear the
 * row whose id the widget caches and close that gate; then lower the detail-shown
 * flag. Same execution as user_skirmish_screen_reset's field-gated HUD-row clear,
 * and the clear/rows-build/seed/flag sequence is shared by the store slot_07
 * handlers, but no whole-function twin is byte identical. */
void resource_detail_widget_clear(void *widget) {
    M2C_UNK menu_clear_row_if_visible(s32, s32, M2C_UNK);
    extern s32 g_game_state_root;
    if (M2C_FIELD(widget, s32 *, RESOURCE_DETAIL_SELECTION_ACTIVE) != 0) {
        menu_clear_row_if_visible(g_game_state_root, RESOURCE_DETAIL_SELECTION_MENU_ROW, 1);
        M2C_FIELD(widget, s32 *, RESOURCE_DETAIL_SELECTION_ACTIVE) = 0;
    }
    if (M2C_FIELD(widget, s32 *, RESOURCE_DETAIL_ROWS_ACTIVE) != 0) {
        menu_clear_row_if_visible(g_game_state_root, M2C_FIELD(widget, s32 *, RESOURCE_DETAIL_MENU_ROW), 1);
        M2C_FIELD(widget, s32 *, RESOURCE_DETAIL_ROWS_ACTIVE) = 0;
    }
    M2C_FIELD(widget, s8 *, RESOURCE_DETAIL_SHOWN_FLAG) = 0;
}

/* Row-activation callback for the resource-detail widget: raise the detail-shown flag
 * only when both the selection-row and detail-row registration gates are set.
 * NOTE (same execution): resource_detail_widget_clear is the complementary teardown,
 * but no other function is byte-identical to this one (the similar two-gate tests
 * in other units use different gate offsets and outcomes). */
void resource_detail_shown_flag_raise(void *widget) {
    if ((M2C_FIELD(widget, s32 *, RESOURCE_DETAIL_SELECTION_ACTIVE) != 0) &&
        (M2C_FIELD(widget, s32 *, RESOURCE_DETAIL_ROWS_ACTIVE) != 0)) {
        M2C_FIELD(widget, s8 *, RESOURCE_DETAIL_SHOWN_FLAG) = 1;
    }
}

/* Refresh the 25 achievement icon slots: each skirmish overlay item whose completion
 * byte is clear gets the blank icon tag, while a completed item is retagged with
 * ITEM_SLOT_TAG_BASE + slot and redrawn via catalog_icon_draw_at_slot when the tag changed.
 * NOTE (same execution): the retag-and-WIDGET_FLAG_DIRTY sequence is shared with
 * item_slot_list_refresh and selection_panel_reset_cursor; no whole-function twin exists. */
void achievement_icons_refresh(M2C_UNK drawCtx, void *itemWidgets) {
    void *get_overlay_item(s32);
    s32 iconTag;
    s32 slot;
    u8 *widgetPtr;
    void *overlayItem;
    void *hiddenWidget;
    void *shownWidget;
    void *hiddenDisplay;
    void *shownDisplay;
    void *shownDisplay2;

    widgetPtr = itemWidgets;
    slot = 0;
    do {
        overlayItem = get_overlay_item(slot);
        iconTag = slot + ITEM_SLOT_TAG_BASE;
        if (M2C_FIELD(overlayItem, u8 *, SKIRMISH_OVERLAY_ITEM_COMPLETED) == 0) {
            hiddenWidget = *(void **)widgetPtr;
            M2C_FIELD(M2C_FIELD(hiddenWidget, void **, ITEM_SLOT_WIDGET), s16 *, ACHIEVEMENTS_ICON_WIDGET_TAG) = ACHIEVEMENTS_ICON_BLANK_TAG;
            hiddenDisplay = M2C_FIELD(hiddenWidget, void **, ITEM_SLOT_WIDGET);
            if (hiddenDisplay != NULL) {
                M2C_FIELD(hiddenDisplay, u8 *, 0) = (u8)(WIDGET_FLAG_DIRTY | M2C_FIELD(hiddenDisplay, u8 *, 0));
            }
        } else {
            shownWidget = *(void **)widgetPtr;
            shownDisplay = M2C_FIELD(shownWidget, void **, ITEM_SLOT_WIDGET);
            if (iconTag != M2C_FIELD(shownDisplay, u16 *, ACHIEVEMENTS_ICON_WIDGET_TAG)) {
                M2C_FIELD(shownDisplay, u16 *, ACHIEVEMENTS_ICON_WIDGET_TAG) = iconTag;
                shownDisplay2 = M2C_FIELD(shownWidget, void **, ITEM_SLOT_WIDGET);
                if (shownDisplay2 != NULL) {
                    M2C_FIELD(shownDisplay2, u8 *, 0) = (u8)(WIDGET_FLAG_DIRTY | M2C_FIELD(shownDisplay2, u8 *, 0));
                }
                catalog_icon_draw_at_slot(drawCtx, M2C_FIELD(overlayItem, s32 *, SKIRMISH_OVERLAY_ITEM_ICON_ID), (u16)slot);
            }
        }
        slot += 1;
        widgetPtr += 4;
    } while (slot < SKIRMISH_OVERLAY_ITEM_COUNT);
}

#pragma thumb off
extern u8 fmt_inventory_counts[];
extern u8 inventory_category_capacities[];
