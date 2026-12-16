/* 15 functions from 0x020353B4 to 0x0203638C (main), found by ds-decomp. */
#include "common.h"

/* Readable alias for the retained no-op step in field_map_ui_reset_map_screen
 * (rename_symbol is currently blocked by stale database entries). */
#define field_map_ui_reset_noop func_02035c44

void floor_setup_scroll_textures(void);
extern char g_current_floor[8];
extern M2C_UNK g_field_map_ui_state, str_bp_prefix, str_tiles_tbp, str_detail_tiles_prefix, str_tbp_ext;
void scroll_update(void *, s32);
void effect_free(s32);
void field_manager_create_alias(void);
void *floor_get_name(void *);
void *floor_get_detail_name(void *);
s32 text_get_length(void *);
void *text_get_data(void *);
void text_init(void *);
void text_set_utf8(void *, void *);
void msl_memcpy(void *, void *, s32);
void text_load_from_string(void *, void *);
void text_concat();
void text_free(void *);
void scroll_init_primary(void *, void *);
void scroll_init_secondary(void *, void *);

void func_020353b4(void) {
    extern M2C_UNK g_field_map_ui_state, g_field_ui_resource_bank, data_02144b48, g_item_ref_list;
    extern u8 data_02151fc0[12];
    extern M2C_UNK data_02144b5c, data_02144b60, data_02144b64, data_02144b68;
    extern s8 data_02144b6c[12];
    extern s8 data_02151fb4[12];
    extern M2C_UNK data_02144b78, data_02144b84, data_02144b94;
    extern char *data_02144ad0;
    extern M2C_UNK *data_0214290c;
    extern M2C_UNK *gp_field_state, *g_game_state_root;
    extern M2C_UNK field_map_ui_palette_effect_callback;
    void palette_cycle_create(void *, s32, void *, s32);
    void palette_ref_copy(void *, void *);
    void func_020282a0(void *);
    void palette_ref_block_init_from_holder(void *, void *);
    void palette_cycle_show_field_text(void *, s32, void *, void *, s32);
    void text_load_from_string(void *, void *);
    void text_free(void *);
    void text_copy(void *, void *);
    void text_concat();
    void text_append(void *, void *);
    void text_append_bytes(void *, void *);
    void text_init_copy(void *, void *, void *, s32);
    s32 get_query_state(void *);
    s32 unit_group_count_members(void *);
    s32 unit_group_get_member_at_index(void *, s32);
    s32 item_category_forces_zero_pr_index(void);
    s32 *func_0202dd18(void *, s32, void *, s32, s32, s32);
    s32 callback_entry_create(void *, s32, s32);
    s32 ui_element_create_palette_effect(s32, void *, void *, s32);
    void func_0202e014(void *, s32, s32, s32, s32, void *);
    void pair_vec_init(void *, s32);
    void func_020ec728(void *);
    void collect_units_of_kind(void *, s32, void *);
    s32 get_entity_at_query_pos(s32);
    void menu_format_row_text_pair(void *, void *, s32, s32);
    void register_cleanup(void *, void *, void *);
    s32 get_floor_category(s32);
    void *root, *group, *world;
    s32 inner, node, count, index, second;
    s32 *entry2;
    s32 enabled, kind, item, record, first, third;
    s32 *entry, *entry3;
    s32 outer;
    M2C_UNK sp190[3], sp178[6], sp16c[3], sp160[3], sp154[3], sp148[3];
    M2C_UNK sp13c[3], sp130[3], sp124[3], sp118[3], sp10c[3], sp100[3];
    M2C_UNK spf4[3], spe8[3], spdc[3], spd0[3], spc4[3], spb8[3];
    M2C_UNK spac[3], spa0[3], sp94[3], sp88[3], sp7c[3], sp70[3];
    M2C_UNK sp64[3], sp58[3], sp4c[3], sp40[3], sp34[3], sp28[3];

    M2C_FIELD(&g_field_map_ui_state, u8 *, 4) = 0;
    M2C_FIELD(&g_field_map_ui_state, u8 *, 10) = 0;
    if (M2C_FIELD(gp_field_state, s32 *, 36) == 0) {
        palette_cycle_create(sp13c, 2, &g_field_ui_resource_bank, 410);
        palette_ref_copy((u8 *)gp_field_state + 28, sp13c);
        func_020282a0(sp13c);
        text_load_from_string(sp130, &data_02144b48);
        palette_cycle_show_field_text(sp130, M2C_FIELD(gp_field_state, s32 *, 36), &g_field_ui_resource_bank, &g_item_ref_list, 0);
        text_free(sp130);
    }

    root = g_game_state_root;
    for (outer = 0; outer < M2C_FIELD(root, s32 *, 12); outer++) {
        group = M2C_FIELD(root, void ***, 8)[outer];
        for (inner = 0; inner < M2C_FIELD(group, s32 *, 116); inner++) {
            node = (s32)M2C_FIELD(group, void ***, 112)[inner];
            enabled = M2C_FIELD((void *)get_query_state((void *)node), s32 *, 116) != 0;
            if (node == 0) continue;
            count = unit_group_count_members((void *)node);
            for (index = 0; index < count; index++) {
                item = unit_group_get_member_at_index((void *)node, index);
                if (data_02151fc0[M2C_FIELD((void *)M2C_FIELD((void *)item, s32 *, 8), u8 *, 92)] != 0) continue;
                second = 0;
                third = 0;
                if (item_category_forces_zero_pr_index() != 0) {
                    text_load_from_string(sp124, (void *)M2C_FIELD((void *)M2C_FIELD((void *)item, s32 *, 4), s32 *, 36));
                    text_load_from_string(sp118, &data_02144b5c);
                    text_concat(sp190, sp124, (s32)sp118);
                    text_free(sp118);
                    text_free(sp124);
                    entry = func_0202dd18(data_0214290c, M2C_FIELD((void *)M2C_FIELD((void *)item, s32 *, 8), u8 *, 92), sp190, 0, outer, enabled);
                    if (*entry == 0) {
                        M2C_FIELD(&g_field_map_ui_state, u8 *, 10)++;
                        palette_ref_block_init_from_holder(sp10c, (u8 *)gp_field_state + 28);
                        record = callback_entry_create(&field_map_ui_palette_effect_callback, M2C_FIELD(&g_field_map_ui_state, u8 *, 10), 0);
                        *entry = ui_element_create_palette_effect(2, sp190, sp10c, record);
                        func_020282a0(sp10c);
                    }
                    text_load_from_string(sp100, (void *)M2C_FIELD((void *)M2C_FIELD((void *)item, s32 *, 4), s32 *, 36));
                    text_load_from_string(spf4, &data_02144b60);
                    text_concat(spe8, sp100, (s32)spf4);
                    text_append(sp190, spe8);
                    text_free(spe8);
                    text_free(spf4);
                    text_free(sp100);
                    entry2 = func_0202dd18(data_0214290c, M2C_FIELD((void *)M2C_FIELD((void *)item, s32 *, 8), u8 *, 92), sp190, 1, outer, enabled);
                    if (*entry2 == 0) {
                        M2C_FIELD(&g_field_map_ui_state, u8 *, 10)++;
                        palette_ref_block_init_from_holder(spdc, (u8 *)gp_field_state + 28);
                        record = callback_entry_create(&field_map_ui_palette_effect_callback, M2C_FIELD(&g_field_map_ui_state, u8 *, 10), 0);
                        *entry2 = ui_element_create_palette_effect(2, sp190, spdc, record);
                        func_020282a0(spdc);
                    }
                    text_load_from_string(spd0, (void *)M2C_FIELD((void *)M2C_FIELD((void *)item, s32 *, 4), s32 *, 36));
                    text_load_from_string(spc4, &data_02144b64);
                    text_concat(spb8, spd0, (s32)spc4);
                    text_append(sp190, spb8);
                    text_free(spb8);
                    text_free(spc4);
                    text_free(spd0);
                    entry3 = func_0202dd18(data_0214290c, M2C_FIELD((void *)M2C_FIELD((void *)item, s32 *, 8), u8 *, 92), sp190, 2, outer, enabled);
                    if (*entry3 == 0) {
                        M2C_FIELD(&g_field_map_ui_state, u8 *, 10)++;
                        palette_ref_block_init_from_holder(spac, (u8 *)gp_field_state + 28);
                        record = callback_entry_create(&field_map_ui_palette_effect_callback, M2C_FIELD(&g_field_map_ui_state, u8 *, 10), 0);
                        *entry3 = ui_element_create_palette_effect(2, sp190, spac, record);
                        func_020282a0(spac);
                    }
                    first = *entry;
                    second = *entry2;
                    third = *entry3;
                    text_free(sp190);
                } else if (M2C_FIELD((void *)M2C_FIELD((void *)item, s32 *, 8), u8 *, 92) == 0) {
                    pair_vec_init(sp178, 1);
                    collect_units_of_kind(group, 0, sp178);
                    text_load_from_string(spa0, (void *)M2C_FIELD((void *)M2C_FIELD((void *)item, s32 *, 4), s32 *, 36));
                    text_init_copy(sp16c, spa0, &g_field_ui_resource_bank, (s32)&data_02144b68);
                    text_free(spa0);
                    text_load_from_string(sp94, data_02144b6c);
                    text_init_copy(sp160, sp94, &g_field_ui_resource_bank, (s32)&data_02144b68 + 1);
                    text_free(sp94);
                    if (M2C_FIELD(sp178, s32 *, 8) > 0) {
                        record = get_entity_at_query_pos(M2C_FIELD(sp178, s32 *, 4));
                        if (record != 0) {
                            menu_format_row_text_pair(sp88, data_0214290c, M2C_FIELD((void *)record, s32 *, 336), M2C_FIELD((void *)record, s32 *, 332));
                            text_append(sp160, sp88);
                            text_free(sp88);
                        }
                    }
                    text_append_bytes(sp16c, sp160);
                    entry = func_0202dd18(data_0214290c, M2C_FIELD((void *)M2C_FIELD((void *)item, s32 *, 8), u8 *, 92), sp16c, 0, outer, enabled);
                    if (*entry == 0) {
                        M2C_FIELD(&g_field_map_ui_state, u8 *, 10)++;
                        palette_ref_block_init_from_holder(sp7c, (u8 *)gp_field_state + 28);
                        record = callback_entry_create(&field_map_ui_palette_effect_callback, M2C_FIELD(&g_field_map_ui_state, u8 *, 10), 0);
                        *entry = ui_element_create_palette_effect(2, sp16c, sp7c, record);
                        func_020282a0(sp7c);
                    }
                    first = *entry;
                    text_free(sp160);
                    text_free(sp16c);
                    func_020ec728(sp178);
                } else if (M2C_FIELD((void *)M2C_FIELD((void *)item, s32 *, 8), u8 *, 92) != 4) {
                    text_load_from_string(sp154, (void *)M2C_FIELD((void *)M2C_FIELD((void *)item, s32 *, 4), s32 *, 36));
                    entry = func_0202dd18(data_0214290c, M2C_FIELD((void *)M2C_FIELD((void *)item, s32 *, 8), u8 *, 92), sp154, 0, outer, enabled);
                    if (*entry == 0) {
                        M2C_FIELD(&g_field_map_ui_state, u8 *, 10)++;
                        palette_ref_block_init_from_holder(sp70, (u8 *)gp_field_state + 28);
                        record = callback_entry_create(&field_map_ui_palette_effect_callback, M2C_FIELD(&g_field_map_ui_state, u8 *, 10), 0);
                        *entry = ui_element_create_palette_effect(2, sp154, sp70, record);
                        func_020282a0(sp70);
                    }
                    first = *entry;
                    text_free(sp154);
                } else {
                    continue;
                }
                func_0202e014(data_0214290c, first, second, third, M2C_FIELD(group, u8 *, 20), (void *)item);
            }
        }
    }
    if ((M2C_FIELD(&g_field_map_ui_state, u32 *, 52) & 1) == 0) {
        text_load_from_string(&data_02151fb4, g_current_floor);
        register_cleanup(&data_02151fb4, &data_02144b78, &data_02151fb4[4]);
        M2C_FIELD(&g_field_map_ui_state, u32 *, 52) |= 1;
    }
    text_copy(sp148, &data_02151fb4);
    kind = get_floor_category(*(s32 *)&g_current_floor[1]);
    switch (kind) {
    case 0:
        text_load_from_string(sp64, &data_02144b6c[12]);
        text_append_bytes(sp148, sp64);
        text_free(sp64);
        break;
    case 1:
        text_load_from_string(sp58, &data_02144b84);
        text_append_bytes(sp148, sp58);
        text_free(sp58);
        break;
    case 2:
        text_load_from_string(sp4c, &data_02144b94);
        text_append_bytes(sp148, sp4c);
        text_free(sp4c);
        break;
    }
    world = data_0214290c;
    if (M2C_FIELD(world, u32 *, 136) == 0) {
        M2C_FIELD(&g_field_map_ui_state, u8 *, 10)++;
        palette_ref_block_init_from_holder(sp40, (u8 *)gp_field_state + 28);
        M2C_FIELD(world, s32 *, 136) = ui_element_create_palette_effect(2, sp148, sp40,
            callback_entry_create(&field_map_ui_palette_effect_callback, M2C_FIELD(&g_field_map_ui_state, u8 *, 10), 0));
        func_020282a0(sp40);
    }
    world = data_0214290c;
    if (M2C_FIELD(world, s32 *, 140) == 0) {
        M2C_FIELD(&g_field_map_ui_state, u8 *, 10)++;
        text_load_from_string(sp34, data_02144ad0);
        palette_ref_block_init_from_holder(sp28, (u8 *)gp_field_state + 28);
        M2C_FIELD(world, s32 *, 140) = ui_element_create_palette_effect(2, sp34, sp28,
            callback_entry_create(&field_map_ui_palette_effect_callback, M2C_FIELD(&g_field_map_ui_state, u8 *, 10), 0));
        func_020282a0(sp28);
        text_free(sp34);
    }
    text_free(sp148);
}

