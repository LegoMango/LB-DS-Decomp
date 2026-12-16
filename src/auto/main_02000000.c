/* 46 functions from 0x02000000 to 0x02001060 (main), found by ds-decomp. */
#include "common.h"
extern u8 g_custom_faction_gfx_tag[12];

#pragma swi_function(13)
s32 SWI_Sqrt(s32 x);

#pragma swi_function(9)
#pragma thumb on
s32 Mod(s32 arg0, s32 arg1) {

}
#pragma thumb off

#pragma thumb on
void Sqrt(void) {

}
#pragma thumb off

#pragma thumb on
void VBlankIntrWait(void) {

}
#pragma thumb off

#pragma swi_function(21)
void RLUnCompReadByCallbackWrite16bit(void);

#pragma thumb on
void RLUnCompReadByCallbackWrite16bit(void) {

}
#pragma thumb off

#pragma swi_function(14)
#pragma thumb on
u16 GetCRC16(u16 crc, const void *data, u32 size) {

}

void Entry(void) {
}

#pragma thumb off

#pragma thumb on
void BitUnPack(void) {

}
void CpuFastSet(void) {

}
void CpuSet(void) {

}
void Div(void) {

}
void Halt(void) {

}
void HuffUnCompReadByCallback(void) {

}
void IntrWait(void) {

}
void IsDebugger(void) {

}
void LZ77UnCompReadByCallbackWrite16bit(void) {

}
void LZ77UnCompReadNormalWrite8bit(void) {

}
void RLUnCompReadNormalWrite8bit(void) {

}
void SoftReset(void) {

}
void WaitByLoop(void) {

}
#pragma thumb off

void func_02000954(u32 val, u32 *dst, u32 size) {
    u32 *end = (u32 *)((u8 *)dst + size);
    if ((s32)dst >= (s32)end)
        return;
    do {
        *dst++ = val;
    } while ((s32)dst < (s32)end);
}

/* NitroSDK autoload callback: invoked after each autoloaded file, this game needs
 * no per-file processing, so the callback does nothing.
 * NOTE (same execution): the other empty stubs in this file (msl_init_user,
 * boot_init_noop_020f22e4) are immediate returns too, so they execute identically. */
void AutoloadCallback(void) {
}

s32 func_02000ab0(s32 arg0) {
}

/* Metrowerks user-startup hook: Entry calls it once after hardware/BSS setup and
 * immediately before msl_run_static_constructors (the C++ static-constructor
 * pass). This build has no user initialization to do, so the hook is empty and
 * compiles to a bare return.
 * SAME EXECUTION: func_021201a4 is byte-identical (the empty console-init stub
 * called just before this one); every empty void function, such as
 * assert_site_hook, shares the same body. */
void msl_init_user(void) {
}

/* No-op assertion hook: call sites pass an assert site id (e.g.
 * MODS_LOAD_ASSERT_SITE) purely to mark where a check would go in a debug
 * build; this release build discards it and returns at once.
 * NOTE (same execution): msl_init_user and AutoloadCallback below are empty
 * stubs too, so all three execute identically (immediate return). */
void assert_site_hook(u32 site_id) {
}

/* Program entry point reached from Entry after low-level ARM9 setup: bring up
 * system services with system_init_early, then transfer control to game_main_loop,
 * which boots the game and runs its frame loop forever (so main never returns).
 * NOTE (same execution): no byte-identical twin is known; fixed_div_q12 and
 * msg_state_render_update share the two-call shape but neither the callees nor the purpose. */
void main(void) {
    M2C_UNK system_init_early();
    M2C_UNK game_main_loop();
    system_init_early();
    game_main_loop();
}

/* Constructs a collectable-item catalog effect: the shared entity init consumes
 * (effect, sourceRecord) still in r0/r1, then the item vtable replaces the base
 * vtable at +0 and the catalog record is stored at +8.  SAME EXECUTION as the
 * projectile and unit blueprint constructors -- only the installed vtable differs. */
void *collectable_item_blueprint_construct(void *effect, s32 sourceRecord) {
    M2C_UNK entity_blueprint_init();
    extern M2C_UNK g_collectable_item_blueprint_vtable;
    entity_blueprint_init();
    M2C_FIELD(effect, M2C_UNK **, BLUEPRINT_EFFECT_VTABLE) = &g_collectable_item_blueprint_vtable;
    M2C_FIELD(effect, s32 *, BLUEPRINT_EFFECT_RECORD) = sourceRecord;
    return effect;
}

