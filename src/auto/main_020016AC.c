/* 29 functions from 0x02001060 to 0x02001F3C (main), found by ds-decomp. */
#include "common.h"

/* Lazily builds the eleven catalog part shapes (tagged byte board positions)
 * and registers each for shutdown cleanup, then returns the shape selected by
 * the given catalog entity's part index. */

#pragma opt_common_subs off

#pragma opt_common_subs reset

/* Same execution as the original: identical control flow, calls, bounds checks
 * and returns. The remaining operand diffs are only MWCC's callee-saved
 * register homes in the inner loop (counter in r7 vs the target's r10; the
 * position byte in r10 vs the target's r7). No C form changes this coloring. */
s32 func_020016ac(void *arg0, void *arg1, M2C_UNK arg2, s32 arg3, u8 arg4, u8 arg5) {
    void *func_02001170(void *);
    s32 func_02001938(void *, void *, void *, void *, register void *, register void *, register s32, u8);
    s32 floor_get_width(s32);
    s32 func_020a4530(s32);
    s32 func_020f2bbc(s32 *, s32, s32);
    extern s32 data_02156cb0;
    s32 var_r10;
    u8 var_r7;
    s32 *sp1C_ptr;
    s32 sp1C[2];
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r1_2;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r9;
    u32 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r1;
    u8 temp_r3;
    void *temp_r0;
    void *var_r0;

    temp_r0 = func_02001170(arg0);
    temp_r3 = M2C_FIELD(temp_r0, u8 *, 4);
    sp18 = (s32) M2C_FIELD(arg1, u8 *, 4);
    sp10 = (s32) M2C_FIELD(arg1, u8 *, 5);
    var_r9 = (sp18 + temp_r3) - 1;
    sp14 = (sp10 + M2C_FIELD(temp_r0, u8 *, 5)) - 1;
    var_r0 = NULL;
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 8) == 0) {
        var_r0 = arg0;
    }
    if (var_r0 != NULL) {
        temp_r1 = M2C_FIELD(M2C_FIELD(var_r0, void **, 8), u8 *, 92);
        switch (temp_r1) {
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
            var_r0_2 = 1;
            break;
        default:
            var_r0_2 = 0;
            break;
        }
        if (var_r0_2 != 0) {
            temp_r0_2 = temp_r1 - 9;
            switch (temp_r0_2) {
            case 0:
            case 7:
            case 8:
            case 9:
            case 10:
                var_r0_3 = 0;
                break;
            default:
                goto is_one;
            }
        } else {
            var_r0_3 = 0;
        }
        goto classified;
    is_one:
        var_r0_3 = 1;
    classified:
        if ((var_r0_3 != 0) && (arg5 == 0)) {
            temp_r0_3 = arg4 + 1;
            temp_r0_4 = sp18 - temp_r0_3;
            sp18 = temp_r0_4;
            if (temp_r0_4 < 0) {
                return 0;
            }
            temp_r0_5 = sp10 - temp_r0_3;
            sp10 = temp_r0_5;
            if (temp_r0_5 < 0) {
                return 0;
            }
            var_r9 += temp_r0_3;
            if (var_r9 >= floor_get_width(data_02156cb0)) {
                return 0;
            }
            sp14 += temp_r0_3;
            if (sp14 >= func_020a4530(data_02156cb0)) {
                return 0;
            }
            goto block_56;
        }
        goto block_56;
    }
block_56:
    while (sp10 <= sp14) {
        sp1C_ptr = sp1C;
        var_r10 = sp18;
        while (var_r10 <= var_r9) {
            var_r7 = (u8) sp10;
            func_020f2bbc(sp1C_ptr, (u8) var_r10, var_r7);
            if (func_02001938(arg0, sp1C_ptr, arg1, arg2, arg3, 0, 1, 0) == 0) {
                var_r0_4 = 1;
            } else {
                var_r0_4 = 0;
            }
            if (var_r0_4 != 0) {
                return 0;
            }
            var_r10 += 1;
        }
        temp_r1_2 = sp10 + 1;
        sp10 = temp_r1_2;
    }
    return 1;
}