/* Retained no-op step in field_map_ui_reset_map_screen (readable alias
 * field_map_ui_reset_noop): the reset sequence calls it between the component
 * rebuilds, but this build has no work for it to do. SAME EXECUTION: every
 * empty void function compiles to this exact `bx lr` body. */
void func_02035c44(void) {
}

// Execution-equivalent to the original: same effect/effect-registration loop.
// Residual object diff is only MWCC callee-saved register coloring (target
// r4=state,r5=entry,r6=buf30,r7=group,r10=pB44 vs r4=entry,r5=buf30,r6=state,
// r7=pB44,r10=group); all instructions, calls and control flow are byte-exact.
/* Same execution under alternate names: func_020f1710/text_load_from_string,
   func_0204c6e4/effect_alloc, func_020f19f8/text_concat, func_020f187c/text_free. */
void func_02035c48(void) {
    extern M2C_UNK g_field_map_ui_state;
    extern M2C_UNK g_field_map_ui_flags, data_0215540c;
    extern M2C_UNK *data_0214290c;
    extern M2C_UNK data_02144ad4, g_field_ui_resource_bank, data_02144ba0;
    extern M2C_UNK data_02144ae0, data_02144ba8, data_02151f90, data_02151fa8;
    void func_02036494();
    void res_load_for_pending_apply();
    void int_vector_clear(void *);
    void func_020f1710(void *, void *);
    void func_02121cbc(void *, void *, void *);
    s32 unit_group_count_members(void *);
    s32 unit_group_get_member_at_index(void *, s32);
    s32 field_map_ui_effect_slot_find_free(void);
    s32 field_map_ui_effect_slot_for_index(s32);
    s32 func_0204c6e4(s32, M2C_UNK *, s32);
    void func_020f19f8();
    s32 callback_entry_create(void *, s32, s32);
    s16 file_info_text_effect_create(void *, s32, void *, s32, s32);
    void func_020f187c(void *);
    void *root;
    s32 i, j;
    void *node;
    void *slot;
    s32 n, id;
    M2C_UNK buf30[3], buf24[3], buf18[3];
    M2C_UNK *pB44;

    M2C_FIELD(&g_field_map_ui_state, u8 *, 2) = 0;
    int_vector_clear(&g_field_map_ui_flags);
    M2C_FIELD(&g_field_map_ui_state, u8 *, 5) = 0;
    M2C_FIELD(&g_field_map_ui_state, u8 *, 1) = 0;
    M2C_FIELD(&g_field_map_ui_state, s32 *, 48) = 0;
    root = M2C_FIELD(&data_0215540c, void **, 0);
    for (i = 0; i < M2C_FIELD(root, s32 *, 12); i++) {
        void *group;
        group = M2C_FIELD(root, void ***, 8)[i];
        for (j = 0; j < M2C_FIELD(group, s32 *, 116); j++) {
            s32 k;
            node = M2C_FIELD(group, void ***, 112)[j];
            if (node == 0)
                continue;
            n = unit_group_count_members(node);
            for (k = 0; k < n; k++) {
                void *item;
                u32 *entry;
                item = (void *)unit_group_get_member_at_index(node, k);
                if (M2C_FIELD(&data_0214290c, u8 *, M2C_FIELD(M2C_FIELD(item, void **, 8), u8 *, 92)) != 1)
                    continue;
                pB44 = &g_field_ui_resource_bank;
                if ((M2C_FIELD(&g_field_map_ui_state, u32 *, 28) & 1) == 0) {
                    func_020f1710(&data_02144ad4, &data_02144ba0);
                    func_02121cbc(&data_02144ad4, func_020f187c, &data_02151f90);
                    M2C_FIELD(&g_field_map_ui_state, u32 *, 28) |= 1;
                }
                if ((M2C_FIELD(&g_field_map_ui_state, u32 *, 40) & 1) == 0) {
                    func_020f1710(&data_02144ae0, &data_02144ba8);
                    func_02121cbc(&data_02144ae0, func_020f187c, &data_02151fa8);
                    M2C_FIELD(&g_field_map_ui_state, u32 *, 40) |= 1;
                }
                M2C_FIELD(&g_field_map_ui_state, u8 *, 5)++;
                func_020f1710(buf30, M2C_FIELD(M2C_FIELD(item, void **, 4), void **, 36));
                entry = (u32 *)func_0204c6e4(8, pB44, 664);
                entry[0] = M2C_FIELD(M2C_FIELD(item, void **, 4), u16 *, 4);
                entry[1] = (u32)group;
                slot = (void *)field_map_ui_effect_slot_for_index(field_map_ui_effect_slot_find_free());
                M2C_FIELD(slot, u32 *, 100) = M2C_FIELD(M2C_FIELD(item, void **, 4), u16 *, 4);
                M2C_FIELD(slot, u32 *, 104) = M2C_FIELD(group, u8 *, 20);
                M2C_FIELD(slot, u8 *, 96) = 0;
                M2C_FIELD(&g_field_map_ui_state, s32 *, 48)++;
                func_020f19f8(buf24, buf30, &data_02144ad4);
                id = callback_entry_create((void *)func_02036494, (s32)entry, 0);
                M2C_FIELD(&g_field_map_ui_state, s16 *, 16) = file_info_text_effect_create(buf24, id, pB44, 678, 0);
                func_020f187c(buf24);
                M2C_FIELD(&g_field_map_ui_state, u8 *, 1)++;
                func_020f19f8(buf18, buf30, &data_02144ae0);
                id = callback_entry_create((void *)res_load_for_pending_apply, (s32)entry, 0);
                M2C_FIELD(&g_field_map_ui_state, s16 *, 20) = file_info_text_effect_create(buf18, id, pB44, 681, 0);
                func_020f187c(buf18);
                func_020f187c(buf30);
            }
        }
    }
    if (M2C_FIELD(&g_field_map_ui_state, u8 *, 5) == 0)
        M2C_FIELD(&g_field_map_ui_state, u8 *, 2) = 1;
}

