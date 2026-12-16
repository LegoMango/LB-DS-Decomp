/* 19 functions from 0x020587AC to 0x0205971C (main), found by ds-decomp. */
#include "common.h"

/* Local work area for the deploy/spawn scan in func_020587ac. */
#pragma pack(1)
struct SpawnCtx {
    u8 flag; /* +0 */
    u8 pad0[3]; /* +1 */
    u8 result[8]; /* +4 */
    u8 position[8]; /* +12 */
    u8 temp1[8]; /* +20 */
    u8 temp2[8]; /* +28 */
    u8 temp3[8]; /* +36 */
    u8 temp4[8]; /* +44 */
    u8 o4[8]; /* +52 */
    u8 q4[8]; /* +60 */
    u8 o3[8]; /* +68 */
    u8 q3[8]; /* +76 */
    u8 o2[8]; /* +84 */
    u8 q2[8]; /* +92 */
    u8 o1[8]; /* +100 */
    u8 q1[8]; /* +108 */
    u8 second[8]; /* +116 */
    u8 secondPos[8]; /* +124 */
    u8 first[8]; /* +132 */
    u8 firstPos[8]; /* +140 */
    u8 delta[8]; /* +148 */
    u8 launch[8]; /* +156 */
    u8 output[8]; /* +164 */
    s32 anchor; /* +172 */
    u8 probe[8]; /* +176 */
    u8 edge[8]; /* +184 */
    u8 p4[8]; /* +192 */
    u8 p3[8]; /* +200 */
    u8 p2[8]; /* +208 */
    u8 p1[8]; /* +216 */
    u8 coordBase[4]; /* +224 */
    s8 cx; /* +228 */
    s8 cy; /* +229 */
    u8 pad1[2]; /* +230 */
    u8 field[8]; /* +232 */
};
#pragma pack()