/* Non-deleting destructor (vtable slot 0) for a collectable-item blueprint
 * effect: run the empty base blueprint destructor and return the effect pointer
 * unchanged. SAME EXECUTION: byte-identical to projectile_blueprint_slot_00,
 * unit_blueprint_slot_00 and unit_faction_blueprint_base_dtor; the slot_01
 * deleting destructors add effect_free on top of this teardown. */
s32 collectable_item_blueprint_slot_00(s32 self) {
    M2C_UNK blueprint_base_dtor_noop();
    blueprint_base_dtor_noop();
    return self;
}

s32 collectable_item_blueprint_slot_01(s32 effect) {
    M2C_UNK blueprint_base_dtor_noop();
    M2C_UNK effect_free(s32);

    /* Deleting destructor (vtable slot 1) for a collectable-item blueprint effect:
     * run the no-op base blueprint destructor, free the effect itself, and return
     * the original pointer.  SAME EXECUTION as projectile_blueprint_slot_01 and
     * unit_blueprint_slot_01; collectable_item_blueprint_slot_00 is the same teardown
     * without the trailing effect_free. */
    blueprint_base_dtor_noop();
    effect_free(effect);
    return effect;
}

u16 catalog_object_get_gfx_id(void *catalogObject) {
    /* Return the graphics id held in a catalog object's item-info block; callers use it to
     * resolve a store item to its entity sprite or as a collection-flag bit index.
     * NOTE (same execution): no byte-identical twin exists -- catalog_object_find_by_gfx_id
     * and the collection flag helpers call this getter after their own catalog scans. */
    return M2C_FIELD(M2C_FIELD(catalogObject, void **, CATALOG_ITEM_INFO), u16 *, CATALOG_ITEM_GFX_ID);
}

/* Per-family finalizer for collectable-item blueprint effects, run once after
 * catalog_build_effects has constructed each catalog item effect; the release
 * build needs no per-item finalization, so it discards its arguments and
 * returns.
 * NOTE (same execution): the projectile and unit family finalizers catalog_projectile_effect_finalize
 * and catalog_unit_effect_finalize are empty too, so all three execute identically. */
void catalog_item_effect_finalize(void *effect, void *record) {
}

/* Look up an item's asset-name record: read the first component id from the
 * item's info block and return the 8-byte record at that index of the table.
 * NOTE (same execution): get_item_key_binding indexes g_key_bindings with the
 * same component id, using 16-byte records instead. */
void *get_item_asset_name_entry(void *item) {
    extern M2C_UNK g_item_asset_name_table;

    return (void *)((s8 *)&g_item_asset_name_table + (M2C_FIELD(M2C_FIELD(item, void **, CATALOG_ITEM_INFO), s32 *, CATALOG_INFO_COMPONENT_0) * ITEM_ASSET_NAME_STRIDE));
}

void item_component_catalog_object(void *item, s32 componentIndex) {
    void get_item_component_0_object(void *);
    void get_item_component_1_object(void *);

    /* Resolve one of a catalog item's two component ids to its catalog object:
     * ITEM_COMPONENT_SECOND uses the id at info+100, while the first index and
     * any unknown index fall back to the id at info+96. NOTE (same execution):
     * no other function dispatches both component slots; func_020a6794 and
     * count_character_item_slot call this to enumerate an item's components. */
    switch (componentIndex) {
    case ITEM_COMPONENT_FIRST:
        get_item_component_0_object(item);
        return;
    case ITEM_COMPONENT_SECOND:
        get_item_component_1_object(item);
        return;
    default:
        get_item_component_0_object(item);
        return;
    }
}

void get_item_component_0_object(void *item) {
    void *get_catalog_object(s32);

    /* Resolve the item's first component id to its catalog object. SAME EXECUTION:
     * get_item_catalog_object and get_item_catalog_id_hints issue this exact call; only the
     * second-component helper (get_item_component_1_object) differs, at info+100. */
    get_catalog_object(M2C_FIELD(M2C_FIELD(item, void **, CATALOG_ITEM_INFO), s32 *, CATALOG_INFO_COMPONENT_0));
}

