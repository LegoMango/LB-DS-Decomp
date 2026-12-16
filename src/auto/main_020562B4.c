/* 32 functions from 0x02055B34 to 0x02056A74 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 x, y;
} Func02055cdcPair;
#pragma cplusplus on
struct Func02056094Object {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual u32 method(s32, void *);
};
#pragma cplusplus off
#pragma cplusplus on
struct Func02055cdcObject {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual s32 check();
};
 struct SimSeeker {
     virtual void f0();
     virtual void f1();
     virtual void f2();
     virtual void rearm();
 };
#pragma cplusplus off

#pragma cplusplus on
struct Func02055b34Object {
    virtual void f0();
    virtual void f1();
    virtual s32 *method();
};
#pragma cplusplus off

#pragma cplusplus on

#pragma cplusplus off

#pragma cplusplus on

#pragma cplusplus off

s32 get_current_ref(void);
s32 same_unit_ref(void *, s32);
s32 get_selected_unit(void *);
s32 Entity_AttackAndRemove(s32, Func02055cdcPair);
void sim_action_advance(void *, s32);
#pragma cplusplus on

#pragma cplusplus off

#pragma optimization_level 4

#pragma optimization_level 4
/* Same execution as the original: only MWCC's register home for the +48 state differs. */
BOOL sim_astar_plotter_slot_02(void *arg0, void *arg1) {
    M2C_UNK sim_sidestep_avoidance_plotter_slot_02(void);
    M2C_UNK sim_sidestep_avoidance_plotter_reset_state(void *);
    s32 func_0205be04(M2C_UNK, M2C_UNK);
    void sim_astar_plotter_cancel_path_request(void *);
    void sim_astar_plotter_set_state(void *, s32);
    s32 p;
    switch (((s32 *)arg0)[12]) {
    case 0:
        if (sim_sidestep_avoidance_plotter_slot_02())
            return TRUE;
        sim_sidestep_avoidance_plotter_reset_state(arg0);
        p = func_0205be04(arg1, 0);
        M2C_FIELD(arg0, u8 *, 56) = M2C_FIELD(p, u8 *, 4);
        M2C_FIELD(arg0, u8 *, 57) = M2C_FIELD(p, u8 *, 5);
        sim_astar_plotter_cancel_path_request(arg0);
        sim_astar_plotter_set_state(arg0, 1);
        break;
    case 2:
        if (M2C_FIELD(arg0, u16 *, 84) < M2C_FIELD(arg0, s32 *, 68) - 1) {
            p = func_0205be04(arg1, 0);
            M2C_FIELD(arg0, u8 *, 56) = M2C_FIELD(p, u8 *, 4);
            M2C_FIELD(arg0, u8 *, 57) = M2C_FIELD(p, u8 *, 5);
            M2C_FIELD(arg0, u16 *, 84)++;
            sim_astar_plotter_set_state(arg0, 3);
        } else {
            p = func_0205be04(arg1, 0);
            M2C_FIELD(arg0, u8 *, 56) = M2C_FIELD(p, u8 *, 4);
            M2C_FIELD(arg0, u8 *, 57) = M2C_FIELD(p, u8 *, 5);
            sim_astar_plotter_set_state(arg0, 4);
        }
        break;
    case 3:
        sim_astar_plotter_set_state(arg0, 0);
        break;
    }
    return ((s32 *)arg0)[12] != 4;
}
extern s32 g_pathfind_context;
void pathfind_request_remove_by_id(void);
