/* 23 functions from 0x020A0230 to 0x020A11A8 (main), found by ds-decomp. */
/* action_desc_resolve_board_dest: picks and applies a board destination for an action. */
#include "common.h"

struct Pair {
    u8 x;
    u8 y;
};

#pragma cplusplus on
class D0a05 {
public:
    virtual void v0();
    virtual void v1();
};
#pragma cplusplus off

#pragma thumb on

extern u8 data_0214b9c0[];
#pragma cplusplus on
extern "C" void *effect_alloc(s32, void *, s32);
extern "C" void *gfx_list_init(void *, void *, s32, s32);
extern "C" void *get_selected_unit(s32);
extern "C" u8 *get_current_ref(void);
extern "C" s32 unit_action_state_allowed();
extern "C" s32 entity_has_action_id(s32, s32);
extern "C" void array_s32_push(void *, void *);
extern "C" s32 rng_below();
extern "C" M2C_UNK array_s32_erase_at(M2C_UNK, M2C_UNK);
extern "C" void effect_free(M2C_UNK);
#pragma cplusplus on

#pragma cplusplus off

#pragma thumb on

static inline void pair_min_x(u8 *p, s32 d) {
    s32 v = p[4] + d;
    if (v < 1) {
        v = 1;
    }
    p[4] = v;
}

static inline void pair_min_y(u8 *p, s32 d) {
    s32 v = p[5] + d;
    if (v < 1) {
        v = 1;
    }
    p[5] = v;
}

struct S7 {
    u8 c[4];
    struct Pair pair;
    u8 u[2];
};

