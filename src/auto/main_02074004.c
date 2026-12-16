/* 36 functions from 0x02074004 to 0x02074FE8 (main), found by ds-decomp. */
#include "common.h"

#include "entity_command_vtbl.h"

#pragma cplusplus on
struct TargetObj_02074714 {
    virtual void m0();
    virtual void m1();
};
struct OwnerObj_02074714 {
    char pad[12];
    TargetObj_02074714 *target;
};
struct BaseClass_02074aa0 {
    virtual ~BaseClass_02074aa0();
};
extern "C" {
void sim_scan_manager_remove_entity_commands(void *arg0, s32 arg1);
void sim_teleport_entity_command_slot_09(void *arg0, void *arg1);
void sim_entity_apply_board_pos(void *, void *, s32);
void sim_entity_command_prune_entity_listeners(void *, void *);
s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
void *sim_teleport_entity_command_init(void *arg0, s32 arg1, void *arg2, s8 arg3, s32 arg4, u8 arg5, s32 arg6, u8 *arg7, u8 arg8, s32 arg9);
void *sim_scan_query_command_init(void *, s32, s8, s32, u8, s32, s32);
s32 sim_command_register(void *, void *);
extern M2C_UNK g_sim_scan_alloc_tag;
}
#pragma cplusplus off

/* Initialize an effect-127 teleport-entity command in the caller's 52-byte buffer:
 * install the scan-slot vtable, record the target unit and its board positions, the
 * destination tile, unit category and countdown, and clear the placement result.
 * NOTE (same execution): no byte-identical twin in this build; the destination search
 * is shared with the other occ_grid_location_matcher_20718 callers and the
 * placement/effect tail with the stop/move command inits. */
void *sim_teleport_entity_command_init(void *command, s32 unit, void *query_ref, s8 arg_46,
                                       s32 board_pos, u8 category, s32 arg_20, u8 *target_pos,
                                       u8 arg_40, s32 unit_ref) {
    void *get_current_ref();
    void copy_byte_board_pos(void *, void *);
    extern M2C_UNK g_teleport_cmd_vtable;
    Vec2b *pair;

    M2C_FIELD(command, M2C_UNK **, TELEPORT_CMD_VTABLE) = &g_teleport_cmd_vtable;
    M2C_FIELD(command, s32 *, TELEPORT_CMD_UNIT_REF) = unit_ref;
    M2C_FIELD(command, s32 *, TELEPORT_CMD_INFO) = 0;
    M2C_FIELD(command, s32 *, TELEPORT_CMD_UNIT) = unit;
    M2C_FIELD(command, s32 *, TELEPORT_CMD_RANGE) = 6;
    M2C_FIELD(command, s32 *, TELEPORT_CMD_ARG_20) = arg_20;
    pair = get_current_ref();
    *(Vec2b *)((u8 *)command + TELEPORT_CMD_CUR_REF) = *pair;
    *(Vec2b *)((u8 *)command + TELEPORT_CMD_QUERY_REF) = *(Vec2b *)query_ref;
    copy_byte_board_pos((u8 *)command + TELEPORT_CMD_UNIT_POS, (void *)board_pos);
    M2C_FIELD(command, u8 *, TELEPORT_CMD_TARGET_POS) = *target_pos;
    M2C_FIELD(command, s8 *, TELEPORT_CMD_TARGET_Y) = 0;
    M2C_FIELD(command, s8 *, TELEPORT_CMD_ACTIVE) = 1;
    M2C_FIELD(command, s8 *, TELEPORT_CMD_FLAG_39) = 0;
    M2C_FIELD(command, u8 *, TELEPORT_CMD_ARG_40) = arg_40;
    M2C_FIELD(command, s8 *, TELEPORT_CMD_FLAG_41) = 0;
    M2C_FIELD(command, u8 *, TELEPORT_CMD_CATEGORY) = category;
    M2C_FIELD(command, u8 *, TELEPORT_CMD_CATEGORY_2) = category;
    M2C_FIELD(command, s16 *, TELEPORT_CMD_RESULT) = 0;
    M2C_FIELD(command, s8 *, TELEPORT_CMD_ARG_46) = arg_46;
    M2C_FIELD(command, s8 *, TELEPORT_CMD_FLAG_47) = 0;
    M2C_FIELD(command, s32 *, TELEPORT_CMD_TIMER) = 3;
    return command;
}

/* Initializes the 52-byte sim scan-query command (effect 179): installs the scan
 * vtable, caches the current reference pair twice, copies the source board position
 * and query parameter, then marks the command active with its result pending.
 * NOTE (same execution): func_02074004 builds the same layout with different
 * constants and query source. */
void *sim_scan_query_command_init(void *self, s32 source, s8 mode, s32 boardPos, u8 scanParam, s32 range, s32 listId) {
    struct Pair {
        u8 a;
        u8 b;
    };
    void *get_current_ref();
    u8 *get_query_param_pair();
    void copy_byte_board_pos(void *, void *);
    extern M2C_UNK data_0214a4cc;
    struct Pair *refPair;

    M2C_FIELD(self, M2C_UNK **, SIM_SCAN_CMD_VTABLE) = &g_sim_scan_command_vtable;
    M2C_FIELD(self, s32 *, SIM_SCAN_CMD_HANDLE) = 0;
    M2C_FIELD(self, s32 *, SIM_SCAN_CMD_LIST) = listId;
    M2C_FIELD(self, s32 *, SIM_SCAN_CMD_SOURCE) = source;
    M2C_FIELD(self, s32 *, SIM_SCAN_CMD_RANGE) = range;
    M2C_FIELD(self, s32 *, SIM_SCAN_CMD_KIND) = 20;
    refPair = get_current_ref();
    *(struct Pair *)((u8 *)self + SIM_SCAN_CMD_REF_A) = *refPair;
    refPair = get_current_ref();
    *(struct Pair *)((u8 *)self + SIM_SCAN_CMD_REF_B) = *refPair;
    copy_byte_board_pos((u8 *)self + SIM_SCAN_CMD_POS, (void *)boardPos);
    M2C_FIELD(self, u8 *, SIM_SCAN_CMD_QUERY) = (u8)*get_query_param_pair();
    M2C_FIELD(self, s8 *, SIM_SCAN_CMD_RESOLVED) = 0;
    M2C_FIELD(self, s8 *, SIM_SCAN_CMD_FILTER) = 1;
    M2C_FIELD(self, s8 *, SIM_SCAN_CMD_ACTIVE) = 1;
    M2C_FIELD(self, s8 *, 40) = 0;
    M2C_FIELD(self, s8 *, 41) = 0;
    M2C_FIELD(self, u8 *, SIM_SCAN_CMD_PARAM_A) = scanParam;
    M2C_FIELD(self, u8 *, SIM_SCAN_CMD_PARAM_B) = scanParam;
    M2C_FIELD(self, s16 *, 44) = 0;
    M2C_FIELD(self, s8 *, 46) = mode;
    M2C_FIELD(self, s8 *, 47) = 0;
    M2C_FIELD(self, s32 *, SIM_SCAN_CMD_RESULT) = 3;
    return self;
}

