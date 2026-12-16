/* 11 functions from 0x020DDC78 to 0x020DEC40 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on
/* Finish the UI widget transition for `slot` immediately: snap every widget to
 * its target state instead of animating it. Slots 0-2 are three widgets hung off
 * one container; 3-22, 23-31 and 33-63 index the widget tables at UI-state
 * offsets 348, 204 and 300; slot 32 is the single widget at 252+72;
 * slots >= 64 fall through to finish_world_view_widgets (the world-view
 * widget finisher).
 *
 * Same execution: activate_ui_widget_slot uses this exact slot->widget switch
 * but starts animated actions (start_ui_widget / animate_world_view_widgets) where this helper
 * finishes them instantly (finish_ui_widget / finish_world_view_widgets). */
void snap_ui_widget_slot(void *uiState, u32 slot) {
    void finish_ui_widget(int);
    void finish_world_view_widgets(int);
    int *entry;
    int widget;
    switch (slot) {
    case 0:
        finish_ui_widget(**(int **)((char *)*(int *)((char *)uiState + 156) + 12));
        finish_ui_widget(*(int *)((char *)uiState + 440));
        return;
    case 1:
        finish_ui_widget(**(int **)*(int **)((char *)uiState + 156));
        finish_ui_widget(*(int *)((char *)uiState + 428));
        return;
    case 2:
        finish_ui_widget(**(int **)((char *)*(int *)((char *)uiState + 156) + 8));
        finish_ui_widget(*(int *)((char *)uiState + 436));
        return;
    case 3:
    case 4:
    case 5:
    case 6:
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
    case 20:
    case 21:
    case 22:
        entry = *(int **)((char *)*(int *)((char *)uiState + 348) + ((unsigned char)(slot - 3) * 4));
        if (entry && (widget = *entry))
            finish_ui_widget(widget);
        return;
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
        entry = *(int **)((char *)*(int *)((char *)uiState + 204) + ((unsigned char)(slot - 23) * 4));
        if (entry && (widget = *entry))
            finish_ui_widget(widget);
        return;
    case 32:
        entry = *(int **)((char *)*(int *)((char *)uiState + 252) + 72);
        if (entry && (widget = *entry))
            finish_ui_widget(widget);
        return;
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 60:
    case 61:
    case 62:
    case 63:
        entry = *(int **)((char *)*(int *)((char *)uiState + 300) + ((unsigned char)(slot - 33) * 4));
        if (entry && (widget = *entry))
            finish_ui_widget(widget);
        return;
    default:
        finish_world_view_widgets(*(int *)((char *)uiState + 136));
    }
}

void world_view_exit_to_field_menu(void) {
    M2C_UNK input_flip_phase_toggle(M2C_UNK);
    M2C_UNK field_cursor_resolve_camera_mode(void *);
    void *get_query_state();
    void *ui_get_active_context();
    M2C_UNK menu_set_selected_item(void *, s32);
    extern void *gp_field_state;
    void *activeContext;

    /* Leave the world view for the field menu: normalise the input flip phase,
     * recompute the map-follow camera mode from the field cursor when tracking is on,
     * then re-apply the active menu context's cached selected item.
     * SAME EXECUTION: field_apply_pending_origin shares the tracking-guarded
     * camera-mode recompute; there is no whole-function twin. */
    input_flip_phase_toggle(0);
    if (M2C_FIELD(gp_field_state, u8 *, FIELD_CURSOR_TRACKING) != 0) {
        field_cursor_resolve_camera_mode(gp_field_state + FIELD_QUERY_STATE);
    }
    if (M2C_FIELD(get_query_state(), u8 *, QUERY_STATE_ACTIVE) != 0) {
        activeContext = ui_get_active_context();
        menu_set_selected_item(ui_get_active_context(), M2C_FIELD(activeContext, s32 *, UI_MENU_SELECTED_ITEM));
    }
}

void world_view_return_to_field_event(void) {
    s32 get_hud_context();
    void hud_set_effect_state_for_event(s32, M2C_UNK);
    void world_view_exit_to_field_menu();
    s32 is_flag_set(M2C_UNK);

    /* World-view return event: when global flag 36 is set, leave the world view for
     * the field menu and stamp the HUD's event graphic with event 21 (graphic 22).
     * SAME EXECUTION: no whole-function twin; the field-menu exit tail is shared
     * with world_view_top_kind1_item_callback and dialog-event case 627. */
    if (is_flag_set(WV_FLAG_RETURN_TO_FIELD) != 0) {
        world_view_exit_to_field_menu();
        hud_set_effect_state_for_event(get_hud_context(), HUD_EVT_WORLD_VIEW_RETURN);
    }
}

/* World-view focus event (52): rotate the screen's focus index through the
 * current player's primary and alternate selectable units, snap the field cursor
 * onto the unit at that index (offset by half its part shape and clamped to the
 * floor), record it as the selected pair, and advance the index for next time.
 * No other function has this exact execution; field_cursor_move_to shares the
 * cursor snap/clamp tail with the other field-cursor writers in main_020ABEA4.c. */
