/* 18 functions from 0x02088A18 to 0x02089A0C (main), found by ds-decomp. */
/* HUD helper routines: map unit types/ids to icon indices and drive the HUD resource/sound tables. */
#include "common.h"

#pragma thumb on
/* Computes the HUD icon index for a unit: picks a base index from the unit type (0-181) and adds the palette offset returned by Hud_GetUnitPaletteIndex. */
u16 Hud_GetUnitIcon(M2C_UNK owner, void *unit) {
    u32 Hud_GetUnitPaletteIndex(M2C_UNK, u16);
    u16 unitType = M2C_FIELD(M2C_FIELD(unit, void **, 4), u16 *, 4);
    int isSpecial, baseIcon, paletteOffset;

    // HUD icon lookup: pick a base icon from the unit type, using the special
    // table when the unit's kind is 7-19, then add its palette-group offset for
    // types below 119; higher types use the explicit type-to-icon table instead.
    // Same execution as Hud_GetUnitIconAlt (only the base icon tables differ).
    switch (M2C_FIELD(M2C_FIELD(unit, void **, 8), u8 *, 92)) {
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
        isSpecial = 1;
        break;
    default:
        isSpecial = 0;
        break;
    }
    baseIcon = 0;
    if (unitType < 20)
        baseIcon = isSpecial ? 62 : 2;
    else if (unitType >= 20 && unitType < 40)
        baseIcon = isSpecial ? 72 : 12;
    else if (unitType >= 40 && unitType < 60)
        baseIcon = isSpecial ? 82 : 22;
    else if (unitType >= 60 && unitType < 80)
        baseIcon = isSpecial ? 92 : 32;
    else if (unitType >= 80 && unitType < 100)
        baseIcon = isSpecial ? 102 : 42;
    else if (unitType >= 100 && unitType < 119)
        baseIcon = isSpecial ? 112 : 52;
    else if (unitType <= 181) {
        u16 iconIndex = 65535;
        switch (unitType) {
        case 120:
            iconIndex = 122;
            break;
        case 121:
        case 122:
        case 123:
        case 124:
        case 125:
        case 126:
            iconIndex = 123;
            break;
        case 127:
        case 128:
            iconIndex = 124;
            break;
        case 129:
            iconIndex = 125;
            break;
        case 130:
            iconIndex = 126;
            break;
        case 131:
            iconIndex = 127;
            break;
        case 132:
            iconIndex = 128;
            break;
        case 133:
            iconIndex = 129;
            break;
        case 134:
            iconIndex = 130;
            break;
        case 135:
            iconIndex = 131;
            break;
        case 136:
            iconIndex = 132;
            break;
        case 137:
            iconIndex = 133;
            break;
        case 138:
            iconIndex = 134;
            break;
        case 139:
            iconIndex = 135;
            break;
        case 140:
            iconIndex = 136;
            break;
        case 141:
            iconIndex = 137;
            break;
        case 142:
            iconIndex = 138;
            break;
        case 143:
            iconIndex = 139;
            break;
        case 144:
            iconIndex = 140;
            break;
        case 145:
            iconIndex = 141;
            break;
        case 146:
            iconIndex = 142;
            break;
        case 147:
            iconIndex = 143;
            break;
        case 148:
            iconIndex = 144;
            break;
        case 149:
            iconIndex = 145;
            break;
        case 150:
            iconIndex = 146;
            break;
        case 151:
            iconIndex = 147;
            break;
        case 152:
            iconIndex = 148;
            break;
        case 153:
            iconIndex = 149;
            break;
        case 154:
            iconIndex = 150;
            break;
        case 155:
            iconIndex = 151;
            break;
        case 156:
            iconIndex = 152;
            break;
        case 157:
            iconIndex = 153;
            break;
        case 158:
            iconIndex = 154;
            break;
        case 159:
            iconIndex = 155;
            break;
        case 160:
            iconIndex = 156;
            break;
        case 161:
            iconIndex = 157;
            break;
        case 162:
            iconIndex = 158;
            break;
        case 163:
            iconIndex = 159;
            break;
        case 164:
            iconIndex = 160;
            break;
        case 165:
            iconIndex = 164;
            break;
        case 166:
            iconIndex = 162;
            break;
        case 167:
            iconIndex = 163;
            break;
        case 168:
            iconIndex = 164;
            break;
        case 169:
            iconIndex = 165;
            break;
        case 170:
            iconIndex = 166;
            break;
        case 171:
            iconIndex = 167;
            break;
        case 172:
            iconIndex = 168;
            break;
        case 173:
            iconIndex = 169;
            break;
        case 174:
            iconIndex = 170;
            break;
        case 175:
            iconIndex = 171;
            break;
        case 176:
            iconIndex = 172;
            break;
        case 177:
            iconIndex = 173;
            break;
        case 178:
            iconIndex = 174;
            break;
        case 179:
            iconIndex = 175;
            break;
        case 180:
            iconIndex = 176;
            break;
        case 181:
            iconIndex = 177;
            break;

        default:
            break;
        }
        return iconIndex;
    }
    {
        u32 paletteGroup = Hud_GetUnitPaletteIndex(owner, unitType);
        paletteOffset = 0;
        switch (paletteGroup) {
        case 0:
            paletteOffset = 0;
            break;
        case 1:
            paletteOffset = 1;
            break;
        case 2:
            paletteOffset = 2;
            break;
        case 3:
            paletteOffset = 3;
            break;
        case 4:
            paletteOffset = 4;
            break;
        case 5:
            paletteOffset = 5;
            break;
        case 6:
            paletteOffset = 6;
            break;
        case 7:
            paletteOffset = 7;
            break;
        case 8:
            paletteOffset = 8;
            break;
        case 9:
            paletteOffset = 9;
            break;
        case 10:
            paletteOffset = 0;
            break;
        case 11:
            paletteOffset = 1;
            break;
        case 12:
            paletteOffset = 2;
            break;
        case 13:
            paletteOffset = 3;
            break;
        case 14:
            paletteOffset = 4;
            break;
        case 15:
            paletteOffset = 5;
            break;
        case 16:
            paletteOffset = 6;
            break;
        case 17:
            paletteOffset = 7;
            break;
        case 18:
            paletteOffset = 8;
            break;
        case 19:
            paletteOffset = 9;
            break;
        }
    }
    return baseIcon + paletteOffset;
}

