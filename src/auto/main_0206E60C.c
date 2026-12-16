/* 35 functions from 0x0206E60C to 0x0206F584 (main), found by ds-decomp. */
#include "common.h"

struct Func0206ecc8_Pair {
    u8 a;
    u8 b;
};

#pragma cplusplus on
/* Entity resolved from a spell command's target pair in the shared target pool.
 * m6 forwards a unit ref to that entity (slot_15 passes the current query pair). */
struct Struct_0206ed88 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6(s32);
};
#pragma cplusplus off

// Same execution as the original: the two remaining diffs are complementary
// -O4,p CSE choices for &pair (r11 at the calls vs a stack reload at the end).
void func_0206e60c(s32 arg0, u32 arg1, u32 arg2, u32 arg3) {
 s32 get_entity_at_query_pos_flag1(s32),func_020875c8(s32),func_020ec5a8(void*,s32),func_020ef1d0(void*),func_02087634(void),collect_positions_in_radius(void*,void*,u32,u32,u8*,s32),func_020ec818(s32,s32),func_0208727c(s32),func_02085d58(s32,s32),fx_mul12_scale_whole_to_result_thunk(s32*,s32*,s32),func_02008624(s32*,s32*),func_02004344(s32*,s32*),func_0200fac4(s32*,s32*),func_020092a8(void),func_020a186c(void),func_020ec728(void*);
 void func_020ec8dc(s32, struct Func0206ecc8_Pair); void func_020ef118(void*,s32),func_020ef144(void*),func_0200d978(s32*,s32*,s32*),fx_sub_f32_reversed(M2C_UNK,f32,M2C_UNK),func_0206e970(s32,s32,s32,s32);
 u8 *func_020ef1e0(void*,s32),*get_queried_team_ref(void);
 extern u8 data_0214ad09; extern u32 data_02155224;
 s32 spA0[6],sp60[16],sp5c,sp58,sp54,sp50,sp4c,sp48,sp44,sp40; volatile s32 sp3c; s32 sp38,sp34,sp30; volatile s32 sp2c; s32 sp28,sp24,sp20,sp1c;
 u8 sp18;
 struct Func0206ecc8_Pair *position; s32 *val; s32 *obj; s32 *p,r,i;  u32 n; u32 w,h;
 obj=(s32*)get_entity_at_query_pos_flag1(arg0+36); r=func_020875c8((s32)obj+228); if(!r)return;
 sp5c=819; func_020ec5a8(spA0,1); n=0;
 do {
 void *manager;
 func_020ef118(sp60,1);
 sp18=data_0214ad09; manager=(void*)data_02155224;
 p=(s32*)func_02087634(); collect_positions_in_radius(manager,sp60,arg1,n,&sp18,(s32)p);
 for(i=0;i<func_020ef1d0(sp60);i++) { struct Func0206ecc8_Pair pair; u8 *e; val=&sp58; position=&pair; e=func_020ef1e0(sp60,i); *position=*(struct Func0206ecc8_Pair *)e;
 if(!func_020ec818((s32)spA0,(s32)position)) { p=(s32*)func_0208727c((s32)position);
 if(p&&!func_02085d58(r,(s32)(p+57))) { fx_mul12_scale_whole_to_result_thunk(&sp48,&sp5c,n);sp44=0;sp58=sp48;sp40=sp48;
 if(func_02008624(&sp44,&sp40)){sp3c=0; e=(u8*)&sp3c;} else {e=(u8*)val;} sp38=*(s32*)e; func_02004344(val,&sp38); sp34=4096;sp30=sp58;
 if(func_0200fac4(&sp34,&sp30)){sp2c=4096; e=(u8*)&sp2c;} else {e=(u8*)val;} sp28=*(s32*)e; func_02004344(val,&sp28); sp24=sp58;fx_sub_f32_reversed((M2C_UNK)&sp54,1.0f,(M2C_UNK)&sp24);
 p=(s32*)M2C_FIELD(obj,s32*,352);p=(s32*)M2C_FIELD(p,s32*,8);w=M2C_FIELD(p,u16*,114);sp20=M2C_FIELD(p,u16*,112)<<12;func_0200d978(&sp50,&sp20,&sp54);sp1c=w<<12;func_0200d978(&sp4c,&sp1c,&sp54);h=(u16)(sp50>>12);w=(u16)(sp4c>>12);
 if(M2C_FIELD(func_020092a8(),u8*,17)){func_020a186c();if(M2C_FIELD(r,u8*,20)==*get_queried_team_ref()){h=(u16)(h*2>65535?65535:h*2);w=(u16)(w*2>65535?65535:w*2);}} func_0206e970(arg0,(s32)position,h,w);func_020ec8dc((s32)spA0,*position);
 }}}
 func_020ef144(sp60);n=(u8)(n+1);
 } while(n<3);
 func_020ec728(spA0);
}

void fx_sub_f32_reversed(M2C_UNK result, f32 left, M2C_UNK right) {
    M2C_UNK fx_sub(M2C_UNK, s32 *, M2C_UNK);
    s32 leftQ12;
    f32 scaled;

    /* Round the float operand to Q12 and subtract the Q12 value pointed to by
     * right from it, storing the difference through result. The operands are the
     * reverse of fx_sub_f32. NOTE (same execution): the float->Q12 rounding
     * prologue is byte-identical in fx_sub_f32, fx_add_f32_impl, fx_div_f32,
     * fx_mul_f32 and fx_angle_add_deg; only the final Q12 operation differs. */
    if (left > 0.0f) {
        scaled = FX_Q12_ROUND_HALF + left * FX_Q12_SCALE;
    } else {
        scaled = left * FX_Q12_SCALE - FX_Q12_ROUND_HALF;
    }
    leftQ12 = (s32)scaled;
    fx_sub(result, &leftQ12, right);
}

 // NOTE: execution-equivalent to the original: clamps the interpolated fixed-point
 // delta (hi = (sp8<<4)>>16) against t, then follows the same follow-up handlers.
 // The residual object diff is only the -O4,p register choice in that block
 // (target materializes hi into r2 with `mov r2,r0,lsr#16` and has no store-back).
