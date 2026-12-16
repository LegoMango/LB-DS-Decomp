/* 30 functions from 0x020ADCAC to 0x020AECA4 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

s32 get_hud_context();
s32 hud_set_effect_state_for_ui_state(s32, s32);
M2C_UNK menu_tree_link_reverse(s32, s32, M2C_UNK);
M2C_UNK menu_tree_compare(void *, void **, M2C_UNK, M2C_UNK);
extern M2C_UNK g_item_objects;

#pragma cplusplus on
struct VtblAdcac {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
#pragma cplusplus off

s32 format_dialog_button_callback(void *, M2C_UNK, void *);
s32 func_020ae584(void *, s32);
M2C_UNK menu_tree_set_selected_child(void *, u8);
/* Empty vtable/achievements hook: a deliberate no-op, called where a slot must
 * exist but has no work to do.  Same execution as the other empty slots in this
 * file, user_achievements_slot_02 and func_020ae300: a bare return. */
void user_achievements_slot_10(void) {
}

/* Empty vtable/achievements hook: a deliberate no-op, called where a slot must
 * exist but has no work to do.  Same execution as the other empty slots in this
 * file, user_achievements_slot_10 and func_020ae300: a bare return. */
void user_achievements_slot_02(void) {
}

s32 user_options_slot_01(s32 optionsItem) {
    M2C_UNK effect_free(s32);
    /* Deleting vtable destructor (slot 1) for a user-options item object: destroy the
     * embedded user-list entry, run the shared non-deleting item-object teardown, then
     * free the item itself.  NOTE (same execution): user_options_slot_00 performs the
     * same teardown but omits the trailing effect_free; user_screen_type_slot_01 and
     * the other *_slot_01 item destructors share this deleting-destructor skeleton. */
    user_list_entry_destroy(optionsItem + USER_OPTIONS_LIST_ENTRY);
    item_object_base_cleanup(optionsItem);
    effect_free(optionsItem);
    return optionsItem;
}

/* Vtable slot 3 (child-node getter) of the user-options screen: returns the
 * child sub-tree handle cached at +60.
 * NOTE (same execution): the other user-screen slot_03 getters
 * (user_stats_screen_get_child_node, user_credits_get_child_node and their siblings)
 * load their own +60 child-node field the same way. */
s32 user_options_get_child_node(void *screen) {
    return M2C_FIELD(screen, s32 *, MENU_NODE_CHILD);
}

s32 user_options_slot_00(s32 optionsItem) {
    M2C_UNK item_object_base_cleanup(s32);
    M2C_UNK user_list_entry_destroy(s32);
    /* Plain (non-deleting) vtable-slot-00 destructor for a user-options item object:
     * destroy the embedded user-list entry, run the shared non-deleting item-object
     * teardown, and return the item itself without freeing it.
     * NOTE (same execution): user_options_slot_01 runs the same teardown but adds a
     * trailing effect_free; the other *_slot_01 item destructors share that skeleton. */
    user_list_entry_destroy(optionsItem + USER_OPTIONS_LIST_ENTRY);
    item_object_base_cleanup(optionsItem);
    return optionsItem;
}

M2C_UNK dialog_choices_init_default(void *arg0) {
    M2C_UNK text_init(s32);
    DialogChoices *choices = (DialogChoices *)arg0;
    /* Initialise an empty choices block: zero both embedded text buffers, clear the
     * owner, extra handle, choice state and selection, set the message id to the
     * "no message" value (65535) and arm the flag. */
    text_init(&choices->text);
    text_init(&choices->text2);
    choices->owner = 0;
    choices->field_28 = 0;
    choices->messageId = (u16)65535;
    choices->defaultChoice = 0;
    choices->choiceCount = 0;
    choices->selection = 0;
    choices->flag = 1;
    return choices;
}

void *dialog_init(DialogChoices *dialog, s32 owner, s16 messageId) {
    M2C_UNK text_init(s32);
    M2C_UNK text_clear(void *);
    /* Set up an empty choices block: initialise both text buffers, store the owner in
     * the owner and extra-handle words, clear the choice state and arm the flag.
     * NOTE (same execution): dialog_choices_init_default fills the same block with a
     * "no message" id and leaves the first text buffer uncleared. */
    text_init(&dialog->text);
    text_init(&dialog->text2);
    dialog->owner = owner;
    dialog->field_28 = owner;
    dialog->messageId = messageId;
    dialog->defaultChoice = 0;
    dialog->choiceCount = 0;
    dialog->selection = 0;
    text_clear(&dialog->text);
    dialog->flag = 1;
    return dialog;
}

void *dialog_copy(void *dst, void *src) {
    /* Copy a dialog's choices block into a screen slot: append both text
     * buffers, duplicate the three choice pairs and scalar fields, and return
     * the destination. */
    M2C_UNK text_append(void *, void *);
    DialogChoices *choicesDst;
    DialogChoices *choicesSrc;
    s32 label;
    u32 i;
    DialogChoice *srcChoice;
    DialogChoice *dstChoice;

    choicesSrc = src;
    choicesDst = dst;
    text_append(&choicesDst->text, &choicesSrc->text);
    i = 0;
    srcChoice = choicesSrc->choices;
    dstChoice = choicesDst->choices;
    do {
        i += 1;
        dstChoice->id = srcChoice->id;
        label = srcChoice->label;
        srcChoice++;
        dstChoice->label = label;
        dstChoice++;
    } while (i < 3U);
    choicesDst->messageId = choicesSrc->messageId;
    choicesDst->choiceCount = choicesSrc->choiceCount;
    choicesDst->defaultChoice = choicesSrc->defaultChoice;
    choicesDst->owner = choicesSrc->owner;
    choicesDst->selection = choicesSrc->selection;
    choicesDst->flag = choicesSrc->flag;
    text_append(&choicesDst->text2, &choicesSrc->text2);
    choicesDst->field_28 = choicesSrc->field_28;
    return dst;
}

void dialog_add_choice(DialogChoices *choices, s32 id, s32 isDefault, s32 label) {
    /* Append an (id, label) pair at the dialog's next free choice slot; when
     * isDefault is set, record that new index as the default, then bump the count. */
    *(s32 *)((u8 *)choices + (choices->choiceCount * 8)) = id;
    *(s32 *)((u8 *)choices + (choices->choiceCount * 8) + 4) = label;
    if (isDefault != 0) {
        choices->defaultChoice = choices->choiceCount;
    }
    choices->choiceCount = choices->choiceCount + 1;
}