void func_020587ac(void *self) {
    s32 catalog_get_part_offset(s32);
    s32 get_unit_board_pos(void *, s32);
    void init_byte_board_pos(void *, s32, s32);
    void add_byte_board_pos(void *, void *, void *);
    void make_tile_pos_signature(void *, s32, void *);
    void sim_continent_manager_remove_link(s32, void *);
    void func_02057b10(void *, void *, void *);
    s32 pos_signatures_match_thunk(void *, void *);
    void vector2s8_init(void *);
    void vector2u8_init(void *);
    void vector2s8_init_xy(void *, s32, s32);
    void copy_byte_board_pos(void *, void *);
    s32 world_get_tile_type(s32, void *);
    void world_set_tile_type(s32, void *, s32);
    void func_020a34e8(s32, void *, s32 *, s32, s32);
    void pos_signature_set_floor_tile(s32, void *, void *);
    void set_pos_query_filter(void *, void *, void *);
    void find_matching_board_positions(void *, void *);
    void pos_list_init(void *, s32);
    s32 pos_list_count(void *);
    s32 pos_list_get_ref(void *, s32);
    s32 pos_list_inline_contains(void *, s32);
    void pos_list_push(void *, s32);
    void func_020ef144(void *);
    void *get_selected_unit(s32);
    void unit_pos_list_register_pair(void *, void *);
    void *getInputFlags(void);
    void sim_unit_value_update(void *, s32);
    s32 sim_entity_try_place(void *, void *, s32, s32);
    void sim_entity_apply_board_pos(void *, void *, s32);
    void sim_unit_update_hint(void *);
    s32 occ_grid_location_matcher_20718(void *, void *, s32, void *, s32, void *, s32, s32, s32);
    s32 abs_i32(s32);
    extern s32 data_02154fac, g_current_floor, g_field_manager;
    extern u8 g_default_pos_vtable[], g_default_pos_pair[], empty_action_desc[];
    s32 horizontal;
    u32 search[16];
    u32 candidate[3];
    u32 found[16];
    u32 bounds[2];
    u32 origin[2];
    u32 field[2];
    u32 coord[2];
    u32 p1[2], p2[2], p3[2], p4[2];
    u32 edge[2];
    u32 probe[2];
    s32 anchor;
    u32 *out; u32 output[2];
    u32 launch[2];
    u32 delta[2];
    u32 firstPos[2], first[2], secondPos[2], second[2];
    u32 q1[2], o1[2], q2[2], o2[2], q3[2], o3[2], q4[2], o4[2];
    u32 temp4[2], temp3[2], temp2[2], temp1[2];
    u32 position[2], result[2];
    u8 flag[4];
    s32 map;
    s32 actor, k, shape, world, item, tile;
    u16 d0, d1;
    s32 mode, i;
    s32 neg_one;

    shape = catalog_get_part_offset(*(s32 *)((u8 *)self + 224));
    horizontal = 0;
    if (((u8 *)shape)[4] > ((u8 *)shape)[5]) {
        horizontal = 1;
    }
    map = data_02154fac;
    actor = get_unit_board_pos(self, 0);
    init_byte_board_pos(firstPos, horizontal ? 255 : 0, horizontal ? 0 : 255);
    add_byte_board_pos(first, actor, firstPos);
    make_tile_pos_signature(bounds, map, first);
    init_byte_board_pos(secondPos, horizontal ? (u8)(((u8 *)shape)[4] + 1) : 0,
                  horizontal ? 0 : (u8)(((u8 *)shape)[5] + 1));
    add_byte_board_pos(second, actor, secondPos);
    make_tile_pos_signature(origin, map, second);
    sim_continent_manager_remove_link(map, (u8 *)self + 220);
    world = g_current_floor;
    M2C_FIELD(field, void **, 0) = g_default_pos_vtable;
    M2C_FIELD(field, u8 *, 4) = g_default_pos_pair[4];
    vector2s8_init(coord);
    for (M2C_FIELD(coord, s8 *, 4) = 0;
         M2C_FIELD(coord, s8 *, 4) < ((u8 *)shape)[4];
         M2C_FIELD(coord, u8 *, 4) = M2C_FIELD(coord, s8 *, 4) + 1) {
        M2C_FIELD(coord, s8 *, 5) = -1;
        init_byte_board_pos(p1, (u8)(M2C_FIELD(actor, u8 *, 4) + M2C_FIELD(coord, s8 *, 4)),
                      (u8)(M2C_FIELD(actor, u8 *, 5) + M2C_FIELD(coord, s8 *, 5)));
        if (world_get_tile_type(world, p1) == 3) {
            make_tile_pos_signature(q1, map, p1);
            func_02057b10(o1, field, q1);
            break;
        }
        M2C_FIELD(coord, s8 *, 5) = ((u8 *)shape)[5];
        init_byte_board_pos(p2, (u8)(M2C_FIELD(actor, u8 *, 4) + M2C_FIELD(coord, s8 *, 4)),
                      (u8)(M2C_FIELD(actor, u8 *, 5) + M2C_FIELD(coord, s8 *, 5)));
        if (world_get_tile_type(world, p2) == 3) {
            make_tile_pos_signature(q2, map, p2);
            func_02057b10(o2, field, q2);
            break;
        }
    }
    if (pos_signatures_match_thunk(field, g_default_pos_pair)) {
        for (M2C_FIELD(coord, s8 *, 5) = 0;
             M2C_FIELD(coord, s8 *, 5) < ((u8 *)shape)[5];
             M2C_FIELD(coord, u8 *, 5) = M2C_FIELD(coord, s8 *, 5) + 1) {
            M2C_FIELD(coord, s8 *, 4) = -1;
            init_byte_board_pos(p3, (u8)(M2C_FIELD(actor, u8 *, 4) + M2C_FIELD(coord, s8 *, 4)),
                          (u8)(M2C_FIELD(actor, u8 *, 5) + M2C_FIELD(coord, s8 *, 5)));
            if (world_get_tile_type(world, p3) == 3) {
                make_tile_pos_signature(q3, map, p3);
                func_02057b10(o3, field, q3);
                break;
            }
            M2C_FIELD(coord, s8 *, 4) = ((u8 *)shape)[4];
            init_byte_board_pos(p4, (u8)(M2C_FIELD(actor, u8 *, 4) + M2C_FIELD(coord, s8 *, 4)),
                          (u8)(M2C_FIELD(actor, u8 *, 5) + M2C_FIELD(coord, s8 *, 5)));
            if (world_get_tile_type(world, p4) == 3) {
                make_tile_pos_signature(q4, map, p4);
                func_02057b10(o4, field, q4);
                break;
            }
        }
    }
    vector2u8_init(edge);
    pos_list_init(search, 1);
    for (M2C_FIELD(edge, u8 *, 5) = 0;
         M2C_FIELD(edge, u8 *, 5) < ((u8 *)shape)[5];
         M2C_FIELD(edge, u8 *, 5) = M2C_FIELD(edge, u8 *, 5) + 1) {
        for (M2C_FIELD(edge, u8 *, 4) = 0;
             M2C_FIELD(edge, u8 *, 4) < ((u8 *)shape)[4];
             M2C_FIELD(edge, u8 *, 4) = M2C_FIELD(edge, u8 *, 4) + 1) {
            add_byte_board_pos(probe, actor, edge);
            world_set_tile_type(world, probe, 3);
            pos_signature_set_floor_tile(map, probe, field);
            flag[0] = 1;
            set_pos_query_filter(candidate, probe, flag);
            pos_list_init(found, 1);
            find_matching_board_positions(candidate, found);
            for (k = 0; k < pos_list_count(found); k++) {
                item = pos_list_get_ref(found, k);
                if (!pos_list_inline_contains(search, item)) {
                    pos_list_push(search, item);
                }
            }
            func_020ef144(found);
        }
    }
    if (pos_list_count(search) > 0) {
        anchor = 0;
        func_020a34e8(g_current_floor, (u8 *)self + 292, &anchor, 0, 0);
        out = output;
        neg_one = -1;
        for (i = 0; i < pos_list_count(search); i++) {
            item = (s32)get_selected_unit(pos_list_get_ref(search, i));
            if (!item) continue;
            if (((u8 *)item)[228] != ((u8 *)self)[228]) {
                unit_pos_list_register_pair(item, (u8 *)self + 220);
            }
            if (*((u8 *)getInputFlags() + 13) != 0 &&
                *(u8 *)(*(s32 *)((u8 *)*(s32 *)((u8 *)item + 352) + 8) + 92) == 0) {
                copy_byte_board_pos(output, empty_action_desc);
                M2C_FIELD(launch, void **, 0) = g_default_pos_vtable;
                M2C_FIELD(launch, u8 *, 4) = g_default_pos_pair[4];
                if (anchor) {
                    mode = 4;
                    vector2s8_init_xy(delta, 0, 0);
                    tile = get_unit_board_pos((void *)item, 0);
                    d0 = abs_i32(M2C_FIELD(anchor, u8 *, 12) - M2C_FIELD(tile, u8 *, 4)) +
                         abs_i32(M2C_FIELD(anchor, u8 *, 13) - M2C_FIELD(tile, u8 *, 5));
                    tile = get_unit_board_pos((void *)item, 0);
                    d1 = abs_i32(M2C_FIELD(anchor, u8 *, 4) - M2C_FIELD(tile, u8 *, 4)) +
                         abs_i32(M2C_FIELD(anchor, u8 *, 5) - M2C_FIELD(tile, u8 *, 5));
                    if (d1 <= d0) {
                        M2C_FIELD(out, u8 *, 4) = M2C_FIELD(anchor, u8 *, 4);
                        M2C_FIELD(out, u8 *, 5) = M2C_FIELD(anchor, u8 *, 5);
                        if (M2C_FIELD(anchor, u8 *, 17)) {
                            vector2s8_init_xy(temp4, 0, neg_one);
                            M2C_FIELD(delta, s8 *, 4) = M2C_FIELD(temp4, s8 *, 4);
                            M2C_FIELD(delta, s8 *, 5) = M2C_FIELD(temp4, s8 *, 5);
                        } else {
                            vector2s8_init_xy(temp3, neg_one, 0);
                            M2C_FIELD(delta, s8 *, 4) = M2C_FIELD(temp3, s8 *, 4);
                            M2C_FIELD(delta, s8 *, 5) = M2C_FIELD(temp3, s8 *, 5);
                        }
                    } else {
                        M2C_FIELD(out, u8 *, 4) = M2C_FIELD(anchor, u8 *, 12);
                        M2C_FIELD(out, u8 *, 5) = M2C_FIELD(anchor, u8 *, 13);
                        if (M2C_FIELD(anchor, u8 *, 17)) {
                            vector2s8_init_xy(temp2, 0, 1);
                            M2C_FIELD(delta, s8 *, 4) = M2C_FIELD(temp2, s8 *, 4);
                            M2C_FIELD(delta, s8 *, 5) = M2C_FIELD(temp2, s8 *, 5);
                        } else {
                            vector2s8_init_xy(temp1, 1, 0);
                            M2C_FIELD(delta, s8 *, 4) = M2C_FIELD(temp1, s8 *, 4);
                            M2C_FIELD(delta, s8 *, 5) = M2C_FIELD(temp1, s8 *, 5);
                        }
                    }
                    M2C_FIELD(out, u8 *, 4) += M2C_FIELD(delta, s8 *, 4);
                    M2C_FIELD(out, u8 *, 5) += M2C_FIELD(delta, s8 *, 5);
                    make_tile_pos_signature(position, data_02154fac, output);
                    func_02057b10(result, launch, position);
                } else {
                    tile = get_unit_board_pos((void *)item, 0);
                    M2C_FIELD(out, u8 *, 4) = M2C_FIELD(tile, u8 *, 4);
                    M2C_FIELD(out, u8 *, 5) = M2C_FIELD(tile, u8 *, 5);
                    mode = 12;
                }
                occ_grid_location_matcher_20718((void *)g_field_manager, (void *)item, *(s32 *)((u8 *)item + 224),
                              output, mode, (void *)(u32)launch, 1, 0, 0);
                if (sim_entity_try_place((void *)item, output, 1, 0)) {
                    sim_entity_apply_board_pos(item, output, 0);
                    sim_unit_update_hint((u8 *)item + 4);
                }
            } else {
                sim_unit_value_update(item, 0);
            }
        }
    }
    func_020ef144(search);
}