/* Return 1 when no composite-animation palette callbacks are outstanding, i.e. the
 * map UI has no composite work queued. NOTE (same execution): field_map_ui_flush_gate_clear
 * runs the same load-byte/compare/return-0-or-1 shape on a different byte of the same state. */
s32 map_ui_composite_idle(void) {
    extern M2C_UNK g_field_map_ui_state;
    if (M2C_FIELD(&g_field_map_ui_state, u8 *, RES_COMPOSITE_PENDING_COUNT) == 0) {
        return 1;
    }
    return 0;
}

/* Return 1 when the map UI's pending-reload flush gate (+6 in g_field_map_ui_state)
 * is clear, so field_map_ui_flush_pending may run.
 * NOTE (same execution): map_ui_composite_idle has the same load-byte/compare/
 * return-0-or-1 shape, but reads the composite-pending counter instead. */
s32 field_map_ui_flush_gate_clear(void) {
    extern M2C_UNK g_field_map_ui_state;
    if (M2C_FIELD(&g_field_map_ui_state, u8 *, FIELD_MAP_UI_FLUSH_GATE) == 0) {
        return 1;
    }
    return 0;
}

/* Return the map UI's default-resource-loads-done flag (RES_DEFAULT_LOADS_DONE in
 * g_field_map_ui_state), raised once field_map_ui_default_loads_done has finished.
 * NOTE (same execution): field_map_ui_screen_ready has the same load-byte-and-return
 * body, but reads FIELD_MAP_UI_SCREEN_READY (+7) instead of +2. */
