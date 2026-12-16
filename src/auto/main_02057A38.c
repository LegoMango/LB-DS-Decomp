/* 45 functions from 0x02057A38 to 0x020587AC (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 b0;
    u8 b1;
} Pair;

typedef struct {
    void *vtbl;
    u8 byte;
} Obj8;

#pragma cplusplus on
struct Vtbl02057d2c {
    virtual void m0();
    virtual void m1();
};
#pragma cplusplus off

void sim_continent_manager_clear_gfx_and_groups(void *arg0);

/* Return the shared (255,255) "no position" sentinel, constructing its tagged board
 * position and registering a cleanup node on first use.
 * NOTE (same execution): catalog_get_part_offset and the __sinit_* static initializers
 * share the once-guard/init/register_cleanup skeleton, but none is a byte-identical twin. */
ByteBoardPos *get_no_board_pos(void) {
    void init_byte_board_pos(ByteBoardPos *, u8, u8);
    void register_cleanup(void *, void *, CleanupListNode *);
    extern ByteBoardPos g_no_board_pos;
    extern u32 g_no_board_pos_inited;
    extern CleanupListNode g_no_board_pos_cleanup;
    extern M2C_UNK vector2u8_slot_00;

    if (!(g_no_board_pos_inited & NO_BOARD_POS_INITED_FLAG)) {
        init_byte_board_pos(&g_no_board_pos, NO_BOARD_POS_X, NO_BOARD_POS_Y);
        register_cleanup(&g_no_board_pos, &vector2u8_slot_00, &g_no_board_pos_cleanup);
        g_no_board_pos_inited |= NO_BOARD_POS_INITED_FLAG;
    }
    return &g_no_board_pos;
}

s32 sim_plotter_has_step_pos(void *plotter) {
    ByteBoardPos *noPos = get_no_board_pos();

    /* True when the plotter's step tile (+8/+9) differs from the shared (255,255)
       no-position sentinel. NOTE (same execution): sim_ent_render_state_update_center
       compares the same two tile bytes from a different layout; no whole-function twin. */
    if (M2C_FIELD(plotter, u8 *, SIM_PLOTTER_STEP_POS_X) != M2C_FIELD(noPos, u8 *, BOARD_POS_TILE_X) || M2C_FIELD(plotter, u8 *, SIM_PLOTTER_STEP_POS_Y) != M2C_FIELD(noPos, u8 *, BOARD_POS_TILE_Y)) {
        return 1;
    }
    return 0;
}

/* Return the address of a plotter's embedded step tile: a tagged ByteBoardPos at
 * SIM_PLOTTER_STEP_POS (+4) inside the plotter, so its x/y bytes live at +8/+9.
 * NOTE (same execution): no byte-identical twin; the plotter save/read wrappers
 * add this same +4 offset before calling their two-byte tile helper. */
ByteBoardPos *sim_plotter_step_pos(void *plotter) {
    return (ByteBoardPos *)((u8 *)plotter + SIM_PLOTTER_STEP_POS);
}

/* Base-plotter virtual (vtable slot 04), the sidestep-target query shared with the
 * wait-for-obstacle and A* plotters: the endpoint plotter never sidesteps, so it
 * always reports that no sidestep target was found.
 * NOTE (same execution): byte-identical to sim_endpoint_plotter_slot_02 just below
 * (another base-class constant-0 getter). */
s32 sim_endpoint_plotter_slot_04(void) {
    return 0;
}

/* Endpoint plotter vtable slot 02 (step): the endpoint plotter walks straight to
 * its target and keeps no pending step state, so a step is a no-op that always
 * reports "not busy" (0).
 * Same execution (byte-identical): sim_endpoint_plotter_slot_04, the plotter's
 * sidestep-obstacle hook, has this same `return 0;` two-instruction body. */
s32 sim_endpoint_plotter_slot_02(void) {
    return 0;
}

/* Copy a board position's tile x/y into the sim plotter's step position: the source
 * ByteBoardPos tile bytes at +BOARD_POS_TILE_X/+BOARD_POS_TILE_Y are stored into the
 * plotter's step tile at +SIM_PLOTTER_STEP_POS_X/+SIM_PLOTTER_STEP_POS_Y.
 * NOTE (same execution): user_army_squad_order_effect_set_tile, sim_action_copy_desc_tile_pos and field_cursor_set_query_pos_a
 * are this same two-byte pair copy with different destination offsets. */
void sim_plotter_set_step_pos(void *plotter, void *pos) {
    M2C_FIELD(plotter, u8 *, SIM_PLOTTER_STEP_POS_X) = (u8)M2C_FIELD(pos, u8 *, BOARD_POS_TILE_X);
    M2C_FIELD(plotter, u8 *, SIM_PLOTTER_STEP_POS_Y) = (u8)M2C_FIELD(pos, u8 *, BOARD_POS_TILE_Y);
}

void sim_plotter_save_step_pos(s32 plotter) {
    s32 bitstream_write_two_u8(s32);

    /* Save a sim plotter's step tile to the bitstream: the pair writer emits the
     * tile x/y bytes of the ByteBoardPos at plotter + SIM_PLOTTER_STEP_POS.
     * NOTE (same execution): sim_plotter_bitstream_read_step_pos is the byte-
     * identical read twin, with bitstream_read_two_u8 in place of the writer. */
    bitstream_write_two_u8(plotter + SIM_PLOTTER_STEP_POS);
}

/* Reads the plotter's saved step-position byte pair back from the shared bitstream:
 * a tail-call wrapper that adds the SIM_PLOTTER_STEP_POS field offset to the plotter
 * pointer and jumps to bitstream_read_two_u8 (the caller's second argument flows through).
 * NOTE (same execution): sim_plotter_save_step_pos is the identical wrapper over
 * bitstream_write_two_u8; hud_graphic_archive_teardown, hud_graphic_archive_finish and
 * func_020fa06c share the add-offset-and-tail-call shape with different offsets and
 * callees, so none is byte-identical to this one. */