/* Non-deleting destructor (vtable slot 0) of Vector2s8: the value type owns no
 * resources, so teardown is a no-op; slot 1 is the deleting destructor.
 * NOTE (same execution): byte-identical to every other empty `bx lr` non-deleting
 * destructor in this build, e.g. vector2u8_slot_00 (main_02000000.c),
 * vector2s16_slot_00 (main_0200D504.c) and vector2f_slot_00 (main_02007D80.c). */
void vector2s8_slot_00(void) {
}

void *collectable_item_menu_entity_init(void *entity, u8 *startPair, void *infoPtr) {
    struct Pair {
        u8 x;
        u8 y;
    };
    void *sim_entity_construct(void *, u8 *, s32);
    void pair_vec_push(void *, struct Pair);
    s32 rng_get_context(void);
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, void *, void *, s32);
    extern M2C_UNK g_collectable_item_vtable;
    extern M2C_UNK g_sim_effect_entity_refs;
    extern M2C_UNK data_02149468;
    void collectable_item_menu_dispatch(void *, void *);

    /* Base-construct the collectable-item entity, then install its info record and
       four-entry context menu (action, hover on/off, and destroy listeners). */
    sim_entity_construct(entity, startPair, (s32)infoPtr);
    M2C_FIELD(entity, void **, 0) = &g_collectable_item_vtable;
    M2C_FIELD(entity, void **, COLLECT_MENU_INFO_PTR) = infoPtr;
    M2C_FIELD(entity, s32 *, COLLECT_MENU_MODE) = 0;
    M2C_FIELD(entity, s32 *, COLLECT_MENU_CATEGORY) = 20;
    pair_vec_push(&g_sim_effect_entity_refs, *(struct Pair *)startPair);
    M2C_FIELD(entity, s32 *, COLLECT_MENU_ACTION_REF) = create_menu_entry(rng_get_context() + 48, 55, collectable_item_menu_dispatch, entity, &data_02149468, 40);
    M2C_FIELD(entity, s32 *, COLLECT_MENU_HOVER_REF) = create_menu_entry(rng_get_context() + 48, 48, collectable_item_menu_dispatch, entity, &data_02149468, 48);
    M2C_FIELD(entity, s32 *, COLLECT_MENU_UNHOVER_REF) = create_menu_entry(rng_get_context() + 48, 47, collectable_item_menu_dispatch, entity, &data_02149468, 56);
    M2C_FIELD(entity, s32 *, COLLECT_MENU_DESTROY_REF) = create_menu_entry(GetTextBuffer(), 15, collectable_item_menu_dispatch, entity, &data_02149468, 64);
    return entity;
}