/* Vtable slot 00 (non-deleting destructor) of the sim scan-query command: the
 * command owns no resources that this hook must release, so it does nothing and
 * returns. SAME EXECUTION: byte-identical to every empty non-deleting destructor
 * slot in this build; sim_scan_command_destroy is its deleting twin at slot 01. */
void sim_scan_command_slot_00(void) {
}

/* Deleting destructor at the sim scan command's vtable slot 1: frees the command
 * with effect_free and returns the command pointer unchanged.
 * NOTE (same execution): byte-identical to the other slot_01 destroy thunks
 * (unit_container_effect_delete, movie_vram_transfer_slot_01,
 * flash_effect_destroy, monkey_swarm_animation_destroy); sim_scan_command_slot_00 is
 * the empty non-deleting twin. */
s32 sim_scan_command_destroy(s32 command) {
    M2C_UNK effect_free();
    effect_free();
    return command;
}

/* Resolves a pending scan-query command when nothing sits at its query position:
 * searches the command's entity list (or the nearest matching ground tile) and
 * records result 1 if a target is found, 2 if none is, then advances the command.
 * NOTE (same execution): sim_scan_command_resolve_entity shares the same
 * result-setting/advance skeleton for the case where an entity was found; the
 * two resolvers are not byte-identical. */
void sim_scan_command_resolve_no_entity(void *command) {
    M2C_UNK func_02074714(void *);
    s32 collect_positions_of_tile_type_near_pos(s32, s32, void *, u8);
    s32 occ_grid_nearest_ground_type_matcher(void *, s32, u8, M2C_UNK *);
    extern M2C_UNK g_default_pos_pair;
    s32 list_id;

    if (M2C_FIELD(command, u8 *, SIM_SCAN_CMD_ACTIVE) != 0) {
        M2C_FIELD(command, s32 *, SIM_SCAN_CMD_RESULT) = 0;
        list_id = M2C_FIELD(command, s32 *, SIM_SCAN_CMD_LIST);
        if (list_id != 0) {
            if (collect_positions_of_tile_type_near_pos(list_id, M2C_FIELD(command, s32 *, SIM_SCAN_CMD_RANGE),
                             command + SIM_SCAN_CMD_POS,
                             M2C_FIELD(command, u8 *, SIM_SCAN_CMD_PARAM_B)) == 0) {
                M2C_FIELD(command, s32 *, SIM_SCAN_CMD_RESULT) = SIM_SCAN_CMD_RESULT_NONE;
            } else {
                M2C_FIELD(command, s8 *, SIM_SCAN_CMD_RESOLVED) = 1;
                M2C_FIELD(command, s32 *, SIM_SCAN_CMD_RESULT) = SIM_SCAN_CMD_RESULT_FOUND;
            }
        } else if (occ_grid_nearest_ground_type_matcher(command + SIM_SCAN_CMD_POS,
                                                        M2C_FIELD(command, s32 *, SIM_SCAN_CMD_RANGE),
                                                        M2C_FIELD(command, u8 *, SIM_SCAN_CMD_PARAM_B),
                                                        &g_default_pos_pair) != 0) {
            M2C_FIELD(command, s8 *, SIM_SCAN_CMD_RESOLVED) = 1;
            M2C_FIELD(command, s32 *, SIM_SCAN_CMD_RESULT) = SIM_SCAN_CMD_RESULT_FOUND;
        } else if (M2C_FIELD(command, u8 *, SIM_SCAN_CMD_PARAM_A) == M2C_FIELD(command, u8 *, SIM_SCAN_CMD_PARAM_B)) {
            M2C_FIELD(command, s32 *, SIM_SCAN_CMD_RESULT) = SIM_SCAN_CMD_RESULT_NONE;
        }
        M2C_FIELD(command, s8 *, SIM_SCAN_CMD_FILTER) = 0;
    }
    func_02074714(command);
}

#pragma scheduling off
/* Same execution as the original (99.0%, score 260): identical control flow, calls,
 * values, register homes and stack layout. The only diff is a three-instruction
 * MWCC scheduling artifact (special=0 store / candidate+4 load / i=0 init order),
 * which needs a compiler-flag change (-O4 vs -O4,p), not different C. */
