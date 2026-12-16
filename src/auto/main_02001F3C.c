/* 61 functions from 0x02001F3C to 0x02002F38 (main), found by ds-decomp. */
#include "common.h"
/* Const table of the six unit-blueprint ids whose part effects are searched. */
typedef struct {
    s32 values[CATALOG_PART_BLUEPRINT_COUNT];
} CatalogBlueprintIdTable;
extern const CatalogBlueprintIdTable s_catalog_part_blueprint_ids;

#pragma cplusplus on
struct C002260V {
    virtual void m0();
    virtual void m1();
};
#pragma cplusplus off

void catalog_blueprint_cleanup_rebuild_lists(void *);
void catalog_blueprint_build_effect_lists(void);
void catalog_blueprint_relocate_record_handles(void);

#pragma opt_strength_reduction off
void catalog_build_effects(void) {
    void *collectable_item_blueprint_construct(void *, s32);
    void catalog_item_effect_finalize();
    void catalog_effect_rebase_record_handles(void *, void *);
    void *get_catalog_object(s32);
    void *projectile_blueprint_effect_init(void *, s32);
    void catalog_projectile_effect_finalize();
    void *unit_blueprint_construct(void *, s32);
    void catalog_unit_effect_finalize();
    s32 effect_alloc();
    void array_s32_push();
    extern M2C_UNK g_catalog_entities_file_context;
    extern M2C_UNK g_catalog_entities;
    extern M2C_UNK g_catalog_entities_effect_list;

    s32 effectSize;
    void *pool;
    s32 effectSize2;
    s32 recIndex;
    u8 *rec;
    void *effect;
    s32 objIndex;

    /* Rebuild the catalog's effect/blueprint list from the loaded record table:
       allocate and register one effect per record, then resolve each catalog
       object's counters and run its (empty) per-family finalizer. */
    effectSize = CATALOG_EFFECT_SIZE;
    rec = *(u8 **)((u8 *)&g_catalog_entities + 4) + 4;
    pool = &g_catalog_entities_file_context;
    effectSize2 = effectSize;
    recIndex = 0;
    do {
        switch (*(u8 *)(rec + CATALOG_REC_TYPE)) {
        case CATALOG_EFFECT_UNIT:
            effect = (void *)effect_alloc(effectSize, pool, 145);
            if (effect != NULL) {
                effect = unit_blueprint_construct(effect, (s32)rec);
            }
            array_s32_push(&g_catalog_entities_effect_list, effect);
            rec += CATALOG_UNIT_REC_STRIDE;
            break;
        case CATALOG_EFFECT_PROJECTILE:
            effect = (void *)effect_alloc(effectSize2, pool, 155);
            if (effect != NULL) {
                effect = projectile_blueprint_effect_init(effect, (s32)rec);
            }
            array_s32_push(&g_catalog_entities_effect_list, effect);
            rec += CATALOG_PROJECTILE_REC_STRIDE;
            break;
        case CATALOG_EFFECT_ITEM:
            effect = (void *)effect_alloc(CATALOG_EFFECT_SIZE, pool, 165);
            if (effect != NULL) {
                effect = collectable_item_blueprint_construct(effect, (s32)rec);
            }
            array_s32_push(&g_catalog_entities_effect_list, effect);
            rec += CATALOG_ITEM_REC_STRIDE;
            break;
        }
        recIndex++;
    } while (recIndex < CATALOG_OBJECT_COUNT);

    objIndex = 0;
    do {
        effect = get_catalog_object(objIndex);
        catalog_effect_rebase_record_handles(effect, rec);
        switch (*(u8 *)(*(u8 **)((u8 *)effect + 4) + CATALOG_REC_TYPE)) {
        case CATALOG_EFFECT_UNIT:
            catalog_unit_effect_finalize(effect, rec);
            break;
        case CATALOG_EFFECT_ITEM:
            catalog_item_effect_finalize(effect, rec);
            break;
        case CATALOG_EFFECT_PROJECTILE:
            catalog_projectile_effect_finalize(effect, rec);
            break;
        }
        objIndex++;
    } while (objIndex < CATALOG_OBJECT_COUNT);
}