void world_view_focus_next_unit(void *unused, void *screen) {
    void pair_vec_init(void *, s32);
    void *get_query_state(void);
    void *get_queried_team_ref(void *);
    void *get_other_team_state(void *);
    void collect_units_of_kind(void *, s32, void *);
    void *get_selectable_unit_at_queried_pos(void *);
    s32 has_distinct_parent_ref(void *);
    s32 get_unit_board_pos(void *, s32);
    s32 is_pos_in_field_cursor_bounds(void *, s32);
    s32 get_unit_world_pos(void *, s32);
    void fx_pos_init_from_entity(void *, s32);
    u8 *catalog_get_part_offset(s32);
    void fx_accumulate(void *, void *, void *);
    void make_board_pos(void *, s16, s16);
    s32 floor_get_pixel_width(void *);
    s32 floor_get_pixel_height(void *);
    void field_cursor_move_to(void *);
    void world_view_select_unit(void *);
    void array_entity_ref_slot_00(void *);
    extern void *gp_field_state, *g_current_floor;
    s32 primaryUnits[6];
    s32 alternateUnits[6];
    s32 worldPos[3];
    s16 viewRect[4];
    s32 offX[1];
    s32 accumX[1];
    s32 offY[1];
    s32 accumY[1];
    Vec2b primaryPair;
    Vec2b alternatePair;
    void *unit;
    s32 floorWidth;
    s32 floorHeight;
    s32 primaryCount;
    s32 index;
    s32 altIndex;
    void *fieldState;
    pair_vec_init(primaryUnits, 1);
    pair_vec_init(alternateUnits, 1);
    unit = get_other_team_state(get_queried_team_ref(get_query_state()));
    if (unit) {
        collect_units_of_kind(unit, WORLD_VIEW_KIND_PRIMARY, primaryUnits);
        collect_units_of_kind(unit, WORLD_VIEW_KIND_ALTERNATE, alternateUnits);
        M2C_FIELD(screen, s16 *, WORLD_VIEW_FOCUS_INDEX) = M2C_FIELD(screen, s16 *, WORLD_VIEW_FOCUS_INDEX) % (primaryUnits[2] + alternateUnits[2]);
        unit = 0;
        primaryCount = primaryUnits[2];
        index = M2C_FIELD(screen, s16 *, WORLD_VIEW_FOCUS_INDEX);
        if (index < primaryCount) {
            primaryPair = ((Vec2b *)primaryUnits[1])[index];
            unit = get_selectable_unit_at_queried_pos(&primaryPair);
        } else if ((altIndex = index - primaryCount) < alternateUnits[2]) {
            alternatePair = ((Vec2b *)alternateUnits[1])[altIndex];
            unit = get_selectable_unit_at_queried_pos(&alternatePair);
        }
        if (unit && has_distinct_parent_ref(unit))
            unit = get_selectable_unit_at_queried_pos((u8 *)unit + SIM_ENT_GRID_PAIR);
        if (!unit) {
            array_entity_ref_slot_00(alternateUnits);
            array_entity_ref_slot_00(primaryUnits);
            return;
        }
        fieldState = gp_field_state;
        if (!is_pos_in_field_cursor_bounds(fieldState, get_unit_board_pos(unit, 0))) {
            array_entity_ref_slot_00(alternateUnits);
            array_entity_ref_slot_00(primaryUnits);
            return;
        }
        fx_pos_init_from_entity(worldPos, get_unit_world_pos(unit, 1));
        offX[0] = ((s32)(catalog_get_part_offset(M2C_FIELD(unit, s32 *, SIM_ENT_INFO_PTR))[4] * WORLD_VIEW_TILE_WIDTH_PX) >> 1) << 12;
        fx_accumulate(accumX, &worldPos[1], offX);
        offY[0] = ((s32)(catalog_get_part_offset(M2C_FIELD(unit, s32 *, SIM_ENT_INFO_PTR))[5] * WORLD_VIEW_TILE_HEIGHT_PX) >> 1) << 12;
        fx_accumulate(accumY, &worldPos[2], offY);
        make_board_pos(viewRect, (s16)((worldPos[1] >> 12) - 128), (s16)((worldPos[2] >> 12) - 96));
        if (viewRect[2] < 0)
            viewRect[2] = 0;
        if (viewRect[3] < 0)
            viewRect[3] = 0;
        floorWidth = floor_get_pixel_width(g_current_floor);
        floorHeight = floor_get_pixel_height(g_current_floor);
        if (viewRect[2] + WORLD_VIEW_VIEW_WIDTH_PX > floorWidth)
            viewRect[2] = floorWidth;
        if (viewRect[3] + WORLD_VIEW_VIEW_HEIGHT_PX > floorHeight)
            viewRect[3] = floorHeight;
        field_cursor_move_to(viewRect);
        world_view_select_unit((u8 *)unit + SIM_ENT_UNIT_REF);
    }
    M2C_FIELD(screen, s16 *, WORLD_VIEW_FOCUS_INDEX)++;
    array_entity_ref_slot_00(alternateUnits);
    array_entity_ref_slot_00(primaryUnits);
}

