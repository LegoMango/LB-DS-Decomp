/* 36 functions from 0x020BC1DC to 0x020BD1A8 (main), found by ds-decomp. */
#include "common.h"

typedef struct BCFlags {
    unsigned char bit0 : 1;
    unsigned char bit1 : 1;
    unsigned char bit2 : 1;
} BCFlags;

void language_select_apply(void *, s32);

#pragma cplusplus on
class BCNode {
public:
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual BCNode *next();
};
#pragma cplusplus off

#pragma thumb on

void client_lobby_save_check_dispatch(void *);
void client_lobby_save_check_dialog_callback(void *, s32);

#pragma thumb on
void user_language_select_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free();
    extern M2C_UNK g_language_select_text_path;
    TextBuffer titleText;

    /* Load the "UI\\FE\\LanguageSelect.bin" title into a stack text buffer, install
     * it on the item object, then free the buffer. NOTE (same execution): the
     * title-install slot_06 hooks of the other user screens (user_profile_select_slot_06,
     * user_store_hints_slot_06, user_cheat_keyboard_screen_slot_06) run this identical
     * body with their own path strings. */
    text_load_from_string((M2C_UNK *)&titleText, &g_language_select_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

/* Build the client-lobby item menu after a save check: raise the screen's menu-node
 * setup flag, initialise a dialog with the item-menu message, build the slot-22 item
 * menu from it, cache the result as the screen's child node and free the dialog's two
 * text buffers. NOTE (same execution): the dialog-init / message-id / text-free tail
 * matches item_detail_open_select_dialog and show_message_dialog, but the item-menu
 * build and screen caching here are unique, so there is no byte-identical twin. */
void client_lobby_item_menu_setup(void *screen) {
    M2C_UNK dialog_init(M2C_UNK *, void *, s32);
    s32 build_item_menu_slot22(M2C_UNK *);
    M2C_UNK text_free(s32);
    M2C_UNK dialogText2[3];
    M2C_UNK dialogText[4];
    M2C_UNK dialog[11];

    M2C_FIELD(screen, s8 *, MENU_NODE_FLAG_40) = 1;
    dialog_init(dialog, screen, DIALOG_MSG_NONE);
    M2C_FIELD(dialog, s16 *, DIALOG_MESSAGE_ID) = CLIENT_LOBBY_ITEM_MENU_MSG_ID;
    M2C_FIELD(screen, s32 *, MENU_NODE_CHILD) = build_item_menu_slot22(dialog);
    text_free((s32)dialogText2);
    text_free((s32)dialogText);
}

/* After language select, load catalog object/blueprint list 1, then dispatch on
 * the battle-saves signature result: build the client-lobby item menu (2), show
 * a message dialog (3), ask over the default background before splashing (1), or
 * splash straight away (0). NOTE (same execution): the switch-and-splash tail is
 * shared with user_format_dialog_slot_09 (the format-dialog variant); no
 * byte-identical twin. */
void client_lobby_save_check_dispatch(void *screen) {
    M2C_UNK get_catalog_object(M2C_UNK);
    M2C_UNK catalog_get_blueprint_list(M2C_UNK);
    u32 func_0204b248();
    M2C_UNK show_message_dialog(void *, M2C_UNK);
    u32 show_default_bg_dialog(void *);
    M2C_UNK show_splash_and_mark_dirty(void *, M2C_UNK);

    get_catalog_object(1);
    catalog_get_blueprint_list(1);
    switch (func_0204b248()) {
    case 2:
        client_lobby_item_menu_setup(screen);
        break;
    case 3:
        show_message_dialog(screen, (M2C_UNK)&client_lobby_save_check_dialog_callback);
        break;
    case 1:
        if (show_default_bg_dialog(screen) == 0) {
            show_splash_and_mark_dirty(screen, 0);
        }
        break;
    case 0:
        show_splash_and_mark_dirty(screen, 0);
        break;
    }
}

#pragma thumb on
/* Callback for the client-lobby save-check message dialog: once the dialog
 * closes, show the WB splash on the item view and validate every save slot.
 * NOTE (same execution): no other function has an identical body. */
void client_lobby_save_check_dialog_callback(void *itemView, s32 dialogResult) {
    M2C_UNK show_splash_and_mark_dirty(void *, M2C_UNK);
    show_splash_and_mark_dirty(itemView, dialogResult);
}

#pragma optimize_for_size on
#pragma cplusplus on
/*
 * Reuses or creates the legal screen's "UI/BlackBG" background menu effect,
 * assigns its text and links its menu nodes under parent with mode-0 compare
 * events. The four-level {next, menu_tree_compare, next} walk has the same
 * execution as splash_effect_create, get_or_create_item28_screen, hellbent_splash_effect_create,
 * splash_wb_effect_create, menu_item_create_and_link and the other create-and-link
 * helpers; only the cached slot, effect size/type, text, the +68 field
 * initializer and the tail differ, so none has identical execution to this one.
 */
extern "C" M2C_UNK legal_splash_effect_create(void *parent) {
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK menu_tree_link_tail(s32, s32, M2C_UNK);
    s32 get_or_create_item19_screen(M2C_UNK);
    M2C_UNK ui_effect_set_panel_text(s32, M2C_UNK *);
    void *legal_bg_effect_init(void *);
    M2C_UNK menu_tree_compare(void **, void *, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK data_0214cc7c;   /* effect vtable table */
    extern M2C_UNK data_0214cc9c;   /* "UI/BlackBG" text */
    extern M2C_UNK g_item_objects;
    M2C_UNK textBuf[3];
    M2C_UNK expanded0;
    M2C_UNK expanded10;
    M2C_UNK expanded2;
    M2C_UNK expanded3;
    M2C_UNK expanded4;
    M2C_UNK expanded5;
    M2C_UNK expanded6;
    M2C_UNK expanded7;
    M2C_UNK expanded8;
    M2C_UNK expanded9;
    s32 tailNode;
    void **src1;
    void **src2;
    void **src3;
    void *dst1Null;
    void *dst2Null;
    void *dst3Null;
    void *dst1;
    void *dst2;
    void *dst3;
    void *dst3b;
    void *dst2b;
    void *dst3c;
    void *newEffect;

    newEffect = M2C_FIELD(&g_item_objects, void **, ITEM_VIEW_LEGAL_BG_SLOT);
    if (newEffect == NULL) {
        newEffect = effect_alloc(104, &data_0214cc7c, 194);
        if (newEffect != NULL) {
            newEffect = legal_bg_effect_init(newEffect);
        }
    } else {
        M2C_FIELD(newEffect, s32 *, 68) = get_or_create_item19_screen(0);
    }
    text_load_from_string(textBuf, &data_0214cc9c);
    ui_effect_set_panel_text(M2C_FIELD(newEffect, s32 *, 68), textBuf);
    if (M2C_FIELD(newEffect, u8 *, 16) == 0) {
        expanded0 = 1;
    } else {
        expanded0 = 0;
    }
    menu_tree_compare((void **)parent, newEffect, expanded0, 0);
    if (((BCNode *)newEffect)->next() == 0) {

    } else if (parent != NULL) {
        src1 = (void **)((BCNode *)parent)->next();
        dst1 = ((BCNode *)newEffect)->next();
        if (M2C_FIELD(dst1, u8 *, 16) == 0) {
            expanded5 = 1;
        } else {
            expanded5 = 0;
        }
        menu_tree_compare(src1, dst1, expanded5, 0);
        if (((BCNode *)dst1)->next() != 0) {
            if (src1 != NULL) {
                src2 = (void **)((BCNode *)src1)->next();
                dst2 = ((BCNode *)dst1)->next();
                if (M2C_FIELD(dst2, u8 *, 16) == 0) {
                    expanded6 = 1;
                } else {
                    expanded6 = 0;
                }
                menu_tree_compare(src2, dst2, expanded6, 0);
                if (((BCNode *)dst2)->next() != 0) {
                    if (src2 != NULL) {
                        src3 = (void **)((BCNode *)src2)->next();
                        dst3 = ((BCNode *)dst2)->next();
                        if (M2C_FIELD(dst3, u8 *, 16) == 0) {
                            expanded7 = 1;
                        } else {
                            expanded7 = 0;
                        }
                        menu_tree_compare(src3, dst3, expanded7, 0);
                        if (((BCNode *)dst3)->next() != 0) {
                            if (src3 != NULL) {
                                tailNode = (s32)((BCNode *)dst3)->next();
                                menu_tree_link_tail(tailNode, (s32)((BCNode *)src3)->next(), 0);
                            } else {
                                menu_tree_link_tail((s32)((BCNode *)dst3)->next(), 0, 0);
                            }
                        }
                    } else {
                        dst3b = ((BCNode *)dst2)->next();
                        if (M2C_FIELD(dst3b, u8 *, 16) == 0) {
                            expanded8 = 1;
                        } else {
                            expanded8 = 0;
                        }
                        menu_tree_compare((void **)NULL, dst3b, expanded8, 0);
                        if (((BCNode *)dst3b)->next() == 0) {

                        } else {
                            menu_tree_link_tail((s32)((BCNode *)dst3b)->next(), 0, 0);
                        }
                    }
                }
            } else {
                dst2b = ((BCNode *)dst1)->next();
                if (M2C_FIELD(dst2b, u8 *, 16) == 0) {
                    expanded9 = 1;
                } else {
                    expanded9 = 0;
                }
                menu_tree_compare((void **)NULL, dst2b, expanded9, 0);
                if (((BCNode *)dst2b)->next() != 0) {
                    dst3c = ((BCNode *)dst2b)->next();
                    if (M2C_FIELD(dst3c, u8 *, 16) == 0) {
                        expanded10 = 1;
                    } else {
                        expanded10 = 0;
                    }
                    menu_tree_compare((void **)NULL, dst3c, expanded10, 0);
                    if (((BCNode *)dst3c)->next() != 0) {
                        menu_tree_link_tail((s32)((BCNode *)dst3c)->next(), 0, 0);
                    }
                }
            }
        }
    } else {
        dst1Null = ((BCNode *)newEffect)->next();
        if (M2C_FIELD(dst1Null, u8 *, 16) == 0) {
            expanded2 = 1;
        } else {
            expanded2 = 0;
        }
        menu_tree_compare((void **)NULL, dst1Null, expanded2, 0);
        if (((BCNode *)dst1Null)->next() != 0) {
            dst2Null = ((BCNode *)dst1Null)->next();
            if (M2C_FIELD(dst2Null, u8 *, 16) == 0) {
                expanded3 = 1;
            } else {
                expanded3 = 0;
            }
            menu_tree_compare((void **)NULL, dst2Null, expanded3, 0);
            if (((BCNode *)dst2Null)->next() != 0) {
                dst3Null = ((BCNode *)dst2Null)->next();
                if (M2C_FIELD(dst3Null, u8 *, 16) == 0) {
                    expanded4 = 1;
                } else {
                    expanded4 = 0;
                }
                menu_tree_compare((void **)NULL, dst3Null, expanded4, 0);
                if (((BCNode *)dst3Null)->next() != 0) {
                    menu_tree_link_tail((s32)((BCNode *)dst3Null)->next(), 0, 0);
                }
            }
        }
    }

    text_free(textBuf);
    return (M2C_UNK)newEffect;
}
#pragma cplusplus off
/* Apply a language choice made on the language-select screen: clear the screen's
 * MENU_NODE_STATE_FLAG_2 state flag, install the chosen GameLanguage's message
 * archive, then refresh the front-end text-overlay icons, arranging for the
 * client-lobby save check to run when the deferred icon file load completes.
 * NOTE (same execution): the state-flag clear + deferred-callback + icon-refresh
 * skeleton is shared with user_legal_slot_12 (which clears the same bit but arms
 * a timer) and the movie-screen skip handler; none is a byte-identical twin. */
void language_select_apply(void *screen, M2C_UNK language) {
    s32 callback_entry_create(M2C_UNK *, void *, M2C_UNK);
    M2C_UNK set_game_language(M2C_UNK);
    M2C_UNK text_overlay_set_icons(M2C_UNK, s32);
    extern M2C_UNK client_lobby_save_check_callback;
    u8 *flags;

    flags = M2C_FIELD(screen, u8 **, MENU_NODE_STATE_FLAGS);
    if (flags != NULL) {
        *flags &= ~MENU_NODE_STATE_FLAG_2;
    }
    set_game_language(language);
    text_overlay_set_icons(1, callback_entry_create(&client_lobby_save_check_callback, screen, 0));
}

#pragma opt_propagation off
/*
 * Same execution as the matched create-and-link helpers above (the r4/r6
 * register homes and the bls-vs-beq guard branch differ only inencoding;
 * both branches are taken on the identical condition). MWCC DS/2.0/sp2p2
 * fixes the register homes by liveness, not by declaration order, so the
 * remaining operand diffs cannot be closed from C.
 */
u32 func_020bc570(void *arg0) {
    void *effect_alloc(s32, M2C_UNK *, M2C_UNK);
    M2C_UNK func_0204ca50(s32);
    u32 game_language_from_firmware();
    u32 settings_slot_count();
    s32 settings_save_all_slots();
    M2C_UNK func_020ae174(M2C_UNK *, void *, s32);
    M2C_UNK text_free();
    extern M2C_UNK data_0214cc7c;
    M2C_UNK sp3C[3];
    M2C_UNK sp2C[4];
    M2C_UNK sp0[11];
    u32 var_r6 = 0;
    void *lit = &data_0214cc7c;
    void *temp_r7;
    u32 var_r4;

    temp_r7 = effect_alloc(48 * settings_slot_count(), (M2C_UNK *)lit, 231);
    var_r4 = settings_save_all_slots();
    func_020ae174(sp0, arg0, 65535);
    if (var_r4 == 0) {
        var_r4 = var_r6;
        if (settings_slot_count() > var_r4) {
            arg0 = temp_r7;
loop_3:
            if (*(u8 *)arg0 == 0) {
                var_r6 = *(u32 *)((u8 *)arg0 + 16);
            } else {
                arg0 = (u8 *)arg0 + 48;
                var_r4++;
                if (var_r4 < settings_slot_count()) {
                    goto loop_3;
                }
            }
        }
    }
    func_0204ca50((s32)temp_r7);
    if (!var_r6) {
        var_r6 = game_language_from_firmware();
    }
    if (!var_r6) {
        var_r6 = 2;
    }
    text_free((s32)sp3C);
    text_free((s32)sp2C);
    return var_r6;
}
#pragma opt_propagation reset
s32 user_language_select_slot_04(void *screen) {
    s32 user_achievements_top_screen_slot_04(void *);
    void **childPanel;

    /* Gate the language-select screen on its cached item-19 child panel: run the
     * shared user-screen slot-04 readiness check on the panel first and return 0
     * while it is not ready, then apply the same gate to this screen.
     * NOTE (same execution): user_logo_hb_slot_04, user_logo_wb_slot_04 and
     * user_legal_slot_04 run this identical body with a different panel field. */
    childPanel = M2C_FIELD(screen, void ***, LANGUAGE_SELECT_CHILD_PANEL);
    if ((childPanel != NULL) && (M2C_FIELD(*childPanel, s32(**)(void *), USER_SCREEN_READY_OFF)(childPanel) == 0)) {
        return 0;
    }
    return user_achievements_top_screen_slot_04(screen);
}

#pragma thumb on
/* Language-select screen slot-07 hook: this screen has no per-frame work of its
 * own, so it defers entirely to the shared top-screen slot-07 refresh handler.
 * NOTE (same execution): user_logo_hb_slot_07 and user_logo_wb_slot_07
 * (main_020BE184.c) are byte-identical. */
void user_language_select_slot_07(void *screen) {
    void user_achievements_top_screen_slot_07(void *);
    user_achievements_top_screen_slot_07(screen);
}

#pragma thumb on
s32 show_splash_and_mark_dirty(void *screen, s32 validateSettings) {
    void settings_validate_all_slots();
    void splash_wb_effect_create(void *);

    /* Optionally validate every save slot, then create the WB splash effect on the
     * screen and set its MENU_NODE_DIRTY flag so the menu chain is rebuilt.
     * NOTE (same execution): this is the splash tail shared by
     * client_lobby_save_check_dispatch and user_format_dialog_slot_09; only the
     * optional settings check differs (client_lobby_save_check_dialog_callback forwards its dialog callback
     * arguments straight through). */
    if (validateSettings != 0) {
        settings_validate_all_slots();
    }
    splash_wb_effect_create(screen);
    M2C_FIELD(screen, s8 *, MENU_NODE_DIRTY) = 1;
    return 1;
}

#pragma thumb on
void user_language_select_slot_08(void *arg0) {
    /* Language select screen slot setup; intended to have same execution as original. */
    M2C_UNK campaign_mission_groups_register_menus();
    M2C_UNK multiplayer_mission_bases_create();
    M2C_UNK campaign_mission_bases_create_noop();
    M2C_UNK func_0204b0a4();
    M2C_UNK get_hud_context();
    M2C_UNK hud_set_value(M2C_UNK);
    M2C_UNK func_02089898(M2C_UNK);
    M2C_UNK func_020898c4(M2C_UNK);
    M2C_UNK user_screen_type_slot_08(void *);
    M2C_UNK func_020e1d14(void *, u8);
    M2C_UNK ui_manager_set_active_widget(void *);
    M2C_UNK func_020f2a50(M2C_UNK *, s16, s32);
    extern s32 g_selected_language;
    extern M2C_UNK language_select_option_click;
    M2C_UNK sp20[2];
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    void *sp8;
    s32 sp4;
    void *sp0;
    void *dest;
    void * volatile out;
    void *list;
    u32 i;
    u32 off;
    u16 id;
    void *entry;
    void *info;
    s32 var_r6;
    void *var_r4_3;
    void *var_r5_2;
    u32 temp_r0;
    u32 y;
    void *temp_r1;
    void *temp_r1_2;
    void *temp_r1_3;
    void *temp_r1_4;
    void *temp_r1_5;
    void *temp_r1_6;
    void *temp_r1_7;
    void *temp_r1_8;
    void *temp_r1_9;
    void *temp_r1_10;
    void *temp_r1_11;
    void *temp_r1_12;
    s32 var_r1_2;
    u8 var_r1_3;
    s32 var_r1_4;
    u8 var_r1_5;
    s32 var_r1_6;
    u8 var_r1_7;
    s32 var_r1_8;
    u8 var_r1_9;
    s32 var_r1_10;
    u8 var_r1_11;
    s32 var_r1_12;
    u8 var_r1_13;
    s32 temp_r0_3;
    s32 temp_r1_13;
    s32 var_r0_2;
    u8 *temp_r3_3;

    sp0 = arg0;
    M2C_FIELD(sp0, s32 *, 100) = g_selected_language;
    user_screen_type_slot_08(arg0);
    sp18 = 0;
    list = M2C_FIELD(sp0, void **, 28);
    if ((u32)M2C_FIELD(list, u8 *, 2) <= 0U) {
        goto after_init;
    }
    out = sp0;
    i = 0;
    off = 0;
    do {
        entry = M2C_FIELD((M2C_FIELD(sp0, void **, 28) + off), void **, 12);
        info = M2C_FIELD(entry, void **, 4);
        if (info != NULL) {
            id = M2C_FIELD(info, u16 *, 2);
        } else {
            id = 65535;
        }
        if (id != 65535) {
            switch (id) {
            case 332:
            case 333:
            case 334:
            case 336:
            case 337:
            case 338:
                M2C_FIELD(info, u8 *, 0) |= 2;
                M2C_FIELD(out, void **, 72) = M2C_FIELD((M2C_FIELD(sp0, void **, 28) + off), void **, 12);
                out = (u8 *)out + 4;
                sp18 += 1;
                break;
            default:
                M2C_FIELD(info, u8 *, 0) |= 2;
                break;
            }
                entry = M2C_FIELD((M2C_FIELD(sp0, void **, 28) + off), void **, 12);
                info = M2C_FIELD(entry, void **, 4);
                if (info != NULL) {
                    var_r1_2 = ((u32)M2C_FIELD(info, u8 *, 0) << 24) >> 28;
                } else {
                    var_r1_2 = 14;
                }
                if (var_r1_2 == 1) {
                    M2C_FIELD(entry, M2C_UNK **, 8) = &language_select_option_click;
                }

        }
        i += 1;
        off += 4;
    } while (i < (u32)M2C_FIELD(M2C_FIELD(sp0, void **, 28), u8 *, 2));

after_init:
    sp14 = 0;
    sp10 = 0;
    spC = 0;
    sp8 = sp0;
loop_17:
    var_r6 = 0;
    var_r4_3 = (u8 *)sp0 + (spC * 4);
    sp4 = 0;
    temp_r0 = sp14 + 1;
    y = (sp14 + 1) % 2;
    var_r5_2 = (u8 *)sp0 + ((((y << 1) + y)) << 2);
    sp1C = (s32)(s16)(sp10 + 56);
    do {
        func_020f2a50((M2C_UNK *)sp20, (s16)(sp4 + 56), sp1C);
        M2C_FIELD(M2C_FIELD(M2C_FIELD(var_r4_3, void **, 72), void **, 0), M2C_UNK(**)(void *, M2C_UNK *), 16)(M2C_FIELD(var_r4_3, void **, 72), (M2C_UNK *)sp20);
        if (var_r6 > 0) {
            temp_r1 = M2C_FIELD(var_r4_3, void **, 68);
            dest = M2C_FIELD(var_r4_3, void **, 72);
            if (temp_r1 != NULL) {
                temp_r1_2 = M2C_FIELD(temp_r1, void **, 4);
                if (temp_r1_2 != NULL) {
                    var_r1_2 = M2C_FIELD(temp_r1_2, u8 *, 1);
                } else {
                    var_r1_2 = 65535;
                }
                var_r1_3 = var_r1_2;
            } else {
                var_r1_3 = 255;
            }
            M2C_FIELD(M2C_FIELD(dest, void **, 4), u8 *, 16) = var_r1_3;
        } else {
            temp_r1_3 = M2C_FIELD(sp8, void **, 80);
            dest = M2C_FIELD(var_r4_3, void **, 72);
            if (temp_r1_3 != NULL) {
                temp_r1_4 = M2C_FIELD(temp_r1_3, void **, 4);
                if (temp_r1_4 != NULL) {
                    var_r1_4 = M2C_FIELD(temp_r1_4, u8 *, 1);
                } else {
                    var_r1_4 = 65535;
                }
                var_r1_5 = var_r1_4;
            } else {
                var_r1_5 = 255;
            }
            M2C_FIELD(M2C_FIELD(dest, void **, 4), u8 *, 16) = var_r1_5;
        }
        if (var_r6 == 2) {
            temp_r1_5 = M2C_FIELD(sp8, void **, 72);
            dest = M2C_FIELD(var_r4_3, void **, 72);
            if (temp_r1_5 != NULL) {
                temp_r1_6 = M2C_FIELD(temp_r1_5, void **, 4);
                if (temp_r1_6 != NULL) {
                    var_r1_6 = M2C_FIELD(temp_r1_6, u8 *, 1);
                } else {
                    var_r1_6 = 65535;
                }
                var_r1_7 = var_r1_6;
            } else {
                var_r1_7 = 255;
            }
            M2C_FIELD(M2C_FIELD(dest, void **, 4), u8 *, 17) = var_r1_7;
        } else {
            temp_r1_7 = M2C_FIELD(var_r4_3, void **, 76);
            dest = M2C_FIELD(var_r4_3, void **, 72);
            if (temp_r1_7 != NULL) {
                temp_r1_8 = M2C_FIELD(temp_r1_7, void **, 4);
                if (temp_r1_8 != NULL) {
                    var_r1_8 = M2C_FIELD(temp_r1_8, u8 *, 1);
                } else {
                    var_r1_8 = 65535;
                }
                var_r1_9 = var_r1_8;
            } else {
                var_r1_9 = 255;
            }
            M2C_FIELD(M2C_FIELD(dest, void **, 4), u8 *, 17) = var_r1_9;
        }
        temp_r1_9 = M2C_FIELD(var_r5_2, void **, 72);
        dest = M2C_FIELD(var_r4_3, void **, 72);
        if (temp_r1_9 != NULL) {
            temp_r1_10 = M2C_FIELD(temp_r1_9, void **, 4);
            if (temp_r1_10 != NULL) {
                var_r1_10 = M2C_FIELD(temp_r1_10, u8 *, 1);
            } else {
                var_r1_10 = 65535;
            }
            var_r1_11 = var_r1_10;
        } else {
            var_r1_11 = 255;
        }
        M2C_FIELD(M2C_FIELD(dest, void **, 4), u8 *, 14) = var_r1_11;
        temp_r1_11 = M2C_FIELD(var_r5_2, void **, 72);
        dest = M2C_FIELD(var_r4_3, void **, 72);
        if (temp_r1_11 != NULL) {
            temp_r1_12 = M2C_FIELD(temp_r1_11, void **, 4);
            if (temp_r1_12 != NULL) {
                var_r1_12 = M2C_FIELD(temp_r1_12, u8 *, 1);
            } else {
                var_r1_12 = 65535;
            }
            var_r1_13 = var_r1_12;
        } else {
            var_r1_13 = 255;
        }
        var_r6 += 1;
        M2C_FIELD(M2C_FIELD(dest, void **, 4), u8 *, 15) = var_r1_13;
        var_r4_3 = (u8 *)var_r4_3 + 4;
        var_r5_2 = (u8 *)var_r5_2 + 4;
        sp4 += 56;
    } while (var_r6 < 3);
    sp10 += 56;
    spC += 3;
    sp8 = (u8 *)sp8 + 12;
    temp_r0_3 = sp14 + 1;
    sp14 = temp_r0_3;
    if (temp_r0_3 < 2) {
        goto loop_17;
    }
    func_020e1d14(sp0, M2C_FIELD(M2C_FIELD(M2C_FIELD(sp0, void **, 72), void **, 4), u8 *, 1));
    ui_manager_set_active_widget(sp0);
    campaign_mission_groups_register_menus();
    multiplayer_mission_bases_create();
    campaign_mission_bases_create_noop();
    func_0204b0a4();
    get_hud_context();
    hud_set_value(127);
    get_hud_context();
    func_020898c4(127);
    get_hud_context();
    func_02089898(50);
    temp_r1_13 = func_020bc570(sp0);
    if (temp_r1_13 != 0) {
        language_select_apply(sp0, temp_r1_13);
        return;
    }
    var_r0_2 = 0;
    if (sp18 > 0) {
        do {
            var_r0_2 += 1;
            temp_r3_3 = M2C_FIELD(M2C_FIELD(sp0, void **, 72), u8 **, 4);
            *temp_r3_3 &= ~2;
            sp0 = (u8 *)sp0 + 4;
        } while (var_r0_2 < sp18);
    }
}
void client_lobby_save_check_callback(void *screen) {
    /* Deferred icon-load callback: pass the screen on to the save-check
     * dispatcher, which picks the dialog/item-menu/splash follow-up.
     * NOTE (same execution): a pure tail-call thunk — every caller of
     * client_lobby_save_check_dispatch runs the same dispatcher. */
    client_lobby_save_check_dispatch(screen);
}
s32 user_language_select_set_disabled_slot_12(void *screen, s32 enabled) {
    /* Screen slot-12 hook: when `enabled` is 0, mark the node disabled
     * (byte USER_SCREEN_NODE_DISABLED at +11); always return 1.
     * NOTE (same execution): identical body to user_create_new_profile_slot_12
     * and user_achievements_top_screen_slot_12; user_legal_slot_12 shares the
     * disabled-set but has an extra enabled branch. */
    if (enabled == 0) {
        M2C_FIELD(screen, s8 *, USER_SCREEN_NODE_DISABLED) = 1;
    }
    return 1;
}

#pragma thumb on
s32 language_select_option_click(void *button, s32 event, void *screen) {
    /* No parameters in the declaration: the original's three callback arguments
     * are still in r0-r2 and are forwarded to the three-argument input handler. */
    s32 user_button_widget_handle_input(void);
    void language_select_apply(void *, s32);
    s32 handled = 0;
    s32 language;
    u16 optionId;
    void *info;

    /* Language-select option callback: forward the click to the user-button widget,
     * then apply the GameLanguage named by the clicked item's info-block id.
     * No same-execution twin: customize_army_tab_widget_click,
     * user_main_menu_button_handler and user_movie_screen_button_handler share the input-dispatch
     * skeleton but map different ids and call different apply helpers. */
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        info = *(void **)((s8 *)button + USER_TAB_ITEM_INFO);
        if (info != NULL)
            optionId = *(u16 *)((s8 *)info + USER_TAB_ITEM_ID);
        else
            optionId = USER_TAB_INVALID_ITEM_ID;
        if (optionId == USER_TAB_INVALID_ITEM_ID)
            return 0;
        language = LANGUAGE_NONE;
        switch (optionId) {
        case LANGUAGE_OPTION_US_ENGLISH:
            language = LANGUAGE_US_ENGLISH;
            break;
        case LANGUAGE_OPTION_UK_ENGLISH:
            language = LANGUAGE_UK_ENGLISH;
            break;
        case LANGUAGE_OPTION_FRENCH:
            language = LANGUAGE_FRENCH;
            break;
        case LANGUAGE_OPTION_ITALIAN:
            language = LANGUAGE_ITALIAN;
            break;
        case LANGUAGE_OPTION_JAPANESE:
            language = LANGUAGE_JAPANESE;
            break;
        case LANGUAGE_OPTION_GERMAN:
            language = LANGUAGE_GERMAN;
            break;
        case LANGUAGE_OPTION_DANISH:
            language = LANGUAGE_DANISH;
            break;
        case LANGUAGE_OPTION_SPANISH:
            language = LANGUAGE_SPANISH;
            break;
        }
        if (language != LANGUAGE_NONE) {
            language_select_apply(screen, language);
            handled = 1;
        }
    }
    return handled;
}
/* Non-deleting vtable-slot-01 destructor for the language-select user-screen item
 * object: run the item-object base cleanup, then free the screen's effect and
 * return the object handle. NOTE (same execution): byte-identical to
 * user_units_tab_slot_01, user_score_tab_slot_01, user_pause_menu_top_screen_slot_01
 * and user_store_movies_slot_01 (the other slot_01 base-cleanup + effect_free destructors). */
s32 user_language_select_slot_01(s32 itemObject) {
    M2C_UNK item_object_base_cleanup();
    M2C_UNK effect_free(s32);
    item_object_base_cleanup();
    effect_free(itemObject);
    return itemObject;
}

/* Vtable slot 03 (next()/child accessor) of the language-select screen: return
 * the cached item-19 child panel at LANGUAGE_SELECT_CHILD_PANEL (+68).
 * NOTE (same execution): the other user-screen slot_03 child getters
 * (user_campaign_faction_select_slot_03, user_options_get_child_node and the
 * host-lobby get_child_node) are the same single node load, differing only in the
 * class's child offset. */
void *user_language_select_get_child_node(void *screen) {
    return M2C_FIELD(screen, void **, LANGUAGE_SELECT_CHILD_PANEL);
}

s32 user_language_select_slot_00(s32 itemObject) {
    M2C_UNK item_object_base_cleanup();
    /* Non-deleting vtable-slot-00 destructor for the language-select screen's item object:
     * run the shared item-object base cleanup, then return the object unchanged.
     * NOTE (same execution): byte-identical to user_units_tab_slot_00, user_score_tab_slot_00,
     * user_pause_menu_top_screen_slot_00, user_store_movies_slot_00, user_single_player_menu_slot_00,
     * user_rewards_slideshow_slot_00, user_lego_store_top_slot_00, user_achievements_top_screen_slot_00
     * and user_campaign_briefing_item_dtor. The no-arg call passes itemObject through in r0. */
    item_object_base_cleanup();
    return itemObject;
}

s32 user_format_dialog_slot_00(s32 self) {
    /* Plain (non-deleting) vtable-slot-00 destructor for the format-dialog item
     * object: free the two TextBuffers of the DialogChoices embedded at +60
     * (text2 at FORMAT_DIALOG_CHOICES_TEXT2, text at FORMAT_DIALOG_CHOICES_TEXT),
     * run the item-object base cleanup and return the handle without freeing
     * the dialog itself. NOTE (same execution): user_format_dialog_slot_01 adds
     * a trailing effect_free; user_text_widget_slot_00, user_legal_slot_00,
     * user_cheat_keyboard_top_screen_slot_00 and user_quick_dialog_destructor
     * run the same free-two-embedded-objects / base-cleanup / return shape. */
    M2C_UNK text_free();
    text_free(self + FORMAT_DIALOG_CHOICES_TEXT2);
    text_free(self + FORMAT_DIALOG_CHOICES_TEXT);
    item_object_base_cleanup(self);
    return self;
}

/* Format-dialog vtable slot 01 (deleting) destructor: free the two TextBuffers of
 * the DialogChoices embedded at +60 (text2 at +120, text at +104), run the
 * item-object base cleanup and free the dialog effect itself.
 * NOTE (same execution): user_cheat_keyboard_top_screen_slot_01 frees two embedded
 * texts and runs the same base-cleanup/effect-free tail; user_legal_slot_01 and
 * user_text_widget_slot_01 share the slot-01 deleting-destructor skeleton with
 * different embedded helpers. user_format_dialog_slot_00 omits the effect_free. */
s32 user_format_dialog_slot_01(s32 self) {
    text_free(self + FORMAT_DIALOG_CHOICES_TEXT2);
    text_free(self + FORMAT_DIALOG_CHOICES_TEXT);
    item_object_base_cleanup(self);
    effect_free(self);
    return self;
}

#pragma thumb on
/* Initialize the boot splash menu effect: install its vtable, arm two real-time
 * timers, clear its state word, attach the item-19 text panel and install the
 * rebuild-check callback.  NOTE (same execution): legal_bg_effect_init and
 * user_join_wifi_game_node_init build their item objects with the same install-vtable /
 * clear-fields / attach-screen skeleton, differing only in class, vtable and
 * extra fields. */
void *init_splash_effect(void *effect) {
    s32 get_or_create_item19_screen(s32);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK real_time_timer_init(void *);
    extern M2C_UNK splash_effect_vtable;
    extern M2C_UNK splash_effect_rebuild_check;

    item_object_base_init(effect, SPLASH_ITEM_CLASS, 1);
    *(void **)effect = &splash_effect_vtable;
    real_time_timer_init((s8 *)effect + SPLASH_EFFECT_TIMER_A);
    real_time_timer_init((s8 *)effect + SPLASH_EFFECT_TIMER_B);
    *(s32 *)((s8 *)effect + SPLASH_EFFECT_STATE) = 0;
    *(s32 *)((s8 *)effect + SPLASH_EFFECT_SCREEN) = get_or_create_item19_screen(0);
    *(void **)((s8 *)effect + ITEM_EVT_CALLBACK) = (void *)&splash_effect_rebuild_check;
    return effect;
}

#pragma thumb on
/* Legal-screen slot-06 hook: flush the screen's item node (vtable slot 6), then
 * load the legal text-file path string ("UI\\FE\\Legal.bin") into a temporary
 * text buffer, install it on the item object and free the buffer. SAME EXECUTION
 * as user_language_select_slot_06 and user_lego_store_slot_06, which run the same
 * load/install/free tail with their own path string; the extra vtable flush here
 * is the only difference. */
void user_legal_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK legal_text_file_path;
    M2C_UNK text[3];
    void *itemNode;

    itemNode = *(void **)((s8 *)itemObject + 120);
    ((void (*)(void *))(*(void ***)itemNode)[6])(itemNode);
    text_load_from_string(text, &legal_text_file_path);
    item_object_install_text(itemObject, text);
    text_free(text);
}

