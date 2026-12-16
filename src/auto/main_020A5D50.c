/* 34 functions from 0x020A5138 to 0x020A6138 (main), found by ds-decomp. */
#include "common.h"

void user_map_trigger_register_event_listeners();
void user_map_trigger_release_listeners_thunk();
void *get_selected_unit(void *);
s16 func_020a592c(void *);

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on
#pragma scheduling off

#pragma thumb on

#pragma scheduling on

#pragma scheduling off

#pragma thumb on

#pragma thumb on

#pragma scheduling off

#pragma scheduling on

/* Resolves a u16 action value for an AI action item from the item's own fields.
 * Seeds *outValue with the default u16, then -- unless an active query/debug
 * override selects a different QUERY_STATE_TEAM_KEY -- builds a script effect
 * for the item's other team through create_unit_faction_command_effect_create and copies the effect's
 * resolved value at SCRIPT_EFFECT_VALUE into the result.
 * NOTE (same execution): the query-override gate and the effect-create/readback
 * tail are shared verbatim with func_020a5e2c; that sibling first collects the
 * team's units and uses the first as the selected unit, while this one reads the
 * unit/command straight out of the action item's fields. */
void func_020a5d50(u16 *outValue, void *actionItem) {
    void *create_unit_faction_command_effect_create(s32, void *, s32, void *, s32, s32, s32);
    s32 sim_team_get_id(s32);
    u16 *get_current_query_ref(void);
    s32 get_other_team_state(void *);
    void *get_query_state(void);
    M2C_UNK query_enqueue_pending_effect(void);
    u16 result;
    s32 queryKey;
    s32 otherTeam;
    s32 teamKey;
    void *effect;

    result = *get_current_query_ref();
    otherTeam = get_other_team_state(actionItem);
    if (otherTeam) {
        if (M2C_FIELD(get_query_state(), u8 *, QUERY_STATE_ACTIVE) != 0) {
            queryKey = M2C_FIELD(get_query_state(), s32 *, QUERY_STATE_TEAM_KEY);
            teamKey = sim_team_get_id(otherTeam);
            if (teamKey == queryKey) {
                goto call;
            }
        }
        if (M2C_FIELD(get_query_state(), u8 *, QUERY_STATE_ACTIVE) != 0) {
            goto done;
        }
    call:
        effect = create_unit_faction_command_effect_create(sim_team_get_id(otherTeam), actionItem, M2C_FIELD(actionItem, s32 *, 4),
                               (u8 *)actionItem + 8, 0, (s32)M2C_FIELD(actionItem, u8 *, 17),
                               (s32)M2C_FIELD(actionItem, u8 *, 16));
        query_enqueue_pending_effect();
        result = M2C_FIELD(effect, u16 *, SCRIPT_EFFECT_VALUE);
    }
done:
    *outValue = *(volatile u16 *)&result;
}
/* Initialises a user-map board-pos effect: copy the resolved query-param kind
 * byte into the effect's byte 0, then install a tagged ByteBoardPos at +4 with
 * the stream's (x, y) tile coordinates; returns the same effect. NOTE (same
 * execution): world_mark_effect_from_stream follows the same read/alloc/init
 * skeleton but differs in payload, size and tag, so it is not a byte-identical
 * twin. */
u8 *init_board_pos_effect(u8 *effect, u8 *kindByte, M2C_UNK x, M2C_UNK y) {
    M2C_UNK init_byte_board_pos(void *, M2C_UNK, M2C_UNK);
    *effect = *kindByte;
    init_byte_board_pos(effect + MAP_EVENT_BOARD_POS_EFFECT_POS, x, y);
    return effect;
}

#pragma thumb on
void map_event_board_pos_effect_from_stream(u8 **stream) {
    s32 effect_alloc(s32, void *, s32);
    M2C_UNK get_query_param_byte(void *, s32, u8);
    extern M2C_UNK g_map_event_effect_alloc_tag;
    extern s32 g_current_floor;
    u8 queryByte[4];
    void *effect;
    u8 x, y;

    /* Reads one [u8 x][u8 y][u8 param] board-pos effect entry from a user-map
     * event stream: resolves the param byte through the current floor's query
     * table, allocates a 12-byte effect whose byte 0 is that resolved value, and
     * initialises its board position (offset +4) to (x, y). NOTE (same
     * execution): world_mark_effect_from_stream uses the same
     * read-x/read-y/alloc/init-board-pos skeleton with a different payload and
     * effect size; no byte-identical twin is known. */
    x = *(*stream)++;
    y = *(*stream)++;
    get_query_param_byte(queryByte, g_current_floor, *(*stream)++);
    queryByte[1] = queryByte[0];
    effect = (void *)effect_alloc(MAP_EVENT_BOARD_POS_EFFECT_SIZE, &g_map_event_effect_alloc_tag, MAP_EVENT_BOARD_POS_EFFECT_TAG);
    if (effect != 0) {
        init_board_pos_effect(effect, queryByte + 1, x, y);
    }
}

