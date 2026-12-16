/* 62 functions from 0x02049F14 to 0x0204AEE0 (main), found by ds-decomp. */
#include "common.h"
#include "event_listener.h"

#pragma thumb on

void script_sprite_notify_category_changed(void *);

#pragma scheduling reset

#pragma peephole off
/* Moves every active script sprite of one category from the manager's primary
 * list to its secondary list, refreshes the HUD when a moved sprite is flagged
 * visible, and notifies listeners of the category change.
 * NOTE (same execution): no byte-identical twin; the walk-and-move pattern is
 * closest to remove_sprites_by_id (src/auto/main_0204A070.c), which walks both
 * lists and destroys matching nodes instead of moving them to the second list. */
void script_sprite_move_category_to_second_list(void *manager, u8 category) {
    void gfx_list_init(void *, void *, s32, s32);
    void func_020eed0c(void *);
    void array_s32_push(void *, void *);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_event(s32, s32);
    void d_list_remove(void *, void *);
    void d_list_push_back(void *, void *);
    void script_sprite_notify_category_changed(void *);
    extern M2C_UNK g_ui_effect_allocator;
    void *stack_list[9];
    void *node;
    s32 found;
    s32 pending;
    s32 i;
    s32 off;
    void *elem;
    void *temp;
    void *p;

    gfx_list_init(stack_list, &g_ui_effect_allocator, 258, 1);
    node = *(void **)((u8 *)manager + 12);
    found = 0;
    pending = 0;
    while (node != NULL) {
        if (category == *(u8 *)((u8 *)node + 18)) {
            if (*(u8 *)((u8 *)node + 16) == 0) {
                func_020eed0c(stack_list);
                return;
            }
            found = 1;
            if (*(u8 *)((u8 *)node + 17) == 0) {
                pending = 1;
            }
            array_s32_push(stack_list, node);
        }
        node = *(void **)((u8 *)node + 4);
    }
    if (found) {
        if (pending) {
            hud_set_effect_state_for_event(get_hud_context(), 11);
        }
        i = 0;
        if (i < *(s32 *)((u8 *)stack_list + 8)) {
            temp = (u8 *)manager + 48;
            off = i;
            p = (u8 *)manager + 8;
            manager = temp;
            do {
                elem = *(void **)((u8 *)(*(void ***)((u8 *)stack_list + 4)) + off);
                d_list_remove(p, elem);
                d_list_push_back(manager, elem);
                i++;
                off += 4;
            } while (i < *(s32 *)((u8 *)stack_list + 8));
        }
        script_sprite_notify_category_changed((void *)category);
    }
    func_020eed0c(stack_list);
}