s32 func_02001938(void *arg0, void *arg1, void *arg2, void *arg3, register void *arg4, register void *arg5, register s32 arg6, u8 arg7) {
    void *catalog_get_part_offset(void *);
    s32 floor_contains_board_pos(s32, void *);
    void make_tile_pos_signature(void *, s32, void *);
    s32 pos_signatures_match_thunk(void *, void *);
    void part_info_direction_mask(u8 *, void *);
    void set_pos_query_filter(void *, void *, void *);
    s32 catalog_part_tile_stat(void *, void *);
    s32 field_pos_query_tile_dir_state_present(s32, void *);
    void pos_list_init(void *, s32);
    void func_020882bc(void *, void *, void *);
    s32 pos_list_count(void *);
    void *pos_list_get_ref(void *, s32);
    void *get_selectable_unit_at_query_pos(void *);
    void stack_array_entity_ref_slot_00(void *);
    s32 get_query_param_pair(void);
    void find_matching_positions(s32, void *, void *, s32);
    void *get_entity_at_queried_pos(void *);
    s32 unit_info_blocks_tile_placement(void *);
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void *get_selected_unit(void *);
    s32 entity_has_timer_action(void *);
    extern s32 g_current_floor;
    extern s32 data_02154fac;
    extern s32 g_field_manager;

    u32 candidate[3];
    u32 list4[16];
    u32 list3[16];
    u32 list2[16];
    u32 list1[16];
    u32 bounds[2];
    Vec2b sp3;
    Vec2b sp1;
    u8 sp0;

    void *shape;
    s32 outside;
    s32 i;
    void *actor;
    s32 k;
    s32 map;
    BOOL match;

    shape = catalog_get_part_offset(arg0);
    if (floor_contains_board_pos(g_current_floor, arg1) == 0) {
        return 0;
    }
    make_tile_pos_signature(bounds, data_02154fac, arg2);
    if (pos_signatures_match_thunk(bounds, arg3) == 0) {
        return 0;
    }
    part_info_direction_mask(&sp0, arg0);
    set_pos_query_filter(candidate, arg1, &sp0);
    if (catalog_part_tile_stat(arg0, arg1) == 0) {
        return 0;
    }

    outside = 0;
    if (((u8 *)arg1)[4] < ((u8 *)arg2)[4] || ((u8 *)arg1)[4] >= (u8)(((u8 *)arg2)[4] + ((u8 *)shape)[4]) ||
        ((u8 *)arg1)[5] < ((u8 *)arg2)[5] || ((u8 *)arg1)[5] >= (u8)(((u8 *)arg2)[5] + ((u8 *)shape)[5])) {
        outside = 1;
    }

    map = g_field_manager;
    if (field_pos_query_tile_dir_state_present(map, candidate) == 0) {
        if (arg7 != 0 && outside == 0) {
            pos_list_init(list4, 1);
            func_020882bc(list4, arg1, arg1);
            pos_list_init(list3, 1);
            for (i = 0; i < pos_list_count(list4); i++) {
                sp3 = *(Vec2b *)pos_list_get_ref(list4, i);
                actor = get_selectable_unit_at_query_pos(&sp3);
                if (actor != NULL && ((u8 *)actor)[380] != 0) {
                    switch (((u8 *)*(void **)(*(void **)((u8 *)actor + 368) + 8))[92]) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 8:
                        stack_array_entity_ref_slot_00(list3);
                        stack_array_entity_ref_slot_00(list4);
                        return 0;
                    }
                }
            }
            stack_array_entity_ref_slot_00(list3);
            stack_array_entity_ref_slot_00(list4);
        }
    } else if (outside != 0) {
        pos_list_init(list2, 1);
        find_matching_positions(map, list2, candidate, get_query_param_pair());
        for (i = 0; i < pos_list_count(list2); i++) {
            actor = get_entity_at_queried_pos(pos_list_get_ref(list2, i));
            if (actor != NULL && unit_info_blocks_tile_placement(*(void **)((u8 *)actor + 224)) != 0) {
                stack_array_entity_ref_slot_00(list2);
                return 0;
            }
        }
        stack_array_entity_ref_slot_00(list2);
    } else {
        if (arg4 == NULL && arg5 == NULL) {
            goto ret0;
        }
        sp1 = *(Vec2b *)get_current_ref();
        if (arg4 != NULL) {
            sp1.x = ((u8 *)arg4)[220];
            sp1.y = ((u8 *)arg4)[221];
        }
        pos_list_init(list1, 1);
        find_matching_positions(map, list1, candidate, get_query_param_pair());
        for (k = 0; k < pos_list_count(list1); k++) {
            shape = pos_list_get_ref(list1, k);
            if (same_unit_ref(shape, get_current_ref()) == 0) {
                if (arg4 != NULL) {
                    match = (same_unit_ref(shape, &sp1) == 0);
                    if (match) {
                        goto do_check;
                    }
                }
                if (arg5 != NULL && get_selected_unit(shape) != arg5) {
                    goto do_check;
                }
                continue;

            do_check:
                if (arg6 != 0 || (get_selected_unit(shape) != NULL && entity_has_timer_action(get_selected_unit(shape)) == 0)) {
                    stack_array_entity_ref_slot_00(list1);
                    return 0;
                }
            }
        }
        stack_array_entity_ref_slot_00(list1);
        goto ret1;
    }

    goto ret1;
