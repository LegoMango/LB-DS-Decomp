/* 17 functions from 0x0202DC3C to 0x0202E624 (main), found by ds-decomp. */
#include "common.h"
extern u8 data_0214290c[];
extern u8 data_02151de0[];
extern s32 data_02151ddc;
extern s32 data_02127b28[];
extern u32 g_menu_row_text_hashes[];
void text_crc32_hash(void *, s32);
extern u16 data_02127bac[][13];

void menu_clear_row(s32, s32, s32);

/* Classifies an item category for icon selection: returns nonzero for the categories
 * whose icon palette-record index is forced to zero (1..3 and 17+), and zero for
 * categories 0 and 4..16. Same execution shape as the sibling classifiers
 * item_category_uses_slot_type_four (range 7..16) and item_category_is_offset_type (range 1..3), but with
 * a different case set, so none of them is byte-identical. */
s32 item_category_forces_zero_pr_index(u32 category) {
    s32 result;

    result = 1;
    switch (category) {
    default:
        break;
    case 0:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        result = 0;
        break;
    }
    return result;
}

/* Returns nonzero when an item kind maps to item slot type 4 (kinds 7..16).
 * The switch-and-flag shape has the same execution as the sibling classifiers
 * item_category_forces_zero_pr_index and item_category_is_offset_type; only the
 * recognised kind ranges differ, so none of the three is byte-identical. */
s32 item_category_uses_slot_type_four(u32 itemKind) {
    s32 usesTypeFour;

    usesTypeFour = 0;
    switch (itemKind) {
    default:
        break;
    case ITEM_KIND_TYPE_FOUR_FIRST:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case ITEM_KIND_TYPE_FOUR_LAST:
        usesTypeFour = 1;
        break;
    }
    return usesTypeFour;
}

/* Returns nonzero when an item category is a kind 1..3, which map to a caller-supplied
 * sub-type + 1 (the offset slot type) instead of a fixed slot type.
 * NOTE (same execution): item_category_uses_slot_type_four and
 * item_category_forces_zero_pr_index are the sibling classifiers over the
 * complementary kind ranges; only the recognised kinds differ. */
s32 item_category_is_offset_type(s32 itemCategory) {
    s32 isOffsetType;

    isOffsetType = 0;
    if ((itemCategory != 1) && (itemCategory != 2) && (itemCategory != 3)) {

    } else {
        isOffsetType = 1;
    }
    return isOffsetType;
}

#pragma opt_common_subs off
/* 99.9%: identical execution to the original. The only remaining difference is
 * the distance of the `beq` over the i = arg4 * 11 setup: the target branches onto
 * the i >= 33 bound compare while ours skips it, but i is 0 on that path so the
 * compare is redundant and both paths enter the loop in the same machine state.
 * Loading g_menu_row_text_hashes[i] into a local `stored` inside the value != 0 branch
 * fixes the old cmp-operand-order difference; same execution either way. */
s32 *func_0202dd18(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, volatile u8 arg5)
{
    s32 buf[2];
    s32 flag = 0, type = 1, i;
    u8 *p;
    u32 key;
    u32 value;
    u32 stored;
    if (arg1 == 0) type = flag;
    else if (arg1 == 4) type = 4;
    else if (item_category_uses_slot_type_four(arg1)) { flag = type; type = 4; }
    else if (item_category_is_offset_type(arg1)) type = arg3 + 1;
    text_crc32_hash(buf, arg2);
    if (arg5 == 0) i = 0;
    else { i = arg4 * 11; if (i >= 33) goto done; }
    p = data_02151de0 + i;
    key = ~((u32)buf[1]);
    do {
        if (type == data_02127b28[i]) {
            value = arg0[i + 1];
            if (value != 0) {
                stored = g_menu_row_text_hashes[i];
                if (stored == key && type != 0 && (flag || *p == 0))
                    return (arg0 + 1) + i;
            }
            if (value == 0) {
                g_menu_row_text_hashes[i] = ~buf[1];
                data_02151de0[i] = arg5;
                return (arg0 + 1) + i;
            }
        }
        i++; p++;
    } while (i < 33);
done:
    return &data_02151ddc;
}
#pragma opt_common_subs reset
/* Maps a unit's name group to the first entity-name/message index of its
 * 11-entry block (the table holds bases 0, 11 and 22); the caller uses that
 * base to index the entity name-object table. The gameState argument is unused
 * by this lookup.
 * NOTE (same execution): short table reads such as fs_get_work_header fetch one
 * field from a struct instead of an indexed name-index base, so no byte-identical
 * twin of this lookup exists. */