void get_item_component_1_object(void *item) {
    /* Resolve an item's second component id (info block +100) to its catalog object.
     * NOTE (same execution): get_item_component_0_object and get_item_catalog_object
     * do the identical lookup but read the first component id at info block +96. */
    get_catalog_object(M2C_FIELD(M2C_FIELD(item, void **, CATALOG_ITEM_INFO), s32 *, CATALOG_INFO_COMPONENT_1));
}

/* Resolve a catalog item to the mission base whose item message id matches: read
 * the catalog id from the item's info block (CATALOG_ITEM_INFO -> ITEM_INFO_CATALOG_ID)
 * and look it up in the mission-base registry.  The lookup is a tail call, so its
 * result is forwarded to the caller, which reads the base's MISSION_DEF_WORD1.
 * NOTE (same execution): get_item_catalog_object and get_item_component_0_object
 * perform the same info-block load but resolve it through get_catalog_object. */
s32 find_mission_base_for_item(void *item) {
    M2C_UNK find_mission_base_by_item_message_id(s32);
    return find_mission_base_by_item_message_id(M2C_FIELD(M2C_FIELD(item, void **, CATALOG_ITEM_INFO), s32 *, ITEM_INFO_CATALOG_ID));
}

/* Return the catalog id held in an item's +8 info block (CATALOG_ITEM_INFO ->
 * ITEM_INFO_CATALOG_ID).  SAME EXECUTION: get_item_catalog_id_hints is byte-identical to this
 * function, and get_item_component_0_object / get_item_catalog_object /
 * find_mission_base_for_item read this same word before resolving it further. */
s32 get_item_catalog_id(void *item) {
    return M2C_FIELD(M2C_FIELD(item, void **, CATALOG_ITEM_INFO), s32 *, ITEM_INFO_CATALOG_ID);
}

s32 get_item_catalog_id_hints(void *item) {
    /* Return a catalog item's id for the store detail text: read the info block at
     * CATALOG_ITEM_INFO and take its ITEM_INFO_CATALOG_ID word. SAME EXECUTION:
     * byte-identical to get_item_catalog_id -- the same load pair and return. */
    return M2C_FIELD(M2C_FIELD(item, void **, CATALOG_ITEM_INFO), s32 *, ITEM_INFO_CATALOG_ID);
}

/* Returns the item's key-binding record: read the catalog id from the item's info
 * block and index the g_key_bindings array of 16-byte records with it; the caller
 * reads KEY_BINDING_MSG_ID from the result for the reward detail text.
 * SAME EXECUTION: func_02000c7c indexes its own 8-byte-stride table with the same
 * catalog-id load; get_item_catalog_id and get_item_catalog_id_hints share the load only. */
void *get_item_key_binding(void *item) {
    extern M2C_UNK g_key_bindings;
    return (void *)((s8 *)&g_key_bindings + (M2C_FIELD(M2C_FIELD(item, void **, CATALOG_ITEM_INFO), s32 *, ITEM_INFO_CATALOG_ID) * KEY_BINDING_STRIDE));
}

/* Resolve an item to its catalog object: read the catalog id from the item's +8
 * info block and look it up through get_catalog_object, leaving the resolved object
 * in r0 for callers (which treat this as returning a catalog object pointer).
 * SAME EXECUTION: get_item_component_0_object is this exact body; get_item_catalog_id
 * and get_item_catalog_id_hints share only the catalog-id load. */
void get_item_catalog_object(void *item) {
    get_catalog_object(M2C_FIELD(M2C_FIELD(item, void **, CATALOG_ITEM_INFO), s32 *, ITEM_INFO_CATALOG_ID));
}

/* Cleanup destructor (vtable slot 0) for a vector2u8 board-position record: the
 * record owns no resources, so it does nothing. NOTE (same execution): every
 * `bx lr` no-op destructor, e.g. noop_destructor, array_vector2u8_slot_00 and
 * the other trivial vtable-slot-0 teardowns in this build. */
void vector2u8_slot_00(void) {
}

/* Constructs one of the five custom-faction blueprint objects: installs the custom vtable
 * and its 16-entry gfx/effect list, resets the name text, clears the id array and stores the
 * display name chosen by the blueprint kind (130..134, default "Unknown").  No whole-function
 * execution twin; the gfx-list initializer called here shares execution with func_0200218c. */