void sim_scan_command_resolve_entity(void *obj, void *owner) {
 void func_020f2ba0(void *), func_020f2bd4(void *,void *), entity_ref_list_reset_count(), func_020ef118(), collect_positions_in_radius(), func_020ef144(), func_020ec8dc();
 s32 func_0205b814(), func_020746c8(), collect_positions_of_tile_type_near_pos(s32,s32,void *,u8), func_0207ff10(void *,s32,u8,M2C_UNK *), func_02074714(void *), func_020ef1d0(), func_02085d58(), func_0207f10c();
 void *func_0205be04(), *func_020875c8(), *func_020ef1e0(), *get_selected_unit();
 u8 *func_02087634();
 extern void *data_02152034; extern s32 data_02155224; extern u8 data_0214ad09; extern M2C_UNK data_02149308;
 u32 list[16]; u32 a[2],b[2],c[2],d[2],e[2],f[2],g[2],h[2],j[2],k[2],l[2],m[2],n[2],o[2];
 struct Pair {u8 x,y;}; void func_020ec8dc(s32, struct Pair); s32 result=0, inside; u32 v; volatile s32 found, special; void *candidate, *pair;
 func_020f2ba0(a); func_020f2ba0(b);
 ((u8 *)a)[4]=((u8 *)data_02152034)[340];((u8 *)a)[5]=((u8 *)data_02152034)[341];
 ((u8 *)b)[4]=((u8 *)data_02152034)[348];((u8 *)b)[5]=((u8 *)data_02152034)[349];
 if(func_0205b814(owner)) {M2C_FIELD(obj,s32 *,48)=2;goto tail;}
 func_020f2bd4(c,a);func_020f2bd4(d,b);func_020f2bd4(e,func_0205be04(owner,0));inside=func_020746c8(obj,c,d,e);
 if(M2C_FIELD(obj,u8 *,39)) {
 M2C_FIELD(obj,s32 *,48)=0;
 if(M2C_FIELD(obj,s32 *,8)) {
 if(!collect_positions_of_tile_type_near_pos(M2C_FIELD(obj,s32 *,8),M2C_FIELD(obj,s32 *,16),(u8 *)obj+28,M2C_FIELD(obj,u8 *,43))) M2C_FIELD(obj,s32 *,48)=2;
 else {M2C_FIELD(obj,u8 *,37)=1;M2C_FIELD(obj,s32 *,48)=1;}
 } else if(func_0207ff10((u8 *)obj+28,M2C_FIELD(obj,s32 *,16),M2C_FIELD(obj,u8 *,43),&data_02149308)) {
 if(inside) {func_020f2bd4(f,a);func_020f2bd4(g,b);func_020f2bd4(h,(u8 *)obj+28);result=func_020746c8(obj,f,g,h);}
 if(inside && !result) M2C_FIELD(obj,s32 *,48)=2; else {M2C_FIELD(obj,u8 *,37)=1;M2C_FIELD(obj,s32 *,48)=1;}
 } else if(M2C_FIELD(obj,u8 *,42)==M2C_FIELD(obj,u8 *,43)) M2C_FIELD(obj,s32 *,48)=2;
 M2C_FIELD(obj,u8 *,38)=0; goto tail;
 }
 if(M2C_FIELD(obj,u8 *,40)) { void *filter; s32 i;
 if(M2C_FIELD(obj,s32 *,4)) entity_ref_list_reset_count(M2C_FIELD(obj,s32 *,4));
 func_020ef118(list,1);*(u8 *)&v=data_0214ad09; candidate=(void *)data_02155224; pair=func_02087634(); collect_positions_in_radius(candidate,list,(u8 *)obj+28,M2C_FIELD(obj,u8 *,43),&v,pair);
 filter=0;if(M2C_FIELD(obj,u8 *,36)!=*(u8 *)func_02087634()) filter=func_020875c8((u8 *)obj+36);
 candidate=M2C_FIELD(owner,void **,224); special=0; candidate=*(volatile void **)((s8 *)candidate+4);
 if(M2C_FIELD(candidate,u8 *,24)) {if(M2C_FIELD(candidate,u8 *,26)) special=1;}
 for(i=0, found=0;i<func_020ef1d0(list);i++) {
 pair=func_020ef1e0(list,i);candidate=get_selected_unit(pair);
 if(!candidate) continue;
 if(M2C_FIELD(obj,u8 *,36)!=*(u8 *)func_02087634() && (!filter || func_02085d58(filter,(u8 *)candidate+228))) continue;
 if(M2C_FIELD(M2C_FIELD(M2C_FIELD(candidate,void **,352),void **,8),u8 *,92)==17 && !special) continue;
 if(inside) {func_020f2bd4(j,a);func_020f2bd4(k,b);func_020f2bd4(l,func_0205be04(candidate,0));result=func_020746c8(obj,j,k,l);}
 if(M2C_FIELD(obj,s32 *,4) && (!inside || result)) {func_020ec8dc(M2C_FIELD(obj,s32 *,4),*(struct Pair *)pair);} found=1;
 }
 if(found) {M2C_FIELD(obj,u8 *,37)=1;M2C_FIELD(obj,s32 *,48)=1;} else M2C_FIELD(obj,s32 *,48)=2;
 func_020ef144(list);
 } else {
 if(func_0207f10c((void *)data_02155224,(u8 *)obj+24,(u8 *)obj+28,M2C_FIELD(obj,u8 *,43),(u8 *)obj+36,M2C_FIELD(obj,s32 *,20))) {
 if(inside) {func_020f2bd4(m,a);func_020f2bd4(n,b);func_020f2bd4(o,(u8 *)obj+28);result=func_020746c8(obj,m,n,o);}
 if(!inside || result) {M2C_FIELD(obj,u8 *,37)=1;M2C_FIELD(obj,s32 *,48)=1;} else M2C_FIELD(obj,s32 *,48)=2;
 } else if(M2C_FIELD(obj,u8 *,42)==M2C_FIELD(obj,u8 *,43)) M2C_FIELD(obj,s32 *,48)=2;
 }
 M2C_FIELD(obj,u8 *,38)=0;
 tail: func_02074714(obj);
}
#pragma scheduling reset
s32 func_020746c8(void *self, void *minCorner, void *maxCorner, void *pos) {
    u8 x;
    u8 y;

    /* Return 1 when the tagged board position pos lies inside the inclusive
     * [minCorner, maxCorner] tile rectangle, 0 otherwise. NOTE (same execution):
     * func_020f1390 runs the identical check with corners read from a stored rect. */
    x = *(u8 *)((u8 *)pos + BOARD_POS_X);
    if (x < *(u8 *)((u8 *)minCorner + BOARD_POS_X)) {
        return 0;
    }
    y = *(u8 *)((u8 *)pos + BOARD_POS_Y);
    if (y < *(u8 *)((u8 *)minCorner + BOARD_POS_Y)) {
        return 0;
    }
    if (x > *(u8 *)((u8 *)maxCorner + BOARD_POS_X)) {
        return 0;
    }
    if (y <= *(u8 *)((u8 *)maxCorner + BOARD_POS_Y)) {
        return 1;
    }
    return 0;
}

#pragma cplusplus on
/* Virtual dispatch thunk: call slot 1 (m1) of the object held at owner+12, passing
 * that object first and the owner second. Used as the common tail of the sim
 * scan/command resolvers to notify the owning object. NOTE (same execution):
 * sim_action_advance (main_0204FE4C.c) and display_object_release_resource
 * (main_0204CEB8.c) share this load-object / call-vtable-slot shape with different
 * offsets, slots and argument counts. */