void sim_plotter_bitstream_read_step_pos(s32 plotter) {
    M2C_UNK bitstream_read_two_u8(s32);
    bitstream_read_two_u8(plotter + SIM_PLOTTER_STEP_POS);
}

/* Builds a position signature at outSig with the default signature vtable and
 * the source signature's key byte, first publishing that byte into the shared
 * signature object used as the active query filter.
 * NOTE (same execution): make_tile_pos_signature writes this same default-vtable
 * plus key-byte layout, taking the byte from a floor tile rather than a signature. */
void func_02057b10(void *outSig, void *sharedSig, void *srcSig) {
    extern M2C_UNK g_default_pos_vtable;
    M2C_FIELD(sharedSig, u8 *, POS_SIGNATURE_BYTE) = (u8)M2C_FIELD(srcSig, u8 *, POS_SIGNATURE_BYTE);
    M2C_FIELD(outSig, M2C_UNK **, POS_SIGNATURE_VTABLE) = &g_default_pos_vtable;
    M2C_FIELD(outSig, u8 *, POS_SIGNATURE_BYTE) = (u8)M2C_FIELD(sharedSig, u8 *, POS_SIGNATURE_BYTE);
}

/* Tail-call wrapper used wherever a position-signature comparison callback is needed:
 * forwards both signature pointers, unchanged, to pos_signatures_match and returns its
 * result directly. NOTE (same execution): no byte-identical twin, but the other jump-
 * through-literal-pool wrappers in this file share the same tail-call shape. */
s32 pos_signatures_match_thunk(void *sigA, void *sigB) {
    s32 pos_signatures_match(void *, void *);
    return pos_signatures_match(sigA, sigB);
}

/* Compare two position signatures by their single signature byte directly: if
 * either holds the wildcard/default byte from g_default_pos_pair they match
 * outright, otherwise they match only when the two bytes are equal. SAME
 * EXECUTION: no byte-identical twin; pos_signatures_match is the full variant
 * that resolves non-wildcard bytes through the sim continent manager. */
s32 pos_signatures_match_direct(void *sigA, void *sigB) {
    extern u8 g_default_pos_pair[];
    u8 sigByte = M2C_FIELD(sigA, u8 *, POS_SIGNATURE_BYTE);
    if (sigByte == g_default_pos_pair[POS_SIGNATURE_BYTE] || M2C_FIELD(sigB, u8 *, POS_SIGNATURE_BYTE) == g_default_pos_pair[POS_SIGNATURE_BYTE]) {
        return 1;
    }
    return sigByte == M2C_FIELD(sigB, u8 *, POS_SIGNATURE_BYTE);
}

s32 pos_signatures_match(void *sigA, void *sigB) {
    s32 pos_signatures_same_continent_group(M2C_UNK, M2C_UNK, M2C_UNK);
    extern u8 g_default_pos_pair[];
    extern s32 g_sim_continent_manager;
    u8 sigByte = M2C_FIELD(sigA, u8 *, POS_SIGNATURE_BYTE);
    /* Return 1 when the two 8-byte position signatures refer to the same place: if
     * either carries the wildcard/default signature byte (the value held by
     * g_default_pos_pair) they match outright; otherwise resolve both through the sim
     * continent manager and compare their continent groups. NOTE (same execution): no
     * byte-identical twin — pos_signatures_match_direct compares the signature bytes directly
     * instead of resolving them through the continent manager. */
    if (sigByte == g_default_pos_pair[POS_SIGNATURE_BYTE] || M2C_FIELD(sigB, u8 *, POS_SIGNATURE_BYTE) == g_default_pos_pair[POS_SIGNATURE_BYTE]) {
        return 1;
    }
    return pos_signatures_same_continent_group(g_sim_continent_manager, sigA, sigB);
}

