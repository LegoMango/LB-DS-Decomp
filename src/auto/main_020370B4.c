/* 6 functions from 0x020370B4 to 0x02038018 (main), found by ds-decomp. */
#include "common.h"
static inline s32 placement_kind(void *obj) {
    u32 kind = ((u8 *)*(void **)((u8 *)obj + 8))[92];
    s32 first;
    switch (kind) {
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
        first = 1;
        break;
    default:
        first = 0;
        break;
    }
    if (first) {
        switch (kind) {
        case 9:
        case 16:
        case 17:
        case 18:
        case 19:
            return 0;
        default:
            break;
        }
    } else
        return 0;
    return 1;
}
static inline s32 placement_visible(void) {
    u8 *getInputFlags(void);
    s32 result = 1;
    if (!getInputFlags()[0] && !getInputFlags()[31])
        result = 0;
    return result;
}

static inline s32 placement_revealed(void) {
    M2C_UNK get_query_state(void);
    s32 query_state_is_active(void);
    s32 result = 1;
    if (!placement_visible()) {
        get_query_state();
        if (!query_state_is_active())
            result = 0;
    }
    return result;
}
s32 func_020370b4(void *arg0)
{
  void bit_array2_d_init_empty(void *);
  void *new_var;
  void func_020eeb1c(void *, s32, s32);
  void func_021104b4(s32, void *, s32);
  void func_020f2a50(void *, s32, s32);
  void func_020f2a88(void *, void *);
  s32 func_020a4530(void *);
  s32 func_020a4524(void *);
  s32 func_02036d1c(void *, void *, void *);
  extern u8 data_021530a0[];
  extern void *data_02156cb0;
  void func_020eeaa8(void *);
  void bit_array2_d_set_bit(void *, s32, s32, s32);
  s32 func_020eebf4(void *, s32, s32);
  void func_0200159c(void *, void *);
  s32 func_020a3f44(void *);
  void *floor_get_tile_pos(void *, u8);
  void func_020f2bd4(void *, void *);
  void func_020f2bbc(void *, u8, u8);
  void func_0207d238(void *, void *, void *);
  s32 func_0207d2bc(void *);
  void func_0207d424(void *, void *);
  void func_020ef118(void *, s32);
  void func_020ef144(void *);
  s32 func_020ef1d0(void *);
  void *func_020ef1e0(void *, s32);
  void *func_020872dc(void *);
  s32 func_0208727c(void *);
  s32 func_02001938(void *, void *, void *, void *, s32, s32, s32, s32);
  void func_0203cbb8(void *, void *, s32);
  u8 *func_020092a8(void);
  s32 func_020a186c(void);
  s32 func_020a223c(void);
  extern void *data_02152030;
  extern u8 data_0214ad09;
  extern u8 data_02157599[2];
  extern u8 data_02149308[];
  extern void *data_021569e4;
  u8 color;
  u32 grid[6];
  u32 q118[3];
  u32 q10c[3];
  u32 q100[3];
  u32 list[16];
  u32 qb4[3];
  s16 pos[4];
  s16 size[4];
  s16 end[4];
  u32 p94[2];
  u32 p8c[2];
  s16 extra[4];
  u32 p7c[2];
  u32 p74[2];
  u32 p6c[2];
  u32 p64[2];
  u32 p5c[2];
  u32 p54[2];
  u32 p4c[2];
  u32 p44[2];
  u32 p3c[2];
  u8 pair37[2];
  u8 pair35[2];
  u8 pair33[2];
  u8 mask32;
  u8 mask31;
  u8 mask30;
  u8 owner2f;
  u8 owner2e;
  u8 owner2c;
  u8 owner2d;
  s32 x;
  s32 y;
  s32 i;
  s32 j;
  s32 found;
  u8 special;
  s32 xx;
  s32 yy;
  s32 visible;
  s32 check;
  u8 result;
  s32 invalid;
  s32 expanded;
  void *map;
  void *unit;
  void * volatile other;
  void *obj;
  void *self;
  s32 t;
  s32 large;
  self = arg0;
  bit_array2_d_init_empty(grid);
  expanded = 0;
  result = 1;
  color = 79;
  func_021104b4(31, data_021530a0, 1536);
  func_020f2a50(pos, ((u8 *) self)[32], ((u8 *) self)[33]);
  func_020f2a50(size, ((u8 *) self)[4], ((u8 *) self)[5]);
  obj = *((void **) (((u8 *) self) + 8));
  if (obj)
  {
    large = placement_kind(obj);
    if (large || (((u8 *) (*((void * volatile *) (((u8 *) obj) + 8))))[92] == 16))
    {
      func_020f2a50(extra, 2, 2);
      size[2] += extra[2];
      size[3] += extra[3];
      pos[2]--;
      pos[3]--;
      expanded = 1;
    }
  }
  func_020eeb1c(grid, size[2], size[3]);
  func_020f2a88(end, pos);
  end[2] += size[2];
  end[3] += size[3];
  special = 0;
  invalid = 0;
  if ((((pos[3] < 0) || (pos[2] < 0)) || ((end[3] - 1) > (func_020a4530(data_02156cb0) - 1))) || ((end[2] - 1) > (func_020a4524(data_02156cb0) - 1)))
  {
    invalid = 1;
  }
  if (((*((void **) (((u8 *) self) + 8))) && (((u8 *) (*((void **) (((u8 *) (*((void **) (((u8 *) self) + 8)))) + 8))))[92] == 13)) && (pos[3] < 2))
  {
    invalid = 1;
  }
  if ((*((void **) (((u8 *) self) + 8))) && (((u8 *) (*((void **) (((u8 *) (*((void **) (((u8 *) self) + 8)))) + 8))))[92] == 9))
  {
    map = data_02156cb0;
    for (i = 0; i < func_020a3f44(map); i++)
    {
      mask32 = 0;
      if (*((void **) (((u8 *) self) + 8)))
      {
        func_0200159c(&owner2f, *((void **) (((u8 *) self) + 8)));
        mask32 |= owner2f;
      }
      else
      {
        mask32 |= data_0214ad09;
      }
      func_020f2bd4(p94, floor_get_tile_pos(map, (u8) i));
      func_0207d238(q118, p94, &mask32);
      pair37[1] = data_02157599[1];
      pair37[0] = data_02157599[0];
      if (func_02001938(*((void **) (((u8 *) self) + 8)), q118, p94, data_02149308, 0, func_0208727c(pair37), 0, 1))
      {
        func_020f2bbc(p7c, ((u8 *) p94)[4], ((u8 *) p94)[5]);
        func_0203cbb8(*((void **) (((u8 *) (&data_02152030)) + 4)), p7c, 78);
        func_020f2bbc(p74, (u8) (((u8 *) p94)[4] + 1), ((u8 *) p94)[5]);
        func_0203cbb8(*((void **) (((u8 *) (&data_02152030)) + 4)), p74, 78);
        func_020f2bbc(p6c, ((u8 *) p94)[4], (u8) (((u8 *) p94)[5] + 1));
        func_0203cbb8(*((void **) (((u8 *) (&data_02152030)) + 4)), p6c, 78);
        func_020f2bbc(p64, (u8) (((u8 *) p94)[4] + 1), (u8) (((u8 *) p94)[5] + 1));
        func_0203cbb8(*((void **) (((u8 *) (&data_02152030)) + 4)), p64, 78);
      }
    }

  }
  if ((*((void **) (((u8 *) self) + 8))) && (((u8 *) (*((void **) (((u8 *) (*((void **) (((u8 *) self) + 8)))) + 8))))[92] == 16))
  {
    invalid = 1;
    for (y = pos[3]; y < end[3]; y++)
    {
      for (x = pos[2]; x < end[2]; x++)
      {
        if ((((y < 0) || (x < 0)) || (y >= func_020a4530(data_02156cb0))) || (x >= func_020a4524(data_02156cb0)))
        {
          continue;
        }
        mask31 = 0;
        if (*((void **) (((u8 *) self) + 8)))
        {
          func_0200159c(&owner2e, *((void **) (((u8 *) self) + 8)));
          mask31 |= owner2e;
        }
        else
        {
          mask31 |= data_0214ad09;
        }
        func_020f2bbc(p5c, (u8) x, (u8) y);
        func_0207d238(q10c, p5c, &mask31);
        if ((((y != pos[3]) && (y != (end[3] - 1))) && (x != pos[2])) && (x != (end[2] - 1)))
        {
          continue;
        }
        func_0207d2bc(q10c);
        if ((func_0207d2bc(q10c) != 0) && (func_0207d2bc(q10c) != 2))
        {
          continue;
        }
        func_020f2bbc(p54, (u8) x, (u8) y);
        owner2d = data_0214ad09;
        func_0207d238(q100, p54, &owner2d);
        func_020ef118(list, 1);
        func_0207d424(q100, list);
        found = 0;
        for (j = 0; j < func_020ef1d0(list); j++)
        {
          if (func_020872dc(func_020ef1e0(list, j)))
          {
            unit = func_020872dc(func_020ef1e0(list, j));
            if (((u8 *) (*((void **) (((u8 *) (*((void **) (((u8 *) unit) + 352)))) + 8))))[92] == 17)
            {
              found = 1;
              break;
            }
          }
        }

        if (found)
        {
          invalid = 1;
          func_020ef144(list);
          break;
        }
        invalid = 0;
        func_020ef144(list);
      }

    }

  }
  if ((*((void **) (((u8 *) self) + 8))) && (((u8 *) (*((void **) (((u8 *) (*((void **) (((u8 *) self) + 8)))) + 8))))[92] == 17))
  {
    special = 1;
    color = (func_02036d1c(self, pos, end)) ? (79) : (63);
  }
  for (y = pos[3]; y < end[3]; y++)
  {
    for (x = pos[2]; x < end[2]; x++)
    {
      if ((((y < 0) || (x < 0)) || (y >= func_020a4530(data_02156cb0))) || (x >= func_020a4524(data_02156cb0)))
      {
        continue;
      }
      mask30 = 0;
      if (*((void **) (((u8 *) self) + 8)))
      {
        func_0200159c(&owner2c, *((void **) (((u8 *) self) + 8)));
        mask30 |= owner2c;
      }
      else
      {
        mask30 |= data_0214ad09;
      }
      func_020f2bbc(p4c, (u8) x, (u8) y);
      func_0207d238(qb4, p4c, &mask30);
      if (!special)
      {
        color = 79;
      }
      other = *((void **) (((u8 *) data_021569e4) + 16));
      check = 1;
      visible = 1;
      visible = placement_visible();
      if (!visible)
      {
        func_020a186c();
        if (!func_020a223c())
        {
          check = 0;
        }
      }
      visible = 1;
      if ((!check) && (!func_020eebf4(other, x, y)))
      {
        visible = 0;
      }
      if (!special)
      {
        if (((*((s32 *) (((u8 *) self) + 16))) != 2) && (!visible))
        {
          color = 63;
        }
        else
        {
          obj = *((void **) (((u8 *) self) + 8));
          if (!obj)
          {
            if (!((u8 *) self)[13])
            {
              color = 63;
            }
          }
          else
            if (((u8 *) (*((void **) (((u8 *) obj) + 8))))[92] == 9)
          {
            color = 63;
            new_var = data_02156cb0;
            map = new_var;
            for (i = 0; i < func_020a3f44(map); i++)
            {
              func_020f2bd4(p8c, floor_get_tile_pos(map, (u8) i));
              pair35[1] = data_02157599[1];
              pair35[0] = data_02157599[0];
              if ((((func_02001938(*((void **) (((u8 *) self) + 8)), qb4, p8c, data_02149308, 0, func_0208727c(pair35), 0, 1) && (x >= ((u8 *) p8c)[4])) && (x <= (((u8 *) p8c)[4] + 1))) && (y >= ((u8 *) p8c)[5])) && (y <= (((u8 *) p8c)[5] + 1)))
              {
                color = 79;
                break;
              }
            }

          }
          else
            if (!invalid)
          {
            pair33[1] = data_02157599[1];
            pair33[0] = data_02157599[0];
            if (!func_02001938(*((void **) (((u8 *) self) + 8)), qb4, ((u8 *) self) + 28, data_02149308, 0, func_0208727c(pair33), 0, 1))
            {
              color = 63;
            }
          }
          else
          {
            color = 63;
          }
        }
      }
      yy = y;
      xx = x;
      if (expanded)
      {
        if (y == pos[3])
        {
          yy = y + 1;
        }
        else
          if (y == (end[3] - 1))
        {
          yy = y - 1;
        }
        if (x == pos[2])
        {
          xx++;
        }
        else
          if (x == (end[2] - 1))
        {
          xx--;
        }
      }
      if ((yy != y) || (xx != x))
      {
        check = 0;
        obj = *((void **) (((u8 *) self) + 8));
        if (obj && (((u8 *) (*((void **) (((u8 *) obj) + 8))))[92] == 16))
        {
          check = 1;
        }
        if ((color == 63) && (!check))
        {
          func_020f2bbc(p44, (u8) xx, (u8) yy);
          func_0203cbb8(*((void **) (((u8 *) (&data_02152030)) + 4)), p44, color);
          if (color == 63)
          {
            result = 0;
          }
          bit_array2_d_set_bit(grid, xx - pos[2], yy - pos[3], 1);
        }
      }
      else
        if (!func_020eebf4(grid, (u8) (x - pos[2]), (u8) (y - pos[3])))
      {
        func_020f2bbc(p3c, (u8) x, (u8) y);
        func_0203cbb8(*((void **) (((u8 *) (&data_02152030)) + 4)), p3c, color);
        if (color == 63)
        {
          result = 0;
        }
      }
    }

  }

  ((u8 *) (*((void **) (((u8 *) (&data_02152030)) + 4))))[104] = 1;
  func_020eeaa8(grid);
  return result;
}