void *sim_collectable_item_slot_00(void *item) {
    M2C_UNK ref_handle_mark_release(void *);
    void collectable_item_menu_release_listeners(void *);
    M2C_UNK sim_entity_cleanup_common(void *);
    M2C_UNK sim_projectile_remove_global_ref(void *);
    extern M2C_UNK g_collectable_item_vtable;

    /* Collectable-item vtable slot 0 (destroy): restore the item vtable, release
     * the event-15 destroy ref and the other menu listeners, drop the board ref,
     * and run shared entity teardown (no free).
     * NOTE (same execution): byte-identical to sim_collectable_item_slot_01 apart
     * from its missing effect_free(item) tail. */
    M2C_FIELD(item, M2C_UNK **, 0) = &g_collectable_item_vtable;
    if (M2C_FIELD(item, s32 *, COLLECT_MENU_DESTROY_REF) != 0) {
        ref_handle_mark_release((u8 *)item + COLLECT_MENU_DESTROY_REF);
        M2C_FIELD(item, s32 *, COLLECT_MENU_DESTROY_REF) = 0;
    }
    collectable_item_menu_release_listeners(item);
    sim_projectile_remove_global_ref((u8 *)item + SIM_ENT_UNIT_REF);
    sim_entity_cleanup_common(item);
    return item;
}