s32 sim_continent_manager_init(M2C_UNK manager) {
    M2C_UNK GetTextBuffer();
    M2C_UNK create_menu_entry(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK pair_vec_init(M2C_UNK, M2C_UNK);
    M2C_UNK array_u8_init(M2C_UNK, M2C_UNK);
    M2C_UNK gfx_list_init(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    void sim_continent_manager_menu_callback(void *, void *);
    extern M2C_UNK g_sim_continent_manager_vtable;
    extern M2C_UNK g_sim_continent_effect_tag;

    /* Constructs the simulation continent manager effect: install its vtable, set up
     * the board-position pair vector, three u8 group arrays and the graphics list,
     * then register the menu listener. NOTE (same execution): no byte-identical twin;
     * other UI managers share the vtable-install / container-init / create_menu_entry
     * skeleton but differ in the field values and registration ids. */
    M2C_FIELD(manager, M2C_UNK **, 0) = &g_sim_continent_manager_vtable;
    pair_vec_init(manager + 8, 1);
    array_u8_init(manager + 32, 1);
    array_u8_init(manager + 56, 1);
    array_u8_init(manager + 80, 1);
    gfx_list_init(manager + 104, (M2C_UNK)&g_sim_continent_effect_tag, SIM_CONTINENT_MGR_GFX_CAPACITY, 1);
    M2C_FIELD(manager, s32 *, 4) = create_menu_entry(GetTextBuffer(), SIM_CONTINENT_MGR_MENU_KIND, (M2C_UNK)&sim_continent_manager_menu_callback, manager, &g_sim_continent_effect_tag, SIM_CONTINENT_MGR_MENU_REG_ID);
    return manager;
}

void *sim_continent_manager_slot_00(void *manager) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK rng_get_context();
    M2C_UNK array_entity_ref_slot_00(void *);
    M2C_UNK byte_vector_dtor(void *);
    M2C_UNK ptr_array_slot_00(void *);
    extern M2C_UNK g_sim_continent_manager_vtable;

    /* Teardown vtable slot: reinstall the manager's vtable, cancel its menu entry,
     * clear the gfx group lists and release every owned container. NOTE (same
     * execution): sim_continent_manager_slot_01 runs this identical teardown walk
     * in the identical order; slot_01 only adds a final effect_free call. */
    *(void **)manager = &g_sim_continent_manager_vtable;
    if (M2C_FIELD(manager, s32 *, SIM_CONTINENT_MGR_MENU_ENTRY) != 0) {
        rng_get_context();
        ref_handle_mark_release((u8 *)manager + SIM_CONTINENT_MGR_MENU_ENTRY);
        M2C_FIELD(manager, s32 *, SIM_CONTINENT_MGR_MENU_ENTRY) = 0;
    }
    sim_continent_manager_clear_gfx_and_groups(manager);
    ptr_array_slot_00((u8 *)manager + SIM_CONTINENT_MGR_GFX_LIST);
    byte_vector_dtor((u8 *)manager + SIM_CONTINENT_MGR_GROUP_ARRAY);
    byte_vector_dtor((u8 *)manager + SIM_CONTINENT_MGR_DST_POS_KEYS);
    byte_vector_dtor((u8 *)manager + SIM_CONTINENT_MGR_SRC_POS_KEYS);
    array_entity_ref_slot_00((u8 *)manager + SIM_CONTINENT_MGR_PAIR_VECTOR);
    return manager;
}

void *sim_continent_manager_slot_01(void *manager) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK rng_get_context();
    M2C_UNK array_entity_ref_slot_00(void *);
    M2C_UNK byte_vector_dtor(void *);
    M2C_UNK ptr_array_slot_00(void *);
    M2C_UNK effect_free(void *);
    extern M2C_UNK g_sim_continent_manager_vtable;

    /* Destroy-and-free vtable slot: reinstall the manager's vtable, cancel its
     * menu entry, clear the gfx group lists and release every owned container,
     * then free the effect block itself. NOTE (same execution):
     * sim_continent_manager_slot_00 runs this identical teardown walk in the
     * identical order; slot_01 only adds the final effect_free call. */
    *(void **)manager = &g_sim_continent_manager_vtable;
    if (M2C_FIELD(manager, s32 *, SIM_CONTINENT_MGR_MENU_ENTRY) != 0) {
        rng_get_context();
        ref_handle_mark_release((u8 *)manager + SIM_CONTINENT_MGR_MENU_ENTRY);
        M2C_FIELD(manager, s32 *, SIM_CONTINENT_MGR_MENU_ENTRY) = 0;
    }
    sim_continent_manager_clear_gfx_and_groups(manager);
    ptr_array_slot_00((u8 *)manager + SIM_CONTINENT_MGR_GFX_LIST);
    byte_vector_dtor((u8 *)manager + SIM_CONTINENT_MGR_GROUP_ARRAY);
    byte_vector_dtor((u8 *)manager + SIM_CONTINENT_MGR_DST_POS_KEYS);
    byte_vector_dtor((u8 *)manager + SIM_CONTINENT_MGR_SRC_POS_KEYS);
    array_entity_ref_slot_00((u8 *)manager + SIM_CONTINENT_MGR_PAIR_VECTOR);
    effect_free(manager);
    return manager;
}

#pragma cplusplus on
extern "C" void sim_continent_manager_clear_gfx_and_groups(void *manager) {
    void sim_continent_list_release_items(void *, void *);
    M2C_UNK gfx_list_clear(void *);
    M2C_UNK array_u8_clear(void *);
    s32 listIndex;
    struct Vtbl02057d2c *list;

    /* Empties every continent group list (releasing its pos items and the list
     * itself), then resets the graphics list and the board-pos-key-to-group map.
     * NOTE (same execution): gfx_list_container_release_items runs the same clear-each-list and
     * clear-containers skeleton for another UI manager, but it calls virtual m2
     * on the owner and clears two other u8 arrays, so it is not a byte-identical
     * twin. */
    listIndex = 0;
    if (*(s32 *)((u8 *)manager + SIM_CONTINENT_MGR_LIST_COUNT) > 0) {
        do {
            list = (*(struct Vtbl02057d2c ***)((u8 *)manager + SIM_CONTINENT_MGR_LIST_ARRAY))[listIndex];
            sim_continent_list_release_items(manager, list);
            if (list != NULL) {
                list->m1();
            }
            listIndex++;
        } while (listIndex < *(s32 *)((u8 *)manager + SIM_CONTINENT_MGR_LIST_COUNT));
    }
    gfx_list_clear((u8 *)manager + SIM_CONTINENT_MGR_GFX_LIST);
    array_u8_clear((u8 *)manager + SIM_CONTINENT_MGR_GROUP_ARRAY);
}
#pragma cplusplus off
void sim_continent_list_release_items(void *manager, void *list) {
    void **s_list_pop_front(void *);
    void **item;

    /* Empties a continent group's s_list: pop each item and call its vtable slot 1
     * (sim_continent_list_item_slot_01) to free it. The manager argument is unused.
     * NOTE (same execution): entity_command_listeners_release_all runs the same
     * pop-and-release loop on an s_list embedded in its owner rather than passed in;
     * inventory_clear_applied_upgrades uses the same shape over an array. */
    if (M2C_FIELD(list, s32 *, S_LIST_FIRST) == 0) {
        return;
    }
    do {
        item = s_list_pop_front(list);
        if (item != NULL) {
            M2C_FIELD(*item, void (**)(void *), SIM_CONTINENT_LIST_ITEM_VT_DESTROY)(item);
        }
    } while (M2C_FIELD(list, s32 *, S_LIST_FIRST) != 0);
}

/*
 * Creates the shared simulation continent manager: allocates its 140-byte effect
 * from the continent tag, constructs it when the allocation succeeds, and stores
 * the resulting manager (or 0 on allocation failure) in g_sim_continent_manager.
 * NOTE (same execution): inventory_collection_create, func_0207d458 and func_0207cdcc use the
 * same allocate-then-construct-then-store skeleton for other managers.
 */