#pragma opt_strength_reduction off
/* Refresh the world-view top screen for the selected board tile: pick the
 * highest-priority unit in selected_positions, cache its board position in the
 * global query position, and dispatch to the setup routine for the unit's kind
 * (or reveal every widget when nothing is selected).
 * NOTE (same execution): the per-kind setups dispatched here share the
 * widget-visibility tail; setup_world_view_unit_kind16 and setup_world_view_unit_kind12 are byte-identical. */
void setup_world_view_for_selected_unit(s32 screen) {
    s32 unit_has_action_type(void *, s32);
    s32 team_state_contains_kind(void *, void *);
    void *get_selected_unit(s32);
    void *get_query_state(void);
    void *get_queried_team_ref(void *);
    void *get_other_team_state(void *);
    s32 sim_dir_effect_ref_is_selectable(void *);
    M2C_UNK mem_fill_bytes(void *, s32, s32);
    void setup_world_view_unit_kind1(s32, void *);
    void setup_world_view_unit_kind7(s32, void *);
    void setup_world_view_unit_kind11(s32, void *);
    void setup_world_view_unit_kind12(s32, void *);
    void setup_world_view_unit_kind16(s32, void *);
    void setup_world_view_build_unit(s32, void *);
    void func_020dc004(s32, void *);
    void show_all_world_view_widgets(s32);
    extern M2C_UNK selected_positions;
    extern M2C_UNK g_selected_board_pos;
    u8 kindPriorities[20];
    void *owner;
    void *bestUnit;
    s32 highPriority;
    void *unit;
    s32 unitKind;
    u32 i;
    u32 bestRank;
    register u8 nextPriority;
    u8 q;
    Vec2b *bestPos;

    if (M2C_FIELD(&selected_positions, s32 *, SELECTED_POS_COUNT) <= 0)
        return;
    highPriority = 0;
    unitKind = 20;
    nextPriority = 1;
    mem_fill_bytes(kindPriorities, highPriority, 20);
    bestUnit = 0;
    kindPriorities[1] = nextPriority++;
    kindPriorities[0] = nextPriority++;
    kindPriorities[11] = nextPriority++;
    kindPriorities[12] = nextPriority;
    kindPriorities[16] = nextPriority;
    kindPriorities[7] = nextPriority + 1;
    bestRank = (u32)bestUnit;
    i = bestRank;
    if ((u32)M2C_FIELD(&selected_positions, s32 *, SELECTED_POS_COUNT) > (i = 0))
        do {
            unit = get_selected_unit(M2C_FIELD(&selected_positions, s32 *, SELECTED_POS_LIST) + (i << 1));
            if (unit) {
                owner = get_other_team_state(get_queried_team_ref(get_query_state()));
                if (owner && !unit_has_action_type(unit, 11) && sim_dir_effect_ref_is_selectable(unit + 228) && team_state_contains_kind(owner, unit + 228) &&
                    (unitKind == 20 || kindPriorities[M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u8 *, 92)] > bestRank)) {
                    unitKind = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, 352), void **, 8), u8 *, 92);
                    bestRank = kindPriorities[unitKind];
                    switch (unitKind) {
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
                        highPriority = 1;
                        break;
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    default:
                        highPriority = 0;
                        break;
                    }
                    bestUnit = unit;
                }
            }
            i++;
        } while ((u32)i < (u32)M2C_FIELD(&selected_positions, s32 *, SELECTED_POS_COUNT));
    if (bestUnit) {
        bestPos = (Vec2b *)(bestUnit + 220);
        ((Vec2b *)&g_selected_board_pos)->x = bestPos->x;
        ((Vec2b *)&g_selected_board_pos)->y = bestPos->y;
        if (unitKind > 1)
            goto dispatch;
        switch (unitKind) {
        case 1:
            goto one;
        default:
            goto fallback;
        }
    dispatch:
        switch (unitKind) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
        case 10:
        case 13:
        case 14:
        case 15:
            break;
        one:
            setup_world_view_unit_kind1(screen, bestUnit);
            return;
        case 7:
            setup_world_view_unit_kind7(screen, bestUnit);
            return;
        case 11:
            setup_world_view_unit_kind11(screen, bestUnit);
            return;
        case 12:
            setup_world_view_unit_kind12(screen, bestUnit);
            return;
        case 16:
            setup_world_view_unit_kind16(screen, bestUnit);
            return;
        }
    fallback:
        if (highPriority)
            setup_world_view_build_unit(screen, bestUnit);
        else
            func_020dc004(screen, bestUnit);
        return;
    } else
        show_all_world_view_widgets(screen);
}