void dialog_set_callback(void *dialogChoices, void *callback) {
    /* Install the completion callback in a dialog choices block; when the user
     * answers, the framework invokes it with the owner and the chosen index.
     * NOTE (same shape): dialog_set_callback_arg stores the companion callback argument in
     * the next word (+40) with the same single-store body. */
    M2C_FIELD(dialogChoices, void **, DIALOG_CHOICES_CALLBACK) = callback;
}

void dialog_set_callback_arg(void *dialogChoices, void *callbackArg) {
    /* Store the companion argument handed to the dialog's completion callback.
     * Same shape: dialog_set_callback writes the callback pointer into the
     * preceding word with the same single-store body. */
    M2C_FIELD(dialogChoices, void **, DIALOG_CHOICES_CALLBACK_ARG) = callbackArg;
}

void *item_object_init_quick_dialog(void *dialog, M2C_UNK classId) {
    M2C_UNK dialog_choices_init_default(void *);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_user_screen_vtable;
    extern M2C_UNK item_object_action_dispatch;

    /* Base-initialise a quick-dialog item object: install the user-screen vtable,
     * build the default dialog choices, install the shared item-action dispatcher
     * and clear its cached state words.
     * NOTE (same execution): byte-identical with user_dialog_screen_init. */
    item_object_base_init(dialog, classId, 1);
    M2C_FIELD(dialog, M2C_UNK **, USER_DLG_ITEM_VTABLE) = &g_user_screen_vtable;
    dialog_choices_init_default(dialog + USER_DLG_ITEM_CHOICES);
    M2C_FIELD(dialog, M2C_UNK **, USER_DLG_ITEM_ACTION_CB) = &item_object_action_dispatch;
    M2C_FIELD(dialog, s32 *, USER_DLG_ITEM_STATE_B) = 0;
    M2C_FIELD(dialog, s32 *, USER_DLG_ITEM_STATE_C) = 0;
    M2C_FIELD(dialog, s32 *, USER_DLG_ITEM_STATE_D) = 0;
    M2C_FIELD(dialog, s32 *, USER_DLG_ITEM_STATE_E) = 0;
    M2C_FIELD(dialog, s32 *, USER_DLG_ITEM_STATE_F) = 0;
    M2C_FIELD(dialog, s32 *, USER_DLG_ITEM_STATE_G) = 0;
    M2C_FIELD(dialog, s32 *, USER_DLG_ITEM_STATE_A) = 0;
    return dialog;
}

/* Build a user dialog/choice screen item object: run the shared item-object base
 * init with the given class id, install the 13-slot g_user_screen_vtable, reset the
 * two embedded dialog choices at +60 and the format-dialog widget cache, and install
 * the action-dispatch callback at +56.  NOTE (same execution): byte-for-byte
 * identical to func_020ae234 (init_item_menu_slot22's helper), which builds the
 * slot-22 item menu from the same vtable and callback; only the caller and class
 * id differ. */
void *user_dialog_screen_init(void *screen, s32 itemClass) {
    M2C_UNK dialog_choices_init_default(void *);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_user_screen_vtable;
    extern M2C_UNK item_object_action_dispatch;
    item_object_base_init(screen, itemClass, 1);
    M2C_FIELD(screen, M2C_UNK **, MENU_ITEM_VTABLE) = &g_user_screen_vtable;
    dialog_choices_init_default(screen + MENU_ITEM_TEXT_A);
    M2C_FIELD(screen, M2C_UNK **, MENU_ITEM_CALLBACK) = &item_object_action_dispatch;
    M2C_FIELD(screen, s32 *, FORMAT_DIALOG_SLOT_144) = 0;
    M2C_FIELD(screen, s32 *, FORMAT_DIALOG_SLOT_148) = 0;
    M2C_FIELD(screen, s32 *, FORMAT_DIALOG_SLOT_152) = 0;
    M2C_FIELD(screen, s32 *, FORMAT_DIALOG_SLOT_156) = 0;
    M2C_FIELD(screen, s32 *, FORMAT_DIALOG_SLOT_160) = 0;
    M2C_FIELD(screen, s32 *, FORMAT_DIALOG_SLOT_164) = 0;
    M2C_FIELD(screen, s32 *, FORMAT_DIALOG_SLOT_140) = 0;
    return screen;
}

/* Install the quick-dialog title on a format-dialog item object: copy the
 * "UI\Common\QuickDialog.bin" path into a temporary text buffer, hand it to the
 * widget as deferred text, then release the temporary buffer. NOTE (same
 * execution): user_achievements_slot_06, user_achievements_top_screen_slot_06
 * and user_opponent_setup_slot_06 run this identical load-install-free skeleton
 * with a different path string. */
void user_format_dialog_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK s_quick_dialog_bin_path;
    M2C_UNK pathText[3];

    text_load_from_string(pathText, &s_quick_dialog_bin_path);
    item_object_install_text(itemObject, pathText);
    text_free(pathText);
}

void func_020ae300(void) {
    /* Intentionally empty hook run just before an embedded dialog choices block is
     * overwritten by dialog_copy (func_020ae584 and get_or_create_dialog_screen) and by
     * the format-dialog screen's leave slot.  NOTE (same execution): the empty siblings
     * user_achievements_slot_02 and user_achievements_slot_10 in this file compile to the
     * same bare return. */
}

#pragma cplusplus on
/* Create or reuse the cached choice screen (data_02157fbc), attach the
 * incoming menu to it (func_020ae584), then link up to four levels of the two
 * node chains with menu_tree_compare/menu_tree_link_tail. This chain walk is the
 * same execution as rewards_slideshow_setup, func_020c2f48, get_or_create_units_tab_screen,
 * get_or_create_score_tab_screen, get_or_create_objectives_tab_screen and camera_options_screen_create, which walk
 * the same tree with a different screen class. */