M2C_UNK func_02074714(void *owner) {
    void **target;

    target = M2C_FIELD(owner, void ***, 12);
    return M2C_FIELD(*target, M2C_UNK(**)(void *, void *), 4)(target, owner);
}
#pragma cplusplus off
/* Allocate and initialise the sim scan manager singleton: take a 40-byte effect
 * block with the scan-manager file tag, run its init hook (vtable + command FIFO),
 * and store the result in g_sim_scan_manager (NULL when allocation failed).
 * SAME EXECUTION: magic_influence_pool_create, spell_target_pool_create,
 * field_manager_create and func_02086be8 use the same alloc / conditional-init /
 * store shape with other block sizes, effect kinds and manager globals. */
void sim_scan_manager_create(void) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *sim_scan_manager_init(void *);
    extern M2C_UNK g_sim_scan_alloc_tag;
    extern s32 g_sim_scan_manager;
    void *manager;

    manager = (void *)effect_alloc(SIM_SCAN_MGR_ALLOC_SIZE, &g_sim_scan_alloc_tag, SIM_SCAN_MGR_ALLOC_ID);
    if (manager != NULL) {
        manager = sim_scan_manager_init(manager);
    }
    g_sim_scan_manager = (s32)manager;
}

void sim_scan_manager_destroy(void) {
    extern s32 g_sim_scan_manager;

    /* Destroy the sim scan manager singleton: if it exists, call its vtable slot-1
     * destroy entry (which drains the pending command FIFO and frees the block),
     * then clear the global pointer.
     * SAME EXECUTION: entity_manager_destroy, sim_continent_manager_destroy,
     * func_0207ce00, func_0207b4b8, func_02075ed0, func_020755f0 and sim_active_simulation_destroy
     * run the same null-guard / vtable-slot-1 call / clear-global stream on other
     * singleton globals; no byte-identical whole-function twin (the global differs). */
    if (g_sim_scan_manager != 0) {
        ((void (*)(s32))(*(s32 **)g_sim_scan_manager)[1])(g_sim_scan_manager);
    }
    g_sim_scan_manager = 0;
}

void *sim_scan_manager_init(void *manager) {
    void *gfx_list_init(void *, void *, s32, s32);
    extern M2C_UNK g_sim_scan_manager_vtable;
    extern M2C_UNK g_sim_scan_alloc_tag;

    /* Set up a freshly allocated sim scan manager: install its vtable at +0 and
     * initialise the pending-command FIFO at SIM_SCAN_MGR_COMMANDS with the scan
     * file tag. SAME EXECUTION: area_of_influence_manager_init,
     * spell_source_tracker_init and inventory_collection_init install a manager
     * vtable and initialise an embedded list the same way, but with different
     * vtables and allocator tags, so no byte-identical whole-function twin. */
    *(void **)manager = &g_sim_scan_manager_vtable;
    gfx_list_init((u8 *)manager + SIM_SCAN_MGR_COMMANDS, &g_sim_scan_alloc_tag, SIM_SCAN_MGR_ALLOC_LINE, SIM_SCAN_MGR_LIST_CAN_FREE);
    return manager;
}

void *sim_scan_manager_slot_00(void *manager) {
    void ptr_array_slot_00(void *);
    void *array_s32_erase_at(void *, s32);
    extern M2C_UNK g_sim_scan_manager_vtable;
    void *command;
    void (**commandVtable)(void *);

    /* Vtable slot 0 of the sim scan manager (its release entry): reinstall the
     * manager vtable, virtually destroy and remove every queued scan command from
     * the +4 FIFO (count at +12) and clear the array, but keep the manager itself.
     * SAME EXECUTION: sim_scan_manager_slot_01 is this teardown plus a final
     * effect_free, and the effect destructor slots share the drain/destroy
     * skeleton but walk a child d-list instead of this command FIFO. */
    *(void **)manager = &g_sim_scan_manager_vtable;
    if (*(s32 *)((u8 *)manager + SIM_SCAN_MGR_COUNT) > 0) {
        do {
            command = array_s32_erase_at((u8 *)manager + SIM_SCAN_MGR_COMMANDS, 0);
            if (command != NULL) {
                commandVtable = *(void (***)(void *))command;
                commandVtable[1](command);
            }
        } while (*(s32 *)((u8 *)manager + SIM_SCAN_MGR_COUNT) > 0);
    }
    ptr_array_slot_00((u8 *)manager + SIM_SCAN_MGR_COMMANDS);
    return manager;
}

/* Vtable slot 1 of the sim scan manager (its destroy entry): reinstall the manager
 * vtable, virtually destroy and remove every queued scan command from the +4 FIFO
 * (count at +12), clear the array, then free the manager itself.
 * NOTE (same execution): sim_scan_manager_slot_00 is this teardown without the final
 * effect_free; the same drain-and-destroy skeleton is used by the effect destructor
 * slots, which walk a child d-list instead of this command FIFO. */
void *sim_scan_manager_slot_01(void *manager) {
    M2C_UNK effect_free();
    void ptr_array_slot_00(void *);
    void *array_s32_erase_at(void *, s32);
    extern M2C_UNK g_sim_scan_manager_vtable;
    void *command;
    void (**commandVtable)(void *);

    *(void **)manager = &g_sim_scan_manager_vtable;
    if (*(s32 *)((u8 *)manager + SIM_SCAN_MGR_COUNT) > 0) {
        do {
            command = array_s32_erase_at((u8 *)manager + SIM_SCAN_MGR_COMMANDS, 0);
            if (command != NULL) {
                commandVtable = *(void (***)(void *))command;
                commandVtable[1](command);
            }
        } while (*(s32 *)((u8 *)manager + SIM_SCAN_MGR_COUNT) > 0);
    }
    ptr_array_slot_00((u8 *)manager + SIM_SCAN_MGR_COMMANDS);
    effect_free(manager);
    return manager;
}

/* Scan the sim scan manager's growable command FIFO for the first non-NULL command
 * queued for the given source key; return its index, or -1 when absent/empty.
 * NOTE (same execution): callers use the result as a presence check (>= 0). */