#pragma cplusplus on
extern "C" M2C_UNK splash_effect_create(void *parent) {
    /* Creates the "UI/SplashNintendo" splash menu effect at boot: reuses cached slot 27 or allocates a
     * 124-byte node, assigns its text, then links up to four levels of the chain via menu_tree_compare/menu_tree_link_tail.
     * Same execution as get_or_create_item28_screen, get_or_create_main_menu_screen, get_or_create_multiplayer_menu_screen, func_020bd814, menu_clone_node_chain,
     * menu_item_create_and_link, get_or_create_item10_screen, get_or_create_user_pause_menu_node and score_screen_node_add: the four-level
     * {next, menu_tree_compare, next} walk is identical; only the cached slot id, effect size/type, text,
     * the +120 field initializer and the splash_shown_flag store differ. */
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK menu_tree_link_tail(s32, s32, M2C_UNK);
    s32 get_or_create_item19_screen(M2C_UNK);
    M2C_UNK ui_effect_set_panel_text(s32, M2C_UNK *);
    void *init_splash_effect(void *);
    void *get_item_object(M2C_UNK);
    M2C_UNK menu_tree_compare(void **, void *, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK splash_effect_info;
    extern M2C_UNK splash_effect_text;
    extern s8 splash_shown_flag;
    M2C_UNK textBuf[3];
    M2C_UNK mode0;
    M2C_UNK mode9;
    M2C_UNK mode1;
    M2C_UNK mode2;
    M2C_UNK mode3;
    M2C_UNK mode4;
    M2C_UNK mode5;
    M2C_UNK mode6;
    M2C_UNK mode7;
    M2C_UNK mode8;
    s32 tailNode;
    void **src1;
    void **src2;
    void **src3;
    void *dst1Null;
    void *dst2Null;
    void *dst3Null;
    void *dst1;
    void *dst2;
    void *dst3;
    void *dst3b;
    void *dst2b;
    void *dst3c;
    void *newNode;

    newNode = get_item_object(27);
    if (newNode == NULL) {
        newNode = effect_alloc(124, &splash_effect_info, 44);
        if (newNode != NULL) {
            newNode = init_splash_effect(newNode);
        }
    } else {
        M2C_FIELD(newNode, s32 *, 120) = get_or_create_item19_screen(0);
    }
    text_load_from_string(textBuf, &splash_effect_text);
    ui_effect_set_panel_text(M2C_FIELD(newNode, s32 *, 120), textBuf);
    if (M2C_FIELD(newNode, u8 *, 16) == 0) {
        mode0 = 1;
    } else {
        mode0 = 0;
    }
    menu_tree_compare((void **)parent, newNode, mode0, 0);
    if (((BCNode *)newNode)->next() == 0) {

    } else if (parent != NULL) {
        src1 = (void **)((BCNode *)parent)->next();
        dst1 = ((BCNode *)newNode)->next();
        if (M2C_FIELD(dst1, u8 *, 16) == 0) {
            mode4 = 1;
        } else {
            mode4 = 0;
        }
        menu_tree_compare(src1, dst1, mode4, 0);
        if (((BCNode *)dst1)->next() != 0) {
            if (src1 != NULL) {
                src2 = (void **)((BCNode *)src1)->next();
                dst2 = ((BCNode *)dst1)->next();
                if (M2C_FIELD(dst2, u8 *, 16) == 0) {
                    mode5 = 1;
                } else {
                    mode5 = 0;
                }
                menu_tree_compare(src2, dst2, mode5, 0);
                if (((BCNode *)dst2)->next() != 0) {
                    if (src2 != NULL) {
                        src3 = (void **)((BCNode *)src2)->next();
                        dst3 = ((BCNode *)dst2)->next();
                        if (M2C_FIELD(dst3, u8 *, 16) == 0) {
                            mode6 = 1;
                        } else {
                            mode6 = 0;
                        }
                        menu_tree_compare(src3, dst3, mode6, 0);
                        if (((BCNode *)dst3)->next() != 0) {
                            if (src3 != NULL) {
                                tailNode = (s32)((BCNode *)dst3)->next();
                                menu_tree_link_tail(tailNode, (s32)((BCNode *)src3)->next(), 0);
                            } else {
                                menu_tree_link_tail((s32)((BCNode *)dst3)->next(), 0, 0);
                            }
                        }
                    } else {
                        dst3b = ((BCNode *)dst2)->next();
                        if (M2C_FIELD(dst3b, u8 *, 16) == 0) {
                            mode7 = 1;
                        } else {
                            mode7 = 0;
                        }
                        menu_tree_compare((void **)NULL, dst3b, mode7, 0);
                        if (((BCNode *)dst3b)->next() == 0) {

                        } else {
                            menu_tree_link_tail((s32)((BCNode *)dst3b)->next(), 0, 0);
                        }
                    }
                }
            } else {
                dst2b = ((BCNode *)dst1)->next();
                if (M2C_FIELD(dst2b, u8 *, 16) == 0) {
                    mode8 = 1;
                } else {
                    mode8 = 0;
                }
                menu_tree_compare((void **)NULL, dst2b, mode8, 0);
                if (((BCNode *)dst2b)->next() != 0) {
                    dst3c = ((BCNode *)dst2b)->next();
                    if (M2C_FIELD(dst3c, u8 *, 16) == 0) {
                        mode9 = 1;
                    } else {
                        mode9 = 0;
                    }
                    menu_tree_compare((void **)NULL, dst3c, mode9, 0);
                    if (((BCNode *)dst3c)->next() != 0) {
                        menu_tree_link_tail((s32)((BCNode *)dst3c)->next(), 0, 0);
                    }
                }
            }
        }
    } else {
        dst1Null = ((BCNode *)newNode)->next();
        if (M2C_FIELD(dst1Null, u8 *, 16) == 0) {
            mode1 = 1;
        } else {
            mode1 = 0;
        }
        menu_tree_compare((void **)NULL, dst1Null, mode1, 0);
        if (((BCNode *)dst1Null)->next() != 0) {
            dst2Null = ((BCNode *)dst1Null)->next();
            if (M2C_FIELD(dst2Null, u8 *, 16) == 0) {
                mode2 = 1;
            } else {
                mode2 = 0;
            }
            menu_tree_compare((void **)NULL, dst2Null, mode2, 0);
            if (((BCNode *)dst2Null)->next() != 0) {
                dst3Null = ((BCNode *)dst2Null)->next();
                if (M2C_FIELD(dst3Null, u8 *, 16) == 0) {
                    mode3 = 1;
                } else {
                    mode3 = 0;
                }
                menu_tree_compare((void **)NULL, dst3Null, mode3, 0);
                if (((BCNode *)dst3Null)->next() != 0) {
                    menu_tree_link_tail((s32)((BCNode *)dst3Null)->next(), 0, 0);
                }
            }
        }
    }

    splash_shown_flag = 1;
    text_free(textBuf);
    return (M2C_UNK)newNode;
}
#pragma cplusplus off
/* Block the legal screen's advance (slot_04) when its cached menu node reports
 * itself idle through vtable slot 4 (m4() == 0); otherwise defer to the shared
 * top-screen slot_04 gate. NOTE (same execution): user_language_select_slot_04
 * (+68), user_logo_wb_slot_04 and user_logo_hb_slot_04 (+92) run this identical
 * body; only the cached-node field offset differs. */
s32 user_legal_slot_04(void *screen) {
    s32 user_achievements_top_screen_slot_04(void *);
    void **node;
    node = M2C_FIELD(screen, void ***, LEGAL_SCREEN_SLOT04_NODE);
    if ((node != NULL) && (M2C_FIELD(*node, MenuNodeIdleCheck *, MENU_NODE_IDLE_METHOD)(node) == 0)) {
        return 0;
    }
    return user_achievements_top_screen_slot_04(screen);
}

/* Legal screen's slot_07 hook: dispatch the refresh method (vtable slot 7, m7) on the
 * cached menu node at LEGAL_SCREEN_SLOT04_NODE, then run the shared top-screen slot_07.
 * NOTE (same execution): menu_item_refresh dispatches the same vtable[7] method but gates
 * it on `notify` and rebuilds sprites afterwards, and the trailing shared call is used
 * by every other user screen's slot_07 hook; no byte-identical whole-function twin. */
void user_legal_slot_07(void *screen) {
    void user_achievements_top_screen_slot_07();
    void **menuNode = M2C_FIELD(screen, void ***, LEGAL_SCREEN_SLOT04_NODE);
    void (**vtable)(void *);
    vtable = (void (**)(void *))M2C_FIELD(menuNode, void **, 0);
    vtable[MENU_NODE_REFRESH_VT_SLOT](menuNode);
    user_achievements_top_screen_slot_07(screen);
}

/* Release the legal screen's cached ref handle (if any) and its real-time timer,
 * then rebuild and relink the legal splash menu chain from `screen`.
 * NOTE (same execution): splash_wb_rebuild_chain and hellbent_splash_rebuild_chain
 * run the same release-ref / release-timer / rebuild-chain sequence, differing
 * only in the ref-handle offset and the chain-rebuild callee. */
void legal_screen_rebuild_splash(void *screen) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK legal_splash_effect_create(void *);
    M2C_UNK timer_base_release(void *);
    if (M2C_FIELD(screen, s32 *, LEGAL_SCREEN_REF) != 0) {
        ref_handle_mark_release(screen + LEGAL_SCREEN_REF);
        M2C_FIELD(screen, s32 *, LEGAL_SCREEN_REF) = 0;
    }
    timer_base_release(screen + USER_SCREEN_NODE_TIMER);
    legal_splash_effect_create(screen);
}