void func_0206e970(s32 a,s32 b,s32 c,s32 d){s32 func_020092a8(void);M2C_UNK fx_mul12_scale_in_place_and_out(M2C_UNK *,s32 *,s32 *);M2C_UNK sim_projectile_add_entity_ref(s32,s32);s32 sim_projectile_ref_list_contains_query(s32,s32);M2C_UNK unit_pos_list_register_pair(s32,s32);M2C_UNK func_0205e7f4(s32,u16);s32*sim_unit_stats_one_field_ptr(s32);s32 func_0208330c(void);s32 func_020833e4(s32,M2C_UNK*,s32,s32);s32 get_entity_at_query_pos_flag1(s32);s32 func_0208727c(s32);M2C_UNK func_020a186c(void);u8*get_queried_team_ref(void);extern M2C_UNK data_0214a138;s32 sp8,sp4;M2C_UNK sp0;s32 p,q,r;u32 w;u16 t,v;s32 n;p=get_entity_at_query_pos_flag1(a+36);r=func_0208727c(b);q=d-c;if(q>0)q=func_020833e4(func_0208330c(),&data_0214a138,555,q);sp8=(c+q)<<12;sp4=*sim_unit_stats_one_field_ptr(r);fx_mul12_scale_in_place_and_out(&sp0,&sp8,&sp4);w=sp8<<4;t=M2C_FIELD(r,u16*,416);sp8=w>>16;if(t<=(w>>16))v=0;else v=t-sp8;if(M2C_FIELD(func_020092a8(),u8*,1)){n=func_0208727c(p+356);if(n&&M2C_FIELD(M2C_FIELD(M2C_FIELD(n,void**,352),void**,8),u8*,92)==0){func_020a186c();if(M2C_FIELD(n,u8*,228)==*get_queried_team_ref())v=0;}}if(M2C_FIELD(func_020092a8(),u8*,13)&&M2C_FIELD(M2C_FIELD(M2C_FIELD(r,void**,352),void**,8),u8*,92)==0){func_020a186c();if(M2C_FIELD(r,u8*,228)==*get_queried_team_ref())v=M2C_FIELD(r,u16*,416);}func_0205e7f4(r,v);unit_pos_list_register_pair(r,p+356);if(sim_projectile_ref_list_contains_query(p,b))return;sim_projectile_add_entity_ref(p,b);}

M2C_UNK sim_move_projectile_base_entity_command_save_state(s32 command) {
    s32 bitstream_write_byte_pair(s32);
    s32 bitstream_write_u8(s8 *);
    s32 bitstream_write_two_u8(s32);
    M2C_UNK entity_command_save_finish(s32);
    s8 mode;

    /* Serialize the move-projectile base command's mode, sub-record pair, queried
     * unit ref and target tile in fail-fast order, then run the no-op finish hook.
     * NOTE (same execution): the other entity-command slot_12 writers and
     * sim_astar_plotter_slot_05 run this same fail-fast writer chain. */
    mode = (s8)M2C_FIELD(command, s32 *, PROJ_BASE_SAVE_MODE);
    if (bitstream_write_u8(&mode) == 0 && bitstream_write_two_u8(command + PROJ_BASE_SAVE_SUB) == 0 && bitstream_write_byte_pair(command + PROJ_BASE_SAVE_QUERY_REF) == 0 && bitstream_write_byte_pair(command + PROJ_BASE_SAVE_TARGET) == 0) {
        entity_command_save_finish(command);
    }
}

M2C_UNK sim_move_projectile_base_entity_command_load_state(s32 command) {
    s32 bitstream_read_byte_pair(s32);
    s32 bitstream_read_u8(u8 *);
    s32 bitstream_read_two_u8(s32);
    M2C_UNK entity_command_load_finish(s32);
    u8 mode;

    /* Restore the move-projectile base command's mode, sub-record pair, queried
     * unit ref and target tile from the save bitstream in fail-fast order, then
     * run the no-op finish hook. NOTE (same execution): this reader chain is shared
     * with sim_astar_plotter_slot_06 and the other entity-command slot_13 loaders. */
    if (bitstream_read_u8(&mode) == 0) {
        M2C_FIELD(command, s32 *, PROJ_BASE_SAVE_MODE) = (s32)mode;
        if (bitstream_read_two_u8(command + PROJ_BASE_SAVE_SUB) == 0 && bitstream_read_byte_pair(command + PROJ_BASE_SAVE_QUERY_REF) == 0 && bitstream_read_byte_pair(command + PROJ_BASE_SAVE_TARGET) == 0) {
            entity_command_load_finish(command);
        }
    }
}

M2C_UNK **sim_move_projectile_direct_vector_entity_command_construct(M2C_UNK **command, M2C_UNK boardPos) {
    M2C_UNK sim_move_projectile_entity_command_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_move_projectile_direct_vector_command_vtable;

    /* Initialize a direct-vector move-projectile command: run the shared projectile
     * base init with the caller's board position, then install the direct-vector
     * slot-handler vtable at +0 and return the command. NOTE (same execution):
     * sim_move_projectile_arc_entity_command_construct is the byte-identical kind-17
     * twin (same base init, vtable store and return, different kind and vtable);
     * change_alliance_command_init and the other *_command_init helpers share the
     * base-init / vtable-install shape. */
    sim_move_projectile_entity_command_base_init(command, PROJ_DIRECT_VECTOR_CMD_KIND, boardPos);
    *command = &g_move_projectile_direct_vector_command_vtable;
    return command;
}

/* Vtable slot 05 of the direct-vector move-projectile entity command: an
 * intentionally empty no-op hook, left as a bare `bx lr` body because this
 * command overrides only the virtuals it needs.
 * SAME EXECUTION (byte-identical): the other empty parameterless entity-command
 * slot_05 no-ops -- sim_move_projectile_arc_,
 * sim_move_projectile_spell_, sim_move_projectile_base_, sim_patrol_ and the
 * idle/die/stop/construct/garrison slot_05 handlers. */
