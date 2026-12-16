/* 17 functions from 0x020B38D0 to 0x020B486C (main), found by ds-decomp. */
#include "common.h"
#include "menu_node.h"
extern void *g_item_objects[];
#pragma cplusplus on
#pragma cplusplus off


#pragma thumb on
#pragma cplusplus on
/* Campaign-setup layer slot: three words copied from the parallel source arrays
 * (SlotA/B/C at +580/+616/+652 of the screen) plus an unused tail word.
 * `b` points to a slot element whose own +4 object carries the layout caption
 * and refresh flag set by campaign_setup_write_layer_slot. */
struct Slot3d7c {
    s32 a;
    void *b;
    s32 c;
    s32 d;
};
struct Block3d7c {
    struct Slot3d7c slots[9];
    u32 tail[2];
};
struct Host3d7c {
    u8 pad0[80];
    struct Block3d7c blocks[2];
    u8 pad1[196];
    s32 srcA[9];
    void *srcB[9];
    s32 srcC[9];
};
extern "C" void *equipment_menu_create(int);
extern "C" void menu_tree_compare(void *, void *, int, int);
extern "C" void menu_tree_link_reverse(void *, void *, int);
extern "C" int get_hud_context();
extern "C" void hud_set_effect_state_for_ui_state(int, int);
extern "C" void hud_set_mode(int, int);
extern "C" void hud_request_graphic(int, int);
#pragma cplusplus on
/*
 * Applies the selected item on the campaign/customize-army setup screen: if the
 * item has no detail view (or its detail kind still asks for the menu view) a
 * menu detail effect is created, then the three-level menu tree is walked with
 * mode-1 comparison events and the slot is marked as selected.
 * The b1a / b2c / b6c / nchain blocks have the same execution as the primary
 * chain, each with one fewer tree level to visit. menu_tree_refresh,
 * menu_tree_link_reverse and customize_army_apply_item share the same tree walk but
 * differ in setup and tail, so none has identical execution to this function.
 */

#pragma cplusplus off

#pragma opt_schedule off
/* Same execution as the target: item setup, animation state, and slot flag updates. */

#pragma scheduling off
/* NOTE (same execution): no other function in this project has identical execution;
 * the selected-layer/slot base computation (CAMP_LAYER_STRIDE * (layer - 1), then slot << 4)
 * is shared with campaign_setup_remove_item_effect, and the per-slot flag update
 * (flags |= 4; field12 = ...) loop inside this function matches its own second half. */
void user_campaign_setup_slot_09(void *arg0) {
    u8 func_020b0bb0(s32, s32, s32);
    void func_0203e934(void *);
    s32 func_020b3ce8(s32 *, void *);
    void func_0200e910(void *, void *, void *);
    void func_0203e760(void *, void *, void *, s32, s32);
    void user_achievements_top_screen_slot_09(void *);
    u8 *p = arg0;
    u8 *base;
    u8 *q;
    u8 *r;
    s32 i;
    s32 off;
    s32 g, f, e, d, c, b, a;
    if (!p[536] && M2C_FIELD(p, s32 *, 60)) {
        i = p[64] - 1;
        base = p + i * 152;
        p[536] =
            func_020b0bb0(M2C_FIELD(p, s32 *, 60), M2C_FIELD(p, s32 *, 692), M2C_FIELD(base + M2C_FIELD(base, s32 *, 76) * 16, s32 *, 92));
    }
    if (p[537]) {
        func_0203e934(p + 540);
        if (p[572]) {
            func_020b3ce8(&g, p + 540);
            a = 2048;
            func_0200e910(&b, &g, &a);
            i = b >> 12;
            base = p + (p[64] - 1) * 152;
            q = M2C_FIELD(base + M2C_FIELD(base, s32 *, 76) * 16, u8 **, 88);
            r = M2C_FIELD(q, u8 **, 4);
            if (r)
                r[0] |= 4;
            base = p + (p[64] - 1) * 152;
            q = M2C_FIELD(base + M2C_FIELD(base, s32 *, 76) * 16, u8 **, 88);
            M2C_FIELD(q, u8 **, 4)[12] = i;
        } else if (p[538]) {
            f = 126976;
            e = 0;
            func_0203e760(p + 540, &f, &e, 1000, 1);
            p[538] = 0;
        } else {
            d = 0;
            c = 126976;
            func_0203e760(p + 540, &d, &c, 1000, 1);
            p[538] = 1;
        }
    } else {
        s32 idx;
        for (idx = 0, off = 0; idx < 9; idx++, off += 16) {
            base = p + p[64] * 152 + off;
            if (M2C_FIELD(base, s32 *, -60)) {
                q = M2C_FIELD(base, u8 **, -64);
                r = M2C_FIELD(q, u8 **, 4);
                if (r)
                    r[0] |= 4;
                base = p + p[64] * 152 + off;
                q = M2C_FIELD(base, u8 **, -64);
                M2C_FIELD(q, u8 **, 4)[12] = 31;
            }
        }
    }
    user_achievements_top_screen_slot_09(p);
    q = M2C_FIELD(p, u8 **, 28);
    q[0] &= ~32;
}
#pragma scheduling on
/* Copy a lerp state's current interpolated output (LERP_OUTPUT, +28) to *out.
 * NOTE (same execution): no other function is known to have an identical body. */