#pragma opt_strength_reduction on
/* Same execution as the original (no other function in the game has this body): the
 * residual difference is only MWCC's callee-saved register / stack-slot assignment
 * (target spill=24, index=28, screen1=32) and e0-vs-160 load scheduling. */
void func_020de1d0(register void *arg0, register void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u8 arg6) {
 void func_020eec98(void *,void *,s32,s32); void func_020eed9c(void *); void func_020eed0c(void *);
 s32 func_020024e8(void *,u32,void *,s32); s32 func_020e3d3c(s32); s32 func_020d9320(void *,void *);
 extern u32 data_0214f19c, data_02157f3c[], data_02151dd8;
 void *func_020e3e08(u32,s32); u32 func_020d85f4(u32,s32,s32);
 s32 func_020332e8(void *,s32,void *); s32 func_0203323c(void *,s32,void *);
 void func_020329b4(void *,void *,s32,s32,s32,s32,s32,s32);
 s32 unit_group_find_member_by_id(void *,u32); u32 unit_info_build_kind_index(void *); s32 catalog_object_get_main_upgrade_ref(void *); s32 catalog_object_get_sub_upgrade_ref(void *);
 u8 desc[36]; u8 used, used2; s32 a,b,other;
 void *unit, *list, *entry, *state, *ui; u32 index;
 list=M2C_FIELD(M2C_FIELD(arg1,void **,352),void **,12);
 used=0; used2=0;
 func_020eec98(desc,&data_0214f19c,5055,1);
 a=3; other=4;
 if (arg6) { a=4; other=3; }
 func_020eed9c(desc);
 func_020024e8(list,arg2,desc,0);
 for(b=0;b<M2C_FIELD(desc,s32 *,8);b++) {
   unit=((void **)M2C_FIELD(desc,void **,4))[b];
   if(arg4<20) {
     if((u32)(arg2-5)<=1) {
       int a3=0, a2=0, a1=0; void *teststate;
       teststate=M2C_FIELD(unit,void **,4);
       if(*(u8 *)((u8 *)teststate+22)==0 && *(u8 *)((u8 *)teststate+23)==0) a1=1;
       if(a1 && *(u8 *)((u8 *)teststate+24)!=0) a2=1;
       if(a2 && *(u8 *)((u8 *)teststate+26)!=0) a3=1;
       if(a3) {
         if(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg1,void **,352),void **,8),u8 *,92)==16) goto valid; else continue;
       } else if(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg1,void **,352),void **,8),u8 *,92)!=12) continue;
     }
     valid:
     if((arg2==16 || arg2==12) && !func_020d9320(arg0,unit)) continue;
     index=(u8)(arg4+used);
     entry=((void **)M2C_FIELD((u8 *)arg0+a*48,void **,204))[index];
     if(func_020e3d3c(arg3+used)) {
       if(arg2!=19 && arg2!=17) {
         void *src, *dst, *src4, *dst4, *object, *screen2, *screen1;
         s32 x1,y1,x2,y2;
         object=M2C_FIELD(entry,void **,0);
         screen1=M2C_FIELD(&data_02157f3c,void **,116);
         screen2=M2C_FIELD((void *)data_02151dd8,void **,144);
         src=func_020e3e08(M2C_FIELD(M2C_FIELD(object,void **,4),u16 *,36),0);
         dst=func_020e3e08(func_020d85f4(M2C_FIELD(M2C_FIELD(unit,void **,4),u16 *,4),0,0),0);
         screen1=M2C_FIELD(screen1,void **,200);
         x1=func_020332e8(src,0,screen2); y1=func_0203323c(src,0,screen2);
         x2=func_020332e8(dst,0,screen1); y2=func_0203323c(dst,0,screen1);
         func_020329b4(screen2,screen1,24,24,(s16)x1,(s16)y1,(s16)x2,(s16)y2);
         M2C_FIELD(src,u8 *,15)=M2C_FIELD(dst,u8 *,15);
         src4=func_020e3e08(M2C_FIELD(M2C_FIELD(object,void **,4),u16 *,36),4);
         dst4=func_020e3e08(func_020d85f4(M2C_FIELD(M2C_FIELD(unit,void **,4),u16 *,4),0,0),4);
         if(src4) { if(dst4) M2C_FIELD(src4,u8 *,15)=M2C_FIELD(dst4,u8 *,15); else M2C_FIELD(src4,u8 *,15)=M2C_FIELD(src,u8 *,15); }
       }
       M2C_FIELD(M2C_FIELD(M2C_FIELD(entry,void **,0),void **,4),u8 *,0)&=~2;
       M2C_FIELD(M2C_FIELD(M2C_FIELD(entry,void **,0),void **,4),void **,20)=(u8 *)arg0+188+a*48;
       M2C_FIELD(entry,void **,4)=unit;
       entry=((void **)M2C_FIELD((u8 *)arg0+other*48,void **,204))[index];
     M2C_FIELD(entry,void **,4)=0;
       used++;
     } else {
       M2C_FIELD(M2C_FIELD(M2C_FIELD(entry,void **,0),void **,4),u8 *,0)|=2;
       M2C_FIELD(entry,void **,4)=0;
       entry=((void **)M2C_FIELD((u8 *)arg0+other*48,void **,204))[index];
     M2C_FIELD(entry,void **,4)=0;
     }
   }
   if(arg5<20) {
     if((u32)(arg2-13)<=1) {
       u16 val;
       if(unit_group_find_member_by_id(M2C_FIELD(M2C_FIELD(arg1,void **,352),void **,12),
 M2C_FIELD(M2C_FIELD(M2C_FIELD(arg1,void **,224),void **,4),u16 *,4)+1) &&
          M2C_FIELD(M2C_FIELD(M2C_FIELD(arg1,void **,224),void **,4),u16 *,4)==M2C_FIELD(M2C_FIELD(unit,void **,4),u16 *,4) &&
          unit_info_build_kind_index(M2C_FIELD(arg1,void **,352))>=2) goto next;
       entry=((void **)M2C_FIELD(arg0,void **,252))[(u8)arg5];
       M2C_FIELD(M2C_FIELD(M2C_FIELD(entry,void **,0),void **,4),u8 *,0)&=~2;
       switch(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg1,void **,224),void **,4),u16 *,4)) {
       case 16: case 17: case 18: ui=M2C_FIELD(entry,void **,0); val=387; M2C_FIELD(M2C_FIELD(ui,void **,4),u16 *,36)=val; if(M2C_FIELD(ui,void **,4)) M2C_FIELD(M2C_FIELD(ui,void **,4),u8 *,0)|=4; break;
       case 36: case 37: case 38: ui=M2C_FIELD(entry,void **,0); val=388; M2C_FIELD(M2C_FIELD(ui,void **,4),u16 *,36)=val; if(M2C_FIELD(ui,void **,4)) M2C_FIELD(M2C_FIELD(ui,void **,4),u8 *,0)|=4; break;
       case 56: case 57: case 58: ui=M2C_FIELD(entry,void **,0); val=389; M2C_FIELD(M2C_FIELD(ui,void **,4),u16 *,36)=val; if(M2C_FIELD(ui,void **,4)) M2C_FIELD(M2C_FIELD(ui,void **,4),u8 *,0)|=4; break;
       case 76: case 77: case 78: ui=M2C_FIELD(entry,void **,0); val=390; M2C_FIELD(M2C_FIELD(ui,void **,4),u16 *,36)=val; if(M2C_FIELD(ui,void **,4)) M2C_FIELD(M2C_FIELD(ui,void **,4),u8 *,0)|=4; break;
       case 96: case 97: case 98: ui=M2C_FIELD(entry,void **,0); val=391; M2C_FIELD(M2C_FIELD(ui,void **,4),u16 *,36)=val; if(M2C_FIELD(ui,void **,4)) M2C_FIELD(M2C_FIELD(ui,void **,4),u8 *,0)|=4; break;
       case 116: case 117: case 118: ui=M2C_FIELD(entry,void **,0); val=392; M2C_FIELD(M2C_FIELD(ui,void **,4),u16 *,36)=val; if(M2C_FIELD(ui,void **,4)) M2C_FIELD(M2C_FIELD(ui,void **,4),u8 *,0)|=4; break;
       }
       M2C_FIELD(entry,void **,4)=unit;
     } else {
       entry=((void **)M2C_FIELD(arg0,void **,252))[(u8)(arg5+used2*2)];
       if(catalog_object_get_main_upgrade_ref(unit)) {
         state=M2C_FIELD(M2C_FIELD(entry,void **,0),void **,4);
         M2C_FIELD(state,u8 *,0)&=~2; M2C_FIELD(entry,void **,4)=unit;
         entry=((void **)M2C_FIELD(arg0,void **,252))[(u8)(arg5+1+used2*2)];
         if(catalog_object_get_sub_upgrade_ref(unit)) { M2C_FIELD(M2C_FIELD(M2C_FIELD(entry,void **,0),void **,4),u8 *,0)&=~2; M2C_FIELD(entry,void **,4)=unit; }
         else M2C_FIELD(M2C_FIELD(M2C_FIELD(entry,void **,0),void **,4),u8 *,0)|=2;
         used2++;
       } else { state=M2C_FIELD(M2C_FIELD(entry,void **,0),void **,4); M2C_FIELD(state,u8 *,0)|=2; }
     }
   }
 next:
   if(arg2==17 || arg2==18) break;
 }
 func_020eed0c(desc);
}
/* Same execution as the original; only Thumb register allocation / instruction scheduling differs. */
void func_020de688(void *arg0) {
s32 is_flag_set(s32); s32 user_list_set_disabled(void*); s32 func_020ea4b0(void*); void user_list_set_enabled(void*); void world_view_group_marker_gfx_refresh(void*,void*,void*,s32,s32);
u32 found; u32 state; void *base; s32 state2; void *cur; void *idxBase; void *list; u32 i; u32 j; s32 flag; u32 zero;
cur = (u8*)arg0 + 188;
base = arg0;
idxBase = arg0;
list = (u8*)arg0 + 624;
i = 0;
found = 0;
state = 0;
zero = 0;
for (; i < 5; i++) {
    switch (i) {
    case 0:
        state = (is_flag_set(34) == 0) ? 1 : zero;
        break;
    case 1:
        state = (is_flag_set(33) == 0) ? 1 : zero;
        break;
    case 2:
        state = (is_flag_set(35) == 0) ? 1 : zero;
        break;
    case 3:
    case 4:
        user_list_set_disabled((u8*)arg0 + 332);
        state = (is_flag_set(32) == 0) ? 1 : zero;
        break;
    }
    user_list_set_disabled(cur);
    for (j = 0; j < (u8)*(u32*)((u8*)base + 208); j++) {
        if (func_020ea4b0(*(void**)(((void**)*(void**)((u8*)base + 204))[(u8)j])) == 0)
            found++;
    }
    if (i == 4) {
        void *p = *(void**)(*(void**)((u8*)*(void**)((u8*)arg0 + 156) + 12));
        s32 span;
        void *q;
        if (p) {
            q = *(void**)((u8*)p + 4);
            if (q) {
                s16 hi = *(s16*)((u8*)q + 8);
                s16 lo = *(s16*)((u8*)q + 4);
                span = hi - lo;
            } else
                span = 0;
            if ((u16)span == 48 && func_020ea4b0(*(void**)((u8*)arg0 + 440)) == 0) {
                void *it = *(void**)((u8*)idxBase + 428);
                *(u8*)*(void**)((u8*)it + 4) = *(u8*)*(void**)((u8*)it + 4) & ~2;
            } else
                goto do_or;
        } else
            goto do_or;
        goto done;
    do_or: {
            void *it = *(void**)((u8*)idxBase + 428);
            *(u8*)*(void**)((u8*)it + 4) = *(u8*)*(void**)((u8*)it + 4) | 2;
        }
    done:
        user_list_set_enabled((u8*)arg0 + 332);
    } else if (found >= 1 && state != 0) {
        void *it;
        void *it2;
        it = *(void**)((u8*)*(void**)((u8*)arg0 + 156) + (u8)i * 4);
        *(u8*)*(void**)(*(void**)it + 4) = *(u8*)*(void**)(*(void**)it + 4) | 2;
        it2 = *(void**)((u8*)idxBase + 428);
        *(u8*)*(void**)((u8*)it2 + 4) = *(u8*)*(void**)((u8*)it2 + 4) | 2;
    } else {
        void *it;
        void *it2;
        it = *(void**)((u8*)*(void**)((u8*)arg0 + 156) + (u8)i * 4);
        *(u8*)*(void**)(*(void**)it + 4) = *(u8*)*(void**)(*(void**)it + 4) & ~2;
        it2 = *(void**)((u8*)idxBase + 428);
        *(u8*)*(void**)((u8*)it2 + 4) = *(u8*)*(void**)((u8*)it2 + 4) & ~2;
        user_list_set_enabled(cur);
    }
    *(u8*)((u8*)base + 188) = 1;
    flag = 0;
    switch (i) {
    case 0: state2 = 160; break;
    case 1: state2 = 161; break;
    case 2: state2 = 163; break;
    case 3: state2 = 162; flag = 1; break;
    case 4: state2 = 162; flag = 1; break;
    }
    world_view_group_marker_gfx_refresh(list, cur, *(void**)((u8*)idxBase + 428), state2, flag);
    cur = (u8*)cur + 48;
    base = (u8*)base + 48;
    idxBase = (u8*)idxBase + 4;
    list = (u8*)list + 56;
}
}
void world_view_sweep_stalled_marker_groups(void *screen) {
    void *screenRef;
    void *groupBase;
    void *row;
    void *group;
    u32 i;
    u8 *selFlags;

    /* Sweeps the world-view groups whose selected-unit row is still rebuilding
     * (busy flag clear) and whose marker group is not enabled, marking the screen's
     * selection flags dirty before each sweep.
     * NOTE (same execution): the stride-48/56 row/group walk repeats the loop in
     * user_world_view_screen_slot_09; the gate and helper called differ, so there
     * is no byte-identical whole-function twin. */
    screenRef = screen;
    i = 0;
    row = screen;
    groupBase = screen;
    group = (u8 *)screen + WORLD_VIEW_GROUPS;
    for (; i < WORLD_VIEW_GROUP_COUNT; i++) {
        if ((M2C_FIELD(row, u8 *, WV_ROW_BUSY_OFFSET) == 0) && (M2C_FIELD(groupBase, s32 *, WORLD_VIEW_GROUPS) != 1)) {
            selFlags = M2C_FIELD(screenRef, u8 **, WV_SEL_FLAG_OBJ);
            if (selFlags != NULL) {
                *selFlags |= WV_SEL_DIRTY;
            }
            world_view_group_marker_sweep(group);
        }
        row = (u8 *)row + WORLD_VIEW_UNIT_ROW_STRIDE;
        groupBase = (u8 *)groupBase + WORLD_VIEW_GROUP_STRIDE;
        group = (u8 *)group + WORLD_VIEW_GROUP_STRIDE;
    }
}