u8 func_02037b9c(void *arg0) {
    void u16_array_fill(s32, void *, s32);
    void fx_vec_init(void *);
    void fx_abs(void *, void *);
    s32 fx_greater(void *, void *);
    s32 abs_i32(s32);
    void fx_div_q12_by_int(s32 *, s32 *, s32);
    void vector2f_init_xy(void *, s32 *, s32 *);
    void fx_copy(s32 *, s32 *);
    void vector2u8_init(void *);
    void func_0203cbb8(void *, void *, s32);
    void fx_accumulate(void *, s32 *, s32 *);
    u8 *getInputFlags(void);
    M2C_UNK get_query_state(void);
    s32 query_state_is_active(void);
    s32 field_tile_is_visible(void *, s32, s32);
    s32 func_020016ac(void *, void *, void *, s32, s32, s32);
    s32 get_floor_tile_count(void *);
    void *floor_get_tile_pos(void *, u8);
    void copy_byte_board_pos(void *, void *);
    extern u8 g_field_map_tilemap[];
    extern void *g_field_view;
    extern u8 g_default_pos_pair[];
    extern void *g_current_floor;
    extern void *g_field_holder;
    u8 delta[12];
    u8 offset[12];
    u8 query[12];
    u8 cell[8];
    u8 point[8];
    s32 xvec[2];
    s32 yvec[2];
    s32 stepX;
    s32 stepY;
    s32 point2;
    s32 corner2;
    s32 tmpY;
    s32 tmpX;
    s32 destY;
    s32 deltaY;
    s32 destX;
    s32 deltaX;
    s32 steps;
    void *terrain;
    u32 stepIndex;
    s32 color;
    s32 canPlace;
    s32 temp;
    u8 result;
    /* Preview a placement path: step one grid cell at a time from the placement's
     * start tile (arg0+32/33) toward its destination (arg0+24/25), testing terrain
     * and unit occupancy and drawing markers (color 79 = clear, 63 = blocked).
     * The hidden/revealed checks mirror placement_visible/placement_revealed.
     * NOTE: the x/y setup and per-step updates have the same execution, differing
     * only by axis (offset +4 vs +8). Sets the preview flag on exit. */
    result = 1;
    u16_array_fill(31, g_field_map_tilemap, 1536);
    fx_vec_init(delta);
    fx_vec_init(offset);
    steps = (((u8 *)arg0)[24] - ((u8 *)arg0)[32]) << 12;
    *(s32 *)(delta + 4) = steps;
    *(s32 *)(delta + 8) = (((u8 *)arg0)[25] - ((u8 *)arg0)[33]) << 12;
    xvec[1] = steps;
    fx_abs(&xvec[0], &xvec[1]);
    yvec[1] = *(s32 *)(delta + 8);
    fx_abs(&yvec[0], &yvec[1]);
    if (fx_greater(&xvec[0], &yvec[0]))
        steps = abs_i32(((u8 *)arg0)[24] - ((u8 *)arg0)[32]);
    else
        steps = abs_i32(((u8 *)arg0)[25] - ((u8 *)arg0)[33]);
    if (steps) {
        fx_div_q12_by_int(&stepX, (s32 *)(delta + 4), steps);
        fx_div_q12_by_int(&stepY, (s32 *)(delta + 8), steps);
    }
    point2 = 0;
    corner2 = 0;
    vector2f_init_xy(query, &point2, &corner2);
    tmpX = *(s32 *)(query + 4);
    fx_copy((s32 *)(offset + 4), &tmpX);
    tmpY = *(s32 *)(query + 8);
    fx_copy((s32 *)(offset + 8), &tmpY);
    vector2u8_init(cell);
    stepIndex = 0;
    do {
        color = 63;
        cell[4] = ((u8 *)arg0)[32];
        cell[5] = ((u8 *)arg0)[33];
        cell[4] += *(s32 *)(offset + 4) >> 12;
        cell[5] += *(s32 *)(offset + 8) >> 12;
        terrain = *(void **)((u8 *)g_field_view + 16);
        canPlace = 1;
        temp = 1;
        if (getInputFlags()[0] == 0 && getInputFlags()[31] == 0)
            temp = 0;
        if (temp == 0) {
            get_query_state();
            if (query_state_is_active() == 0)
                canPlace = 0;
        }
        if (canPlace == 0 && field_tile_is_visible(terrain, cell[4], cell[5]) == 0) {
            color = 63;
            goto scan;
        }
        if (func_020016ac(*(void **)((u8 *)arg0 + 8), cell, g_default_pos_pair, 0, 0, 0)) {
            color = 79;
            canPlace = (s32)g_current_floor;
            for (temp = 0; temp < get_floor_tile_count((void *)canPlace); temp++) {
                copy_byte_board_pos(point, floor_get_tile_pos((void *)canPlace, (u8)temp));
                if (cell[4] <= point[4] && cell[4] + 1 >= point[4] && cell[5] >= point[5] && cell[5] - 1 <= point[5]) {
                    color = 63;
                    break;
                }
            }
        }
    scan:
        if (color == 63)
            result = 0;
        func_0203cbb8(*(void **)((u8 *)&g_field_holder + 4), cell, color);
        deltaX = *(s32 *)(delta + 4);
        fx_accumulate(&destX, (s32 *)(offset + 4), &deltaX);
        deltaY = *(s32 *)(delta + 8);
        fx_accumulate(&destY, (s32 *)(offset + 8), &deltaY);
        stepIndex++;
    } while (stepIndex <= (u32)steps);
    *(u8 *)(*(void **)((u8 *)&g_field_holder + 4) + 104) = 1;
    return result;
}