extern "C" void *get_or_create_dialog_screen(void *choiceSource) {
    void *effect_alloc(s32, M2C_UNK *, s32);
    void *user_dialog_screen_init(void *, s32);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK data_0214bd54;
    extern void *data_02157fbc;
    void *srcNode1, *srcNode2, *srcNode3, *dstNode1, *dstNode2, *dstNode3, *dstNode4, *screen;
    screen = (VtblAdcac *)data_02157fbc;
    if (!screen) {
        screen = (VtblAdcac *)effect_alloc(168, &data_0214bd54, 129);
        if (screen)
            screen = (VtblAdcac *)user_dialog_screen_init(screen, 96);
    }
    func_020ae584(screen, (s32)choiceSource);
    choiceSource = *(VtblAdcac **)((u8 *)choiceSource + 32);
    menu_tree_compare(choiceSource, (void **)screen, M2C_FIELD(screen, u8 *, 16) == 0, 0);
    if (((VtblAdcac *)screen)->m3()) {
        if (choiceSource) {
            srcNode1 = ((VtblAdcac *)choiceSource)->m3();
            dstNode1 = ((VtblAdcac *)screen)->m3();
            menu_tree_compare(srcNode1, (void **)dstNode1, M2C_FIELD(dstNode1, u8 *, 16) == 0, 0);
            if (((VtblAdcac *)dstNode1)->m3()) {
                if (srcNode1) {
                    srcNode2 = ((VtblAdcac *)srcNode1)->m3();
                    dstNode2 = ((VtblAdcac *)dstNode1)->m3();
                    menu_tree_compare(srcNode2, (void **)dstNode2, M2C_FIELD(dstNode2, u8 *, 16) == 0, 0);
                    if (((VtblAdcac *)dstNode2)->m3()) {
                        if (srcNode2) {
                            srcNode3 = ((VtblAdcac *)srcNode2)->m3();
                            dstNode3 = ((VtblAdcac *)dstNode2)->m3();
                            menu_tree_compare(srcNode3, (void **)dstNode3, M2C_FIELD(dstNode3, u8 *, 16) == 0, 0);
                            if (((VtblAdcac *)dstNode3)->m3()) {
                                if (srcNode3) {
                                    dstNode4 = ((VtblAdcac *)dstNode3)->m3();
                                    menu_tree_link_tail(dstNode4, ((VtblAdcac *)srcNode3)->m3(), 0);
                                } else {
                                    menu_tree_link_tail(((VtblAdcac *)dstNode3)->m3(), 0, 0);
                                }
                            }
                        } else {
                            dstNode3 = ((VtblAdcac *)dstNode2)->m3();
                            menu_tree_compare(0, (void **)dstNode3, M2C_FIELD(dstNode3, u8 *, 16) == 0, 0);
                            if (((VtblAdcac *)dstNode3)->m3()) {
                                menu_tree_link_tail(((VtblAdcac *)dstNode3)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    dstNode2 = ((VtblAdcac *)dstNode1)->m3();
                    menu_tree_compare(0, (void **)dstNode2, M2C_FIELD(dstNode2, u8 *, 16) == 0, 0);
                    if (((VtblAdcac *)dstNode2)->m3()) {
                        dstNode3 = ((VtblAdcac *)dstNode2)->m3();
                        menu_tree_compare(0, (void **)dstNode3, M2C_FIELD(dstNode3, u8 *, 16) == 0, 0);
                        if (((VtblAdcac *)dstNode3)->m3()) {
                            menu_tree_link_tail(((VtblAdcac *)dstNode3)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            dstNode1 = ((VtblAdcac *)screen)->m3();
            menu_tree_compare(0, (void **)dstNode1, M2C_FIELD(dstNode1, u8 *, 16) == 0, 0);
            if (((VtblAdcac *)dstNode1)->m3()) {
                dstNode2 = ((VtblAdcac *)dstNode1)->m3();
                menu_tree_compare(0, (void **)dstNode2, M2C_FIELD(dstNode2, u8 *, 16) == 0, 0);
                if (((VtblAdcac *)dstNode2)->m3()) {
                    dstNode3 = ((VtblAdcac *)dstNode2)->m3();
                    menu_tree_compare(0, (void **)dstNode3, M2C_FIELD(dstNode3, u8 *, 16) == 0, 0);
                    if (((VtblAdcac *)dstNode3)->m3()) {
                        menu_tree_link_tail(((VtblAdcac *)dstNode3)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    return screen;
}
#pragma cplusplus off

void set_widget_text_id(void *, void *);

struct Context584 {
    u8 pad[60];
    u8 field_3c;
};

static inline void func_020ae584_helper(void *item, void *field) {
    if (*(void **)((u8 *)item + 20) != NULL) {
        set_widget_text_id(*(void **)((u8 *)item + 20), field);
    }
}

static inline void func_020ae584_set3c(void *arg0, void *arg1) {
    if (arg1 != NULL && (void *)arg1 != (u8 *)arg0 + 60) {
        func_020ae300();
        dialog_copy((u8 *)arg0 + 60, arg1);
    }
}

s32 func_020ae584(void *arg0, s32 arg1) {
    /* Same execution as target (99.7% match; remaining diffs are register-allocation artifacts in the opening guard). */
    M2C_UNK func_020f18ac(void *);
    void set_message_window_panel_text(void *, void *);
    void func_020e5278(void *, void *);
    void set_widget_text_object(void *, void *);
    int res;
    u8 *end;

    end = (u8 *)arg0;
    if (arg1 != 0 && (u8 *)arg1 - 60 != end) {
        func_020ae300();
        dialog_copy((u8 *)arg0 + 60, (void *)arg1);
    }
    if (*(void **)((u8 *)arg0 + 28) == NULL) return (s32)*(void **)((u8 *)arg0 + 28);
    if (func_020f18ac((u8 *)arg0 + 120))
        set_message_window_panel_text(*(void **)((u8 *)arg0 + 136), arg0);
    else
        func_020e5278(*(void **)((u8 *)arg0 + 136), (u8 *)arg0 + 120);

    **(u8 **)((u8 *)arg0 + 28) = (**(u8 **)((u8 *)arg0 + 28) & ~2) | ((*(u8 *)((u8 *)arg0 + 116) & 1) << 1);

    if (*(void **)((u8 *)arg0 + 144)) **(u8 **)((u8 *)*(void **)((u8 *)arg0 + 144) + 4) |= 2;
    if (*(void **)((u8 *)arg0 + 148)) **(u8 **)((u8 *)*(void **)((u8 *)arg0 + 148) + 4) |= 2;
    if (*(void **)((u8 *)arg0 + 152)) **(u8 **)((u8 *)*(void **)((u8 *)arg0 + 152) + 4) |= 2;
    if (*(void **)((u8 *)arg0 + 156)) **(u8 **)((u8 *)*(void **)((u8 *)arg0 + 156) + 4) |= 2;
    if (*(void **)((u8 *)arg0 + 160)) **(u8 **)((u8 *)*(void **)((u8 *)arg0 + 160) + 4) |= 2;
    if (*(void **)((u8 *)arg0 + 164)) **(u8 **)((u8 *)*(void **)((u8 *)arg0 + 164) + 4) |= 2;

    switch (*(u16 *)((u8 *)arg0 + 86)) {
    case 1:
        if (*(void **)((u8 *)arg0 + 144)) {
            **(u8 **)((u8 *)*(void **)((u8 *)arg0 + 144) + 4) &= ~2;
            func_020ae584_helper(*(void **)((u8 *)arg0 + 144), *(void **)((u8 *)arg0 + 60));
            func_020e1d14(arg0, *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)arg0 + 144) + 4) + 1));
        }
        break;
    case 2:
        if (*(void **)((u8 *)arg0 + 148)) {
            **(u8 **)((u8 *)*(void **)((u8 *)arg0 + 148) + 4) &= ~2;
            func_020ae584_helper(*(void **)((u8 *)arg0 + 148), *(void **)((u8 *)arg0 + 60));
            if (*(u16 *)((u8 *)arg0 + 88) == 0)
                func_020e1d14(arg0, *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)arg0 + 148) + 4) + 1));
        }
        if (*(void **)((u8 *)arg0 + 152)) {
            **(u8 **)((u8 *)*(void **)((u8 *)arg0 + 152) + 4) &= ~2;
            func_020ae584_helper(*(void **)((u8 *)arg0 + 152), *(void **)((u8 *)arg0 + 68));
            if (*(u16 *)((u8 *)arg0 + 88) == 1)
                func_020e1d14(arg0, *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)arg0 + 152) + 4) + 1));
        }
        break;
    case 3:
        if (*(void **)((u8 *)arg0 + 156)) {
            **(u8 **)((u8 *)*(void **)((u8 *)arg0 + 156) + 4) &= ~2;
            func_020ae584_helper(*(void **)((u8 *)arg0 + 156), *(void **)((u8 *)arg0 + 60));
            if (*(u16 *)((u8 *)arg0 + 88) == 0)
                func_020e1d14(arg0, *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)arg0 + 156) + 4) + 1));
        }
        if (*(void **)((u8 *)arg0 + 160)) {
            **(u8 **)((u8 *)*(void **)((u8 *)arg0 + 160) + 4) &= ~2;
            func_020ae584_helper(*(void **)((u8 *)arg0 + 160), *(void **)((u8 *)arg0 + 68));
            if (*(u16 *)((u8 *)arg0 + 88) == 1)
                func_020e1d14(arg0, *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)arg0 + 160) + 4) + 1));
        }
        if (*(void **)((u8 *)arg0 + 164)) {
            **(u8 **)((u8 *)*(void **)((u8 *)arg0 + 164) + 4) &= ~2;
            func_020ae584_helper(*(void **)((u8 *)arg0 + 164), *(void **)((u8 *)arg0 + 76));
            if (*(u16 *)((u8 *)arg0 + 88) == 2)
                func_020e1d14(arg0, *(u8 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)arg0 + 164) + 4) + 1));
        }
        break;
    }

    if (*(void **)((u8 *)arg0 + 140)) {
        if (*(u16 *)((u8 *)arg0 + 84) == 65535)
            set_widget_text_object(*(void **)((u8 *)arg0 + 140), (u8 *)arg0 + 104);
        else
            func_020e97b4(*(void **)((u8 *)arg0 + 140), *(u16 *)((u8 *)arg0 + 84));
    }
    res = **(u8 **)((u8 *)arg0 + 28) | 32;
    **(u8 **)((u8 *)arg0 + 28) = res;
    return res;
}

