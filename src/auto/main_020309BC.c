/* 21 functions from 0x020309BC to 0x0203190C (main), found by ds-decomp. */
/* UI menu-element helpers: formatted text-row creation, sprite/record-table appends,
 * selection-slot bookkeeping and child-object lifetime. */
#include "common.h"

extern M2C_UNK g_pr_record_index;

#pragma cplusplus on
/* Vtable installed by proxy_functor_init (g_proxy_functor_vtable): slot 0 is the
 * non-deleting destructor, slot 1 the deleting destructor (destroy_and_free),
 * slot 2 the transfer-effect destructor and slot 3 the base destructor that
 * releases the captured resources (proxy_functor_destroy_release). */
struct Vtbl020318dc {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
};
#pragma cplusplus off

/* Registers the faction preview name as menu row 46 and marks it present;
 * see the MENU_PREVIEW_* constants in common.h. */
void menu_add_faction_preview_row(void *menu, M2C_UNK sourceText, M2C_UNK callbackOwner) {
    s32 callback_entry_create(M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK menu_set_row(void *, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK *, s32);
    M2C_UNK menu_clear_row(void *, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    s32 text_get_data(M2C_UNK);
    M2C_UNK text_format(M2C_UNK *, M2C_UNK *, s32);
    extern M2C_UNK str_mini_icon_format;
    extern M2C_UNK str_world_view_top_back_nclr;
    extern M2C_UNK menu_row_callback;
    volatile M2C_UNK sp2c[7];
    M2C_UNK valueText[3];
    M2C_UNK valueStr[3];
    M2C_UNK labelStr[3];

    /* Rebuilds menu row 46 with the faction name formatted through the "%smini"
     * key and the world-view top background NCLR as its label, then marks the row
     * present. Same execution as the other Menu_Add*Row helpers (rows 44/45); only
     * the row id, format key and label differ. */
    text_format(valueText, &str_mini_icon_format, text_get_data(sourceText));
    menu_clear_row(menu, MENU_PREVIEW_ROW, 1);
    text_load_from_string(valueStr, valueText);
    text_load_from_string(labelStr, &str_world_view_top_back_nclr);
    menu_set_row(menu, MENU_PREVIEW_ROW, 2, valueStr, labelStr, callback_entry_create(&menu_row_callback, 70, callbackOwner));
    text_free(labelStr);
    text_free(valueStr);
    M2C_FIELD(menu, s8 *, MENU_PREVIEW_ROW_FLAG) = 1;
    M2C_FIELD(menu, s8 *, MENU_PREVIEW_ROW_ID) = MENU_PREVIEW_ROW;
    (void)sp2c;
}

/* Builds the description text for an item and registers it as display row 44.
 * Appends the "UI/FEPlayerCards/K_Unknown" key for item id 120, and for
 * categories 5/6 (when includeCategory is set) the "..._Special" key. With no
 * item it falls back to the same unknown key. Shares the row-registration tail
 * (separator concat, menu_clear_row/menu_set_row, marker bytes at +2430/+2431)
 * with menu_add_category_text_row and the other Menu_Add*Row helpers here; only the row
 * number and the text-building differ. */
void menu_add_item_text_row(void *self, void *item, M2C_UNK context, s32 includeCategory, s32 callbackArg) {
    M2C_UNK build_fe_player_card_item_name(M2C_UNK *, void *, M2C_UNK);
    s32 callback_entry_create(M2C_UNK *, M2C_UNK, s32);
    M2C_UNK menu_set_row(void *, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK *, s32);
    M2C_UNK menu_clear_row(void *, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_init(M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    M2C_UNK text_concat(M2C_UNK *, M2C_UNK *, M2C_UNK *);
    M2C_UNK text_append(M2C_UNK *, M2C_UNK *);
    extern M2C_UNK str_nclr_suffix;
    extern M2C_UNK str_fe_player_card_unknown;
    extern M2C_UNK str_fe_player_card_unknown_special;
    extern M2C_UNK menu_row_callback;
    M2C_UNK text[3];
    M2C_UNK combined[3];
    M2C_UNK itemName[3];
    M2C_UNK unknownSuffix[3];
    M2C_UNK specialSuffix[3];
    M2C_UNK unknownSuffix2[3];
    M2C_UNK unknownFallback[3];
    M2C_UNK separator[3];
    u8 category;

    text_init(text);
    if (item != NULL) {
        build_fe_player_card_item_name(itemName, item, context);
        text_append(text, itemName);
        text_free(itemName);
        if (M2C_FIELD(M2C_FIELD(item, void **, 4), u16 *, 4) == 120) {
            text_load_from_string(unknownSuffix, &str_fe_player_card_unknown);
            text_append(text, unknownSuffix);
            text_free(unknownSuffix);
        }
        if (includeCategory != 0) {
            if (M2C_FIELD(M2C_FIELD(item, void **, 4), u8 *, 8) == 0) {
                category = M2C_FIELD(M2C_FIELD(item, void **, 8), u8 *, 92);
                if ((category != 6) && (category != 5)) {
                    goto block_9;
                }
                text_load_from_string(specialSuffix, &str_fe_player_card_unknown_special);
                text_append(text, specialSuffix);
                text_free(specialSuffix);
            } else {
            block_9:
                text_load_from_string(unknownSuffix2, &str_fe_player_card_unknown);
                text_append(text, unknownSuffix2);
                text_free(unknownSuffix2);
            }
        }
    } else {
        text_load_from_string(unknownFallback, &str_fe_player_card_unknown);
        text_append(text, unknownFallback);
        text_free(unknownFallback);
    }
    text_load_from_string(separator, &str_nclr_suffix);
    text_concat(combined, text, separator);
    text_free(separator);
    menu_clear_row(self, 44, 1);
    menu_set_row(self, 44, 0, text, combined, callback_entry_create(&menu_row_callback, 43, callbackArg));
    M2C_FIELD(self, s8 *, 2430) = 1;
    M2C_FIELD(self, s8 *, 2431) = 44;
    text_free(combined);
    text_free(text);
}

/* Adds the player-card category row (row 45) to a menu: builds the item's name
 * text, appends the card texture key chosen by its category (type - 120:
 * 0 = Wall, 1..6 = Bridge, 7..8 = Unknown), then registers the row with the
 * ".NCLR" suffix concatenated on.  The name builder build_game_player_card_name has the SAME
 * execution as build_fe_player_card_item_name (only the text keys differ); the row-registration
 * tail (suffix concat, menu_clear_row/menu_set_row, marker bytes at +2430/+2431)
 * is shared with menu_add_item_text_row and the other Menu_Add*Row helpers.
 */
void menu_add_category_text_row(void *menu, void *item, M2C_UNK context, s32 callbackArg) {
    M2C_UNK build_game_player_card_name(M2C_UNK *);
    s32 callback_entry_create(M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK menu_set_row(void *, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK *, s32);
    M2C_UNK menu_clear_row(void *, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    M2C_UNK text_concat(M2C_UNK *, M2C_UNK *, M2C_UNK *);
    M2C_UNK text_append(M2C_UNK *, M2C_UNK *);
    extern M2C_UNK str_nclr_suffix;
    extern M2C_UNK str_player_card_wall;
    extern M2C_UNK str_player_card_bridge;
    extern M2C_UNK str_player_card_unknown;
    extern M2C_UNK menu_row_callback;
    M2C_UNK itemText[3];
    M2C_UNK combinedText[3];
    M2C_UNK wallText[3];
    M2C_UNK bridgeText[3];
    M2C_UNK unknownText[3];
    M2C_UNK nclrSuffix[3];
    u32 category;

    build_game_player_card_name(itemText);
    category = M2C_FIELD(M2C_FIELD(item, void **, 4), u16 *, 4) - PLAYER_CARD_TYPE_BASE;
    switch (category) {
    default:
        break;
    case 0:
        text_load_from_string(wallText, &str_player_card_wall);
        text_append(itemText, wallText);
        text_free(wallText);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        text_load_from_string(bridgeText, &str_player_card_bridge);
        text_append(itemText, bridgeText);
        text_free(bridgeText);
        break;
    case 7:
    case 8:
        text_load_from_string(unknownText, &str_player_card_unknown);
        text_append(itemText, unknownText);
        text_free(unknownText);
        break;
    }
    text_load_from_string(nclrSuffix, &str_nclr_suffix);
    text_concat(combinedText, itemText, nclrSuffix);
    text_free(nclrSuffix);
    menu_clear_row(menu, 45, 1);
    menu_set_row(menu, 45, 0, itemText, combinedText, callback_entry_create(&menu_row_callback, 43, callbackArg));
    M2C_FIELD(menu, s8 *, 2430) = 1;
    M2C_FIELD(menu, s8 *, 2431) = 45;
    text_free(combinedText);
    text_free(itemText);
}

/* Initialise a 12-byte palette reference for the skirmish faction-select preview:
 * when the g_game_state_root entry at resourceId holds a graphics object (word at
 * +4), bind the reference to that object's palette holder via palette_ref_init;
 * otherwise reset it with a NULL palette. NOTE (same execution): there is no
 * byte-identical twin; the sibling preview builder fills its descriptor with
 * palette_ref_init_from_screen (palette_ref_init_from_screen_ctx), a different holder offset. */
void palette_ref_init_from_root(M2C_UNK refBlock, s32 rootTable, s32 resourceId) {
    M2C_UNK palette_ref_init();
    M2C_UNK palette_ref_block_init(M2C_UNK, M2C_UNK);
    if (M2C_FIELD((rootTable + (resourceId * 4)), s32 *, 4) != 0) {
        palette_ref_init();
        return;
    }
    palette_ref_block_init(refBlock, 0);
}

/* Composes the main/sub resource-path text for detail kind 44 (mini-head icon) and
 * kinds 65-68 (UI/AllInOne/<list>), then registers the result as display rows 36 and 40.
 * Cases 65-68 have the same execution; only the resource suffix string differs (cheat
 * codes, maps, concept art, achievement icons). */
void Menu_BuildResourceDetailRows(void *self, s32 kind, M2C_UNK callbackArg) {
    s32 callback_entry_create(M2C_UNK *, s32, M2C_UNK);
    M2C_UNK menu_set_row(void *, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK *, s32);
    M2C_UNK menu_clear_row(void *, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    M2C_UNK text_init(M2C_UNK *);
    M2C_UNK text_concat(M2C_UNK *, M2C_UNK *, M2C_UNK *);
    M2C_UNK text_append(M2C_UNK *, M2C_UNK *);
    extern M2C_UNK str_nclr_suffix;
    extern M2C_UNK str_ui_prefix;
    extern M2C_UNK str_ui_all_in_one;
    extern M2C_UNK str_mini_heads;
    extern M2C_UNK str_world_view_top_back_ui_nclr;
    extern M2C_UNK str_trade_minis;
    extern M2C_UNK str_cheat_codes_suffix;
    extern M2C_UNK str_maps_suffix;
    extern M2C_UNK str_concept_art_suffix;
    extern M2C_UNK str_achievement_icons_suffix;
    extern M2C_UNK menu_row_callback;

    M2C_UNK mainText[3];
    M2C_UNK subText[3];
    M2C_UNK kind44IconText[3];
    M2C_UNK prefix65[3];
    M2C_UNK label65[3];
    M2C_UNK path65[3];
    M2C_UNK suffix65[3];
    M2C_UNK mainText65[3];
    M2C_UNK prefix66[3];
    M2C_UNK label66[3];
    M2C_UNK path66[3];
    M2C_UNK suffix66[3];
    M2C_UNK mainText66[3];
    M2C_UNK prefix67[3];
    M2C_UNK label67[3];
    M2C_UNK path67[3];
    M2C_UNK suffix67[3];
    M2C_UNK mainText67[3];
    M2C_UNK prefix68[3];
    M2C_UNK label68[3];
    M2C_UNK path68[3];
    M2C_UNK suffix68[3];
    M2C_UNK mainText68[3];
    M2C_UNK subTextSuffix44[3];
    M2C_UNK nclrSuffix[3];
    M2C_UNK subTextPath[3];
    M2C_UNK iconPath[3];

    text_init(mainText);
    text_init(subText);

    switch (kind) {
    case 44:
        text_load_from_string(kind44IconText, &str_mini_heads);
        text_append(mainText, kind44IconText);
        text_free(kind44IconText);
        break;
    case 65:
        text_load_from_string(prefix65, &str_ui_prefix);
        text_load_from_string(label65, &str_ui_all_in_one);
        text_concat(path65, prefix65, label65);
        text_load_from_string(suffix65, &str_cheat_codes_suffix);
        text_concat(mainText65, path65, suffix65);
        text_append(mainText, mainText65);
        text_free(mainText65);
        text_free(suffix65);
        text_free(path65);
        text_free(label65);
        text_free(prefix65);
        break;
    case 66:
        text_load_from_string(prefix66, &str_ui_prefix);
        text_load_from_string(label66, &str_ui_all_in_one);
        text_concat(path66, prefix66, label66);
        text_load_from_string(suffix66, &str_maps_suffix);
        text_concat(mainText66, path66, suffix66);
        text_append(mainText, mainText66);
        text_free(mainText66);
        text_free(suffix66);
        text_free(path66);
        text_free(label66);
        text_free(prefix66);
        break;
    case 67:
        text_load_from_string(prefix67, &str_ui_prefix);
        text_load_from_string(label67, &str_ui_all_in_one);
        text_concat(path67, prefix67, label67);
        text_load_from_string(suffix67, &str_concept_art_suffix);
        text_concat(mainText67, path67, suffix67);
        text_append(mainText, mainText67);
        text_free(mainText67);
        text_free(suffix67);
        text_free(path67);
        text_free(label67);
        text_free(prefix67);
        break;
    case 68:
        text_load_from_string(prefix68, &str_ui_prefix);
        text_load_from_string(label68, &str_ui_all_in_one);
        text_concat(path68, prefix68, label68);
        text_load_from_string(suffix68, &str_achievement_icons_suffix);
        text_concat(mainText68, path68, suffix68);
        text_append(mainText, mainText68);
        text_free(mainText68);
        text_free(suffix68);
        text_free(path68);
        text_free(label68);
        text_free(prefix68);
        break;
    }

    if (kind == 44) {
        text_load_from_string(subTextSuffix44, &str_world_view_top_back_ui_nclr);
        text_append(subText, subTextSuffix44);
        text_free(subTextSuffix44);
    } else {
        text_load_from_string(nclrSuffix, &str_nclr_suffix);
        text_concat(subTextPath, mainText, nclrSuffix);
        text_append(subText, subTextPath);
        text_free(subTextPath);
        text_free(nclrSuffix);
    }

    menu_clear_row(self, 36, 1);
    text_load_from_string(iconPath, &str_trade_minis);
    menu_set_row(self, 36, 2, iconPath, subText, callback_entry_create(&menu_row_callback, 49, 0));
    text_free(iconPath);
    M2C_FIELD(self, s8 *, 2448) = 1;
    M2C_FIELD(self, s8 *, 2449) = 36;
    menu_set_row(self, 40, 3, mainText, subText, callback_entry_create(&menu_row_callback, kind, callbackArg));
    M2C_FIELD((u8 *)self + kind * 3, s8 *, 2301) = 1;
    M2C_FIELD((u8 *)self + kind * 3, s8 *, 2302) = 40;
    text_free(subText);
    text_free(mainText);
}

/* Mirrors an index above 4 back down (n -> 8 - n) for the symmetric table layout. */
s32 pr_record_mirror_row(s32 row) {
    s32 mirroredRow;

    /* Fold an icon-pr row index into the five stored records: rows above the centre
     * mirror back down (8->0, 7->1, ... 5->3). NOTE (same execution): there is no
     * byte-identical twin; only entity_get_record_pr folds its row this way. */
    mirroredRow = row;
    if (mirroredRow > PR_ICON_ROW_MIRROR_CENTER) {
        mirroredRow -= (mirroredRow - PR_ICON_ROW_MIRROR_CENTER) * 2;
    }
    return mirroredRow;
}

/* Fetches the entity's icon pair via entity_get_character_pr or entity_get_record_pr
 * depending on its category, then substitutes g_pr_record_index[slot] as needed. */
s32 entity_get_icon_pr(M2C_UNK owner, void *entity, s32 slot, s32 row, s32 variant) {
    s32 item_category_forces_zero_pr_index(u8);
    void entity_get_character_pr(M2C_UNK, void *);
    s32 *entity_get_record_pr();
    volatile u32 pad;
    volatile u16 pr[2];
    s32 isCharacter, recordIndex;
    u8 prIndex, category;
    u16 *prPtr;
    u16 angle;

    /* Builds the packed icon pair: low 16 bits = palette record index, high 16 bits = angle.
     * Categories 7..19 take the fixed character record and read the angle from the runtime
     * block; other categories read both halves from a per-category record table.  The 7..19
     * range test is the same execution as the one in update_unit_icon_sprite and
     * item_use_select_action.  recordIndex comes from g_pr_record_index[slot] and
     * is forced to zero for categories 1..3/17+ when variant is zero. */
    category = SHOP_ITEM_CATEGORY(entity);
    switch (category) {
    case SHOP_CATEGORY_USABLE_MIN:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case SHOP_CATEGORY_USABLE_MAX:
        isCharacter = 1;
        break;
    default:
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        isCharacter = 0;
        break;
    }
    if (isCharacter != 0) {
        prPtr = ((u16 * (*)(M2C_UNK, void *, s32, s32, s32)) entity_get_character_pr)(owner, entity, slot, row, variant);
        pr[0] = prPtr[0];
        pr[1] = M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, PR_ENTITY_RUNTIME), void **, PR_RUNTIME_RECORDS), u16 *, PR_RUNTIME_ANGLE);
    } else {
        prPtr = ((u16 * (*)(M2C_UNK, void *, s32, s32, s32)) entity_get_record_pr)(owner, entity, slot, row, variant);
        pr[0] = prPtr[0];
        pr[1] = prPtr[1];
    }
    recordIndex = ((s32 *)&g_pr_record_index)[slot];
    if ((item_category_forces_zero_pr_index(SHOP_ITEM_CATEGORY(entity)) != 0) && (variant == 0))
        recordIndex = 0;
    angle = pr[1];
    prIndex = M2C_FIELD((M2C_FIELD(M2C_FIELD(entity, void **, PR_ENTITY_RUNTIME), void **, PR_RUNTIME_RECORDS) + (recordIndex * PR_RECORD_STRIDE)), u8 *, PR_RUNTIME_INDEX_BYTE);
    pr[0] = prIndex;
    return pr[0] | (angle << 16);
}

/* Tail-call into character_pr_for_category to fetch the fixed character icon-pr
 * record for the entity's shop category; `owner` is unused and only present
 * because entity_get_icon_pr calls this through a five-argument function pointer.
 * NOTE (same execution): no byte-identical twin; entity_get_record_pr is the
 * non-character counterpart but reads a per-category record table instead. */
void entity_get_character_pr(M2C_UNK owner, void *entity) {
    void *character_pr_for_category(s32);
    character_pr_for_category(SHOP_ITEM_CATEGORY(entity));
}

/* Copies the 58-byte icon-pr record for the entity's category and mirrored row into
 * a local buffer, then returns the halfword pair chosen by column/index. This is the
 * non-character branch of entity_get_icon_pr; the character branch instead reads a
 * 4-byte-per-category table, so the two are not a same-execution pair. */
s32 *entity_get_record_pr(M2C_UNK owner, void *entity, s32 column, s32 row, s32 index) {
    s32 pr_icon_record_table_for_category(u8);
    s32 pr_record_mirror_row(s32);
    u16 recordCopy[PR_ICON_RECORD_HALFWORDS];
    PrIconRecord *record;
    s32 recordOffset;
    u16 *fieldPtr;

    recordOffset = pr_record_mirror_row(row);
    recordOffset = pr_icon_record_table_for_category(SHOP_ITEM_CATEGORY(entity)) + recordOffset * PR_ICON_RECORD_BYTES;
    record = (PrIconRecord *)recordOffset;
    *(PrIconRecord *)recordCopy = *record;
    fieldPtr = recordCopy + PR_ICON_FIELD_BASE;
    if (column == 0) {
        return (s32 *)fieldPtr;
    }
    if (column != 1) {
        if (column == 2) {
            fieldPtr = recordCopy + PR_ICON_FIELD_COL2_START + index * PR_ICON_FIELD_STEP;
        }
        return (s32 *)fieldPtr;
    }
    return (s32 *)(recordCopy + PR_ICON_FIELD_COL1_START + index * PR_ICON_FIELD_STEP);
}

/* Activation callback registered through callback_entry_create for menu rows. Its slot
 * id doubles as an index into g_game_state_root's 3-byte resource-slot table:
 * special ids toggle the UI-state effect on/off or hand the game-state selection
 * value to the selection panel, then the slot is marked present with its type
 * byte cleared. The other ids (including the idle 1/4/42) fall straight through.
 * NOTE (same execution): no byte-identical twin. Every Menu_Add*Row helper here
 * and the message rows in main_0202E624.c install this callback through the same
 * callback_entry_create wrapper; only the slot id passed in differs. */
void menu_row_callback(s32 slotId) {
    M2C_UNK selection_panel_set_overlay_id(s32);
    M2C_UNK ui_state_effect_set_active(M2C_UNK);
    extern void *g_game_state_root;
    s32 slotOffset;

    switch (slotId) {
    case MENU_ROW_CB_TOGGLE_ON:
        ui_state_effect_set_active(1);
        break;
    case 1:
        break;
    case MENU_ROW_CB_TOGGLE_OFF:
        ui_state_effect_set_active(0);
        break;
    case MENU_ROW_CB_SELECTION:
        selection_panel_set_overlay_id(M2C_FIELD(g_game_state_root, s32 *, MENU_ROW_CB_SELECTION_VALUE));
        break;
    case 4:
    case 42:
        break;
    }
    slotOffset = slotId * GFX_RESOURCE_STRIDE;
    M2C_FIELD((g_game_state_root + slotOffset), s8 *, GFX_RESOURCE_PRESENT_FLAG) = 1;
    M2C_FIELD((g_game_state_root + slotOffset), s8 *, GFX_RESOURCE_TYPE_OFFSET) = 0;
}

/* Draws one textured sprite quad: queue the GX palette slot words, set the
 * emit-flag mask (including the quad's flip flag), emit the quad's matrix and
 * vertex commands, then queue the closing palette slot word.
 * NOTE (same execution): the 16/17/.../18 palette setup mirrors the
 * field-scene overlay draw in main_02038F28.c, and sprite_quad_emit_transform
 * executes the same GX transform sequence as its twin in main_020FA324.c. */
void sprite_quad_draw(void *menu, void *quad) {
    void sprite_quad_emit_transform(void *);
    void gx_emit_flags_set(s32);
    void gx_cmd_enqueue(s32, s32 *, s32);
    s32 slotBefore;
    s32 slotAfter;
    s32 emitFlags;

    slotBefore = 1;
    gx_cmd_enqueue(16, &slotBefore, 1);
    gx_cmd_enqueue(17, NULL, 0);
    emitFlags = GX_EMIT_FLAG_BASE;
    if (M2C_FIELD(quad, u8 *, 88) != 0) {
        emitFlags |= GX_EMIT_FLAG_FLIP;
    }
    gx_emit_flags_set(emitFlags);
    gx_cmd_enqueue(21, NULL, 0);
    sprite_quad_emit_transform(quad);
    slotAfter = 1;
    gx_cmd_enqueue(18, &slotAfter, 1);
}

/* Appends up to count 8-byte collision/sprite records derived from the entity
 * into the record block, updating the count byte at 221/222. */
void menu_append_sprite_records(void *menu, void *entity) {
    s32 sprite_table_get(void *, u32);
    s32 func_020fb040(void *, s32, void *, s32, void *, s32, s32);
    M2C_UNK sprite_channel_append_records(void *, void *, u32);
    u8 *countByte;
    MenuSpriteRecord *records;
    u32 bank;
    u32 count;
    u32 i;
    u32 oldAttr1;
    u32 entityAttrLow;
    u32 entityAttrHigh;
    u32 value;

    /* Build sprite attribute records for an entity's sprite table and append them
     * to the menu manager's banked record block, then upload them to the sprite
     * channel buffer. The entity's bank byte (+0) picks the count byte and the
     * 1 KiB record bank; every record's packed bits are patched from the entity's
     * +24/+28/+52 fields before the bank's count is advanced. */
    bank = M2C_FIELD(entity, u32 *, 0);
    if (bank == 0) {
        countByte = (u8 *)menu + MENU_SPRITE_COUNT_A;
    } else {
        countByte = (u8 *)menu + MENU_SPRITE_COUNT_B;
    }
    records = (MenuSpriteRecord *)((u8 *)menu + MENU_SPRITE_RECORDS + (bank << 10) + (M2C_FIELD(countByte, u8 *, 0) << 3));
    if (M2C_FIELD(M2C_FIELD(entity, void **, 72), s32 *, 52) == 0) {
        return;
    }
    count = func_020fb040(records, MENU_SPRITE_MAX_RECORDS,
                          (void *)sprite_table_get(M2C_FIELD(M2C_FIELD(entity, void **, 72), s32 *, 52), (u16)M2C_FIELD(entity, u32 *, 68)), 0,
                          (u8 *)entity + 4, 0, 0);
    sprite_channel_append_records((u8 *)menu + MENU_SPRITE_CHANNEL, records, (u16)count);
    for (i = 0; i < count; i++) {
        oldAttr1 = records[i].attr1;
        entityAttrLow = M2C_FIELD(entity, u16 *, 24);
        records[i].attr1 = (oldAttr1 & ~3072) | (entityAttrLow << 10);
        entityAttrHigh = M2C_FIELD(entity, u32 *, 52);
        records[i].attr0 = (records[i].attr0 & ~3072) | (M2C_FIELD(entity, u32 *, 28) << 10);
        records[i].attr1 = (records[i].attr1 & ~61440) | (entityAttrHigh << 12);
    }
    M2C_FIELD(countByte, u8 *, 0) += count;
}

/* Release every effect the menu holds: the 51 row effects, the three deferred
 * text records, then clear the 240-byte item-message slot table at +2300.
 * Same execution as no other function; game_state_root_init initializes this layout. */
void menu_reset_children(void *menu) {
    void ui_element_release(void *);
    void effect_free(void *);
    void mem_fill_bytes(void *, s32, s32);
    u32 row;
    s32 slot;

    for (row = 0; row < MENU_ROW_COUNT; row++) {
        void *child = ((void **)((u8 *)menu + MENU_ROW_ARRAY))[row];
        if (child != NULL) {
            ui_element_release(child);
            ((void **)((u8 *)menu + MENU_ROW_ARRAY))[row] = NULL;
        }
    }
    for (slot = 0; slot < MENU_PENDING_SLOT_COUNT; slot++) {
        void *record = ((void **)((u8 *)menu + MENU_PENDING_TEXT_SLOT0))[slot];
        if (record != NULL) {
            effect_free(record);
            ((void **)((u8 *)menu + MENU_PENDING_TEXT_SLOT0))[slot] = NULL;
        }
    }
    mem_fill_bytes((u8 *)menu + MENU_MESSAGE_SLOT_TABLE, 0, MENU_MESSAGE_SLOT_TABLE_SIZE);
}

void menu_init_text_buffers(void *menu) {
    s32 movie_transfer_is_active();
    s32 text_record_init(s32, s32, M2C_UNK, M2C_UNK, M2C_UNK *, s32);
    s32 text_record_get_or_alloc(M2C_UNK, M2C_UNK *, s32);
    M2C_UNK display_object_register(M2C_UNK, M2C_UNK, s32, M2C_UNK, s32, s32, s32);
    M2C_UNK clean_invalidate_dcache_range(s32, M2C_UNK);
    extern M2C_UNK g_menu_text_archive;
    s32 textRecord0;
    s32 textRecord1;

    /* Set up the two menu display banks: clean their DCache lines, load messages
       1889/1898 into reusable 192x1024 text records and register display objects
       29/45. Bank 1 is skipped during a movie VRAM transfer; both sprite-record
       counts are then reset. Same execution as no other function here. */
    clean_invalidate_dcache_range(menu + MENU_TEXT_BANK0, MENU_TEXT_BANK_SIZE);
    textRecord0 = text_record_get_or_alloc(MENU_TEXT_RECORD_KIND, &g_menu_text_archive, MENU_TEXT_MSG0);
    if (textRecord0 != 0) {
        textRecord0 = text_record_init(textRecord0, menu + MENU_TEXT_BANK0, MENU_TEXT_BANK_WIDTH, MENU_TEXT_BANK_SIZE, &g_menu_text_archive, MENU_TEXT_MSG0);
    }
    display_object_register(MENU_TEXT_DISPLAY_OBJ0, 0, menu + MENU_TEXT_BANK0, MENU_TEXT_BANK_SIZE, 0, textRecord0, 0);
    if (movie_transfer_is_active() == 0) {
        clean_invalidate_dcache_range(menu + MENU_TEXT_BANK1, MENU_TEXT_BANK_SIZE);
        textRecord1 = text_record_get_or_alloc(MENU_TEXT_RECORD_KIND, &g_menu_text_archive, MENU_TEXT_MSG1);
        if (textRecord1 != 0) {
            textRecord1 = text_record_init(textRecord1, menu + MENU_TEXT_BANK1, MENU_TEXT_BANK_WIDTH, MENU_TEXT_BANK_SIZE, &g_menu_text_archive, MENU_TEXT_MSG1);
        }
        display_object_register(MENU_TEXT_DISPLAY_OBJ1, 0, menu + MENU_TEXT_BANK1, MENU_TEXT_BANK_SIZE, 0, textRecord1, 0);
    }
    M2C_FIELD(menu, s8 *, MENU_RECORD_COUNT0) = 0;
    M2C_FIELD(menu, s8 *, MENU_RECORD_COUNT1) = 0;
}

/* Initialise a 12-byte text buffer from the menu text archive, then build the row's
 * paired key by appending the left index's suffix ("_a"/"_w") and the right index's
 * digit string ("0".."7"). The menu argument is passed by callers but unused.
 * No byte-identical twin of this formatter is known. */
void menu_format_row_text_pair(void *text, s32 menu, s32 leftIndex, s32 rightIndex) {
    void text_init_alias(void *, void *, s32);
    void text_append_string(void *, s32);
    extern M2C_UNK menu_key_suffix_strings;
    extern M2C_UNK menu_key_digit_strings;
    extern M2C_UNK g_menu_text_archive;

    text_init_alias(text, &g_menu_text_archive, MENU_TEXT_ROW_MSG);
    text_append_string(text, ((s32 *)&menu_key_suffix_strings)[leftIndex]);
    text_append_string(text, ((s32 *)&menu_key_digit_strings)[rightIndex]);
}

/* Maps a deferred-text menu row to its pending-text slot index at MENU_PENDING_TEXT_SLOT0:
 * rows 0/11/22 -> slots 0/1/2, all other rows -> slot 0.
 * NOTE (same execution): no byte-identical twin is known. */
s32 menu_map_row_to_text_buffer(s32 rowIndex) {
    s32 bufferIndex;

    bufferIndex = 0;
    switch (rowIndex) { /* irregular */
    case 0:
        break;
    case 22:
        bufferIndex = 2;
        break;
    case 11:
        bufferIndex = 1;
        break;
    }
    return bufferIndex;
}

#pragma opt_common_subs off
/* Queues a 16-byte deferred row-text record when the target row is still loading
 * its own text; otherwise composes the row's text immediately from the value and
 * the left/right lookup tables and installs it on the menu.
 * NOTE (same execution): no byte-for-byte twin is known; the per-frame companion
 * menu_flush_deferred_row_text applies queued records once the row finishes loading. */
void menu_set_row_text_deferred(s32 menu, s32 textValue, s32 rowIndex, s32 leftIndex, s32 rightIndex) {
    s32 menu_map_row_to_text_buffer(s32);
    void effect_free(void *);
    void *effect_alloc(s32, void *, s32);
    void text_init_from_utf8(void *, s32, void *, s32);
    void menu_format_row_text_pair(void *, s32, s32, s32);
    void text_append_bytes(void *, void *);
    M2C_UNK text_free(M2C_UNK *);
    void menu_rebind_row_text_cached_hash(s32, u8, s32, void *, s32);
    extern M2C_UNK g_menu_text_archive;
    void *pendingRecord;
    s32 bufferIndex;
    u8 rowText[12];
    u8 pairedText[12];

    pendingRecord = *(void **)(menu + rowIndex * 4 + MENU_ROW_ARRAY);
    if ((pendingRecord != NULL) && (*(u8 *)((u8 *)pendingRecord + MENU_ROW_TEXT_LOADING) != 0)) {
        bufferIndex = menu_map_row_to_text_buffer(rowIndex);
        pendingRecord = *(void **)(menu + bufferIndex * 4 + MENU_PENDING_TEXT_SLOT0);
        if (pendingRecord != NULL) {
            effect_free(pendingRecord);
        }
        pendingRecord = effect_alloc(MENU_PENDING_RECORD_SIZE, &g_menu_text_archive, MENU_PENDING_RECORD_TAG);
        if (pendingRecord != NULL) {
            *(s32 *)((u8 *)pendingRecord + MENU_PENDING_VALUE) = textValue;
            *(s32 *)((u8 *)pendingRecord + MENU_PENDING_ROW) = rowIndex;
            *(s32 *)((u8 *)pendingRecord + MENU_PENDING_LEFT) = leftIndex;
            *(s32 *)((u8 *)pendingRecord + MENU_PENDING_RIGHT) = rightIndex;
        }
        *(void **)(menu + bufferIndex * 4 + MENU_PENDING_TEXT_SLOT0) = pendingRecord;
    } else {
        text_init_from_utf8(rowText, textValue, &g_menu_text_archive, MENU_ROW_TEXT_TAG);
        menu_format_row_text_pair(pairedText, menu, leftIndex, rightIndex);
        text_append_bytes(rowText, pairedText);
        text_free((M2C_UNK *)pairedText);
        menu_rebind_row_text_cached_hash(menu, rowIndex, 0, rowText, 0);
        text_free((M2C_UNK *)rowText);
    }
}
#pragma opt_common_subs reset
/* Menu boot placeholder: called once from the boot initializer (main_020F6730)
 * between the menu-row setup and the display/text init. It has no body, so it
 * exists only to keep the original call site and symbol table layout.
 * SAME EXECUTION: every empty void function compiles to this exact `bx lr` body. */
void menu_boot_placeholder(void) {
}

/* Constructs a UI proxy functor: runs the list-item base constructor with the gfx
 * archive and resource tag, installs g_proxy_functor_vtable, and captures the owner
 * widget, display effect, gfx item, text effect and completion functor at +12..+28.
 * NOTE (same execution): no byte-identical twin is known; the sibling constructor
 * font_fill_data_functor_init uses a different vtable and captures only four resources. */
void *proxy_functor_init(void *functor, s32 owner, s32 effect, s32 gfxItem, s32 textFx, s32 completion, s32 archive, s32 tag) {
    M2C_UNK list_item_base_init(void *, s32, s32);
    extern M2C_UNK g_proxy_functor_vtable;
    list_item_base_init(functor, archive, tag);
    M2C_FIELD(functor, M2C_UNK **, 0) = &g_proxy_functor_vtable;
    M2C_FIELD(functor, s32 *, PROXY_FUNCTOR_OWNER) = owner;
    M2C_FIELD(functor, s32 *, PROXY_FUNCTOR_EFFECT) = effect;
    M2C_FIELD(functor, s32 *, PROXY_FUNCTOR_GFX_ITEM) = gfxItem;
    M2C_FIELD(functor, s32 *, PROXY_FUNCTOR_TEXT_FX) = textFx;
    M2C_FIELD(functor, s32 *, PROXY_FUNCTOR_COMPLETION) = completion;
    return functor;
}

#pragma cplusplus on
/* Proxy functor vtable slot 0 (non-deleting destructor): reinstall the vtable and
 * run the base destructor slot (m3 = proxy_functor_destroy_release) to release the
 * captured resources, without scheduling the object for a deferred free.
 * SAME EXECUTION as proxy_functor_destroy_and_free (slot 1) minus its trailing
 * ui_effect_free_list_push. */
extern "C" void *proxy_functor_destroy_no_free(void *functor) {
    extern M2C_UNK g_proxy_functor_vtable;
    *(void *volatile *)functor = &g_proxy_functor_vtable;
    ((Vtbl020318dc *)functor)->m3();
    return functor;
}
/* Deleting destructor (proxy functor vtable slot 1): reinstall g_proxy_functor_vtable,
 * run the base destructor slot (m3 -> proxy_functor_destroy_release, which releases the
 * four captured resources) and schedule the functor for deferred free by pushing it onto
 * g_ui_effect_free_list. SAME EXECUTION as the slot-00 non-deleting destructor
 * (proxy_functor_destroy_no_free) apart from the trailing ui_effect_free_list_push; the other
 * deleting destructors (faction_blueprint_slot_01, earth_quake_effect_slot_01, ...)
 * share the same reset-vtable / destroy / free shape with different vtables. */
extern "C" void *proxy_functor_destroy_and_free(void *functor) {
    extern void ui_effect_free_list_push(void *);
    extern M2C_UNK g_proxy_functor_vtable;
    *(void *volatile *)functor = &g_proxy_functor_vtable;
    ((Vtbl020318dc *)functor)->m3();
    ui_effect_free_list_push(functor);
    return functor;
}
#pragma cplusplus off