void sim_move_projectile_direct_vector_entity_command_slot_05(void) {
}

void sim_move_projectile_direct_vector_entity_command_slot_08(void *command) {
    s32 sim_create_direct_vector_attack_action(void *, M2C_UNK, void *);
    s32 mode;

    /* Resolve the projectile's target tile, then enqueue a direct-vector attack
     * action of the matching reaction kind: a QUERY target uses kind 0, a STORED
     * target uses kind 1, both aimed from the command sub-record at +28.
     * NOTE (same execution): structurally identical to
     * sim_move_projectile_arc_entity_command_slot_08 -- only the action factory
     * and the reaction-kind numbers differ. */
    sim_move_projectile_base_entity_command_slot_08();
    mode = M2C_FIELD(command, s32 *, PROJ_ARC_CMD_MODE);
    switch (mode) { /* irregular */
    case PROJ_ARC_MODE_QUERY:
        sim_enqueue_action(command, sim_create_direct_vector_attack_action(command, 0, command + 28));
        return;
    case PROJ_ARC_MODE_STORED:
        sim_enqueue_action(command, sim_create_direct_vector_attack_action(command, 1, command + 28));
        return;
    }
}

void sim_move_projectile_direct_vector_entity_command_slot_14(M2C_UNK command, s32 targetTileRef) {
    M2C_UNK sim_projectile_apply_target_value_range(M2C_UNK, s32);

    /* Vtable slot 14 of the direct-vector move-projectile command: forward the command
     * and the caller's target tile pair at targetTileRef + 96 to the shared single-target
     * value-range apply helper. NOTE (same execution): byte-identical to
     * sim_move_projectile_arc_entity_command_slot_14; both tail-call
     * sim_projectile_apply_target_value_range with the same +96 pair offset. */
    sim_projectile_apply_target_value_range(command, targetTileRef + 96);
}

void sim_move_projectile_direct_vector_entity_command_slot_15(void *command) {
    M2C_UNK sim_move_projectile_apply_targeting(void *command);

    /* Vtable slot 15 of the direct-vector move-projectile command: pure tail-call thunk
     * that forwards `command` unchanged to sim_move_projectile_apply_targeting, the
     * shared targeting applier (runs query/stored targeting, emitting actions).
     * NOTE (same execution): byte-identical to sim_move_projectile_arc_entity_command_slot_15
     * (same 3-instruction `ldr r12; bx r12; .word sim_move_projectile_apply_targeting` thunk);
     * calling sim_move_projectile_apply_targeting directly has the same execution. */
    sim_move_projectile_apply_targeting(command);
}

void sim_move_projectile_direct_vector_entity_command_save_state(s32 command) {
    M2C_UNK sim_move_projectile_base_entity_command_save_state(s32);

    /* Entity-command vtable slot 12 (SaveState) for the direct-vector move-projectile
     * command: tail-call the shared move-projectile base serializer, which writes the
     * command's persisted fields (mode, sub-record pair, query ref, target tile) to
     * the save bitstream in fail-fast order and runs the no-op save-finish hook;
     * `command` (`this`) passes through untouched in the argument register.
     * NOTE (same execution): byte-identical 3-instruction tail-call thunk to
     * sim_move_projectile_base_entity_command_save_state; emits the same machine code
     * as sim_move_projectile_arc_entity_command_slot_12 (same vtable slot 12 thunk). */
    sim_move_projectile_base_entity_command_save_state(command);
}

void sim_move_projectile_direct_vector_entity_command_slot_13(s32 command) {
    M2C_UNK sim_move_projectile_base_entity_command_load_state(s32);

    /* Vtable slot 13 (load state) of the direct-vector move-projectile command:
     * forward `command` unchanged to the shared move-projectile base loader,
     * which restores targeting mode, sub-record pair, query ref and target tile
     * from the save bitstream, then runs the no-op finish hook.
     * NOTE (same execution): byte-identical tail-call thunk to
     * sim_move_projectile_arc_entity_command_load_state; calling
     * sim_move_projectile_base_entity_command_load_state directly has the same execution. */
    sim_move_projectile_base_entity_command_load_state(command);
}

s32 sim_move_projectile_direct_vector_entity_command_slot_07(s32 command) {
    M2C_UNK effect_free(s32);

    /* Vtable slot 07 (deleting destructor) of the direct-vector move-projectile
     * command: release the base command (restore its vtable, drop listeners, unlink
     * it from the scan manager and destroy its listener list), then free the
     * command allocation and return the handle. NOTE (same execution): byte-for-byte
     * identical to sim_move_projectile_arc_entity_command_slot_07 and
     * sim_move_projectile_spell_entity_command_slot_07, which run the same
     * base-release + effect_free sequence; slot_06 omits the final effect_free. */
    sim_move_projectile_entity_command_release_base();
    effect_free(command);
    return command;
}

s32 sim_move_projectile_direct_vector_entity_command_slot_06(s32 command) {
    M2C_UNK sim_move_projectile_entity_command_release_base();

    /* Vtable slot 06 (non-deleting destructor) of the direct-vector move-projectile
     * command: run the shared projectile base release (restore the base vtable, drop
     * listeners, unlink from the sim scan manager) and return the command handle
     * unchanged. NOTE (same execution): byte-for-byte identical to
     * sim_move_projectile_spell_entity_command_slot_06 and
     * sim_move_projectile_base_entity_command_slot_06; slot_07 adds effect_free. */
    sim_move_projectile_entity_command_release_base();
    return command;
}