#pragma thumb on
/* Intended name: resolve_team_first_unit_action_value.  Seed *outValue with the
 * default u16, resolve the action item's other-team state, collect that team's
 * category-19 units and, when there are any, use the first as the selected unit
 * of a script effect built by create_unit_faction_command_effect_create; the effect's resolved value becomes
 * the result.  An active query/debug override with a different team key suppresses
 * the effect, leaving the default value.
 * NOTE (same execution): the query-override gate and the effect-create/readback
 * tail are shared with func_020a5d50; the gfx_list_init /
 * team_collect_units_of_category / ptr_array_slot_00 collection tail also appears
 * in func_0208BF90.c. */
void func_020a5e2c(u16 *outValue, void *actionItem) {
    void *create_unit_faction_command_effect_create(s32, void *, s32, void *, s32, s32, s32);
    s32 sim_team_get_id(s32);
    s32 team_collect_units_of_category(s32, s32, void *);
    u16 *get_current_query_ref(void);
    s32 get_other_team_state(void *);
    void *get_query_state(void);
    M2C_UNK query_enqueue_pending_effect(void);
    M2C_UNK gfx_list_init(void *, void *, s32, s32);
    M2C_UNK ptr_array_slot_00(void *);
    extern M2C_UNK g_map_event_effect_alloc_tag;
    struct {
        u8 data[32];
        u32 pad;
    } units;
    u16 result;
    s32 otherTeam, queryKey, teamKey, firstUnit;
    void *effect;

    result = *get_current_query_ref();
    otherTeam = get_other_team_state(actionItem);
    if (otherTeam) {
        gfx_list_init(units.data, &g_map_event_effect_alloc_tag, 56, 1);
        team_collect_units_of_category(otherTeam, SIM_UNIT_CATEGORY_QUERY_B, units.data);
        if (M2C_FIELD(units.data, s32 *, GROW_ARRAY_COUNT) >= 1) {
            firstUnit = *(s32 *)M2C_FIELD(units.data, u32 *, GROW_ARRAY_ITEMS);
            if (M2C_FIELD(get_query_state(), u8 *, QUERY_STATE_ACTIVE) != 0) {
                queryKey = M2C_FIELD(get_query_state(), s32 *, QUERY_STATE_TEAM_KEY);
                teamKey = sim_team_get_id(otherTeam);
                if (teamKey == queryKey)
                    goto call;
            }
            if (M2C_FIELD(get_query_state(), u8 *, QUERY_STATE_ACTIVE) != 0)
                goto done;
        call:
            effect = create_unit_faction_command_effect_create(sim_team_get_id(otherTeam), actionItem, firstUnit, (u8 *)actionItem + 4, 1, 1, 100);
            query_enqueue_pending_effect();
            result = M2C_FIELD(effect, u16 *, SCRIPT_EFFECT_VALUE);
        }
    done:
        ptr_array_slot_00(units.data);
    }
    *outValue = *(volatile u16 *)&result;
}

#pragma thumb off
/* Writes the centre tile of a unit's footprint into outPos: half of
 * (part-shape width/height - 1), clamped at zero, is added to the unit's own
 * board position (following its parent when it has one). The width/x and
 * height/y passes below are the same execution with different axes. */
void get_unit_footprint_center_board_pos(void *outPos, void *unit) {
    void *catalog_get_part_offset(s32);
    M2C_UNK add_byte_board_pos(void *, s32, void *);
    s32 get_unit_board_pos(void *, s32);
    ByteBoardPos centerOffset;
    void *partShape;
    s32 extentY;
    s32 extentX;

    /* Write the centre tile of a unit's footprint into outPos: half of
     * (part-shape width/height - 1), clamped at zero, is added to the unit's own
     * board position (following its parent when it has one).  NOTE (same
     * execution): the height/y and width/x passes below are the same
     * clamp-and-halve calculation with the axes swapped. */
    partShape = catalog_get_part_offset(M2C_FIELD(unit, s32 *, SIM_ACTOR_BOARD_POS));
    extentY = M2C_FIELD(partShape, u8 *, CATALOG_PART_SHAPE_HEIGHT) - 1;
    if (extentY <= 0) {
        extentY = 0;
    }
    extentX = M2C_FIELD(partShape, u8 *, CATALOG_PART_SHAPE_WIDTH) - 1;
    if (extentX <= 0) {
        extentX = 0;
    }
    init_byte_board_pos(&centerOffset, (extentX / 2) & 255, (extentY / 2) & 255);
    add_byte_board_pos(outPos, get_unit_board_pos(unit, 1), &centerOffset);
}