void fx_div_q12_by_int(s32 *out, s32 *value, s32 divisor) {
    s32 fixed_div_q12(s32, s32);
    s32 quotient;

    /* Divide the Q12 fixed-point *value by an integer count: scale the divisor to
     * Q12 with << 12, then store the quotient both back into *value and into *out.
     * NOTE (same execution): fx_div_q12_by_q12 runs the same divide-and-write-both body
     * but reads an already-Q12 divisor from a pointer instead of shifting a count. */
    quotient = fixed_div_q12(*value, divisor << 12);
    *value = quotient;
    *out = quotient;
}

/* Resolves the map-follow camera mode stored in the field cursor's placement byte.
 * The mode is recomputed only when the active input object's toggle bit differs
 * from the stored flip state and the camera has settled (mode 5): a single-tile
 * placement uses the path preview, other placements the region preview. Otherwise
 * the field tilemap and placement preview are cleared. The map-follow cursor is
 * then updated and dialog event 0 dispatched when no unit is on the selected tile.
 * No same-execution twin is known. */
u8 field_cursor_resolve_camera_mode(void *cursor) {
    void update_map_follow_cursor(void *);
    s32 func_020370b4(void *);
    u8 func_02037b9c(void *);
    void field_map_clear_highlight(void *);
    s32 get_selected_unit(void *);
    void overlay_dispatch_cancel_event(void);
    s32 camera_mode_is_settled(void);
    extern u8 data_02151344;
    extern void *g_field_holder;
    extern u8 g_selected_board_pos[2];
    extern void *g_item_objects;
    u8 boardPos[2];
    s32 toggleChanged = 0;
    void *activeObj;
    FieldInputFlags *inputFlags;
    s32 cursorMode;

    *(u8 *)((u8 *)cursor + FIELD_CURSOR_PLACEMENT) = toggleChanged;
    activeObj = *(void **)((u8 *)&g_item_objects + ACTIVE_ITEM_OBJ_SLOT);
    if (activeObj != NULL) {
        inputFlags = *(FieldInputFlags **)((u8 *)activeObj + ACTIVE_OBJ_INPUT_FLAGS);
        if (inputFlags != NULL) {
            if (inputFlags->bit1 ^ data_02151344) {
                toggleChanged = 1;
            }
        }
        if (toggleChanged != 0 && camera_mode_is_settled() != 0) {
            cursorMode = *(s32 *)((u8 *)cursor + FIELD_CURSOR_MODE);
            if (cursorMode != 0 && cursorMode == 1) {
                *(u8 *)((u8 *)cursor + FIELD_CURSOR_PLACEMENT) = func_02037b9c(cursor);
            } else {
                *(u8 *)((u8 *)cursor + FIELD_CURSOR_PLACEMENT) = func_020370b4(cursor);
            }
        } else {
            goto fail;
        }
    } else {
    fail:
        field_map_clear_highlight(*(void **)((u8 *)&g_field_holder + FIELD_SCENE_PTR));
    }

    update_map_follow_cursor(cursor);
    boardPos[1] = g_selected_board_pos[1];
    boardPos[0] = g_selected_board_pos[0];
    if (get_selected_unit(boardPos) == 0) {
        overlay_dispatch_cancel_event();
    }
    return *(u8 *)((u8 *)cursor + FIELD_CURSOR_PLACEMENT);
}