/* Alternate HUD icon-index mapping for unit types 0-181: picks a base icon from the unit type
 * (using a different set of base-table values than Hud_GetUnitIcon) and adds the palette-group
 * offset returned by Hud_GetUnitPaletteIndex; types 129-181 use the explicit type-to-icon table.
 * Same execution as Hud_GetUnitIcon - only the base icon tables and high-type table differ. */
u16 Hud_GetUnitIconAlt(M2C_UNK owner, void *unit) {
    u32 Hud_GetUnitPaletteIndex(M2C_UNK, u16);
    u16 unitType = M2C_FIELD(M2C_FIELD(unit, void **, 4), u16 *, 4);
    int isSpecial;
    int baseIcon;
    int paletteOffset;
    switch (M2C_FIELD(M2C_FIELD(unit, void **, 8), u8 *, 92)) {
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
        isSpecial = 1;
        break;
    default:
        isSpecial = 0;
        break;
    }
    baseIcon = 0;
    if (unitType < 20)
        baseIcon = isSpecial ? 64 : 3;
    else if (unitType >= 20 && unitType < 40)
        baseIcon = isSpecial ? 74 : 13;
    else if (unitType >= 40 && unitType < 60)
        baseIcon = isSpecial ? 84 : 23;
    else if (unitType >= 60 && unitType < 80)
        baseIcon = isSpecial ? 94 : 33;
    else if (unitType >= 80 && unitType < 100)
        baseIcon = isSpecial ? 104 : 43;
    else if (unitType >= 100 && unitType < 119)
        baseIcon = isSpecial ? 114 : 53;
    else if (unitType <= 181) {
        u16 iconIndex = 65535;
        switch (unitType) {
        case 129:
            iconIndex = 125;
            break;
        case 130:
            iconIndex = 126;
            break;
        case 131:
            iconIndex = 127;
            break;
        case 132:
            iconIndex = 128;
            break;
        case 133:
            iconIndex = 129;
            break;
        case 134:
            iconIndex = 130;
            break;
        case 135:
            iconIndex = 131;
            break;
        case 136:
            iconIndex = 132;
            break;
        case 145:
            iconIndex = 133;
            break;
        case 146:
            iconIndex = 134;
            break;
        case 147:
            iconIndex = 135;
            break;
        case 148:
            iconIndex = 136;
            break;
        case 149:
            iconIndex = 137;
            break;
        case 150:
            iconIndex = 138;
            break;
        case 151:
            iconIndex = 139;
            break;
        case 152:
            iconIndex = 140;
            break;
        case 153:
            iconIndex = 141;
            break;
        case 155:
            iconIndex = 142;
            break;
        case 161:
            iconIndex = 143;
            break;
        case 162:
            iconIndex = 144;
            break;
        case 163:
            iconIndex = 145;
            break;
        case 164:
            iconIndex = 146;
            break;
        case 165:
            iconIndex = 150;
            break;
        case 166:
            iconIndex = 148;
            break;
        case 167:
            iconIndex = 149;
            break;
        case 168:
            iconIndex = 150;
            break;
        case 172:
            iconIndex = 151;
            break;
        case 175:
            iconIndex = 152;
            break;
        case 176:
            iconIndex = 153;
            break;
        case 177:
            iconIndex = 154;
            break;
        case 178:
            iconIndex = 155;
            break;
        case 179:
            iconIndex = 156;
            break;
        case 180:
            iconIndex = 157;
            break;
        case 181:
            iconIndex = 158;
            break;
        default:
            break;
        }
        return iconIndex;
    }
    {
        u32 paletteGroup = Hud_GetUnitPaletteIndex(owner, unitType);
        paletteOffset = 0;
        switch (paletteGroup) {
        case 0:
            paletteOffset = 0;
            break;
        case 1:
            paletteOffset = 1;
            break;
        case 2:
            paletteOffset = 2;
            break;
        case 3:
            paletteOffset = 3;
            break;
        case 4:
            paletteOffset = 4;
            break;
        case 5:
            paletteOffset = 5;
            break;
        case 6:
            paletteOffset = 6;
            break;
        case 7:
            paletteOffset = 7;
            break;
        case 8:
            paletteOffset = 8;
            break;
        case 9:
            paletteOffset = 9;
            break;
        case 10:
            paletteOffset = 0;
            break;
        case 11:
            paletteOffset = 1;
            break;
        case 12:
            paletteOffset = 2;
            break;
        case 13:
            paletteOffset = 3;
            break;
        case 14:
            paletteOffset = 4;
            break;
        case 15:
            paletteOffset = 5;
            break;
        case 16:
            paletteOffset = 6;
            break;
        case 17:
            paletteOffset = 7;
            break;
        case 18:
            paletteOffset = 8;
            break;
        case 19:
            paletteOffset = 9;
            break;
        }
    }
    return baseIcon + paletteOffset;
}

/* Maps a unit/type id (1-34) to the primary HUD icon index; unknown ids yield 65535.
 * NOTE (same execution): Hud_GetUnitIconByIdAlt runs this same switch with a different table. */
s32 Hud_GetUnitIconById(s32 hud, s32 unitId) {
    s32 iconIndex = 65535;
    switch ((u32)unitId) {
    case 1:
        iconIndex = 201;
        break;
    case 2:
        iconIndex = 202;
        break;
    case 3:
        iconIndex = 200;
        break;
    case 4:
        iconIndex = 189;
        break;
    case 5:
        iconIndex = 188;
        break;
    case 6:
        iconIndex = 187;
        break;
    case 7:
        iconIndex = 186;
        break;
    case 8:
        iconIndex = 185;
        break;
    case 9:
        iconIndex = 184;
        break;
    case 10:
        iconIndex = 199;
        break;
    case 11:
        iconIndex = 193;
        break;
    case 12:
        iconIndex = 205;
        break;
    case 13:
        iconIndex = 194;
        break;
    case 14:
        iconIndex = 197;
        break;
    case 15:
        iconIndex = 206;
        break;
    case 16:
        iconIndex = 214;
        break;
    case 17:
        iconIndex = 208;
        break;
    case 18:
        iconIndex = 211;
        break;
    case 19:
        iconIndex = 190;
        break;
    case 20:
        iconIndex = 209;
        break;
    case 21:
        iconIndex = 192;
        break;
    case 23:
        iconIndex = 183;
        break;
    case 25:
        iconIndex = 182;
        break;
    case 26:
        iconIndex = 213;
        break;
    case 27:
        iconIndex = 195;
        break;
    case 28:
        iconIndex = 212;
        break;
    case 29:
        iconIndex = 196;
        break;
    case 30:
        iconIndex = 215;
        break;
    case 31:
        iconIndex = 191;
        break;
    case 32:
        iconIndex = 203;
        break;
    case 33:
        iconIndex = 207;
        break;
    case 34:
        iconIndex = 198;
        break;
    default:
        break;
    }
    return iconIndex;
}

