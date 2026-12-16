/* 18 functions from 0x02039EE8 to 0x0203ABC8 (main), found by ds-decomp. */
#include "common.h"
extern void *g_current_floor;

/* Kind-45 field-scene menu action: resolve the unit named by the menu event's query
 * reference and, when it is a category-B (query) unit, flag the four tiles around
 * its board position for an adjacent-unit-mask rescan.
 * NOTE (same execution): the rescan tail is shared with the kind-49 map-effects
 * thunk field_scene_menu_map_effects_rescan_handler and the other sim_mark_adjacent_units_for_rescan callers;
 * only the way the board position is obtained differs. */
void field_scene_menu_unit_rescan_handler(M2C_UNK fieldActor, s32 menu) {
    M2C_UNK sim_mark_adjacent_units_for_rescan(M2C_UNK, s32);
    s32 get_unit_board_pos(void *, M2C_UNK);
    void *get_entity_at_queried_pos(s32);
    void *unit;

    unit = get_entity_at_queried_pos(menu + FIELD_SCENE_UNIT_MENU_QUERY_REF);
    if (unit == NULL) {
        return;
    }
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY) != SIM_UNIT_CATEGORY_QUERY_B) {
        return;
    }
    sim_mark_adjacent_units_for_rescan(fieldActor, get_unit_board_pos(unit, 0));
}

/* Kind-64 field-scene menu event: forward the event's text value, target row and
 * the two lookup indices to the deferred row-text setter on the root menu. The
 * actor argument is unused. NOTE (same execution): the three re-applies in the
 * deferred-text flush pass the same four arguments through that same setter,
 * but also free the record and empty its slot. */
void field_scene_menu_deferred_text_handler(M2C_UNK actor, void *menu) {
    M2C_UNK menu_set_row_text_deferred(s32, s32, s32, s32, s32);
    extern s32 g_game_state_root;

    menu_set_row_text_deferred(g_game_state_root, M2C_FIELD(menu, s32 *, FIELD_SCENE_TEXT_EVT_VALUE), M2C_FIELD(menu, s32 *, FIELD_SCENE_TEXT_EVT_ROW), M2C_FIELD(menu, s32 *, FIELD_SCENE_TEXT_EVT_LEFT), M2C_FIELD(menu, s32 *, FIELD_SCENE_TEXT_EVT_RIGHT));
}

/*
 * Rebase a world-pixel offset on the field view origin and write the resulting
 * tile as an 8-byte tagged ByteBoardPos: x = (originX + offsetX - 4) / 24 and
 * y = (originY + offsetY) / 16, stored as bytes through init_byte_board_pos.
 * NOTE (same execution): init_byte_board_pos writes the same tagged ByteBoardPos
 * layout as vector2s8_init_xy (identical execution, different shared vtable); the
 * two divides stay /8/3 and /8/2 to keep this conversion's exact codegen.
 */
void field_pixel_offset_to_board_pos(M2C_UNK outBoardPos, void *fieldState, s32 offsetX, s32 offsetY) {
    M2C_UNK init_byte_board_pos(M2C_UNK, u8, u8);
    s32 worldX;
    s32 worldY;

    worldX = (M2C_FIELD(fieldState, s16 *, FIELD_VIEW_ORIGIN_X) + offsetX) - 4;
    worldY = M2C_FIELD(fieldState, s16 *, FIELD_VIEW_ORIGIN_Y) + offsetY;
    init_byte_board_pos(outBoardPos, (u8) (worldX / 8 / 3), (u8) (worldY / 8 / 2));
}