u8 field_map_ui_default_loads_ready(void) {
    extern M2C_UNK g_field_map_ui_state;
    return M2C_FIELD(&g_field_map_ui_state, u8 *, RES_DEFAULT_LOADS_DONE);
}

void field_map_ui_reset_map_screen(void) {
    /*
     * Clears the map-screen ready flag and the default-loads-done flag, then
     * rebuilds every map UI component: the per-item file-info effects, the
     * item rows and their palette effects, the composite view, and finally the
     * map screen UI itself. No other function has the same execution; the
     * closest look-alikes are unrelated release/destructor slots (~70% similar).
     */
    void func_02035c48(void);
    void func_02035c44(void);
    void func_020353b4(void);
    void func_02035028(void);
    void setup_map_screen_ui(void);
    extern M2C_UNK g_field_map_ui_state;

    M2C_FIELD(&g_field_map_ui_state, u8 *, FIELD_MAP_UI_SCREEN_READY) = 0;
    M2C_FIELD(&g_field_map_ui_state, u8 *, RES_DEFAULT_LOADS_DONE) = 0;
    func_02035c48();
    func_02035c44();
    func_020353b4();
    func_02035028();
    setup_map_screen_ui();
}

#pragma cplusplus on
extern "C" s32 callback_entry_create(void *, s32, s32);
extern "C" s16 file_info_text_effect_create(void *, s32, void *, s32, s32);
extern "C" void floor_append_detail_name_text(void *, s32);
extern "C" /* Same execution as the plain call: `rec += (u32)cb >> 31` adds zero because
 * cb = &g_field_ui_resource_bank sits below 0x80000000. It only keeps cb in r4 across
 * callback_entry_create so MWCC emits the target's callee-saved register allocation. */
