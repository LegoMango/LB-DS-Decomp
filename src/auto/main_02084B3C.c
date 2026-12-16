/* 24 functions from 0x02083CBC to 0x02084C60 (main), found by ds-decomp. */
#include "common.h"

extern void *data_02154fac;
extern void *g_entity_manager;
extern void *g_field_manager;

extern void *g_spell_target_pool;

/* Scripting-macro case 27: copy the controller's magic-command byte pair onto
 * every selected unit with a magic command category; +8 records success (0) or
 * failure (1). NOTE (same execution): no byte-identical twin - the walk and
 * result store are shared with the other command-queueing macro cases (18, 28,
 * 30-33), but this handler assigns magic bytes instead of queueing a command. */
void scripting_macro_case27_assign_magic_command_to_selected_units(s32 unused, void *ctrl) {
    s32 sim_unit_has_magic_command_category(void);
    void *get_selected_unit(s32 refOffset);
    s32 updated;
    s32 index;
    s32 refOffset;
    void *unit;

    updated = 0;
    index = 0;
    if ((s32)M2C_FIELD(ctrl, s32 *, MACRO_CMD_QUERY_COUNT) > 0) {
        refOffset = 0;
        do {
            unit = get_selected_unit(M2C_FIELD(ctrl, s32 *, MACRO_CMD_QUERY_POS) + refOffset);
            if ((unit != NULL) && (sim_unit_has_magic_command_category() != 0)) {
                M2C_FIELD(unit, u8 *, SIM_ENT_MAGIC_COMMAND) = (u8)M2C_FIELD(ctrl, u8 *, MACRO_CASE27_MAGIC_COMMAND);
                M2C_FIELD(unit, u8 *, SIM_ENT_MAGIC_COMMAND_PARAM) = (u8)M2C_FIELD(ctrl, u8 *, MACRO_CASE27_MAGIC_COMMAND_PARAM);
                updated = 1;
            }
            index += 1;
            refOffset += 2;
        } while (index < (s32)M2C_FIELD(ctrl, s32 *, MACRO_CMD_QUERY_COUNT));
    }
    if (updated != 0) {
        M2C_FIELD(ctrl, s32 *, MACRO_CTRL_RESULT) = 0;
    } else {
        M2C_FIELD(ctrl, s32 *, MACRO_CTRL_RESULT) = 1;
    }
}

/* Queues a repair command aimed at the controller's board position on every
 * selected unit; +8 records success (0) or failure (1).  The loop/result shape
 * is shared with the other command-queueing macro handlers, but those use
 * different command factories and action codes, so none is a byte-identical twin. */
void scripting_macro_case28_queue_repair_command_on_selected_units(s32 arg0, void *ctrl) {
    M2C_UNK sim_entity_set_queued_action(void *, s32, M2C_UNK *, s32);
    s32 create_repair_entity_command_at_pos(void *); /* repair command factory */
    void *get_selected_unit(s32);
    extern M2C_UNK g_script_macro_action_owner;
    Vec2b targetPos;
    s32 issued;
    Vec2b *pos = &targetPos;
    s32 index;
    s32 posOffset;
    void *unit;
    s32 command;

    targetPos = *(Vec2b *)((u8 *)ctrl + MACRO_CMD_BOARD_POS);
    issued = 0;
    index = 0;
    if ((s32)M2C_FIELD(ctrl, s32 *, MACRO_CMD_QUERY_COUNT) > 0) {
        posOffset = 0;
        do {
            unit = get_selected_unit(M2C_FIELD(ctrl, s32 *, MACRO_CMD_QUERY_POS) + posOffset);
            if (unit != NULL) {
                command = create_repair_entity_command_at_pos(pos);
                if (command != 0) {
                    sim_entity_set_queued_action(unit, command, &g_script_macro_action_owner, SCRIPT_MACRO_CASE28_ACTION_CODE);
                    issued = 1;
                }
            }
            index++;
            posOffset += 2;
        } while (index < (s32)M2C_FIELD(ctrl, s32 *, MACRO_CMD_QUERY_COUNT));
    }
    if (issued != 0)
        M2C_FIELD(ctrl, s32 *, MACRO_CTRL_RESULT) = 0;
    else
        M2C_FIELD(ctrl, s32 *, MACRO_CTRL_RESULT) = 1;
}