/* Legal screen's slot_08 hook: run user_screen_type_slot_08, then for every item
 * in the shared USER_TAB_FLAGS_OBJ list with a valid info id and a kind-1 info
 * block, install legal_screen_button_callback at USER_TAB_ITEM_CALLBACK, and
 * activate the screen.  Same execution as user_units_tab_slot_08,
 * user_score_tab_slot_08, user_logo_wb_slot_08 and user_logo_hb_slot_08 (only the
 * callback symbol differs). */
void user_legal_slot_08(void *screen) {
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK ui_manager_set_active_widget(void *);
    extern M2C_UNK legal_screen_button_callback;
    u32 itemIndex;
    u32 itemOffset;
    u16 itemId;
    u32 itemKind;
    void *item;
    void *info;

    user_screen_type_slot_08();
    itemIndex = 0;
    if (itemIndex < (u32)M2C_FIELD(M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT)) {
        itemOffset = 0;
        do {
            item = M2C_FIELD((M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) + itemOffset), void **, USER_TAB_ITEM_ARRAY);
            info = M2C_FIELD(item, void **, USER_TAB_ITEM_INFO);
            if (info != NULL) {
                itemId = M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID);
            } else {
                itemId = USER_TAB_INVALID_ITEM_ID;
            }
            if (itemId != USER_TAB_INVALID_ITEM_ID) {
                if (info != NULL) {
                    itemKind = (u32)(M2C_FIELD(info, u8 *, USER_TAB_ITEM_FLAGS) << 24) >> 28;
                } else {
                    itemKind = USER_TAB_ITEM_KIND_NONE;
                }
                if (itemKind == USER_TAB_ITEM_KIND_CALLBACK) {
                    M2C_FIELD(item, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &legal_screen_button_callback;
                }
            }
            itemIndex += 1;
            itemOffset += 4;
        } while (itemIndex < (u32)M2C_FIELD(M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT));
    }
    ui_manager_set_active_widget(screen);
}

