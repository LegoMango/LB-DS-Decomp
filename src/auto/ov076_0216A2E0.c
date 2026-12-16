/* 3 functions from 0x0216A2E0 to 0x0216AC38 (ov076), found by ds-decomp. */
#include "common.h"

/* Readability aliases: direct symbol renames are blocked by a stale DB entry. */
#define ov076_overlay_register func_ov076_0216ac28
#define ov076_entry_point func_ov076_0216a2e0
#define ov076_event_handler func_ov076_0216a2e8

#pragma thumb on
/* Overlay 076 entry point: tail-calls the overlay's event handler, which sets
 * up or tears down the puzzle state for the incoming event id. */
void func_ov076_0216a2e0(void) {
    void ov076_event_handler();
    ov076_event_handler();
}

/* Same execution as the original: handles puzzle setup/teardown events and the
 * two completion counters; cases 132, 140 and default are no-ops. */
void func_ov076_0216a2e8(M2C_UNK arg0, s32 arg1) {
    M2C_UNK user_map_apply_floor_events(M2C_UNK, s32);
    s32 destroy_marked_units_objective_descriptor(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 collect_marked_items_objective_descriptor(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 manual_completion_objective_descriptor(M2C_UNK, s32);
    M2C_UNK func_02048bec(M2C_UNK);
    M2C_UNK func_02048d20(M2C_UNK);
    M2C_UNK script_set_team_state_flag_a(M2C_UNK, M2C_UNK);
    M2C_UNK func_02049f14(s32, s32, M2C_UNK);
    M2C_UNK scripting_macros_set_team_dir_effect_value(M2C_UNK, M2C_UNK);
    M2C_UNK func_0204a4c8(s32, M2C_UNK, s32, s32, s32, s32);
    M2C_UNK func_020e3be4(s32, M2C_UNK *, s32);
    M2C_UNK func_020f2a50(M2C_UNK *, M2C_UNK, M2C_UNK);
    extern s32 data_0215434c;
    extern s32 data_021543a4;
    M2C_UNK sp78[2], sp70[2], sp68[2], sp60[2], sp58[2], sp50[2], sp48[2], sp40[2], sp38[2], sp30[2], sp28[2], sp20[2], sp18[2], sp10[2], sp08[2];
    s32 n, t;
    s32 func_0204a070(s32, s32);
    M2C_UNK func_0204a0e8(s32, s32), func_0204a08c(s32,s32), script_show_team_won_message(void);

    switch (arg1) {
    case 0:
        script_set_team_state_flag_a(1, 1);
        scripting_macros_set_team_dir_effect_value(0, 1000);
        break;
    case 1:
        {
            s32 temp_r5 = data_0215434c;
            func_02049f14(temp_r5, manual_completion_objective_descriptor(133, 1535), 0);
            temp_r5 = data_0215434c;
            func_02049f14(temp_r5, collect_marked_items_objective_descriptor(135, 0, 9), 1);
            temp_r5 = data_0215434c;
            func_02049f14(temp_r5, collect_marked_items_objective_descriptor(136, 0, 10), 1);
            temp_r5 = data_0215434c;
            func_02049f14(temp_r5, collect_marked_items_objective_descriptor(137, 0, 11), 1);
            temp_r5 = data_0215434c;
            func_02049f14(temp_r5, collect_marked_items_objective_descriptor(138, 0, 12), 1);
            temp_r5 = data_0215434c;
            func_02049f14(temp_r5, collect_marked_items_objective_descriptor(139, 0, 13), 1);
            temp_r5 = data_0215434c;
            func_02049f14(temp_r5, manual_completion_objective_descriptor(140, 1550), 0);
            temp_r5 = data_0215434c;
            func_02049f14(temp_r5, destroy_marked_units_objective_descriptor(142, 0, 14, 20), 1);
            temp_r5 = data_0215434c;
            func_02049f14(temp_r5, destroy_marked_units_objective_descriptor(143, 0, 15, 20), 1);
            temp_r5 = data_0215434c;
            func_02049f14(temp_r5, destroy_marked_units_objective_descriptor(144, 0, 16, 20), 1);
            temp_r5 = data_0215434c;
            func_02049f14(temp_r5, destroy_marked_units_objective_descriptor(145, 0, 17, 20), 1);
            temp_r5 = data_0215434c;
            func_02049f14(temp_r5, destroy_marked_units_objective_descriptor(146, 0, 18, 20), 1);
            temp_r5 = data_0215434c;
            func_02049f14(temp_r5, destroy_marked_units_objective_descriptor(147, 0, 19, 20), 1);
            temp_r5 = data_0215434c;
            func_02049f14(temp_r5, destroy_marked_units_objective_descriptor(148, 0, 20, 20), 1);
            temp_r5 = data_0215434c;
            func_02049f14(temp_r5, destroy_marked_units_objective_descriptor(149, 0, 21, 20), 1);
            temp_r5 = data_0215434c;
            func_02049f14(temp_r5, destroy_marked_units_objective_descriptor(150, 0, 22, 20), 1);
            temp_r5 = data_0215434c;
            func_02049f14(temp_r5, destroy_marked_units_objective_descriptor(151, 0, 23, 20), 1);
            func_02048bec(9);
            func_02048bec(10);
            func_02048bec(11);
            func_02048bec(12);
            func_02048bec(13);
            func_02048bec(14);
            func_02048bec(15);
            func_02048bec(16);
            func_02048bec(17);
            func_02048bec(18);
            func_02048bec(19);
            func_02048bec(20);
            func_02048bec(21);
            func_02048bec(22);
            func_02048bec(23);
            func_020f2a50(sp78, 0, 0);
            func_020e3be4(1535, sp78, 6000);
            func_0204a4c8(data_021543a4, 152, 6500, 0, 0, 0);
            func_0204a4c8(data_021543a4, 132, 500, 0, 0, 0);
        }
        break;
    case 152:
        func_020f2a50(sp70, 0, 0); func_020e3be4(1550, sp70, 4000); break;
    case 135: func_02048d20(9); func_0204a4c8(data_021543a4, 134, 100, 0, 0, 0); break;
    case 136: func_02048d20(10); func_0204a4c8(data_021543a4, 134, 100, 0, 0, 0); break;
    case 137: func_02048d20(11); func_0204a4c8(data_021543a4, 134, 100, 0, 0, 0); break;
    case 138: func_02048d20(12); func_0204a4c8(data_021543a4, 134, 100, 0, 0, 0); break;
    case 139: func_02048d20(13); func_0204a4c8(data_021543a4, 134, 100, 0, 0, 0); break;
    case 134:
        n=0;
        if (func_0204a070(data_0215434c, 135)) n++;
        if (func_0204a070(data_0215434c, 136)) n++;
        if (func_0204a070(data_0215434c, 137)) n++;
        if (func_0204a070(data_0215434c, 138)) n++;
        if (func_0204a070(data_0215434c, 139)) n++;
        if (n==1) { func_0204a0e8(data_0215434c, 133); t=data_0215434c; func_02049f14(t,manual_completion_objective_descriptor(133, 1538),0); func_020f2a50(sp68,0,0); func_020e3be4(1538,sp68,4000); }
        else if (n==2) { func_0204a0e8(data_0215434c, 133); t=data_0215434c; func_02049f14(t,manual_completion_objective_descriptor(133, 1541),0); func_020f2a50(sp60,0,0); func_020e3be4(1541,sp60,4000); }
        else if (n==3) { func_0204a0e8(data_0215434c, 133); t=data_0215434c; func_02049f14(t,manual_completion_objective_descriptor(133, 1544),0); func_020f2a50(sp58,0,0); func_020e3be4(1544,sp58,4000); }
        else if (n==4) { func_0204a0e8(data_0215434c, 133); t=data_0215434c; func_02049f14(t,manual_completion_objective_descriptor(133, 1547),0); func_020f2a50(sp50,0,0); func_020e3be4(1547,sp50,4000); }
        else if (n==5) { func_0204a0e8(data_0215434c, 133); t=data_0215434c; func_02049f14(t,manual_completion_objective_descriptor(133, 1547),0); func_0204a08c(data_0215434c,133); if (func_0204a070(data_0215434c,140)) script_show_team_won_message(); }
        break;
    case 142: func_02048d20(14); func_0204a4c8(data_021543a4, 141, 100, 0, 0, 0); break;
    case 143: func_02048d20(15); func_0204a4c8(data_021543a4, 141, 100, 0, 0, 0); break;
    case 144: func_02048d20(16); func_0204a4c8(data_021543a4, 141, 100, 0, 0, 0); break;
    case 145: func_02048d20(17); func_0204a4c8(data_021543a4, 141, 100, 0, 0, 0); break;
    case 146: func_02048d20(18); func_0204a4c8(data_021543a4, 141, 100, 0, 0, 0); break;
    case 147: func_02048d20(19); func_0204a4c8(data_021543a4, 141, 100, 0, 0, 0); break;
    case 148: func_02048d20(20); func_0204a4c8(data_021543a4, 141, 100, 0, 0, 0); break;
    case 149: func_02048d20(21); func_0204a4c8(data_021543a4, 141, 100, 0, 0, 0); break;
    case 150: func_02048d20(22); func_0204a4c8(data_021543a4, 141, 100, 0, 0, 0); break;
    case 151: func_02048d20(23); func_0204a4c8(data_021543a4, 141, 100, 0, 0, 0); break;
    case 141:
        n=0;
        if (func_0204a070(data_0215434c, 142)) n++;
        if (func_0204a070(data_0215434c, 143)) n++;
        if (func_0204a070(data_0215434c, 144)) n++;
        if (func_0204a070(data_0215434c, 145)) n++;
        if (func_0204a070(data_0215434c, 146)) n++;
        if (func_0204a070(data_0215434c, 147)) n++;
        if (func_0204a070(data_0215434c, 148)) n++;
        if (func_0204a070(data_0215434c, 149)) n++;
        if (func_0204a070(data_0215434c, 150)) n++;
        if (func_0204a070(data_0215434c, 151)) n++;
        if (n==1) { func_0204a0e8(data_0215434c,140); t=data_0215434c; func_02049f14(t,manual_completion_objective_descriptor(140,1553),0); func_020f2a50(sp48,0,0); func_020e3be4(1553,sp48,4000); }
        else if (n==2) { func_0204a0e8(data_0215434c,140); t=data_0215434c; func_02049f14(t,manual_completion_objective_descriptor(140,1556),0); func_020f2a50(sp40,0,0); func_020e3be4(1556,sp40,4000); }
        else if (n==3) { func_0204a0e8(data_0215434c,140); t=data_0215434c; func_02049f14(t,manual_completion_objective_descriptor(140,1559),0); func_020f2a50(sp38,0,0); func_020e3be4(1559,sp38,4000); }
        else if (n==4) { func_0204a0e8(data_0215434c,140); t=data_0215434c; func_02049f14(t,manual_completion_objective_descriptor(140,1562),0); func_020f2a50(sp30,0,0); func_020e3be4(1562,sp30,4000); }
        else if (n==5) { func_0204a0e8(data_0215434c,140); t=data_0215434c; func_02049f14(t,manual_completion_objective_descriptor(140,1565),0); func_020f2a50(sp28,0,0); func_020e3be4(1565,sp28,4000); }
        else if (n==6) { func_0204a0e8(data_0215434c,140); t=data_0215434c; func_02049f14(t,manual_completion_objective_descriptor(140,1568),0); func_020f2a50(sp20,0,0); func_020e3be4(1568,sp20,4000); }
        else if (n==7) { func_0204a0e8(data_0215434c,140); t=data_0215434c; func_02049f14(t,manual_completion_objective_descriptor(140,1571),0); func_020f2a50(sp18,0,0); func_020e3be4(1571,sp18,4000); }
        else if (n==8) { func_0204a0e8(data_0215434c,140); t=data_0215434c; func_02049f14(t,manual_completion_objective_descriptor(140,1574),0); func_020f2a50(sp10,0,0); func_020e3be4(1574,sp10,4000); }
        else if (n==9) { func_0204a0e8(data_0215434c,140); t=data_0215434c; func_02049f14(t,manual_completion_objective_descriptor(140,1577),0); func_020f2a50(sp08,0,0); func_020e3be4(1577,sp08,4000); }
        else if (n==10) { func_0204a0e8(data_0215434c,140); t=data_0215434c; func_02049f14(t,manual_completion_objective_descriptor(140,1577),0); func_0204a08c(data_0215434c,140); if (func_0204a070(data_0215434c,133)) script_show_team_won_message(); }
        break;
    case 140: case 132: break;
    default:
        break;
    }
    user_map_apply_floor_events(arg0, arg1);
}

#pragma thumb on
/* Installs overlay 076's entry-point trampoline as the active overlay handler through
 * overlay_entry_point_set (intended name: ov076_overlay_register; the rename is blocked
 * by a stale DB entry). NOTE (same execution): every other ovNNN registration stub
 * installs its own entry trampoline the same way — only the trampoline address differs
 * (e.g. ov000_overlay_register, ov001_register_entry_point, ov009_register_entry_point). */
void func_ov076_0216ac28(void) {
    overlay_entry_point_set(&ov076_entry_point);
}
