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

void func_0208bac8(void *arg0, void *arg1, void *arg2)
{
  void func_0208c1bc(void);
  s32 ai_controller_get_state(void *);
  s32 ai_count_category_units(void *, s32, s32);
  s32 ai_marker_list_count_category(void **, s32, s32 *);
  void *get_other_team_state(void *);
  s32 func_0208bf90(void *, void **, void *, void *);
  s32 ai_marker_list_count_matching_item(void *, void *);
  s32 effect_alloc(s32, s32 *, s32);
  void vector2u8_init(void *);
  s32 copy_byte_board_pos(s32 *, s32 *);
  s32 gfx_list_init(s32, s32 *, s32, s32);
  s32 ai_group_collect_resolved_targets(void *, void *);
  s32 rng_below(void);
  s32 ai_marker_list_add(void *, void *, s32);
  void ptr_array_slot_00(void *);
  extern s32 g_ai_effect_alloc_tag;
  extern s32 g_list_item_vtable;
  extern s32 g_ai_request_marker_vtable;

  u32 slots[13];
  void *obj;
  void *p;
  s32 flag;
  s32 total;
  s32 count;
  u8 amount;
  u8 kind;

  func_0208c1bc();
  count = *(s32 *)((u8 *)*(void **)arg0 + 20);
  flag = 0;
  total = 0;
  if (count > 0)
  {
    total = ai_count_category_units((void *)ai_controller_get_state(arg0), 5, 0);
    total += ai_marker_list_count_category((void **)(*(void **)((u8 *)arg0 + 80)), 5, (s32 *)&((u8 *)&slots[0])[1]);
    if (count > total)
    {
      flag = 1;
    }
  }

  if (flag == 0)
  {
    p = *(void **)((u8 *)arg0 + 80);
    if (*(u8 *)((u8 *)p + 38) == *(s32 *)((u8 *)*(void **)p + 8))
      goto proceed;
  }
  p = get_other_team_state((u8 *)arg0 + 8);
  if (*(u32 *)((u8 *)p + 144) >= *(u32 *)((u8 *)arg0 + 52))
    goto proceed;
  return;

proceed:
  (*(void **)&slots[3]) = 0;
  if (func_0208bf90(arg0, &(*(void **)&slots[3]), arg1, arg2) == 0)
  {
    return;
  }
  if (ai_marker_list_count_matching_item(*(void **)((u8 *)arg0 + 80), (*(void **)&slots[3])) < 0)
  {
    return;
  }

  obj = (void *)effect_alloc(24, &g_ai_effect_alloc_tag, 590);
  if (obj != 0)
  {
    *(void **)obj = &g_list_item_vtable;
    *(s32 *)((u8 *)obj + 4) = 0;
    *(void **)obj = &g_ai_request_marker_vtable;
    vector2u8_init((u8 *)obj + 16);
  }

  amount = 0;
  *(void **)((u8 *)obj + 8) = (*(void **)&slots[3]);
  if (*(u16 *)((u8 *)*(void **)((u8 *)(*(void **)&slots[3]) + 8) + 104) > 10)
  {
    amount += 15;
  }
  *(u8 *)((u8 *)obj + 12) = (u8)(*(u8 *)((u8 *)arg0 + 61) + 40 + amount);
  if (*(u8 *)((u8 *)obj + 12) > 100)
  {
    *(u8 *)((u8 *)obj + 12) = 100;
  }

  copy_byte_board_pos((s32 *)(&slots[1]), (s32 *)((u8 *)arg0 + 12));
  gfx_list_init((s32)(&slots[4]), &g_ai_effect_alloc_tag, 603, 1);
  ai_group_collect_resolved_targets(*(void **)((u8 *)arg0 + 76), (&slots[4]));
  if ((s32)(&slots[4])[2] > 0)
  {
    p = (u8 *)((void **)(&slots[4])[1])[rng_below()] + 28;
    *(struct Pair *)&slots[2] = *(struct Pair *)((u8 *)p + 4);
    *(struct Pair *)((u8 *)obj + 20) = *(struct Pair *)&slots[2];
  }

  flag = 0;
  kind = *(u8 *)((u8 *)*(void **)((u8 *)(*(void **)&slots[3]) + 8) + 92);
  switch (kind) {
  case 5:
    if (ai_marker_list_count_category(*(void **)((u8 *)arg0 + 80), 5, (s32 *)&slots[0]) < 2)
      flag = 1;
    break;
  case 6:
    if (*(s32 *)((u8 *)*(void **)arg0 + 20) == 0 ||
        (u32)ai_count_category_units((void *)ai_controller_get_state(arg0), 5, 0) > 1)
      flag = 1;
    break;
  case 4:
    if (total <= 3 && *(s32 *)((u8 *)*(void **)arg0 + 20) != 0)
      break;
    flag = 1;
    break;
  }

  ai_marker_list_add(*(void **)((u8 *)arg0 + 80), obj, flag);
  ptr_array_slot_00((&slots[4]));
}