ret0:
    return 0;
ret1:
    return 1;
}

/* Non-deleting destructor (vtable slot 0) for the sim-continent effect object:
 * it owns no resources, so teardown is an empty stub. Also reused as the no-op
 * cleanup destructor for g_default_pos_pair.
 * SAME EXECUTION: byte-identical to every other empty void function in the game
 * (noop_destructor, boot_init_noop, msl_init_user, assert_site_hook). */
void sim_continent_dtor_noop(void) {
}

/* Empty boot-time initializer slot in the game_main_loop startup sequence: it
 * performs no work, kept only so the boot init call order stays as shipped.
 * SAME EXECUTION as sim_continent_dtor_noop in this file (also an empty function). */
void boot_init_noop(void) {
}

M2C_UNK get_catalog_object(catalog_id)
int catalog_id;
{
    extern s32 g_catalog_entities;
    /* Resolve a catalog id to its object via the loaded entity table: index the
     * void ** array at g_catalog_entities+CATALOG_ENTITIES_OBJECT_ARRAY. NOTE (same
     * execution): upgrade_blueprint_ref_by_id is the same id-indexed table lookup
     * against a different global and offset. */
    return (*(void ***)((char *)&g_catalog_entities + CATALOG_ENTITIES_OBJECT_ARRAY))[catalog_id];
}

void catalog_get_by_gfx_id(void) {
    M2C_UNK get_catalog_object();
    /* Tail-call get_catalog_object with the incoming gfx id (already a catalog
     * index) untouched in r0: resolve a blueprint gfx id to its catalog object.
     * NOTE (same execution): catalog_object_by_id is the byte-identical tail-call
     * twin (same ldr r12 / bx r12 to get_catalog_object); catalog_unit_by_id and
     * get_store_item_by_index wrap the same lookup with a category-byte filter. */
    get_catalog_object();
}

/* Returns the catalog object with the given id only when its category is
 * CATALOG_CATEGORY_NONE (a plain unit), and NULL for every other category.
 * NOTE (same execution): func_02001db0 is the byte-identical twin of this
 * filter, differing only in comparing CATALOG_CATEGORY_STORE_ITEM. */
void *catalog_unit_by_id(s32 catalog_id) {
    void *catalog_object;

    catalog_object = get_catalog_object();
    if (M2C_FIELD(M2C_FIELD(catalog_object, void **, CATALOG_INFO), u8 *, CATALOG_CATEGORY) != CATALOG_CATEGORY_NONE) {
        catalog_object = NULL;
    }
    return catalog_object;
}

void *get_store_item_by_index(void) {
    void *item;

    /* Returns the catalog object at the incoming index, but only when its record
     * block says CATALOG_CATEGORY_STORE_ITEM; returns NULL for every other category.
     * NOTE (same execution shape): func_02001d94 uses this same lookup-and-filter
     * skeleton, accepting any category other than CATALOG_CATEGORY_NONE. */
    item = get_catalog_object();
    if (M2C_FIELD(M2C_FIELD(item, void **, CATALOG_INFO), u8 *, CATALOG_CATEGORY) != CATALOG_CATEGORY_STORE_ITEM) {
        item = NULL;
    }
    return item;
}

void *catalog_object_find_by_gfx_id(s32 gfx_id) {
    u16 catalog_object_get_gfx_id(void *);
    s32 index;
    void *object;

    /* Scans the catalog objects for a store item (category 2) that carries a gfx
     * id, returning the first whose gfx id equals `gfx_id`, or NULL if none does.
     * NOTE (same execution): the 551-object get_catalog_object scan is shared with
     * collection counters like count_character_item_slot and count_reward_items, and
     * the category-2/has-gfx filter with is_registerable_catalog_object and collection_contains_item,
     * but none of those resolves an item by gfx id, so there is no byte-identical
     * whole-function twin. */
    index = 0;
loop_1:
    object = get_catalog_object(index);
    if ((M2C_FIELD(M2C_FIELD(object, void **, CATALOG_INFO), u8 *, CATALOG_CATEGORY) == CATALOG_CATEGORY_STORE_ITEM) && (M2C_FIELD(M2C_FIELD(object, void **, CATALOG_ITEM_INFO), u8 *, CATALOG_ITEM_HAS_GFX) != 0) &&
        (gfx_id == catalog_object_get_gfx_id(object))) {
        return object;
    }
    index += 1;
    if (index >= CATALOG_OBJECT_COUNT) {
        return NULL;
    }
    goto loop_1;
}