void *sim_collectable_item_slot_01(void *item) {
    M2C_UNK ref_handle_mark_release(void *);
    void collectable_item_menu_release_listeners(void *);
    M2C_UNK sim_entity_cleanup_common(void *);
    M2C_UNK sim_projectile_remove_global_ref(void *);
    M2C_UNK effect_free(void *);
    extern M2C_UNK g_collectable_item_vtable;

    /* Collectable-item vtable slot 1 (destroy + free): restore the item vtable,
     * release the event-15 destroy ref and the other menu listeners, drop the
     * board ref, run shared entity teardown, then free the entity itself.
     * NOTE (same execution): sim_collectable_item_slot_00 is byte-identical apart
     * from its missing effect_free(item) tail. */
    M2C_FIELD(item, M2C_UNK **, 0) = &g_collectable_item_vtable;
    if (M2C_FIELD(item, s32 *, COLLECT_MENU_DESTROY_REF) != 0) {
        ref_handle_mark_release((u8 *)item + COLLECT_MENU_DESTROY_REF);
        M2C_FIELD(item, s32 *, COLLECT_MENU_DESTROY_REF) = 0;
    }
    collectable_item_menu_release_listeners(item);
    sim_projectile_remove_global_ref((u8 *)item + SIM_ENT_UNIT_REF);
    sim_entity_cleanup_common(item);
    effect_free(item);
    return item;
}

void collectable_item_menu_dispatch(void *item, void *event) {
    void collectable_item_menu_on_destroy(void *, void *);
    void collectable_item_apply_action(void *, s32);
    void collectable_item_menu_on_hover(void *, void *);
    void collectable_item_menu_on_unhover(void *, void *);
    s32 eventKind;

    /* Routes a collectable-item context-menu event to its handler unless the item
     * has already been released. NOTE (same execution): no byte-identical twin;
     * field_view_menu_dispatch shares the early-return / event-kind switch skeleton
     * but dispatches a different set of actions. */
    if (M2C_FIELD(item, u8 *, SIM_ENT_RELEASED_FLAG) != 0) {
        return;
    }
    eventKind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (eventKind) { /* irregular */
    case COLLECT_MENU_EVT_DESTROY:
        collectable_item_menu_on_destroy(item, event);
        return;
    case COLLECT_MENU_EVT_ACTION:
        collectable_item_apply_action(item, (s32)event);
        return;
    case COLLECT_MENU_EVT_HOVER:
        collectable_item_menu_on_hover(item, event);
        return;
    case COLLECT_MENU_EVT_UNHOVER:
        collectable_item_menu_on_unhover(item, event);
        return;
    }
}

void collectable_item_menu_release_listeners(void *item) {
    s32 rng_get_context(void);
    s32 ref_handle_mark_release(void *);
    CollectMenuListeners *menu = (CollectMenuListeners *)item;

    /* Mark each cached collectable-item menu listener ref for release and clear its
     * slot, in action / hover / unhover order, touching the RNG context before each
     * one as the original does. NOTE (same execution): no byte-identical twin;
     * game_rule_manager_release_handles and field_scene_actor_release_tasks use the
     * same mark-and-null idiom on other objects and field offsets. */
    if (menu->actionRef != 0) {
        rng_get_context();
        ref_handle_mark_release(&menu->actionRef);
        menu->actionRef = 0;
    }
    if (menu->hoverRef != 0) {
        rng_get_context();
        ref_handle_mark_release(&menu->hoverRef);
        menu->hoverRef = 0;
    }
    if (menu->unhoverRef == 0) {
        return;
    }
    rng_get_context();
    ref_handle_mark_release(&menu->unhoverRef);
    menu->unhoverRef = 0;
}

/* Destroy event (kind 15) handler for a collectable-item context menu: when the
 * event carries no query ref, release the item's cached menu listeners.
 * NOTE (same execution): byte-identical to sim_team_release_listeners_if_no_query
 * apart from the listener-release helper called. */
void collectable_item_menu_on_destroy(void *item, void *event) {
    if (M2C_FIELD(event, s32 *, COLLECT_MENU_QUERY_REF) != 0) {
        return;
    }
    collectable_item_menu_release_listeners(item);
}

/* Apply a collectable item's action (menu event 55) to the selected unit: require
 * the unit's footprint to overlap the item and the category filter to allow it,
 * then dispatch the effect (mode 2 always, mode 1 only when team bytes match). */