s32 sim_scan_manager_find_command_index(void *manager, s32 source) {
    s32 i;
    void **items;

    i = 0;
    if (*(volatile s32 *)((u8 *)manager + SIM_SCAN_MGR_COUNT) > 0) {
        items = M2C_FIELD(manager, void **, SIM_SCAN_MGR_COMMANDS + GROW_ARRAY_ITEMS);
        do {
            void *command = items[i];
            if (command != NULL && M2C_FIELD(command, s32 *, SIM_SCAN_CMD_SOURCE) == source) {
                return i;
            }
            i++;
        } while (i < *(volatile s32 *)((u8 *)manager + SIM_SCAN_MGR_COUNT));
    }
    return -1;
}

/* Registers a sim command in the manager's growable command list, keyed by the
 * command's source field at SIM_SCAN_CMD_SOURCE: if no command with that key is
 * queued the command is appended, otherwise the old occupant is virtually
 * destroyed and replaced in place. NOTE (same execution): the destroy-old-then-
 * store-new replacement tail is shared with anim_group_install_instance (which replaces an
 * entry at a caller-given index in an array); no byte-identical whole-function
 * twin is known. The submit wrappers always take the success branch since this
 * function always returns 1. */
s32 sim_command_register(void *manager, void *command) {
    s32 sim_scan_manager_find_command_index(void *, s32);
    void array_s32_push(void *, void *);
    s32 idx;
    void **items;
    void *oldCommand;

    idx = sim_scan_manager_find_command_index(manager, *(s32 *)((u8 *)command + SIM_SCAN_CMD_SOURCE));
    if (idx < 0) {
        array_s32_push((u8 *)manager + SIM_SCAN_MGR_COMMANDS, command);
        return 1;
    }
    items = *(void ***)((u8 *)manager + SIM_SCAN_MGR_COMMANDS + GROW_ARRAY_ITEMS);
    oldCommand = items[idx];
    if (oldCommand != 0) {
        ((void (*)(void *))(*(void **)(*(void **)oldCommand + 4)))(oldCommand);
    }
    items = *(void ***)((u8 *)manager + SIM_SCAN_MGR_COMMANDS + GROW_ARRAY_ITEMS);
    items[idx] = command;
    return 1;
}

#pragma cplusplus on
/* Allocate a 52-byte "teleport entity" sim command (effect 127), initialize it, then
 * register it in the caller's command manager.  Allocation/init failure registers nothing;
 * if registration fails the newly allocated command is destroyed.
 * NOTE (same execution): func_020749f8 (scan-query command, effect 179) is this function's
 * byte-identical twin apart from the effect id and the initializer it calls. */
extern "C" void sim_teleport_entity_command_submit(void *manager, s32 unit, void *query_ref,
                                                   s8 arg_46, s32 board_pos, u8 category,
                                                   s32 arg_20, u8 *target_pos, u8 arg_40, s32 unit_ref) {
    void *command;

    command = (void *)effect_alloc(52, &g_sim_scan_alloc_tag, 127);
    if (command != NULL) {
        command = sim_teleport_entity_command_init(command, unit, query_ref, arg_46, board_pos,
                                                   category, arg_20, target_pos, arg_40, unit_ref);
    }
    if (command == NULL) {
        return;
    }
    if (sim_command_register(manager, command) != 0) {
        return;
    }
    delete(BaseClass_02074aa0 *) command;
}
/* Allocate a 52-byte scan-query sim command (effect 179), initialize it via
 * sim_scan_query_command_init, then register it in the caller's command manager.
 * Intended name: sim_scan_query_command_submit (rename currently blocked by the
 * phantom-DB-entry setup bug).  Allocation/init failure registers nothing; if
 * registration fails the freshly allocated command is destroyed.
 * NOTE (same execution): byte-identical twin of sim_teleport_entity_command_submit,
 * differing only in the effect id and the initializer it calls. */
extern "C" void func_020749f8(void *manager, s32 source, s8 mode, s32 boardPos, u8 scanParam, s32 range, s32 listId) {
    void *command;

    command = (void *)effect_alloc(52, &g_sim_scan_alloc_tag, 179);
    if (command != NULL) {
        command = sim_scan_query_command_init(command, source, mode, boardPos, scanParam, range, listId);
    }
    if (command == NULL) {
        return;
    }
    if (sim_command_register(manager, command) != 0) {
        return;
    }
    delete(BaseClass_02074aa0 *) command;
}
/* Cancel the pending scan-query commands belonging to one entity: scan the manager's
 * command array, erase the first entry whose source field equals `source`, run its
 * virtual destructor, then stop (a source has at most one queued command).
 * NOTE (same execution): the erase-and-delete tail is shared with the other scan
 * manager helpers and command resolvers, but none of them is byte-identical. */
void sim_scan_manager_remove_entity_commands(void *manager, s32 source) {
    void *array_s32_erase_at(void *, s32);
    s32 i = 0;
    void *command;

    if (*(s32 *)((u8 *)manager + SIM_SCAN_MGR_COUNT) <= 0)
        return;
    for (;;) {
        command = (*(void ***)((u8 *)manager + SIM_SCAN_MGR_COMMANDS + GROW_ARRAY_ITEMS))[i];
        if (command != NULL && *(s32 *)((u8 *)command + SIM_SCAN_CMD_SOURCE) == source) {
            array_s32_erase_at((u8 *)manager + SIM_SCAN_MGR_COMMANDS, i);
            delete (BaseClass_02074aa0 *) command;
            return;
        }
        i++;
        if (i >= *(volatile s32 *)((u8 *)manager + SIM_SCAN_MGR_COUNT))
            break;
    }
}
#pragma cplusplus on
 /* Resolve a small batch of pending scan-query commands from the manager's FIFO:
  * dequeue the oldest command, look up the entity at its stored query position and,
  * while its result is still pending, dispatch to the found / not-found resolver
  * before freeing it.  The batch grows from one to three commands as the backlog
  * grows.
  * NOTE (same execution): sim_scan_manager_slot_00/01 drain the same FIFO but
  * unconditionally; the two resolvers are shared with the other board-position
  * scan helpers and perform no byte-identical twin of their own. */
 extern "C" void sim_scan_manager_process_pending(void *manager) {
     struct QueryPos { u8 x; u8 y; };
     void sim_scan_command_resolve_no_entity(void *);
     void sim_scan_command_resolve_entity(void *, void *);
     void *get_entity_at_query_pos(void *);
     void *array_s32_erase_at(void *, s32);
     s32 processed;
     s32 batch_size;
     s32 count;
     struct QueryPos query_pos;
     void *entity;

     count = *(s32 *)((u8 *)manager + SIM_SCAN_MGR_COUNT);
     batch_size = 1;
     processed = 0;
     if (count > SIM_SCAN_BATCH_MEDIUM) batch_size = 3;
     else if (count > SIM_SCAN_BATCH_SMALL) batch_size = 2;
     while (*(s32 *)((u8 *)manager + SIM_SCAN_MGR_COUNT) > 0) {
         void *command = array_s32_erase_at((u8 *)manager + SIM_SCAN_MGR_COMMANDS, 0);
         volatile u8 *p = (u8 *)command + SIM_SCAN_CMD_QUERY_POS;
         u8 b0 = p[0];
         u8 b1 = p[1];
         processed++;
         query_pos.x = b0;
         query_pos.y = b1;
         entity = get_entity_at_query_pos(&query_pos);
         if (*(s32 *)((u8 *)command + SIM_SCAN_CMD_RESULT) == SIM_SCAN_CMD_RESULT_PENDING) {
             if (entity != NULL) sim_scan_command_resolve_entity(command, entity);
             else sim_scan_command_resolve_no_entity(command);
         }
         delete (BaseClass_02074aa0 *)command;
         if (processed >= batch_size) break;
     }
 }