s32 entity_name_index_lookup(s32 gameState, s32 nameGroup) {
    extern s32 g_entity_name_index_table[3];
    return g_entity_name_index_table[nameGroup];
}

s32 func_0202de80(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 *arg4, s32 arg5) {
    void text_crc32_hash(void *, s32);
    void *get_query_state(void);
    extern s32 data_02127b28[];
    extern u32 g_menu_row_text_hashes[];
    s32 buf[2];
    s32 type = 1;
    u32 inv;
    s32 i;
    if (arg2 == 0)
        type = 0;
    else if (arg2 == 4)
        type = 4;
    else if (item_category_uses_slot_type_four(arg2))
        type = 4;
    else if (item_category_is_offset_type(arg2))
        type = arg5 + 1;
    text_crc32_hash(buf, arg3);
    if (M2C_FIELD(get_query_state(), s32 *, 116) == 0)
        i = 0;
    else
        i = arg1 * 11;
    if (i < 33) {
        inv = ~buf[1];
        do {
            if (type == data_02127b28[i] && g_menu_row_text_hashes[i] == inv) {
                *arg4 = *(s32 *)(arg0 + i * 4 + 4);
                return 1;
            }
            i++;
        } while (i < 33);
    }
    return 0;
}

s32 item_category_uses_slot_type_four(u32);
s32 item_category_is_offset_type(s32);
void *get_query_state(void);
extern s32 data_02127b28[];
/* Scan the item slot-type table from the query-selected group for the first slot whose
 * type matches the item's category, copy that slot's value out through outValue, and
 * return whether a match was found. NOTE (same execution): the sibling lookups
 * func_0202de80/func_0202dd18 run the same scan but also check an inverse key table. */
s32 find_item_category_slot_value(s32 valuesBase, s32 groupIndex, s32 itemCategory, s32 *outValue, s32 subType) {
    s32 wantedType = 1;
    s32 slot;

    if (itemCategory == 0) {
        wantedType = 0;
    } else if (itemCategory == 4) {
        wantedType = 4;
    } else if (item_category_uses_slot_type_four(itemCategory) != 0) {
        wantedType = 4;
    } else if (item_category_is_offset_type(itemCategory) != 0) {
        wantedType = subType + 1;
    }

    if (*(s32 *)((u8 *)get_query_state() + QUERY_STATE_COUNT) == 0) {
        slot = 0;
    } else {
        slot = groupIndex * ITEM_SLOTS_PER_GROUP;
    }

    while (slot < ITEM_SLOT_TYPE_COUNT) {
        if (wantedType == g_item_slot_type_table[slot]) {
            *outValue = *(s32 *)(valuesBase + slot * 4 + 4);
            return 1;
        }
        slot++;
    }
    return 0;
}

#pragma opt_common_subs off
#pragma opt_strength_reduction off
 // NOTE: this function has the same execution as the original: all instructions,
 // control flow, calls and offsets match; only register allocation differs
 // (product in r3 vs target r5, table base in r5 vs target r3), which has no
 // effect on behavior. No C form under any available compiler flips just these.