void collectable_item_apply_action(void *item, s32 event) {
    M2C_UNK func_020593c0(void *, void *);
    s32 catalog_get_part_offset(s32);
    s32 get_unit_board_pos(void *, M2C_UNK);
    s32 board_pos_in_footprint(s32, s32, s32);
    void *get_selected_unit(s32);
    s32 mode;
    s32 category;
    s32 item_pos;
    s32 shape;
    void *unit;

    unit = get_selected_unit(event + COLLECT_MENU_QUERY_REF);
    if (unit == NULL) {
        return;
    }
    shape = catalog_get_part_offset(M2C_FIELD(unit, s32 *, SIM_ENT_INFO_PTR));
    item_pos = get_unit_board_pos(item, 0);
    if (board_pos_in_footprint(item_pos, shape, get_unit_board_pos(unit, 0)) == 0) {
        return;
    }
    category = M2C_FIELD(item, s32 *, COLLECT_MENU_CATEGORY);
    if ((category != COLLECT_MENU_CATEGORY_ANY) &&
        (category != M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY))) {
        return;
    }
    mode = M2C_FIELD(item, s32 *, COLLECT_MENU_MODE);
    switch (mode) { /* irregular */
    case 0:
        return;
    case 2:
        func_020593c0(item, unit);
        return;
    case 1:
        if (M2C_FIELD(unit, u8 *, SIM_ENT_ACTION_REF) != M2C_FIELD(item, u8 *, SIM_ENT_ACTION_REF)) {
            return;
        }
        func_020593c0(item, unit);
        return;
    }
}

void collectable_item_menu_on_hover(void *item, void *event) {
    s32 get_unit_board_pos(void *, M2C_UNK);
    void collectable_item_set_hover_flag(void *);
    void *item_pos;

    /* Menu event 48: raise the collectable item's hover flag when the tile the
     * cursor entered matches the item's own board tile. NOTE (same execution):
     * collectable_item_menu_on_unhover is byte-identical apart from calling
     * collectable_item_clear_hover_flag. */
    item_pos = (void *)get_unit_board_pos(item, 0);
    if ((M2C_FIELD(event, u8 *, COLLECT_MENU_EVT_TILE_X) == M2C_FIELD(item_pos, u8 *, BOARD_POS_TILE_X)) &&
        (M2C_FIELD(event, u8 *, COLLECT_MENU_EVT_TILE_Y) == M2C_FIELD(item_pos, u8 *, BOARD_POS_TILE_Y))) {
        collectable_item_set_hover_flag(item);
    }
}

void collectable_item_menu_on_unhover(void *item, void *event) {
    s32 get_unit_board_pos(void *, M2C_UNK);
    void collectable_item_clear_hover_flag(void *);
    ByteBoardPos *boardPos;

    /* Clear a collectable item's hover flag when the hovered tile matches the item's
     * board position. NOTE (same execution): same tile-comparison skeleton as
     * collectable_item_menu_on_hover, which sets the flag instead of clearing it
     * (only the helper called differs). */
    boardPos = (ByteBoardPos *)get_unit_board_pos(item, 0);
    if ((M2C_FIELD(event, u8 *, COLLECT_MENU_EVT_TILE_X) == boardPos->x) &&
        (M2C_FIELD(event, u8 *, COLLECT_MENU_EVT_TILE_Y) == boardPos->y)) {
        collectable_item_clear_hover_flag(item);
    }
}

/* Clear a collectable item's hover flag (menu event 47): zero the +380 byte when
 * it is set. NOTE (same execution): byte-identical in shape to
 * collectable_item_set_hover_flag, which tests/writes the same COLLECT_MENU_HOVER_FLAG
 * byte with the opposite condition and stored literal. */
void collectable_item_clear_hover_flag(void *item) {
    if (M2C_FIELD(item, u8 *, COLLECT_MENU_HOVER_FLAG) != 0) {
        M2C_FIELD(item, u8 *, COLLECT_MENU_HOVER_FLAG) = 0U;
    }
}

/* Set a collectable item's hover flag (menu event 48): raise the +380 byte when
 * it is clear. NOTE (same execution): byte-identical in shape to
 * collectable_item_clear_hover_flag, which tests/writes the same COLLECT_MENU_HOVER_FLAG
 * byte with the opposite condition and stored literal. */
void collectable_item_set_hover_flag(void *item) {
    if (M2C_FIELD(item, u8 *, COLLECT_MENU_HOVER_FLAG) == 0) {
        M2C_FIELD(item, u8 *, COLLECT_MENU_HOVER_FLAG) = 1U;
    }
}

/* Same execution as the original func_020593c0: every caller ignores the returned
   value, so the three zero-exit paths (flag clear, case 2, case 8 with f038()==0)
   are equivalent and the trailing (u8) conversion is codegen-only. It keeps MWCC
   from inlining the shared ldmia epilogue; only one masking instruction remains. */
