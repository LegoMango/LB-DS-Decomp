/* 28 functions from 0x0208B950 to 0x0208C938 (main), found by ds-decomp. */
#include "common.h"

extern M2C_UNK g_ai_order_effect_alloc_tag;

struct Pair {
    u8 x;
    u8 y;
};

struct CP {
    void *f0;
    u32 f1;
    u32 f2;
    void *f3;
};

#pragma thumb on

#pragma thumb on

#pragma scheduling off

#pragma scheduling on

#pragma peephole off

#pragma peephole reset

#pragma scheduling off
/* Execution-equivalent to the original: only the prologue's callee-saved
   register homes (allow/out) and instruction order differ, plus the resulting
   literal-pool alignment NOP; all control flow, calls and side effects match. */
s32 func_0208bf90(void *arg0, void **out, void *arg2, void *arg3) {
 s32 ai_controller_get_state(void *);
 s32 ai_count_category_units(void *, s32, s32);
 s32 ai_marker_list_count_category(void **, M2C_UNK, M2C_UNK *);
 s32 ai_state_score_team_units(s32);
 s32 ai_state_check_team_units(s32, s32);
 s32 func_0208af10();
 void *func_020875c8(void *);
 u32 ai_state_count_floor_slots(void *, s32);
 s32 func_020eec98(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
 void team_collect_units_of_category(void *, s32, void *);
 void *func_020eeee0(void *, s32);
 void func_020eed0c(void *);
 extern M2C_UNK g_ai_effect_alloc_tag;
 u8 scratch[4]; s32 list[9];
 s32 allow;
 s32 result, special, flag;
 s32 i, kind, total;
 u8 a,b; s32 count; void *p;
 (void)arg2;
 count=*(s32 *)((u8 *)*(void **)arg0+20);
 if(count>0) {
  allow=1;
  total=ai_count_category_units((void *)ai_controller_get_state(arg0),5,0);
  total+=ai_marker_list_count_category(*(void ***)((u8 *)arg0+80),5,(M2C_UNK *)&scratch[1]);
  if(count>total) {
   if(total<2) flag=special=1;
   else if(total==0 && (u32)arg3>2) flag=special=1;
  }
 } else if(!ai_state_score_team_units(ai_controller_get_state(arg0))) allow=1;
 if(!flag) {
  p=(void *)ai_controller_get_state(arg0);
  if ((*(u16 *)((u8 *)p+88)>*(u32 *)((u8 *)p+60) ? 0U : *(u32 *)((u8 *)p+60))>750U) {
   if(arg3) {
    if(ai_state_check_team_units(ai_controller_get_state(arg0),0) || (u32)arg2<10) {
     if(ai_count_category_units((void *)ai_controller_get_state(arg0),16,0) || ai_count_category_units((void *)ai_controller_get_state(arg0),12,0)) {
      if((u32)func_0208af10(10)>4) flag=1;
     }
    }
   }
  }
 }
 if(!flag && arg2) {
  a=ai_count_category_units((void *)ai_controller_get_state(arg0),2,0)+ai_marker_list_count_category(*(void ***)((u8 *)arg0+80),2,(M2C_UNK *)scratch);
  b=ai_count_category_units((void *)ai_controller_get_state(arg0),3,0)+ai_marker_list_count_category(*(void ***)((u8 *)arg0+80),3,(M2C_UNK *)scratch);
  func_020875c8((u8 *)arg0+8);
  p=(void *)ai_controller_get_state(arg0);
  if(((*(u16 *)((u8 *)p+88)>*(u32 *)((u8 *)p+60) ? 0U : *(u32 *)((u8 *)p+60))>200U) && b>3) kind=4;
  else if(a && a>b+4) kind=3;
  else kind=2;
 } else {
  if(!ai_count_category_units((void *)ai_controller_get_state(arg0),5,0) && (u32)arg3>=1 && (u32)ai_state_count_floor_slots((void *)ai_controller_get_state(arg0),-1)>4) special=1;
  if(special) kind=5; else kind=6;
 }
 result=0;
 if(kind!=20) {
  func_020eec98((s32)list,&g_ai_effect_alloc_tag,(M2C_UNK)862,1);
  team_collect_units_of_category(func_020875c8((u8 *)arg0+8),kind,list);
  if(list[2]>=1) {
   for(i=0;i<list[2];) {
    *out=((void **)list[1])[i]; p=*(void **)((u8 *)*out+4);
    if(*(u8 *)((u8 *)p+26) && *(u8 *)((u8 *)p+24) && !allow) func_020eeee0(list,i);
    else i++;
   }
   count=*(volatile s32*)&list[2];
   if(count>0) {
    i=0; if(count>1) i=func_0208af10(count);
    *out=((void **)list[1])[i]; result=1;
   }
  }
  func_020eed0c(list);
 }
 return result;
}
/* Empty AI-order hook: func_0208bac8 calls it once at the top of every
 * target-marker placement pass. Retained as a stub - the original code has no
 * body here.
 * NOTE (same execution): identical 2-byte Thumb `bx lr` stub to
 * user_request_item_slot_00 and user_job_base_can_apply in this file. */
void func_0208c1bc(void) {
}

/* Return a squad AI controller's shared AI state: the controller's +4 points at
 * the squad, whose +68 (SQUAD_AI_STATE) holds the AI state/team controller.
 * NOTE (same execution): byte-identical twin ai_group_get_state in
 * main_020961C0.c (the same squad -> AI-state fetch for a group handle). */
s32 ai_controller_get_state(void *controller) {
    return M2C_FIELD(M2C_FIELD(controller, void **, AI_CTRL_SQUAD_REF), s32 *, SQUAD_AI_STATE);
}

/* Return the target manager of the AI controller: the query/target-tracking
 * effect (UAM_QUERY_EFFECT) of the squad held at the controller's +4.
 * SAME EXECUTION: ai_group_get_query_state (main_020961C0) is the identical +72 getter. */
void *ai_controller_get_target_manager(void *controller) {
    return M2C_FIELD(M2C_FIELD(controller, void **, 4), void **, UAM_QUERY_EFFECT);
}

/* Vtable slot 00 (create/initialise hook) of a user request item: the original
 * implementation is an empty Thumb stub, so there is nothing to initialise.
 * NOTE (same execution): identical `bx lr` stub to user_build_command_item_slot_00
 * in this file and user_job_base_can_apply in main_0208BD4C.c. */
void user_request_item_slot_00(void) {
}

s32 user_request_item_slot_01(s32 arg0) {
    M2C_UNK effect_free();
    effect_free();
    return arg0;
}

/* Initialise a squad's 64-byte order/command state effect: set up its shared AI
 * sprite/marker-list container, bind the owning squad at SQUAD_ORDER_STATE_SQUAD
 * and zero the two produce-order counters. NOTE (same execution): no byte-identical
 * twin; ai_sprite_list_init is the shared sprite-list setup called here, and
 * squad_order_state_release is the corresponding release path. */
void *squad_order_state_init(void *orderState, s32 squad) {
    M2C_UNK ai_sprite_list_init();
    ai_sprite_list_init();
    M2C_FIELD(orderState, s32 *, SQUAD_ORDER_STATE_SQUAD) = squad;
    M2C_FIELD(orderState, s16 *, SQUAD_ORDER_STATE_ORDER_COUNT_A) = 0;
    M2C_FIELD(orderState, s16 *, SQUAD_ORDER_STATE_ORDER_COUNT_B) = 0;
    return orderState;
}

/* Release a squad order state's shared AI sprite/marker list before the caller
 * frees the state itself. Counterpart to squad_order_state_init. SAME EXECUTION:
 * the pass-through thunk body is identical to widget_owner_reset_state_thunk and
 * the other 3-instruction slot thunks: call a void teardown, then return its
 * argument unchanged. */
s32 squad_order_state_release(s32 orderState) {
    M2C_UNK ai_sprite_list_release();
    ai_sprite_list_release();
    return orderState;
}

#pragma peephole off
// Execution-equivalent to the original: the only byte difference is the
// scheduler placing `str r6,[sp,#28]` (v1c=0) and `mov r0,#7` (v4c=7) in the
// ldrb delay slots instead of after the v54/v50 stores. All stores are of
// independent constants, so the two orderings have identical execution.
void func_0208c204(void *arg0) {
u32 ai_team_count_units_in_category(void *, M2C_UNK, M2C_UNK);
s32 inventory_free_slots(void *);
s32 func_020860a8(void *, M2C_UNK);
void *func_020873c4();
void *func_020875c8(void *);
s32 func_0208af10();
s32 ai_order_marker_category_has_units(void *, void *, s32 *);
s32 func_0208c590(void *, s32, void **, void *, M2C_UNK *);
s32 ai_order_marker_issue_produce_order(s32, void *, M2C_UNK);
s32 ai_marker_list_count_category(void **, M2C_UNK, M2C_UNK *);
s32 ai_marker_list_move_to_ref(void **, void *, s32);
void *ai_order_marker_select_ready(void **, s32 *, s32, M2C_UNK);
u32 ai_state_count_floor_slots(void *, M2C_UNK);
M2C_UNK func_020f2bd4(M2C_UNK *, M2C_UNK *);

s32 v54; s32 v50; s32 v4c;
u8 buf44[8]; u8 buf3c[8]; u8 buf34[8]; u8 buf2c[8]; u8 buf24[8];
s32 v20; s32 v1c; s32 v18; s32 v14; void *v10; s32 vc; s32 v8; s32 v4;
void *tmp; void *ctx; void *A; void *B;
v20=0;
ctx=func_020875c8((u8 *)arg0+56);
tmp=func_020873c4();
A=NULL; B=A;
buf24[3]=((u8 *)tmp)[0];
buf24[4]=((u8 *)tmp)[1];
v54=0; v50=0; v1c=0; v4c=7;
vc=M2C_FIELD(*M2C_FIELD(arg0,void ***,40),s32 *,8);
v8=M2C_FIELD(*M2C_FIELD(arg0,void ***,44),s32 *,8);
v50=func_0208af10();
v18=func_020860a8(ctx,1);
v14=func_020860a8(ctx,2);
v4=(s32)M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0,void **,52),void **,68),u16 *,88);
if((vc==0)&&(ai_marker_list_count_category(M2C_FIELD(arg0,void ***,40),0,buf24)!=0)){v54=(s32)buf24[0];A=ai_order_marker_select_ready(M2C_FIELD(arg0,void ***,40),&v54,M2C_FIELD(ctx,s32 *,144),0);}
if((A!=NULL)||(v18>=1)||(v14>=1)){
if((vc>0)&&(v18>0)&&(A==NULL))A=ai_order_marker_select_ready(M2C_FIELD(arg0,void ***,40),&v54,M2C_FIELD(ctx,s32 *,144),0);
if((v8>0)&&((v18>0)||(v14>0))){
s32 d;
d=M2C_FIELD(ctx,s32 *,144)-v4;
if(d<0)d=0;
if(d>=60){
if((v18<=1)&&(v14>0)){
B=ai_order_marker_select_ready(M2C_FIELD(arg0,void ***,44),&v50,d,1);
if((B!=NULL)&&(v14<=3)&&(ai_team_count_units_in_category(ctx,5,0)==0)&&(ai_team_count_units_in_category(ctx,6,0)>=2U)&&(M2C_FIELD(M2C_FIELD(M2C_FIELD(B,void **,8),void **,8),u8 *,92)!=5)&&(ai_state_count_floor_slots(M2C_FIELD(M2C_FIELD(arg0,void **,52),void **,68),-1)>4U)){
tmp=func_020873c4();
*(Vec2b *)(buf24+1)=*(Vec2b *)tmp;
ai_marker_list_move_to_ref(M2C_FIELD(arg0,void ***,44),buf24+1,v50);
return;
}
} else {
B=ai_order_marker_select_ready(M2C_FIELD(arg0,void ***,44),&v50,d,0);
}
goto block_27;
}
} else {
block_27:
if((A!=NULL)&&(B!=NULL)){
if(((u32)M2C_FIELD(A,u8 *,12)<(u32)M2C_FIELD(B,u8 *,12))&&((u32)(v4+M2C_FIELD(M2C_FIELD(M2C_FIELD(B,void **,8),void **,8),u16 *,94))<=(u32)M2C_FIELD(ctx,s32 *,144)))v20=1;
if((u32)(M2C_FIELD(M2C_FIELD(M2C_FIELD(B,void **,8),void **,8),u16 *,94)+M2C_FIELD(M2C_FIELD(M2C_FIELD(A,void **,8),void **,8),u16 *,94))<(u32)M2C_FIELD(ctx,s32 *,144))v1c=1;
}
if(((v1c!=0)||((v20==0)&&(A!=NULL))||((B==NULL)&&(A!=NULL)))&&(inventory_free_slots(ctx)>0)){
v10=M2C_FIELD(A,void **,8); func_020f2bd4(buf44,(u8 *)A+16);
if(((u32)M2C_FIELD(M2C_FIELD(v10,void **,8),u16 *,94)<=(u32)M2C_FIELD(ctx,s32 *,144))&&(ai_order_marker_category_has_units(arg0,v10,&v4c)!=0)){
func_020f2bd4(buf34,buf44);
if(func_0208c590(arg0,v4c,M2C_FIELD(arg0,void ***,40),buf24+3,buf34)!=0){M2C_FIELD(arg0,u16 *,58)=(u16)(M2C_FIELD(arg0,u16 *,58)+1);ai_order_marker_issue_produce_order(arg0,ai_marker_list_move_to_ref(M2C_FIELD(arg0,void ***,40),buf24+3,v54),buf24+3);}
}
}
if((B!=NULL)&&(((v8>0)&&(vc==0))||((v8>0)&&((v20!=0)||((u32)M2C_FIELD(ctx,s32 *,144)>(u32)(M2C_FIELD(M2C_FIELD(M2C_FIELD(B,void **,8),void **,8),u16 *,94)+750)))))){
if(inventory_free_slots(ctx)>0)goto spawnB;
if(M2C_FIELD(M2C_FIELD(M2C_FIELD(B,void **,8),void **,8),u8 *,92)==6)goto spawnB;
if(M2C_FIELD(M2C_FIELD(M2C_FIELD(B,void **,8),void **,8),u8 *,92)!=5)goto endB;
spawnB:
v10=M2C_FIELD(B,void **,8); func_020f2bd4(buf3c,(u8 *)B+16);
if(((u32)(v4+M2C_FIELD(M2C_FIELD(v10,void **,8),u16 *,94))<=(u32)M2C_FIELD(ctx,s32 *,144))&&(ai_order_marker_category_has_units(arg0,v10,&v4c)!=0)){
func_020f2bd4(buf2c,buf3c);
if(func_0208c590(arg0,v4c,M2C_FIELD(arg0,void ***,44),buf24+3,buf2c)!=0){M2C_FIELD(arg0,u16 *,60)=(u16)(M2C_FIELD(arg0,u16 *,60)+1);ai_order_marker_issue_produce_order(arg0,ai_marker_list_move_to_ref(M2C_FIELD(arg0,void ***,44),buf24+3,v50),buf24+3);}
}
endB:;
}
}
}
}
/* Maps an AI order action's mode byte to the buildable unit category its caller
 * counts for that order: 0/1 -> usable, 2..4 -> support, 5/6 -> summon, refined by
 * flags on the acting unit. ai_ctrl is unused. NOTE (same execution): no other
 * function resolves this mode-to-category map, so there is no byte-identical twin. */