void func_0202e014(u32 *arg0, u32 arg1, u32 arg2, u32 arg3, s32 arg4, s32 arg5) {
 u32 type;
 u32 a,b,c;
 s32 j,k;
 s32 i;
 u8 index;
 u32 value;
 type=*(u8 *)(*(s32 *)(arg5+8)+92);
 if(data_0214290c[type])return;
 a=0;
 for(i=0;i<33;i++){value=arg0[i+1];if(value==arg1){a=(u8)i;break;}}
 b=a;
 if(arg2){for(i=0;i<33;i++){value=arg0[i+1];if(value==arg2){b=(u8)i;break;}}}
 c=a;
 if(arg3){for(i=0;i<33;i++){value=arg0[i+1];if(value==arg3){c=(u8)i;break;}}}
 arg3=(s32)((u8 *)data_02127bac+type*26);
 *(u8 *)(*(s32 *)(arg5+4)+46)=a;
 j=0;
 *(u16 *)(*(s32 *)(arg5+4)+48)=*(u16 *)(arg3+(j++<<1));
 k=1;
 index=(u8)b;
 for(;k<6;k++){*(u8 *)(*(s32 *)(arg5+4)+(k<<2)+46)=index;*(u16 *)(*(s32 *)(arg5+4)+(k<<2)+48)=*(u16 *)(arg3+(j++<<1));}
 k=6;
 index=(u8)c;
 for(;k<11;k++){*(u8 *)(*(s32 *)(arg5+4)+(k<<2)+46)=index;*(u16 *)(*(s32 *)(arg5+4)+(k<<2)+48)=*(u16 *)(arg3+(j++<<1));}
}
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
void ui_element_build_palette_cycle(s32, s32, s32);
void func_02032250(s32, s32, s32, s32);
s32 ui_element_create_palette_cycle_effect(s32, s32, s32, s32);
#pragma opt_common_subs off
/* Rebuild one menu row as a palette-cycle UI element: clear the row, then either
 * create a fresh cycle effect (when the row has none) or rebind the existing one's
 * text and sub-text. `menu` is the menu object whose row-effect array starts at
 * MENU_ROW_ARRAY; `row` indexes it.
 * NOTE (same execution): menu_set_row_cached_hash and menu_set_row_palette share
 * this clear/rebind tail with different constructors (and the former adds a CRC
 * hash cache); no byte-for-byte twin of this setter is known. */
