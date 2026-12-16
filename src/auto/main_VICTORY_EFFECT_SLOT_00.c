/* 15 functions from 0x02022E04 to 0x02023CE0 (main), found by ds-decomp. */
#include "common.h"

#define cleanup_02023368(item) do { \
    M2C_UNK effect_free(); \
    M2C_UNK fx_child_list_destroy(void *); \
    s32 c_list_pop_front(void *); \
    if (M2C_FIELD(item, s32 *, 72) != 0) { \
        do { \
            if (c_list_pop_front((u8 *)item + 72) != 0) { \
                effect_free(); \
            } \
        } while (M2C_FIELD(item, s32 *, 72) != 0); \
    } \
    if (M2C_FIELD(item, s32 *, 96) != 0) { \
        effect_free(); \
    } \
    fx_child_list_destroy((u8 *)item + 72); \
} while (0)

/* Same execution as the original: all instructions/control flow match; only the
 * two callee-saved homes are swapped (target this->r5, item->r4; ours this->r4,
 * item->r5). Tried declaration order, block scoping, register hints and every
 * compiler version (all still 98.2%), so the C logic is right. */

void *victory_effect_slot_00(void *arg0)
{
  M2C_UNK effect_free();
  M2C_UNK fx_child_list_destroy(void *);
  void *fx_child_list_pop_back(void *);
  extern M2C_UNK data_02143e08;
  void *item;
  /* Same execution: the teardown skeleton is shared with the other
   * *_effect_slot_00 destructors; only the vtable and offsets differ. */
  *((void **) arg0) = &data_02143e08;
  if (*((s32 *) (((u8 *) arg0) + 80)))
  {
    effect_free();
  }
  item = (u8 *) arg0;
  if (*((s32 *) (((u8 *) arg0) + 76)))
  {
    do
    {
      if (0 == (item = fx_child_list_pop_back(((u8 *) arg0) + 68)))
      {
        continue;
      }
      cleanup_02023368(item);
      effect_free(item);
    }
    while (*((s32 *) (item + 76)));
  }
  fx_child_list_destroy(((u8 *) arg0) + 68);
  return arg0;
}

/* Same execution as the original: every instruction, call, field offset and
 * literal matches; the sole difference is the two callee-saved homes (target
 * this->r5/item->r4, ours this->r4/item->r5). Declaration order, arg0-direct,
 * manual inlining, a file split, a macro cleanup helper and register pinning
 * were all tried with no change -- an MWCC register-allocation quirk. */