/* Alternate unit-id to HUD icon-index table: maps type ids 1-34 to an index in
 * the secondary icon set, returning HUD_ICON_NONE when the id is unknown. NOTE
 * (same execution): Hud_GetUnitIconById is the same switch with the primary
 * icon table; both are used by Hud_BuildUnitIconList. The HUD context argument
 * is unused because the mapping is a fixed table. */
s32 Hud_GetUnitIconByIdAlt(u32 owner, u32 unitId) {
    s32 iconIndex = HUD_ICON_NONE;

    switch (unitId) {
    case 1:
        iconIndex = 184;
        break;
    case 2:
        iconIndex = 185;
        break;
    case 3:
        iconIndex = 183;
        break;
    case 4:
        iconIndex = 172;
        break;
    case 5:
        iconIndex = 171;
        break;
    case 6:
        iconIndex = 170;
        break;
    case 7:
        iconIndex = 169;
        break;
    case 8:
        iconIndex = 168;
        break;
    case 9:
        iconIndex = 167;
        break;
    case 10:
        iconIndex = 182;
        break;
    case 11:
        iconIndex = 176;
        break;
    case 12:
        iconIndex = 188;
        break;
    case 13:
        iconIndex = 177;
        break;
    case 14:
        iconIndex = 180;
        break;
    case 15:
        iconIndex = 189;
        break;
    case 16:
        iconIndex = 197;
        break;
    case 17:
        iconIndex = 191;
        break;
    case 18:
        iconIndex = 194;
        break;
    case 19:
        iconIndex = 173;
        break;
    case 20:
        iconIndex = 192;
        break;
    case 21:
        iconIndex = 175;
        break;
    case 23:
        iconIndex = 166;
        break;
    case 25:
        iconIndex = 165;
        break;
    case 26:
        iconIndex = 196;
        break;
    case 27:
        iconIndex = 178;
        break;
    case 28:
        iconIndex = 195;
        break;
    case 29:
        iconIndex = 179;
        break;
    case 30:
        iconIndex = 198;
        break;
    case 31:
        iconIndex = 174;
        break;
    case 32:
        iconIndex = 186;
        break;
    case 33:
        iconIndex = 190;
        break;
    case 34:
        iconIndex = 181;
        break;
    default:
        break;
    }

    return iconIndex;
}

/* Updates the HUD area-prompt graphic from the unit type of the entity under the
 * query position, but only when that entity exists and passes the camera-area
 * test: types 441-458 select mode 2, 459-548 select mode 1, anything else 0.
 * NOTE (same execution): no byte-for-byte twin is known; the closest look-alike
 * (world_view_entity_group_allowed) uses a different type table and guard. */
void Hud_UpdateIcon(M2C_UNK hud, s32 pos, ...) {
    void *get_selectable_unit_at_query_pos(void *);
    M2C_UNK Hud_SetGraphic(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 Hud_TestArea(M2C_UNK, M2C_UNK);
    void *entity;
    s32 promptValue;
    entity = get_selectable_unit_at_query_pos(&pos);
    if (entity && Hud_TestArea(hud, (s32)entity)) {
        switch (M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, 224), void **, 4), u16 *, 4)) {
        case 441:
        case 442:
        case 443:
        case 444:
        case 445:
        case 446:
        case 447:
        case 448:
        case 449:
        case 450:
        case 451:
        case 452:
        case 453:
        case 454:
        case 455:
        case 456:
        case 457:
        case 458:
            promptValue = 2;
            break;
        case 459:
        case 460:
        case 461:
        case 462:
        case 463:
        case 464:
        case 465:
        case 466:
        case 467:
        case 468:
        case 469:
        case 470:
        case 471:
        case 472:
        case 473:
        case 474:
        case 475:
        case 476:
        case 477:
        case 478:
        case 479:
        case 480:
        case 481:
        case 482:
        case 483:
        case 484:
        case 485:
        case 486:
        case 487:
        case 488:
        case 489:
        case 490:
        case 491:
        case 492:
        case 493:
        case 494:
        case 495:
        case 496:
        case 497:
        case 498:
        case 499:
        case 500:
        case 501:
        case 502:
        case 503:
        case 504:
        case 505:
        case 506:
        case 507:
        case 508:
        case 509:
        case 510:
        case 511:
        case 512:
        case 513:
        case 514:
        case 515:
        case 516:
        case 517:
        case 518:
        case 519:
        case 520:
        case 521:
        case 522:
        case 523:
        case 524:
        case 525:
        case 526:
        case 527:
        case 528:
        case 529:
        case 530:
        case 531:
        case 532:
        case 533:
        case 534:
        case 535:
        case 536:
        case 537:
        case 538:
        case 539:
        case 540:
        case 541:
        case 542:
        case 543:
        case 544:
        case 545:
        case 546:
        case 547:
        case 548:
            promptValue = 1;
            break;
        default:
            promptValue = 0;
            break;
        }
        Hud_SetGraphic(hud, HUD_SLOT_PROMPT_ICON, promptValue, 0);
    }
}

/* Sets the HUD area-prompt icon at the queried board position from a unit type id:
 * resolves the entity there, passes the camera-area test, maps the type through
 * Hud_GetUnitIconById and requests the icon with a normalised 0/1 enabled flag.
 * NOTE (same execution): no byte-for-byte twin is known; the closest look-alike,
 * the sibling setter (Hud_SetIconByType), takes the icon from the entity itself instead
 * of looking it up by type id. */