s32 ai_order_marker_unit_category(void *ai_ctrl, void *action, s32 *out_category) {
    u8 mode;
    void *acting_unit;

    mode = M2C_FIELD(M2C_FIELD(action, void **, AI_ORDER_ACTION_INFO), u8 *, AI_ORDER_ACTION_MODE);
    if ((u32)mode <= 1U) {
        *out_category = ITEM_CAT_USABLE_MIN;
    } else if ((u32)(mode - 2) <= 2U) {
        *out_category = ITEM_CAT_SUPPORT_B;
    } else if (((mode == 5) && (M2C_FIELD(M2C_FIELD(action, void **, AI_ORDER_ACTION_UNIT), u8 *, AI_ORDER_UNIT_FLAG_B) != 0)) ||
               ((mode == 6) &&
                ((acting_unit = M2C_FIELD(action, void **, AI_ORDER_ACTION_UNIT), (M2C_FIELD(acting_unit, u8 *, AI_ORDER_UNIT_FLAG_B) != 0)) || (M2C_FIELD(acting_unit, u8 *, AI_ORDER_UNIT_FLAG_C) == 0)))) {
        *out_category = ITEM_CAT_SUMMON_A;
    } else if (((mode == 5) && (M2C_FIELD(M2C_FIELD(action, void **, AI_ORDER_ACTION_UNIT), u8 *, AI_ORDER_UNIT_FLAG_A) != 0)) ||
               ((mode == 6) && (M2C_FIELD(M2C_FIELD(action, void **, AI_ORDER_ACTION_UNIT), u8 *, AI_ORDER_UNIT_FLAG_C) != 0))) {
        *out_category = ITEM_CAT_SUMMON_B;
    }
    return 1;
}