void *sim_move_projectile_spell_entity_command_construct(void *command, Vec2b *targetPair) {
    M2C_UNK sim_move_projectile_entity_command_base_init();
    extern M2C_UNK g_move_projectile_spell_command_vtable;

    /* Build a move-projectile-spell command in caller-owned storage: run the shared
     * projectile base init with kind PROJ_SPELL_CMD_KIND, install the spell slot-handler
     * vtable at +0 and copy the caller's stored target tile to PROJ_SPELL_TARGET_PAIR.
     * NOTE (same execution): this is the kind-19 member of the move-projectile command
     * family; the arc and direct-vector constructors share only the base-init and
     * vtable-install opening, with different kinds, vtables and field layouts. */
    sim_move_projectile_entity_command_base_init(command, PROJ_SPELL_CMD_KIND);
    M2C_FIELD(command, M2C_UNK **, 0) = &g_move_projectile_spell_command_vtable;
    *(Vec2b *)((u8 *)command + PROJ_SPELL_TARGET_PAIR) = *targetPair;
    return command;
}

/* Vtable slot 05 of the move-projectile-spell entity command: an intentionally
 * empty no-op hook, left as a bare `bx lr` body because this command overrides
 * only the virtuals it needs.
 * SAME EXECUTION (byte-identical): the other empty parameterless entity-command
 * slot_05 no-ops -- sim_move_projectile_arc_, sim_move_projectile_direct_vector_,
 * sim_move_projectile_base_, sim_patrol_ and the idle/die/stop/construct/garrison
 * slot_05 handlers. */
void sim_move_projectile_spell_entity_command_slot_05(void) {
}

void sim_move_projectile_spell_entity_command_slot_08(s32 command) {
    s32 sim_create_projectile_spell_move_action(s32, M2C_UNK, s32, s32);
    M2C_UNK sim_enqueue_action(s32, s32);
    M2C_UNK sim_move_projectile_base_entity_command_slot_08();
    /* Resolve the projectile's target (query ref vs stored tile) through the shared
     * base slot_08, then build a projectile-spell move action from this command's
     * stored target pair and sub-record and enqueue it on the command.
     * NOTE (same execution): sim_move_projectile_arc_entity_command_slot_08 and
     * sim_move_projectile_direct_vector_entity_command_slot_08 run the same
     * base-then-enqueue sequence with a different action factory/kind. */
    sim_move_projectile_base_entity_command_slot_08();
    sim_enqueue_action(command, sim_create_projectile_spell_move_action(command, 0, command + PROJ_SPELL_TARGET_PAIR, command + PROJ_BASE_SAVE_SUB));
}

void sim_move_projectile_spell_entity_command_slot_14(s32 command, s32 ref) {
    void **spell_target_pool_find_or_current(s32);
    s32 get_current_query_pair(void);
    s32 same_query_unit(s32, s32);
    s32 targetDiffers;
    void **targetEntity;

    /* Notify the spell command's stored target through its vtable when it resolves
     * to a unit other than the current query pair, passing ref+96. SAME EXECUTION:
     * slot_16 is a byte-identical twin of this function; slot_15 runs the same
     * guard/lookup/notify chain but forwards the current ref instead of ref+96. */
    if (same_query_unit(command + PROJ_SPELL_TARGET_PAIR, get_current_query_pair()) == 0) {
        targetDiffers = 1;
    } else {
        targetDiffers = 0;
    }
    if (targetDiffers == 0) {
        return;
    }
    targetEntity = spell_target_pool_find_or_current(command + PROJ_SPELL_TARGET_PAIR);
    if (targetEntity == NULL) {
        return;
    }
    M2C_FIELD(*targetEntity, M2C_UNK(**)(void **, s32), 24)(targetEntity, ref + 96);
}

#pragma cplusplus on
extern "C" void sim_move_projectile_spell_entity_command_slot_15(s32 command) {
    void **spell_target_pool_find_or_current(s32);
    s32 get_current_query_pair(void);
    s32 same_query_unit(s32, s32);
    s32 get_current_ref(void);
    s32 targetDiffers;
    Struct_0206ed88 *targetEntity;

    /* If the spell command's stored target pair resolves to a unit different from
     * the current query pair, forward the current ref to the resolved target entity
     * through its m6 vtable method. SAME EXECUTION: slot_14 and slot_16 run this same
     * guard/lookup/notify chain (they pass arg1+96 in place of the current ref);
     * get_current_query_pair and get_current_ref are both tail-call aliases of
     * current_query_ref_pair_addr, and same_query_unit is byte-identical to same_unit_ref. */
    if (same_query_unit(command + PROJ_SPELL_TARGET_PAIR, get_current_query_pair()) == 0) {
        targetDiffers = 1;
    } else {
        targetDiffers = 0;
    }
    if (targetDiffers == 0) {
        return;
    }
    targetEntity = (Struct_0206ed88 *)spell_target_pool_find_or_current(command + PROJ_SPELL_TARGET_PAIR);
    if (targetEntity == NULL) {
        return;
    }
    targetEntity->m6(get_current_ref());
}
#pragma cplusplus off
void sim_move_projectile_spell_entity_command_slot_16(s32 command, s32 refSource) {
    s32 targetDiffers;
    void **targetEntity;

    /* If the spell command's stored target pair resolves to a unit different from
     * the current query pair, resolve that target in the shared spell target pool
     * and notify it through its m6 vtable method with the caller's cached ref.
     * NOTE (same execution): slot_14 is byte-identical to this guard/lookup/notify
     * chain, and slot_15 runs the same chain in C++ (passing get_current_ref()
     * instead of refSource+96); get_current_query_pair/same_query_unit are aliases. */
    if (same_query_unit(command + PROJ_SPELL_TARGET_PAIR, get_current_query_pair()) == 0) {
        targetDiffers = 1;
    } else {
        targetDiffers = 0;
    }
    if (targetDiffers == 0) {
        return;
    }
    targetEntity = spell_target_pool_find_or_current(command + PROJ_SPELL_TARGET_PAIR);
    if (targetEntity == NULL) {
        return;
    }
    M2C_FIELD(*targetEntity, M2C_UNK(**)(void **, s32), SPELL_TARGET_NOTIFY_METHOD)(targetEntity, refSource + 96);
}