/* Rebuild the boot splash only when the item node is idle: the gate and modal flags
 * must be clear and the action word must be SPLASH_ACT_REBUILD. Returns 1 when the
 * rebuild ran, 0 otherwise. NOTE (same execution): splash_wb_rebuild_check,
 * func_020d7dbc, cheats_menu_node_action, user_store_mini_figs_input_handler and user_store_maps_node_action run
 * the identical gate/flag/action check, differing only in the rebuild callee. */
s32 splash_effect_rebuild_check(void *effect, M2C_UNK parent) {
    s32 ran;
    u8 modalFlag;

    ran = 0;
    if ((M2C_FIELD(effect, s32 *, SPLASH_NODE_GATE) == 0) && (M2C_FIELD(effect, u8 *, SPLASH_NODE_FLAG28) == 0)) {
        modalFlag = M2C_FIELD(effect, u8 *, SPLASH_NODE_FLAG29);
        if ((modalFlag == 0) && ((modalFlag != 0) || (M2C_FIELD(effect, u16 *, SPLASH_NODE_FLAG30) == 0)) && (M2C_FIELD(effect, s32 *, SPLASH_NODE_ACTION) == SPLASH_ACT_REBUILD)) {
            legal_screen_rebuild_splash(parent);
            ran = 1;
        }
    }
    return ran;
}