s32 lerp_read_output(s32 *out, void *state) {
    *out = M2C_FIELD(state, s32 *, LERP_OUTPUT);
}

#pragma thumb on
/* Removes the selected item on the campaign-setup screen: a thin forwarding
 * entry point to campaign_setup_remove_item_effect.
 * NOTE (same execution): no other function has an identical body. */
void campaign_setup_remove_item(void *screen) {
    void campaign_setup_remove_item_effect(void *);
    campaign_setup_remove_item_effect(screen);
}

#pragma thumb on
/* Open the detail/selection UI for the item in the campaign setup screen's
 * selected layer slot: try the item UI effect first, fall back to the item-info
 * menu, then set the HUD effect state. NOTE (same execution): computing the
 * selected layer/slot base (CAMP_LAYER_STRIDE * (layer - 1), then slot << 4)
 * is shared with user_campaign_setup_slot_09. */
void campaign_setup_remove_item_effect(void *screen) {
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    void get_or_create_item_info_menu(s32, s32, void *);
    s32 ui_effect_create_for_item(s32, s32, s32, void *);
    s32 itemId;
    void *layer;

    layer = (u8 *)screen + (CAMP_LAYER_STRIDE * (*(u8 *)((u8 *)screen + CAMP_SCREEN_LAYER_SELECT) - 1));
    itemId = *(s32 *)((u8 *)layer + (*(s32 *)((u8 *)layer + CAMP_LAYER_SELECTED_SLOT) << 4) + CAMP_LAYER_SLOT_ITEM);
    if (ui_effect_create_for_item(*(s32 *)((u8 *)screen + CAMP_SCREEN_ITEM_LIST), itemId, 0, screen) == 0) {
        get_or_create_item_info_menu(*(s32 *)((u8 *)screen + CAMP_SCREEN_ITEM_LIST), itemId, screen);
    }
    hud_set_effect_state_for_ui_state(get_hud_context(), CAMP_REMOVE_ITEM_HUD_STATE);
}
s32 user_campaign_setup_slot_12(M2C_UNK screen, s32 active) {
    M2C_UNK menu_clear_row_if_visible(s32, M2C_UNK, M2C_UNK);
    M2C_UNK get_hud_context();
    M2C_UNK hud_refresh_unit_icons();
    extern s32 g_game_state_root;
    /* Refresh the HUD icons when the campaign-setup node is activated; when it
     * is deactivated, clear the campaign-setup menu row. NOTE (same execution):
     * the activate/deactivate skeleton is shared with user_red_brick_reward_slot_12,
     * user_multiplayer_menu_slot_12 and user_objectives_screen_slot_12. */
    if (active != 0) {
        get_hud_context();
        hud_refresh_unit_icons();
    } else {
        menu_clear_row_if_visible(g_game_state_root, CAMP_SETUP_MENU_ROW, 1);
    }
    return 1;
}