void sim_move_projectile_spell_entity_command_slot_12(s32 command) {
    s32 bitstream_write_byte_pair(s32);

    /* SaveState (vtable slot 12) for the spell move-projectile command: write the
     * command's stored target pair into the bitstream, then fail fast to the shared
     * base save-state chain if that write succeeded. SAME EXECUTION: the other
     * entity-command slot_12 writers use this same byte-pair-then-delegate guard;
     * the arc and direct-vector projectile twins only delegate to the base saver. */
    if (bitstream_write_byte_pair(command + PROJ_SPELL_TARGET_PAIR) != 0) {
        return;
    }
    sim_move_projectile_base_entity_command_save_state(command);
}

/* Restore the spell move-projectile command's stored target pair from the save
 * bitstream, then, if that read succeeds, load the shared projectile base state.
 * NOTE (same execution): the other entity-command slot_13 loaders run this same
 * read-then-fail-fast chain, and sim_move_projectile_spell_entity_command_slot_12
 * is its save-side twin with the same guard shape. */
void sim_move_projectile_spell_entity_command_slot_13(s32 command) {
    s32 bitstream_read_byte_pair(s32);
    if (bitstream_read_byte_pair(command + PROJ_SPELL_TARGET_PAIR) != 0) {
        return;
    }
    sim_move_projectile_base_entity_command_load_state(command);
}

/* Destroy (vtable slot 07) for the spell move-projectile entity command: run the shared
 * projectile base release (restore the base vtable, drop listeners, unlink from the sim
 * scan manager, destroy the embedded list), then free the command's effect allocation
 * and return the command pointer. SAME EXECUTION: the arc and direct-vector projectile
 * slot_07 handlers run this identical base-release / effect_free / return-self chain, as
 * do sim_idle_mine_entity_command_slot_07 and sim_mark_for_destruction_entity_command_slot_07. */
s32 sim_move_projectile_spell_entity_command_slot_07(s32 command) {
    sim_move_projectile_entity_command_release_base();
    effect_free(command);
    return command;
}

/* Non-deleting destructor (vtable slot 06) for the spell move-projectile entity
 * command: release the move-projectile base (restore the base vtable, drop listeners,
 * unlink from the sim scan manager) without freeing the command block, then return
 * the command pointer. NOTE (same execution): byte-identical to the other slot_06
 * release handlers (sim_move_projectile_direct_vector_entity_command_slot_06,
 * sim_move_projectile_arc_entity_command_slot_06 and
 * sim_move_projectile_base_entity_command_slot_06), which all run this same
 * release-and-return-self chain; the slot_07 destructors add effect_free first. */
s32 sim_move_projectile_spell_entity_command_slot_06(s32 command) {
    sim_move_projectile_entity_command_release_base();
    return command;
}

/* Construct the patrol entity command at `self`: install the patrol vtable, seed
 * the state/waypoint-list vectors and default board positions, copy the caller's
 * source list into the waypoint list, and register the id-54/55 event handlers.
 * SAME EXECUTION: none. sim_combat_hold_position_construct_at_pos and sim_combat_hold_position_construct
 * share only the generic entity_command_base_init prologue, not this field layout. */
void *sim_patrol_entity_command_construct(void *self, M2C_UNK sourceList) {
    M2C_UNK entity_command_base_init(void *, M2C_UNK);
    void sim_patrol_entity_command_register_handlers(void *);
    s32 get_current_ref(void);
    M2C_UNK pair_vec_init(void *, M2C_UNK);
    M2C_UNK array_vector2u8_init(void *, M2C_UNK);
    M2C_UNK array_vector2u8_copy_assign(void *, M2C_UNK);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK *);
    extern M2C_UNK g_patrol_entity_command_vtable;
    extern M2C_UNK empty_action_desc;
    Vec2b *pair;

    entity_command_base_init(self, 20);
    M2C_FIELD(self, M2C_UNK **, 0) = &g_patrol_entity_command_vtable;
    M2C_FIELD(self, s32 *, PATROL_CMD_PICK_HANDLER) = 0;
    M2C_FIELD(self, s32 *, PATROL_CMD_ADVANCE_HANDLER) = 0;
    M2C_FIELD(self, s32 *, PATROL_CMD_STATE) = 6;
    array_vector2u8_init((u8 *)self + PATROL_SAVE_LIST8, 1);
    M2C_FIELD(self, s32 *, PATROL_SAVE_U32_60) = 0;
    pair = (Vec2b *)get_current_ref();
    *(Vec2b *)((u8 *)self + PATROL_CMD_TARGET) = *pair;
    pair = (Vec2b *)get_current_ref();
    *(Vec2b *)((u8 *)self + PATROL_CMD_TARGET_X) = *pair;
    pair_vec_init((u8 *)self + PATROL_SAVE_LIST16, 1);
    M2C_FIELD(self, s16 *, PATROL_SAVE_U16_92) = 0;
    M2C_FIELD(self, s32 *, PATROL_SAVE_U32_96) = 0;
    M2C_FIELD(self, s32 *, PATROL_SAVE_U32_100) = 0;
    M2C_FIELD(self, s32 *, PATROL_SAVE_U32_104) = 0;
    M2C_FIELD(self, s8 *, PATROL_SAVE_U8_108) = 0;
    M2C_FIELD(self, s8 *, PATROL_SAVE_U8_109) = 0;
    M2C_FIELD(self, s32 *, PATROL_SAVE_BYTE112) = 6;
    M2C_FIELD(self, s8 *, PATROL_SAVE_U8_116) = 0;
    M2C_FIELD(self, s8 *, PATROL_SAVE_U8_117) = 0;
    pair = (Vec2b *)get_current_ref();
    *(Vec2b *)((u8 *)self + PATROL_CMD_UNIT_POS) = *pair;
    copy_byte_board_pos((u8 *)self + PATROL_SAVE_SUB_120, &empty_action_desc);
    pair = (Vec2b *)get_current_ref();
    *(Vec2b *)((u8 *)self + PATROL_SAVE_U16_128) = *pair;
    *(s8 *)((u8 *)self + PATROL_SAVE_U8_130) = 0;
    array_vector2u8_copy_assign((u8 *)self + PATROL_SAVE_LIST8, sourceList);
    sim_patrol_entity_command_register_handlers(self);
    return self;
}