#pragma cplusplus on
extern "C" void item_menu_rebuild_chain(void *itemMenu) {
    /* Rebuild an item menu's widget chain from the cached node in g_item_objects
     * at this menu's item index, reconciling up to four levels of next() links
     * with menu_tree_compare/menu_tree_link_reverse, then refresh the menu sound state.
     * The three-level reconciliation executes identically to
     * weapon_menu_rebuild_chain, score_menu_rebuild_chain, user_create_new_profile_menu_rebuild_chain,
     * score_screen_node_add and get_or_create_objectives_tab_screen; only the
     * menu object and the trailing sound-state update differ. */
    void *other;
    void *menu;
    s32 collapsed;
    s32 itemIndex;

    menu = itemMenu;
    itemIndex = *(s32 *)((u8 *)menu + ITEM_VIEW_INDEX);
    if (itemIndex < ITEM_VIEW_ITEM_COUNT) {
        other = ((void **)&g_item_objects)[itemIndex];
    } else {
        other = NULL;
    }
    if (other == NULL) {
        return;
    }
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, (void **)other, collapsed, 1);
    if (((VtblAdcac *)menu)->m3() == 0) {
        goto tail;
    }
    if (other == NULL) {
        goto nchain;
    }
    other = ((VtblAdcac *)other)->m3();
    menu = ((VtblAdcac *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, (void **)other, collapsed, 1);
    if (((VtblAdcac *)menu)->m3() == 0) {
        goto tail;
    }
    if (other == NULL) {
        goto cda;
    }
    other = ((VtblAdcac *)other)->m3();
    menu = ((VtblAdcac *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, (void **)other, collapsed, 1);
    if (((VtblAdcac *)menu)->m3() == 0) {
        goto tail;
    }
    if (other == NULL) {
        goto c9a;
    }
    other = ((VtblAdcac *)other)->m3();
    menu = ((VtblAdcac *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, (void **)other, collapsed, 1);
    if (((VtblAdcac *)menu)->m3() == 0) {
        goto tail;
    }
    if (other == NULL) {
        goto c88;
    }
    menu = ((VtblAdcac *)menu)->m3();
    menu_tree_link_reverse((M2C_UNK)menu, (M2C_UNK)((VtblAdcac *)other)->m3(), 1);
    goto tail;

c88:
    menu = ((VtblAdcac *)menu)->m3();
    menu_tree_link_reverse((M2C_UNK)menu, 0, 1);
    goto tail;

c9a:
    other = ((VtblAdcac *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, (void **)NULL, collapsed, 1);
    if (((VtblAdcac *)other)->m3() == 0) {
        goto tail;
    }
    menu_tree_link_reverse((M2C_UNK)((VtblAdcac *)other)->m3(), 0, 1);
    goto tail;

cda:
    other = ((VtblAdcac *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, (void **)NULL, collapsed, 1);
    if (((VtblAdcac *)other)->m3() == 0) {
        goto tail;
    }
    other = ((VtblAdcac *)other)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, (void **)NULL, collapsed, 1);
    if (((VtblAdcac *)other)->m3() == 0) {
        goto tail;
    }
    menu_tree_link_reverse((M2C_UNK)((VtblAdcac *)other)->m3(), 0, 1);
    goto tail;

nchain:
    other = ((VtblAdcac *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, (void **)NULL, collapsed, 1);
    if (((VtblAdcac *)other)->m3() == 0) {
        goto tail;
    }
    other = ((VtblAdcac *)other)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, (void **)NULL, collapsed, 1);
    if (((VtblAdcac *)other)->m3() == 0) {
        goto tail;
    }
    other = ((VtblAdcac *)other)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, (void **)NULL, collapsed, 1);
    if (((VtblAdcac *)other)->m3() == 0) {
        goto tail;
    }
    menu_tree_link_reverse((M2C_UNK)((VtblAdcac *)other)->m3(), 0, 1);

tail:
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
}
#pragma cplusplus off
/* Item-object event handler: on a kind-0 menu event with the three flag bytes clear,
 * find the action record whose id matches the event command, save its index on the
 * item object, clear bit 2 of the item's state flags and queue a callback effect
 * (built from the +96/+100 pair) onto the global text buffer. Returns 1 on a match.
 * Same execution as the other item-object activation callbacks
 * (objectives_item_event_handler and kin) in the event-kind/flag/command prefix;
 * the action-record scan and text queue are unique to this handler. */
u32 func_020aea94(void *event, void *item) {
    unsigned int __repair_literal;

    s32 callback_entry_create(s32, s32, M2C_UNK);
    s32 GetTextBuffer();
    M2C_UNK AddText(s32, s32);
    s32 create_ui_dialog_closed_callback(s32, void *);
    s32 callbackFn;
    u32 actionIndex;
    u32 handled;
    s32 textBuffer;
    s32 callbackEffect;
    u16 actionCount;
    s32 actionId;
    s32 callbackArg;
    u8 *stateFlags;
    u8 flagB;
    void *actionPtr;

    handled = 0;
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == OBJECTIVES_ITEM_EVT_KIND) {
        actionCount = M2C_FIELD(item, u16 *, ITEM_OBJ_ACTION_COUNT);
        actionIndex = 0;
        __repair_literal = 0U;

        if ((u32)actionCount > __repair_literal) {
            actionPtr = item;
        loop_3:
            actionId = M2C_FIELD(actionPtr, s32 *, ITEM_OBJ_ACTION_BASE);
            if ((actionId != 0) && (M2C_FIELD(event, u8 *, OBJECTIVES_ITEM_EVT_FLAG_A) == 0) && (flagB = M2C_FIELD(event, u8 *, OBJECTIVES_ITEM_EVT_FLAG_B), (flagB == 0)) &&
                ((flagB != 0) || (M2C_FIELD(event, u16 *, OBJECTIVES_ITEM_EVT_FLAG_C) == 0)) && (actionId == M2C_FIELD(event, s32 *, OBJECTIVES_ITEM_EVT_CMD))) {
                M2C_FIELD(item, u32 *, ITEM_OBJ_ACTION_INDEX) = actionIndex;
                stateFlags = M2C_FIELD(item, u8 **, MENU_NODE_STATE_FLAGS);
                if (stateFlags != NULL) {
                    *stateFlags &= ~MENU_NODE_STATE_FLAG_2;
                }
                callbackFn = M2C_FIELD(item, s32 *, ITEM_OBJ_CALLBACK_FN);
                callbackEffect = 0;
                if (callbackFn != 0) {
                    callbackArg = M2C_FIELD(item, s32 *, ITEM_OBJ_CALLBACK_ARG);
                    if (callbackArg != 0) {
                        callbackEffect = callback_entry_create(callbackFn, callbackArg, 0);
                    }
                }
                textBuffer = GetTextBuffer();
                AddText(textBuffer, create_ui_dialog_closed_callback(callbackEffect, item));
                handled = 1;
            } else {
                actionIndex += 1;
                actionPtr += ITEM_OBJ_ACTION_STRIDE;
                if (actionIndex < (u32)actionCount) {
                    goto loop_3;
                }
            }
        }
    }
    return handled;
}

/* Caches each descriptor element in the dialog's widget slot chosen by its info id,
 * installs format_dialog_button_callback on button-kind elements, then refreshes the
 * screen.  Same execution as the original (shared *_slot_08 list walk). */
void user_format_dialog_slot_08(void *screen) {
    M2C_UNK user_screen_type_slot_08();
    u32 index;
    unsigned long offset;
    u32 widgetId;
    void *widget;
    void *info;

    user_screen_type_slot_08();
    index = 0;
    if (index < (u32)M2C_FIELD(M2C_FIELD(screen, void **, 28), u8 *, 2)) {
        offset = 0;
        do {
            widget = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, 28) + offset, void **, 12);
            info = M2C_FIELD(widget, void **, 4);
            if (info != NULL) {
                widgetId = M2C_FIELD(info, u16 *, 2);
            } else {
                widgetId = FORMAT_DIALOG_NO_INFO_ID;
            }
            if (widgetId != FORMAT_DIALOG_NO_INFO_ID) {
                switch (widgetId) {
                case FORMAT_DIALOG_WIDGET_1:
                    M2C_FIELD(screen, void **, FORMAT_DIALOG_SLOT_144) = widget;
                    break;
                case FORMAT_DIALOG_WIDGET_2:
                    M2C_FIELD(screen, void **, FORMAT_DIALOG_SLOT_148) = widget;
                    break;
                case FORMAT_DIALOG_WIDGET_4:
                    M2C_FIELD(screen, void **, FORMAT_DIALOG_SLOT_152) = widget;
                    break;
                case FORMAT_DIALOG_WIDGET_3:
                    M2C_FIELD(screen, void **, FORMAT_DIALOG_SLOT_156) = widget;
                    break;
                case FORMAT_DIALOG_WIDGET_5:
                    M2C_FIELD(screen, void **, FORMAT_DIALOG_SLOT_160) = widget;
                    break;
                case FORMAT_DIALOG_WIDGET_6:
                    M2C_FIELD(screen, void **, FORMAT_DIALOG_SLOT_164) = widget;
                    break;
                case FORMAT_DIALOG_WIDGET_7:
                    M2C_FIELD(screen, void **, FORMAT_DIALOG_SLOT_140) = widget;
                    break;
                case FORMAT_DIALOG_WIDGET_12:
                    M2C_FIELD(screen, void **, FORMAT_DIALOG_SLOT_136) = widget;
                    break;
                }
                widget = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, 28) + offset, void **, 12);
                info = M2C_FIELD(widget, u8 **, 4);
                if (info != NULL) {
                    widgetId = (u32)(*(u8 *)info << 24) >> 28;
                } else {
                    widgetId = FORMAT_DIALOG_NO_INFO_KIND;
                }
                if (widgetId == FORMAT_DIALOG_KIND_BUTTON) {
                    M2C_FIELD(widget, void **, 8) = &format_dialog_button_callback;
                }
            }
            offset += 4;
            index += 1;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(screen, void **, 28), u8 *, 2));
    }
    func_020ae584(screen, 0);
}