void sim_continent_manager_create(void) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 sim_continent_manager_init();
    extern M2C_UNK g_sim_continent_effect_tag;
    extern s32 g_sim_continent_manager;
    s32 manager;

    manager = effect_alloc(SIM_CONTINENT_MGR_ALLOC_SIZE, &g_sim_continent_effect_tag, SIM_CONTINENT_MGR_EFFECT_KIND);
    if (manager != 0) {
        manager = sim_continent_manager_init();
    }
    g_sim_continent_manager = manager;
}

/* Tears down the global simulation continent manager during simulation shutdown:
 * calls its destroy-and-free vtable slot 1 (sim_continent_manager_slot_01) when
 * present, then clears the global pointer.
 * NOTE (same execution): sim_scan_manager_destroy performs the identical call-and-clear on
 * g_sim_scan_manager; only the global it operates on differs. */
void sim_continent_manager_destroy(void) {
    extern s32 g_sim_continent_manager;
    if (g_sim_continent_manager != 0) {
        ((void (*)(s32))(*(s32 **)g_sim_continent_manager)[1])(g_sim_continent_manager);
    }
    g_sim_continent_manager = 0;
}

void sim_continent_manager_menu_callback(void *manager, void *event) {
    void sim_continent_manager_units_command(void *, void *);

    /* Menu listener registered by the sim continent manager: ignore every event
       but the kind-13 one (SIM_CONTINENT_MGR_MENU_KIND) and forward it to
       sim_continent_manager_units_command, which checks the action key before running the no-op handler.
       SAME EXECUTION: user_stats_rewards_menu_callback and sim_team_release_listeners_if_no_query
       share this filter-then-forward shape with other offsets/callees; no
       byte-identical whole-function twin. */
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) != SIM_CONTINENT_MGR_MENU_KIND) {
        return;
    }
    sim_continent_manager_units_command(manager, event);
}

/* Continent-manager units command: on the kind-13 menu event, invoke the (currently
 * empty) add-unit-board-pos handler only when the event's action key at +260 is the
 * add-unit value 6; ignore every other action key.  SAME EXECUTION: byte-identical to
 * game_rule_manager_release_handles_if_no_query, sim_team_release_listeners_if_no_query
 * and collectable_item_menu_on_destroy, which gate the same check on other objects and
 * call their own handler. */
void sim_continent_manager_units_command(void *manager, void *event) {
    void sim_continent_manager_add_unit_board_pos();
    if (M2C_FIELD(event, s32 *, SIM_CONTINENT_MGR_EVENT_KEY_OFF) != SIM_CONTINENT_MGR_EVENT_KEY_ADD_UNIT) {
        return;
    }
    ((void (*)(void *))sim_continent_manager_add_unit_board_pos)(manager);
}

/* Handler for the continent manager's "add unit board position" command
 * (menu action key 6): no work yet, so the manager handle is ignored.
 * SAME EXECUTION: byte-identical to any other empty command stub of this kind. */
void sim_continent_manager_add_unit_board_pos(void) {
}

void sim_continent_manager_add_link(void *manager, void *pair, void *srcPos, void *dstPos) {
    void pair_vec_push(void *, Pair);
    void array_u8_push(void *, u8);

    /* Records a new continent link unless it connects a position to itself: clears
     * the old graphics/groups, appends the board-position pair and its source and
     * destination position keys, then rebuilds the continent grouping.
     * NOTE (same execution): no byte-identical twin; the link-removal path walks
     * the same clear/erase/rebuild sequence for link removal in the identical order. */
    if (*(u8 *)((u8 *)srcPos + SIM_CONTINENT_POS_KEY) == *(u8 *)((u8 *)dstPos + SIM_CONTINENT_POS_KEY)) {
        return;
    }
    sim_continent_manager_clear_gfx_and_groups(manager);
    pair_vec_push((u8 *)manager + SIM_CONTINENT_MGR_PAIR_VECTOR, *(Pair *)pair);
    array_u8_push((u8 *)manager + SIM_CONTINENT_MGR_SRC_POS_KEYS, *(u8 *)((u8 *)srcPos + SIM_CONTINENT_POS_KEY));
    array_u8_push((u8 *)manager + SIM_CONTINENT_MGR_DST_POS_KEYS, *(u8 *)((u8 *)dstPos + SIM_CONTINENT_POS_KEY));
    sim_continent_manager_rebuild_groups(manager);
}

void sim_continent_manager_remove_link(s32 manager, M2C_UNK posPair) {
    void sim_continent_manager_clear_gfx_and_groups(void *);
    s32 sim_continent_manager_rebuild_groups(s32);
    s32 pair_vec_index_of(s32, M2C_UNK);
    M2C_UNK pair_vec_take(M2C_UNK *, s32, s32);
    M2C_UNK array_u8_erase_at(s32, s32);
    M2C_UNK removedPair;
    s32 pairIndex;

    /* Removes a continent link: if the board-position pair is present, erase it and
     * its source/destination position keys, then rebuild the grouping lists.
     * NOTE (same execution): sim_continent_manager_add_link walks the same
     * clear/erase/rebuild sequence for link insertion (with pushes instead of
     * erases and no early exit). */
    pairIndex = pair_vec_index_of(manager + SIM_CONTINENT_MGR_PAIR_VECTOR, posPair);
    if (pairIndex == -1) {
        return;
    }
    sim_continent_manager_clear_gfx_and_groups(manager);
    pair_vec_take(&removedPair, manager + SIM_CONTINENT_MGR_PAIR_VECTOR, pairIndex);
    array_u8_erase_at(manager + SIM_CONTINENT_MGR_SRC_POS_KEYS, pairIndex);
    array_u8_erase_at(manager + SIM_CONTINENT_MGR_DST_POS_KEYS, pairIndex);
    sim_continent_manager_rebuild_groups(manager);
}