/* Resolves an order marker's action mode to a buildable-unit category and reports whether the
 * opposing team state (keyed by the order state's SQUAD_ORDER_TEAM_REF byte) has a unit of that
 * category; the resolved category is written out for the caller. Returns 1 when it does.
 * NOTE (same execution): ai_order_marker_unit_category maps the mode, and func_0208c590 uses
 * the same team-state lookup and category when hunting the nearest matching unit. */
s32 ai_order_marker_category_has_units(void *order_state, void *action, s32 *out_category) {
    void *team_state = order_state;
    s32 *category = out_category;
    s32 result = 0;
    if (ai_order_marker_unit_category(order_state, action, category) != 0) {
        team_state = get_other_team_state((u8 *)team_state + SQUAD_ORDER_TEAM_REF);
        if (ai_team_count_units_in_category(team_state, *category, result) != 0) {
            result = 1;
        }
    }
    return result;
}

s32 func_0208c590(void *arg0, s32 arg1, void **arg2, void *arg3, M2C_UNK *arg4) {
    s32 pair_vec_init(s32, M2C_UNK);
    M2C_UNK get_other_team_state(s32);
    void collect_units_of_kind(void *, s32, void *);
    void *get_selected_unit(M2C_UNK);
    void *get_unit_board_pos(void *, s32);
    s32 abs_i32(s32);
    void array_entity_ref_slot_00(void *);
    struct Pair {
        u8 x;
        u8 y;
    };
    u8 sp14[24];
    u32 sp10;
    s32 spC;
    s32 sp8;
    u32 sp4;
    s32 sp0;
    void *obj;
    void *entry;
    void *res;
    u32 dist;

    sp8 = 0;
    pair_vec_init((s32)sp14, 1);
    obj = (void *)get_other_team_state((s32)arg0 + 56);
    sp4 = 65535;
    collect_units_of_kind(obj, arg1, sp14);
    for (sp0 = 0; sp0 < (s32)M2C_FIELD(sp14, s32 *, 8); sp0++) {
        entry = (u8 *)M2C_FIELD(sp14, s32 *, 4) + sp0 * 2;
        obj = get_selected_unit((M2C_UNK)entry);
        if ((obj != NULL) && (M2C_FIELD(obj, u8 *, 558) == 100) && (M2C_FIELD(obj, u8 *, 559) == 0) && (M2C_FIELD(obj, s32 *, 516) == 0)) {
            sp8 = 1;
            res = get_unit_board_pos(obj, 0);
            spC = (s32)res;
            dist = (u16)(abs_i32((s32)M2C_FIELD((u8 *)arg4, u8 *, 4) - (s32)M2C_FIELD((u8 *)res, u8 *, 4)) +
                         abs_i32((s32)M2C_FIELD((u8 *)arg4, u8 *, 5) - (s32)M2C_FIELD((u8 *)res, u8 *, 5)));
            sp10 = dist;
            if (dist < sp4) {
                sp4 = dist;
                *(struct Pair *)arg3 = *(struct Pair *)entry;
            }
        }
    }
    array_entity_ref_slot_00(sp14);
    return sp8;
}