/* Look up the marker id for a world-view list entry: groups 0 and 3 have
 * per-slot tables, group 1 always uses id 33, group 2 marks only the special
 * slot 37 and group 4 has no markers.  Slots without an entry yield the default
 * WORLD_VIEW_NO_MARKER id, which callers use to grey the entry out.
 * NOTE (same execution): no byte-for-byte twin of this table lookup is known. */
s32 world_view_entry_marker_id(u32 screen, u32 groupIndex, s32 entryIndex) {
    s32 markerId = WORLD_VIEW_NO_MARKER;
    switch (groupIndex) {
    case 0:
        switch (entryIndex) {
        case 0:
            markerId = 24;
            break;
        case 1:
            markerId = 27;
            break;
        case 2:
            markerId = 30;
            break;
        case 3:
            markerId = 20;
            break;
        case 4:
        case 5:
            markerId = 26;
            break;
        case 6:
            markerId = 29;
            break;
        case 7:
            markerId = 22;
            break;
        case 8:
            markerId = 21;
            break;
        case WORLD_VIEW_NO_MARKER:
            markerId = 34;
            break;
        }
        break;
    case 1:
        markerId = 33;
        break;
    case 2:
        if (entryIndex == WORLD_VIEW_NO_MARKER)
            markerId = 35;
        break;
    case 4:
        break;
    case 3:
        switch (entryIndex) {
        case 0:
            markerId = 1;
            break;
        case 1:
            markerId = 7;
            break;
        case 2:
            markerId = 6;
            break;
        case 3:
            markerId = 5;
            break;
        case 4:
            markerId = 2;
            break;
        case 5:
            markerId = 3;
            break;
        case 6:
            markerId = 10;
            break;
        case 7:
            markerId = 4;
            break;
        case 8:
            markerId = 0;
            break;
        case 9:
            markerId = 8;
            break;
        case 10:
            markerId = 9;
            break;
        case 11:
            markerId = 11;
            break;
        case 12:
            markerId = 13;
            break;
        case 13:
            markerId = 12;
            break;
        case 14:
            markerId = 14;
            break;
        case 15:
            markerId = 15;
            break;
        case 16:
            markerId = 16;
            break;
        case 17:
            markerId = 17;
            break;
        case 18:
            markerId = 18;
            break;
        case 19:
            markerId = 19;
            break;
        case WORLD_VIEW_NO_MARKER:
            markerId = 32;
            break;
        }
        break;
    }
    return markerId;
}