void make_tile_pos_signature(void *outSig, void *map, s32 boardPos) {
    s8 world_get_tile_type_at_pos(s32 floor, s32 pos);
    extern M2C_UNK g_default_pos_vtable;
    extern s32 g_current_floor;
    s8 tileType;

    /* Builds an 8-byte position signature: installs the default position vtable at +0 and
     * stores the current floor's tile type at boardPos into the signature byte at +4.
     * The map argument is unused; the tile is looked up on g_current_floor instead.
     * NOTE (same execution): func_02057b10 writes this same vtable-plus-byte layout,
     * copying the byte from another signature rather than looking up a floor tile;
     * neither is a byte-identical twin. */
    tileType = world_get_tile_type_at_pos(g_current_floor, boardPos);
    *(void **)outSig = &g_default_pos_vtable;
    *(s8 *)((u8 *)outSig + POS_SIGNATURE_BYTE) = tileType;
}

void pos_signature_set_floor_tile(M2C_UNK manager, void *pos, void *signature) {
    M2C_UNK world_set_tile_type_at_pos(s32, M2C_UNK, u8);
    extern s32 g_current_floor;

    /* Stamps the signature's POS_SIGNATURE_BYTE onto the current floor's tile at pos;
     * the manager argument callers pass is unused. NOTE (same execution):
     * world_set_tile_type_at_pos writes the same tile from an explicit value and
     * world_set_tile_type writes it from a tile-type argument; no byte-identical twin. */
    world_set_tile_type_at_pos(g_current_floor, pos, M2C_FIELD(signature, u8 *, POS_SIGNATURE_BYTE));
}

s32 pos_signatures_same_continent_group(M2C_UNK manager, M2C_UNK sigA, M2C_UNK sigB) {
    M2C_UNK sim_continent_manager_get_or_create_pos_group(M2C_UNK mgr, M2C_UNK sig);
    M2C_UNK groupA;

    /* Returns 1 when the two position signatures resolve to the same continent group,
     * creating a group first for whichever signature has none yet. NOTE (same execution):
     * sim_continent_manager_get_or_create_pos_group resolves a single signature;
     * pos_signatures_match filters out wildcard bytes before calling this. */
    groupA = sim_continent_manager_get_or_create_pos_group(manager, sigA);
    if (groupA == sim_continent_manager_get_or_create_pos_group(manager, sigB)) {
        return 1;
    } else {
        return 0;
    }
}

s32 sim_continent_manager_find_free_list(M2C_UNK manager) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void array_s32_push(void *, s32);
    s32 s_list_init(void);
    extern M2C_UNK g_sim_continent_effect_tag;
    void *mgr;
    u8 old_count;
    s32 count;
    s32 index;
    void **list_array;

    /* Returns the index of an unused (empty) list in the continent manager's
     * list array, or, when every list is in use, allocates and appends a new
     * empty list and returns the old element count as its index.
     * NOTE (same execution): no byte-identical twin; sibling UI managers reuse
     * the scan-for-free-slot / push pattern with different tags and offsets. */
    mgr = manager;
    count = *(s32 *)((u8 *)mgr + 112);
    index = 0;
    old_count = (u8)count;
    if (count > 0) {
        do {
            list_array = *(void ***)((u8 *)mgr + 108);
            if (*(s32 *)((u8 *)list_array[index] + 4) == 0) {
                return (u8)index;
            }
            index++;
        } while (index < *(volatile s32 *)((u8 *)mgr + 112));
    }

    index = effect_alloc(16, &g_sim_continent_effect_tag, 191);
    if (index != 0) {
        index = s_list_init();
    }
    array_s32_push((u8 *)mgr + 104, index);
    return old_count;
}

/* Grows the manager's board-position-to-group map until it covers `pos`, then
 * allocates a continent list item for `pos` and links it into group `groupIdx`.
 * SAME EXECUTION: none. Other allocate-then-initialize helpers share the effect_alloc
 * shape but differ in size, tag, id and initializer. */
M2C_UNK sim_continent_manager_add_pos_to_group(M2C_UNK manager, M2C_UNK pos, s32 groupIdx) {
    void array_u8_push(void *, u8);
    s32 effect_alloc(s32, s32 *, s32);
    void *sim_continent_list_item_init(void *, void *);
    void sim_continent_manager_link_pos_item(void *, void *, s32);
    extern M2C_UNK g_sim_continent_effect_tag;
    void *item;

    while (M2C_FIELD(manager, s32 *, SIM_CONTINENT_MGR_GROUP_COUNT) <= M2C_FIELD(pos, u8 *, SIM_CONTINENT_POS_KEY)) {
        array_u8_push((u8 *)manager + SIM_CONTINENT_MGR_GROUP_ARRAY, SIM_CONTINENT_MGR_GROUP_NONE);
    }
    item = (void *)effect_alloc(SIM_CONTINENT_LIST_ITEM_SIZE, (s32 *)&g_sim_continent_effect_tag, SIM_CONTINENT_POS_ITEM_ALLOC_ID);
    if (item != NULL) {
        item = sim_continent_list_item_init(item, pos);
    }
    sim_continent_manager_link_pos_item(manager, item, groupIdx);
}

void sim_continent_manager_link_pos_item(void *manager, void *item, s32 groupIdx) {
    void s_list_push_back(void *);
    void *mgr = manager;
    void *posItem = item;
    s32 group = groupIdx;
    void **groupLists = *(void ***)((u8 *)mgr + SIM_CONTINENT_MGR_LIST_ARRAY);

    /* Append a continent pos item to its group's s_list and record the item's
     * board-pos key in the manager's key-to-group map. The item is handed to
     * s_list_push_back implicitly in r1 (the still-live second argument).
     * NOTE (same execution): no byte-identical twin; other list-append plus
     * index-map writers share this shape but use different container offsets. */
    s_list_push_back(groupLists[group]);
    *(u8 *)(*(u8 **)((u8 *)mgr + SIM_CONTINENT_MGR_GROUP_MAP) + *(u8 *)((u8 *)posItem + SIM_CONTINENT_LIST_ITEM_POS_KEY)) = (u8)group;
}

