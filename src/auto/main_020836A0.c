/* 26 functions from 0x02082DCC to 0x02083CBC (main), found by ds-decomp. */
#include "common.h"

void func_0208382c(void *arg0, void *arg1);
void scripting_macro_case0_update_other_team_kind(M2C_UNK arg0, void *arg1);

#pragma cplusplus on
struct Vtbl02082ed4 {
    virtual void m0();
    virtual void m1();
    virtual void m2(void *elem);
};
#pragma cplusplus reset

extern M2C_UNK g_sim_rng_context;
extern void *g_item_ref_list;
extern void *g_entity_manager;
extern void *g_spell_target_pool;
extern void *g_magic_influence_pool;
extern void *data_02155168;
extern void *g_sim_scan_manager;
extern void *data_02155164;
extern void *g_spell_source_tracker;
extern M2C_UNK g_sim_simulation_vtable;
extern M2C_UNK g_sim_rng_vtable;
extern M2C_UNK g_effect_task_mgr;
extern M2C_UNK g_script_macro_action_owner;

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

void rng_next_scaled(s32, M2C_UNK *, s32, M2C_UNK);

#pragma scheduling off

/* Same execution as the original. Calls, stack frame, control flow, loads,
   stores and literal pool are byte-identical; the only difference is MWCC's
   assignment of callee-saved register homes to the loop's live values
   (target: &sp0=r4, i=r5, arg0=r6, consts=r8/r7, temp=r9). Using a void *
   prototype for get_other_team_state removes the spurious (i >> 31) pointer bias. */
void sim_simulation_finalize(void *arg0) {
    void func_020803b8(void);
    void inventory_refilter_all_item_refs(void *);
    void sim_entity_manager_frame_update(void *);
    void spell_target_pool_frame_update(void *);
    void magic_influence_pool_reap_released(void *);
    void spell_query_pos_list_process(void *);
    void sim_scan_manager_process_pending(void *);
    void game_rule_manager_frame_update(void *);
    void particle_effects_frame_update(void);
    void generic_effects_frame_update(void);
    void spell_source_refs_frame_tick(void *);
    s32 ms_to_frames(s32);
    u64 u32_divmod(s32, s32);
    void array_item_ref_init(void *, s32);
    void inventory_collect_player_refs(void *, void *);
    M2C_UNK get_other_team_state(void *);
    void sim_dir_effect_add_value(M2C_UNK, s32);
    M2C_UNK sim_team_get_id(M2C_UNK);
    void skirmish_add_team_dir_effect_score(M2C_UNK, s32);
    void array_team_ref_slot_00(void *);
    void inventory_refresh_widget_displays(void *);
    s32 sim_frame_text_event_create(void);
    void AddText(void *, s32);

    s32 i;
    u8 sp0[4];
    M2C_UNK temp;
    M2C_UNK sub;
    u8 list[24];

    M2C_FIELD(&g_sim_rng_context, u8 *, 0) = 1;
    M2C_FIELD(arg0, s32 *, 2228) += 1;
    func_020803b8();
    inventory_refilter_all_item_refs(g_item_ref_list);
    sim_entity_manager_frame_update(g_entity_manager);
    spell_target_pool_frame_update(g_spell_target_pool);
    magic_influence_pool_reap_released(g_magic_influence_pool);
    spell_query_pos_list_process(data_02155168);
    sim_scan_manager_process_pending(g_sim_scan_manager);
    game_rule_manager_frame_update(data_02155164);
    particle_effects_frame_update();
    generic_effects_frame_update();
    spell_source_refs_frame_tick(g_spell_source_tracker);

    if ((u32)(u32_divmod(M2C_FIELD(arg0, s32 *, 2228), (u16)ms_to_frames(60000)) >> 32) == 0) {
        array_item_ref_init(list, 1);
        inventory_collect_player_refs(g_item_ref_list, list);
        for (i = 0; i < M2C_FIELD(list, s32 *, 8); i++) {
            sp0[0] = M2C_FIELD(list, u8 **, 4)[i];
            temp = get_other_team_state(sp0);
            if (temp != 0) {
                sim_dir_effect_add_value(temp, 5);
                sub = sim_team_get_id(temp);
                skirmish_add_team_dir_effect_score(sub, 5);
            }
        }
        array_team_ref_slot_00(list);
    }

    inventory_refresh_widget_displays(g_item_ref_list);
    AddText((u8 *)arg0 + 48, sim_frame_text_event_create());
    M2C_FIELD(&g_sim_rng_context, u8 *, 0) = 0;
}
#pragma scheduling off