#pragma scheduling off
s32 set_action_dest(void *arg0, void **arg1, s32 arg2)
{
  void *func_0208727c(s32);
  void *get_unit_board_pos(void *, s32);
  void make_tile_pos_signature(void *, s32, void *);
  s32 pos_signatures_same_continent_group(s32, void *, void *);
  s32 count_units_near_board_pos(void *, void *, void *, s32);
  s32 selected_unit_action_target_tile_match(void *, void *, void *, void *);
  s32 func_02093af8(void *, void *, void *, s32, s32, s32);
  s32 entity_ref_list_init(s32 *, s32, s32);
  void action_entry_commit_resolved_tile(void *, void **, u8 *, void *);
  short new_var;
  void func_020ec728(void *);
  s32 copy_byte_board_pos(s32, s32);
  u8 *get_current_ref(void);
  void *get_selected_unit(s32);
  extern u8 data_02158abc[];
  extern s32 data_02154fac;
  s32 a2 = arg2;
  void *a0 = arg0;
  void **a1 = arg1;
  u8 sp58[24];
  struct S7 sp50;
  struct S7 sp48;
  struct S7 sp40;
  struct S7 sp38;
  struct S7 sp30;
  struct S7 sp28;
  struct Pair sp24[2];
  void *sp20;
  s32 sp1c;
  int sp18;
  u32 sp14;
  s32 r4;
  s32 r0;
  u8 *p;
  void *obj;
  u8 *base1;
  if (((*((void **) (((u8 *) a0) + 68))) == NULL) || (((u8) (*((u32 *) ((*((void **) ((*((u8 **) (((u8 *) a0) + 68))) + 32))) + 8)))) == 0))
  {
    return 0;
  }
  new_var = 24;
  entity_ref_list_init((s32 *) sp58, 1, 1);
  r4 = 1;
  base1 = (u8 *) (*a1);
  p = base1 + 16;
  r0 = r4;
  if ((p[4] != data_02158abc[4]) || (p[5] != data_02158abc[5]))
  {
    if (a2 == 0)
    {
      r0 = 0;
    }
  }
  if (r0 == 0)
  {
    copy_byte_board_pos((s32) (&sp38), (s32) (((u8 *) (*a1)) + 16));
    if (count_units_near_board_pos(a0, sp58, &sp38, 0) != 0)
    {
      r4 = 0;
    }
  }
  if (r4 != 0)
  {
    sp1c = 1;
    r4 = 0;
    sp18 = 0;
    copy_byte_board_pos((s32) (&sp50), (s32) data_02158abc);
    sp14 = 0;
    sp20 = a0;
    p = (u8 *) sp24;
    sp20 = ((u8 *) sp20) + 76;
    while ((sp1c != 0) && (r4 < ((u8) (*((u32 *) ((*((void **) ((*((u8 **) (((u8 *) a0) + 68))) + 32))) + 8))))))
    {
      if (r4 >= ((u8) (*((volatile u32 *) ((*((void **) ((*((u8 **) (((u8 *) a0) + 68))) + 32))) + 8)))))
      {
        u8 *pt = get_current_ref();
        p[0] = pt[0];
        p[1] = pt[1];
      }
      else
      {
        u8 *arr = *((u8 **) ((*((void **) ((*((u8 **) (((u8 *) a0) + 68))) + 32))) + 4));
        p[0] = arr[sp14];
        p[1] = arr[sp14 + 1];
      }
      p[2] = sp24[0].x;
      p[3] = sp24[0].y;
      obj = func_0208727c((s32) (&sp24[1]));
      if (obj != NULL)
      {
        void *entry = *((void **) (((u8 *) obj) + 224));
        u8 *pflags = *((u8 **) (((u8 *) entry) + 4));
        s32 r7 = 0;
        s32 r1 = r7;
        s32 r2 = r1;
        if (((*((u8 **) (((u8 *) entry) + 4)))[22] == 0) && ((*((u8 **) (((u8 *) entry) + 4)))[23] == 0))
        {
          r1 = 1;
        }
        if ((r1 != 0) && ((*((u8 **) (((u8 *) entry) + 4)))[new_var] != 0))
        {
          r2 = 1;
        }
        if ((r2 != 0) && ((*((u8 **) (((u8 *) entry) + 4)))[26] != 0))
        {
          r7 = 1;
        }
        if ((r7 == 0) && ((*((u8 * volatile *) (((u8 *) entry) + 4)))[27] == 0))
        {
          void *sub = get_unit_board_pos(obj, 0);
          sp50.pair.x = ((u8 *) sub)[4];
          sp50.pair.y = ((u8 *) sub)[5];
          make_tile_pos_signature(&sp48, data_02154fac, &sp50);
          make_tile_pos_signature(&sp40, data_02154fac, sp20);
          if (pos_signatures_same_continent_group(data_02154fac, &sp48, &sp40) == 0)
          {
            sp1c = 0;
          }
        }
      }
      r4++;
      sp14 += 2;
    }

    if ((sp1c != 0) && (a2 == 0))
    {
      func_020ec728(sp58);
      return 0;
    }
    if ((sp50.pair.x == data_02158abc[4]) && (sp50.pair.y == data_02158abc[5]))
    {
      func_020ec728(sp58);
      return 0;
    }
    {
      if (sp1c == 0)
      {
        u8 *base = ((u8 *) (*a1)) + 16;
        base[4] = sp50.pair.x;
        base[5] = sp50.pair.y;
      }
      else
      {
        func_020ec728(sp58);
        return 0;
      }
      if (((*((s32 *) (((u8 *) (*a1)) + 48))) == 3) || ((*((s32 *) (((u8 *) (*a1)) + 48))) == 7))
      {
        if (selected_unit_action_target_tile_match(a0, *a1, &sp50, (void *) 7) != 0)
        {
          u8 *p20 = ((u8 *) (*a1)) + 32;
          p20[4] = sp50.pair.x;
          p20[5] = sp50.pair.y;
          sp18 = 1;
        }
      }
      r4 = 0;
      if (sp18 == 0)
      {
        copy_byte_board_pos((s32) (&sp30), (s32) (((u8 *) (*a1)) + 16));
        if (func_02093af8(*((void **) ((*((u8 **) ((*((u8 **) (((u8 *) ((0, a0))) + 68))) + 64))) + 68)), &sp30, &sp50, a2, 0, 20) == 0)
        {
          r4 = 1;
        }
      }
      if (r4 != 0)
      {
        if (selected_unit_action_target_tile_match(a0, *a1, &sp50, (void *) 5) != 0)
        {
          u8 *p20 = ((u8 *) (*a1)) + 32;
          p20[4] = sp50.pair.x;
          p20[5] = sp50.pair.y;
        }
      }
      if ((sp50.pair.x == data_02158abc[4]) && (sp50.pair.y == data_02158abc[5]))
      {
        func_020ec728(sp58);
        return 0;
      }
      {
        copy_byte_board_pos((s32) (&sp28), (s32) (&sp50));
        action_entry_commit_resolved_tile(a0, a1, (u8 *) (&sp28), (void *) 7);
        func_020ec728(sp58);
        return 1;
      }
    }
  }
  func_020ec728(sp58);
  return 0;
}
#pragma scheduling on
/*
 * Pick a board destination for the action descriptor *action: keep its current
 * target when it already matches the selected unit's cell, otherwise try the
 * kinds-3/7 special case and a nearby free cell via func_02093af8, then write
 * the chosen cell back into the descriptor and report whether one was found.
 * No other function has this same execution; set_action_dest is a similar but
 * distinct destination picker with a different call sequence.
 */