void Hud_SetIconById(M2C_UNK hud, M2C_UNK pos, M2C_UNK unitType, s32 enabledFlag, ...) {
    M2C_UNK get_entity_at_queried_pos(M2C_UNK *);
    M2C_UNK Hud_SetGraphic(M2C_UNK, s32, M2C_UNK, M2C_UNK);
    s32 Hud_GetUnitIconById(M2C_UNK, M2C_UNK);
    s32 Hud_TestArea(M2C_UNK, M2C_UNK);
    M2C_UNK entity;
    M2C_UNK enabled;

    entity = get_entity_at_queried_pos(&pos);
    if (entity == 0)
        return;
    if (Hud_TestArea(hud, entity) == 0)
        return;
    entity = Hud_GetUnitIconById(hud, unitType);
    enabled = 0;
    if (enabledFlag != 0)
        enabled = 1;
    Hud_SetGraphic(hud, entity, enabled, 0);
}

/* Sets the HUD icon for the entity at queryPos: resolves it, requires it to pass
 * the camera-area test, maps its unit info to an icon with Hud_GetUnitIcon and
 * writes that icon/value pair through Hud_SetGraphic. NOTE (same execution):
 * Hud_SetIconById shares the resolve/area-test/write skeleton but looks the icon
 * up by type id and normalises an enable flag; no byte-identical twin is known. */
void Hud_SetIconByType(M2C_UNK hud, M2C_UNK queryPos, u32 iconValue, ...) {
    M2C_UNK get_entity_at_queried_pos(M2C_UNK *);
    M2C_UNK Hud_SetGraphic(M2C_UNK, s32, M2C_UNK, M2C_UNK);
    u16 Hud_GetUnitIcon(M2C_UNK, void *);
    s32 Hud_TestArea(M2C_UNK, M2C_UNK);
    M2C_UNK entity;

    entity = get_entity_at_queried_pos(&queryPos);
    if (entity == 0)
        return;
    if (Hud_TestArea(hud, entity) == 0)
        return;
    Hud_SetGraphic(hud, Hud_GetUnitIcon(hud, M2C_FIELD(entity, s32 *, SIM_ENT_UNIT_INFO)), (u8)iconValue, 0);
}

/* Map a UI screen's effect-state id to its HUD effect graphic value and start playback
 * in HUD_SLOT_EFFECT; unrecognised ids keep the default value 1. The case table is
 * kept exactly as in the original build. NOTE (same execution): no byte-identical
 * twin; hud_set_effect_state_for_event uses the same switch-then-write skeleton but a
 * different id-to-value table and writes HUD_SLOT_EVENT. */