#pragma cplusplus off
void *sim_stop_entity_command_construct(void *command) {
    M2C_UNK entity_command_base_init(void *, M2C_UNK);
    extern M2C_UNK g_sim_stop_entity_command_vtable;

    /* Initialise a sim stop-entity command: install the generic base command layout
     * with kind SIM_STOP_ENTITY_CMD_KIND, override the vtable with the stop-command
     * slots and clear the command's state byte.
     * NOTE (same execution): func_02075320 runs the identical base-init / vtable /
     * state-clear skeleton with kind 28 and another vtable; no byte-identical twin. */
    entity_command_base_init(command, SIM_STOP_ENTITY_CMD_KIND);
    M2C_FIELD(command, M2C_UNK **, SIM_STOP_ENTITY_CMD_VTABLE) = &g_sim_stop_entity_command_vtable;
    M2C_FIELD(command, s8 *, SIM_STOP_ENTITY_CMD_STATE) = 0;
    return command;
}

/* Vtable slot 05 of the sim stop-entity command: an intentionally empty no-op
 * hook (an optional override this command does not need), leaving a bare `bx lr`
 * body.
 * SAME EXECUTION (byte-identical): sim_die_entity_command_slot_05,
 * sim_assist_structure_entity_command_slot_05,
 * sim_construct_structure_entity_command_slot_05,
 * sim_idle_engineer_entity_command_slot_05 and sim_freeze_entity_command_slot_05
 * are the same empty parameterless no-op. */
void sim_stop_entity_command_slot_05(void) {
}

/* Vtable slot 08 of the sim stop-entity command: release the pending command held by
 * the targeted entity via a tail call, ignoring the command itself.
 * NOTE (same execution): byte-identical to sim_idle_engineer_entity_command_slot_08
 * (main_0206C7A0.c) and sim_freeze_entity_command_slot_08 (main_0206AB94.c), which run
 * the same one-call entity_release_command chain with the two arguments swapped in. */
void sim_stop_entity_command_slot_08(void *command, void *entity) {
    void entity_release_command(void *);
    entity_release_command(entity);
}

/* Sim stop-entity command vtable slot 09 (per-tick entry): run the shared command-frame
 * listener check by dispatching the object's virtual slot-11 predicate
 * (ENTITY_CMD_VTABLE_LISTENER_CHECK) on the commanded unit; a nonzero result means the
 * unit is already handled, so stop. Nothing follows the check for this command.
 * NOTE (same execution): this m11 early-out is the same prologue used by every
 * sim_*_entity_command_slot_09 handler, most closely sim_teleport_entity_command_slot_09
 * in this file; the stop command has no body after it. */
void sim_stop_entity_command_slot_09(void **command, M2C_UNK entity) {
    M2C_UNK (*listener_check)(void *, M2C_UNK);
    listener_check = M2C_FIELD(*command, M2C_UNK(**)(void *, M2C_UNK), ENTITY_CMD_VTABLE_LISTENER_CHECK);
    if (listener_check(command, entity) != 0) {
        return;
    }
}

/* Sim stop-entity command vtable slot 10: mark the stop command's state byte accepted,
 * then forward the entity to every listener on the command's list.
 * SAME EXECUTION: shop_menu_cancel (src/auto/main_02060BD4.c) has the same
 * flag-then-forward shape; it adds a set-if-clear guard on its own flag. */
void sim_stop_entity_command_slot_10(void *command, s32 entity) {
    M2C_FIELD(command, s8 *, SIM_STOP_ENTITY_CMD_STATE) = 1;
    entity_command_all_listeners_accept(command, entity);
}

/* Stop entity command vtable slot 11: pure tail-call thunk forwarding `command`
 * and `entity` unchanged to entity_command_all_listeners_flagged, returning its
 * s32 verdict (nonzero only when every listener's slot-4 predicate is nonzero;
 * an empty list passes). SAME EXECUTION: 3-instruction `ldr r12; bx r12` thunk;
 * calling entity_command_all_listeners_flagged directly has the same execution;
 * no byte-identical twin function. */
s32 sim_stop_entity_command_slot_11(void *command, void *entity) {
    s32 entity_command_all_listeners_flagged(void *cmd, void *entity);
    return entity_command_all_listeners_flagged(command, entity);
}

/* Save a stop-entity command's state byte to the bitstream and finish the save if
 * the write succeeds; the command pointer arrives as s32 and its state lives at
 * offset SIM_STOP_ENTITY_CMD_STATE. NOTE (same execution): byte-identical to
 * sim_waiting_to_die_entity_command_slot_12 (same write + finish sequence). */
void sim_stop_entity_command_slot_12(s32 command) {
    s32 bitstream_write_u8_alt(s32);
    M2C_UNK entity_command_save_finish(s32);
    if (bitstream_write_u8_alt(command + SIM_STOP_ENTITY_CMD_STATE) != 0) {
        return;
    }
    entity_command_save_finish(command);
}