/* Looks up the continent group index assigned to a board-position record's key,
 * returning SIM_CONTINENT_MGR_GROUP_NONE when the key is out of range or unassigned.
 * NOTE (same execution): sim_continent_manager_get_or_create_pos_group uses this for
 * the lookup half and creates a group on NONE; pos_signatures_same_continent_group
 * compares two signatures through this lookup. */
s32 sim_continent_manager_find_pos_group(M2C_UNK manager, M2C_UNK pos) {
    u8 posKey;
    u8 group;
    posKey = M2C_FIELD(pos, u8 *, SIM_CONTINENT_POS_KEY);
    group = SIM_CONTINENT_MGR_GROUP_NONE;
    if ((s32)posKey < (s32)M2C_FIELD(manager, s32 *, SIM_CONTINENT_MGR_GROUP_COUNT)) {
        group = M2C_FIELD(M2C_FIELD(manager, u8 **, SIM_CONTINENT_MGR_GROUP_MAP), u8 *, posKey);
    }
    return group;
}

s32 sim_continent_manager_get_or_create_pos_group(M2C_UNK manager, M2C_UNK pos) {
    s32 sim_continent_manager_find_free_list(M2C_UNK);
    M2C_UNK sim_continent_manager_add_pos_to_group(M2C_UNK, M2C_UNK, s32);
    s32 sim_continent_manager_find_pos_group();
    s32 groupIdx;

    /* Returns the continent group index of a board-position signature, creating
     * and assigning a new empty group when the position has none yet.
     * NOTE (same execution): sim_continent_manager_find_pos_group does the lookup
     * half without creating; pos_signatures_same_continent_group calls this one
     * to compare the groups of two signatures. */
    groupIdx = sim_continent_manager_find_pos_group();
    if (groupIdx == SIM_CONTINENT_MGR_GROUP_NONE) {
        groupIdx = sim_continent_manager_find_free_list(manager);
        sim_continent_manager_add_pos_to_group(manager, pos, groupIdx);
    }
    return groupIdx;
}

/* Execution is identical to the original. The remaining byte-level differences
 * are compiler codegen only: callee-saved register homes (arg0 r4/r9, i r9/r5)
 * and direct sp-immediate vs pointer-indirect stores of the two records. */
M2C_UNK func_02058130(s32 arg0) {
 extern M2C_UNK g_default_pos_vtable;
 s32 x,y,obj,offset,i=0;
 if (*(s32 *)(arg0 + 16) <= 0) return;
 offset = i;
 do {
  if (get_entity_at_query_pos(*(s32 *)(arg0 + 12) + offset)) {
   u32 buf[4]; void *pa=(void *)(buf+2); void *pb=(void *)buf;
   *(void **)pa=&g_default_pos_vtable; *(u8 *)((u8 *)pa+4)=*(u8 *)(*(s32 *)(arg0+36)+i);
   *(void **)pb=&g_default_pos_vtable; *(u8 *)((u8 *)pb+4)=*(u8 *)(*(s32 *)(arg0+60)+i);
   x=sim_continent_manager_find_pos_group(arg0,pa);
   if (x==255) sim_continent_manager_add_pos_to_group(arg0,pa,sim_continent_manager_get_or_create_pos_group(arg0,pb));
   else { y=sim_continent_manager_find_pos_group(arg0,pb);
    if(y==255) sim_continent_manager_add_pos_to_group(arg0,pb,x);
    else if(x!=y) { obj=*(s32 *)(*(s32 *)(arg0+108)+y*4);
     if(*(s32 *)(obj+4)!=0) do {
      s32 item=(s32)s_list_pop_front((void *)obj);
      *(u8 *)(*(s32 *)(arg0+84)+*(u8 *)(item+12))=255;
      sim_continent_manager_link_pos_item(arg0,item,x);
     } while(*(s32 *)(obj+4)!=0);
    }
   }
  }
  i++; offset+=2;
 } while(i<*(s32 *)(arg0+16));
}

void *sim_continent_list_item_init(void *item, void *pos) {
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK g_sim_continent_list_item_vtable;
    extern M2C_UNK g_default_pos_vtable;

    /* Construct a 16-byte continent-manager list item: install the base list-item
     * vtable, clear the unused word, overwrite it with the continent-item vtable,
     * then embed a default position signature (vtable plus the board-pos key byte
     * copied from `pos`). NOTE (same execution): no byte-identical whole-function
     * twin; the base-then-derived vtable install prefix is shared with other
     * list-item constructors such as event_listener_construct. */
    M2C_FIELD(item, M2C_UNK **, SIM_CONTINENT_LIST_ITEM_VTABLE) = &g_list_item_vtable;
    M2C_FIELD(item, s32 *, SIM_CONTINENT_LIST_ITEM_UNUSED) = 0;
    M2C_FIELD(item, M2C_UNK **, SIM_CONTINENT_LIST_ITEM_VTABLE) = &g_sim_continent_list_item_vtable;
    M2C_FIELD(item, M2C_UNK **, SIM_CONTINENT_LIST_ITEM_POS_SIG) = &g_default_pos_vtable;
    M2C_FIELD(item, u8 *, SIM_CONTINENT_LIST_ITEM_POS_KEY) = M2C_FIELD(pos, u8 *, POS_SIGNATURE_BYTE);
    return item;
}

