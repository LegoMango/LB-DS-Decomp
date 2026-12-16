/* 29 functions from 0x02001060 to 0x02001F3C (main), found by ds-decomp. */
#include "common.h"

/* Polymorphic effect held in a blueprint's gfx list: m1() is its destructor. */
#pragma cplusplus on
struct BlueprintEffect {
    virtual void m0();
    virtual void m1();
};
#pragma cplusplus off

#pragma cplusplus on
extern "C" void blueprint_release_effects(void *blueprint) {
    M2C_UNK gfx_list_clear(void *);
    s32 index;
    struct BlueprintEffect **entries;
    struct BlueprintEffect *effect;

    /* Releases every polymorphic effect held in a blueprint's +4 gfx_list through
     * its virtual m1() destructor, then clears that list.  NOTE (same execution):
     * faction_blueprint_slot_00 and faction_blueprint_destroy run this same
     * release-each / clear-list body after resetting their vtable; the slot_01
     * deleting destructor adds only a trailing effect_free(self). */
    index = 0;
    if (M2C_FIELD(blueprint, s32 *, BLUEPRINT_COUNT) > 0) {
        do {
            entries = M2C_FIELD(blueprint, struct BlueprintEffect ***, BLUEPRINT_ENTRIES);
            effect = entries[index];
            if (effect != NULL) {
                effect->m1();
            }
            index++;
        } while (index < M2C_FIELD(blueprint, s32 *, BLUEPRINT_COUNT));
    }
    gfx_list_clear((u8 *)blueprint + BLUEPRINT_GFX_LIST);
}
#pragma cplusplus off
void entity_blueprint_init(void *effect, s32 payload) {
    extern M2C_UNK g_entity_blueprint_vtable;

    /* Base initializer for blueprint-backed effects: install the entity vtable at +0
       and copy the source payload pointer into +4.  SAME EXECUTION as the derived
       projectile/unit/collectable-item constructors, which call this first and then
       reinstall their family vtable and store the catalog record at +8. */
    M2C_FIELD(effect, M2C_UNK **, BLUEPRINT_EFFECT_VTABLE) = &g_entity_blueprint_vtable;
    M2C_FIELD(effect, s32 *, ENTITY_BP_PAYLOAD) = payload;
}

/* Non-deleting destructor (vtable slot 0) for the entity-blueprint effect:
 * the base entity teardown is empty, so the effect is left alive.
 * SAME EXECUTION as blueprint_base_dtor_noop below (also an empty function);
 * the empty family finalizers (catalog_*_effect_finalize) share this body. */
void entity_blueprint_dtor_noop(void) {
}

/* Deleting destructor (vtable slot 1) for entity blueprint effects: free the
 * effect itself (effect_free takes no explicit argument here, the pointer is
 * left in r0) and return the original pointer.  NOTE (same execution):
 * byte-identical to unit_container_effect_delete, movie_vram_transfer_slot_01 and
 * cxxabiv1_type_info_non_deleting_destructor; the projectile/unit/collectable-item blueprint slot_01
 * destructors do the same free-and-return with an explicit effect_free(self). */
s32 entity_blueprint_slot_01(s32 self) {
    M2C_UNK effect_free();
    effect_free();
    return self;
}

/* Non-deleting destructor (vtable slot 0) shared by blueprint-backed effects:
 * the base teardown does nothing.  SAME EXECUTION as entity_blueprint_dtor_noop
 * in this file (also an empty function); the derived blueprint slot_00
 * destructors call this, then return the effect pointer unchanged. */
void blueprint_base_dtor_noop(void) {
}

/* Returns the starting unit-group capacity for a wanted simplified category,
 * taken from the group owner's info record: a nonzero info gate yields 0; owner
 * kinds 7 and ITEM_CAT_SPELL_A allow 10 (category 1) or 4/2/6 (categories 0..3,
 * 4 and 6), and all other kinds yield 0. unit_group_capacity_left subtracts the
 * occupying members from this base.
 * NOTE (same execution): no byte-identical twin exists; unit_info_blocks_tile_placement
 * reads the same info-gate byte and unit kind but applies a different test. */