/* Legal screen activation hook (slot_12): when enabled, refresh the global input state,
 * clear the input-enabled bit on this node's widget flags and arm the embedded timer for
 * 1100 ms with legal_screen_input_phase_refresh; when disabled, just set the disabled flag.
 * SAME EXECUTION: user_start_screen_slot_12, user_logo_hb_slot_12 and user_logo_wb_slot_12
 * arm the same +60 timer with a callback entry and set the +11 disabled flag, differing
 * only in their setup, callback and delay. */
s32 user_legal_slot_12(void *screen, s32 enabled) {
    s32 callback_entry_create(M2C_UNK *, void *, M2C_UNK);
    M2C_UNK input_refresh_on_screen_activation();
    M2C_UNK timer_message_arm(void *, s32, s32, M2C_UNK);
    extern M2C_UNK legal_screen_input_phase_refresh;
    u8 *flags;

    if (enabled != 0) {
        input_refresh_on_screen_activation();
        flags = M2C_FIELD(screen, u8 **, WIDGET_INPUT_FLAGS_OFFSET);
        if (flags != NULL) {
            *flags &= ~4;
        }
        timer_message_arm(screen + USER_SCREEN_NODE_TIMER, 1100, callback_entry_create(&legal_screen_input_phase_refresh, screen, 0), 0);
    } else {
        M2C_FIELD(screen, s8 *, USER_SCREEN_NODE_DISABLED) = 1;
    }
    return 1;
}