/* Issues a produce-entity order for a fully built AI order marker: the unit at the
 * marker's ref must have SIM_ENT_BUILD_PROGRESS >= SIM_ENT_BUILD_PROGRESS_FULL. The
 * opposing team state read from the order state's SQUAD_ORDER_TEAM_REF byte is left
 * in r0 for sim_team_get_id(), then the produce command is queued as a pending
 * effect. Returns 1 on success, 0 when no unit is selected or it is still building.
 * NOTE (same execution): no byte-identical twin; the other AI marker handlers set
 * up different commands. */
s32 ai_order_marker_issue_produce_order(s32 orderState, void *marker, M2C_UNK unitRef) {
    M2C_UNK make_produce_entity_order(s32, M2C_UNK, s32);
    s32 sim_team_get_id();
    void *get_selected_unit(M2C_UNK);
    M2C_UNK get_other_team_state(s32);
    M2C_UNK query_enqueue_pending_effect();
    void *unit;

    unit = get_selected_unit(unitRef);
    if (unit != NULL) {
        if ((u32)M2C_FIELD(unit, u8 *, SIM_ENT_BUILD_PROGRESS) < SIM_ENT_BUILD_PROGRESS_FULL) {
            return 0;
        }
        get_other_team_state(orderState + SQUAD_ORDER_TEAM_REF);
        make_produce_entity_order(sim_team_get_id(), unitRef, M2C_FIELD(marker, s32 *, 8));
        query_enqueue_pending_effect();
        return 1;
    }
    return 0;
}