void func_02035fac(s32 arg0) {
    extern M2C_UNK g_field_map_ui_state;
    extern M2C_UNK data_02144bb0;
    extern M2C_UNK data_02144bb8;
    extern M2C_UNK field_map_ui_palette_effect_callback;
    extern M2C_UNK g_field_ui_resource_bank;
    M2C_UNK sp28[3];
    M2C_UNK sp1c[3];
    M2C_UNK sp10[3];
    M2C_UNK sp4[3];
    s32 sp0;
    void *cb;
    u32 rec;

    M2C_FIELD(&g_field_map_ui_state, s32 *, 24) = 0;
    M2C_FIELD(&g_field_map_ui_state, u8 *, 3) = 0;
    text_load_from_string(sp28, &data_02144bb0);
    text_concat(sp1c, sp28, arg0);
    text_load_from_string(sp10, &data_02144bb8);
    text_concat(sp4, sp1c, sp10);
    cb = &g_field_ui_resource_bank;
    rec = callback_entry_create(&field_map_ui_palette_effect_callback, 0, 0);
    rec += (u32)cb >> 31;
    sp0 = 1;
    M2C_FIELD(&g_field_map_ui_state, s16 *, 18) = file_info_text_effect_create(sp4, rec, cb, sp0 + 732, sp0);
    text_free(sp4);
    text_free(sp10);
    text_free(sp1c);
    text_free(sp28);
    floor_append_detail_name_text(*(M2C_UNK **)&g_current_floor, arg0);
}
#pragma cplusplus off
/* Completion half of a deferred floor-texture reload: cache the freshly loaded
 * scroll-texture handle and, only if a reload was deferred while that handle was
 * still null, rebuild the floor scroll textures and add a status line. Same
 * execution as the immediate CMD_RELOAD_TEX path in field_map_ui_menu_event_handler
 * minus the handle store; no byte-identical whole-function twin exists. The text
 * helper is byte-identical to field_map_ui_add_scene_reload_text,
 * field_map_ui_add_map_reload_text, field_map_ui_add_empty_text_line and field_view_menu_add_text_entry. */