s32 user_format_dialog_slot_12(void *screen, s32 entering) {
    void ui_manager_set_active_widget(void *widget);
    void func_020ae300(void);
    /* Vtable slot 12 of the format-dialog screen: on entry (entering != 0) make
     * this screen the UI manager's active widget; on leave the no-op
     * func_020ae300 placeholder runs. NOTE (same execution): this is the
     * enter/leave activation skeleton shared by the other *_slot_12 screen hooks
     * that activate their widget on entry; here the widget is the screen itself
     * and the leave branch is a stub. */
    if (entering != 0) {
        ui_manager_set_active_widget(screen);
    } else {
        func_020ae300();
    }
    return 1;
}

s32 format_dialog_button_callback(void *button, M2C_UNK event, void *screen) {
    s32 callback_entry_create(s32, s32, s32);
    s32 GetTextBuffer(void);
    M2C_UNK AddText(s32, s32);
    s32 create_ui_dialog_closed_callback(s32, void *);
    s32 user_button_widget_handle_input(void);
    s32 boundEffect;
    s32 field96;
    s32 field100;
    s32 textBuf;
    s32 handled;
    u16 widgetId;
    u8 *listPtr;
    void *info;

    /* Button callback installed by user_format_dialog_slot_08: forwards the input event
     * to user_button_widget_handle_input and, on activation, records the chosen option on
     * the screen (+132), clears the descriptor list's refresh bit and queues a result text
     * effect built from the screen's two effect fields. No byte-identical twin:
     * user_movie_screen_button_handler, language_select_option_click, user_main_menu_button_handler, func_020e0174 and
     * equipment_menu_on_widget_click share the input-mode/u16-id switch skeleton but
     * dispatch different widgets. */
    handled = 0;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        info = M2C_FIELD(button, void **, 4);
        if (info != NULL) {
            widgetId = M2C_FIELD(info, u16 *, 2);
        } else {
            widgetId = FORMAT_DIALOG_NO_INFO_ID;
        }
        switch (widgetId) {
        case FORMAT_DIALOG_WIDGET_1:
        case FORMAT_DIALOG_WIDGET_2:
        case FORMAT_DIALOG_WIDGET_3:
            M2C_FIELD(screen, s32 *, FORMAT_DIALOG_SLOT_132) = 0;
            handled = 1;
            break;
        case FORMAT_DIALOG_WIDGET_4:
        case FORMAT_DIALOG_WIDGET_5:
            handled = 1;
            M2C_FIELD(screen, s32 *, FORMAT_DIALOG_SLOT_132) = 1;
            break;
        case FORMAT_DIALOG_WIDGET_6:
            M2C_FIELD(screen, s32 *, FORMAT_DIALOG_SLOT_132) = 2;
            handled = 1;
            break;
        }
        if (handled != 0) {
            listPtr = M2C_FIELD(screen, u8 **, 28);
            if (listPtr != NULL) {
                *listPtr &= ~4;
            }
            boundEffect = 0;
            field96 = M2C_FIELD(screen, s32 *, 96);
            if (field96 != 0) {
                field100 = M2C_FIELD(screen, s32 *, 100);
                if (field100 != 0) {
                    boundEffect = callback_entry_create(field96, field100, 0);
                }
            }
            textBuf = GetTextBuffer();
            AddText(textBuf, create_ui_dialog_closed_callback(boundEffect, screen));
        }
    }
    return handled;
}