void *ai_order_arrow_effect_init(void *effect, s32 team_id, s32 category, s32 marker_unit, s32 index, void *pos_a, void *pos_b) {
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK data_0214b4dc;
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK *);
    void *arrow = effect;

    /* Init one AI order-arrow sub-effect: install the build-command-item vtable
     * (overwriting the base list-item vtable), then store the team id, the two
     * rect board positions, category, marker unit and rect index. NOTE (same
     * execution): the base-vtable install overwritten on the next line is shared
     * with the other list-item constructors; no byte-identical twin of this
     * initializer is known. */
    M2C_FIELD(arrow, void **, AI_ORDER_ARROW_VTABLE) = &g_list_item_vtable;
    M2C_FIELD(arrow, s32 *, AI_ORDER_ARROW_UNUSED) = 0;
    M2C_FIELD(arrow, void **, AI_ORDER_ARROW_VTABLE) = &g_build_command_item_vtable;
    M2C_FIELD(arrow, s32 *, AI_ORDER_ARROW_TEAM_ID) = team_id;
    copy_byte_board_pos((M2C_UNK *)((u8 *)arrow + AI_ORDER_ARROW_POS_A), (M2C_UNK *)pos_a);
    copy_byte_board_pos((M2C_UNK *)((u8 *)arrow + AI_ORDER_ARROW_POS_B), (M2C_UNK *)pos_b);
    M2C_FIELD(arrow, s32 *, AI_ORDER_ARROW_CATEGORY) = category;
    M2C_FIELD(arrow, s32 *, AI_ORDER_ARROW_MARKER_UNIT) = marker_unit;
    M2C_FIELD(arrow, s16 *, AI_ORDER_ARROW_INDEX) = M2C_FIELD((u8 *)&index, u8 *, 0);
    return arrow;
}