/* AI controller path: rolls a power target (89/60) and a target limit (1/2/4),
 * finds a suitable tile via func_02099ea4, gathers the units there and submits a
 * unit order on the first one, then refreshes the cooldown at +48.
 * NOTE (same execution): the gather/submit tail mirrors ai_pick_unit_for_order
 * and ai_pick_unit_for_defend_order, but the roll values and selection criteria differ. */
void ai_issue_random_item_order(void *controller) {
    s32 rng_below();
    void *func_02099ea4(s32, s32, s32, s32, s32, void *);
    s32 gfx_list_init(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
    void target_manager_collect_markers_on_matching_tile(s32, struct Pair, s32, void *, s32);
    void board_pos_registry_get(void);
    s32 user_job_attack_action_spawn(void *, s32);
    void get_or_create_unit_order(s32, s32, s32, s32);
    s32 rng_get_frame_counter(void);
    void ptr_array_slot_00(void *);
    extern M2C_UNK g_default_pos_vtable;
    extern M2C_UNK g_default_pos_pair;
    extern M2C_UNK g_ai_effect_alloc_tag;
    GfxList route;
    DefaultTilePos defaultPos;
    struct Pair targetPos;
    s32 firstRoll;
    s32 secondRoll;
    s32 minPower;
    s32 targetLimit;
    void *queryResult;
    s32 entryUnit;
    firstRoll = (u32)rng_below(10) > 4;
    minPower = 89;
    secondRoll = 0;
    targetLimit = 1;
    if (!firstRoll) {
        secondRoll = (u32)rng_below(10) > 2;
        if (!secondRoll)
            targetLimit = 4;
        else
            minPower = 60;
    } else
        targetLimit = 2;
    *(void **)&defaultPos = &g_default_pos_vtable;
    ((u8 *)&defaultPos)[4] = M2C_FIELD(&g_default_pos_pair, u8 *, 4);
    queryResult = func_02099ea4(M2C_FIELD(controller, s32 *, 76), minPower, targetLimit, firstRoll, secondRoll, &defaultPos);
    if (queryResult != 0 && (u8)M2C_FIELD(M2C_FIELD(queryResult, void **, 32), u32 *, 8) != 0) {
        targetPos = *(struct Pair *)((u8 *)queryResult + 52);
        gfx_list_init((s32)route, &g_ai_effect_alloc_tag, 671, 1);
        target_manager_collect_markers_on_matching_tile(ai_controller_get_target_manager(controller), targetPos, 0, route, 0);
        if (*(s32 *)((u8 *)route + 8) > 0) {
            entryUnit = **(s32 **)((u8 *)route + 4);
            board_pos_registry_get();
            get_or_create_unit_order(M2C_FIELD(controller, s32 *, 76), entryUnit, user_job_attack_action_spawn((u8 *)controller + 8, 0), M2C_FIELD(queryResult, s32 *, 48));
        }
        M2C_FIELD(controller, s32 *, 48) = rng_get_frame_counter();
        ptr_array_slot_00(route);
    }
}
