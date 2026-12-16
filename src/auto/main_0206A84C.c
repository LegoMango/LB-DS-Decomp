/* 25 functions from 0x02069B94 to 0x0206AB94 (main), found by ds-decomp. */
#include "common.h"

extern u8 g_rng_range_table[12];

void *entity_command_base_release(void *arg0);

void *getInputFlags(void);
void sim_entity_clear_placement(void);
void Entity_AttackPendingTargets(void *);
void sim_dir_effect_add_value(void *, s32);
void *get_entity_at_queried_pos();
void release_unit_at_queried_pos(void *);
void *get_current_ref(void);
void *get_other_team_state(void *);

#pragma cplusplus off

#pragma cplusplus on
extern "C"
/* Spawns a death particle effect at every cell of a unit's catalog part. The
 * part's width/height (bytes 4/5 of the catalog entry at entity+224) drive the
 * two loops; each cell's board position is turned into an fx position and an
 * effect (id 54) is created with a small random x/y offset and a random param.
 * Same execution: spawn_death_effect_for_tile_kind_19 spawns the sibling death effect for a different
 * entity type and spawn_death_effect_at_board_pos covers the general case;
 * neither is a byte-identical twin. */
void spawn_death_particles_over_part(void *slot, u8 *entity) {
s32 catalog_get_part_offset(s32);
void copy_byte_board_pos(void *,s32);
s32 get_unit_board_pos(void *,s32);
void effect_create_from_factory(s32,void *,void *);
void init_byte_board_pos(void *,s32,s32);
void add_byte_board_pos(void *,void *,void *);
void *particle_effect_spawn_at_board_pos(s32,void *,void *);
void *particle_effect_find_by_id(void);
s32 rng_get_context(void);
s32 rng_next_scaled(s32,void *,s32,s32);
void vector2f_init_xy(void *,void *,void *);
void effect_set_position_fx(void *,void *);
s32 particle_effect_set_param(void *,s32,s32);
extern u8 g_rng_range_table[];
s32 col;
u8 row;
s32 randX;
s32 randY;
s32 randZ;
void *effect;
u8 fxPos[12], partDims[8], basePos[8];
s32 effectId[1];
u8 cellOff[8], cellPos[8];
s32 spawnArg, fixedX, fixedY;
copy_byte_board_pos(partDims,catalog_get_part_offset(*(s32 *)(entity+224)));
copy_byte_board_pos(basePos,get_unit_board_pos(entity,0));
effectId[0]=0;
effect_create_from_factory(54,entity+220,effectId);
for(col=0; col<(u32)partDims[4]; col=(u8)(col+1)) {
 for(row=0;row<partDims[5];row++) {
init_byte_board_pos(cellOff,col,row);
add_byte_board_pos(cellPos,basePos,cellOff);
spawnArg=0;
particle_effect_spawn_at_board_pos(21,cellPos,&spawnArg);
effect=particle_effect_find_by_id();
if(effect) {
randX=rng_next_scaled(rng_get_context(),g_rng_range_table,365,24)-12;
randY=rng_next_scaled(rng_get_context(),g_rng_range_table,366,16)-8;
randZ=rng_next_scaled(rng_get_context(),g_rng_range_table,368,5);
fixedX=randX<<12; fixedY=randY<<12;
vector2f_init_xy(fxPos,&fixedX,&fixedY);
effect_set_position_fx(effect,fxPos);
M2C_FIELD(effect,s16 *,80)=30;
particle_effect_set_param(effect,545,randZ);
}
 }
}
}
#pragma cplusplus off
/* Spawns the die command's one-shot death-cell particle for a tile-kind 19 entity:
 * creates effect kind 21 at the entity's board cell, then stamps the new effect's
 * visual kind (50) and playback flags (545).
 * NOTE (same execution): spawn_death_particles_over_part (kind 17) and
 * spawn_death_effect_at_board_pos (general case) run the same spawn/find/stamp
 * sequence with different ids and offsets; no byte-identical twin. */
void spawn_death_effect_for_tile_kind_19(s32 slot, s32 entity) {
    s32 particle_system_spawn_from_xy_bytes(s32, s32, s32 *);
    void *particle_effect_find_by_id();
    s32 particle_effect_set_param(void *, s32, s32);
    s32 spawnParam;
    void *effect;

    spawnParam = 0;
    particle_system_spawn_from_xy_bytes(DEATH_EFFECT_TILE_SPAWN_KIND, entity + SIM_ACTOR_TILE_REF, &spawnParam);
    effect = particle_effect_find_by_id();
    if (effect == NULL) {
        return;
    }
    M2C_FIELD(effect, s16 *, EFFECT_MARKER_KIND) = DEATH_EFFECT_MARKER_KIND;
    particle_effect_set_param(effect, DEATH_EFFECT_PARAM_FLAGS, 0);
}

/* SaveState handler (vtable slot 12) for the die entity command: serializes the
 * command's force byte, cleanup-delay word and death-effect flag into the save
 * bitstream in fail-fast order (any nonzero writer aborts), then calls the no-op
 * finish hook. SAME EXECUTION: sim_die_entity_command_load_state reads this exact
 * layout back, and the other *_entity_command save handlers (patrol, assist
 * structure, idle mine/engineer, ...) share the serialize-then-finish shape with
 * different field offsets; none is a byte-identical twin. */
void sim_die_entity_command_save_state(s32 command) {
    s32 bitstream_write_u8_alt(s32);
    s32 bitstream_write_u32_alt(s32);
    M2C_UNK entity_command_save_finish(s32);
    if (bitstream_write_u8_alt(command + SIM_DIE_CMD_FORCE) != 0) {
        return;
    }
    if (bitstream_write_u32_alt(command + SIM_DIE_CMD_CLEANUP_DELAY) != 0) {
        return;
    }
    if (bitstream_write_u8_alt(command + DIE_CMD_DEATH_EFFECT_FLAG) != 0) {
        return;
    }
    entity_command_save_finish(command);
}