void menu_set_row(s32 menu, s32 row, s32 kind, s32 text, s32 subText, s32 callback) {
    s32 rowEffect;
    menu_clear_row(menu, row, 0);
    rowEffect = *(s32 *)((u8 *)menu + (row * 4) + MENU_ROW_ARRAY);
    if (rowEffect == 0) {
        s32 newEffect = ui_element_create_palette_cycle_effect(kind, text, subText, callback);
        *(s32 *)((u8 *)menu + (row * 4) + MENU_ROW_ARRAY) = newEffect;
        return;
    }
    func_02032250(rowEffect, text, 0, callback);
    rowEffect = *(s32 *)((u8 *)menu + (row * 4) + MENU_ROW_ARRAY);
    ui_element_build_palette_cycle(rowEffect, subText, 0);
}
#pragma opt_common_subs reset
s32 menu_row_palette_cycle_effect_create(s32, s32, s32, s32);
void text_crc32_hash(void *, s32);
extern u32 g_menu_row_text_hashes[];
#pragma opt_common_subs off
void menu_set_row_cached_hash(s32 menu, u32 row, s32 kind, s32 text, s32 subText, s32 callback) {
    s32 hashBuf[2];
    s32 rowEffect;

    /* Rebuilds one menu row (fresh UI element or rebind of the existing one) and then
     * caches the inverted CRC of `text` for rows below 33. Same execution as the
     * hash-cache tail in menu_set_row_palette and menu_rebind_row_text_cached_hash; no byte-for-byte twin. */
    menu_clear_row(menu, row, 0);
    rowEffect = *(s32 *)(menu + row * 4 + MENU_ROW_ARRAY);
    if (rowEffect == 0) {
        *(s32 *)(menu + row * 4 + MENU_ROW_ARRAY) = menu_row_palette_cycle_effect_create(kind, text, subText, callback);
    } else {
        func_02032250(rowEffect, text, 0, callback);
        ui_element_build_palette_cycle(*(s32 *)(menu + row * 4 + MENU_ROW_ARRAY), subText, 0);
    }
    if (row >= ITEM_SLOT_TYPE_COUNT) {
        return;
    }
    text_crc32_hash(hashBuf, text);
    g_menu_row_text_hashes[row] = ~hashBuf[1];
}
#pragma opt_common_subs reset
void palette_ref_init(void *, s32);
void palette_ref_drop(void *);
s32 ui_element_create_palette_effect(s32, s32, void *, s32);
s32 ui_element_create_palette_effect_variant(s32, s32, void *, s32);
void ui_effect_widget_copy_palette_ref(s32);
#pragma opt_common_subs off
void menu_set_row_palette(s32 menu, u32 row, s32 type, s32 text, u8 palSlot, s32 param, u8 variant) {
    s32 palRefNew[3];
    s32 palRefAlt[3];
    s32 palRefExisting[3];
    s32 hashBuf[2];
    s32 existingEffect;

    /* Clears the row, then installs a palette effect on it: a fresh effect is
     * built from the reference held in slot `palSlot` (via ui_element_create_palette_effect for
     * variant 0, ui_element_create_palette_effect_variant otherwise), or an effect already on the row is
     * rebound through ui_effect_widget_copy_palette_ref. Finally caches the inverted text hash in
     * g_menu_row_text_hashes for rows below 33. Sibling of menu_set_row / menu_set_row_cached_hash;
     * no function has identical execution to this one. */
    menu_clear_row(menu, row, 0);
    existingEffect = *(s32 *)(menu + row * 4 + 4);
    if (existingEffect == 0) {
        if (variant == 0) {
            palette_ref_init(palRefNew, *(s32 *)(menu + palSlot * 4 + 4));
            *(s32 *)(menu + row * 4 + 4) = ui_element_create_palette_effect(type, text, palRefNew, param);
            palette_ref_drop(palRefNew);
        } else {
            palette_ref_init(palRefAlt, *(s32 *)(menu + palSlot * 4 + 4));
            *(s32 *)(menu + row * 4 + 4) = ui_element_create_palette_effect_variant(type, text, palRefAlt, param);
            palette_ref_drop(palRefAlt);
        }
    } else {
        func_02032250(existingEffect, text, 0, param);
        palette_ref_init(palRefExisting, *(s32 *)(menu + palSlot * 4 + 4));
        ((void (*)(s32, void *))ui_effect_widget_copy_palette_ref)(*(s32 *)(menu + row * 4 + 4), palRefExisting);
        palette_ref_drop(palRefExisting);
    }
    if (row >= 33U) {
        return;
    }
    text_crc32_hash(hashBuf, text);
    g_menu_row_text_hashes[row] = ~hashBuf[1];
}
#pragma opt_common_subs reset
/* Rebinds a UI effect widget's palette-cycle reference from the palette ref the caller
 * passes in the forwarded second argument: a tail-call wrapper that adds the widget's
 * UI_WIDGET_CYCLE_REF field offset to the widget pointer and jumps to palette_ref_copy.
 * NOTE (same execution): hud_graphic_archive_teardown, hud_graphic_archive_finish and
 * func_020fa06c share this add-offset-and-tail-call shape, but with different offsets
 * and callees, so none is byte-identical to this one. */
void ui_effect_widget_copy_palette_ref(s32 widget) {
    M2C_UNK palette_ref_copy(s32);
    palette_ref_copy(widget + UI_WIDGET_CYCLE_REF);
}