void hud_set_effect_state_for_ui_state(M2C_UNK hud, u32 uiState) {
    M2C_UNK Hud_SetGraphic(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK effectValue = 1;
    switch (uiState) {
    case 0:
        effectValue = 0;
        break;
    case 1:
        effectValue = 1;
        break;
    case 2:
        effectValue = 5;
        break;
    case 3:
        effectValue = 6;
        break;
    case 4:
        effectValue = 7;
        break;
    case 6:
        effectValue = 10;
        break;
    case 7:
        effectValue = 11;
        break;
    case 8:
        effectValue = 14;
        break;
    case 9:
        effectValue = 12;
        break;
    case 13:
        effectValue = 13;
        break;
    case 14:
        effectValue = 16;
        break;
    default:
        break;
    }
    Hud_SetGraphic(hud, HUD_SLOT_EFFECT, effectValue, 0);
}

/* Maps a gameplay event id to a HUD graphic value and writes it to HUD_SLOT_EVENT
 * through Hud_SetGraphic; unrecognised ids keep the default value of 1.
 * NOTE (same execution): no byte-identical twin. The sibling
 * hud_set_effect_state_for_ui_state shares the same switch-then-write skeleton
 * but uses a different id-to-value table and writes HUD_SLOT_EFFECT instead. */
void hud_set_effect_state_for_event(M2C_UNK hud, u32 eventId) {
    M2C_UNK Hud_SetGraphic(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK eventValue = 1;
    switch (eventId) {
    case 8:
        eventValue = 18;
        break;
    case 9:
        eventValue = 19;
        break;
    case 11:
        eventValue = 16;
        break;
    case 12:
        eventValue = 17;
        break;
    case 15:
        eventValue = 11;
        break;
    case 16:
        eventValue = 13;
        break;
    case 18:
        eventValue = 15;
        break;
    case 19:
        eventValue = 20;
        break;
    case 20:
        eventValue = 21;
        break;
    case 21:
        eventValue = 22;
        break;
    case 22:
        eventValue = 23;
        break;
    case 0:
    default:
        break;
    }
    Hud_SetGraphic(hud, HUD_SLOT_EVENT, eventValue, 0);
}

/* Rebuilds the HUD context's cached camera-area rectangle when the camera board tile changes,
 * then tests whether entity's SIM_ENT_POS_A tile lies inside it. The cache keeps the min X/Y at
 * +24/+25, max X/Y at +32/+33, the camera tile it was built for at +40/+41 and a valid flag at +44.
 * No byte-for-byte twin is known. */
s32 Hud_TestArea(M2C_UNK hud, M2C_UNK entity) {
    M2C_UNK field_origin_to_byte_board_pos(M2C_UNK *, s32);
    s32 entity_in_board_rect(M2C_UNK, u8, u8, u8, s32);
    s32 floor_get_width(s32);
    s32 floor_get_height(s32);
    extern s32 gp_field_state, g_current_floor;
    u8 camera_pos[8];
    u8 minX, minY, yBound, xBound, clampedMinX, clampedMinY;
    if (entity == 0)
        return 0;
    yBound = floor_get_width(g_current_floor) - 1;
    xBound = floor_get_height(g_current_floor) - 1;
    field_origin_to_byte_board_pos((M2C_UNK *)camera_pos, gp_field_state);
    if (M2C_FIELD(hud, u8 *, HUD_AREA_VALID) && (camera_pos[4] != M2C_FIELD(hud, u8 *, HUD_AREA_CAM_X) || camera_pos[5] != M2C_FIELD(hud, u8 *, HUD_AREA_CAM_Y)))
        M2C_FIELD(hud, u8 *, HUD_AREA_VALID) = 0;
    if (!M2C_FIELD(hud, u8 *, HUD_AREA_VALID)) {
        M2C_FIELD(hud, u8 *, HUD_AREA_CAM_X) = camera_pos[4];
        M2C_FIELD(hud, u8 *, HUD_AREA_CAM_Y) = camera_pos[5];
        M2C_FIELD(hud, u8 *, HUD_AREA_MIN_X) = camera_pos[4];
        M2C_FIELD(hud, u8 *, HUD_AREA_MIN_Y) = camera_pos[5];
        M2C_FIELD(hud, u8 *, HUD_AREA_MAX_X) = M2C_FIELD(hud, u8 *, HUD_AREA_MIN_X);
        M2C_FIELD(hud, u8 *, HUD_AREA_MAX_Y) = M2C_FIELD(hud, u8 *, HUD_AREA_MIN_Y);
        minX = M2C_FIELD(hud, u8 *, HUD_AREA_MIN_X);
        clampedMinX = minX >= HUD_AREA_MARGIN ? minX - HUD_AREA_MARGIN : 0;
        M2C_FIELD(hud, u8 *, HUD_AREA_MIN_X) = clampedMinX;
        minY = M2C_FIELD(hud, u8 *, HUD_AREA_MIN_Y);
        clampedMinY = minY >= HUD_AREA_MARGIN ? minY - HUD_AREA_MARGIN : 0;
        M2C_FIELD(hud, u8 *, HUD_AREA_MIN_Y) = clampedMinY;
        M2C_FIELD(hud, u8 *, HUD_AREA_MAX_X) += HUD_AREA_SPAN_X;
        M2C_FIELD(hud, u8 *, HUD_AREA_MAX_Y) += HUD_AREA_SPAN_Y;
        if (M2C_FIELD(hud, u8 *, HUD_AREA_MAX_X) > xBound)
            M2C_FIELD(hud, u8 *, HUD_AREA_MAX_X) = xBound;
        if (M2C_FIELD(hud, u8 *, HUD_AREA_MAX_Y) > yBound)
            M2C_FIELD(hud, u8 *, HUD_AREA_MAX_Y) = yBound;
        M2C_FIELD(hud, u8 *, HUD_AREA_VALID) = 1;
    }
    return entity_in_board_rect(entity, M2C_FIELD(hud, u8 *, HUD_AREA_MIN_X), M2C_FIELD(hud, u8 *, HUD_AREA_MIN_Y), M2C_FIELD(hud, u8 *, HUD_AREA_MAX_X),
                         M2C_FIELD(hud, u8 *, HUD_AREA_MAX_Y));
}

/* Likely name: Hud_InitTables. Allocates the HUD resource, then for each of 12
 * byte tables in data_021280xx copies it into a local raw buffer, converts it
 * into a text object with array_u8_init_from_buffer, and registers that object with
 * func_020edfc8. The 12 entries are all processed identically. */
void func_020894a4(void) {
    s32 effect_alloc(s32, M2C_UNK *, M2C_UNK);
    M2C_UNK hud_icon_load_session_begin();
    M2C_UNK array_u8_init_from_buffer(M2C_UNK *, u8 *, M2C_UNK, M2C_UNK);
    M2C_UNK func_020edfc8(M2C_UNK *, M2C_UNK *);
    M2C_UNK byte_vector_dtor(M2C_UNK *);
    M2C_UNK hud_sound_system_init();
    s32 hud_sound_manager_build(s32, s32);
    extern u8 data_02128020;
    extern u8 data_02128031;
    extern u8 data_02128043;
    extern u8 data_02128055;
    extern u8 data_02128067;
    extern u8 data_0212807c;
    extern u8 data_02128092;
    extern u8 data_021280a8;
    extern u8 data_021280bf;
    extern u8 data_021280d7;
    extern u8 data_021280f0;
    extern u8 data_0212810f;
    extern M2C_UNK g_hud_state;
    extern M2C_UNK data_0214b434;
    extern M2C_UNK g_hud_runtime;
    extern M2C_UNK g_hud_graphic_slot_pair;
    extern M2C_UNK g_hud_byte_tables_cleanup_node;
    extern M2C_UNK data_021554f4;
    extern M2C_UNK data_021555c0;
    extern M2C_UNK data_021555d8;
    extern M2C_UNK data_02155638;
    extern M2C_UNK data_02155650;
    extern M2C_UNK data_021556b0;
    extern M2C_UNK data_021556c8;
    extern M2C_UNK data_02155728;
    extern M2C_UNK data_02155740;
    extern M2C_UNK data_021557a0;
    extern M2C_UNK data_021557b8;
    extern M2C_UNK data_02155818;
    extern M2C_UNK data_02155830;
    u8 raw0[23];
    u8 raw1[18];
    u8 raw2[22];
    u8 raw3[17];
    u8 raw4[22];
    u8 raw5[31];
    u8 raw6[25];
    u8 raw7[21];
    u8 raw8[18];
    u8 raw9[24];
    u8 raw10[18];
    u8 raw11[32];
    u8 obj0[24];
    u8 obj1[24];
    u8 obj2[24];
    u8 obj3[24];
    u8 obj4[24];
    u8 obj5[24];
    u8 obj6[24];
    u8 obj7[24];
    u8 obj8[24];
    u8 obj9[24];
    u8 obj10[24];
    u8 obj11[24];
    s32 hudRes;
    u32 len0;
    u32 len9;
    u32 len10;
    u32 len11;
    u32 len1;
    u32 len2;
    u32 len3;
    u32 len4;
    u32 len5;
    u32 len6;
    u32 len7;

    u8 *dst8;
    u8 *dst0;
    u8 *dst9;
    u8 *dst10;
    u8 *dst11;
    u8 *dst1;
    u8 *dst2;
    u8 *dst3;
    u8 *dst4;
    u8 *dst5;
    u8 *dst6;
    u8 *dst7;
    u8 *src8;
    u32 len8;
    u8 *src0;
    u8 *src9;
    u8 *src10;
    u8 *src11;
    u8 *src1;
    u8 *src2;
    u8 *src3;
    u8 *src4;
    u8 *src5;
    u8 *src6;
    u8 *src7;
    u8 byte8;
    u8 byte9;
    u8 byte10;
    u8 byte11;
    u8 byte0;
    u8 byte1;
    u8 byte2;
    u8 byte3;
    u8 byte4;
    u8 byte5;
    u8 byte6;
    u8 byte7;

    hud_sound_system_init();
    hudRes = effect_alloc(686080, &data_0214b434, 134);
    M2C_FIELD(&g_hud_runtime, s32 *, 28) = hudRes;
    M2C_FIELD(&g_hud_runtime, s32 *, 36) = hud_sound_manager_build(hudRes, 686080);
    hud_icon_load_session_begin();
    M2C_FIELD(&g_hud_state, s32 *, 12) = 6;
    M2C_FIELD(&g_hud_state, s32 *, 8) = 5;
    M2C_FIELD(&g_hud_state, s32 *, 0) = 3;
    M2C_FIELD(&g_hud_runtime, s32 *, 16) = 0;
    M2C_FIELD(&g_hud_runtime, s32 *, 12) = 0;
    src0 = &data_021280a8;
    M2C_FIELD(&g_hud_byte_tables_cleanup_node, s8 *, 24) = 0;
    M2C_FIELD(&g_hud_byte_tables_cleanup_node, s8 *, 27) = 0;
    M2C_FIELD(&g_hud_byte_tables_cleanup_node, s8 *, 28) = 0;
    M2C_FIELD(&g_hud_byte_tables_cleanup_node, s8 *, 29) = 0;
    dst0 = raw0;
    M2C_FIELD(&data_021554f4, s8 *, 0) = 0;
    M2C_FIELD(&data_021554f4, s8 *, 1) = 0;
    M2C_FIELD(&data_021554f4, s8 *, 2) = 0;
    M2C_FIELD(&data_021554f4, s8 *, 5) = 0;
    M2C_FIELD(&data_021554f4, s8 *, 6) = 0;
    M2C_FIELD(&data_021554f4, s8 *, 7) = 0;
    M2C_FIELD(&data_021554f4, s8 *, 10) = 0;
    M2C_FIELD(&data_021554f4, s8 *, 11) = 0;
    M2C_FIELD(&data_021554f4, s8 *, 12) = 0;
    M2C_FIELD(&data_021554f4, s8 *, 15) = 0;
    M2C_FIELD(&data_021554f4, s8 *, 16) = 0;
    M2C_FIELD(&data_021554f4, s8 *, 17) = 0;
    M2C_FIELD(&data_021554f4, s8 *, 20) = 0;
    M2C_FIELD(&data_021554f4, s8 *, 21) = 0;
    len0 = 23;
    do {
        byte0 = *src0;
        src0 += 1;
        *dst0 = byte0;
        dst0 += 1;
        len0 -= 1;
    } while (len0 != 0);
    src1 = &data_02128031;
    dst1 = raw1;
    len1 = 18;
    do {
        byte1 = *src1;
        src1 += 1;
        *dst1 = byte1;
        dst1 += 1;
        len1 -= 1;
    } while (len1 != 0);
    src2 = &data_0212807c;
    dst2 = raw2;
    len2 = 22;
    do {
        byte2 = *src2;
        src2 += 1;
        *dst2 = byte2;
        dst2 += 1;
        len2 -= 1;
    } while (len2 != 0);
    src3 = &data_02128020;
    dst3 = raw3;
    len3 = 17;
    do {
        byte3 = *src3;
        src3 += 1;
        *dst3 = byte3;
        dst3 += 1;
        len3 -= 1;
    } while (len3 != 0);
    M2C_FIELD(&g_hud_byte_tables_cleanup_node, s8 *, 25) = 10;
    M2C_FIELD(&g_hud_byte_tables_cleanup_node, s8 *, 26) = 7;
    M2C_FIELD(&g_hud_byte_tables_cleanup_node, s8 *, 30) = 12;
    M2C_FIELD(&g_hud_byte_tables_cleanup_node, s8 *, 31) = 7;
    src4 = &data_02128092;
    dst4 = raw4;
    len4 = 22;
    do {
        byte4 = *src4;
        src4 += 1;
        *dst4 = byte4;
        dst4 += 1;
        len4 -= 1;
    } while (len4 != 0);
    src5 = &data_021280f0;
    dst5 = raw5;
    len5 = 31;
    do {
        byte5 = *src5;
        src5 += 1;
        *dst5 = byte5;
        dst5 += 1;
        len5 -= 1;
    } while (len5 != 0);
    src6 = &data_021280d7;
    dst6 = raw6;
    len6 = 25;
    do {
        byte6 = *src6;
        src6 += 1;
        *dst6 = byte6;
        dst6 += 1;
        len6 -= 1;
    } while (len6 != 0);
    src7 = &data_02128067;
    dst7 = raw7;
    len7 = 21;
    do {
        byte7 = *src7;
        src7 += 1;
        *dst7 = byte7;
        dst7 += 1;
        len7 -= 1;
    } while (len7 != 0);
    M2C_FIELD(&data_021554f4, s8 *, 3) = 12;
    len8 = 18;
    M2C_FIELD(&data_021554f4, s8 *, 4) = len8;
    M2C_FIELD(&data_021554f4, s8 *, 8) = 9;
    M2C_FIELD(&data_021554f4, s8 *, 9) = 8;
    src8 = &data_02128055;
    dst8 = raw8;
    do {
        byte8 = *src8;
        src8 += 1;
        *dst8 = byte8;
        dst8 += 1;
        len8 -= 1;
    } while (len8 != 0);
    src9 = &data_021280bf;
    dst9 = raw9;
    len9 = 24;
    do {
        byte9 = *src9;
        src9 += 1;
        *dst9 = byte9;
        dst9 += 1;
        len9 -= 1;
    } while (len9 != 0);
    src10 = &data_02128043;
    dst10 = raw10;
    len10 = 18;
    do {
        byte10 = *src10;
        src10 += 1;
        *dst10 = byte10;
        dst10 += 1;
        len10 -= 1;
    } while (len10 != 0);
    src11 = &data_0212810f;
    dst11 = raw11;
    len11 = 32;
    do {
        byte11 = *src11;
        src11 += 1;
        *dst11 = byte11;
        dst11 += 1;
        len11 -= 1;
    } while (len11 != 0);
    M2C_FIELD(&data_021554f4, s8 *, 13) = 12;
    M2C_FIELD(&data_021554f4, s8 *, 14) = 12;
    M2C_FIELD(&data_021554f4, s8 *, 18) = 11;
    M2C_FIELD(&data_021554f4, s8 *, 19) = 21;
    array_u8_init_from_buffer(obj0, raw0, 23, 1);
    array_u8_init_from_buffer(obj1, raw1, 18, 1);
    array_u8_init_from_buffer(obj2, raw2, 22, 1);
    array_u8_init_from_buffer(obj3, raw3, 17, 1);
    func_020edfc8(&data_021555c0, obj0);
    func_020edfc8(&data_021555d8, obj1);
    func_020edfc8(&data_02155638, obj2);
    func_020edfc8(&data_02155650, obj3);
    array_u8_init_from_buffer(obj4, raw4, 22, 1);
    array_u8_init_from_buffer(obj5, raw5, 31, 1);
    array_u8_init_from_buffer(obj6, raw6, 25, 1);
    array_u8_init_from_buffer(obj7, raw7, 21, 1);
    func_020edfc8(&data_021556b0, obj4);
    func_020edfc8(&data_021556c8, obj5);
    func_020edfc8(&data_02155728, obj6);
    func_020edfc8(&data_02155740, obj7);
    array_u8_init_from_buffer(obj8, raw8, 18, 1);
    array_u8_init_from_buffer(obj9, raw9, 24, 1);
    array_u8_init_from_buffer(obj10, raw10, 18, 1);
    array_u8_init_from_buffer(obj11, raw11, 32, 1);
    func_020edfc8(&data_021557a0, obj8);
    func_020edfc8(&data_021557b8, obj9);
    func_020edfc8(&data_02155818, obj10);
    func_020edfc8(&data_02155830, obj11);
    M2C_FIELD(&g_hud_runtime, s32 *, 20) = 0;
    M2C_FIELD(&g_hud_runtime, s32 *, 32) = 0;
    M2C_FIELD(&g_hud_runtime, M2C_UNK **, 4) = &g_hud_graphic_slot_pair;
    byte_vector_dtor(obj11);
    byte_vector_dtor(obj10);
    byte_vector_dtor(obj9);
    byte_vector_dtor(obj8);
    byte_vector_dtor(obj7);
    byte_vector_dtor(obj6);
    byte_vector_dtor(obj5);
    byte_vector_dtor(obj4);
    byte_vector_dtor(obj3);
    byte_vector_dtor(obj2);
    byte_vector_dtor(obj1);
    byte_vector_dtor(obj0);
}

/* Per-frame HUD update: on the graphic-playback screen, switch to the other graphic slot
   when the current one has finished, or re-select the graphic when an unaccepted one is
   past halfway; then flush the frame and clear the 217x20 icon dirty-flag grid.
   NOTE (same execution): hud_switch_graphic_slot repeats the same elapsed-vs-duration
   check on the same slot pair, and hud_icon_sound_request indexes the same flag grid. */
void hud_update(void) {
    void hud_refresh(void);
    void hud_switch_graphic_slot(void);
    void hud_flush_frame(void);
    u32 hud_graphic_current_ms(void *);
    s32 hud_graphic_duration_ms(void *);
    u32 u32_divmod(s32, s32);
    extern s32 g_hud_state;
    extern M2C_UNK g_hud_runtime;
    extern M2C_UNK g_hud_graphic_slot_pair;
    extern M2C_UNK g_hud_icon_dirty_flags;
    u32 elapsedMs;
    s32 durationMs;
    s32 iconGroup;
    s32 flagIndex;
    u8 *flags;

    if (g_hud_state == HUD_SCREEN_GRAPHIC) {
        elapsedMs = hud_graphic_current_ms((u8 *)&g_hud_graphic_slot_pair + (M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_CURRENT_SLOT) * 4));
        durationMs = hud_graphic_duration_ms((u8 *)&g_hud_graphic_slot_pair + (M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_CURRENT_SLOT) * 4));
        if (((elapsedMs == 0) || (elapsedMs == (u32)durationMs)) && (M2C_FIELD(&g_hud_runtime, u8 *, HUD_RUNTIME_RESULT) != 0)) {
            hud_switch_graphic_slot();
        } else if ((M2C_FIELD(&g_hud_runtime, u8 *, HUD_RUNTIME_RESULT) == 0) && (elapsedMs > u32_divmod(50 * durationMs, 100))) {
            hud_refresh();
        }
    }
    hud_flush_frame();
    iconGroup = 0;
    flags = (u8 *)&g_hud_icon_dirty_flags;
    do {
        flagIndex = 0;
        do {
            flags[flagIndex] = 0;
            flagIndex++;
        } while (flagIndex < HUD_ICON_FLAG_COLS);
        iconGroup++;
        flags += HUD_ICON_FLAG_COLS;
    } while (iconGroup < HUD_ICON_FLAG_ROWS);
}

