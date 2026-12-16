/* 7 functions from 0x0203B7FC to 0x0203C78C (main), found by ds-decomp. */
#include "common.h"

#pragma opt_propagation off
/* Draws a unit's on-screen status gauges: the HP bar (tinted from the
 * HP-percentage colour ramp), the two small meters held at +558/+559, and
 * an extra meter from +418 for ordinary units. Every gauge is positioned and
 * submitted through the same get_gauge_screen_position / func_0203c480 pair. */
void draw_unit_status_gauges(M2C_UNK screen, void *unit) {
    void get_gauge_screen_position(void *, void *, void *, s32, s16, void *, void *);
    void func_0203c480(s16 *, s16 *, u8 *, s32, u8);
    s32 unit_is_on_query_team(void *);
    s32 is_flag_set(M2C_UNK);
    M2C_UNK point2d_init(M2C_UNK *);
    M2C_UNK vector3u8_init(M2C_UNK *);
    s32 s32_divmod(s32, u16);
    extern M2C_UNK data_02127ea0;
    extern M2C_UNK g_hp_color_ramp;
    GaugeOffsets offsets;
    M2C_UNK pos0[2];
    M2C_UNK pos1[2];
    u8 gaugeColor[8];
    s16 hp;
    s16 pct1;
    s16 pct2;
    s16 extraPct;
    s16 hpPercent;
    s32 isCombatUnit;
    s32 colorBand;
    u8 showExtra;
    s32 drawMain;
    u8 unitType;
    u8 unitTypeExtra;
    u8 unitTypeIcons;
    s32 pct1Raw;
    s32 pct2Raw;

    offsets = *(GaugeOffsets *)((u8 *)&data_02127ea0 + 76);
    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 224), void **, 4), u8 *, 8) != 0) {
        return;
    }
    unitType = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u8 *, 92);
    if ((unitType != 19) && (unitType != ENTITY_CAT_LARGE)) {
        hp = M2C_FIELD(unit, s16 *, 416);
        if (unit_is_on_query_team(unit) != 0) {
            pct1Raw = M2C_FIELD(unit, u8 *, 558);
        } else {
            pct1Raw = 0;
        }
        pct1 = (s16) pct1Raw;
        if (unit_is_on_query_team(unit) != 0) {
            pct2Raw = M2C_FIELD(unit, u8 *, 559);
        } else {
            pct2Raw = 0;
        }
        pct2 = (s16) pct2Raw;
        point2d_init(pos0);
        point2d_init(pos1);
        vector3u8_init((M2C_UNK *)gaugeColor);
        showExtra = 0;
        gaugeColor[4] = 0;
        gaugeColor[6] = 0;
        gaugeColor[5] = 31;
        drawMain = 1;
        unitTypeExtra = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u8 *, 92);
        if (unitTypeExtra != 0) { showExtra = 0; } else if (unitTypeExtra == 0) {
            if (M2C_FIELD(unit, u8 *, 553) == 0) {
                if (is_flag_set(28) != 0) {
                    showExtra = 1;
                }
            }
        }
        if (drawMain != 0) {
            hpPercent = s32_divmod(hp * 100, M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u16 *, 98));
            get_gauge_screen_position((void *)screen, unit, (void *)hp, (s16) offsets.v[0], (s32) (s16) offsets.v[1], &pos0, &pos1);
            colorBand = hpPercent / 20;
            if (colorBand >= 4) {
                colorBand = 4;
            }
            func_0203c480((s16 *)&pos0, (s16 *)&pos1, (u8 *)&g_hp_color_ramp + (colorBand * 8), hpPercent, 15);
        }
        unitTypeIcons = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u8 *, 92);
        switch (unitTypeIcons) {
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
        case 17:
        case 18:
        case 19:
            isCombatUnit = 1;
            break;
        default:
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            isCombatUnit = 0;
            break;
        }
        if ((isCombatUnit != 0) && (pct1 != 0)) {
            if ((s32) pct1 < 100) {
                gaugeColor[4] = 31;
                gaugeColor[5] = 0;
                gaugeColor[6] = 0;
                get_gauge_screen_position((void *)screen, unit, (void *)pct1, (s16) offsets.v[2], (s32) (s16) offsets.v[3], &pos0, &pos1);
                func_0203c480((s16 *)&pos0, (s16 *)&pos1, gaugeColor, pct1, 15);
            }
        }
        if (pct2 != 0) {
            gaugeColor[4] = 31;
            gaugeColor[5] = 0;
            gaugeColor[6] = 0;
            get_gauge_screen_position((void *)screen, unit, (void *)pct2, (s16) offsets.v[4], (s32) (s16) offsets.v[5], &pos0, &pos1);
            func_0203c480((s16 *)&pos0, (s16 *)&pos1, gaugeColor, pct2, 15);
        }
        if (showExtra == 0) {
            return;
        }
        gaugeColor[4] = 31;
        gaugeColor[5] = 19;
        gaugeColor[6] = 0;
        extraPct = s32_divmod(M2C_FIELD(unit, u16 *, 418) * 100, M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u16 *, 100));
        get_gauge_screen_position((void *)screen, unit, (void *)extraPct, (s16) offsets.v[2], (s32) (s16) offsets.v[3], &pos0, &pos1);
        func_0203c480((s16 *)&pos0, (s16 *)&pos1, gaugeColor, extraPct, 15);
    }
}
#pragma opt_propagation reset
/*
 * Computes the two screen positions used to place one unit status gauge.
 * arg0 is the screen, arg1 the unit, arg3/arg4 the gauge's per-type pixel
 * offsets (from the GaugeOffsets table); the (x,y) s16 results are written to
 * arg5 and arg6. This is the shared positioning step for every gauge draw in
 * draw_unit_status_gauges (HP bar, the +558/+559 meters and the extra one).
 *
 * Two layouts exist: catalog-part units (selected by unit_should_draw_icon_overlay) take the
 * size from the part descriptor and transform it through the unit's board
 * position; other units read a precomputed board position from compute_unit_board_pos
 * plus a per-type vertical nudge from data_02144c60, a 20-byte s8 table of
 * gauge offsets indexed by the unit type id at +92.
 */