/* LoadState handler (vtable slot 13) for the sim stop entity command: deserialize the
 * saved state byte at SIM_STOP_ENTITY_CMD_STATE from the bitstream, bailing out on a
 * nonzero reader status, then run the no-op finish hook. Its write twin is
 * sim_stop_entity_command_slot_12.
 * NOTE (same execution): byte-identical to sim_waiting_to_die_entity_command_slot_13;
 * both read one byte at +24 and finish through the shared hook with the same fail-fast flow. */
void sim_stop_entity_command_load_state(s32 command) {
    s32 bitstream_read_u8_alt(s32);
    M2C_UNK entity_command_load_finish(s32);
    if (bitstream_read_u8_alt(command + SIM_STOP_ENTITY_CMD_STATE) != 0) {
        return;
    }
    entity_command_load_finish(command);
}

/* Deleting destructor (entity-command vtable slot 07) for the sim stop command: release the
 * entity-command base (restore the vtable, drop listeners, unlink from the sim scan manager
 * and destroy the embedded list), free the command's effect allocation and return the command
 * pointer. SAME EXECUTION: byte-identical to the other entity-command slot_07 destroy handlers
 * (sim_idle_mine_, sim_mark_for_destruction_, sim_idle_production_structure_ and
 * sim_construct_structure_entity_command_slot_07), all of which run this same
 * base-release / effect_free / return-self chain. */
s32 sim_stop_entity_command_slot_07(s32 command) {
    entity_command_base_release();
    effect_free(command);
    return command;
}

/* Non-deleting destructor (entity-command vtable slot 06) of the sim stop-entity
 * command: release the entity-command base (restore the base vtable, drop all listeners,
 * unlink from the sim scan manager and destroy the listener list) without freeing the
 * command's effect allocation, then hand back the command pointer. SAME EXECUTION:
 * byte-identical to the other *_entity_command_slot_06 release handlers, e.g.
 * sim_teleport_entity_command_slot_06, sim_garrison_entity_command_slot_06 and
 * sim_idle_mine_entity_command_release_base; the slot_07 siblings add effect_free. */
s32 sim_stop_entity_command_slot_06(s32 command) {
    M2C_UNK entity_command_base_release();
    entity_command_base_release();
    return command;
}

void *sim_teleport_entity_command_init_delayed(void *command, void *query_ref, void *board_pos, s32 delay_ms) {
    struct P2 {
        u8 a;
        u8 b;
    };
    s32 ms_to_frames(s32);
    void vector2u8_init(void *);
    void copy_byte_board_pos(void *, void *);
    M2C_UNK entity_command_base_init(void *, M2C_UNK);
    extern void *data_0214a5cc;
    /* Kind-26 teleport command constructor: install the teleport vtable, cache the
       query reference pair and source board position, zero the destination pair and
       placement flags, and arm the frame countdown from the millisecond delay.
       SAME EXECUTION: sim_teleport_entity_command_init shares the vtable and the
       slot_08/09/10/11 handlers but uses a fixed timer and different field setup. */
    entity_command_base_init(command, 26);
    *(void **)command = &g_delayed_teleport_cmd_vtable;
    *(struct P2 *)((u8 *)command + DELAYED_TELEPORT_CMD_REF) = *(struct P2 *)query_ref;
    copy_byte_board_pos((u8 *)command + DELAYED_TELEPORT_CMD_BOARD_POS, board_pos);
    vector2u8_init((u8 *)command + DELAYED_TELEPORT_CMD_TARGET_POS);
    *(u8 *)((u8 *)command + DELAYED_TELEPORT_CMD_RESULT) = 0;
    *(u8 *)((u8 *)command + DELAYED_TELEPORT_CMD_TELEPORTED) = 0;
    *(s32 *)((u8 *)command + DELAYED_TELEPORT_CMD_STATE) = 0;
    *(s32 *)((u8 *)command + DELAYED_TELEPORT_CMD_TIMER) = ms_to_frames(delay_ms);
    *(u8 *)((u8 *)command + DELAYED_TELEPORT_CMD_TILE_X) = *((u8 *)board_pos + 4);
    *(u8 *)((u8 *)command + DELAYED_TELEPORT_CMD_TILE_Y) = *((u8 *)board_pos + 5);
    return command;
}

/* Vtable slot 05 (default no-op virtual method) of the teleport-entity command:
 * this hook has nothing to update or release, but the slot must exist to keep the
 * class's vtable layout intact.
 * SAME EXECUTION as every other empty vtable stub (sim_stop_entity_command_slot_05,
 * sim_combat_hold_position_entity_command_slot_05, draw_box_effect_noop_slot_03):
 * just `bx lr`. */
void sim_teleport_entity_command_slot_05(void) {
}

/* Resolve a teleport command's destination and place the unit there: save the
 * unit's current tile, drop its old A-footprint, find the nearest tile matching
 * the command's target through the occupancy grid and try to place the unit on
 * it; if that fails, put the unit back on its original tile and play the arrival
 * effect there. NOTE (same execution): no byte-identical twin; the destination
 * search and placement/effect tail are shared with the other sim_* entity
 * command slot_08 initializers and occ_grid_location_matcher_20718 callers. */
void sim_teleport_entity_command_slot_08(void *command, void *unit) {
    void *get_unit_board_pos(void *, s32);
    void copy_byte_board_pos(void *, void *);
    void sim_entity_clear_placement_a(void *);
    s32 occ_grid_location_matcher_20718(s32, void *, s32, void *, s32, void *, s32, s32, s32);
    u8 sim_entity_try_place(void *, void *, s32, s32);
    void sim_entity_apply_board_pos(void *, void *, s32);
    extern s32 g_field_manager;
    extern s32 g_default_pos_pair;
    u32 original_pos[2];
    s32 match_result;

    copy_byte_board_pos(original_pos, get_unit_board_pos(unit, 0));
    sim_entity_clear_placement_a(unit);
    match_result = occ_grid_location_matcher_20718(g_field_manager, unit, M2C_FIELD(unit, s32 *, SIM_ENT_INFO_PTR), (u8 *)command + TELEPORT_CMD_TARGET_POS, TELEPORT_SEARCH_MAX_DIST, &g_default_pos_pair, 1, 0, 0);
    M2C_FIELD(command, volatile u8 *, TELEPORT_CMD_RESULT) = match_result;
    if (match_result & 255)
        M2C_FIELD(command, u8 *, TELEPORT_CMD_RESULT) = sim_entity_try_place(unit, (u8 *)command + TELEPORT_CMD_TARGET_POS, 0, 0);
    if (M2C_FIELD(command, u8 *, TELEPORT_CMD_RESULT) == 0) {
        if (sim_entity_try_place(unit, original_pos, 0, 0))
            sim_entity_apply_board_pos(unit, original_pos, 0);
    }
}