#pragma optimize_for_size off
/* Deferred legal-screen refresh: when the widget flags at +28 have input enabled,
 * an input state and a toggle phase differing from the stored flip byte, rebuild
 * the splash; otherwise re-enable input and re-arm the same check one second later.
 * NOTE (same execution): this flags gate is the filter inlined in widget_find_input_consumer
 * and func_020e489c; the rebuild and re-arm tail has no twin. */
void legal_screen_input_phase_refresh(void *screen) {
    s32 callback_entry_create(M2C_UNK *, void *, M2C_UNK);
    void legal_screen_rebuild_splash(void *);
    s32 timer_message_arm(void *, s32, s32, s32);
    extern u8 data_02151344;
    s32 toggleMatches, hasInput, inputEnabled;
    WidgetInputFlags *flags = *(WidgetInputFlags **)((s8 *)screen + 28);
    toggleMatches = 0;
    hasInput = 0;
    inputEnabled = 0;
    if (flags == NULL)
        goto test_has_input;
    if (!(*(WidgetInputFlags *volatile *)((s8 *)screen + 28))->inputEnabled)
        goto test_has_input;
    inputEnabled = 1;
test_has_input:
    if (!inputEnabled)
        goto test_toggle;
    if (!(*(WidgetInputFlags *volatile *)((s8 *)screen + 28))->hasInput)
        goto test_toggle;
    hasInput = 1;
test_toggle:
    if (!hasInput)
        goto test_accept;
    if (flags == NULL)
        goto test_accept;
    if (!(flags->togglePhase ^ data_02151344))
        goto test_accept;
    toggleMatches = 1;
test_accept:
    if (toggleMatches) {
        legal_screen_rebuild_splash(screen);
        return;
    }
    flags = *(WidgetInputFlags *volatile *)((s8 *)screen + 28);
    if (flags != NULL)
        flags->inputEnabled = 1;
    timer_message_arm((s8 *)screen + 60, 1000, callback_entry_create((M2C_UNK *)&legal_screen_input_phase_refresh, screen, 0), 0);
}
#pragma optimize_for_size on
s32 legal_screen_button_callback(void) {
    /* Legal-screen item callback: forward the click to the user-button widget
     * input handler, then return 0 (the handled-callback contract).
     * No parameters in the declaration: the original's callback arguments are
     * still in r0-r2 and are forwarded untouched.
     * NOTE (same execution): identical body to user_map_tab_button_callback,
     * user_score_tab_button_callback and func_020d85c8 (all forward to user_button_widget_handle_input). */
    M2C_UNK user_button_widget_handle_input();
    user_button_widget_handle_input();
    return 0;
}