s32 func_020593c0(void *arg0, void *arg1) {
    s32 sim_unit_refill_value(void *); s32 sim_unit_refill_magic_if_selectable(void *);
    s32 sim_unit_post_query_object_message(void *, u16); s32 sim_unit_post_item_message_112(void *, u16);
    s32 sim_unit_post_usage_message(void *); s32 sim_unit_post_dir_effect_message(void *);
    s32 get_hud_context(void); void func_020890fc(s32, Vec2b);
    s32 func_0208330c(void); void *dir_effect_query_sim_event_create(void *);
    void func_020099e4(s32, void *); s32 sim_unit_release_query_and_marker(void *);
    register s32 result = 0; void *obj; void *self = arg0;
    if (*(u8 *)((u8 *)self + 380)) {
        obj = *(void **)((u8 *)self + 368);
        switch (*(u8 *)(*(void **)((u8 *)obj + 8) + 92)) {
        case 0: result = sim_unit_refill_value(arg1); break;
        case 1: result = sim_unit_refill_magic_if_selectable(arg1); break;
        case 7: result = sim_unit_post_query_object_message(arg1, *(u16 *)(*(void **)((u8 *)obj + 4) + 4)); break;
        case 9: result = sim_unit_post_item_message_112(arg1, *(u16 *)(*(void **)((u8 *)obj + 4) + 4)); break;
        case 4: case 5: case 6: case 11: result = 1; break;
        case 10: result = 1; break;
        case 3: result = sim_unit_post_usage_message(arg1); break;
        case 8:
            result = sim_unit_post_dir_effect_message(arg1);
            if (!result) return result;
            func_020890fc(get_hud_context(), *(Vec2b *)((u8 *)self + 220));
            func_020099e4(func_0208330c() + 48, dir_effect_query_sim_event_create((u8 *)self + 220));
            result = sim_unit_release_query_and_marker(self); break;
        }
    }
    return (u8)result;
}

void sim_collectable_item_slot_04(void *item) {
    s32 get_unit_board_pos(void *, s32);
    void *make_global_pos_query(void *, s32);
    s32 get_pos_tile_type(void *);
    s32 queryPos[3];

    /* Collectable-item vtable slot 4: raise the query-object flag at +380 on the
     * item, then clear it again when its board tile is open (WORLD_TILE_OPEN).
     * NOTE (same execution): no byte-identical twin is known; the same +380 byte
     * is toggled by the menu hover/unhover helpers. */
    make_global_pos_query(queryPos, get_unit_board_pos(item, 0));
    M2C_FIELD(item, s8 *, SIM_ENT_QUERY_OBJ_FLAG) = 1;
    if (get_pos_tile_type(queryPos) == WORLD_TILE_OPEN) {
        M2C_FIELD(item, s8 *, SIM_ENT_QUERY_OBJ_FLAG) = 0;
    }
}

/* Set a collectable-item context menu entity's action mode at COLLECT_MENU_MODE.
 * NOTE (same execution): collect_menu_set_category is the same one-field setter
 * writing COLLECT_MENU_CATEGORY (+376). */
void collect_menu_set_mode(void *menu_entity, s32 mode) {
    M2C_FIELD(menu_entity, s32 *, COLLECT_MENU_MODE) = mode;
}

/* Set a collectable-item context menu entity's unit-category filter at
 * COLLECT_MENU_CATEGORY (20 = any).
 * NOTE (same execution): collect_menu_set_mode is the same one-field setter
 * writing COLLECT_MENU_MODE (+372). */
void collect_menu_set_category(void *menu_entity, s32 category) {
    M2C_FIELD(menu_entity, s32 *, COLLECT_MENU_CATEGORY) = category;
}

/* Base-construct a sim entity: install its vtable, init the state block and
 * placement pair from the caller, seed the action slots, fx positions and facing.
 * Every derived sim-entity constructor shares this prefix (same execution);
 * sim_entity_destroy and the placement helpers read the fields set here. */