M2C_UNK **sim_patrol_entity_command_release_virtual(M2C_UNK **command) {
    M2C_UNK entity_command_base_release(M2C_UNK **);
    void sim_patrol_entity_command_release_ref_handles(void *);
    M2C_UNK array_entity_ref_slot_00(void *);
    M2C_UNK array_vector2u8_slot_00(void *);
    extern M2C_UNK g_patrol_entity_command_vtable;

    /* Non-deleting release destructor (vtable slot +24): restore the patrol
     * vtable, drop the two event-handler ref handles, reset both embedded arrays
     * and run the entity-command base release, leaving the block allocated.
     * NOTE (same execution): identical to the slot_07 destroy teardown minus the
     * final effect_free; sim_team_pool_slot_01 and
     * sim_combat_stand_ground_entity_command_slot_07 use the same release body. */
    *command = &g_patrol_entity_command_vtable;
    sim_patrol_entity_command_release_ref_handles((void *)command);
    array_entity_ref_slot_00((void *)((s8 *)command + PATROL_SAVE_LIST16));
    array_vector2u8_slot_00((void *)((s8 *)command + PATROL_SAVE_LIST8));
    entity_command_base_release(command);
    return command;
}

/* Patrol command's deleting destructor (vtable slot 07): restore the patrol
 * vtable, release its two ref handles and destroy both embedded arrays, run the
 * entity-command base release, then free the command block.  SAME EXECUTION:
 * sim_patrol_entity_command_release_virtual is this teardown without the final
 * effect_free; inventory_collection_slot_01 and
 * sim_combat_stand_ground_entity_command_slot_07 use the same release-then-free
 * skeleton with other vtables and array offsets. */
M2C_UNK **sim_patrol_entity_command_slot_07(M2C_UNK **command) {
    M2C_UNK entity_command_base_release(M2C_UNK **);
    void sim_patrol_entity_command_release_ref_handles(void *);
    M2C_UNK array_entity_ref_slot_00(void *);
    M2C_UNK array_vector2u8_slot_00(void *);
    M2C_UNK effect_free(M2C_UNK **);
    extern M2C_UNK g_patrol_entity_command_vtable;
    *command = &g_patrol_entity_command_vtable;
    sim_patrol_entity_command_release_ref_handles((void *)command);
    array_entity_ref_slot_00((void *)((s8 *)command + PATROL_SAVE_LIST16));
    array_vector2u8_slot_00((void *)((s8 *)command + PATROL_SAVE_LIST8));
    entity_command_base_release(command);
    effect_free(command);
    return command;
}

/* Lazily register the patrol command's two event listeners: menu kind 54 picks a new
 * destination, kind 55 retargets the current one. Each returned handle is stored once
 * in the command at PATROL_CMD_PICK_HANDLER / PATROL_CMD_ADVANCE_HANDLER.
 * SAME EXECUTION: none. The other *_start_timer helpers share this register-once idiom
 * but differ in event kind, callback, owner and registration id. */
void sim_patrol_entity_command_register_handlers(void *cmd) {
    extern M2C_UNK g_patrol_entity_command_event_owner;
    extern M2C_UNK sim_patrol_entity_command_event_dispatch;

    if (M2C_FIELD(cmd, s32 *, PATROL_CMD_PICK_HANDLER) == 0) {
        M2C_FIELD(cmd, s32 *, PATROL_CMD_PICK_HANDLER) = register_event_listener(PATROL_MENU_EVT_PICK_DEST, &sim_patrol_entity_command_event_dispatch, cmd, &g_patrol_entity_command_event_owner, PATROL_PICK_REG_ID);
    }
    if (M2C_FIELD(cmd, s32 *, PATROL_CMD_ADVANCE_HANDLER) != 0) {
        return;
    }
    M2C_FIELD(cmd, s32 *, PATROL_CMD_ADVANCE_HANDLER) = register_event_listener(PATROL_MENU_EVT_RETARGET, &sim_patrol_entity_command_event_dispatch, cmd, &g_patrol_entity_command_event_owner, PATROL_RETARGET_REG_ID);
}

/* Release the patrol command's two registered event-listener handles: the id-54
 * destination-picker at PATROL_CMD_PICK_HANDLER and the id-55 retarget listener at
 * PATROL_CMD_ADVANCE_HANDLER, both installed by
 * sim_patrol_entity_command_register_handlers. A non-null handle is marked for
 * release through the by-value ref_handle_mark_release_value thunk and its slot
 * cleared. NOTE (same execution): sim_team_release_event_listeners and
 * release_two_ref_handles mark/clear analogous handle pairs the same way; no
 * byte-identical whole-function twin exists. */
void sim_patrol_entity_command_release_ref_handles(void *command) {
    M2C_UNK ref_handle_mark_release_value();
    if (M2C_FIELD(command, s32 *, PATROL_CMD_PICK_HANDLER) != 0) {
        ref_handle_mark_release_value();
        M2C_FIELD(command, s32 *, PATROL_CMD_PICK_HANDLER) = 0;
    }
    if (M2C_FIELD(command, s32 *, PATROL_CMD_ADVANCE_HANDLER) == 0) {
        return;
    }
    ref_handle_mark_release_value();
    M2C_FIELD(command, s32 *, PATROL_CMD_ADVANCE_HANDLER) = 0;
}

