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

/* Execution-equivalent to the original; remaining differences are the argument
   spill order and the sign test of the func_0209a01c result. */
#pragma peephole on
void func_0208bd4c(void *arg0, s32 arg1, s32 arg2, register u32 arg3 asm("r3")) {
  s32 ai_group_find_matching_squad(void *, s32, s32);
  void *get_other_team_state(void *);
  M2C_UNK func_020f2bd4(M2C_UNK *, M2C_UNK *);
  s32 func_0209a01c(void *, s32, s32, void *, s32);
  s32 ai_group_count_squads_of_category(void *, s32);
  void *find_unit_order_by_id(void *);
  s32 func_020ec5a8(s32, M2C_UNK);
  void *func_020873c4(void);
  s32 func_02087404(void *, void *);
  void *get_selected_unit(M2C_UNK);
  s32 ai_controller_get_state(void *);
  s32 ai_count_category_units(void *, s32, s32);
  void func_020ec8dc(void *, struct Pair);
  s32 sim_team_get_id(void *);
  void *make_retire_order(void *, void *);
  s32 func_0209b598(void *, void *, s32, s32);
  s32 unit_cancel_targets(void *);
  s32 rng_get_frame_counter(void);
  void func_020ec728(void *);
  s32 result;
  s32 countByte;
  u8 *base;
  u8 bufB[24];
  u8 bufA[8];
  u8 pair[8];
  void *obj;
  s32 best_idx;
  s32 best;
  void *p;
  s32 off;
  s32 flag;
  s32 zero;
  s32 i;
  s32 countWord;
  u8 kind;
  void *tile;
  u8 *pp;
  void *cb;
  if (ai_group_find_matching_squad(M2C_FIELD(arg0, void**, 76), 30, 20) == 0) {
  obj = get_other_team_state((u8 *)arg0 + 8);
  func_020f2bd4((M2C_UNK *)bufA, (M2C_UNK *)((u8 *)arg0 + 12));
  zero = 0;
  result = func_0209a01c(M2C_FIELD(arg0, void**, 76), 1, 1, bufA, zero);
  if (result >= 0) goto cont;
  ai_group_count_squads_of_category(M2C_FIELD(arg0, void**, 76), 0);
  ai_group_count_squads_of_category(M2C_FIELD(arg0, void**, 76), 6);
  return;
  cont:
  best_idx = -1;
  best = -1;
  p = find_unit_order_by_id(M2C_FIELD(arg0, void**, 76));
  if (p == 0) return;
  func_020ec5a8((s32)bufB, 1);
  countWord = M2C_FIELD(M2C_FIELD(p, void**, 32), s32*, 8);
  flag = (u8)countWord < 3;
  countByte = (u8)countWord;
  i = 0;
  if (countByte <= 0) goto tail;
  off = 0;
  loop:
  countByte = (u8)*(volatile s32 *)((u8 *)M2C_FIELD(p, void **, 32) + 8);
  if (i >= countByte) {
    tile = func_020873c4();
    pair[3] = ((u8 *)tile)[0];
    pair[4] = ((u8 *)tile)[1];
  } else {
    base = M2C_FIELD(M2C_FIELD(p, void**, 32), u8**, 4);
    *(struct Pair *)(pair + 3) = *(struct Pair *)(base + off);
  }
  pp = pair + 3;
  pair[5] = pp[0];
  pair[6] = pp[1];
  tile = func_020873c4();
  if (func_02087404((void *)(pair + 5), tile) != 0) goto incr;
  tile = get_selected_unit((M2C_UNK)(pair + 5));
  if (tile == 0) goto incr;
  kind = M2C_FIELD(M2C_FIELD(M2C_FIELD(tile, void**, 352), void**, 8), u8*, 92);
  if (kind == 6) {
    if (arg3 > 1) goto incr;
  }
  if (kind != 5) goto flag_check;
  if (M2C_FIELD(tile, s32*, 260) > 0) goto incr;
  if ((u32)ai_count_category_units(ai_controller_get_state(arg0), 5, 0) < 2) goto incr;
  flag_check:
  if (flag == 0) goto bestpath;
  func_020ec8dc((void *)bufB, *(struct Pair *)(pair + 5));
  goto incr;
  bestpath:
  {
    u8 kind2;
    kind2 = M2C_FIELD(M2C_FIELD(M2C_FIELD(tile, void**, 352), void**, 8), u8*, 112);
    if ((u32)best <= (u32)kind2) goto incr;
    best = kind2;
    best_idx = i;
  }
  incr:
  i++;
  off += 2;
  countWord = M2C_FIELD(M2C_FIELD(p, void**, 32), s32*, 8);
  if (i < (u8)countWord) goto loop;
  tail:
  if (flag == 0) {
  if (best_idx > -1) {
    countByte = (u8)*(volatile s32 *)((u8 *)M2C_FIELD(p, void **, 32) + 8);
    if (best_idx >= countByte) {
      tile = func_020873c4();
      pp = pair + 1;
      pair[1] = ((u8 *)tile)[0];
      pair[2] = ((u8 *)tile)[1];
    } else {
      base = M2C_FIELD(M2C_FIELD(p, void**, 32), u8**, 4);
      *(struct Pair *)(pair + 1) = *(struct Pair *)(base + best_idx * 2);
      pp = pair + 1;
    }
    func_020ec8dc((void *)bufB, *(struct Pair *)pp);
  }
  }
    if (M2C_FIELD((s32 *)bufB, s32*, 8) <= 0) goto cleanup;
    func_0209b598(p, make_retire_order(sim_team_get_id(obj), (void *)bufB), 1, 20);
  if (M2C_FIELD(p, s32*, 16) == 1) goto final;
  if (M2C_FIELD(p, s32*, 16) == 1) goto final;
  if (M2C_FIELD(p, void**, 56) != 0) {
    pair[0] = 1;
    cb = M2C_FIELD(p, void**, 56);
    if (((s32 (*)(void *, void *))M2C_FIELD(M2C_FIELD(cb, void**, 0), void**, 0))(cb, (void *)pair) != 0) {
      M2C_FIELD(p, s32*, 16) = pair[0];
      M2C_FIELD(p, s16*, 12) = 0;
    }
    goto final;
  }
  unit_cancel_targets(p);
  M2C_FIELD(p, s32*, 16) = 1;
  M2C_FIELD(p, s16*, 12) = 0;
  final:
  M2C_FIELD(arg0, void**, 44) = (void *)rng_get_frame_counter();
  cleanup:
  func_020ec728((void *)bufB);
  }
}
#pragma peephole off
/* Feasibility query at the user-job action vtable's slot 0: given the requested
 * action kind (read through the caller's pointer in real users of the slot), the
 * base action accepts no kind at all, so it always answers 0. Every concrete job
 * (scout, attack, defend, repair, ...) overrides this slot with its own case set.
 * SAME EXECUTION: user_job_base_slot_02 and user_job_base_slot_03 in
 * main_0208F47C.c answer the same constant zero (their slot-2/slot-3 queries). */
s32 user_job_base_can_apply(void) {
    return 0;
}

#pragma thumb on

#pragma scheduling off

#pragma scheduling on

#pragma peephole off

#pragma peephole reset