s32 unit_category_base_capacity(void *infoRecord, u32 wantedCategory) {
    u8 ownerKind;
    if (M2C_FIELD(M2C_FIELD(infoRecord, void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE) != 0)
        return 0;
    ownerKind = M2C_FIELD(M2C_FIELD(infoRecord, void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
    if ((unsigned short)ownerKind == 8 || ownerKind == ITEM_CAT_USABLE_MIN) {
        if (wantedCategory != 1)
            goto ret0;
        return 10;
    }
    if (ownerKind != ITEM_CAT_SPELL_A)
        goto ret0;
    switch (wantedCategory) {
    case 0:
    case 1:
    case 2:
    case 3:
        return 4;
    case 4:
        return 2;
    case 6:
        return 6;
    default:
        return 0;
    }
ret0:
    return 0;
}

/* Lazily builds the eleven catalog part shapes (tagged byte board positions)
 * and registers each for shutdown cleanup, then returns the shape selected by
 * the given catalog entity's part index. */
void *catalog_get_part_offset(void *entity) {
    M2C_UNK init_byte_board_pos(M2C_UNK *, M2C_UNK, M2C_UNK);
    void register_cleanup(void *, void *, CleanupListNode *);
    extern M2C_UNK g_part_shape_01;
    extern M2C_UNK g_part_shape_02;
    extern M2C_UNK g_part_shape_03;
    extern M2C_UNK g_part_shape_04;
    extern M2C_UNK g_part_shape_05;
    extern M2C_UNK g_part_shape_06;
    extern M2C_UNK g_part_shape_07;
    extern M2C_UNK g_part_shape_08;
    extern M2C_UNK g_part_shape_09;
    extern M2C_UNK g_part_shape_10;
    extern M2C_UNK g_part_shape_11;
    extern s32 g_catalog_shapes_inited;
    extern CleanupListNode g_part_cleanup_01;
    extern CleanupListNode g_part_cleanup_02;
    extern CleanupListNode g_part_cleanup_03;
    extern CleanupListNode g_part_cleanup_04;
    extern CleanupListNode g_part_cleanup_05;
    extern CleanupListNode g_part_cleanup_06;
    extern CleanupListNode g_part_cleanup_07;
    extern CleanupListNode g_part_cleanup_08;
    extern CleanupListNode g_part_cleanup_09;
    extern CleanupListNode g_part_cleanup_10;
    extern CleanupListNode g_part_cleanup_11;
    extern M2C_UNK vector2u8_slot_00;
    if (!(g_catalog_shapes_inited & 1)) {
        init_byte_board_pos(&g_part_shape_01, 1, 1);
        register_cleanup(&g_part_shape_01, &vector2u8_slot_00, &g_part_cleanup_01);
        init_byte_board_pos(&g_part_shape_02, 2, 2);
        register_cleanup(&g_part_shape_02, &vector2u8_slot_00, &g_part_cleanup_02);
        init_byte_board_pos(&g_part_shape_03, 3, 3);
        register_cleanup(&g_part_shape_03, &vector2u8_slot_00, &g_part_cleanup_03);
        init_byte_board_pos(&g_part_shape_04, 2, 3);
        register_cleanup(&g_part_shape_04, &vector2u8_slot_00, &g_part_cleanup_04);
        init_byte_board_pos(&g_part_shape_05, 2, 6);
        register_cleanup(&g_part_shape_05, &vector2u8_slot_00, &g_part_cleanup_05);
        init_byte_board_pos(&g_part_shape_06, 2, 9);
        register_cleanup(&g_part_shape_06, &vector2u8_slot_00, &g_part_cleanup_06);
        init_byte_board_pos(&g_part_shape_07, 3, 2);
        register_cleanup(&g_part_shape_07, &vector2u8_slot_00, &g_part_cleanup_07);
        init_byte_board_pos(&g_part_shape_08, 6, 2);
        register_cleanup(&g_part_shape_08, &vector2u8_slot_00, &g_part_cleanup_08);
        init_byte_board_pos(&g_part_shape_09, 9, 2);
        register_cleanup(&g_part_shape_09, &vector2u8_slot_00, &g_part_cleanup_09);
        init_byte_board_pos(&g_part_shape_10, 1, 4);
        register_cleanup(&g_part_shape_10, &vector2u8_slot_00, &g_part_cleanup_10);
        init_byte_board_pos(&g_part_shape_11, 4, 1);
        register_cleanup(&g_part_shape_11, &vector2u8_slot_00, &g_part_cleanup_11);
        g_catalog_shapes_inited |= 1;
    }
    return (void *)((s8 *)&g_part_shape_01 + ((M2C_FIELD(M2C_FIELD(entity, void **, 4), u8 *, CATALOG_PART_SHAPE_INDEX) - 1) * CATALOG_PART_SHAPE_STRIDE));
}

/* Builds a game player-card item's display name into outName: the item's own name is
 * prefixed with "UI/GamePlayerCards/", and the "_F" suffix is appended for field
 * cards when appendFieldSuffix is set.  NOTE (same execution): build_fe_player_card_item_name
 * has identical control flow; only the text keys (113/114/119 vs 127/128/133) and prefix differ. */
void build_game_player_card_name(M2C_UNK *outName, void *item, s32 appendFieldSuffix) {
    M2C_UNK text_init_from_utf8(M2C_UNK *, M2C_UNK *, M2C_UNK *, M2C_UNK);
    M2C_UNK text_free(M2C_UNK *);
    M2C_UNK text_concat(M2C_UNK *, M2C_UNK *, M2C_UNK *);
    M2C_UNK text_append_bytes(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_append(M2C_UNK *, M2C_UNK *);
    extern M2C_UNK str_empty;
    extern M2C_UNK str_game_player_card_prefix;
    extern M2C_UNK str_f_suffix;
    M2C_UNK prefixText[3];
    M2C_UNK combinedText[3];
    M2C_UNK suffixText[3];

    text_init_from_utf8(outName, M2C_FIELD(M2C_FIELD(item, void **, 4), M2C_UNK **, 0), &str_empty, 113);
    text_init_from_utf8(prefixText, &str_game_player_card_prefix, &str_empty, 114);
    text_concat(combinedText, prefixText, outName);
    text_append(outName, combinedText);
    text_free(combinedText);
    text_free(prefixText);
    if (appendFieldSuffix == 0) {
        return;
    }
    if ((M2C_FIELD(M2C_FIELD(item, void **, 4), u8 *, 8) == 0) && (M2C_FIELD(M2C_FIELD(item, void **, 8), u8 *, 92) == 0)) {
        text_init_from_utf8(suffixText, &str_f_suffix, &str_empty, 119);
        text_append_bytes(outName, suffixText);
        text_free(suffixText);
    }
}

/* Builds a Fire Emblem player-card texture key in outText: "UI/FEPlayerCards/"
 * followed by the card's name, plus a "_F" suffix when includeSuffix is set and
 * the item is a plain (non-category) card. Has the SAME execution as func_02001370
 * (the GamePlayerCards variant); only the path key and text ids differ. */
void build_fe_player_card_item_name(M2C_UNK *outText, void *card, s32 includeSuffix) {
    M2C_UNK text_init_from_utf8(M2C_UNK *dst, M2C_UNK *src, M2C_UNK *archive, s32 textId);
    M2C_UNK text_free(M2C_UNK *text);
    M2C_UNK text_concat(M2C_UNK *dst, M2C_UNK *lhs, M2C_UNK *rhs);
    M2C_UNK text_append_bytes(M2C_UNK *dst, M2C_UNK *src);
    M2C_UNK text_append(M2C_UNK *dst, M2C_UNK *src);
    extern M2C_UNK str_empty;
    extern M2C_UNK str_f_suffix;
    extern M2C_UNK str_fe_player_cards_path;
    M2C_UNK prefixText[3];
    M2C_UNK pathText[3];
    M2C_UNK suffixText[3];

    text_init_from_utf8(outText, M2C_FIELD(M2C_FIELD(card, void **, 4), M2C_UNK **, 0), &str_empty, 127);
    text_init_from_utf8(prefixText, &str_fe_player_cards_path, &str_empty, 128);
    text_concat(pathText, prefixText, outText);
    text_append(outText, pathText);
    text_free(pathText);
    text_free(prefixText);
    if (includeSuffix == 0) {
        return;
    }
    if ((M2C_FIELD(M2C_FIELD(card, void **, 4), u8 *, 8) == 0) && (M2C_FIELD(M2C_FIELD(card, void **, 8), u8 *, 92) == 0)) {
        text_init_from_utf8(suffixText, &str_f_suffix, &str_empty, 133);
        text_append_bytes(outText, suffixText);
        text_free(suffixText);
    }
}

/* Returns this unit's stat for a world tile type: the part-info byte for types
 * 0..3 (see UNIT_INFO_TILE_STAT_OFF_*), 0 for the blocked types 4/5, and 1 for
 * an unknown type. catalog_part_tile_stat uses it to reject unplaceable tiles.
 * NOTE (same execution): no byte-identical twin exists; other tile-type switch
 * dispatchers (pr_icon_record_table_for_category, classify_action_kind) share
 * only the jump-table shape, not these part-info stat bytes. */
s32 unit_info_tile_type_stat(void *unitInfo, s32 tileType) {
    switch (tileType) {
    case 4:
    case 5:
        return 0;
    case 2:
        return M2C_FIELD(M2C_FIELD(unitInfo, void **, 4), u8 *, UNIT_INFO_TILE_STAT_OFF_2);
    case 0:
        return M2C_FIELD(M2C_FIELD(unitInfo, void **, 4), u8 *, UNIT_INFO_TILE_STAT_OFF_0);
    case 3:
        return M2C_FIELD(M2C_FIELD(unitInfo, void **, 4), u8 *, UNIT_INFO_TILE_STAT_OFF_3);
    case 1:
        return M2C_FIELD(M2C_FIELD(unitInfo, void **, 4), u8 *, UNIT_INFO_TILE_STAT_OFF_1);
    default:
        return 1;
    }
}

/* Returns the catalog part's stat for the tile under boardPos on the current
 * floor: unit_info_tile_type_stat(unitInfo, world_get_tile_type(g_current_floor,
 * boardPos)). A zero result means the unit may not be placed on that tile (see
 * the UNIT_INFO_TILE_STAT_OFF_* stats). NOTE (same execution): no byte-identical
 * twin; other global-then-callee wrappers share only the call shape. */
s32 catalog_part_tile_stat(void *unitInfo, void *boardPos) {
    s32 unit_info_tile_type_stat(void *, s32);
    s32 world_get_tile_type(s32, void *);
    extern s32 g_current_floor;
    return unit_info_tile_type_stat(unitInfo, world_get_tile_type(g_current_floor, boardPos));
}

/* Builds the three-bit footprint-direction mask for a unit's catalog part-info
 * record: direction 0's flag (already 0/1) goes into bit 0, direction 1's into
 * bit 1 and direction 2's into bit 2, and the packed byte is written to outMask.
 * NOTE (same execution): no byte-identical twin; this mask is consumed by the
 * unit_try_place_footprint / sim_entity_*_footprint walks, which test (1 << dir). */
void part_info_direction_mask(u8 *outMask, void *info) {
    void *partInfo;
    u32 dir1Bit;
    u32 dir2Bit;
    u32 dir0Flag;

    partInfo = M2C_FIELD(info, void **, SIM_ENT_INFO_PART_POS);
    dir1Bit = M2C_FIELD(partInfo, u8 *, PART_INFO_DIR_OFF_1);
    dir2Bit = M2C_FIELD(partInfo, u8 *, PART_INFO_DIR_OFF_2);
    dir0Flag = M2C_FIELD(partInfo, u8 *, PART_INFO_DIR_OFF_0);
    dir1Bit = dir1Bit ? PART_INFO_DIR_BIT_1 : 0;
    dir2Bit = dir2Bit ? PART_INFO_DIR_BIT_2 : 0;
    *outMask = (u8)(dir0Flag | dir1Bit | dir2Bit);
}

#pragma opt_common_subs off
s32 unit_info_blocks_tile_placement(void *infoRecord) {
    /* Returns 1 when a unit on a queried tile blocks tile placement: its info-gate
       byte must be clear and its category a build-capable kind in 7..19, excluding
       the tile-placement order (9) and the last kind (19).
       NOTE (same execution): the 7..19 usable-kind switch is shared with
       teleport_effect_apply_fade_to_selected_unit, jiggle_effect_slot_01, sim_bounce_action_slot_04
       and unit_info_is_plain_nonusable, but this gate plus the 9/19 exclusions
       leaves no byte-identical twin. */
    u32 category;

    if (M2C_FIELD(M2C_FIELD(infoRecord, void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE) == 0) {
        category = M2C_FIELD(M2C_FIELD(infoRecord, void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
        switch (category) {
        case ITEM_CAT_PLACE_TILE:
        case ITEM_CAT_USABLE_MAX:
            return 0;
        default:
            break;
        }
        switch (category) {
        case ITEM_CAT_USABLE_MIN:
        case 8:
        case ITEM_CAT_PLACE_TILE:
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
            return 1;
        default:
            return 0;
        }
    }
    return 0;
}
#pragma opt_common_subs reset
/* Rebase one file-relative catalog-effect handle into a runtime pointer by adding
 * the loaded record-table base to the value stored at *handle. NOTE (same
 * execution): catalog_blueprint_rebase_record_handle adds a base to a stored
 * handle the same way, but derives the base from a global instead of an argument. */
void catalog_effect_rebase_handle(s32 *handle, s32 recordBase) {
    *handle = (s32)(recordBase + *handle);
}

void catalog_effect_rebase_record_handles(void *effect, s32 recordBase) {
    /* Rebase the two file-relative handles in an effect's embedded catalog record
       (pointed to by effect+4, at record offsets +0 and +36) by adding the loaded
       record-table base.  NOTE (same execution): no byte-identical twin;
       catalog_blueprint_relocate_record_handles rebases blueprint-file handles the
       same way, but walks the table at a 64-byte stride instead. */
    catalog_effect_rebase_handle(M2C_FIELD(effect, s32 **, CATALOG_EFFECT_RECORD_PTR), recordBase);
    catalog_effect_rebase_handle((s32 *)((u8 *)M2C_FIELD(effect, void **, CATALOG_EFFECT_RECORD_PTR) + CATALOG_RECORD_HANDLE_1), recordBase);
}