s32 action_desc_resolve_board_dest(void *ctx, void **action, s32 randomize) {
    s32 pos_signatures_match_thunk(void *, void *);
    void make_tile_pos_signature(void *, s32, void *);
    s32 func_02093af8(void *, void *, void *, s32, s32, s32);
    void *resolve_unit_target(void *);
    void action_apply_target_position(void *, void **, u8 *, void *);
    s32 selected_unit_action_target_tile_match(void *, void *, void *, void *);
    s32 world_tile_types_at_pos_match(s32, void *, void *);
    M2C_UNK entity_ref_list_init(M2C_UNK *, M2C_UNK, M2C_UNK);
    void array_entity_ref_slot_00(void *);
    void vector2u8_init(void *);
    extern s32 data_02154fac;
    extern s32 g_current_floor;
    extern u8 empty_action_desc[];
    u8 refs[24];
    u8 originPos[8];
    u8 destPos[8];
    u8 originLoc[8];
    u8 curLoc[8];
    u8 candidatePos[8];
    u8 candidateCopy[8];
    u8 originCopy[8];
    u8 searchStart[8];
    u8 searchResult[8];
    u8 applyPos[8];
    s32 specialResolved;
    s32 descKind;
    s32 found;
    s32 targetDiffers;
    s32 searchOk;
    u8 xVal;
    void *originEntity;
    void *descPos;
    void *destCell;
    void *curPos;
    void *desc;
    void *altCell;

    targetDiffers = 1;
    entity_ref_list_init((M2C_UNK *)refs, 1, 1);
    vector2u8_init(originPos);
    specialResolved = 0;
    originEntity = resolve_unit_target(M2C_FIELD(ctx, void **, 68));
    if (originEntity != NULL) {
        M2C_FIELD(originPos, u8 *, 4) = (u8)M2C_FIELD(originEntity, u8 *, 32);
        M2C_FIELD(originPos, u8 *, 5) = (u8)M2C_FIELD(originEntity, u8 *, 33);
    }
    copy_byte_board_pos(destPos, &empty_action_desc);
    curPos = *action + 8;
    if ((M2C_FIELD(curPos, u8 *, 4) != M2C_FIELD(&empty_action_desc, u8 *, 4)) ||
        (M2C_FIELD(curPos, u8 *, 5) != M2C_FIELD(&empty_action_desc, u8 *, 5))) {
        make_tile_pos_signature(originLoc, data_02154fac, originPos);
        make_tile_pos_signature(curLoc, data_02154fac, *action + 8);
        if (pos_signatures_match_thunk(curLoc, originLoc) != 0) {
            targetDiffers = 0;
        }
    }
    desc = *action;
    descPos = desc + 8;
    if (((M2C_FIELD(descPos, u8 *, 4) != M2C_FIELD(&empty_action_desc, u8 *, 4)) ||
         (M2C_FIELD(descPos, u8 *, 5) != M2C_FIELD(&empty_action_desc, u8 *, 5))) &&
        (targetDiffers == 0) && (randomize == 0)) {
        goto success;
    }
    descKind = M2C_FIELD(desc, s32 *, 44);
    if ((descKind == 3) || (descKind == 7)) {
        copy_byte_board_pos(candidatePos, originPos);
        if (selected_unit_action_target_tile_match(ctx, *action, candidatePos, 10) != 0) {
            copy_byte_board_pos(candidateCopy, candidatePos);
            copy_byte_board_pos(originCopy, originPos);
            if (world_tile_types_at_pos_match(g_current_floor, candidateCopy, originCopy) != 0) {
                xVal = M2C_FIELD(candidatePos, u8 *, 4);
                M2C_FIELD(destPos, u8 *, 4) = xVal;
                M2C_FIELD(destPos, u8 *, 5) = (u8)M2C_FIELD(candidatePos, u8 *, 5);
                destCell = *action + 8;
                M2C_FIELD(destCell, u8 *, 4) = xVal;
                M2C_FIELD(destCell, u8 *, 5) = (u8)M2C_FIELD(candidatePos, u8 *, 5);
                specialResolved = 1;
            }
        }
    }
    searchOk = 0;
    if (specialResolved == 0) {
        copy_byte_board_pos(searchStart, originPos);
        if (func_02093af8(M2C_FIELD(M2C_FIELD(M2C_FIELD(ctx, void **, 68), void **, 64), void **, 68), searchStart, destPos, randomize, 0, 20) == 0) {
            searchOk = 1;
        }
    }
    if (searchOk != 0) {
        copy_byte_board_pos(searchResult, originPos);
        if (func_02093af8(M2C_FIELD(M2C_FIELD(M2C_FIELD(ctx, void **, 68), void **, 64), void **, 68), searchResult, destPos, randomize, 0, 20) == 0) {
            found = 1;
        } else {
            found = 0;
        }
        if (found != 0) {
            M2C_FIELD(destPos, u8 *, 4) = (u8)M2C_FIELD(originPos, u8 *, 4);
            M2C_FIELD(destPos, u8 *, 5) = (u8)M2C_FIELD(originPos, u8 *, 5);
            if (selected_unit_action_target_tile_match(ctx, *action, destPos, 18) != 0) {
                altCell = *action + 24;
                M2C_FIELD(altCell, u8 *, 4) = (u8)M2C_FIELD(destPos, u8 *, 4);
                M2C_FIELD(altCell, u8 *, 5) = (u8)M2C_FIELD(destPos, u8 *, 5);
                goto block_27;
            }
            array_entity_ref_slot_00(refs);
            return 0;
        }
        goto block_27;
    }
block_27:
    if ((M2C_FIELD(destPos, u8 *, 4) != M2C_FIELD(&empty_action_desc, u8 *, 4)) ||
        (M2C_FIELD(destPos, u8 *, 5) != M2C_FIELD(&empty_action_desc, u8 *, 5))) {
        copy_byte_board_pos(applyPos, destPos);
        action_apply_target_position(ctx, action, applyPos, 7);
        array_entity_ref_slot_00(refs);
        return 1;
    }
    array_entity_ref_slot_00(refs);
    return 0;
success:
    array_entity_ref_slot_00(refs);
    return 1;
}