void sim_patrol_entity_command_event_dispatch(M2C_UNK command, void *event) {
    void sim_patrol_entity_command_pick_destination(M2C_UNK, void *);
    void sim_patrol_entity_command_retarget(M2C_UNK, void *);
    s32 eventKind;

    /* Route a patrol command's menu event by its kind at MENU_EVT_KIND_OFFSET (+12):
     * kind 54 picks a new destination, kind 55 retargets the current one, and both
     * receive the event's +24 move ref. NOTE (same execution): sim_team_event_dispatch,
     * field_scene_menu_dispatch and game_rule_manager_event_dispatch switch on the
     * same event-kind field with the same shape, but their case sets and handlers differ. */
    eventKind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (eventKind) { /* irregular */
    case PATROL_MENU_EVT_PICK_DEST:
        sim_patrol_entity_command_pick_destination(command, event + PATROL_EVT_PAYLOAD);
        return;
    case PATROL_MENU_EVT_RETARGET:
        sim_patrol_entity_command_retarget(command, event + PATROL_EVT_PAYLOAD);
        return;
    }
}

#pragma optimize_for_size off
/* Patrol-command callback (id 54): collects reachable candidate tiles into a
 * near/far pair of stacks, takes the first tile from the near stack (else the
 * far stack) and commits it as the entity's next destination, unless the move
 * already targets the unit's current tile. No other function has the same
 * execution; the id-55 handler sim_patrol_entity_command_retarget uses a different control flow. */
void sim_patrol_entity_command_pick_destination(M2C_UNK cmd, void *movePos) {
    s32 can_actor_attack_ref(s32, void *, s32);
    s32 sim_command_mark_action_triggered(void *, s32, s32);
    void sim_patrol_command_set_query_ref(void *, void *);
    s32 get_selected_unit(s32);
    s32 get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    s32 pos_list_contains(s32, s32);
    void pos_list_init(void *, s32);
    void stack_array_entity_ref_slot_00(void *);
    s32 pos_list_count(void *);
    u8 *pos_list_get_ref(void *, s32);
    void pos_list_push(void *, s32);
    s32 matches;
    u8 work[132];
    u8 *tiles;
    s32 unit;
    s32 idx;
    s32 posOff;
    s32 chosen;
    s32 canChoose;
    s32 state;
    u8 *src;

    unit = get_selected_unit((s32)((u8 *)cmd + PATROL_CMD_UNIT_POS));
    if (unit == 0) {
        return;
    }
    if (same_unit_ref(movePos, (u8 *)cmd + PATROL_CMD_UNIT_POS) == 0) {
        matches = 1;
    } else {
        matches = 0;
    }
    if (matches) {
        return;
    }
    if (*(s32 *)((u8 *)cmd + PATROL_CMD_STATE) == 2) {
        return;
    }
    pos_list_init(work + 68, 1);
    pos_list_init(work + 4, 1);
    idx = 0;
    if (*(s32 *)((u8 *)cmd + PATROL_CMD_TILE_COUNT) > 0) {
        posOff = 0;
        do {
            tiles = *(u8 **)((u8 *)cmd + PATROL_CMD_TILES);
            if (get_selected_unit((s32)(tiles + posOff)) != 0) {
                if (can_actor_attack_ref(unit, tiles + posOff, 255) != 0) {
                    if (pos_list_contains(unit + UNIT_POS_LIST, (s32)(tiles + posOff)) != 0) {
                        pos_list_push(work + 4, (s32)(tiles + posOff));
                    } else {
                        pos_list_push(work + 68, (s32)(tiles + posOff));
                    }
                }
            }
            idx += 1;
            posOff += 2;
        } while (idx < *(s32 *)((u8 *)cmd + PATROL_CMD_TILE_COUNT));
    }
    state = *(s32 *)((u8 *)cmd + PATROL_CMD_STATE);
    canChoose = ((state == 0) || (state == 1));
    chosen = 0;
    src = (u8 *)get_current_ref();
    *(struct Func0206ecc8_Pair *)work = *(struct Func0206ecc8_Pair *)src;
    if (pos_list_count(work + 4) > 0) {
        src = pos_list_get_ref(work + 4, chosen);
        work[0] = src[0];
        chosen = 1;
        work[1] = src[1];
    } else if (pos_list_count(work + 68) > 0) {
        src = pos_list_get_ref(work + 68, chosen);
        work[0] = src[0];
        chosen = 1;
        work[1] = src[1];
    }
    if (*(s32 *)((u8 *)cmd + PATROL_CMD_STATE) == 3) {
        src = (u8 *)get_current_ref();
        matches = (same_unit_ref(work, src) == 0);
        if (matches) {
            sim_patrol_command_set_query_ref(cmd, work);
            *(s32 *)((u8 *)cmd + PATROL_CMD_STATE) = 2;
            stack_array_entity_ref_slot_00(work + 4);
            stack_array_entity_ref_slot_00(work + 68);
            return;
        }
    }
    if ((canChoose != 0) && (chosen != 0)) {
        sim_patrol_command_set_query_ref(cmd, work);
        if (sim_command_mark_action_triggered(cmd, 8, 2) != 0) {
            stack_array_entity_ref_slot_00(work + 4);
            stack_array_entity_ref_slot_00(work + 68);
            return;
        }
        *(s32 *)((u8 *)cmd + PATROL_CMD_STATE) = 2;
        stack_array_entity_ref_slot_00(work + 4);
        stack_array_entity_ref_slot_00(work + 68);
        return;
    }
    stack_array_entity_ref_slot_00(work + 4);
    stack_array_entity_ref_slot_00(work + 68);
}
/* id-55 patrol-command handler: refresh the stored ref from the current ref when
 * the move ref still names the unit or its stored ref. Only in RETARGET state, if
 * the move ref matches the unit or target ref and both resolve to units the actor
 * can attack, mark the matching action entries as triggered; when that fails,
 * commit the command. Note: same execution as sim_combat_hold_position_process_timer
 * in main_02062788.c (same ref-refresh / range-test / trigger sequence on the
 * combat-hold component's offsets); unlike the id-54 pick-destination handler
 * this uses a different control flow (it never builds a candidate-tile list). */