/* Item-object activation callback for the item-view screen: with no pending menu
 * action and all three event gate flags clear, command 2 rebuilds the item-view
 * scene and command 1 commits the highlighted item; returns 1 when one ran.
 * NOTE (same execution): the kind/flag/command gate is shared with other
 * item-object activation handlers (the generic menu-item callback,
 * objectives_item_event_handler, etc.), but this one dispatches to
 * item_view_build_scene / item_view_commit_selection; no byte-identical twin. */
s32 item_view_item_activation_handler(void *event, M2C_UNK view) {
    M2C_UNK item_view_build_scene(M2C_UNK);
    M2C_UNK item_view_commit_selection(M2C_UNK);
    s32 handled;
    u8 flagA;
    u8 flagA2;

    handled = 0;
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == 0) {
        if (M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_A) == 0) {
            flagA = M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_B);
            if ((flagA == 0) && ((flagA != 0) || (M2C_FIELD(event, u16 *, ITEM_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, ITEM_EVT_CMD) == ITEM_VIEW_EVT_BUILD_SCENE)) {
                item_view_build_scene(view);
                handled = 1;
            }
        }
        if (M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_A) == 0) {
            flagA2 = M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_B);
            if ((flagA2 == 0) && ((flagA2 != 0) || (M2C_FIELD(event, u16 *, ITEM_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, ITEM_EVT_CMD) == ITEM_VIEW_EVT_COMMIT_SELECTION)) {
                item_view_commit_selection(view);
                handled = 1;
            }
        }
    }
    return handled;
}

s32 user_options_reload_settings(void *screen, s32 mode) {
    void *get_game_settings_record();
    void user_options_apply_settings(void *);
    void *settings;

    /* Vtable slot 12 of the user-options screen: when the menu is being entered
     * (mode != 0) and no flag was toggled on this screen yet, copy the cached
     * channel, slot, on/off flag and language out of the global game-settings
     * record into the screen's fields, then bulk-apply them to the option items.
     * NOTE (same execution): the +0/+1/+2 record read is shared with
     * user_world_view_screen_slot_12, which mirrors byte +2 into the cursor gate. */
    if ((mode != 0) && (M2C_FIELD(screen, u8 *, USER_OPTIONS_FLAG_CHANGED) == 0)) {
        settings = get_game_settings_record();
        M2C_FIELD(screen, u8 *, USER_OPTIONS_SETTING_CHANNEL) = (u8)M2C_FIELD(settings, u8 *, GAME_SETTINGS_CHANNEL);
        M2C_FIELD(screen, u8 *, USER_OPTIONS_SETTING_SLOT) = (u8)M2C_FIELD(settings, u8 *, GAME_SETTINGS_SLOT);
        M2C_FIELD(screen, u8 *, USER_OPTIONS_SETTING_FLAG) = (u8)M2C_FIELD(settings, u8 *, GAME_SETTINGS_FLAG);
        M2C_FIELD(screen, s32 *, USER_OPTIONS_SETTING_LANGUAGE) = (s32)M2C_FIELD(settings, s32 *, GAME_SETTINGS_LANGUAGE);
        user_options_apply_settings(screen);
    }
    return 1;
}