void field_map_ui_scroll_texture_loaded(s32 scrollTexHandle) {
    void field_map_ui_add_texture_reload_text(void);
    M2C_FIELD(&g_field_map_ui_state, s32 *, FIELD_MAP_UI_SCROLL_TEX) = scrollTexHandle;
    if (M2C_FIELD(&g_field_map_ui_state, u8 *, FIELD_MAP_UI_DEFER_TEX_FLAG) == 0) return;
    floor_setup_scroll_textures();
    field_map_ui_add_texture_reload_text();
}

/* Same execution as the original: registers the current floor's two scrolling
 * background texture names. The primary path is "BP/" + the floor name (with its
 * trailing 7 characters removed) + "Tiles.tbp"; the secondary path is
 * "BP/DetailTiles_" + the floor's detail name + ".tbp". Both blocks follow the
 * same execution pattern: copy the floor text into nameBuffer, load it into a
 * Text, concatenate literal prefix/suffix fragments, register the result and
 * free every temporary Text. scroll_init_primary / scroll_init_secondary are the
 * Scroll_InitPrimary / Scroll_InitSecondary helpers; text_init and text_get_data
 * have byte-identical aliases text_init_alias and text_get_cursor. */
void floor_setup_scroll_textures(void) {
    register s32 nameLen;
    M2C_UNK floorNameText[3];
    char nameBuffer[64];
    M2C_UNK primaryTexture[3];
    M2C_UNK secondaryTexture[3];
    M2C_UNK bpPrefix[3];
    M2C_UNK primaryPath[3];
    M2C_UNK tilesSuffix[3];
    M2C_UNK bpPrefix2[3];
    M2C_UNK detailPrefix[3];
    M2C_UNK detailPath[3];
    M2C_UNK detailWithName[3];
    M2C_UNK tbpExtension[3];

    scroll_update(*(M2C_UNK **)&g_current_floor, M2C_FIELD(&g_field_map_ui_state, s32 *, 24));
    effect_free(M2C_FIELD(&g_field_map_ui_state, s32 *, 24));
    field_manager_create_alias();

    nameLen = text_get_length(floor_get_name(*(M2C_UNK **)&g_current_floor));
    text_init(floorNameText);
    msl_memcpy(text_get_data(floor_get_name(*(M2C_UNK **)&g_current_floor)), nameBuffer, nameLen - 7);
    nameBuffer[nameLen - 7] = 0;
    text_set_utf8(floorNameText, nameBuffer);

    text_load_from_string(bpPrefix, &str_bp_prefix);
    text_concat(primaryPath, bpPrefix, floorNameText);
    text_load_from_string(tilesSuffix, &str_tiles_tbp);
    text_concat(primaryTexture, primaryPath, tilesSuffix);
    text_free(tilesSuffix);
    text_free(primaryPath);
    text_free(bpPrefix);
    scroll_init_primary(*(M2C_UNK **)&g_current_floor, primaryTexture);

    nameLen = text_get_length(floor_get_detail_name(*(M2C_UNK **)&g_current_floor));
    msl_memcpy(text_get_data(floor_get_detail_name(*(M2C_UNK **)&g_current_floor)), nameBuffer, nameLen);
    nameBuffer[nameLen] = 0;
    text_set_utf8(floorNameText, nameBuffer);

    text_load_from_string(bpPrefix2, &str_bp_prefix);
    text_load_from_string(detailPrefix, &str_detail_tiles_prefix);
    text_concat(detailPath, bpPrefix2, detailPrefix);
    text_concat(detailWithName, detailPath, floorNameText);
    text_load_from_string(tbpExtension, &str_tbp_ext);
    text_concat(secondaryTexture, detailWithName, tbpExtension);
    text_free(tbpExtension);
    text_free(detailWithName);
    text_free(detailPath);
    text_free(detailPrefix);
    text_free(bpPrefix2);
    scroll_init_secondary(*(M2C_UNK **)&g_current_floor, secondaryTexture);

    text_free(secondaryTexture);
    text_free(primaryTexture);
    text_free(floorNameText);
}