/* Construct the 216-byte render-state sub-object of a sim entity: seed the
 * back-pointer, SpriteQuad, effect ref, vtable/footprint and empty bounds box.
 * NOTE (same execution): shared by every sim-entity constructor through
 * sim_entity_construct; sim_ent_render_state_destroy tears it down and sim_ent_render_state_refresh refreshes it. */
void *sim_ent_render_state_construct(void *state, s32 entity) {
    M2C_UNK sprite_quad_init(void *);
    M2C_UNK vector2u8_init(void *);
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK g_user_fog_circle_vtable;
    M2C_FIELD(state, s8 *, SIM_RENDER_FLAG) = 1;
    M2C_FIELD(state, s32 *, SIM_RENDER_ENTITY) = entity;
    M2C_FIELD(state, s32 *, SIM_RENDER_EFFECT_REF) = 0;
    M2C_FIELD(state, s32 *, 12) = 0;
    M2C_FIELD(state, s32 *, 16) = 0;
    M2C_FIELD(state, s16 *, 80) = 0;
    M2C_FIELD(state, s16 *, 82) = 0;
    M2C_FIELD(state, s16 *, 84) = 0;
    M2C_FIELD(state, s16 *, 86) = 0;
    M2C_FIELD(state, s16 *, 88) = 0;
    M2C_FIELD(state, s16 *, 90) = 0;
    M2C_FIELD(state, s16 *, 92) = 0;
    M2C_FIELD(state, s16 *, 94) = 0;
    M2C_FIELD(state, s8 *, 96) = 0;
    M2C_FIELD(state, s8 *, 97) = 31;
    M2C_FIELD(state, s16 *, 98) = 0;
    M2C_FIELD(state, s8 *, 100) = 0;
    M2C_FIELD(state, s8 *, 101) = 0;
    sprite_quad_init(state + SIM_RENDER_SPRITE);
    M2C_FIELD(state, s8 *, 108) = 0;
    M2C_FIELD(state, s8 *, 109) = 0;
    M2C_FIELD(state, M2C_UNK *volatile *, SIM_RENDER_VTABLE) = &g_list_item_vtable;
    M2C_FIELD(state, s32 *, 116) = 0;
    M2C_FIELD(state, M2C_UNK *volatile *, SIM_RENDER_VTABLE) = &g_user_fog_circle_vtable;
    vector2u8_init(state + SIM_RENDER_FOOTPRINT);
    M2C_FIELD(state, s8 *, 132) = 0;
    M2C_FIELD(state, s8 *, 133) = 0;
    M2C_FIELD(state, s16 *, 134) = 0;
    M2C_FIELD(state, s16 *, 136) = 0;
    M2C_FIELD(state, s32 *, SIM_RENDER_BOUNDS_MIN_X) = 2147483647;
    M2C_FIELD(state, s32 *, SIM_RENDER_BOUNDS_MIN_Y) = 2147483647;
    M2C_FIELD(state, s32 *, SIM_RENDER_BOUNDS_MIN_Z) = 2147483647;
    M2C_FIELD(state, s32 *, SIM_RENDER_BOUNDS_MAX_X) = 2147483648U;
    M2C_FIELD(state, s32 *, SIM_RENDER_BOUNDS_MAX_Y) = 2147483648U;
    M2C_FIELD(state, s32 *, SIM_RENDER_BOUNDS_MAX_Z) = 2147483648U;
    M2C_FIELD(state, s8 *, SIM_RENDER_DIRTY) = 0;
    M2C_FIELD(state, u8 *, SIM_RENDER_UNIT_INDEX) = 255;
    M2C_FIELD(state, s8 *, 128) = 0;
    M2C_FIELD(state, s8 *, 129) = 0;
    M2C_FIELD(state, s8 *, 130) = 0;
    M2C_FIELD(state, s8 *, 131) = 0;
    return state;
}

#pragma thumb off