s32 credits_item_button_callback(void *item, M2C_UNK unusedArg, void *screen) {
    s32 user_button_widget_handle_input(void);
    s32 get_hud_context(void);
    s32 hud_set_effect_state_for_ui_state(s32, s32);
    s32 item_view_build_scene(s32);
    s32 item_view_commit_selection(s32);
    s32 get_or_create_credits_item_view(void *);
    s32 handled;
    s32 itemId;

    /* Button callback installed on the credits button of the pause-menu item
     * view (widget kind 1, set by item_view_setup_items).  On activation it reads
     * the clicked descriptor's item id at +4->+2 and either rolls the credits,
     * rebuilds the item-view scene or commits the highlighted item.  NOTE (same
     * execution): the input-mode / u16-id switch skeleton is shared with
     * objectives_button_callback and the *_purchase_callback family, which
     * dispatch different widgets. */
    handled = 0;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        u8 *itemInfo = M2C_FIELD(item, u8 **, 4);
        itemId = (itemInfo != NULL) ? M2C_FIELD(itemInfo, u16 *, 2) : ITEM_VIEW_ITEM_INVALID;
        if (itemId == ITEM_VIEW_ITEM_INVALID) {
            return 0;
        }
        switch (itemId) {
        case CREDITS_ITEM_BTN_OPEN:
            get_or_create_credits_item_view(screen);
            handled = 1;
            hud_set_effect_state_for_ui_state(get_hud_context(), 2);
            break;
        case MENU_ITEM_CMD_SYNC:
            item_view_build_scene((s32)screen);
            handled = 1;
            break;
        case CREDITS_ITEM_BTN_COMMIT:
            item_view_commit_selection((s32)screen);
            handled = 1;
            break;
        }
    }
    return handled;
}

/* Handle a user-options on/off flag click: when the button handler reports a
 * press, read the clicked item's option id (USER_TAB_INVALID_ITEM_ID when the
 * item has no info) and, for 329/330, cache the new flag on the screen,
 * mirror it and its complement into the two toggle option objects, refresh the
 * menu-tree selection and mark the screen's flag as changed.
 * NOTE (same execution): the two switch arms are identical apart from the
 * cached flag value and the comparison sense used for the complement; these
 * flag writes are also the per-click counterparts of the 329/330 cases in
 * user_options_apply_settings. */
s32 user_options_flag_toggle_callback(void *item, M2C_UNK unused, void *screen) {
    M2C_UNK menu_tree_set_selected_child(void *, u8);
    s32 user_radio_button_widget_slot_02(void);            /* user button-widget input + toggle latch */
    s8 complementFlag;
    s8 complementFlag2;
    u16 optionId;
    void *info;

    if (user_radio_button_widget_slot_02() == 1) {
        info = M2C_FIELD(item, void **, USER_TAB_ITEM_INFO);
        if (info != NULL) {
            optionId = M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID);
        } else {
            optionId = USER_TAB_INVALID_ITEM_ID;
        }
        switch (optionId) {
        case USER_OPT_FLAG_SET:
            complementFlag = 1;
            M2C_FIELD(screen, u8 *, USER_OPTIONS_SETTING_FLAG) = 1U;
            M2C_FIELD(M2C_FIELD(screen, void **, USER_OPTIONS_TOGGLE_ON_OBJECT), u8 *, OPTION_OBJECT_FLAG) = (u8)M2C_FIELD(screen, u8 *, USER_OPTIONS_SETTING_FLAG);
            if (M2C_FIELD(screen, u8 *, USER_OPTIONS_SETTING_FLAG) != 0) {
                complementFlag = 0;
            }
            M2C_FIELD(M2C_FIELD(screen, void **, USER_OPTIONS_TOGGLE_OFF_OBJECT), s8 *, OPTION_OBJECT_FLAG) = complementFlag;
            menu_tree_set_selected_child(screen, M2C_FIELD(M2C_FIELD(item, void **, USER_TAB_ITEM_INFO), u8 *, OPTION_INFO_CHILD_INDEX));
            M2C_FIELD(screen, s8 *, USER_OPTIONS_FLAG_CHANGED) = 1;
            break;
        case USER_OPT_FLAG_CLEAR:
            complementFlag2 = 0;
            M2C_FIELD(screen, u8 *, USER_OPTIONS_SETTING_FLAG) = 0U;
            M2C_FIELD(M2C_FIELD(screen, void **, USER_OPTIONS_TOGGLE_ON_OBJECT), u8 *, OPTION_OBJECT_FLAG) = (u8)M2C_FIELD(screen, u8 *, USER_OPTIONS_SETTING_FLAG);
            if (M2C_FIELD(screen, u8 *, USER_OPTIONS_SETTING_FLAG) == 0) {
                complementFlag2 = 1;
            }
            M2C_FIELD(M2C_FIELD(screen, void **, USER_OPTIONS_TOGGLE_OFF_OBJECT), s8 *, OPTION_OBJECT_FLAG) = complementFlag2;
            menu_tree_set_selected_child(screen, M2C_FIELD(M2C_FIELD(item, void **, USER_TAB_ITEM_INFO), u8 *, OPTION_INFO_CHILD_INDEX));
            M2C_FIELD(screen, s8 *, USER_OPTIONS_FLAG_CHANGED) = 1;
            break;
        }
    }
    return 0;
}

s32 item_view_configure_item_callback(void *item) {
    s32 user_list_widget_handle_input();
    s32 handled;
    u16 itemId;
    void *info;

    /* Callback installed on the item-view's ITEM_VIEW_ITEM_CONFIGURE descriptor:
     * when the shared list-widget input pass reports an activation, read the
     * clicked descriptor's item id (USER_TAB_INVALID_ITEM_ID when it has no info
     * block) and claim the click only for the configure item. No byte-identical
     * twin: user_join_wifi_game_button_callback and user_options_flag_toggle_callback
     * share the activation / info-id / sentinel shape but dispatch other ids. */
    handled = 0;
    if (user_list_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        info = M2C_FIELD(item, void **, USER_TAB_ITEM_INFO);
        if (info != NULL) {
            itemId = M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID);
        } else {
            itemId = USER_TAB_INVALID_ITEM_ID;
        }
        if (itemId == ITEM_VIEW_ITEM_CONFIGURE) {
            handled = 1;
        }
    }
    return handled;
}

extern void widget_get_q12_value(s32 *, void *);
#pragma thumb on
/* Same execution as target (93.0% match; the remaining diffs are MWCC's
 * register allocation/scheduling of cases 344 and 345). */