/* Deleting destructor (vtable slot 1) for the legal-screen item object: destroy the
 * two embedded real-time timers at LEGAL_SCREEN_TIMER_B (+88) and
 * USER_SCREEN_NODE_TIMER (+60), run the item-object base cleanup, then free the
 * screen effect itself and return it. NOTE (same execution): user_text_widget_slot_01
 * and user_format_dialog_slot_01 share this destroy / base-cleanup / free skeleton
 * with different embedded helpers; user_legal_slot_00 is the same teardown without
 * the trailing effect_free. */
s32 legal_screen_destroy(s32 screen) {
    real_time_timer_slot_00(screen + LEGAL_SCREEN_TIMER_B);
    real_time_timer_slot_00(screen + USER_SCREEN_NODE_TIMER);
    item_object_base_cleanup(screen);
    effect_free(screen);
    return screen;
}

/* Vtable slot 03 (child-node getter) for the legal-screen item: return the cached
 * item-19 child panel stored at LEGAL_CHILD_PANEL (+120).
 * NOTE (same execution): the other user-screen slot_03 getters
 * (user_cheat_keyboard_screen_slot_03, user_logo_hb_slot_03, user_logo_wb_slot_03,
 * user_lego_store_get_node_value) are the same single-load getter over their own cached
 * child-panel field. */
