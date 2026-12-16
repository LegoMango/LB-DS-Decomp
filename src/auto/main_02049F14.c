/* 62 functions from 0x02049F14 to 0x0204AEE0 (main), found by ds-decomp. */
#include "common.h"
#include "event_listener.h"

#pragma thumb on

void script_sprite_notify_category_changed(void *);

void script_sprite_add(void *spriteManager, void *sprite, u8 hidden) {
    void d_list_push_back(void *, void *);
    void world_view_widget_blink_start(s32);
    extern void *g_ui_state;
    s32 activeObj;

    /* Append a script sprite to the manager's primary list. An explicit hidden flag is
     * written into the sprite's pending-visibility byte; when the sprite stays visible,
     * re-arm the world-view widget blink on the active UI object. NOTE (same execution):
     * script_sprite_objective_finished is the sibling path that queues a category and releases that blink
     * instead; no byte-identical twin of this add is known. */
    if (sprite != 0) {
        if (*(u8 *)((u8 *)sprite + SCRIPT_SPRITE_NODE_HIDDEN) == 0 && hidden != 0) {
            *(u8 *)((u8 *)sprite + SCRIPT_SPRITE_NODE_HIDDEN) = hidden;
        }
        d_list_push_back((u8 *)spriteManager + SCRIPT_SPRITE_MGR_PRIMARY_LIST, sprite);
        activeObj = *(s32 *)((u8 *)&g_ui_state + UI_STATE_ACTIVE_OBJ);
        if (activeObj != 0 && *(u8 *)((u8 *)sprite + SCRIPT_SPRITE_NODE_HIDDEN) == 0 && hidden == 0) {
            world_view_widget_blink_start(activeObj);
        }
    }
}

#pragma thumb on
void script_sprite_objective_finished(void *manager, void *objective) {
    void script_sprite_queue_category_unique(void *, u8);
    void world_view_widget_blink_stop(s32);
    extern void *g_ui_state;
    s32 activeObj;

    /* Queue the finished objective's category, then stop the world-view widget blink on
     * the active UI object unless the objective sprite is hidden. NOTE (same execution):
     * sibling of script_sprite_add, which arms that same blink when a visible sprite is
     * added; the two share the active-object load and hidden-byte guard. */
    script_sprite_queue_category_unique(manager, *(u8 *)((u8 *)objective + SCRIPT_SPRITE_NODE_CATEGORY));
    activeObj = *(s32 *)((u8 *)&g_ui_state + UI_STATE_ACTIVE_OBJ);
    if (activeObj != 0 && !*(u8 *)((u8 *)objective + SCRIPT_SPRITE_NODE_HIDDEN)) {
        world_view_widget_blink_stop(activeObj);
    }
}
void script_sprite_queue_category_unique(void *manager, u8 category) {
    void array_u8_push(void *);
    s32 index = 0;
    u8 *item;

    /* Queue a script-sprite category for a later move to the second list, but only once:
     * walk the manager's pending u8 array and return early if the category is already
     * present. NOTE (same execution): this array walk has the same shape as
     * script_sprite_apply_queued_categories and the mission_group flag walkers; those
     * consume or flag existing entries, while this one appends a new category. */
    if (*(volatile s32 *)((u8 *)manager + SCRIPT_SPRITE_MGR_PENDING_COUNT) <= 0) {
        goto end;
    }

    item = *(u8 **)((u8 *)manager + SCRIPT_SPRITE_MGR_PENDING_ITEMS);
    do {
        if (category == *item) {
            return;
        }
        index++;
        item++;
    } while (index < *(volatile s32 *)((u8 *)manager + SCRIPT_SPRITE_MGR_PENDING_COUNT));

end:
    array_u8_push((u8 *)manager + SCRIPT_SPRITE_MGR_PENDING_ARRAY);
}

#pragma thumb on
/* Flushes the manager's queued script-sprite categories: each queued category is moved
 * into the second list and then the queue array is cleared. NOTE (same execution):
 * script_sprite_move_category_to_second_list does the per-category move and script_sprite_queue_category_unique
 * appends categories to this queue; no byte-identical twin of this drain is known. */
void script_sprite_apply_queued_categories(void *manager) {
    void script_sprite_move_category_to_second_list(void *, u8);
    void array_u8_clear(void *);
    void *mgr = manager;
    s32 i = 0;

    /* Drain the manager's queued-category list: move every queued category's sprites
     * into the second list, then release the queue. NOTE (same execution): this walk
     * mirrors script_sprite_queue_category_unique's duplicate check, and the clear tail is the same as
     * gfx_list_clear / array_vector2u8_clear. */
    if (*(s32 *)((u8 *)mgr + SCRIPT_SPRITE_MGR_PENDING_COUNT) > 0) {
        do {
            script_sprite_move_category_to_second_list(mgr, *(u8 *)(*(u8 **)((u8 *)mgr + SCRIPT_SPRITE_MGR_PENDING_ITEMS) + i));
            i++;
        } while (i < *(s32 *)((u8 *)mgr + SCRIPT_SPRITE_MGR_PENDING_COUNT));
    }
    array_u8_clear((u8 *)mgr + SCRIPT_SPRITE_MGR_PENDING_ARRAY);
}

#pragma scheduling reset