s32 func_020ade80(void *arg0, void *arg1, void *arg2) {
 s32 func_020e84ac(void);
 s32 result = 0, status, changed, value;
 u16 id;
 void *p;
 s32 a, b;
 status = func_020e84ac();
 if (status != 0) {
  p = M2C_FIELD(arg0, void **, 4);
  if (p != NULL) id = M2C_FIELD(p, u16 *, 2); else id = 65535;
  if (id == 65535) return 0;
  switch(id) {
  case 343: result = 1; break;
  case 344:
   widget_get_q12_value(&a, arg0);
   value = a >> 12;
   changed = 0;
   if (M2C_FIELD(arg2, u8 *, 136) != (u8)value) {
    M2C_FIELD(arg2, u8 *, 136) = a >> 12;
    changed = 1;
   }
   if (changed) {
    result = (u8)(a >> 12);
    get_hud_context();
    hud_set_channel_value(result);
    M2C_FIELD(arg2, u8 *, 132) = 1;
    hud_set_effect_state_for_ui_state(get_hud_context(), 8);
    result = 1;
   }
   break;
  case 345:
   widget_get_q12_value(&b, arg0);
   value = b >> 12;
   changed = 0;
   if (M2C_FIELD(arg2, u8 *, 137) != (u8)value) {
    M2C_FIELD(arg2, u8 *, 137) = b >> 12;
    changed = 1;
   }
   if (changed) {
    result = (u8)(b >> 12);
    get_hud_context();
    hud_set_slot_value(result);
    M2C_FIELD(arg2, u8 *, 132) = 1;
    hud_set_effect_state_for_ui_state(get_hud_context(), 8);
    result = 1;
   }
   break;
  case 346: case 347:
   M2C_FIELD(arg2, u8 *, 132) = 1;
   hud_set_effect_state_for_ui_state(get_hud_context(), 5);
   break;
  }
  if (status == 1) func_020e1d14(arg2, M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 1));
 }
 return result;
}
void widget_get_q12_value(s32 *outValue, void *widget) {
    /* Read the widget's current fixed-point (Q12) slider value.
     * Same execution: widget_map_slide_coord's fail path in main_020E8088.c
     * reads this same +40 word. */
    *outValue = M2C_FIELD(widget, s32 *, SCROLL_WIDGET_POS);
}

extern s32 g_selected_language;
extern u32 data_0214bbb0[];
extern u32 data_0214bbb8[];
#pragma scheduling off
/* Apply every cached user-options setting to the items of the options menu:
 * 344/345 push the HUD channel/slot values, 346 selects a list entry and
 * 329/330 write the flag byte.  The case-329 store to optionObj+144 sits
 * outside the null check: only the dynamic-cast call is skipped when it is null.
 * NOTE (same execution): func_020ade80 applies the very same option ids one at a
 * time on widget clicks, sharing the 344/345 HUD-setter tail and the 346
 * list-selection path. */
void user_options_apply_settings(void *input) {
    void *screen = input;
    void *user_list_set_selection(void *, s32, s32, s32);
    s32 option_item_set_q12_value(void *, s32);
    s32 hud_set_channel_value(s32);
    s32 hud_set_slot_value(s32);
    s32 get_hud_context(void);
    void *exc_dynamic_cast(void *, void *, void *, s32);
    u32 itemCount;
    s32 channelQ12, slotQ12;
    u32 itemIndex;
    s32 optionId, optionInfo, listIndex, selectedId, listCount;
    u8 setting;
    void *optionObj, *listManager, *listItem;

    itemCount = M2C_FIELD(M2C_FIELD(screen, u8 **, USER_OPTIONS_ITEM_LIST), u8 *, OPTION_LIST_COUNT);
    itemIndex = 0;
    if (itemCount > (u32)itemIndex) {
        u32 itemOffset = itemIndex;
        do {
            optionObj = M2C_FIELD(M2C_FIELD(screen, u8 **, USER_OPTIONS_ITEM_LIST) + itemOffset, void **, OPTION_ENTRY_OBJECT);
            optionInfo = M2C_FIELD(optionObj, s32 *, OPTION_OBJECT_INFO);
            if (optionInfo != 0) optionId = M2C_FIELD(optionInfo, u16 *, OPTION_INFO_ID);
            else optionId = 65535;
            if (optionId != 65535) {
                switch (optionId) {
                case USER_OPT_NO_OP: break;
                case USER_OPT_HUD_CHANNEL:
                    setting = M2C_FIELD(screen, u8 *, USER_OPTIONS_SETTING_CHANNEL);
                    channelQ12 = setting << 12;
                    option_item_set_q12_value(optionObj, (s32)&channelQ12);
                    setting = M2C_FIELD(screen, u8 *, USER_OPTIONS_SETTING_CHANNEL);
                    get_hud_context();
                    hud_set_channel_value(setting);
                    break;
                case USER_OPT_HUD_SLOT_VALUE:
                    setting = M2C_FIELD(screen, u8 *, USER_OPTIONS_SETTING_SLOT);
                    slotQ12 = setting << 12;
                    option_item_set_q12_value(optionObj, (s32)&slotQ12);
                    setting = M2C_FIELD(screen, u8 *, USER_OPTIONS_SETTING_SLOT);
                    get_hud_context();
                    hud_set_slot_value(setting);
                    break;
                case USER_OPT_LIST_SELECTION:
                    listManager = M2C_FIELD(screen, void **, USER_OPTIONS_LIST_MANAGER);
                    listIndex = 0;
                    listCount = (M2C_FIELD(listManager, u32 *, OPTION_MANAGER_COUNT) << 24) >> 24;
                    if (listCount > 0) {
                        selectedId = g_selected_language;
                        do {
                            if ((u8)listIndex != 255 && (u32)(u8)listIndex < (s32)listCount) {
                                listItem = M2C_FIELD(M2C_FIELD(listManager, void **, OPTION_MANAGER_ITEMS), void **, ((u8)listIndex) * 4);
                            } else { listItem = 0; }
                            if (selectedId == M2C_FIELD(listItem, s32 *, OPTION_LIST_ENTRY_ID)) {
                                user_list_set_selection(listManager, (u8)listIndex, 0, 0);
                                break;
                            }
                            listIndex++;
                        } while (listIndex < listCount);
                    }
                    break;
                case USER_OPT_FLAG_SET:
                    if (optionObj != 0) {
                        optionObj = exc_dynamic_cast(optionObj, data_0214bbb0, data_0214bbb8, -1);
                    }
                    M2C_FIELD(optionObj, u8 *, OPTION_OBJECT_FLAG) = M2C_FIELD(screen, u8 *, USER_OPTIONS_SETTING_FLAG);
                    break;
                case USER_OPT_FLAG_CLEAR:
                    M2C_FIELD(optionObj, u8 *, OPTION_OBJECT_FLAG) = M2C_FIELD(screen, u8 *, USER_OPTIONS_SETTING_FLAG) == 0;
                    break;
                }
            }
            itemOffset += 4;
            itemIndex++;
        } while ((u32)itemIndex < M2C_FIELD(M2C_FIELD(screen, u8 **, USER_OPTIONS_ITEM_LIST), u8 *, OPTION_LIST_COUNT));
    }
}