void *custom_faction_blueprint_construct(void *blueprint, s8 kind) {
    M2C_UNK faction_blueprint_gfx_list_init(void *, s32, M2C_UNK);
    M2C_UNK text_init(void *);
    M2C_UNK mem_fill_bytes(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_custom_faction_blueprint_vtable;
    extern M2C_UNK g_custom_wifi_player_b_name;
    extern M2C_UNK g_custom_wifi_player_a_name;
    extern M2C_UNK g_custom3_name;
    extern M2C_UNK g_custom2_name;
    extern M2C_UNK g_custom1_name;
    extern M2C_UNK g_unknown_blueprint_name;
    u32 kind_index;

    faction_blueprint_gfx_list_init(blueprint, blueprint + CUSTOM_BLUEPRINT_ID_ARRAY, 0);
    M2C_FIELD(blueprint, M2C_UNK **, CUSTOM_BLUEPRINT_VTABLE) = &g_custom_faction_blueprint_vtable;
    text_init(blueprint + CUSTOM_BLUEPRINT_TEXT);
    mem_fill_bytes(blueprint + CUSTOM_BLUEPRINT_ID_ARRAY, 0, 64);
    kind_index = kind - CUSTOM_BLUEPRINT_KIND_FIRST;
    M2C_FIELD(blueprint, s8 *, CUSTOM_BLUEPRINT_KIND_BYTE) = kind;
    switch (kind_index) {
    case CUSTOM_BLUEPRINT_KIND_WIFI_B - CUSTOM_BLUEPRINT_KIND_FIRST:
        M2C_FIELD(blueprint, M2C_UNK **, CUSTOM_BLUEPRINT_NAME) = &g_custom_wifi_player_b_name;
        break;
    case CUSTOM_BLUEPRINT_KIND_WIFI_A - CUSTOM_BLUEPRINT_KIND_FIRST:
        M2C_FIELD(blueprint, M2C_UNK **, CUSTOM_BLUEPRINT_NAME) = &g_custom_wifi_player_a_name;
        break;
    case CUSTOM_BLUEPRINT_KIND_3 - CUSTOM_BLUEPRINT_KIND_FIRST:
        M2C_FIELD(blueprint, M2C_UNK **, CUSTOM_BLUEPRINT_NAME) = &g_custom3_name;
        break;
    case CUSTOM_BLUEPRINT_KIND_2 - CUSTOM_BLUEPRINT_KIND_FIRST:
        M2C_FIELD(blueprint, M2C_UNK **, CUSTOM_BLUEPRINT_NAME) = &g_custom2_name;
        break;
    case CUSTOM_BLUEPRINT_KIND_1 - CUSTOM_BLUEPRINT_KIND_FIRST:
        M2C_FIELD(blueprint, M2C_UNK **, CUSTOM_BLUEPRINT_NAME) = &g_custom1_name;
        break;
    default:
        M2C_FIELD(blueprint, M2C_UNK **, CUSTOM_BLUEPRINT_NAME) = &g_unknown_blueprint_name;
        break;
    }
    return blueprint;
}

/* Non-deleting destructor (vtable slot 0) for a custom-faction blueprint: installs
 * the custom vtable, releases its effects, frees the name text and destroys the base
 * faction blueprint, leaving the object itself allocated. SAME EXECUTION as
 * custom_faction_blueprint_slot_01 apart from that trailing effect_free(blueprint). */
M2C_UNK **custom_faction_blueprint_slot_00(M2C_UNK **blueprint) {
    M2C_UNK blueprint_release_effects();
    M2C_UNK faction_blueprint_destroy(M2C_UNK **);
    M2C_UNK text_free(void *);
    extern M2C_UNK g_custom_faction_blueprint_vtable;

    M2C_FIELD(blueprint, M2C_UNK **, CUSTOM_BLUEPRINT_VTABLE) = &g_custom_faction_blueprint_vtable;
    blueprint_release_effects();
    text_free((void *)((s8 *)blueprint + CUSTOM_BLUEPRINT_TEXT));
    faction_blueprint_destroy(blueprint);
    return blueprint;
}

M2C_UNK **custom_faction_blueprint_slot_01(M2C_UNK **blueprint) {
    M2C_UNK blueprint_release_effects();
    M2C_UNK faction_blueprint_destroy(M2C_UNK **);
    M2C_UNK text_free(void *);
    extern M2C_UNK g_custom_faction_blueprint_vtable;

    /* Deleting destructor (vtable slot 1) for a custom-faction blueprint: installs the
     * custom vtable, releases its effects, frees the name text, destroys the base faction
     * blueprint, then frees the object itself.  SAME EXECUTION as
     * custom_faction_blueprint_slot_00 apart from the trailing effect_free(blueprint). */
    *blueprint = &g_custom_faction_blueprint_vtable;
    blueprint_release_effects();
    text_free((void *)((s8 *)blueprint + CUSTOM_BLUEPRINT_TEXT));
    faction_blueprint_destroy(blueprint);
    effect_free(blueprint);
    return blueprint;
}

s32 catalog_get_by_gfx_id(u16);
void catalog_unit_by_id(u16);
s32 gfx_id_is_valid(u16);
void list_collect_by_category(s32, u32, void *, s32);
s32 catalog_get_blueprint_list(void);
void catalog_find_blueprint_ref(void);
void *unit_faction_blueprint_construct(void *, void *, s32);
void *effect_alloc(s32, void *, s32);
void gfx_list_init(void *, void *, s32, s32);
void ptr_array_slot_00(void *);
void gfx_list_clear(void *);
void array_s32_push(void *, void *);
#pragma opt_strength_reduction off
/* Builds a custom faction blueprint's graphics: fills the 26 gfx-id slots, gathers part
 * ids from the owner's catalog by type, appends the template's base ids, then allocates
 * one effect per valid gfx id into the blueprint's effect list. */
void custom_faction_blueprint_init(void *blueprint, void *source) {
    u32 part_list[9];
    u32 gfx_index;
    s32 owner;
    u32 part_type;
    s32 slot;
    u32 index;
    s32 entry_index;
    s32 catalog_id;
    void *effect;
    gfx_list_init(part_list, g_custom_faction_gfx_tag, 54, 1);
    slot = 0;
    index = 0;
    do {
        M2C_FIELD((void *)((u32)blueprint + (index << 1)), u16 *, 56) = 65535;
        index++;
    } while (index < 26);
    M2C_FIELD(blueprint, u8 *, 49) = M2C_FIELD(source, u8 *, 19);
    catalog_unit_by_id(M2C_FIELD(source, u16 *, 10));
    catalog_find_blueprint_ref();
    owner = catalog_get_blueprint_list();
    part_type = 0;
    do {
        switch (part_type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        default:
            gfx_list_clear(part_list);
            list_collect_by_category(owner, part_type, part_list, 0);
            entry_index = 0;
            if ((s32)part_list[2] > 0)
                do {
                    M2C_FIELD((void *)((u32)blueprint + (slot << 1)), u16 *, 56) =
                        M2C_FIELD(M2C_FIELD(((void **)part_list[1])[entry_index], void **, 4), u16 *, 4);
                    entry_index++;
                    slot++;
                } while (entry_index < (s32)part_list[2]);
            break;
        }
        part_type++;
    } while (part_type < 20);
    index = 0;
    do {
        M2C_FIELD((void *)((u32)blueprint + (slot << 1)), u16 *, 56) = M2C_FIELD((void *)((u32)source + (index << 1)), u16 *, 8);
        index++;
        slot++;
    } while (index < 5);
    index = 0;
    do {
        M2C_FIELD((void *)((u32)blueprint + (slot << 1)), u16 *, 56) = ((u16 *)source)[index];
        index++;
        slot++;
    } while (index < 4);
    blueprint_release_effects(blueprint);
    source = g_custom_faction_gfx_tag;
    gfx_index = 0;
    do {
        if (gfx_id_is_valid(M2C_FIELD((void *)((u32)blueprint + (gfx_index << 1)), u16 *, 56))) {
            catalog_id = catalog_get_by_gfx_id(((u16 *)blueprint)[gfx_index + 28]);
            effect = effect_alloc(16, source, 124);
            if (effect)
                effect = unit_faction_blueprint_construct(effect, blueprint, catalog_id);
            array_s32_push((u8 *)blueprint + 4, effect);
        } else
            array_s32_push((u8 *)blueprint + 4, 0);
        gfx_index++;
    } while (gfx_index < 26);
    ptr_array_slot_00(part_list);
}
#pragma opt_strength_reduction reset