#pragma optimization_level 3
// Execution-equivalent to the original (98.1%): the only remaining diff is in the
// switch(var_r11 % 3) codegen. The original reloads sp_c from [sp,#12] in cases
// 2/default (no CSE) and interleaves its case-0 immediate stores; MWCC here CSEs
// sp_c into r1 and groups the immediates. Forcing the reload (volatile/alias)
// relocates the stack slot and breaks the byte-exact body, so this is left as-is.
void func_02039fb4(void *arg0) {
    u16 *field_bg1_tile_ptr(s32);
    s32 floor_get_width(void *);
    void floor_get_height(void *);
    M2C_UNK init_byte_board_pos(M2C_UNK, u8, u8);
    u16 field_get_fow_tile_mask(void *);
    void field_fow_decode_tile_ids(M2C_UNK, void *, void *, s32);
    void func_0203a4b4(void *, s32);

    u16 *sp14;
    s32 sp10;
    s32 sp_c;
    s32 sp_8;
    s32 sp_4;
    u32 sp0;
    u16 sp2c[6];
    u16 sp20[6];
    u8 sp18[8];

    s16 r5;
    s16 r4;
    u32 var_r11;
    s32 var_r5;
    u32 r0;
    u16 *var_r6_ptr;
    s32 var_r7;
    s32 var_r8;
    u16 *var_r9;
    s32 var_r6;
    u16 *var_r8_ptr;

    sp14 = field_bg1_tile_ptr(0);
    r5 = *(s16 *)((u8 *)arg0 + 94);
    r4 = *(s16 *)((u8 *)arg0 + 96);
    sp10 = floor_get_width(g_current_floor);
    floor_get_height(g_current_floor);

    var_r11 = (u32)r5 >> 3;
    r0 = ((u32)r4 >> 3) & 65534;

    switch (var_r11 % 3) {
    case 0:
        sp_c = var_r5 = 0;
        sp_8 = 1;
        sp_4 = 30;
        break;
    case 1:
        sp_8 = 0;
        sp_4 = 0;
        sp_c = 1;
        var_r5 = 2;
        break;
    case 2:
        sp_c = 1;
        sp_8 = 1;
        sp_4 = 31;
        var_r5 = sp_c;
        break;
    default:
        sp_c = 0;
        sp_8 = 0;
        var_r5 = sp_c;
        sp_4 = var_r5;
        break;
    }

    sp0 = r0 >> 1;
    var_r6_ptr = sp14 + var_r5;
    init_byte_board_pos((M2C_UNK)sp18, (u8)((var_r11 + 2) / 3), (u8)sp0);

    var_r7 = 12;
    if (r4 & 15) {
        var_r7++;
    }

    var_r8 = 0;
    if (var_r7 > 0) {
        do {
            var_r9 = 0;
            do {
                field_fow_decode_tile_ids((M2C_UNK)arg0, var_r6_ptr, var_r6_ptr + 32, field_get_fow_tile_mask(sp18));
                var_r6_ptr += 3;
                sp18[4]++;
                var_r9 = (u16 *)((s32)var_r9 + 1);
            } while ((s32)var_r9 < 10);
            sp18[4] -= 10;
            var_r6_ptr += 34;
            sp18[5]++;
            var_r8++;
        } while (var_r8 < var_r7);
    }

    if (sp_c != 0) {
        var_r8_ptr = sp14;
        sp18[4] = var_r11 / 3;
        sp18[5] = sp0;
        var_r6 = 0;
        if (var_r7 > 0) {
            do {
                field_fow_decode_tile_ids((M2C_UNK)arg0, sp2c, &sp2c[3], field_get_fow_tile_mask(sp18));
                switch (var_r5) {
                case 1:
                    var_r8_ptr[0] = sp2c[2];
                    var_r8_ptr[32] = sp2c[5];
                    var_r8_ptr += 64;
                    break;
                case 2:
                    var_r8_ptr[0] = sp2c[1];
                    var_r8_ptr[1] = sp2c[2];
                    var_r8_ptr[32] = sp2c[4];
                    var_r8_ptr[33] = sp2c[5];
                    var_r8_ptr += 64;
                    break;
                }
                sp18[5]++;
                var_r6++;
            } while (var_r6 < var_r7);
        }
    }

    if (sp_8 != 0 && (var_r11 + 32 < (u32)sp10 * 3)) {
        sp18[5] = sp0;
        sp18[4] = var_r11 / 3 + 10 + sp_c;
        var_r9 = sp14 + sp_4;
        var_r8 = 0;
        if (var_r7 > 0) {
            do {
                field_fow_decode_tile_ids((M2C_UNK)arg0, sp20, &sp20[3], field_get_fow_tile_mask(sp18));
                switch (var_r5) {
                case 0:
                    var_r9[0] = sp20[0];
                    var_r9[1] = sp20[1];
                    var_r9[32] = sp20[3];
                    var_r9[33] = sp20[4];
                    var_r9 += 64;
                    break;
                case 1:
                    var_r9[0] = sp20[0];
                    var_r9[32] = sp20[3];
                    var_r9 += 64;
                    break;
                }
                sp18[5]++;
                var_r8++;
            } while (var_r8 < var_r7);
        }
    }

    func_0203a4b4(arg0, 1);
}