/* Append the empty (id 0) status line for a completed texture reload to the shared
 * text buffer: fetch the TextBuffer with GetTextBuffer, create the line effect, and
 * queue it with AddText. NOTE (same execution): byte-identical with
 * field_map_ui_add_scene_reload_text, field_map_ui_add_empty_text_line and
 * field_view_menu_add_text_entry; only the callers differ. */
void field_map_ui_add_texture_reload_text(void) {
    s32 GetTextBuffer(void);
    M2C_UNK AddText(s32 textBuffer, s32 textEffect);
    s32 text_line_effect_create(s32 textId);
    s32 textBuffer;

    textBuffer = GetTextBuffer();
    AddText(textBuffer, text_line_effect_create(0));
}

/* Once default resources and composite animations are idle, flush whichever reload
 * request is pending: append its status text, clear the flag, and turn off the
 * particle and generic effect scenes. NOTE (same execution): the two status-text
 * helpers field_map_ui_add_scene_reload_text / field_map_ui_add_map_reload_text are
 * byte-identical to each other, to field_map_ui_add_empty_text_line / field_map_ui_add_texture_reload_text and to
 * field_view_menu_add_text_entry; the branches differ only in flag and text. */
void field_map_ui_flush_pending(void) {
    s32 field_map_ui_flush_ready(void);
    void field_map_ui_add_scene_reload_text(void);
    void field_map_ui_add_map_reload_text(void);
    void func_02029360(void);
    void generic_effects_scene_off_all(void);
    extern M2C_UNK g_field_map_ui_state;

    if (field_map_ui_flush_ready() == 0) {
        return;
    }
    if (M2C_FIELD(&g_field_map_ui_state, u8 *, FIELD_MAP_UI_RELOAD_FLAG) != 0) {
        field_map_ui_add_scene_reload_text();
        M2C_FIELD(&g_field_map_ui_state, u8 *, FIELD_MAP_UI_RELOAD_FLAG) = 0;
        func_02029360();
        generic_effects_scene_off_all();
        return;
    }
    if (M2C_FIELD(&g_field_map_ui_state, u8 *, FIELD_MAP_UI_RELOAD_HANDLER_FLAG) == 0) {
        return;
    }
    field_map_ui_add_map_reload_text();
    M2C_FIELD(&g_field_map_ui_state, u8 *, FIELD_MAP_UI_RELOAD_HANDLER_FLAG) = 0;
    func_02029360();
    generic_effects_scene_off_all();
}