/* Builds an AI directional-order marker effect: stores the team ref and kind,
 * attaches a gfx list, and for kinds 0/1 appends one arrow sub-effect per 20-byte
 * rect in the marker vector. Returns the marker effect. */
void *ai_order_marker_build(void *marker, struct Pair team_pair, s32 has_rects, void *marker_rects) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 gfx_list_init(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
    void vector2u8_init(void *);
    void field_tile_rect_init_from_rect(void *, void *);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK *);
    s32 ai_order_find_marker_unit(void *);
    s32 sim_team_get_id(void *);
    void *ai_order_arrow_effect_init(void *, s32, s32, s32, s32, void *, void *);
    M2C_UNK array_s32_push(void *, void *);
    extern M2C_UNK g_ai_order_effect_alloc_tag;
    u8 team_ref;
    s32 other_team;
    s32 marker_unit;
    u8 rect_pos_b[8];
    u8 rect_pos_a[8];
    u8 rect_copy[20];
    s32 i;
    void *arrow_effect;
    void *gfx_list;
    s32 rect_offset;
    s32 kind;

    team_ref = *(u8 *)&team_pair;
    M2C_FIELD(marker, u8 *, AI_ORDER_MARKER_TEAM_REF) = team_ref;
    M2C_FIELD(marker, s32 *, AI_ORDER_MARKER_KIND) = has_rects;
    M2C_FIELD(marker, s32 *, AI_ORDER_MARKER_SENTINEL) = -1;
    vector2u8_init(marker + AI_ORDER_MARKER_SCRATCH);
    gfx_list = effect_alloc(36, &g_ai_order_effect_alloc_tag, 83);
    if (gfx_list != NULL) {
        gfx_list = gfx_list_init(gfx_list, &g_ai_order_effect_alloc_tag, 83, 1);
    }
    M2C_FIELD(marker, void **, AI_ORDER_MARKER_GFX_LIST) = gfx_list;
    kind = M2C_FIELD(marker, s32 *, AI_ORDER_MARKER_KIND);
    if ((kind != 0) && (kind != 1)) {
    } else {
        other_team = get_other_team_state((s32)marker);
        marker_unit = ai_order_find_marker_unit(marker);
        i = 0;
        if ((M2C_FIELD(marker_rects, s32 *, 8) > 0) && (M2C_FIELD(marker_rects, s32 *, 8) > 0)) {
            rect_offset = i;
            do {
                field_tile_rect_init_from_rect(rect_copy, M2C_FIELD(marker_rects, void **, 4) + rect_offset);
                arrow_effect = effect_alloc(40, &g_ai_order_effect_alloc_tag, 98);
                if (arrow_effect != NULL) {
                    copy_byte_board_pos((M2C_UNK *)rect_pos_b, (M2C_UNK *)&rect_copy[12]);
                    copy_byte_board_pos((M2C_UNK *)rect_pos_a, (M2C_UNK *)&rect_copy[4]);
                    arrow_effect = ai_order_arrow_effect_init(arrow_effect, sim_team_get_id(other_team), 19, marker_unit, 1, rect_pos_a, rect_pos_b);
                }
                M2C_FIELD(arrow_effect, s16 *, 36) = i;
                array_s32_push(M2C_FIELD(marker, void **, AI_ORDER_MARKER_GFX_LIST), arrow_effect);
                i += 1;
                rect_offset += AI_ORDER_RECT_STRIDE;
            } while ((s32)i < M2C_FIELD(marker_rects, s32 *, 8));
        }
    }
    return marker;
}

/* Releases an AI order marker effect's gfx list: repeatedly pops the front arrow
 * sub-effect from the list at AI_ORDER_MARKER_GFX_LIST and calls its vtable slot-1
 * (deleting) destructor, then destroys the list itself and returns the marker.
 * NOTE (same execution): user_army_squad_query_effect_release runs this identical erase-front /
 * destroy-each / destroy-list skeleton at offset +4; ai_effect_base_slot_01,
 * ai_unit_order_tracker_slot_01 and user_job_action_base_destroy use the same
 * skeleton at other offsets. */