/* Fills the campaign-setup screen's three layer grids in order (layers 0, 1, 2),
 * each from its own nine source slots. NOTE (same execution):
 * user_units_tab_slot_01, user_score_tab_slot_01 and
 * user_pause_menu_top_screen_slot_01 share this r0-forwarding three-call chain. */
void campaign_setup_fill_layers(M2C_UNK screen) {
    void campaign_setup_fill_layer0();
    void campaign_setup_fill_layer1(M2C_UNK);
    /* campaign_setup_fill_layer2 declared below */
    campaign_setup_fill_layer0();
    campaign_setup_fill_layer1(screen);
    campaign_setup_fill_layer2(screen);
}

#pragma thumb on
void campaign_setup_write_layer_slot(void *screen, s32 layer, s32 slot, s16 captionTextId, s32 sourceIndex) {
    /* Copies one entry of the three parallel source arrays into a layer slot, labels the
     * slot element with a caption text id and refresh flag, then stores the last word.
     * NOTE (same execution): the caption/flag update repeats campaign_setup_select_unit_slot;
     * the three layer fillers (campaign_setup_fill_layer0/_020b4138/_020b448c) share one execution. */
    struct Host3d7c *state = screen;
    void *elem;
    u8 *p;

    state->blocks[layer].slots[slot].a = state->srcA[sourceIndex];
    state->blocks[layer].slots[slot].b = state->srcB[sourceIndex];
    elem = state->blocks[layer].slots[slot].b;
    *(s16 *)(*(u8 **)((u8 *)elem + 4) + CAMP_ITEM_VIEW_TEXT_ID) = captionTextId;
    p = *(u8 **)((u8 *)elem + 4);
    if (p != NULL) {
        *p |= CAMP_ITEM_VIEW_REFRESH_FLAG;
    }
    state->blocks[layer].slots[slot].c = state->srcC[sourceIndex];
}