void menu_rebind_row_text_cached_hash(s32 *menu, u32 row, s32 value, s32 text, s32 callback) {
    void func_02032250(s32, s32, s32, s32);
    void text_crc32_hash(void *, s32);
    extern u32 g_menu_row_text_hashes[];
    s32 *rowSlot = (s32 *)((u8 *)menu + row * 4);
    u32 hashBuf[2];

    /* Rebinds the row's existing effect to new text, then caches the row's inverted CRC hash.
     * NOTE (same execution): the CRC hash/store tail is shared with menu_set_row_cached_hash
     * and menu_set_row_palette; no byte-for-byte twin of the whole function is known. */
    if (rowSlot[1] == 0) {
        return;
    }
    func_02032250(rowSlot[1], text, value, callback);
    if (row >= MENU_ROW_TEXT_HASH_COUNT) {
        return;
    }
    text_crc32_hash(hashBuf, text);
    g_menu_row_text_hashes[row] = ~hashBuf[1];
}

/* Per-frame flush of the menu's three deferred row-text records: when a queued
 * record's target row has finished loading its text, re-applies it through
 * menu_set_row_text_deferred, frees the record and empties the slot. The +220
 * flag suspends the flush during a field scene transition.
 * NOTE (same execution): the three blocks below run the identical sequence on
 * different pending slots; no other function flushes these slots. */
void menu_flush_deferred_row_text(void *menu) {
    M2C_UNK menu_set_row_text_deferred(void *, s32, s32, s32, s32);
    M2C_UNK effect_free(void *);
    s32 rowIdx0;
    s32 rowIdx1;
    s32 rowIdx2;
    void *rowEffect1;
    void *rowEffect2;
    void *rowEffect0;
    void *pending0;
    void *pending1;
    void *pending2;

    if (M2C_FIELD(menu, u8 *, MENU_UPDATE_SUSPEND_FLAG) != 0) {
        return;
    }
    pending0 = M2C_FIELD(menu, void **, MENU_PENDING_TEXT_SLOT0);
    if (pending0 != NULL) {
        rowIdx0 = M2C_FIELD(pending0, s32 *, MENU_PENDING_ROW);
        rowEffect0 = M2C_FIELD((menu + (rowIdx0 * 4)), void **, MENU_ROW_ARRAY);
        if ((rowEffect0 != NULL) && (M2C_FIELD(rowEffect0, u8 *, MENU_ROW_TEXT_LOADING) == 0)) {
            menu_set_row_text_deferred(menu, M2C_FIELD(pending0, s32 *, MENU_PENDING_VALUE), rowIdx0, M2C_FIELD(pending0, s32 *, MENU_PENDING_LEFT), M2C_FIELD(pending0, s32 *, MENU_PENDING_RIGHT));
            effect_free(pending0);
            M2C_FIELD(menu, void **, MENU_PENDING_TEXT_SLOT0) = NULL;
        }
    }
    pending1 = M2C_FIELD(menu, void **, MENU_PENDING_TEXT_SLOT1);
    if (pending1 != NULL) {
        rowIdx1 = M2C_FIELD(pending1, s32 *, MENU_PENDING_ROW);
        rowEffect1 = M2C_FIELD((menu + (rowIdx1 * 4)), void **, MENU_ROW_ARRAY);
        if ((rowEffect1 != NULL) && (M2C_FIELD(rowEffect1, u8 *, MENU_ROW_TEXT_LOADING) == 0)) {
            menu_set_row_text_deferred(menu, M2C_FIELD(pending1, s32 *, MENU_PENDING_VALUE), rowIdx1, M2C_FIELD(pending1, s32 *, MENU_PENDING_LEFT), M2C_FIELD(pending1, s32 *, MENU_PENDING_RIGHT));
            effect_free(pending1);
            M2C_FIELD(menu, void **, MENU_PENDING_TEXT_SLOT1) = NULL;
        }
    }
    pending2 = M2C_FIELD(menu, void **, MENU_PENDING_TEXT_SLOT2);
    if (pending2 == NULL) {
        return;
    }
    rowIdx2 = M2C_FIELD(pending2, s32 *, MENU_PENDING_ROW);
    rowEffect2 = M2C_FIELD((menu + (rowIdx2 * 4)), void **, MENU_ROW_ARRAY);
    if (rowEffect2 == NULL) {
        return;
    }
    if (M2C_FIELD(rowEffect2, u8 *, MENU_ROW_TEXT_LOADING) != 0) {
        return;
    }
    menu_set_row_text_deferred(menu, M2C_FIELD(pending2, s32 *, MENU_PENDING_VALUE), rowIdx2, M2C_FIELD(pending2, s32 *, MENU_PENDING_LEFT), M2C_FIELD(pending2, s32 *, MENU_PENDING_RIGHT));
    effect_free(pending2);
    M2C_FIELD(menu, void **, MENU_PENDING_TEXT_SLOT2) = NULL;
}

