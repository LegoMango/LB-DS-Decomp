/* 18 functions from 0x02039EE8 to 0x0203ABC8 (main), found by ds-decomp. */
#include "common.h"
extern void *g_current_floor;

/*
 * Status-gauge visibility predicate for the gauge-drawing sweep: forces the
 * gauge on for repair-phase/selected units, hides it for build-capable units
 * whose current/max value has reached SIM_GAUGE_MIN_VALUE_PCT with both display
 * countdown timers expired, and otherwise keeps it while the active action's
 * vtable[3] predicate reports a blocking state or the unit still carries items.
 * NOTE (same execution): the build-capable category switch and the vtable[3]
 * query are shared with unit_action_state_allowed and the
 * sim_*_entity_command_slot_08 handlers; the value/percentage calculation is
 * also used by func_02034b44 and draw_unit_status_gauges.
 */
s32 unit_should_draw_status_gauge(void *unit) {
    s32 s32_divmod(s32, u16);
    s32 showGauge, actionBlocks, isBuildCapable;
    u8 category;
    void *action, *info;

    if (M2C_FIELD(unit, u8 *, SIM_ENT_REPAIR_PHASE_FLAG) != 0) return 1;
    info = M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL);
    category = M2C_FIELD(info, u8 *, SIM_ENT_UNIT_CATEGORY);
    switch (category) {
    case 7: case 8: case 9: case 10: case 11: case 12: case 13:
    case 14: case 15: case 16: case 17: case 18: case 19:
        isBuildCapable = 1; break;
    default: case 0: case 1: case 2: case 3: case 4: case 5: case 6:
        isBuildCapable = 0; break;
    }
    if (isBuildCapable != 0) {
        return ((s16) s32_divmod(M2C_FIELD(unit, u16 *, SIM_ENT_CUR_VALUE) * 100, M2C_FIELD(info, u16 *, SIM_ENT_MAX_VALUE)) >= SIM_GAUGE_MIN_VALUE_PCT) && (M2C_FIELD(unit, u8 *, SIM_ENT_STATUS_TIMER_A) == 0) && (M2C_FIELD(unit, u8 *, SIM_ENT_STATUS_TIMER_B) == 0) ? 0 : 1;
    }
    action = M2C_FIELD(unit, void **, SIM_ENT_ACTION);
    showGauge = 1;
    actionBlocks = 0;
    if (action != NULL) {
        s32 predicate = ((s32 (*)(void *)) (*(void ***) action)[ACTION_VT_QUERY / 4])(action);
        if (predicate != 0) {
            actionBlocks = showGauge;
        }
    }
    if (!actionBlocks && M2C_FIELD(unit, s32 *, SIM_ENT_ITEM_COUNT) <= 0) showGauge = 0;
    return showGauge;
}

s32 sim_assist_structure_entity_command_slot_03(void) {
    /* Vtable slot 03 (the "attacking"/activity query) of the assist-structure
     * (shop-menu) entity command: the shop menu never enters a combat state, so it
     * always reports 0. NOTE (same execution): byte-identical to
     * sim_assist_structure_entity_command_slot_02; the attack, combat and patrol
     * command slot_03 hooks replace this answer with a state/outcome test. */
    return 0;
}

/* Draw the overlays for every unit standing at a queried board position.
 * drawContext is the field-scene draw context and positions a position list; each
 * pass marks one position, resolves the entity there, checks a predicate and
 * draws.  The three passes run in order: the category icon (overlays for all
 * categories except 5/6/19), the HP/status gauges, and the direction/team marker
 * (categories 5 and 6).
 * NOTE (same execution): all three passes are this identical loop and differ only
 * in predicate and draw callback.  The two category predicates also share their
 * execution shape with unit_is_marker_category; the two draw thunks are simple jump stubs. */