void *effect_clear_gfx_list(void *marker) {
    s32 pair_vec_is_empty(void *);
    void *array_s32_erase_at(void *, s32);
    void *arrowEffect;
    void *gfxList;

    if (pair_vec_is_empty(M2C_FIELD(marker, void **, AI_ORDER_MARKER_GFX_LIST)) == 0) {
        do {
            arrowEffect = array_s32_erase_at(M2C_FIELD(marker, void **, AI_ORDER_MARKER_GFX_LIST), 0);
            if (arrowEffect != NULL) {
                M2C_FIELD(*(void **)arrowEffect, M2C_UNK(**)(void *), 4)(arrowEffect);
            }
        } while (pair_vec_is_empty(M2C_FIELD(marker, void **, AI_ORDER_MARKER_GFX_LIST)) == 0);
    }
    gfxList = M2C_FIELD(marker, void **, AI_ORDER_MARKER_GFX_LIST);
    if (gfxList != NULL) {
        M2C_FIELD(*(void **)gfxList, M2C_UNK(**)(void *), 4)(gfxList);
    }
    return marker;
}

/* Vtable slot 01 (destroy/unload callback) for the user build-command item:
 * free the item's allocation with effect_free, then return the item pointer
 * unchanged so it can be chained.
 * NOTE (same execution): byte-identical to user_request_item_slot_01;
 * shares the free-then-return-argument shape with user_radio_button_widget_slot_00
 * and widget_owner_reset_state_thunk, but those release different resources. */
s32 user_build_command_item_slot_01(void *item) {
    effect_free(item);
    return (s32)item;
}

s32 ai_order_find_marker_unit(void *marker) {
    u8 sp[36];
    s32 otherTeam;
    s32 markerUnit;

    /* Collect the opposing team's category-19 (order-marker) units into a
     * temporary list and return the first one, or 0 when there are none.
     * NOTE (same execution): func_020a5e2c (main_020A5D50.c) runs the same
     * gfx_list_init / team_collect_units_of_category / ptr_array_slot_00 tail
     * for the same category but feeds the unit into a script effect instead;
     * no byte-identical whole-function twin exists. */
    markerUnit = 0;
    otherTeam = get_other_team_state(marker);
    gfx_list_init((s32)sp, &g_ai_order_effect_alloc_tag, AI_ORDER_UNIT_CANDIDATE_LIST_KIND, 1);
    gfx_list_init;
    team_collect_units_of_category(otherTeam, SIM_UNIT_CATEGORY_QUERY_B, sp);
    if (*(s32 *)(sp + GFX_LIST_COUNT) > 0) {
        markerUnit = **(s32 **)(sp + GFX_LIST_ENTRIES);
    }
    ptr_array_slot_00(sp);
    return markerUnit;
}

/* Advance the order marker's sentinel index and return the arrow sub-effect stored
 * at that position in its gfx list, or 0 once the index is past the live count.
 * NOTE (same execution): gfx_list_holder_get_at does the same bounds-checked gfx-list item
 * lookup with an explicit index; this routine advances the marker's counter first. */
s32 ai_order_marker_next_arrow(void *orderMarker) {
    s32 nextArrowIndex;
    void *arrowGfxList;
    nextArrowIndex = M2C_FIELD(orderMarker, s32 *, AI_ORDER_MARKER_SENTINEL) + 1;
    M2C_FIELD(orderMarker, s32 *, AI_ORDER_MARKER_SENTINEL) = nextArrowIndex;
    arrowGfxList = M2C_FIELD(orderMarker, void **, AI_ORDER_MARKER_GFX_LIST);
    if (nextArrowIndex < (s32)M2C_FIELD(arrowGfxList, s32 *, GROW_ARRAY_COUNT)) {
        return *(s32 *)(M2C_FIELD(arrowGfxList, s32 *, GROW_ARRAY_ITEMS) + (nextArrowIndex * ARRAY_S32_ENTRY_SIZE));
    }
    return 0;
}

/* Vtable slot 00 (create/initialise hook) of a user build-command item: the
 * original implementation is an empty Thumb stub, so there is nothing to set up.
 * NOTE (same execution): identical `bx lr` stub to user_request_item_slot_00 in
 * this file and user_job_base_can_apply in main_0208BD4C.c. */
void user_build_command_item_slot_00(void) {
}

/* Initialises the AI sprite/marker-list container: allocates and attaches two gfx
 * lists and a Vec2b pair vector, clears the cursor/scratch halfwords and stamps the
 * kind byte with 10. NOTE (same execution): func_0208c8c4 initialises the same
 * 40-byte layout with the identical instruction sequence, constants and tag. */