void user_world_view_screen_slot_11(void *screen) {
    s32 GetTextBuffer();
    M2C_UNK AddText(s32, s32);
    s32 text_line_effect_create(M2C_UNK);
    s32 unpause_game_result_event_create(M2C_UNK);
    M2C_UNK user_screen_slot_11_deactivate(void *);
    s32 textBuffer;
    s32 textBuffer_2;

    /* Flush the latched scene/map status-text effects into GetTextBuffer/AddText,
     * clear their flags, run the shared achievements slot_11 handler and mark the
     * text as shown.  NOTE (same execution): the two text-effect pairs are shared
     * with field_map_ui_add_scene_reload_text, field_map_ui_add_map_reload_text,
     * field_map_ui_add_texture_reload_text and field_view_menu_add_text_entry; the trailing
     * user_screen_slot_11_deactivate call is shared with the other slot_NN builders. */
    if (M2C_FIELD(screen, u8 *, WORLD_VIEW_TEXT_PENDING_SCENE) != 0) {
        textBuffer = GetTextBuffer();
        AddText(textBuffer, text_line_effect_create(0));
        M2C_FIELD(screen, u8 *, WORLD_VIEW_TEXT_PENDING_SCENE) = 0U;
    }
    if (M2C_FIELD(screen, u8 *, WORLD_VIEW_TEXT_PENDING_MAP) != 0) {
        textBuffer_2 = GetTextBuffer();
        AddText(textBuffer_2, unpause_game_result_event_create(1));
        M2C_FIELD(screen, u8 *, WORLD_VIEW_TEXT_PENDING_MAP) = 0U;
    }
    user_screen_slot_11_deactivate(screen);
    M2C_FIELD(screen, s8 *, WORLD_VIEW_TEXT_SHOWN) = 1;
}