#pragma opt_schedule off
void *faction_blueprint_gfx_list_init(void *arg0, s32 arg1, s32 arg2) {
    s32 func_02001d88(u16); s32 func_02001e48(u16);
    void *unit_faction_blueprint_construct(void *, s32, void *);
    s32 func_0204c6e4(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK func_020eec98(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
    void func_020eeeb0();
    extern M2C_UNK data_0213abd0; extern M2C_UNK data_0213abd8;
    s32 pdata; s32 effect; u32 var_r8; s32 temp_r7;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &data_0213abd0;
    func_020eec98((u8 *)arg0 + 4, &data_0213abd8, 16, 1);
    var_r8 = 0;
    M2C_FIELD(arg0, s32 *, 40) = arg1;
    pdata = (s32)&data_0213abd8;
    do {
        if (arg2 != 0) {
            if (func_02001e48(*(u16 *)(*(u8 **)((u8 *)arg0 + 40) + (var_r8 << 1) + 12)) != 0) {
                temp_r7 = func_02001d88(*(u16 *)(*(u8 **)((u8 *)arg0 + 40) + (var_r8 << 1) + 12));
                effect = func_0204c6e4(16, (void *)pdata, 27);
                if (effect != 0) effect = (s32)unit_faction_blueprint_construct((void *)effect, (s32)arg0, (void *)temp_r7);
                func_020eeeb0((u8 *)arg0 + 4, effect);
            } else func_020eeeb0((u8 *)arg0 + 4, 0);
        }
        var_r8 += 1;
    } while (var_r8 < 26U);
    return arg0;
}
#pragma opt_schedule on
/* Same execution as the original; only the r6/r7 callee-saved allocation of the
   data pointer vs the catalog_get_by_gfx_id result differs (compiler allocation tie). */
void *func_0200218c(void *arg0, s32 arg1, s32 arg2) {
    s32 catalog_get_by_gfx_id(u16); s32 gfx_id_is_valid(u16);
    void *unit_faction_blueprint_construct(void *, s32, void *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK gfx_list_init(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
    void array_s32_push();
    extern M2C_UNK data_0213abd0; extern M2C_UNK data_0213abd8;
    s32 catalog_entry;
    void *pool;
    void *effect;
    u32 i;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &data_0213abd0;
    gfx_list_init((u8 *)arg0 + 4, &data_0213abd8, 16, 1);
    i = 0;
    M2C_FIELD(arg0, s32 *, 40) = arg1;
    pool = &data_0213abd8;
    do {
        if (arg2 != 0) {
            if (gfx_id_is_valid(*(u16 *)(*(u8 **)((u8 *)arg0 + 40) + (i << 1) + 12)) != 0) {
                catalog_entry = catalog_get_by_gfx_id(*(u16 *)(*(u8 **)((u8 *)arg0 + 40) + (i << 1) + 12));
                effect = (void *)effect_alloc(16, pool, 27);
                if (effect != NULL) effect = unit_faction_blueprint_construct(effect, (s32)arg0, (void *)catalog_entry);
                array_s32_push((u8 *)arg0 + 4, effect);
            } else array_s32_push((u8 *)arg0 + 4, NULL);
        }
        i += 1;
    } while (i < 26U);
    return arg0;
}

#pragma cplusplus on
extern "C" void *faction_blueprint_slot_00(void *self) {
    void ptr_array_slot_00(void *);
    extern M2C_UNK g_faction_blueprint_vtable;
    s32 index;
    struct BlueprintElement **entries;
    struct BlueprintElement *elem;

    /* Non-deleting destructor (vtable slot 0): reset the vtable, release every
       blueprint element held by the +4 gfx_list, then clear that list.  SAME
       EXECUTION as faction_blueprint_destroy; the slot_01 deleting destructor
       adds only a trailing effect_free(self). */
    *(void **)self = &g_faction_blueprint_vtable;
    index = 0;
    if (*(s32 *)((u8 *)self + FACTION_BP_COUNT) > 0) {
        do {
            entries = *(struct BlueprintElement ***)((u8 *)self + FACTION_BP_ENTRIES);
            elem = entries[index];
            if (elem != NULL)
                elem->m1();
            index++;
        } while (index < *(s32 *)((u8 *)self + FACTION_BP_COUNT));
    }
    ptr_array_slot_00((u8 *)self + FACTION_BP_GFX_LIST);
    return self;
}
#pragma cplusplus on
extern "C" void *faction_blueprint_slot_01(void *self) {
    void ptr_array_slot_00(void *);
    s32 effect_free(void *);
    extern M2C_UNK g_faction_blueprint_vtable;
    s32 index;
    struct BlueprintElement **entries;
    struct BlueprintElement *elem;

    /* Deleting destructor (vtable slot 1): reset the vtable, release every
       blueprint element held by the +4 gfx_list, clear that list and free the
       enclosing effect.  SAME EXECUTION as faction_blueprint_slot_00 and
       faction_blueprint_destroy apart from the final effect_free call. */
    *(void **)self = &g_faction_blueprint_vtable;
    index = 0;
    if (*(s32 *)((u8 *)self + FACTION_BP_COUNT) > 0) {
        do {
            entries = *(struct BlueprintElement ***)((u8 *)self + FACTION_BP_ENTRIES);
            elem = entries[index];
            if (elem != NULL)
                elem->m1();
            index++;
        } while (index < *(s32 *)((u8 *)self + FACTION_BP_COUNT));
    }
    ptr_array_slot_00((u8 *)self + FACTION_BP_GFX_LIST);
    effect_free(self);
    return self;
}
extern "C" void *faction_blueprint_destroy(void *self) {
    void ptr_array_slot_00(void *);
    extern M2C_UNK g_faction_blueprint_vtable;
    s32 index;
    struct BlueprintElement **entries;
    struct BlueprintElement *elem;

    /* Shared destructor body for faction blueprints: reset the vtable, release
     * every blueprint element held by the +4 gfx_list, then clear that list.
     * NOTE (same execution): byte-identical to faction_blueprint_slot_00; the
     * slot_01 deleting destructor adds only a trailing effect_free(self). */
    *(void **)self = &g_faction_blueprint_vtable;
    index = 0;
    if (*(s32 *)((u8 *)self + FACTION_BP_COUNT) > 0) {
        do {
            entries = *(struct BlueprintElement ***)((u8 *)self + FACTION_BP_ENTRIES);
            elem = entries[index];
            if (elem != NULL)
                elem->m1();
            index++;
        } while (index < *(s32 *)((u8 *)self + FACTION_BP_COUNT));
    }
    ptr_array_slot_00((u8 *)self + FACTION_BP_GFX_LIST);
    return self;
}
#pragma cplusplus off

void func_02002388(void *group) {
    s32 blueprint_id_is_standard(s32);
    /* Group-level standard-id test: pass the group's blueprint-list id byte
     * (group+GROUP_BLUEPRINT_INFO -> info+GROUP_BLUEPRINT_LIST_ID) to the
     * [0,130) range check. SAME EXECUTION as group_blueprint_id_is_special
     * (func_0200239c): the same two loads and tail call, only the callee differs. */
    blueprint_id_is_standard(M2C_FIELD(M2C_FIELD(group, void **, GROUP_BLUEPRINT_INFO), u8 *, GROUP_BLUEPRINT_LIST_ID));
}

void func_0200239c(void *group) {
    M2C_UNK blueprint_id_is_special(s32);

    /* Test whether a unit group's blueprint-list id is a custom-faction id: load
     * the u8 id from group+GROUP_BLUEPRINT_INFO -> info+GROUP_BLUEPRINT_LIST_ID
     * and hand it to blueprint_id_is_special. NOTE (same execution):
     * group_blueprint_id_is_standard does the identical load and call but uses
     * blueprint_id_is_standard to accept the normal id range. */
    blueprint_id_is_special(M2C_FIELD(M2C_FIELD(group, void **, GROUP_BLUEPRINT_INFO), u8 *, GROUP_BLUEPRINT_LIST_ID));
}

#pragma opt_strength_reduction off
/* Count the occupied member-id slots of a unit group: the 26 halfword ids at +12
   of the block pointed to by the group's member-id-slots field, with 65535 marking
   an empty slot.  NOTE (same execution): this is the same id-slot walk used by
   unit_group_get_member_at_index; no whole-function twin is known. */
s32 unit_group_count_members(void *group) {
    u32 count = 0;
    u32 slot = 0;
    u8 *idBlock = *(u8 **)((u8 *)group + UNIT_GROUP_MEMBER_ID_SLOTS);
    while (1) {
        if (*(u16 *)(idBlock + (slot << 1) + 12) != UNIT_GROUP_SLOT_EMPTY) {
            count++;
        }
        slot++;
        if (slot == UNIT_GROUP_SLOT_COUNT)
            break;
    }
    return count;
}
/* Return the memberIndex-th occupied member of a unit group, skipping empty
   member-id slots; if the index runs past the end, fall back to the group's
   first member.  SAME EXECUTION as the index-0 fallback in
   unit_group_find_member_by_id_or_first, which simply calls this helper. */
void *unit_group_get_member_at_index(void *group, s32 memberIndex) {
    s32 remaining;
    u32 slot;

    remaining = memberIndex;
    slot = 0;
loop_1:
    if (*(u16 *)(*(u8 **)((u8 *)group + UNIT_GROUP_MEMBER_ID_SLOTS) + (slot << 1) + 12) != UNIT_GROUP_SLOT_EMPTY) {
        remaining -= 1;
        if (remaining == -1) {
            return M2C_FIELD(group, s32 **, UNIT_GROUP_MEMBER_VEC)[slot];
        }
    }
    slot += 1;
    if (slot >= UNIT_GROUP_SLOT_COUNT) {
        return *M2C_FIELD(group, s32 **, UNIT_GROUP_MEMBER_VEC);
    }
    goto loop_1;
}

void *unit_group_find_member_by_id_or_first(void *group, s32 memberId) {
    s32 unit_group_count_members(void *);
    void *unit_group_get_member_at_index(void *, s32);

    /* Return the first member whose info-record id equals memberId, or the
       group's first member when none matches.  NOTE (same execution):
       unit_group_find_member_by_id uses the same search loop but returns NULL on a miss. */
    s32 index;
    for (index = 0; index < unit_group_count_members(group); index++) {
        void *member = unit_group_get_member_at_index(group, index);
        if (memberId == *(u16 *)(*(u32 *)((u8 *)member + UNIT_GROUP_MEMBER_INFO) + UNIT_GROUP_MEMBER_ID)) {
            return member;
        }
    }
    return unit_group_get_member_at_index(group, 0);
}

void *unit_group_find_member_by_id(void *group, s32 memberId) {
    s32 unit_group_count_members(void *);
    void *unit_group_get_member_at_index(void *, s32);
    s32 index = 0;

    /* Walk the occupied slots of a unit group and return the first member whose
     * info-record id equals memberId, or NULL when none matches. SAME EXECUTION:
     * unit_group_find_member_by_id_or_first runs the same id search but falls back
     * to the group's first member instead of NULL; both use the same count/get
     * helpers over the 26-slot member-id table. */
    if (unit_group_count_members(group) > 0) {
        do {
            void *member = unit_group_get_member_at_index(group, index);
            if (memberId == *(u16 *)(*(u32 *)((u8 *)member + UNIT_GROUP_MEMBER_INFO) + UNIT_GROUP_MEMBER_ID)) {
                return member;
            }
            index++;
        } while (index < unit_group_count_members(group));
    }
    return NULL;
}

void list_collect_by_category(void *list, s32 category, void *out, s32 append) {
    void gfx_list_clear(void *);
    void array_s32_push(void *, void *);
    s32 index;
    void *entity;

    /* Optionally clear the output array, then append every non-null entity whose
     * SIM_ENT_UNIT_CATEGORY matches category.  NOTE (same execution): the
     * filter/push inner step is shared with team_collect_units_of_category
     * (sim_unit_remove_visual_effect is a close cousin); only the outer list
     * walk and the clear-on-entry flag differ. */
    if (append == 0) {
        gfx_list_clear(out);
    }
    index = 0;
    if (*(s32 *)((u8 *)list + ENTITY_LIST_COUNT) <= 0) {
        return;
    }
    do {
        entity = ((void **)*(void **)((u8 *)list + ENTITY_LIST_ARRAY))[index];
        if (entity != NULL && category == *(u8 *)(*(u8 **)((u8 *)entity + SIM_ENT_UNIT_INFO_DETAIL) + SIM_ENT_UNIT_CATEGORY)) {
            array_s32_push(out, entity);
        }
        index++;
    } while (index < *(s32 *)((u8 *)list + ENTITY_LIST_COUNT));
}

u8 group_blueprint_get_faction_group_id(void *group) {
    /* Return the faction group id (124..129, PROFILE_GAME_GROUP_*) held in this
       unit group's blueprint-info record; distinct from the blueprint-list id
       accessor, which reads the neighbouring byte at info+GROUP_BLUEPRINT_LIST_ID. */
    return M2C_FIELD(M2C_FIELD(group, void **, GROUP_BLUEPRINT_INFO), u8 *, GROUP_BLUEPRINT_FACTION_GROUP_ID);
}

#pragma arm
/* Registers the catalog blueprint screen's prune (kind 13) and cleanup (kind 15)
 * menu entries, caching both handles in g_catalog_blueprints. */
void catalog_blueprint_register_menus(void) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, s32, void *, s32);
    extern M2C_UNK g_catalog_blueprint_file_context;
    extern void catalog_blueprint_menu_handler(void *, void *);
    extern s16 g_catalog_blueprints;

    M2C_FIELD(&g_catalog_blueprints, s32 *, CATALOG_MENU_PRUNE_ENTRY) = create_menu_entry(GetTextBuffer(), CATALOG_MENU_EVT_PRUNE, &catalog_blueprint_menu_handler, 0, &g_catalog_blueprint_file_context, CATALOG_MENU_REG_PRUNE);
    M2C_FIELD(&g_catalog_blueprints, s32 *, CATALOG_MENU_CLEANUP_ENTRY) = create_menu_entry(GetTextBuffer(), CATALOG_MENU_EVT_CLEANUP, &catalog_blueprint_menu_handler, 0, &g_catalog_blueprint_file_context, CATALOG_MENU_REG_CLEANUP);
}

#pragma arm
/* Read "BP\\factions.fbp" into a scratch text object, create the file-info text
 * effect whose deferred callback is catalog_blueprint_menu_handler, cache the
 * effect's u16 handle at g_catalog_blueprints+0, then free the scratch text.
 * Same execution as the sibling loader for "BP\\entities.ebp": identical
 * load -> deferred-callback effect -> free skeleton with a different path,
 * file context, callback and text ids. */
void catalog_faction_blueprint_load(void) {
    s32 callback_entry_create(void *, s32, s32);
    s16 file_info_text_effect_create(void *, s32, void *, s32, s32);
    void text_init_from_utf8(void *, void *, void *, s32);
    void text_free(void *);
    extern u8 catalog_factions_blueprint_path;
    extern M2C_UNK g_catalog_blueprint_file_context;
    extern void catalog_blueprint_menu_handler(void *, void *);
    extern s16 g_catalog_blueprints;
    u32 blueprintText[3];

    text_init_from_utf8(blueprintText, &catalog_factions_blueprint_path, &g_catalog_blueprint_file_context, CATALOG_FACTION_TEXT_ID);
    g_catalog_blueprints = file_info_text_effect_create(blueprintText, callback_entry_create(catalog_blueprint_menu_handler, 0, 0), &g_catalog_blueprint_file_context, CATALOG_FACTION_EFFECT_ID, 0);
    text_free(blueprintText);
}
/* Dispatches catalog-blueprint file-load and menu events by the kind word at
 * MENU_EVT_KIND_OFFSET: kind 2 reloads the blueprint file, kind 13 prunes unused
 * blueprint entries and kind 15 rebuilds the effect lists when the +24 command
 * asks for it.  NOTE (same execution): the kind-13/kind-15 +12 switch shape is
 * shared with team_sim_event_menu_handler and other menu handlers; their callees
 * differ, so this has no byte-identical whole-function twin. */
void catalog_blueprint_menu_handler(void *manager, void *event) {
    void catalog_blueprints_file_loaded(M2C_UNK);
    void catalog_prune_unused(void *);
    switch (*(s32 *)((u8 *)event + MENU_EVT_KIND_OFFSET)) {
    case CATALOG_MENU_EVT_FILE_LOADED:
        catalog_blueprints_file_loaded(event);
        return;
    case CATALOG_MENU_EVT_PRUNE:
        catalog_prune_unused(event);
        return;
    case CATALOG_MENU_EVT_CLEANUP:
        catalog_blueprint_cleanup_rebuild_lists(event);
        return;
    }
}
void catalog_blueprints_file_loaded(M2C_UNK load_object) {
    void catalog_blueprint_relocate_record_handles(void);
    s32 file_loaded_callback_take_resource(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 GetTextBuffer();
    M2C_UNK AddText(s32, s32);
    s32 catalog_blueprint_status_message_create();
    extern M2C_UNK g_catalog_blueprint_file_context;
    extern s16 g_catalog_blueprints;
    s32 text_buffer;

    /* Blueprint-screen twin of catalog_entities_file_loaded: release the cached
       blueprint effect, reload the blueprint file, relocate its record handles,
       rebuild both effect lists and enqueue the status text.  SAME EXECUTION as
       catalog_entities_file_loaded apart from the file id, context and builders. */
    effect_free(M2C_FIELD(&g_catalog_blueprints, s32 *, CATALOG_BLUEPRINT_EFFECT));
    M2C_FIELD(&g_catalog_blueprints, s32 *, CATALOG_BLUEPRINT_EFFECT) = file_loaded_callback_take_resource(load_object, &g_catalog_blueprint_file_context, CATALOG_BLUEPRINT_FILE_ID);
    M2C_FIELD(&g_catalog_blueprints, s16 *, CATALOG_BLUEPRINT_HANDLE) = 0;
    catalog_blueprint_relocate_record_handles();
    catalog_blueprint_build_effect_lists();
    text_buffer = GetTextBuffer();
    AddText(text_buffer, catalog_blueprint_status_message_create());
}

#pragma cplusplus on
/* Sweeps the two catalog blueprint tables, destroying (virtual m1) and clearing
 * every entry not referenced by the four slots of the passed catalog event.
 * A non-zero flag on the event skips the sweep.  NOTE (same execution): no
 * whole-function twin; the two sweep loops are the same code on different tables. */
extern "C" void catalog_prune_unused(void *arg0) {
    void *catalog_event_slot_blueprint_ref(void *, s32);
    extern s16 g_catalog_blueprints;
    s32 i, found, j;
    s32 i2, found2, j2;
    struct C002260V *item;
    if (M2C_FIELD(arg0, s32 *, CATALOG_EVENT_SKIP_FLAG))
        return;
    i = 0;
    if (M2C_FIELD(&g_catalog_blueprints, s32 *, CATALOG_UNIT_COUNT) > 0) {
        do {
            found = 0;
            j = 0;
            do {
                void *ref = catalog_event_slot_blueprint_ref(arg0, j);
                item = M2C_FIELD(&g_catalog_blueprints, struct C002260V ***, CATALOG_UNIT_LIST)[i];
                if (ref == item) {
                    found = 1;
                    break;
                }
                j++;
            } while (j < CATALOG_EVENT_REF_SLOTS);
            if (!found) {
                if (item)
                    item->m1();
                M2C_FIELD(&g_catalog_blueprints, struct C002260V ***, CATALOG_UNIT_LIST)[i] = 0;
            }
            i++;
        } while (i < M2C_FIELD(&g_catalog_blueprints, s32 *, CATALOG_UNIT_COUNT));
    }
    i2 = 0;
    if (M2C_FIELD(&g_catalog_blueprints, s32 *, CATALOG_SPECIAL_COUNT) <= 0)
        return;
    do {
        found2 = 0;
        j2 = 0;
        do {
            void *ref = catalog_event_slot_blueprint_ref(arg0, j2);
            item = M2C_FIELD(&g_catalog_blueprints, struct C002260V ***, CATALOG_SPECIAL_LIST)[i2];
            if (ref == item) {
                found2 = 1;
                break;
            }
            j2++;
        } while (j2 < CATALOG_EVENT_REF_SLOTS);
        if (!found2) {
            if (item)
                item->m1();
            M2C_FIELD(&g_catalog_blueprints, struct C002260V ***, CATALOG_SPECIAL_LIST)[i2] = 0;
        }
        i2++;
    } while (i2 < M2C_FIELD(&g_catalog_blueprints, s32 *, CATALOG_SPECIAL_COUNT));
}
#pragma cplusplus off
/* On a kind-15 cleanup menu event, rebuild the catalog blueprint effect lists
 * only when the event carries the CATALOG_MENU_CLEANUP_REBUILD command word.
 * SAME EXECUTION (shape): the command-gated single-action dispatch matches
 * user_stats_rewards_menu_callback and sim_team_release_listeners_if_no_query; only the callee differs. */
void catalog_blueprint_cleanup_rebuild_lists(void *event) {
    void catalog_blueprint_build_effect_lists(void);
    if (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) != CATALOG_MENU_CLEANUP_REBUILD) {
        return;
    }
    catalog_blueprint_build_effect_lists();
}

#pragma scheduling off
/* Same execution as the original; only the r6/r7 callee-saved register allocation
   of the zero temp vs the data pointer (ctx) differs (compiler allocation tie). */
void catalog_blueprint_build_effect_lists(void) {
    s32 sz0;
    void *ctx;
    void *a4;
    s32 zero;
    s32 i, offset, j;
    long result;
    extern s16 data_02150968;
    extern M2C_UNK g_catalog_unit_blueprint_list, g_catalog_custom_faction_blueprint_list, g_catalog_blueprint_file_context;
    i = 0;
    offset = 0;
    a4 = &g_catalog_unit_blueprint_list;
    zero = 0;
    ctx = &g_catalog_blueprint_file_context;
    sz0 = 44;
    for (; i < (u32)130; i++) {
        while (i >= M2C_FIELD(&data_02150968, s32 *, 68))
            func_020eeeb0(a4, zero);
        if (M2C_FIELD(&data_02150968, s32 **, 64)[i] == 0) {
            result = func_0204c6e4(sz0, ctx, 150);
            if (result)
                result = func_0200218c(result, M2C_FIELD(&data_02150968, s32 *, 8) + 4 + offset, 1);
            M2C_FIELD(&data_02150968, s32 **, 64)[i] = result;
        }
        offset += 64;
    }
    for (j = 0; j < 5; j++) {
        while (j >= M2C_FIELD(&data_02150968, s32 *, 104))
            func_020eeeb0(&g_catalog_custom_faction_blueprint_list, 0);
        if (M2C_FIELD(&data_02150968, s32 **, 100)[j] == 0) {
            result = func_0204c6e4(120, ctx, 164);
            if (result)
                result = custom_faction_blueprint_construct(result, j + 130);
            M2C_FIELD(&data_02150968, s32 **, 100)[j] = result;
        }
    }
}
#pragma scheduling on
void catalog_blueprint_relocate_record_handles(void) {
    void catalog_blueprint_relocate_record_handle_thunk();
    extern s16 g_catalog_blueprints;
    u32 recordIndex;
    s32 recordOffset;

    /* Rebase the file-relative handle stored in each of the 130 unit-blueprint
       records of the freshly loaded blueprint file.  NOTE (same execution): no
       byte-identical twin; catalog_blueprint_build_effect_lists walks the same
       table at the same 64-byte stride but builds effects instead of relocating
       handles. */
    recordIndex = 0;
    recordOffset = recordIndex;
    do {
        catalog_blueprint_relocate_record_handle_thunk(M2C_FIELD(&g_catalog_blueprints, s32 *, CATALOG_BLUEPRINT_EFFECT) + 4 + recordOffset);
        recordIndex += 1;
        recordOffset += CATALOG_BLUEPRINT_REC_STRIDE;
    } while (recordIndex < CATALOG_BLUEPRINT_REC_COUNT);
}

/* Tail-call veneer that forwards the record-handle argument from Thumb callers
 * to catalog_blueprint_rebase_record_handle, which performs the actual rebasing.
 * NOTE (same execution): a one-line forwarder like the other *_thunk wrappers;
 * it has the same effect as calling catalog_blueprint_rebase_record_handle
 * directly, and catalog_blueprint_relocate_record_handles is its only caller. */
void catalog_blueprint_relocate_record_handle_thunk(void) {
    void catalog_blueprint_rebase_record_handle();
    catalog_blueprint_rebase_record_handle();
}

void catalog_blueprint_rebase_record_handle(s32 *recordHandle) {
    extern s16 g_catalog_blueprints;
    /* Rebase one blueprint record's file-relative handle into a runtime pointer:
       add the loaded blob's cached effect handle (g_catalog_blueprints+8) plus
       CATALOG_BLUEPRINT_HANDLE_REBASE to the value stored in *recordHandle.
       NOTE (same execution): catalog_effect_rebase_handle adds a base to a stored
       handle the same way, but receives the precomputed base as an argument
       instead of deriving it from the global here. */
    s32 blobBase = M2C_FIELD(&g_catalog_blueprints, s32 *, CATALOG_BLUEPRINT_EFFECT);
    blobBase += CATALOG_BLUEPRINT_HANDLE_REBASE;
    blobBase += recordHandle[0];
    recordHandle[0] = blobBase;
}

#pragma arm
s32 catalog_get_blueprint_list(s32 blueprintId) {
    s32 blueprint_id_is_special(s32);
    extern s16 g_catalog_blueprints;

    /* Resolve a blueprint id to its effect list: standard ids index the unit
       table at CATALOG_UNIT_LIST, custom-faction ids (130..134) index the
       special table at CATALOG_SPECIAL_LIST with the id rebased to zero.
       NOTE (same execution): both branches are the same table-index lookup,
       differing only in the table base and index; no whole-function twin. */
    if (blueprint_id_is_special(blueprintId) != 0) {
        return (*(s32 **)((u8 *)&g_catalog_blueprints + CATALOG_SPECIAL_LIST))[blueprintId - CUSTOM_BLUEPRINT_KIND_FIRST];
    }
    return (*(s32 **)((u8 *)&g_catalog_blueprints + CATALOG_UNIT_LIST))[blueprintId];
}

/* Return 1 for the custom-faction blueprint ids [CUSTOM_BLUEPRINT_KIND_FIRST,
 * CUSTOM_BLUEPRINT_KIND_FIRST + CUSTOM_BLUEPRINT_KIND_COUNT) (130..134), else 0 —
 * the complement of blueprint_id_is_standard. NOTE (same execution): no
 * byte-identical twin is known; catalog_get_blueprint_list uses this test to pick
 * between the unit and special catalog lists, and its two index lookups share
 * the same form. */
s32 blueprint_id_is_special(s32 blueprintId) {
    if ((blueprintId >= CUSTOM_BLUEPRINT_KIND_FIRST) &&
        (blueprintId < CUSTOM_BLUEPRINT_KIND_FIRST + CUSTOM_BLUEPRINT_KIND_COUNT)) {
        return 1;
    }
    return 0;
}

/* True when a blueprint-list id is one of the standard ids [0,130). The
 * complement blueprint_id_is_special covers the five custom-faction ids 130..134;
 * together they select the catalog's unit list or its special list (the header
 * aliases this function as blueprint_id_is_standard). SAME EXECUTION: no
 * byte-identical twin; blueprint_id_is_special uses the same shape with a
 * different range and unsigned cast. */
s32 func_02002a30(s32 blueprintId) {
    if ((blueprintId >= 0) && ((u32)blueprintId < 130U)) {
        return 1;
    }
    return 0;
}

void *projectile_blueprint_effect_init(void *effect, s32 record) {
    M2C_UNK entity_blueprint_init();
    extern M2C_UNK g_projectile_blueprint_vtable;
    /* Run the shared entity-blueprint base initializer (effect and record are still
       live in r0/r1 at the call), then install the projectile vtable and stash the
       source catalog record.  NOTE (same execution): unit_blueprint_construct and
       the collectable-item initializer make the same base call and store the same
       two fields; only the vtable global differs. */
    entity_blueprint_init();
    M2C_FIELD(effect, M2C_UNK **, 0) = &g_projectile_blueprint_vtable;
    M2C_FIELD(effect, s32 *, BLUEPRINT_EFFECT_RECORD) = record;
    return effect;
}

/* Non-deleting destructor (vtable slot 0) for projectile blueprints: run the
 * empty blueprint base destructor and return self, leaving the effect alive.
 * SAME EXECUTION: byte-identical to unit_blueprint_slot_00 and
 * unit_faction_blueprint_base_dtor; slot_01 adds a trailing effect_free(self). */
s32 projectile_blueprint_slot_00(s32 self) {
    blueprint_base_dtor_noop();
    return self;
}

/* Deleting destructor (vtable slot 1) for projectile blueprints: run the empty
 * base destructor, free the enclosing effect, then return self.
 * SAME EXECUTION: byte-identical to unit_blueprint_slot_01 and
 * collectable_item_blueprint_slot_01, and the same call shape as
 * entity_blueprint_slot_01; the matching slot_00 functions skip effect_free. */
s32 projectile_blueprint_slot_01(s32 self) {
    blueprint_base_dtor_noop();
    effect_free(self);
    return self;
}

/* Per-family finalizer for projectile blueprint effects: catalog_build_effects
 * runs it once on each constructed projectile effect, and the release build
 * needs no further per-projectile work, so it returns without touching them.
 * NOTE (same execution): the unit and item family finalizers catalog_unit_effect_finalize
 * and catalog_item_effect_finalize are empty as well. */
void catalog_projectile_effect_finalize(void *effect, void *record) {
}

#pragma thumb off
/*
 * Returns the spell's base power as a u16: the u16 at SPELL_BASE_POWER, boosted
 * by 50% when the power input flag is set. NOTE (same execution): get_unit_range
 * probes the neighbouring range flag and scales its u8 field the same way, but
 * its generated tail differs (addne/andne here vs an early ldmeq return below).
 */
u16 spell_get_power(void *spellDef) {
    void *getInputFlags();
    u16 power;

    if (M2C_FIELD(getInputFlags(), u8 *, INPUT_FLAG_POWER_BOOST)) {
        power = M2C_FIELD(spellDef, u16 *, SPELL_BASE_POWER);
        return (u16)(power + ((s32)power >> 1));
    }
    return M2C_FIELD(spellDef, u16 *, SPELL_BASE_POWER);
}
/* Returns the spell's base range as a u8: the byte at SPELL_BASE_RANGE, boosted
   by 50% when the range input flag is set. NOTE (same execution): spell_get_power
   probes the neighbouring power flag and scales its u16 field the same way, but
   its generated tail differs (an early ldmeq return there vs addne/andne here). */
u8 get_unit_range(void *spellDef) {
    void *getInputFlags(void);

    if (M2C_FIELD(getInputFlags(), u8 *, INPUT_FLAG_RANGE_BOOST) != 0) {
        u8 baseRange = M2C_FIELD(spellDef, u8 *, SPELL_BASE_RANGE);
        return (u8)(baseRange + ((s32)baseRange >> 1));
    }
    return M2C_FIELD(spellDef, u8 *, SPELL_BASE_RANGE);
}
s32 get_unit_stats_entry(s32 index) {
    extern u8 g_unit_stats_catalog[];

    /* Return the address of the unit-stats/spell-stat catalog record at index as an
     * s32. SAME EXECUTION: get_msg_trigger_record, get_army_settings_record and field_map_ui_effect_slot_for_index
     * use the same base-plus-(count * index) form with their own record tables. */
    return (UNIT_STATS_ENTRY_STRIDE * index) + (s32)&g_unit_stats_catalog;
}

s32 get_unit_stats_entry_thunk(u8 entryIndex) {
    /* Tail-call thunk: forward a unit-stats/spell-stat catalog index to
       get_unit_stats_entry and return the address of its record.
       SAME EXECUTION as catalog_object_by_id, catalog_object_resolve and
       catalog_get_by_gfx_id: a one-line forwarding tail call with no extra work.
       The resolved get_unit_stats_entry lookup has the same base-plus-stride form
       as get_msg_trigger_record and get_army_settings_record. */
    return get_unit_stats_entry(entryIndex);
}

#pragma arm
s8 catalog_pair_grid_lookup(s32 colId, s32 rowId) {
    extern u8 g_pair_grid_width;
    extern M2C_UNK g_pair_grid_col_map;
    extern M2C_UNK g_pair_grid_row_map;
    extern M2C_UNK g_pair_grid_values;
    u8 col;
    u8 row;

    /* Map each catalog id to a grid column/row (255 = id has no entry) and read
       the signed modifier at grid[row * width + col]; either missing id gives 0.
       NOTE (same execution): no byte-identical whole-function twin exists -- the
       pair of id->index maps plus the row-major grid product is unique here. */
    row = ((u8 *)&g_pair_grid_row_map)[rowId];
    if (row == 255)
        return 0;
    col = ((u8 *)&g_pair_grid_col_map)[colId];
    if (col == 255)
        return 0;
    return ((s8 *)&g_pair_grid_values)[row * g_pair_grid_width + col];
}
void *unit_blueprint_construct(void *effect, s32 record) {
    M2C_UNK entity_blueprint_init();
    extern M2C_UNK g_unit_blueprint_vtable;

    /* Derived constructor for a unit-blueprint effect: after the entity base
       init installs its vtable and payload, replace the vtable with the unit
       one and copy the source record into +8.
       SAME EXECUTION as projectile_blueprint_effect_init and
       collectable_item_blueprint_construct (identical base-init/copy shape with
       their own vtables), and as the first two slices of
       unit_faction_blueprint_construct. */
    entity_blueprint_init();
    M2C_FIELD(effect, M2C_UNK **, 0) = &g_unit_blueprint_vtable;
    M2C_FIELD(effect, s32 *, UNIT_BP_PAYLOAD) = record;
    return effect;
}

s32 unit_blueprint_slot_00(s32 self) {
    /* Non-deleting destructor (vtable slot 0) for a unit-blueprint effect: run the
     * empty blueprint base destructor and return the effect pointer without
     * freeing it. SAME EXECUTION: byte-identical to projectile_blueprint_slot_00,
     * collectable_item_blueprint_slot_00 and unit_faction_blueprint_base_dtor;
     * the matching slot_01 variants add a trailing effect_free(self). */
    blueprint_base_dtor_noop();
    return self;
}

/* Deleting destructor (vtable slot 1) for a unit-blueprint effect: run the empty
 * base destructor, free the enclosing effect, then return self.
 * SAME EXECUTION: byte-identical to projectile_blueprint_slot_01 and
 * collectable_item_blueprint_slot_01; the matching slot_00 functions skip
 * effect_free. */
s32 unit_blueprint_slot_01(s32 self) {
    blueprint_base_dtor_noop();
    effect_free(self);
    return self;
}

/* Base destructor for unit-faction blueprint effects: runs the empty blueprint
 * base destructor and returns self. Both the non-deleting slot_00 and the
 * deleting slot_01 wrappers call this first; slot_01 then frees the effect.
 * NOTE (same execution): byte-identical to unit_blueprint_slot_00 and
 * projectile_blueprint_slot_00; unit_faction_blueprint_slot_00/01 delegate here. */
s32 unit_faction_blueprint_base_dtor(s32 self) {
    blueprint_base_dtor_noop();
    return self;
}

#pragma arm
s32 unit_info_is_plain_nonusable(void *unitInfo) {
    s32 unit_info_tile_type_stat(void *, M2C_UNK);
    s32 isUsable;
    u8 category;

    /* Predicate on a unit-info record (the entity's SIM_ENT_UNIT_INFO pointer):
     * false for a spell-A unit (category 5) and for the usable/buildable kinds
     * (7..19); otherwise true only when info stat 3 (tile type 3, the detail byte
     * at +24) is zero. Callers use it to tag such units in the world-view filter
     * and to toggle a widget.
     * SAME EXECUTION: the category-5/stat-3 gate is the inverse of the checks in
     * sim_garrison_entity_command_slot_08, the load action and
     * unit_can_engage_at_query_pos; the 7..19 usable-kind switch is shared with
     * teleport_effect_apply_fade_to_selected_unit, jiggle_effect_slot_01 and sim_bounce_action_slot_04. */
    category = M2C_FIELD(M2C_FIELD(unitInfo, void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
    if (category == ITEM_CAT_SPELL_A)
        return 0;
    switch (category) {
    case ITEM_CAT_USABLE_MIN:
    case 8:
    case 9:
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
        isUsable = 1;
        break;
    default:
        isUsable = 0;
        break;
    }
    if (isUsable != 0)
        return 0;
    if (unit_info_tile_type_stat(unitInfo, UNIT_INFO_STAT_TILE_TYPE_3) == 0)
        return 1;
    return 0;
}

/* Scan the six part-blueprint lists for a part whose catalog id and kind match
 * the given catalog object, returning that blueprint's id or CATALOG_NO_REFERENCE.
 * NOTE (same execution): no byte-for-byte twin is known; the only caller is
 * custom_faction_blueprint_init. */
s32 catalog_find_blueprint_ref(void *catalogObject) {
    extern M2C_UNK data_0213ac64;
    void ptr_array_slot_00(void *);
    void gfx_list_clear(void *);
    CatalogBlueprintIdTable blueprintIds;
    u8 list[36];
    u32 n;
    s32 id;
    s32 result;
    s32 i;
    u32 key;
    void **entries;

    blueprintIds = s_catalog_part_blueprint_ids;
    n = 0;
    do {
        id = blueprintIds.values[n];
        result = catalog_get_blueprint_list(id);
        gfx_list_init(list, &data_0213ac64, CATALOG_PART_LIST_KIND, 1);
        gfx_list_clear(list);
        list_collect_by_category(result, M2C_FIELD(M2C_FIELD(catalogObject, void **, CATALOG_ITEM_INFO), u8 *, CATALOG_ITEM_KIND), list, 0);
        i = 0;
        if (M2C_FIELD(list, s32 *, GFX_LIST_COUNT) > 0) {
            key = M2C_FIELD(M2C_FIELD(catalogObject, void **, CATALOG_INFO), u16 *, CATALOG_ID);
            entries = M2C_FIELD(list, void ***, GFX_LIST_ENTRIES);
            do {
                result = M2C_FIELD(M2C_FIELD(entries[i], void **, CATALOG_INFO), u16 *, CATALOG_ID);
                if (result == key) {
                    ptr_array_slot_00(list);
                    return id;
                }
                i++;
            } while (i < M2C_FIELD(list, s32 *, GFX_LIST_COUNT));
        }
        ptr_array_slot_00(list);
        n++;
    } while (n < CATALOG_PART_BLUEPRINT_COUNT);
    return CATALOG_NO_REFERENCE;
}

void unit_info_collect_kinds(void *unitInfo, void *outKinds) {
    u32 i;
    u8 kind;

    /* Prepend the fixed leading kind, then append every nonzero kind id from the
       five catalog slots at unit_info+8+114 into outKinds.  HUD icon preload,
       the production menu and the ability-slot setup all consume this list;
       no byte-identical twin of the collector is known. */
    array_u8_push(outKinds, UNIT_INFO_FIXED_KIND);
    i = 0;
    do {
        kind = M2C_FIELD((M2C_FIELD(unitInfo, s32 *, SIM_ENT_UNIT_INFO_DETAIL) + i), u8 *, UNIT_INFO_KIND_SLOTS);
        if (kind != 0) {
            array_u8_push(outKinds, kind);
        }
        i++;
    } while (i < UNIT_INFO_KIND_SLOT_COUNT);
}

/* Per-family finalizer for unit blueprint effects: catalog_build_effects runs
 * it once on each constructed unit effect, and the release build needs no
 * further per-unit work, so it returns without touching them.
 * NOTE (same execution): the projectile and item family finalizers
 * catalog_projectile_effect_finalize and catalog_item_effect_finalize are
 * empty as well. */
void catalog_unit_effect_finalize(void *effect, void *record) {
}

s32 catalog_object_get_main_upgrade_ref(void *catalogObject) {
    /* Resolve the catalog unit's main upgrade-blueprint descriptor id (info+119) to
       its ref handle; a zero id means no upgrade. The bare declaration is deliberate:
       the id byte stays in r0 and is passed to upgrade_blueprint_ref_by_id as its id.
       NOTE (same execution): unit_get_sub_upgrade_blueprint_ref is the same fail-fast
       lookup, reading the sub id at +120. */
    s32 upgrade_blueprint_ref_by_id();
    if (M2C_FIELD(M2C_FIELD(catalogObject, void **, CATALOG_ITEM_INFO), u8 *, CATALOG_INFO_MAIN_UPGRADE_ID) == 0) {
        return 0;
    }
    return upgrade_blueprint_ref_by_id();
}

s32 catalog_object_get_sub_upgrade_ref(void *catalogObject) {
    s32 upgrade_blueprint_ref_by_id();
    /* Resolve the sub-note upgrade-blueprint ref: read the descriptor id at
     * catalogObject+8's CATALOG_OBJECT_SUB_UPGRADE_ID byte, return 0 when it is
     * unset, otherwise look the ref up by id. NOTE (same execution):
     * catalog_object_get_main_upgrade_ref runs this identical body on the +119
     * main-note id byte. */
    if (M2C_FIELD(M2C_FIELD(catalogObject, void **, 8), u8 *, CATALOG_OBJECT_SUB_UPGRADE_ID) == 0) {
        return 0;
    }
    return upgrade_blueprint_ref_by_id();
}

#pragma arm
/* C++ chain constructor for a unit-faction blueprint effect: each base slice
   reinstalls its vtable (entity, then unit, then unit-faction) while copying the
   +4/+8 payload words from source and storing the blueprint pointer at +12.
   SAME EXECUTION: the three-vtable install/copy sequence is also inlined in
   func_02067c50 and func_02068B94; those take the +12 word from the owner
   object instead of from an argument. */
void *unit_faction_blueprint_construct(void *self, s32 blueprint, void *source) {
    extern M2C_UNK g_entity_blueprint_vtable;
    extern M2C_UNK g_unit_blueprint_vtable;
    extern M2C_UNK g_unit_faction_blueprint_vtable;

    *(void **)self = &g_entity_blueprint_vtable;
    *(s32 *)((u8 *)self + ENTITY_BP_PAYLOAD) = *(s32 *)((u8 *)source + ENTITY_BP_PAYLOAD);
    *(void **)self = &g_unit_blueprint_vtable;
    *(s32 *)((u8 *)self + UNIT_BP_PAYLOAD) = *(s32 *)((u8 *)source + UNIT_BP_PAYLOAD);
    *(void **)self = &g_unit_faction_blueprint_vtable;
    *(s32 *)((u8 *)self + UNIT_FACTION_BP_OWNER) = blueprint;
    return self;
}
/* Non-deleting destructor (vtable slot 0) for unit-faction blueprints: delegate
 * to the shared base destructor and return self, leaving the effect alive.
 * SAME EXECUTION: slot_01 calls the same base destructor first but then frees the
 * effect; the resulting call shape is shared with the other blueprint slot_01s. */
s32 unit_faction_blueprint_slot_00(s32 self) {
    unit_faction_blueprint_base_dtor(self);
    return self;
}

s32 unit_faction_blueprint_slot_01(s32 self) {
    /* Deleting destructor (vtable slot 1) for unit-faction blueprints: run the base
       destructor wrapper, free the enclosing effect, then return self (the C++
       deleting-dtor return convention).  SAME EXECUTION: byte-identical to
       unit_blueprint_slot_01, projectile_blueprint_slot_01 and
       collectable_item_blueprint_slot_01, and the same deleting-destructor shape as
       faction_blueprint_slot_01; the matching slot_00 functions skip effect_free. */
    unit_faction_blueprint_base_dtor(self);
    effect_free(self);
    return self;
}

/* Tail-call thunk: forward both words to s32_equal, which returns 1 when they
 * match and 0 otherwise. NOTE (same execution): none; catalog_object_by_id and
 * func_02001e30 share the argument-forwarding tail-call shape but resolve
 * catalog objects through get_catalog_object instead. */
s32 ints_equal(s32 a, s32 b) {
    return s32_equal(a, b);
}

/* Shared s32 equality predicate (called through the s32_equal alias and the
 * ints_equal tail-call thunk): return 1 when the two words match, else 0.
 * NOTE (same execution): the inline `a == b` comparisons in the catalog and
 * blueprint code compile to this same cmp/moveq/movne shape. */
s32 func_02002e70(s32 a, s32 b) {
    if (a == b) {
        return 1;
    }
    return 0;
}

/*
 * Maps a unit's build-capable category to its 0/1/2 build-kind row index:
 * 13 -> 0, 14 -> 1, 15 -> 2, anything else -> 0. Callers pick the world-view
 * build panel row and skip units outside the three build subtypes with it.
 * NOTE (same execution): none; skirmish_setup_get_confirm_option and func_0200a014
 * use the same switch skeleton but with different constants.
 */
s32 unit_info_build_kind_index(void *unitInfo) {
    u8 category;

    category = M2C_FIELD(M2C_FIELD(unitInfo, void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
    switch (category) { /* irregular */
    case BUILD_UNIT_KIND_A:
        return BUILD_KIND_INDEX_A;
    case BUILD_UNIT_KIND_B:
        return BUILD_KIND_INDEX_B;
    case BUILD_UNIT_KIND_C:
        return BUILD_KIND_INDEX_C;
    default:
        return BUILD_KIND_INDEX_A;
    }
}

void upgrade_blueprint_ref_init(void *ref, s32 info) {
    extern M2C_UNK g_upgrade_blueprint_ref_vtable;

    /* Initialise an upgrade-blueprint ref effect: install the shared teardown vtable
       at +0 and store the info-table descriptor pointer at +4.  SAME EXECUTION as
       entity_blueprint_init, which installs its family vtable and payload the same way. */
    M2C_FIELD(ref, M2C_UNK **, UPGRADE_REF_VTABLE) = &g_upgrade_blueprint_ref_vtable;
    M2C_FIELD(ref, s32 *, UPGRADE_REF_INFO) = info;
}

/* Non-deleting destructor (vtable slot 0) for an upgrade-blueprint ref effect:
 * the ref teardown is empty, so the ref stays allocated.
 * SAME EXECUTION as entity_blueprint_dtor_noop and blueprint_base_dtor_noop
 * (both empty teardowns). */
void upgrade_blueprint_dtor_noop(void) {
}

/* Deleting destructor (vtable slot 1) for upgrade-blueprint refs: free the ref
 * itself (effect_free takes no explicit argument here, the pointer is left in
 * r0) and return the original pointer.  NOTE (same execution): byte-identical
 * to entity_blueprint_slot_01, unit_container_effect_delete,
 * movie_vram_transfer_slot_01 and cxxabiv1_type_info_non_deleting_destructor. */
s32 upgrade_blueprint_slot_01(s32 self) {
    M2C_UNK effect_free();
    effect_free();
    return self;
}

u8 func_02002ef0(void *ref) {
    /* upgrade_blueprint_ref_get_id: read the u8 descriptor id from an upgrade
     * blueprint ref (ref+UPGRADE_BLUEPRINT_REF_INFO points at the descriptor,
     * whose +0 byte is the id) for the save bitstream's optional-u8 ref writer.
     * NOTE (same execution): every descriptor-field getter on a ref shares this
     * ref->info double-read shape (upgrade_def_stat0_scale,
     * upgrade_blueprint_ref_get_stat_multiplier_20/24,
     * upgrade_blueprint_ref_get_stat_multiplier_28); they differ only in the
     * descriptor offset and return width. */
    return *M2C_FIELD(ref, u8 **, UPGRADE_BLUEPRINT_REF_INFO);
}

s32 upgrade_def_stat0_scale(void *ref) {
    /* Return the Q12 def-stat0 scale stored at +16 of the upgrade-blueprint
       descriptor reached through ref->info (+4); recalc_unit_stats multiplies
       stats[5] by it. SAME EXECUTION as the sibling descriptor-field getters
       upgrade_blueprint_ref_get_stat_multiplier_20/24, which read +20/+24 with
       the same ref->info double-read shape. */
    return M2C_FIELD(M2C_FIELD(ref, void **, UPGRADE_BLUEPRINT_REF_INFO), s32 *, UPGRADE_INFO_DEF_STAT0_SCALE);
}

/* Read the +20 Q12 stat1 multiplier from an upgrade-blueprint ref's descriptor:
 * follow the ref's info pointer and return that record's DEF_STAT1_SCALE.
 * SAME EXECUTION: upgrade_def_stat0_scale, upgrade_blueprint_ref_get_stat_multiplier_24
 * and upgrade_blueprint_ref_get_stat_multiplier_28 use this same ref->info double-read
 * shape, differing only in the descriptor offset and return width. */
s32 upgrade_blueprint_ref_get_stat_multiplier_20(void *ref) {
    return M2C_FIELD(M2C_FIELD(ref, void **, UPGRADE_BLUEPRINT_REF_INFO), s32 *, UPGRADE_INFO_DEF_STAT1_SCALE);
}

s32 upgrade_blueprint_ref_get_stat_multiplier_24(void *ref) {
    /* Return the Q12 def-stat3 scale stored at +24 of this upgrade-blueprint ref's
       descriptor: follow the ref's +4 info pointer, then read that s32 field.
       SAME EXECUTION as the other ref descriptor-field getters (stat0/stat1/+28);
       only the descriptor offset and return width differ. */
    return M2C_FIELD(M2C_FIELD(ref, void **, UPGRADE_BLUEPRINT_REF_INFO), s32 *, UPGRADE_INFO_DEF_STAT3_SCALE);
}

s32 upgrade_blueprint_ref_get_stat_multiplier_28(void *ref) {
    /* Return the fourth Q12 stat multiplier in this upgrade blueprint ref's
       descriptor: follow the ref's info pointer and read the s32 at +28, which
       the sim applies to the unit's stats+20. NOTE (same execution): the +16,
       +20 and +24 descriptor getters on a ref share this double-read shape; only
       the descriptor offset differs. */
    return M2C_FIELD(M2C_FIELD(ref, void **, UPGRADE_BLUEPRINT_REF_INFO), s32 *, UPGRADE_INFO_FIELD_28);
}

s32 upgrade_blueprint_ref_get_info_field_08(void *ref) {
    /* Return descriptor field +8 of the unit-info block an upgrade-blueprint ref
       points to (ref+UPGRADE_BLUEPRINT_REF_INFO). SAME EXECUTION as the sibling
       descriptor getters at +12/+16/+20/+24/+28: the same ref->info double read,
       differing only in the field offset and return width. */
    return M2C_FIELD(M2C_FIELD(ref, void **, UPGRADE_BLUEPRINT_REF_INFO), s32 *, UPGRADE_INFO_FIELD_08);
}