void sim_patrol_entity_command_retarget(M2C_UNK cmd, void *moveRef) {
    s32 can_actor_attack_ref(s32, void *, s32);
    s32 sim_command_mark_action_triggered(void *, s32, s32);
    s32 get_selected_unit(s32);
    s32 get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    s32 unit;
    s32 unitRefMatches;
    s32 targetRefMatches;
    u8 *currentRef;

    unit = get_selected_unit((s32)((u8 *)cmd + PATROL_CMD_UNIT_POS));
    if (unit == 0) {
        return;
    }
    if (same_unit_ref(moveRef, (u8 *)cmd + PATROL_CMD_STORED_REF) != 0 || same_unit_ref(moveRef, (u8 *)cmd + PATROL_CMD_UNIT_POS) != 0) {
        get_selected_unit((s32)((u8 *)cmd + PATROL_CMD_STORED_REF));
        currentRef = (u8 *)get_current_ref();
        *((u8 *)cmd + PATROL_CMD_STORED_REF) = currentRef[0];
        *((u8 *)cmd + PATROL_CMD_STORED_REF + 1) = *(currentRef + 1);
    }
    if (*(s32 *)((u8 *)cmd + PATROL_CMD_STATE) == PATROL_CMD_STATE_COMMITTED) {
        return;
    }
    if (*(s32 *)((u8 *)cmd + PATROL_CMD_STATE) != PATROL_CMD_STATE_RETARGET) {
        return;
    }
    unitRefMatches = same_unit_ref((u8 *)cmd + PATROL_CMD_UNIT_POS, moveRef);
    targetRefMatches = same_unit_ref((u8 *)cmd + PATROL_CMD_TARGET, moveRef);
    if ((unitRefMatches == 0) && (targetRefMatches == 0)) {
        return;
    }
    if (get_selected_unit((s32)((u8 *)cmd + PATROL_CMD_UNIT_POS)) == 0) {
        return;
    }
    if (get_selected_unit((s32)((u8 *)cmd + PATROL_CMD_TARGET)) == 0) {
        return;
    }
    if (can_actor_attack_ref(unit, (u8 *)cmd + PATROL_CMD_TARGET, 255) == 0) {
        return;
    }
    if (sim_command_mark_action_triggered(cmd, 8, 2) == 0) {
        *(s32 *)((u8 *)cmd + PATROL_CMD_STATE) = PATROL_CMD_STATE_COMMITTED;
    }
}

s32 sim_patrol_entity_command_slot_03(void *self) {
    s32 state;
    s32 isActive;

    /* Vtable slot 03: report whether the patrol command is still active, i.e. its
     * state at PATROL_CMD_STATE is RETARGET (1) or COMMITTED (2); 0 in any other
     * state. SAME EXECUTION: sim_combat_hold_position_is_attacking and
     * sim_retire_entity_command_slot_11 run the same state-in-two-values predicate
     * with different state offsets and state constants. */
    state = M2C_FIELD(self, s32 *, PATROL_CMD_STATE);
    isActive = 1;
    if ((state != PATROL_CMD_STATE_COMMITTED) && (state != PATROL_CMD_STATE_RETARGET)) {
        isActive = 0;
    }
    return isActive;
}

/* Vtable slot 05 of the patrol entity command: an intentionally empty no-op
 * hook, left as a bare `bx lr` body because this command overrides only the
 * virtuals it needs.
 * SAME EXECUTION (byte-identical): the other empty parameterless entity-command
 * slot_05 no-ops -- sim_move_projectile_direct_vector_,
 * sim_move_projectile_arc_, sim_move_projectile_spell_,
 * sim_move_projectile_base_ and the idle/die/stop/construct/garrison slot_05
 * handlers. */
void sim_patrol_entity_command_slot_05(void) {
}

/* Patrol command slot 08: accept the command (state 0) only when the entity's cursor
 * ref resolves to a selected unit, its unit category is not build-capable (7..19), and
 * it has a target; otherwise abort with state 4.  On success it also stores the nearest
 * patrol waypoint index.  NOTE (same execution): the selected-unit/cursor/category/target
 * prefix is the SAME as sim_combat_move_entity_command_slot_08, and the 7..19 category
 * switch is shared with shop_menu_begin_attack_selection and
 * sim_move_engineer_entity_command_slot_08 (the tails and outcome offsets differ). */
void sim_patrol_entity_command_slot_08(void *command, void *entity) {
    s32 entity_info_has_no_target(void *);
    s32 entity_info_has_target(void *);
    s32 func_0206fc68(void *, void *);
    s32 selected_unit_exists_at(void *, void *);
    u8 *cmd = (u8 *)command;
    u8 *unit = (u8 *)entity;
    s32 buildCapable;

    if (selected_unit_exists_at(command, unit + SIM_ENT_CURSOR_PAIR) == 0) {
        *(s32 *)(cmd + PATROL_CMD_STATE) = 4;
        return;
    }
    cmd[PATROL_CMD_UNIT_POS] = unit[SIM_ENT_CURSOR_PAIR];
    cmd[PATROL_CMD_UNIT_POS + 1] = unit[SIM_ENT_CURSOR_PAIR + 1];
    switch (*(u8 *)(*(u8 **)(*(u8 **)(unit + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL) + SIM_ENT_UNIT_CATEGORY)) {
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
        buildCapable = 1;
        break;
    default:
        buildCapable = 0;
        break;
    }
    if (buildCapable != 0) {
        *(s32 *)(cmd + PATROL_CMD_STATE) = 4;
        return;
    }
    if (entity_info_has_no_target(entity) == 0) {
        if (entity_info_has_target(entity) == 0) {
            *(s32 *)(cmd + PATROL_CMD_STATE) = 4;
            return;
        }
    }
    *(s32 *)(cmd + PATROL_CMD_WAYPOINT_INDEX) = func_0206fc68(command, entity);
    *(s32 *)(cmd + PATROL_CMD_STATE) = 0;
}