/* Clamp the HUD numeric readout to 127, store it in g_hud_state at HUD_STATE_VALUE,
 * and forward it to the sound system through the tail-call thunk.
 * NOTE (same execution): hud_set_channel_value and hud_set_slot_value use the same
 * clamp-and-store shape but write other HUD state fields and call different helpers. */
void hud_set_value(s32 value) {
    M2C_UNK hud_set_value_thunk();
    extern M2C_UNK g_hud_state;
    s32 clamped;
    clamped = value;
    if (clamped > HUD_STATE_MAX_VALUE) {
        clamped = HUD_STATE_MAX_VALUE;
    }
    M2C_FIELD(&g_hud_state, s32 *, HUD_STATE_VALUE) = clamped;
    hud_set_value_thunk();
}

/* Clamps the value to 127, stores it as the HUD slot value (g_hud_state+20) and applies it to both HUD graphic slots. NOTE (same execution): no byte-identical twin is known; hud_set_channel_value shares the clamp-and-apply-to-both pattern but writes the channel value and calls a different helper. */
void hud_set_slot_value(s32 value) {
    M2C_UNK hud_graphic_set_volume_index_b(M2C_UNK *, s32);
    extern M2C_UNK g_hud_state;
    extern M2C_UNK g_hud_graphic_slot_pair;
    s32 clamped;
    s32 slotIndex;
    u8 *slot;
    clamped = value;
    if (clamped > 127)
        clamped = 127;
    slot = (u8 *)&g_hud_graphic_slot_pair;
    M2C_FIELD(&g_hud_state, s32 *, HUD_STATE_SLOT_VALUE) = clamped;
    slotIndex = 0;
    do {
        hud_graphic_set_volume_index_b((M2C_UNK *)slot, M2C_FIELD(&g_hud_state, s32 *, HUD_STATE_SLOT_VALUE));
        slotIndex += 1;
        slot += 4;
    } while (slotIndex < HUD_GRAPHIC_SLOT_PAIR_COUNT);
}

