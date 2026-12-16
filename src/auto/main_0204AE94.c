/* 62 functions from 0x02049F14 to 0x0204AEE0 (main), found by ds-decomp. */
#include "common.h"
#include "event_listener.h"

#pragma thumb on

void script_sprite_notify_category_changed(void *);

#pragma scheduling reset

#pragma thumb on

#pragma cplusplus on

#pragma cplusplus off

#pragma thumb on

#pragma thumb on

#pragma cplusplus on

#pragma cplusplus off

#pragma cplusplus on

#pragma cplusplus off

#pragma scheduling off

#pragma scheduling reset

#pragma scheduling off

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

void selection_watcher_clear(void);
void selection_watcher_fire_event_38(void);
void selection_watcher_handle_selection(void *, void *);
void selection_watcher_fire_event_44(void *, void *);
void selection_watcher_fire_event_61(void);
void selection_watcher_fire_event_62(M2C_UNK, void *);

#pragma thumb on

#pragma scheduling off

#pragma cplusplus on
/* 100% match. Inlining the base load (instead of a local) makes MWCC assign
   arg2->r4 and the CSE'd stack base->r6 as in the target. */
extern "C" void selection_watcher_arm_kind44_value_watch(u8 eventId, s32 playerIndex, void *value) {
    void array_item_ref_init(void *, s32);
    void collect_player_item_refs(void *);
    u8 *get_query_param_pair(void);
    void *get_other_team_state(u8 *);
    void selection_watcher_ensure_listener_44(void);
    void array_team_ref_slot_00(void *);
    extern u8 g_watcher_state[];

    u8 teamRefQuery[24];
    void *storedValue = value;
    s32 storedPlayerIndex = playerIndex;
    void *otherTeamState;

    /* Arm the kind-44 value watch for one player: cache the script event id and threshold
     * value in g_watcher_state, mirror the value on the other team's state, and lazily
     * register the kind-44 event listener. NOTE (same execution): the team-ref query setup
     * (array_item_ref_init/collect_player_item_refs/array_team_ref_slot_00) is shared with
     * selection_watcher_add/remove/clear_player and scripting_macros_set_team_dir_effect_value; the listener-registration
     * tail is selection_watcher_ensure_listener_44. */
    g_watcher_state[SEL_WATCH_STATE_VALUE_EVENT_ID] = eventId;
    array_item_ref_init(teamRefQuery, 1);
    collect_player_item_refs(teamRefQuery);
    *(void **)&g_watcher_state[SEL_WATCH_STATE_VALUE] = storedValue;
    if ((*(u8 **)(teamRefQuery + 4))[storedPlayerIndex] != *get_query_param_pair()) {
        otherTeamState = get_other_team_state(*(u8 **)(teamRefQuery + 4) + storedPlayerIndex);
        if (otherTeamState != NULL) {
            *(void **)((u8 *)otherTeamState + SEL_WATCH_TEAM_VALUE) = storedValue;
            selection_watcher_ensure_listener_44();
        }
    }
    array_team_ref_slot_00(teamRefQuery);
}
#pragma cplusplus off