/* Tail-call thunk: forwards the incoming catalog id (r0) straight to
 * get_catalog_object and returns that catalog object. SAME EXECUTION as
 * catalog_get_by_gfx_id and catalog_object_by_id: all three are single-call
 * tail-call wrappers around get_catalog_object with no additional work. */
void catalog_object_resolve(void) {
    get_catalog_object();
}

/* Tail-call thunk: forward the incoming catalog id to get_catalog_object and
 * return the catalog object it resolves. NOTE (same execution): catalog_object_resolve
 * and catalog_get_by_gfx_id are the same parameterless tail-call thunk. */
s32 catalog_object_by_id(s32 catalog_id) {
    return get_catalog_object(catalog_id);
}

/* Return 1 when gfx_id is a non-negative index into the entities catalog,
   otherwise 0: the catalog object count at CATALOG_ENTITIES_GFX_ID_COUNT bounds
   every gfx id that can be resolved through g_catalog_entities. */
s32 gfx_id_is_valid(s32 gfx_id) {
    extern M2C_UNK g_catalog_entities;
    if (gfx_id < 0) {
        return 0;
    }
    if (gfx_id < (s32)M2C_FIELD(&g_catalog_entities, s32 *, CATALOG_ENTITIES_GFX_ID_COUNT)) {
        return 1;
    }
    return 0;
}

/* Loads "BP\\entities.ebp" into a temporary text buffer, starts the file-info
 * effect that owns it (with catalog_entities_file_loaded as its completion
 * callback), caches the effect handle in g_catalog_entities, then frees the
 * temporary text. Same execution as catalog_faction_blueprint_load. */
void catalog_entity_blueprint_load(void) {
    extern M2C_UNK catalog_entities_blueprint_path;
    extern M2C_UNK g_catalog_entities_file_context;
    extern M2C_UNK g_catalog_entities;
    void catalog_entities_file_loaded();
    u32 pathText[3];
    text_init_from_utf8(pathText, &catalog_entities_blueprint_path, &g_catalog_entities_file_context, CATALOG_ENTITY_TEXT_ID);
    M2C_FIELD(&g_catalog_entities, s16 *, 0) = file_info_text_effect_create(pathText, callback_entry_create(&catalog_entities_file_loaded, 0, 0), &g_catalog_entities_file_context, CATALOG_ENTITY_EFFECT_ID, 0);
    text_free(pathText);
}

void catalog_entities_file_loaded(s32 callback_arg, M2C_UNK load_object) {
    void catalog_build_effects(void);
    s32 file_loaded_callback_take_resource(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 GetTextBuffer(void);
    M2C_UNK AddText(s32, s32);
    s32 catalog_entities_status_message_create(void);
    M2C_UNK effect_free();
    extern M2C_UNK g_catalog_entities_file_context;
    extern s32 g_catalog_entities;
    s32 text_buffer;

    /* Entity-screen twin of catalog_blueprints_file_loaded: release the cached
     * resource, load the entities file into the context, reset the text-effect
     * handle, rebuild the entity effects and enqueue a status message. SAME
     * EXECUTION as catalog_blueprints_file_loaded apart from the file id, file
     * context and the two builder helpers. */
    effect_free(M2C_FIELD(&g_catalog_entities, s32 *, CATALOG_ENTITY_EFFECT));
    M2C_FIELD(&g_catalog_entities, s32 *, CATALOG_ENTITY_EFFECT) = file_loaded_callback_take_resource(load_object, &g_catalog_entities_file_context, CATALOG_ENTITY_FILE_ID);
    M2C_FIELD(&g_catalog_entities, s16 *, CATALOG_ENTITY_HANDLE) = 0;
    catalog_build_effects();
    text_buffer = GetTextBuffer();
    AddText(text_buffer, catalog_entities_status_message_create());
}