// Fills the 9 slots of layer 0: for each slot that has an object, its virtual
// method picks a layout, then campaign_setup_write_layer_slot copies the slot data in. The
// screen's `kind` byte (65..87) selects which layout table is used.
// campaign_setup_fill_layer1 (layer 1) and campaign_setup_fill_layer2 (layer 2) run the same logic on the
// other two layers, differing only in the slot offset and layer index.
void campaign_setup_fill_layer0(void *arg0) {
    void campaign_setup_write_layer_slot(void *, int, int, short, int);
    void *sp4;
    s32 i;
    s8 kind;
    u32 value;
    void **obj;
    kind = M2C_FIELD(M2C_FIELD(arg0, void **, 692), s8 *, 8);
    i = 0;
    sp4 = arg0;
    do {
        obj = M2C_FIELD(sp4, void ***, 92);
        if (obj != NULL) {
            value = M2C_FIELD(*obj, u32(**)(void *), 36)(obj);
            if (kind <= 75) {
                if (kind >= 73) {
                    if (kind == 73)
                        goto k73;
                    if (kind != 75)
                        goto done;
                    goto k75;
                } else {
                    if (kind <= 69 && kind >= 65) {
                        if (kind == 65)
                            goto k65;
                        if (kind != 69)
                            goto done;
                        goto k69;
                    }
                }
            } else {
                if (kind <= 80) {
                    if (kind != 80)
                        goto done;
                    goto k80;
                }
                if (kind != 87)
                    goto done;
                goto k87;
            }
            goto done;
        k75:
            switch (value) {
            case 1:
                campaign_setup_write_layer_slot(arg0, 0, i, 1038, 6);
                break;
            case 2:
                campaign_setup_write_layer_slot(arg0, 0, i, 1038, 7);
                break;
            case 3:
                campaign_setup_write_layer_slot(arg0, 0, i, 1038, 8);
                break;
            case 4:
                campaign_setup_write_layer_slot(arg0, 0, i, 1038, 5);
                break;
            case 5:
                campaign_setup_write_layer_slot(arg0, 0, i, 1038, 2);
                break;
            }
            goto done;
        k87:
            switch (value) {
            case 1:
                campaign_setup_write_layer_slot(arg0, 0, i, 1039, 1);
                break;
            case 2:
                campaign_setup_write_layer_slot(arg0, 0, i, 1039, 0);
                break;
            case 3:
                campaign_setup_write_layer_slot(arg0, 0, i, 1039, 4);
                break;
            case 4:
                campaign_setup_write_layer_slot(arg0, 0, i, 1039, 3);
                break;
            case 5:
                campaign_setup_write_layer_slot(arg0, 0, i, 1039, 7);
                break;
            case 6:
                campaign_setup_write_layer_slot(arg0, 0, i, 1039, 6);
                break;
            }
            goto done;
        k80:
            switch (value) {
            case 1:
                campaign_setup_write_layer_slot(arg0, 0, i, 1038, 2);
                break;
            case 2:
                campaign_setup_write_layer_slot(arg0, 0, i, 1038, 1);
                break;
            case 3:
                campaign_setup_write_layer_slot(arg0, 0, i, 1038, 4);
                break;
            case 4:
                campaign_setup_write_layer_slot(arg0, 0, i, 1038, 0);
                break;
            case 5:
                campaign_setup_write_layer_slot(arg0, 0, i, 1038, 3);
                break;
            }
            goto done;
        k73:
            switch (value) {
            case 1:
                campaign_setup_write_layer_slot(arg0, 0, i, 1039, 3);
                break;
            case 2:
                campaign_setup_write_layer_slot(arg0, 0, i, 1039, 4);
                break;
            case 3:
                campaign_setup_write_layer_slot(arg0, 0, i, 1039, 7);
                break;
            case 4:
                campaign_setup_write_layer_slot(arg0, 0, i, 1039, 5);
                break;
            case 5:
                campaign_setup_write_layer_slot(arg0, 0, i, 1039, 8);
                break;
            }
            goto done;
        k69:
            switch (value) {
            case 1:
                campaign_setup_write_layer_slot(arg0, 0, i, 1038, 3);
                break;
            case 2:
                campaign_setup_write_layer_slot(arg0, 0, i, 1038, 4);
                break;
            case 3:
                campaign_setup_write_layer_slot(arg0, 0, i, 1038, 1);
                break;
            case 4:
                campaign_setup_write_layer_slot(arg0, 0, i, 1038, 7);
                break;
            case 5:
                campaign_setup_write_layer_slot(arg0, 0, i, 1038, 5);
                break;
            case 6:
                campaign_setup_write_layer_slot(arg0, 0, i, 1038, 8);
                break;
            }
            goto done;
        k65:
            switch (value) {
            case 1:
                campaign_setup_write_layer_slot(arg0, 0, i, 1039, 0);
                break;
            case 2:
                campaign_setup_write_layer_slot(arg0, 0, i, 1039, 1);
                break;
            case 3:
                campaign_setup_write_layer_slot(arg0, 0, i, 1039, 4);
                break;
            case 4:
                campaign_setup_write_layer_slot(arg0, 0, i, 1039, 7);
                break;
            case 5:
                campaign_setup_write_layer_slot(arg0, 0, i, 1039, 6);
                break;
            }
        done:;
        }
        i++;
        sp4 = (u8 *)sp4 + 16;
    } while (i < 9);
}