/* LoadState (vtable slot 13) for the die entity command: read the force byte,
 * cleanup countdown and death-effect flag back from the save bitstream in
 * fail-fast order (any nonzero reader result aborts), then call the shared
 * no-op finish hook entity_command_load_finish.
 * NOTE (same execution): no byte-identical twin. sim_die_entity_command_save_state
 * writes this exact layout back, and the other entity-command slot_13 loaders
 * (e.g. sim_idle_mine_entity_command_slot_13, sim_freeze_entity_command_slot_13)
 * run the same reader chain with different field offsets. */
void sim_die_entity_command_load_state(s32 command) {
    s32 bitstream_read_u8_alt(s32);
    s32 bitstream_read_u32_alt(s32);
    M2C_UNK entity_command_load_finish(s32);
    if (bitstream_read_u8_alt(command + SIM_DIE_CMD_FORCE) != 0) {
        return;
    }
    if (bitstream_read_u32_alt(command + SIM_DIE_CMD_CLEANUP_DELAY) != 0) {
        return;
    }
    if (bitstream_read_u8_alt(command + DIE_CMD_DEATH_EFFECT_FLAG) != 0) {
        return;
    }
    entity_command_load_finish(command);
}

/* Initialize the base of an entity command: install the generic base vtable, store
 * the command's class/kind id and initialize its embedded listener list.
 * NOTE (same execution): derived entity-command constructors call this first, then
 * override the vtable and fill in their own command-specific fields. */
void *entity_command_base_init(void *command, s32 kind) {
    M2C_UNK s_list_init(void *);
    extern M2C_UNK g_entity_command_base_vtable;
    M2C_FIELD(command, M2C_UNK **, ENTITY_COMMAND_BASE_VTABLE) = &g_entity_command_base_vtable;
    M2C_FIELD(command, s32 *, ENTITY_COMMAND_BASE_KIND) = kind;
    s_list_init(command + CMD_LISTENER_LIST_OFF);
    return command;
}

void *entity_command_base_release_virtual(void *command) {
    void entity_command_listeners_release_all(void);
    void sim_scan_manager_remove_entity_commands(void *, void *);
    void s_list_dtor(void *);
    extern M2C_UNK g_entity_command_base_vtable;
    extern void *g_sim_scan_manager;

    /* Release virtual of the entity command base vtable (slot +24): restore the
     * base vtable, drop every listener, unlink this command from the sim scan
     * manager and destroy its embedded listener list, leaving the allocation
     * intact. The adjacent destroy slot entity_command_base_destroy (+28) adds
     * effect_free. SAME EXECUTION: byte-for-byte identical to the shared helper
     * entity_command_base_release, which derived destructors call directly. */
    *(void **)command = &g_entity_command_base_vtable;
    entity_command_listeners_release_all();
    sim_scan_manager_remove_entity_commands(g_sim_scan_manager, command);
    s_list_dtor((u8 *)command + CMD_LISTENER_LIST_OFF);
    return command;
}

/* Deleting (destroy) virtual of the entity command base (vtable slot +28):
 * restores the base vtable, releases every listener, unlinks this command from the
 * scan manager, destroys the embedded s_list, then frees the command with effect_free.
 * SAME EXECUTION: the sibling destructor slots entity_command_base_release_virtual and entity_command_base_release run
 * this identical teardown but omit the final effect_free (release / complete-object
 * variants). The release-then-effect_free tail is also shared with the scan-manager
 * destroy slot and the effect destructor slots (freeze/fire_ball/lightning_bolt/...),
 * which walk a child d-list instead of this s_list. */
void *entity_command_base_destroy(void *self) {
    void entity_command_listeners_release_all(void);
    void sim_scan_manager_remove_entity_commands(void *, void *);
    void s_list_dtor(void *);
    M2C_UNK effect_free();
    extern M2C_UNK g_entity_command_base_vtable;
    extern void *g_sim_scan_manager;

    *(void **)self = &g_entity_command_base_vtable;
    entity_command_listeners_release_all();
    sim_scan_manager_remove_entity_commands(g_sim_scan_manager, self);
    s_list_dtor((u8 *)self + 8);
    effect_free(self);
    return self;
}

void *entity_command_base_release(void *self) {
    void entity_command_listeners_release_all(void);
    void sim_scan_manager_remove_entity_commands(void *, void *);
    void s_list_dtor(void *);
    extern M2C_UNK g_entity_command_base_vtable;
    extern void *g_sim_scan_manager;

    /* Releases an entity command without freeing it: restore the base vtable,
     * drop every listener, unlink the command from the scan manager and destroy
     * its embedded s_list. SAME EXECUTION: entity_command_base_release_virtual (the base
     * vtable's release slot) is a byte-identical twin of this body;
     * entity_command_base_destroy runs the same teardown plus effect_free. */
    *(void **)self = &g_entity_command_base_vtable;
    entity_command_listeners_release_all();
    sim_scan_manager_remove_entity_commands(g_sim_scan_manager, self);
    s_list_dtor((u8 *)self + 8);
    return self;
}

void sim_enqueue_action(s32 command) {
    M2C_UNK s_list_push_back(s32);

    /* Append the action the caller just created (passed on in r1) to the
     * command's embedded listener list at +8. All the entity-command handlers
     * use this one-liner instead of touching the s_list themselves.
     * NOTE (same execution): no byte-identical twin in this build. */
    s_list_push_back(command + CMD_LISTENER_LIST_OFF);
}