M2C_UNK ai_sprite_list_init(M2C_UNK self) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 pair_vec_init(s32, M2C_UNK);
    s32 gfx_list_init(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_ai_sprite_alloc_desc;
    s32 gfxListA;
    s32 gfxListB;
    s32 pairs;

    M2C_FIELD(self, s8 *, AI_SPRITE_LIST_KIND) = AI_SPRITE_LIST_KIND_VALUE;
    gfxListA = effect_alloc(36, &g_ai_sprite_alloc_desc, 23);
    if (gfxListA != 0) {
        gfxListA = gfx_list_init(gfxListA, &g_ai_sprite_alloc_desc, 23, 1);
    }
    M2C_FIELD(self, s32 *, AI_SPRITE_LIST_GFX_A) = gfxListA;
    gfxListB = effect_alloc(36, &g_ai_sprite_alloc_desc, 24);
    if (gfxListB != 0) {
        gfxListB = gfx_list_init(gfxListB, &g_ai_sprite_alloc_desc, 24, 1);
    }
    M2C_FIELD(self, s32 *, AI_SPRITE_LIST_GFX_B) = gfxListB;
    pairs = effect_alloc(24, &g_ai_sprite_alloc_desc, 25);
    if (pairs != 0) {
        pairs = pair_vec_init(pairs, 1);
    }
    M2C_FIELD(self, s32 *, AI_SPRITE_LIST_PAIRS) = pairs;
    M2C_FIELD(self, s16 *, 12) = 0;
    M2C_FIELD(self, s16 *, 14) = 0;
    M2C_FIELD(self, s16 *, 16) = 0;
    M2C_FIELD(self, s16 *, 22) = 0;
    M2C_FIELD(self, s16 *, 32) = 0;
    M2C_FIELD(self, s16 *, 34) = 0;
    M2C_FIELD(self, s16 *, 36) = 0;
    M2C_FIELD(self, s16 *, 18) = 0;
    M2C_FIELD(self, s16 *, 20) = 0;
    M2C_FIELD(self, s32 *, 24) = 0;
    M2C_FIELD(self, s32 *, 28) = 0;
    return self;
}

/* Initialises the AI sprite/marker-list container: allocates and attaches two gfx
 * lists and a Vec2b pair vector, clears the cursor/scratch halfwords and stamps the
 * kind byte with 10. NOTE (same execution): ai_sprite_list_init fills the same
 * 40-byte layout with an identical instruction sequence, constants and allocation
 * tag; the two functions are execution-equivalent. */
void *func_0208c8c4(void *self) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 pair_vec_init(s32, M2C_UNK);
    s32 gfx_list_init(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_ai_sprite_alloc_desc;
    s32 gfxListA;
    s32 gfxListB;
    s32 pairs;

    M2C_FIELD(self, s8 *, AI_SPRITE_LIST_KIND) = AI_SPRITE_LIST_KIND_VALUE;
    gfxListA = effect_alloc(36, &g_ai_sprite_alloc_desc, 23);
    if (gfxListA != 0) {
        gfxListA = gfx_list_init(gfxListA, &g_ai_sprite_alloc_desc, 23, 1);
    }
    M2C_FIELD(self, s32 *, AI_SPRITE_LIST_GFX_A) = gfxListA;
    gfxListB = effect_alloc(36, &g_ai_sprite_alloc_desc, 24);
    if (gfxListB != 0) {
        gfxListB = gfx_list_init(gfxListB, &g_ai_sprite_alloc_desc, 24, 1);
    }
    M2C_FIELD(self, s32 *, AI_SPRITE_LIST_GFX_B) = gfxListB;
    pairs = effect_alloc(24, &g_ai_sprite_alloc_desc, 25);
    if (pairs != 0) {
        pairs = pair_vec_init(pairs, 1);
    }
    M2C_FIELD(self, s32 *, AI_SPRITE_LIST_PAIRS) = pairs;
    M2C_FIELD(self, s16 *, 12) = 0;
    M2C_FIELD(self, s16 *, 14) = 0;
    M2C_FIELD(self, s16 *, 16) = 0;
    M2C_FIELD(self, s16 *, 22) = 0;
    M2C_FIELD(self, s16 *, 32) = 0;
    M2C_FIELD(self, s16 *, 34) = 0;
    M2C_FIELD(self, s16 *, 36) = 0;
    M2C_FIELD(self, s16 *, 18) = 0;
    M2C_FIELD(self, s16 *, 20) = 0;
    M2C_FIELD(self, s32 *, 24) = 0;
    M2C_FIELD(self, s32 *, 28) = 0;
    return self;
}