// Fills the 9 slots of layer 1: for each slot that has an object, its virtual
// method returns a layout index, and campaign_setup_write_layer_slot copies the chosen source
// data into the slot. The screen's `kind` byte (65..87) selects which layout
// table is used. NOTE: campaign_setup_fill_layer0 (layer 0) and campaign_setup_fill_layer2 (layer 2) have
// the same execution — only the slot offset (92/244/396) and layer index differ.
void campaign_setup_fill_layer1(int arg) {
    void *arg0 = (void *)arg;
    void *slot;
    s32 i;
    s8 kind;
    u32 value;
    void **obj;
    kind = M2C_FIELD(M2C_FIELD(arg0, void **, 692), s8 *, 8);
    i = 0;
    slot = arg0;
    for (; i < 9; i++, slot += 16) {
        obj = M2C_FIELD(slot, void ***, 244);
        if (obj != NULL) {
            value = M2C_FIELD(*obj, u32(**)(void *), 36)(obj);
            if (kind <= 75) {
                if (kind >= 73) {
                    if (kind == 73)
                        goto k73;
                    if (kind != 75)
                        goto done;
                    goto k75;
                } else {
                    if (kind <= 69 && kind >= 65) {
                        if (kind == 65)
                            goto k65;
                        if (kind != 69)
                            goto done;
                        goto k69;
                    }
                }
            } else {
                if (kind <= 80) {
                    if (kind != 80)
                        goto done;
                    goto k80;
                }
                if (kind != 87)
                    goto done;
                goto k87;
            }
            goto done;
        k75:
            switch (value) {
            case 1:
                campaign_setup_write_layer_slot(arg0, 1, i, 1038, 1);
                break;
            case 2:
                campaign_setup_write_layer_slot(arg0, 1, i, 1038, 4);
                break;
            case 3:
                campaign_setup_write_layer_slot(arg0, 1, i, 1038, 5);
                break;
            case 4:
                campaign_setup_write_layer_slot(arg0, 1, i, 1038, 8);
                break;
            case 5:
                campaign_setup_write_layer_slot(arg0, 1, i, 1038, 7);
                break;
            case 6:
                campaign_setup_write_layer_slot(arg0, 1, i, 1038, 6);
                break;
            }
            goto done;
        k87:
            switch (value) {
            case 1:
                campaign_setup_write_layer_slot(arg0, 1, i, 1039, 6);
                break;
            case 2:
                campaign_setup_write_layer_slot(arg0, 1, i, 1039, 7);
                break;
            case 3:
                campaign_setup_write_layer_slot(arg0, 1, i, 1039, 3);
                break;
            case 4:
                campaign_setup_write_layer_slot(arg0, 1, i, 1039, 4);
                break;
            case 5:
                campaign_setup_write_layer_slot(arg0, 1, i, 1039, 5);
                break;
            }
            goto done;
        k80:
            switch (value) {
            case 1:
                campaign_setup_write_layer_slot(arg0, 1, i, 1038, 8);
                break;
            case 2:
                campaign_setup_write_layer_slot(arg0, 1, i, 1038, 7);
                break;
            case 3:
                campaign_setup_write_layer_slot(arg0, 1, i, 1038, 4);
                break;
            case 4:
                campaign_setup_write_layer_slot(arg0, 1, i, 1038, 3);
                break;
            case 5:
                campaign_setup_write_layer_slot(arg0, 1, i, 1038, 0);
                break;
            }
            goto done;
        k73:
            switch (value) {
            case 1:
                campaign_setup_write_layer_slot(arg0, 1, i, 1039, 0);
                break;
            case 2:
                campaign_setup_write_layer_slot(arg0, 1, i, 1039, 1);
                break;
            case 3:
                campaign_setup_write_layer_slot(arg0, 1, i, 1039, 4);
                break;
            case 4:
                campaign_setup_write_layer_slot(arg0, 1, i, 1039, 5);
                break;
            case 5:
                campaign_setup_write_layer_slot(arg0, 1, i, 1039, 8);
                break;
            }
            goto done;
        k69:
            switch (value) {
            case 1:
                campaign_setup_write_layer_slot(arg0, 1, i, 1038, 2);
                break;
            case 2:
                campaign_setup_write_layer_slot(arg0, 1, i, 1038, 5);
                break;
            case 3:
                campaign_setup_write_layer_slot(arg0, 1, i, 1038, 8);
                break;
            case 4:
                campaign_setup_write_layer_slot(arg0, 1, i, 1038, 4);
                break;
            case 5:
                campaign_setup_write_layer_slot(arg0, 1, i, 1038, 3);
                break;
            }
            goto done;
        k65:
            switch (value) {
            case 1:
                campaign_setup_write_layer_slot(arg0, 1, i, 1039, 3);
                break;
            case 2:
                campaign_setup_write_layer_slot(arg0, 1, i, 1039, 4);
                break;
            case 3:
                campaign_setup_write_layer_slot(arg0, 1, i, 1039, 1);
                break;
            case 4:
                campaign_setup_write_layer_slot(arg0, 1, i, 1039, 5);
                break;
            case 5:
                campaign_setup_write_layer_slot(arg0, 1, i, 1039, 8);
                break;
            }
        done:;
        }
    }
}