void get_gauge_screen_position(void *arg0, void *arg1, void *arg2, s32 arg3, s16 arg4, void *arg5, void *arg6) {
    s32 unit_should_draw_icon_overlay(void *);
    s32 catalog_get_part_offset(s32);
    void copy_byte_board_pos(void *, s32);
    void init_byte_board_pos(void *, u8, u8);
    void byte_board_pos_scale_8(void *, void *);
    s32 get_unit_world_pos(void *, s32);
    void fx_add_q12_from_int_alias(void *, s32, s32);
    void world_minus_scroll_q12(void *, void *, s32);
    void make_screen_board_pos(void *, void *);
    void compute_unit_board_pos(void *, void *, void *);
    extern s8 data_02144c60[20];
    u8 partDesc[8], boardPos[8], screenPos[8], partDesc2[8], unitPos[8], partBoardPos[8];
    s32 txA, txB, projA, projB;
    volatile u8 sizeTmp[4];
    s16 partWidth, gaugeHeight, vertOffset;
    s32 tempHeight, tempWidth;
    u8 *partInfo;
    s32 temp;
    if (unit_should_draw_icon_overlay(arg1)) {
        temp = catalog_get_part_offset(M2C_FIELD(arg1, s32 *, 224));
        copy_byte_board_pos(partDesc, temp);
        partInfo = M2C_FIELD(M2C_FIELD(arg1, void **, 224), u8 **, 4);
        tempHeight = partInfo[30];
        tempWidth = partInfo[31];
        sizeTmp[0] = tempHeight;
        sizeTmp[1] = tempWidth;
        init_byte_board_pos(partBoardPos, tempHeight, tempWidth);
        byte_board_pos_scale_8(boardPos, partBoardPos);
        partWidth = (s16)(partDesc[4] * 24);
        tempHeight = partDesc[5] << 20;
        gaugeHeight = (s16)(boardPos[4] ? boardPos[4] : partWidth);
        if (gaugeHeight < 64) gaugeHeight = (s16)(boardPos[4] ? boardPos[4] : partWidth); else gaugeHeight = 64;
        vertOffset = (s16)((tempHeight >> 16) - boardPos[5]);
        temp = get_unit_world_pos(arg1, 0);
        fx_add_q12_from_int_alias(&txA, temp + 4, (s16)((partWidth - gaugeHeight) >> 1));
        tempWidth = txA << 4;
        fx_add_q12_from_int_alias(&txB, get_unit_world_pos(arg1, 0) + 8, vertOffset);
        world_minus_scroll_q12(&projA, &txB, arg4);
        world_minus_scroll_q12(&projB, &projA, arg3);
        tempHeight = projB << 4;
        *(s16 *)((u8 *)arg5 + 4) = gaugeHeight;
        *(s16 *)((u8 *)arg5 + 6) = 4;
        make_screen_board_pos(screenPos, arg0);
        temp = (tempWidth >> 16) - *(s16 *)(screenPos + 4);
        vertOffset = (tempHeight >> 16) - arg3 - *(s16 *)(screenPos + 6);
        *(s16 *)((u8 *)arg6 + 4) = temp;
        *(s16 *)((u8 *)arg6 + 6) = vertOffset;
    } else {
        temp = catalog_get_part_offset(M2C_FIELD(arg1, s32 *, 224));
        copy_byte_board_pos(partDesc2, temp);
        compute_unit_board_pos(unitPos, arg0, arg1);
        partWidth = (s16)(partDesc2[4] * 24);
        vertOffset = (s16)(((s32)(s16)(partDesc2[5] << 4) >> 1) + data_02144c60[M2C_FIELD(M2C_FIELD(M2C_FIELD(arg1, void **, 352), void **, 8), u8 *, 92)]);
        gaugeHeight = (s16)(*(s16 *)(unitPos + 6) - vertOffset - arg4 - arg3);
        temp = *(s16 *)(unitPos + 4) - (partWidth >> 1);
        vertOffset = gaugeHeight - arg3;
        *(s16 *)((u8 *)arg5 + 4) = partWidth;
        *(s16 *)((u8 *)arg5 + 6) = 4;
        *(s16 *)((u8 *)arg6 + 4) = temp;
        *(s16 *)((u8 *)arg6 + 6) = vertOffset;
    }
}