void field_scene_draw_unit_overlays(void *drawContext, void *positions) {
 s32 pos_list_count(M2C_UNK); void *get_entity_at_queried_pos(s32);
 s32 unit_should_draw_icon_overlay(void); s32 unit_should_draw_status_gauge(void *); s32 unit_should_draw_direction_overlay(void);
 void draw_unit_icon_overlay(); void draw_unit_status_gauges(void *,void *); void draw_unit_direction_overlay(void *,void *);
 s32 index; void *unit;
 index=0;
 if(pos_list_count(positions)>0) do {
  pos_list_get_ref_at(positions,index); unit=((void *(*)(void))get_entity_at_queried_pos)();
  if(unit && unit_should_draw_icon_overlay()) ((void (*)(void *,void *))draw_unit_icon_overlay)(drawContext,unit);
  index++;
 } while(index<pos_list_count(positions));
 index=0;
 if(pos_list_count(positions)>0) do {
  pos_list_get_ref_at(positions,index); unit=((void *(*)(void))get_entity_at_queried_pos)();
  if(unit && unit_should_draw_status_gauge(unit)) draw_unit_status_gauges(drawContext,unit);
  index++;
 } while(index<pos_list_count(positions));
 index=0;
 if(pos_list_count(positions)>0) do {
  pos_list_get_ref_at(positions,index); unit=((void *(*)(void))get_entity_at_queried_pos)();
  if(unit && unit_should_draw_direction_overlay()) draw_unit_direction_overlay(drawContext,unit);
  index++;
 } while(index<pos_list_count(positions));
}

/* Draws the direction sprite of each entity found at a queried board position.
 * Each pass fetches the next 2-byte position ref from the list and leaves it in
 * r0, which the flag-1 entity query receives as its implicit argument; an entity
 * with a nonzero direction-sprite preset is then drawn.
 * NOTE (same execution): this queried-position loop is the same one used by
 * field_scene_draw_unit_overlays and the status-icon pass; those two also share
 * their select-query predicate. */
void field_scene_draw_direction_sprites(M2C_UNK drawContext, void *positions) {
    void *get_entity_at_query_pos_flag1();
    M2C_UNK draw_entity_direction_sprite(void *);
    s32 pos_list_count(M2C_UNK);
    M2C_UNK pos_list_ref_at(M2C_UNK, s32);
    s32 index;
    void *entity;

    index = 0;
    if (pos_list_count(positions) <= 0) {
        return;
    }
    do {
        pos_list_ref_at(positions, index);
        entity = get_entity_at_query_pos_flag1();
        if ((entity != NULL) && (M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_SPRITE_KIND) != 0)) {
            draw_entity_direction_sprite(entity);
        }
        index += 1;
    } while (index < pos_list_count(positions));
}

/* Draw a status icon over each selectable unit found at a queried board position.
 * drawContext is the field-scene draw context (unused here); positions is the queried
 * position list.  Each pass marks one position with pos_list_ref_at, leaving its ref
 * in r0 for the implicit query-pos argument, then draws the status icon of the
 * player-controlled unit standing there when it carries a query object.
 * NOTE (same execution): this queried-position walk is the same one used by
 * field_scene_draw_direction_sprites and by the three passes of
 * field_scene_draw_unit_overlays. */
void field_scene_draw_status_icons(M2C_UNK drawContext, void *positions) {
    void *get_selectable_unit_at_query_pos();
    void draw_unit_status_icon(void *);
    s32 pos_list_count(M2C_UNK);
    M2C_UNK pos_list_ref_at(M2C_UNK, s32);
    s32 index;
    u8 *unit;

    index = 0;
    if (pos_list_count(positions) <= 0) {
        return;
    }
    do {
        pos_list_ref_at(positions, index);
        unit = get_selectable_unit_at_query_pos();
        if ((unit != NULL) && (M2C_FIELD(unit, u8 *, SIM_ENT_QUERY_OBJ_FLAG) != 0)) {
            draw_unit_status_icon(unit);
        }
        index += 1;
    } while (index < pos_list_count(positions));
}

/* Tail-call stub: forward the field-scene draw context and the unit to the icon
 * sprite updater, which computes and submits the unit's category-icon sprite.
 * NOTE (same execution): this is a plain jump stub with no work of its own — it
 * has the same execution as calling update_unit_icon_sprite(drawContext, unit)
 * directly (and the same stub shape as the other overlay draw forwarding thunks). */
void draw_unit_icon_overlay(void *drawContext, void *unit) {
    void update_unit_icon_sprite(void *, void *);
    update_unit_icon_sprite(drawContext, unit);
}