s32 query_team_has_inventory_owner(s32 team) {
    s32 team_state_contains_kind(s32, s32);
    s32 sim_dir_effect_get(void);
    M2C_UNK get_query_state(void);
    M2C_UNK get_queried_team_ref(void);
    s32 queriedState;
    s32 hasOwner;

    /* Does the queried team's kind list hold this inventory team's owner ref?
       The field palette uses the answer to brighten the matching team's row.
       NOTE (same execution): unit_is_on_query_team shares this whole query/team-state
       prefix and membership test, but checks SIM_ENT_TEAM_REF instead. */
    get_query_state();
    get_queried_team_ref();
    queriedState = sim_dir_effect_get();
    hasOwner = 0;
    if (queriedState == 0)
        goto done;
    if (team_state_contains_kind(queriedState, team + INVENTORY_PLAYER_REF) != 0)
        hasOwner = 1;
done:
    return hasOwner;
}

/* Returns 1 when the entity's SIM_ENT_TEAM_REF byte is listed in the kind vector
 * of the direction-effect team state registered for that same byte, i.e. when the
 * unit's team is part of the active field query; 0 when no team state resolves.
 * Same execution as query_team_has_inventory_owner, which runs this check on a sim team
 * object (SIM_TEAM_QUERY_TYPE instead of SIM_ENT_TEAM_REF). */
s32 unit_is_on_query_team(s32 unit) {
    s32 team_state_contains_kind(s32, s32);
    s32 sim_dir_effect_get(void);
    M2C_UNK get_query_state(void);
    M2C_UNK get_queried_team_ref(void);
    s32 teamState;
    s32 onQueryTeam;

    get_query_state();
    get_queried_team_ref();
    teamState = sim_dir_effect_get();
    onQueryTeam = 0;
    if (teamState == 0)
        goto done;
    if (team_state_contains_kind(teamState, unit + SIM_ENT_TEAM_REF) != 0)
        onQueryTeam = 1;
done:
    return onQueryTeam;
}