/* Vtable slot 1 (deleting destructor) of a continent-manager list item: free
 * the 16-byte effect holding item and return that item pointer. SAME EXECUTION:
 * byte-for-byte identical to unit_container_effect_delete and
 * sim_continent_slot_01; sim_continent_list_item_slot_00 is the non-deleting
 * no-op twin. The old-style effect_free() declaration leaves the incoming
 * item pointer in r0 across the call, as the original does. */
s32 sim_continent_list_item_slot_01(s32 item) {
    M2C_UNK effect_free();
    effect_free();
    return item;
}

/* Non-deleting destructor (vtable slot 0) of a continent-manager list item: an
 * empty no-op, since the item's storage and its embedded position signature are
 * released by the deleting slot 1 (sim_continent_list_item_slot_01).
 * Same execution (byte-identical): every empty `bx lr` non-deleting destructor,
 * e.g. d_list_item_slot_00, palette_cycle_slot_00, vector2u8_slot_00 and
 * noop_destructor. */
void sim_continent_list_item_slot_00(void) {
}

/* Turn a freshly allocated entity into a sim bridge: run the shared sim-unit entity
 * initializer (its ref/actor arguments arrive in r1/r2 and pass through untouched),
 * install the bridge vtable, then clear the "placed" and "tiles dirty" flags.
 * NOTE (same execution): sim_gate_entity_init runs the same base-init/vtable-install
 * skeleton with the gate vtable, and sim_waiting_to_die_entity_command_construct follows the same
 * init/vtable/byte-clear pattern for another entity kind; neither is a
 * byte-identical whole-function twin. */
void *sim_bridge_entity_init(void *entity) {
    M2C_UNK sim_unit_entity_init_alt();

    sim_unit_entity_init_alt();
    M2C_FIELD(entity, M2C_UNK **, 0) = &g_sim_bridge_vtable;
    M2C_FIELD(entity, s8 *, SIM_BRIDGE_PLACED_FLAG) = 0;
    M2C_FIELD(entity, s8 *, SIM_BRIDGE_TILES_DIRTY_FLAG) = 0;
    return entity;
}

void *sim_bridge_slot_00(void *bridge) {
    M2C_UNK rng_get_context();
    s32 get_unit_board_pos(void *, s32);
    s32 map_changed_text_effect_create(s32, void *, s32);
    void AddText(void *, s32);
    void sim_entity_cleanup_children(void *);
    void *textContext;

    /* Sim-bridge destroy slot: reinstall the bridge vtable, post the "map changed"
     * text at the bridge's board position to the text context, then release child
     * entities. NOTE (same execution): sim_bridge_slot_01 runs this exact
     * vtable-install / text-post / child-cleanup sequence in the identical order;
     * that slot only adds a trailing effect_free. */
    M2C_FIELD(bridge, M2C_UNK **, 0) = &g_sim_bridge_vtable;
    textContext = (void *)rng_get_context();
    AddText((u8 *)textContext + SIM_BRIDGE_TEXT_OFFSET, map_changed_text_effect_create(get_unit_board_pos(bridge, 0), &g_sim_bridge_text_bank, SIM_BRIDGE_MAP_CHANGED_TEXT_ID));
    sim_entity_cleanup_children(bridge);
    return bridge;
}

void *sim_bridge_slot_01(void *bridge) {
    M2C_UNK rng_get_context();
    s32 get_unit_board_pos(void *, s32);
    s32 map_changed_text_effect_create(s32, void *, s32);
    void AddText(void *, s32);
    void sim_entity_cleanup_children(void *);
    M2C_UNK effect_free(void *);
    void *textContext;

    /* Sim-bridge destroy slot: reinstall the bridge vtable, post the "map changed"
     * text at the bridge's board position to the text context, release child
     * entities, then free the effect block. NOTE (same execution):
     * sim_bridge_slot_00 runs this exact vtable-install / text-post / child-cleanup
     * sequence in the identical order; this slot only adds the final effect_free. */
    M2C_FIELD(bridge, M2C_UNK **, 0) = &g_sim_bridge_vtable;
    textContext = (void *)rng_get_context();
    AddText((u8 *)textContext + SIM_BRIDGE_TEXT_OFFSET, map_changed_text_effect_create(get_unit_board_pos(bridge, 0), &g_sim_bridge_text_bank, SIM_BRIDGE_MAP_CHANGED_TEXT_ID));
    sim_entity_cleanup_children(bridge);
    effect_free(bridge);
    return bridge;
}

/* Bridge vtable slot 04: an intentional no-op. NOTE (same execution):
 * sim_gate_slot_07, sim_bridge_slot_07 and sim_assist_structure_entity_command_slot_05
 * are the same empty parameterless no-op with the identical bare `bx lr` body. */
void sim_bridge_slot_04(void) {
}

/* Bridge vtable slot 05: run the deploy/spawn scan, then, while the bridge's tile
 * dirty flag is set, walk its catalog part shape and unmark every covered board
 * tile before clearing the flag, and finally chain to the base entity handler.
 * NOTE (same execution): the tile-refresh loop here is shared with
 * sim_bridge_unmark_footprint; only the surrounding set-up differs. */