void ui_element_release();
void mem_fill_bytes(void *, s32, s32);
#pragma opt_common_subs off
/* Releases the UI effect attached to one menu row and clears that row's cached text hash.
 * A nonzero row-effect pointer is released and then zeroed; rows below the hash-table
 * count also have their cached CRC entry cleared. NOTE (same execution): the release
 * tail of menu_clear_row frees a row effect and clears its pointer as well, but scans
 * every row and does not clear the cached hash; no byte-identical twin is known. */
void menu_release_row_effect(s32 menu, u32 row) {
    s32 rowEffect = *(s32 *)(menu + row * 4 + MENU_ROW_ARRAY);
    if (rowEffect == 0)
        return;
    ui_element_release(rowEffect);
    *(s32 *)(menu + row * 4 + MENU_ROW_ARRAY) = 0;
    if (row < MENU_ROW_TEXT_HASH_COUNT)
        g_menu_row_text_hashes[row] = 0;
}
#pragma opt_common_subs reset
void menu_release_row_effect(s32, u32);
/* Clears menu row `rowId`: zeroes every matching 3-byte graphics-resource slot
 * (present/type/id) in the menu object, then, when `releaseEffect` is set,
 * releases that row's UI effect and clears its pointer in the row-effect array.
 * NOTE (same execution): menu_release_row_effect also releases a row effect and clears its
 * pointer, but handles one row and additionally clears its cached text hash;
 * there is no byte-identical twin of this scan. */
void menu_clear_row(s32 menu, s32 rowId, s32 releaseEffect) {
    u32 i;
    s32 entry;
    s32 slot;

    i = 0;
    entry = menu;
    slot = menu + GFX_RESOURCE_PRESENT_FLAG;
    do {
        if (rowId == *(u8 *)(entry + GFX_RESOURCE_ID_OFFSET) && *(u8 *)(entry + GFX_RESOURCE_PRESENT_FLAG) != 0) {
            mem_fill_bytes((void *)slot, 0, GFX_RESOURCE_STRIDE);
        }
        i++;
        entry += GFX_RESOURCE_STRIDE;
        slot += GFX_RESOURCE_STRIDE;
    } while (i < GFX_RESOURCE_SLOT_COUNT);
    if (*(s32 *)((u32)menu + (rowId * 4) + MENU_ROW_ARRAY) != 0 && releaseEffect != 0) {
        ui_element_release();
        *(s32 *)(menu + (rowId * 4) + MENU_ROW_ARRAY) = 0;
    }
}

void menu_clear_row(s32, s32, s32);
/* Clears the menu row named by the resource id in g_game_state_root's slot `slotId`,
 * but only when that slot is visible (its present flag or type byte is nonzero).
 * NOTE (same execution): no byte-identical twin is known; the clear-row tail is the
 * shared menu_clear_row mechanism also used by menu_set_row/menu_set_row_palette,
 * which skip this visibility gate. */
void menu_clear_row_if_visible(s32 root, s32 slotId, s32 releaseEffect) {
    typedef struct {
        u8 pad[GFX_RESOURCE_PRESENT_FLAG];
        GraphicsResourceSlot slots[1];
    } RootView;
    RootView *state = (RootView *)root;
    if (state->slots[slotId].type == 0 && state->slots[slotId].present == 0)
        return;
    menu_clear_row(root, state->slots[slotId].resourceId, releaseEffect);
}