#pragma cplusplus on
/* Tick an in-flight teleport-entity command: ignore units whose listener check
 * is already done, count the arrival timer down and, when it expires, move the
 * unit to the command's stored board position and flag it as teleported; then
 * prune the command's entity listeners.
 * NOTE (same execution): no byte-identical twin in this build; the vtable m11
 * early-out plus sim_entity_command_prune_entity_listeners tail is shared with
 * the other sim_*_entity_command_slot_09 handlers, but the countdown / apply
 * board position body here is unique to the teleport command. */
void sim_teleport_entity_command_slot_09(void *command, void *unit) {
    struct EntityCommandVtbl *obj = (struct EntityCommandVtbl *)command;
    s32 state;
    s32 timer;

    if (obj->m11((s32)unit) != 0) {
        return;
    }
    state = M2C_FIELD(command, s32 *, TELEPORT_CMD_STATE);
    switch (state) {
    case 0:
        timer = M2C_FIELD(command, s32 *, TELEPORT_CMD_TIMER) - 1;
        M2C_FIELD(command, s32 *, TELEPORT_CMD_TIMER) = timer;
        if (timer <= 0) {
            M2C_FIELD(command, s32 *, TELEPORT_CMD_STATE) = 1;
        }
        break;
    case 1:
        sim_entity_apply_board_pos(unit, (u8 *)command + TELEPORT_CMD_TARGET_POS, 0);
        M2C_FIELD(command, u8 *, TELEPORT_CMD_TELEPORTED) = 1;
        break;
    }
    sim_entity_command_prune_entity_listeners(command, unit);
}
#pragma cplusplus reset
/* Vtable slot 10 release query for the delayed teleport command: promote the
 * command's state word to the final step (1), then report 1 only if the command
 * has a real placement result (or already played its arrival) and every listener
 * still accepts the entity. NOTE (same execution): slot_11 uses the same
 * result/teleported guard with the flagged listener predicate, and the other
 * sim_*_entity_command_slot_10 release queries share this promote-then-accept
 * skeleton with different state offsets and thresholds. */
s32 sim_delayed_teleport_cmd_release_query(void *command, void *entity) {
    s32 entity_command_all_listeners_accept(void *, void *);
    *(s32 *)((u8 *)command + TELEPORT_CMD_STATE) = 1;
    if ((*(u8 *)((u8 *)command + TELEPORT_CMD_RESULT) == 0 || *(u8 *)((u8 *)command + TELEPORT_CMD_TELEPORTED) != 0) && entity_command_all_listeners_accept(command, entity) != 0) {
        return 1;
    }
    return 0;
}

s32 sim_teleport_entity_command_slot_11(void *command, void *entity) {
    s32 entity_command_all_listeners_flagged(void *, void *);
    /* Vtable slot 11 for the teleport entity command: report done only when the command
     * has a real placement result (or already played its arrival) and every surviving
     * listener's slot-4 predicate flags the entity.
     * NOTE (same execution): sim_delayed_teleport_cmd_release_query (slot 10) runs the
     * same +44/+45 result/teleported guard but with entity_command_all_listeners_accept. */
    if ((*(u8 *)((u8 *)command + TELEPORT_CMD_RESULT) == 0 || *(u8 *)((u8 *)command + TELEPORT_CMD_TELEPORTED) != 0) && entity_command_all_listeners_flagged(command, entity) != 0)
        return 1;
    return 0;
}

void sim_teleport_entity_command_save_state(void *command) {
    s32 bitstream_write_byte_pair(s32);
    s32 bitstream_write_u8(s8 *);
    s32 bitstream_write_u32_alt(s32);
    s32 bitstream_write_two_u8(s32);
    s32 bitstream_write_section_tag(s32);
    s8 stateByte;

    /* SaveState for the teleport entity command: bracket the command's fields
     * with the TELEPORT_SAVE_TAG_START/END section tags and write them into the
     * save bitstream with the fail-fast bitstream_write_* family (any nonzero
     * return aborts), then call the no-op finish hook entity_command_save_finish. The +52
     * state is staged as an s8 on the stack before being written as a byte.
     * SAME EXECUTION: this is the same tag-bracketed fail-fast writer chain as
     * the other entity-command slot_12 SaveState writers (patrol, combat,
     * construct, harvest, attack) - only the command layout differs; its LoadState
     * twin sim_teleport_entity_command_slot_13 reads the same layout back. Also
     * bitstream_write_u32_alt / bitstream_write_u32 are the same four-byte writer and
     * bitstream_write_u8 / bitstream_write_u8_alt are the same one-byte writer. */
    if (bitstream_write_section_tag(TELEPORT_SAVE_TAG_START) != 0) {
        return;
    }
    if (bitstream_write_byte_pair(command + TELEPORT_SAVE_PAIR24) != 0) {
        return;
    }
    if (bitstream_write_two_u8(command + TELEPORT_SAVE_PAIR28) != 0) {
        return;
    }
    if (bitstream_write_two_u8(command + TELEPORT_SAVE_PAIR36) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(command + TELEPORT_SAVE_U8_44) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(command + TELEPORT_SAVE_U8_45) != 0) {
        return;
    }
    if (bitstream_write_u32_alt(command + TELEPORT_SAVE_BYTES48) != 0) {
        return;
    }
    stateByte = (s8)M2C_FIELD(command, s32 *, TELEPORT_SAVE_STATE);
    if (bitstream_write_u8(&stateByte) != 0) {
        return;
    }
    if (bitstream_write_section_tag(TELEPORT_SAVE_TAG_END) != 0) {
        return;
    }
    entity_command_save_finish(command);
}