void *sim_entity_construct(void *entity, u8 *startPair, s32 infoPtr) {
    void *get_current_ref(void);
    u8 *get_query_param_pair(void);
    void sim_ent_render_state_construct(void *, void *);
    void sim_ent_render_state_refresh(void *);
    void pair_vec_init(void *, s32);
    void vector2f_init_xy(void *, s32 *, s32 *);
    void fx_pos_init_from_entity(void *, void *);
    void vector2u8_init(void *);
    extern M2C_UNK sim_entity_vtable;
    extern M2C_UNK g_fx_origin_pos;
    register void *self = entity;
    s32 xValue, yValue;
    void *refPair;
    *(void **)self = &sim_entity_vtable;
    sim_ent_render_state_construct((u8 *)self + SIM_ENT_RENDER_STATE, self);
    M2C_FIELD(self, s32 *, SIM_ENT_AUX_PTR) = 0;
    *(Vec2b *)((u8 *)self + SIM_ENT_UNIT_REF) = *(Vec2b *)startPair;
    M2C_FIELD(self, s32 *, SIM_ENT_INFO_PTR) = infoPtr;
    M2C_FIELD(self, u8 *, SIM_ENT_TEAM_REF) = *get_query_param_pair();
    fx_pos_init_from_entity((u8 *)self + SIM_ENT_WORLD_POS, &g_fx_origin_pos);
    M2C_FIELD(self, s32 *, SIM_ENT_ACTION) = 0;
    M2C_FIELD(self, s32 *, SIM_ENT_NEXT_ACTION) = 0;
    pair_vec_init((u8 *)self + SIM_ENT_PLACEMENT_VEC, 1);
    refPair = get_current_ref();
    *(Vec2b *)((u8 *)self + SIM_ENT_GRID_PAIR) = *(Vec2b *)refPair;
    xValue = 0;
    yValue = 4096;
    vector2f_init_xy((u8 *)self + SIM_ENT_FACING_VEC, &xValue, &yValue);
    vector2u8_init((u8 *)self + SIM_ENT_POS_A);
    vector2u8_init((u8 *)self + SIM_ENT_POS_B);
    fx_pos_init_from_entity((u8 *)self + SIM_ENT_FX_POS_SECOND, &g_fx_origin_pos);
    M2C_FIELD(self, s32 *, 320) = 0;
    M2C_FIELD(self, s32 *, SIM_ENT_MARKER_EFFECT_ID) = -1;
    M2C_FIELD(self, s32 *, 328) = 0;
    M2C_FIELD(self, s32 *, SIM_ENT_DIR_CATEGORY) = 4;
    M2C_FIELD(self, s32 *, 336) = 0;
    M2C_FIELD(self, u8 *, 340) = 0;
    M2C_FIELD(self, u8 *, 341) = 0;
    M2C_FIELD(self, u8 *, 342) = 0;
    M2C_FIELD(self, u8 *, 343) = 0;
    M2C_FIELD(self, u8 *, 344) = 0;
    M2C_FIELD(self, u8 *, 345) = 0;
    M2C_FIELD(self, u8 *, 346) = 0;
    M2C_FIELD(self, u8 *, 347) = 0;
    M2C_FIELD(self, u8 *, 348) = 0;
    sim_ent_render_state_refresh((u8 *)self + SIM_ENT_RENDER_STATE);
    return self;
}

void *sim_entity_destroy(void *entity) {
    void sim_entity_clear_placement(void *);
    void sim_entity_clear_placement_a(void *);
    void pool_release_ref(s32, void *);
    void sim_dir_effect_remove_query_position(s32, Vec2b);
    void sim_ent_render_state_destroy(void *);
    void array_entity_ref_slot_00(void *);
    extern M2C_UNK sim_entity_vtable;
    extern s32 g_entity_manager;
    extern s32 g_item_ref_list;
    void *activeAction;
    void *nextAction;

    /* Base sim-entity destructor (vtable slot 0): restore the base vtable, leave the
     * direction-effect query list, clear both footprint placements, release the
     * active/queued actions and the board-ref list, then tear down the render-state
     * block. The caller, not this helper, frees the entity.
     * NOTE (same execution): byte-identical to sim_entity_cleanup_common and to the
     * whole body of sim_entity_slot_01 apart from that slot's trailing effect_free. */
    *(void **)entity = &sim_entity_vtable;
    sim_dir_effect_remove_query_position(g_item_ref_list, *(Vec2b *)((u8 *)entity + SIM_ENT_UNIT_REF));
    if (*(u8 *)((u8 *)entity + SIM_ENT_PLACED_B) != 0) {
        sim_entity_clear_placement(entity);
    }
    if (*(u8 *)((u8 *)entity + SIM_ENT_PLACED_A) != 0) {
        sim_entity_clear_placement_a(entity);
    }
    activeAction = *(void **)((u8 *)entity + SIM_ENT_ACTION);
    if (activeAction != NULL) {
        (*(void (**)(void *))(*(s32 *)activeAction + ACTION_VT_RELEASE))(activeAction);
    }
    *(void **)((u8 *)entity + SIM_ENT_ACTION) = NULL;
    nextAction = *(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION);
    if (nextAction != NULL) {
        (*(void (**)(void *))(*(s32 *)nextAction + ACTION_VT_RELEASE))(nextAction);
    }
    *(void **)((u8 *)entity + SIM_ENT_NEXT_ACTION) = NULL;
    pool_release_ref(g_entity_manager, (u8 *)entity + SIM_ENT_UNIT_REF);
    array_entity_ref_slot_00((u8 *)entity + SIM_ENT_PLACEMENT_VEC);
    sim_ent_render_state_destroy((u8 *)entity + SIM_ENT_RENDER_STATE);
    return entity;
}