void *user_legal_slot_03(void *self) {
    return M2C_FIELD(self, void **, LEGAL_CHILD_PANEL);
}

/* Non-deleting (vtable slot 00) cleanup for the legal-screen item: destroy its two
 * embedded real-time timers at LEGAL_SCREEN_TIMER_B (+88) and USER_SCREEN_NODE_TIMER
 * (+60), run the item-object base cleanup and return the handle without freeing it.
 * NOTE (same execution): legal_screen_destroy is this teardown plus effect_free;
 * user_text_widget_slot_00 and user_format_dialog_slot_00 share the
 * destroy-embedded-objects / base-cleanup / return shape. */
s32 user_legal_slot_00(s32 screen) {
    M2C_UNK real_time_timer_slot_00(s32);
    real_time_timer_slot_00(screen + LEGAL_SCREEN_TIMER_B);
    real_time_timer_slot_00(screen + USER_SCREEN_NODE_TIMER);
    item_object_base_cleanup(screen);
    return screen;
}

/* Initialize the class-28 lego-store screen item: base-init the object, install
 * its vtable, clear the child menu node, zero the timer and widget slots, create
 * the menu-tree comparison target and install the link callback. NOTE (same
 * execution): the constructor skeleton is shared with init_splash_effect and
 * legal_bg_effect_init, but their class ids, vtables and callbacks differ. */
void *lego_store_screen_init(void *screen) {
    s32 func_020bd814(M2C_UNK);
    M2C_UNK clear_menu_node_state(void *);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK lego_store_screen_vtable;
    extern M2C_UNK lego_store_screen_link_callback;
    item_object_base_init(screen, LEGO_STORE_SCREEN_ITEM_CLASS, 1);
    M2C_FIELD(screen, M2C_UNK **, SCREEN_ITEM_VTABLE) = &lego_store_screen_vtable;
    clear_menu_node_state(screen + SCREEN_ITEM_CHILD);
    M2C_FIELD(screen, s32 *, LEGO_STORE_SCREEN_TIMER_B) = 0;
    M2C_FIELD(screen, s32 *, MENU_NODE_TARGET) = 0;
    M2C_FIELD(screen, s32 *, LEGO_STORE_TEXT_LIST_ELEMENT) = 0;
    M2C_FIELD(screen, s32 *, LEGO_STORE_SHOWCASE_ELEMENT) = 0;
    M2C_FIELD(screen, s32 *, MENU_NODE_TARGET) = func_020bd814(0);
    M2C_FIELD(screen, M2C_UNK **, SCREEN_ITEM_CALLBACK) = &lego_store_screen_link_callback;
    return screen;
}

void user_lego_store_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK lego_store_text_file_path;
    M2C_UNK text[3];

    /* Install the lego-store screen title: load "UI\\FE\\LegoStore.bin" into a
     * temporary text buffer, install it on the item object and free the temporary.
     * NOTE (same execution): byte-identical to the other *_slot_06 text installers
     * (user_language_select_slot_06, user_default_top_screen_slot_06,
     * user_profile_select_slot_06, user_achievements_top_screen_slot_06,
     * user_score_screen_slot_06, user_cheat_keyboard_screen_slot_06);
     * user_legal_slot_06 runs the same load/install/free tail after an extra
     * vtable flush. */
    text_load_from_string(text, &lego_store_text_file_path);
    item_object_install_text(itemObject, text);
    text_free(text);
}

/* Likely name: CopyNodeChain4
 * Duplicates a chain of up to four linked nodes and attaches the copies through menu_tree_compare/menu_tree_link_tail; reuses a pooled node of type 28 when available, otherwise allocates a 108-byte node and runs lego_store_screen_init on it.
 * Same execution as menu_clone_node_chain, func_020bd814 and splash_effect_create: the four-level {next, menu_tree_compare, next} walk is identical; only the pool type/size, the +92 field initializer and the extra lego_store_refresh_entry_labels call differ.
 */
#pragma cplusplus on
extern "C" void *get_or_create_item28_screen(void *parent) {
    /* Duplicates a chain of up to four linked menu nodes and attaches the copies
     * under parent via menu_tree_compare/menu_tree_link_tail. Reuses a pooled node of
     * type 28 when one is free; otherwise allocates a 108-byte node and runs
     * lego_store_screen_init on it. The four-level {next, menu_tree_compare, next} walk
     * has the same execution as menu_clone_node_chain, func_020bd814, splash_effect_create,
     * legal_splash_effect_create, get_or_create_main_menu_screen, get_or_create_multiplayer_menu_screen,
     * menu_item_create_and_link, get_or_create_item10_screen, get_or_create_user_pause_menu_node,
     * score_screen_node_add, hellbent_splash_effect_create and
     * splash_wb_effect_create; only the pool type/size, the +92 initializer and
     * the extra lego_store_refresh_entry_labels call differ, so none has identical execution. */
    void *get_item_object(M2C_UNK);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *lego_store_screen_init(void *);
    s32 func_020bd814(M2C_UNK);
    void lego_store_refresh_entry_labels(void *);
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK data_0214cda8;
    void *src1, *src2, *src3, *dst1, *dst2, *dst3, *dst4, *newNode;
    newNode = get_item_object(28);
    if (!newNode) {
        newNode = effect_alloc(108, &data_0214cda8, 86);
        if (newNode) newNode = lego_store_screen_init(newNode);
    } else {
        M2C_FIELD(newNode, s32 *, 92) = func_020bd814(0);
        lego_store_refresh_entry_labels(newNode);
    }
    menu_tree_compare(parent, newNode, M2C_FIELD(newNode, u8 *, 16) == 0, 0);
    if (((BCNode *)newNode)->next()) {
        if (parent) {
            src1 = ((BCNode *)parent)->next();
            dst1 = ((BCNode *)newNode)->next();
            menu_tree_compare(src1, dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((BCNode *)dst1)->next()) {
                if (src1) {
                    src2 = ((BCNode *)src1)->next();
                    dst2 = ((BCNode *)dst1)->next();
                    menu_tree_compare(src2, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((BCNode *)dst2)->next()) {
                        if (src2) {
                            src3 = ((BCNode *)src2)->next();
                            dst3 = ((BCNode *)dst2)->next();
                            menu_tree_compare(src3, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((BCNode *)dst3)->next()) {
                                if (src3) {
                                    dst4 = ((BCNode *)dst3)->next();
                                    menu_tree_link_tail(dst4, ((BCNode *)src3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((BCNode *)dst3)->next(), 0, 0);
                                }
                            }
                        } else {
                            dst3 = ((BCNode *)dst2)->next();
                            menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((BCNode *)dst3)->next()) {
                                menu_tree_link_tail(((BCNode *)dst3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    dst2 = ((BCNode *)dst1)->next();
                    menu_tree_compare(0, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((BCNode *)dst2)->next()) {
                        dst3 = ((BCNode *)dst2)->next();
                        menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                        if (((BCNode *)dst3)->next()) {
                            menu_tree_link_tail(((BCNode *)dst3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            dst1 = ((BCNode *)newNode)->next();
            menu_tree_compare(0, dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((BCNode *)dst1)->next()) {
                dst2 = ((BCNode *)dst1)->next();
                menu_tree_compare(0, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                if (((BCNode *)dst2)->next()) {
                    dst3 = ((BCNode *)dst2)->next();
                    menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                    if (((BCNode *)dst3)->next()) {
                        menu_tree_link_tail(((BCNode *)dst3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    return newNode;
#pragma cplusplus off
}