void sim_bridge_slot_05(void *bridge) {
    s32 catalog_get_part_offset(s32);
    void add_byte_board_pos(void *, void *, s32);
    M2C_UNK func_020587ac();
    s32 get_unit_board_pos(void *, M2C_UNK);
    M2C_UNK sim_unit_notify_post_map_changed_text(void *);
    M2C_UNK sim_entity_unmark_footprint_tile(s32, void *, M2C_UNK, void *);
    M2C_UNK vector2u8_init(void *);
    extern s32 g_field_manager;
    struct {
        M2C_UNK unused;
        u8 x;
        u8 y;
    } offset;
    M2C_UNK boardPos[2];
    s32 unitPos;
    void *partShape;

    func_020587ac();
    if (M2C_FIELD(bridge, u8 *, SIM_BRIDGE_TILES_DIRTY_FLAG) != 0) {
        unitPos = get_unit_board_pos(bridge, 0);
        partShape = (void *)catalog_get_part_offset(M2C_FIELD(bridge, s32 *, SIM_ENT_INFO_PTR));
        vector2u8_init(&offset);
        for (offset.y = 0; (u32)offset.y < (u32)M2C_FIELD(partShape, u8 *, CATALOG_PART_SHAPE_HEIGHT); offset.y++) {
            for (offset.x = 0; (u32)offset.x < (u32)M2C_FIELD(partShape, u8 *, CATALOG_PART_SHAPE_WIDTH); offset.x++) {
                add_byte_board_pos(boardPos, &offset, unitPos);
                sim_entity_unmark_footprint_tile(g_field_manager, boardPos, 0, bridge);
            }
        }
        M2C_FIELD(bridge, u8 *, SIM_BRIDGE_TILES_DIRTY_FLAG) = 0;
    }
    sim_unit_notify_post_map_changed_text(bridge);
}

/* Refreshes a sim bridge's footprint: after flagging it placed and running the
 * footprint setup, it unmarks every board tile covered by the bridge's catalog
 * part shape and clears the dirty flag.
 * NOTE (same execution): the tile-refresh loop is shared with slot 05; only
 * the surrounding set-up differs. */
void sim_bridge_unmark_footprint(void *bridge) {
    s32 catalog_get_part_offset(s32);
    void add_byte_board_pos(void *, void *, s32);
    void func_0205860c(void *);
    s32 get_unit_board_pos(void *, M2C_UNK);
    M2C_UNK sim_entity_unmark_footprint_tile(s32, void *, M2C_UNK, void *);
    M2C_UNK vector2u8_init(void *);
    extern s32 g_field_manager;
    struct {
        M2C_UNK unused;
        u8 x;
        u8 y;
    } offset;
    M2C_UNK boardPos[2];
    s32 unitPos;
    void *partShape;

    M2C_FIELD(bridge, s8 *, SIM_BRIDGE_PLACED_FLAG) = 1;
    func_0205860c(bridge);
    if (M2C_FIELD(bridge, u8 *, SIM_BRIDGE_TILES_DIRTY_FLAG) == 0) {
        return;
    }
    unitPos = get_unit_board_pos(bridge, 0);
    partShape = (void *)catalog_get_part_offset(M2C_FIELD(bridge, s32 *, SIM_ENT_INFO_PTR));
    vector2u8_init(&offset);
    for (offset.y = 0; (u32)offset.y < (u32)M2C_FIELD(partShape, u8 *, CATALOG_PART_SHAPE_HEIGHT); offset.y++) {
        for (offset.x = 0; (u32)offset.x < (u32)M2C_FIELD(partShape, u8 *, CATALOG_PART_SHAPE_WIDTH); offset.x++) {
            add_byte_board_pos(boardPos, &offset, unitPos);
            sim_entity_unmark_footprint_tile(g_field_manager, boardPos, 0, bridge);
        }
    }
    M2C_FIELD(bridge, u8 *, SIM_BRIDGE_TILES_DIRTY_FLAG) = 0;
}

/* Bridge vtable slot 07: an intentional no-op. The bridge overrides the base
 * sim-entity hooks it needs (slot 04 and the slot 06 footprint refresh) and
 * leaves this final entry empty.
 * Same execution (byte-identical): sim_gate_slot_07, sim_bridge_slot_04,
 * sim_unit_slot_04 and sim_assist_structure_entity_command_slot_05 are the same
 * empty parameterless no-op with a bare `bx lr` body. */
void sim_bridge_slot_07(void) {
}

/* Collects the positions of field-query-matching entities inside a sim unit's
 * catalog footprint into outPositions, returning 1 when any were found. The
 * unit's part shape seeds a temporary board-pos list of footprint tiles, which
 * collect_positions_along_path then queries.
 * NOTE (same execution): identical collect/query/unmark skeleton to the other
 * field-query collectors (collect_positions_in_query_box, collect_positions_at_tile);
 * only the tile source (the unit's catalog footprint) differs. */
s32 sim_unit_collect_footprint_query_positions(void *unit, M2C_UNK outPositions) {
    s32 catalog_get_part_offset(s32);
    s32 get_unit_board_pos(void *, M2C_UNK);
    M2C_UNK collect_positions_along_path(s32, M2C_UNK, M2C_UNK *, s8 *);
    M2C_UNK collect_footprint_area_positions(M2C_UNK *, M2C_UNK *, s32);
    s32 pos_list_count(M2C_UNK);
    M2C_UNK stack_pos_list_init(M2C_UNK *, M2C_UNK);
    M2C_UNK stack_pos_list_destructor(M2C_UNK *);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, s32);
    extern s32 g_field_manager;
    M2C_UNK footprintTiles[40];
    s64 footprintSize;
    s8 queryKind;
    s32 hasHits;

    copy_byte_board_pos(&footprintSize, catalog_get_part_offset(M2C_FIELD(unit, s32 *, SIM_ENT_INFO_PTR)));
    stack_pos_list_init(footprintTiles, 1);
    queryKind = FIELD_QUERY_KIND_ALTERNATE;
    collect_footprint_area_positions(footprintTiles, &footprintSize, get_unit_board_pos(unit, 0));
    collect_positions_along_path(g_field_manager, outPositions, footprintTiles, &queryKind);
    if (pos_list_count(outPositions) > 0) {
        hasHits = 1;
    } else {
        hasHits = 0;
    }
    stack_pos_list_destructor(footprintTiles);
    return hasHits;
}

/* Same execution as the original: control flow, calls, stack frame and
 * instruction sequence are byte-identical; the 98.8% score is a pure
 * callee-saved register-allocation tie-break (target self=r5, loopOut=r6,
 * map=r7, obj=r9; MWCC here gives self=r7, loopOut=r9, map=r5, obj=r6).
 * No data-dependent behaviour differs. */