/* Tears down a sim entity's 216-byte render-state block: unregisters its
 * vtable/footprint node at SIM_RENDER_VTABLE from the active field view's list,
 * then drains and frees the effect ref at SIM_RENDER_EFFECT_REF and clears it.
 * NOTE (same execution): the paired insert is field_view_register_render_node;
 * sim_ent_render_state_construct seeds and sim_ent_render_state_refresh refreshes
 * this block for every sim entity. No byte-identical whole-function twin. */
void *sim_ent_render_state_destroy(void *renderState) {
    M2C_UNK ptr_array_destroy_items(s32);
    M2C_UNK effect_free(s32);
    M2C_UNK field_view_unregister_render_node(s32, s32);
    extern s32 g_field_view;
    s32 effectRef;

    if (g_field_view != 0) {
        field_view_unregister_render_node(g_field_view, renderState + SIM_RENDER_VTABLE);
    }
    effectRef = M2C_FIELD(renderState, s32 *, SIM_RENDER_EFFECT_REF);
    if (effectRef != 0) {
        ptr_array_destroy_items(effectRef);
        effect_free(effectRef);
    }
    M2C_FIELD(renderState, s32 *, SIM_RENDER_EFFECT_REF) = 0;
    return renderState;
}

/* Refresh a sim entity's render state after placement: skip entities that follow
 * a distinct parent, cache whether the owning entity's catalog part footprint is
 * an even width/height, recompute the cached footprint-centre tile, and mark the
 * state dirty. NOTE (same execution): the width and height parity checks are the
 * same test on the part shape's width/height with the axes swapped, and the
 * centre-tile recomputation is sim_ent_render_state_update_center / get_unit_footprint_center_board_pos,
 * which sim_ent_render_state_construct seeds and sim_ent_render_state_destroy tears down. */
void sim_ent_render_state_refresh(void *renderState) {
    void sim_ent_render_state_update_center();
    void *catalog_get_part_offset(s32);
    s32 has_distinct_parent_ref(void *);
    s8 heightEven;
    s8 widthEven;
    void *partShape;

    if (has_distinct_parent_ref(M2C_FIELD(renderState, void **, SIM_RENDER_ENTITY)) != 0) {
        return;
    }
    partShape = catalog_get_part_offset(M2C_FIELD(M2C_FIELD(renderState, void **, SIM_RENDER_ENTITY), s32 *, SIM_ACTOR_BOARD_POS));
    if (!(M2C_FIELD(partShape, u8 *, CATALOG_PART_SHAPE_WIDTH) & 1)) {
        widthEven = 1;
    } else {
        widthEven = 0;
    }
    M2C_FIELD(renderState, s8 *, SIM_RENDER_WIDTH_EVEN) = widthEven;
    if (!(M2C_FIELD(partShape, u8 *, CATALOG_PART_SHAPE_HEIGHT) & 1)) {
        heightEven = 1;
    } else {
        heightEven = 0;
    }
    M2C_FIELD(renderState, s8 *, SIM_RENDER_HEIGHT_EVEN) = heightEven;
    sim_ent_render_state_update_center(renderState, M2C_FIELD(renderState, void **, SIM_RENDER_ENTITY));
    M2C_FIELD(renderState, s8 *, SIM_RENDER_DIRTY) = 1;
}

#pragma thumb off
/* Recompute the owning unit's footprint-centre tile (the unit arrives in the
 * second argument and is forwarded through to
 * get_unit_footprint_center_board_pos), raise the position-changed flag when
 * that tile differs from the cached one, then refresh the cached tile.
 * NOTE (same execution): the two byte comparisons and changed-flag store are
 * the same board-pos change test as sim_plotter_has_step_pos; and the width/x and
 * height/y clamp-and-halve passes inside get_unit_footprint_center_board_pos
 * are the same calculation with the axes swapped. */
void sim_ent_render_state_update_center(void *renderState) {
    u8 centerPos[8];
    void (*getCenter)(void *) = (void (*)(void *))get_unit_footprint_center_board_pos;

    getCenter(centerPos);
    M2C_FIELD(renderState, u8 *, SIM_RENDER_POS_CHANGED) = M2C_FIELD(renderState, u8 *, SIM_RENDER_CACHED_POS_X) != centerPos[BOARD_POS_TILE_X] || M2C_FIELD(renderState, u8 *, SIM_RENDER_CACHED_POS_Y) != centerPos[BOARD_POS_TILE_Y];
    M2C_FIELD(renderState, u8 *, SIM_RENDER_CACHED_POS_X) = centerPos[BOARD_POS_TILE_X];
    M2C_FIELD(renderState, u8 *, SIM_RENDER_CACHED_POS_Y) = centerPos[BOARD_POS_TILE_Y];
}