#pragma optimization_level 3
void *init_world_view_top_screen(void *arg0) {
    s32 func_020097f8();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    M2C_UNK palette_ref_block_init(void *);
    M2C_UNK lerp_object_init(void *);
    M2C_UNK refresh_world_view_top_screen(void *);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK item_object_install_text(void *, M2C_UNK *);
    M2C_UNK func_020f1710(M2C_UNK *, M2C_UNK *);
    M2C_UNK func_020f177c(void *);
    M2C_UNK func_020f187c(M2C_UNK *);
    M2C_UNK mem_fill_bytes(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK data_02143fb0;
    extern M2C_UNK g_user_screen_slots_vtable;
    extern M2C_UNK data_0214f234;
    extern M2C_UNK data_0214f254;
    extern M2C_UNK world_view_top_screen_event_handler;
    extern M2C_UNK world_view_top_resolve_unit_action;
    M2C_UNK sp8[3];
    void *temp_r3;

    item_object_base_init(arg0, 93, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &g_user_screen_slots_vtable;
    M2C_FIELD(arg0, s32 *, 104) = 0;
    M2C_FIELD(arg0, s32 *, 108) = 0;
    M2C_FIELD(arg0, s32 *, 112) = 0;
    M2C_FIELD(arg0, s32 *, 100) = 6;
    M2C_FIELD(arg0, s32 *, 116) = 6;
    M2C_FIELD(arg0, s32 *, 120) = 0;
    M2C_FIELD(arg0, s32 *, 124) = 0;
    M2C_FIELD(arg0, s8 *, 140) = 0;
    M2C_FIELD(arg0, s8 *, 141) = 0;
    M2C_FIELD(arg0, s8 *, 142) = 0;
    M2C_FIELD(arg0, s8 *, 143) = 0;
    M2C_FIELD(arg0, s8 *, 144) = 0;
    M2C_FIELD(arg0, s32 *, 148) = 551;
    M2C_FIELD(arg0, s32 *, 156) = 0;
    M2C_FIELD(arg0, s32 *, 160) = 0;
    M2C_FIELD(arg0, s32 *, 164) = 0;
    M2C_FIELD(arg0, s32 *, 168) = 0;
    M2C_FIELD(arg0, s32 *, 172) = 0;
    M2C_FIELD(arg0, s32 *, 176) = 0;
    M2C_FIELD(arg0, s32 *, 180) = 0;
    M2C_FIELD(arg0, s32 *, 184) = 0;
    palette_ref_block_init(arg0 + 188);
    M2C_FIELD(arg0, s32 *, 200) = 0;
    func_020f177c(arg0 + 204);
    M2C_FIELD(arg0, s32 *, 216) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 224) = &g_list_item_vtable;
    temp_r3 = arg0 + 224;
    M2C_FIELD(temp_r3, s32 *, 4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 224) = &data_02143fb0;
    M2C_FIELD(temp_r3, s32 *, 8) = 0;
    lerp_object_init(arg0 + 236);
    lerp_object_init(arg0 + 276);
    M2C_FIELD(arg0, s32 *, 316) = 0;
    M2C_FIELD(arg0, s32 *, 320) = 0;
    M2C_FIELD(arg0, s32 *, 324) = 0;
    M2C_FIELD(arg0, s32 *, 328) = 0;
    M2C_FIELD(arg0, s32 *, 332) = 0;
    M2C_FIELD(arg0, s32 *, 336) = 0;
    M2C_FIELD(arg0, s32 *, 340) = 0;
    M2C_FIELD(arg0, s32 *, 344) = 0;
    M2C_FIELD(arg0, s32 *, 348) = 0;
    M2C_FIELD(arg0, s32 *, 352) = 0;
    M2C_FIELD(arg0, s32 *, 356) = 0;
    M2C_FIELD(arg0, s32 *, 360) = 0;
    M2C_FIELD(arg0, s32 *, 364) = 0;
    M2C_FIELD(arg0, s32 *, 368) = 0;
    mem_fill_bytes(arg0 + 60, 0, 40);
    func_020f1710(sp8, &data_0214f234);
    item_object_install_text(arg0, sp8);
    func_020f187c(sp8);
    refresh_world_view_top_screen(arg0);
    M2C_FIELD(arg0, M2C_UNK **, 56) = &world_view_top_resolve_unit_action;
    M2C_FIELD(arg0, s32 *, 128) = create_menu_entry(func_020097f8(), 19, &world_view_top_screen_event_handler, arg0, &data_0214f254, 110);
    M2C_FIELD(arg0, s32 *, 132) = create_menu_entry(func_020097f8(), 21, &world_view_top_screen_event_handler, arg0, &data_0214f254, 118);
    M2C_FIELD(arg0, s32 *, 136) = create_menu_entry(func_020097f8(), 15, &world_view_top_screen_event_handler, arg0, &data_0214f254, 126);
    return arg0;
}