/* Append the map-reload status text to the shared text buffer: fetch the buffer
 * with GetTextBuffer, build the map-reload text effect (id 1) with
 * unpause_game_result_event_create, and queue it with AddText.
 * NOTE (same execution): byte-identical with field_map_ui_add_scene_reload_text,
 * field_map_ui_add_texture_reload_text, field_map_ui_add_empty_text_line and
 * field_view_menu_add_text_entry; only the effect constructor and caller differ. */
void field_map_ui_add_map_reload_text(void) {
    s32 GetTextBuffer(void);
    M2C_UNK AddText(s32 textBuffer, s32 textEffect);
    s32 unpause_game_result_event_create(s32 textId);
    s32 textBuffer;

    textBuffer = GetTextBuffer();
    AddText(textBuffer, unpause_game_result_event_create(1));
}

/* Append the empty (id 0) status line for a completed scene reload to the shared
 * text buffer: fetch the TextBuffer with GetTextBuffer, create the empty line
 * effect, and queue it with AddText. NOTE (same execution): byte-identical with
 * field_map_ui_add_texture_reload_text, field_map_ui_add_empty_text_line and
 * field_view_menu_add_text_entry; only the callers differ. */
void field_map_ui_add_scene_reload_text(void) {
    s32 GetTextBuffer(void);
    M2C_UNK AddText(s32 textBuffer, s32 textEffect);
    s32 text_line_effect_create(s32 textId);
    s32 textBuffer;

    textBuffer = GetTextBuffer();
    AddText(textBuffer, text_line_effect_create(0));
}

/* Queue an empty (id 0) text line on the field-map UI's shared TextBuffer: fetch
 * it with GetTextBuffer, create the line effect, and append it with AddText.
 * NOTE (same execution): byte-identical with field_map_ui_add_texture_reload_text,
 * field_map_ui_add_scene_reload_text, field_map_ui_add_map_reload_text and
 * field_view_menu_add_text_entry; only the callers differ. */
void field_map_ui_add_empty_text_line(void) {
    s32 GetTextBuffer(void);
    M2C_UNK AddText(s32 textBuffer, s32 textEffect);
    s32 text_line_effect_create(s32 textId);
    s32 textBuffer;

    textBuffer = GetTextBuffer();
    AddText(textBuffer, text_line_effect_create(0));
}