/* Clamp the HUD channel to 127, store it in the global HUD state, and write it into
 * both HUD sound slots. NOTE (same execution): hud_set_slot_value uses the same
 * clamp-and-apply-to-both-slots shape with a different state field and helper;
 * hud_set_value (Hud_SetValue) shares just the clamp and state store. */
void hud_set_channel_value(s32 channel) {
    void hud_sound_slot_set_channel(s32, s32);
    extern M2C_UNK g_hud_state;
    s32 clampedChannel = channel;
    if (clampedChannel > HUD_STATE_MAX_VALUE) {
        clampedChannel = HUD_STATE_MAX_VALUE;
    }
    M2C_FIELD(&g_hud_state, s32 *, HUD_STATE_CHANNEL) = clampedChannel;
    hud_sound_slot_set_channel(0, clampedChannel);
    hud_sound_slot_set_channel(1, M2C_FIELD(&g_hud_state, s32 *, HUD_STATE_CHANNEL));
}

/* Set the HUD resource mode: only when the mode changes, store it in g_hud_state+12
 * and clear the cached graphic selection, base id and extra playback counter.
 * NOTE (same execution): hud_set_index uses the same write-only-on-change HUD state
 * update and clears the same HUD_RUNTIME_BASE_ID / HUD_RUNTIME_EXTRA fields. */