// Fills the 9 slots of layer 2: for each slot that has an object, its virtual
// method returns a layout index, and campaign_setup_write_layer_slot copies the chosen source
// data into the slot. The screen's `kind` byte (65..87) selects which layout
// table is used. NOTE: campaign_setup_fill_layer0 (layer 0) and campaign_setup_fill_layer1 (layer 1) have
// the same execution — only the slot offset (396) and layer index differ.
s32 campaign_setup_fill_layer2(void *arg0) {
    void campaign_setup_write_layer_slot(void *, int, int, short, int);
    void *slot;
    s32 i;
    s8 kind;
    u32 value;
    void **obj;
    kind = M2C_FIELD(M2C_FIELD(arg0, void **, 692), s8 *, 8);
    i = 0;
    slot = arg0;
    do {
        obj = M2C_FIELD(slot, void ***, 396);
        if (obj != NULL) {
            value = M2C_FIELD(*obj, u32(**)(void *), 36)(obj);
            if (kind <= 75) {
                if (kind >= 73) {
                    if (kind == 73)
                        goto k73;
                    if (kind != 75)
                        goto done;
                    goto k75;
                } else {
                    if (kind <= 69 && kind >= 65) {
                        if (kind == 65)
                            goto k65;
                        if (kind != 69)
                            goto done;
                        goto k69;
                    }
                }
            } else {
                if (kind <= 80) {
                    if (kind != 80)
                        goto done;
                    goto k80;
                }
                if (kind != 87)
                    goto done;
                goto k87;
            }
            goto done;
        k75:
            switch (value) {
            case 1:
                campaign_setup_write_layer_slot(arg0, 2, i, 1038, 0);
                break;
            case 2:
                campaign_setup_write_layer_slot(arg0, 2, i, 1038, 1);
                break;
            case 3:
                campaign_setup_write_layer_slot(arg0, 2, i, 1038, 4);
                break;
            case 4:
                campaign_setup_write_layer_slot(arg0, 2, i, 1038, 5);
                break;
            }
            goto done;
        k87:
            switch (value) {
            case 1:
                campaign_setup_write_layer_slot(arg0, 2, i, 1039, 7);
                break;
            case 2:
                campaign_setup_write_layer_slot(arg0, 2, i, 1039, 4);
                break;
            case 3:
                campaign_setup_write_layer_slot(arg0, 2, i, 1039, 1);
                break;
            case 4:
                campaign_setup_write_layer_slot(arg0, 2, i, 1039, 2);
                break;
            }
            goto done;
        k80:
            switch (value) {
            case 1:
                campaign_setup_write_layer_slot(arg0, 2, i, 1038, 4);
                break;
            case 2:
                campaign_setup_write_layer_slot(arg0, 2, i, 1038, 7);
                break;
            case 3:
                campaign_setup_write_layer_slot(arg0, 2, i, 1038, 8);
                break;
            case 4:
                campaign_setup_write_layer_slot(arg0, 2, i, 1038, 5);
                break;
            case 5:
                campaign_setup_write_layer_slot(arg0, 2, i, 1038, 2);
                break;
            }
            goto done;
        k73:
            switch (value) {
            case 1:
                campaign_setup_write_layer_slot(arg0, 2, i, 1039, 2);
                break;
            case 2:
                campaign_setup_write_layer_slot(arg0, 2, i, 1039, 5);
                break;
            case 3:
                campaign_setup_write_layer_slot(arg0, 2, i, 1039, 4);
                break;
            case 4:
                campaign_setup_write_layer_slot(arg0, 2, i, 1039, 1);
                break;
            case 5:
                campaign_setup_write_layer_slot(arg0, 2, i, 1039, 0);
                break;
            }
            goto done;
        k69:
            switch (value) {
            case 1:
                campaign_setup_write_layer_slot(arg0, 2, i, 1038, 7);
                break;
            case 2:
                campaign_setup_write_layer_slot(arg0, 2, i, 1038, 4);
                break;
            case 3:
                campaign_setup_write_layer_slot(arg0, 2, i, 1038, 1);
                break;
            case 4:
                campaign_setup_write_layer_slot(arg0, 2, i, 1038, 2);
                break;
            }
            goto done;
        k65:
            switch (value) {
            case 1:
                campaign_setup_write_layer_slot(arg0, 2, i, 1039, 7);
                break;
            case 2:
                campaign_setup_write_layer_slot(arg0, 2, i, 1039, 4);
                break;
            case 3:
                campaign_setup_write_layer_slot(arg0, 2, i, 1039, 0);
                break;
            case 4:
                campaign_setup_write_layer_slot(arg0, 2, i, 1039, 1);
                break;
            case 5:
                campaign_setup_write_layer_slot(arg0, 2, i, 1039, 2);
                break;
            }
        done:;
        }
        i++;
        slot = (u8 *)slot + 16;
    } while (i < 9);
    return (s32)slot;
}