void Hud_SetMode(s32 mode) {
    extern M2C_UNK g_hud_state;
    extern M2C_UNK g_hud_runtime;

    if (mode != M2C_FIELD(&g_hud_state, s32 *, HUD_STATE_MODE)) {
        M2C_FIELD(&g_hud_state, s32 *, HUD_STATE_MODE) = mode;
        M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_SELECTED) = 0;
        M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_BASE_ID) = 0;
        M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_EXTRA) = 0;
    }
}

/* Hud_SetIndex: when the icon index changes, store it, refresh the HUD graphic
 * resource selection (and toggle the matching per-index active flag) if the cached
 * selection is stale, then clear the cached base id and playback counter.
 * NOTE (same execution): no byte-identical twin; hud_set_mode clears the same two
 * HUD_RUNTIME fields but writes the mode and performs no resource-table lookup. */
void hud_set_index(s32 index) {
    extern M2C_UNK g_hud_state, g_hud_runtime, g_hud_resource_by_mode_index, g_hud_index_active_flags;
    u32 selected, enabled;
    s32 slot;
    if (index != M2C_FIELD(&g_hud_state, s32 *, HUD_STATE_INDEX)) {
        M2C_FIELD(&g_hud_state, s32 *, HUD_STATE_INDEX) = index;
        if (M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_SELECTED) != 0 ||
            M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_SELECTED) != ((u8(*)[5]) & g_hud_resource_by_mode_index)[M2C_FIELD(&g_hud_state, s32 *, HUD_STATE_MODE)][index]) {
            slot = M2C_FIELD(&g_hud_state, s32 *, HUD_STATE_INDEX);
            enabled = ((u8 *)&g_hud_index_active_flags)[slot];
            if (enabled != 0)
                selected = ((u8(*)[5]) & g_hud_resource_by_mode_index)[M2C_FIELD(&g_hud_state, s32 *, HUD_STATE_MODE)][slot];
            else
                selected = 0;
            M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_SELECTED) = selected;
            if (enabled == 0)
                selected = 1;
            else
                selected = 0;
            ((volatile u8 *)&g_hud_index_active_flags)[slot] = selected;
        }
        M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_BASE_ID) = 0;
        M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_EXTRA) = 0;
    }
}

#pragma thumb on
/* Refreshes the HUD: derives a graphic resource id from the mode/index state (or the cached
 * animated-HUD base id) and asks the playback helper to display it, recording whether it was
 * accepted. Same execution: no byte-identical twin of this routine is known. */
void hud_refresh(void) {
    s32 hud_anim_base_id(void);
    s32 func_02089c38(u32, s32);
    s32 hud_graphic_play(s32, s32, s32, s32, s32);
    extern M2C_UNK g_hud_state;
    extern M2C_UNK g_hud_runtime;
    s32 baseResourceId, resourceId, hudMode, hudIndex, extraCounter = 0;

    if (M2C_FIELD(&g_hud_state, s32 *, HUD_STATE_SCREEN) != 4 ||
        M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_EXTRA) == 0) {
        hudIndex = M2C_FIELD(&g_hud_state, volatile s32 *, HUD_STATE_INDEX);
        hudMode = M2C_FIELD(&g_hud_state, volatile u32 *, HUD_STATE_MODE);
        if (hudIndex == 0) {
            switch (hudMode) {
            case 0:
            case 1:
                resourceId = 1;
                break;
            case 2:
            case 3:
                resourceId = 2;
                break;
            case 4:
            case 5:
                resourceId = 3;
                break;
            default:
                resourceId = 0;
                break;
            }
        } else {
            baseResourceId = hud_anim_base_id();
            M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_BASE_ID) = baseResourceId;
            resourceId = func_02089c38(M2C_FIELD(&g_hud_state, u32 *, HUD_STATE_MODE), M2C_FIELD(&g_hud_state, s32 *, HUD_STATE_INDEX));
            resourceId += baseResourceId;
        }
    } else {
        baseResourceId = M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_BASE_ID);
        extraCounter = M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_EXTRA);
        resourceId = func_02089c38(M2C_FIELD(&g_hud_state, u32 *, HUD_STATE_MODE), M2C_FIELD(&g_hud_state, s32 *, HUD_STATE_INDEX));
        resourceId += baseResourceId;
    }
    M2C_FIELD(&g_hud_runtime, s8 *, HUD_RUNTIME_RESULT) =
        hud_graphic_play(M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_SLOT_ARRAY), M2C_FIELD(&g_hud_runtime, s32 *, HUD_RUNTIME_SLOT), 0, resourceId, extraCounter) != 0;
}
#pragma thumb off

#pragma thumb off