/* Vtable slot 3 (child-node getter) of the user campaign setup screen: returns
 * the child sub-tree handle cached at MENU_NODE_CHILD.
 * NOTE (same execution): byte-identical to the other user-screen slot_03
 * child-node getters (user_options_get_child_node and siblings). */
s32 user_campaign_setup_get_child_node(void *screen) {
    return M2C_FIELD(screen, s32 *, MENU_NODE_CHILD);
}

void *weapon_menu_init(void *menu) {
    s32 weapon_menu_create_sub(M2C_UNK);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK text_init(void *);
    M2C_UNK zero_memory(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_weapon_menu_vtable;
    extern M2C_UNK weapon_menu_item_event_handler;
    /* Build a fresh weapon-menu item object: install its widget-binding vtable
     * and activation callback, create the child menu, reset the embedded text
     * and clear the cached widget slots.
     * NOTE (same execution): user_create_new_profile_node_init is the identical
     * 24-instruction sequence with a different class, vtable, child helper and
     * callback; menu_item_init and user_profile_card_init share the outline. */
    item_object_base_init(menu, WEAPON_MENU_ITEM_CLASS, 1);
    M2C_FIELD(menu, M2C_UNK **, 0) = &g_weapon_menu_vtable;
    M2C_FIELD(menu, s32 *, MENU_NODE_CHILD) = 0;
    M2C_FIELD(menu, s8 *, MENU_NODE_FLAG_40) = 0;
    M2C_FIELD(menu, s8 *, MENU_NODE_FLAG_41) = 1;
    text_init(menu + WEAPON_MENU_TEXT_WIDGET);
    M2C_FIELD(menu, s32 *, MENU_NODE_CHILD) = weapon_menu_create_sub(0);
    M2C_FIELD(menu, s8 *, MENU_NODE_FLAG_40) = 0;
    text_clear(menu + WEAPON_MENU_TEXT_WIDGET);
    zero_memory(menu + WEAPON_MENU_WIDGET_SLOT_BASE, 0, WEAPON_MENU_SLOT_BYTES);
    M2C_FIELD(menu, M2C_UNK **, ITEM_EVT_CALLBACK) = &weapon_menu_item_event_handler;
    return menu;
}

#pragma thumb on
/* Vtable slot 06 of the cheat-keyboard screen: loads the "UI\\FE\\CheatKeyboardScreen.bin"
 * title into a temporary TextBuffer, installs it on the item object as its text
 * effect and frees the temporary buffer.
 * NOTE (same execution): this load/install/free sequence is byte-identical to
 * user_options_slot_06, user_stats_screen_slot_06 and the other *_slot_06 text
 * installers; only the path differs. */
void user_cheat_keyboard_screen_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free();
    extern M2C_UNK g_cheat_keyboard_screen_text_path;
    TextBuffer titleText;

    text_load_from_string((M2C_UNK *)&titleText, &g_cheat_keyboard_screen_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

/* Vtable slot 00 of the cheat-keyboard screen: plain (non-deleting) destructor.
 * Frees the title text widget at CHEAT_KEYBOARD_SCREEN_TEXT_WIDGET, runs the shared
 * item-object teardown (base vtable and deferred-refresh tree) and returns the object
 * without releasing it. NOTE (same execution): user_store_hints_top_slot_00 and
 * user_store_concept_art_top_slot_00 run the same free/cleanup/return chain with a
 * different widget offset; user_background_widget_slot_00 uses another teardown helper;
 * user_cheat_keyboard_screen_slot_01 adds a trailing effect_free. */
s32 user_cheat_keyboard_screen_slot_00(s32 itemObject) {
    M2C_UNK item_object_base_cleanup(s32);
    M2C_UNK text_free(s32);
    text_free(itemObject + CHEAT_KEYBOARD_SCREEN_TEXT_WIDGET);
    item_object_base_cleanup(itemObject);
    return itemObject;
}

s32 user_cheat_keyboard_screen_slot_01(s32 itemObject) {
    M2C_UNK effect_free(s32);
    /* Vtable slot 01 of the cheat-keyboard screen: its deleting destructor. Releases the
     * title text widget at +68, runs the shared item-object teardown (reinstall the base
     * vtable, drop the deferred-refresh tree) without deleting the object, then returns
     * the object itself to the effect arena with effect_free.
     * NOTE (same execution): byte-identical to user_create_new_profile_slot_01; the slot-00
     * twin user_cheat_keyboard_screen_slot_00 omits the trailing effect_free. */
    text_free(itemObject + 68);
    item_object_base_cleanup(itemObject);
    effect_free(itemObject);
    return itemObject;
}

/* Resets the weapon menu's editable text: clears it, re-binds the text-mirroring
 * widget from the handle cached at WEAPON_MENU_LINK_TEXT_WIDGET, marks the node as
 * set up and refreshes highlight visibility. SAME EXECUTION: no byte-identical
 * whole-function twin; the rebuild chain (weapon_menu_create) and the confirm handler
 * (weapon_menu_on_confirm) both call this after reconfiguring the menu. */
void weapon_menu_reset_text(void *menu) {
    M2C_UNK weapon_menu_update_highlight_visibility(void *);
    M2C_UNK set_widget_text_object(s32, void *);
    M2C_UNK text_clear(s32);
    s32 linkWidget;

    text_clear(menu + WEAPON_MENU_TEXT_WIDGET);
    linkWidget = M2C_FIELD(menu, s32 *, WEAPON_MENU_LINK_TEXT_WIDGET);
    if (linkWidget != 0) {
        set_widget_text_object(linkWidget, menu + WEAPON_MENU_TEXT_WIDGET);
    }
    M2C_FIELD(menu, s8 *, MENU_NODE_FLAG_41) = 1;
    weapon_menu_update_highlight_visibility(menu);
}
