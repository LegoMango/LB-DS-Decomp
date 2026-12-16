/* 25 functions from 0x021081DC to 0x021091D0 (main), found by ds-decomp. */
#include "common.h"

extern M2C_UNK g_hud_graphic_system;

/* Release every sound/stream node owned by an acquired HUD graphic slot: drop one
 * playback reference, call the reader's finish callback, remove the slot's nodes
 * from the graphic stream list and from the item-archive context's stream list,
 * then free the slot.  NOTE (same execution): no byte-identical twin.  The closest
 * look-alikes (sim_unit_track_particle_effect, entity_track_effect) only manage a single effect
 * handle with the same "test a flag, call through, release" shape. */
void hud_graphic_slot_release_streams(void *slotArg) {
    void release_hud_graphic_slot(void *);
    void hud_graphic_release(void *);
    void hud_graphic_release_object_streams(void *, void *);
    extern u8 data_021659a0[];
    extern M2C_UNK g_hud_graphic_system;
    void (*finishCallback)(void *);

    struct HudGraphicSlot {
        u8 pad[HUD_GRAPHIC_FLAGS];
        s32 flags;
    };
    struct HudGraphicSlot *slot = (struct HudGraphicSlot *)slotArg;

    if (((slot->flags << 31) >> 31) == 0) {
        return;
    }
    hud_graphic_release(slot);
    finishCallback = *(void (**)(void *))((char *)slot + HUD_GRAPHIC_FINISH_CALLBACK);
    finishCallback(slot);
    hud_graphic_release_object_streams(data_021659a0, slot);
    if (M2C_FIELD(&g_hud_graphic_system, void **, HUD_SYS_CONTEXT) != NULL) {
        hud_graphic_release_object_streams((char *)M2C_FIELD(&g_hud_graphic_system, void **, HUD_SYS_CONTEXT) + ITEM_SUBLIST_STREAM_LIST, slot);
    }
    release_hud_graphic_slot(slot);
}

/* Retain a HUD graphic slot before playback: if it has no references yet, first
 * initialise its sound parts; if that fails, return 0 without retaining it.
 * Otherwise bump the slot's playback reference count and return 1.
 * NOTE (same execution): hud_graphic_release is the matching release counterpart on
 * this same refcount (it stops playback when the count reaches zero); neither
 * is a byte-identical whole-function twin of another routine. */
/* Retain a HUD graphic: on the first reference install its parts (bailing out if
 * that fails), then bump the slot's reference count.  NOTE (same execution): no
 * byte-identical twin; the decrement counterpart is hud_graphic_release, which stops
 * playback when the last reference goes away. */
s32 hud_graphic_retain(void *graphic, s32 partCount, u8 *partIds) {
    s32 hud_graphic_set_parts(void *, s32, u8 *);
    if (M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_REFCOUNT) == 0 && hud_graphic_set_parts(graphic, partCount, partIds) == 0) {
        return 0;
    }
    M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_REFCOUNT) = M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_REFCOUNT) + 1;
    return 1;
}

void hud_graphic_release(void *graphic) {
    M2C_UNK hud_graphic_stop_playback();
    s32 refCount;
    s32 newRefCount;

    /* Drop one playback reference on a HUD graphic: decrement its refcount and,
     * when the last reference goes away, stop its streamed playback.
     * NOTE (same execution): no byte-identical twin; hud_graphic_retain is the
     * matching acquire counterpart on this same refcount. */
    refCount = M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_REFCOUNT);
    if (refCount == 0) {
        return;
    }
    newRefCount = refCount - 1;
    M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_REFCOUNT) = newRefCount;
    if (newRefCount != 0) {
        return;
    }
    hud_graphic_stop_playback();
}

/* Start the HUD item-file worker sublist: launch its 1 KiB worker at `priority`,
 * initialise the stream list and its mutex, clear the wait words and wake it.
 * NOTE (same execution): card_file_sublist_init sets up its sublist the same way
 * (clear the job record, reset the job pointer, start a 1024-byte worker, wake). */
void item_file_sublist_init(void *sublist, s32 priority) {
    M2C_UNK sound_list_init(void *, M2C_UNK);
    M2C_UNK fs_sublist_init(void *, M2C_UNK *, void *, s32, s32, s32);
    M2C_UNK wake_file_sublist(void *);
    M2C_UNK zero_four_words(void *);
    extern M2C_UNK item_file_sublist_worker;
    fs_sublist_init(sublist, &item_file_sublist_worker, sublist, sublist + ITEM_SUBLIST_WAIT_OBJ, ITEM_SUBLIST_STACK_SIZE, priority);
    sound_list_init(sublist + ITEM_SUBLIST_STREAM_LIST, 0);
    zero_four_words(sublist + ITEM_SUBLIST_MUTEX);
    M2C_FIELD(sublist, s32 *, ITEM_SUBLIST_WAIT_NEXT) = 0;
    M2C_FIELD(sublist, s32 *, ITEM_SUBLIST_WAIT_OBJ) = 0;
    wake_file_sublist(sublist);
}

/* Remove every node belonging to one HUD graphic object from a sound/stream list,
 * recycling each removed node, with interrupts briefly disabled for the whole walk.
 * NOTE (same execution): no byte-identical twin.  func_021084c4 reuses the same
 * node+8 object match to find a single node, but does not walk or remove them all. */
void hud_graphic_release_object_streams(void *list, void *object) {
    M2C_UNK sound_list_remove(M2C_UNK, void *);
    void *sound_list_next(M2C_UNK, M2C_UNK);
    void hud_sound_node_recycle(M2C_UNK);
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);

    s32 irqState;
    void *node;
    void *nextNode;

    irqState = fs_irq_disable();
    node = sound_list_next((M2C_UNK)list, 0);
    if (node != NULL) {
        do {
            nextNode = sound_list_next((M2C_UNK)list, (M2C_UNK)node);
            if (M2C_FIELD(node, void **, HUD_SOUND_NODE_OBJECT) == object) {
                sound_list_remove((M2C_UNK)list, node);
                hud_sound_node_recycle((M2C_UNK)node);
            }
            node = nextNode;
        } while (nextNode != NULL);
    }
    fs_irq_restore(irqState);
}

/* Pop the first pending stream node off an item sublist's sound/stream list with
 * IRQs briefly disabled: unlink it and decrement the owning HUD graphic object's
 * queued-stream count.  Returns NULL when the list is empty.
 * NOTE (same execution): hud_sound_list_pop pops the first node of the HUD sound list
 * with the same disable/pop/remove/restore shape but without the count decrement. */
void *item_sublist_stream_pop(M2C_UNK streamList) {
    M2C_UNK sound_list_remove(M2C_UNK, void *);
    void *sound_list_next(M2C_UNK, M2C_UNK);
    s32 irqState;
    void *node;
    void *graphicObject;

    irqState = fs_irq_disable();
    node = sound_list_next(streamList, 0);
    if (node != NULL) {
        sound_list_remove(streamList, node);
        graphicObject = M2C_FIELD(node, void **, HUD_SOUND_NODE_OBJECT);
        M2C_FIELD(graphicObject, s32 *, HUD_GRAPHIC_STREAM_COUNT) = (s32)(M2C_FIELD(graphicObject, s32 *, HUD_GRAPHIC_STREAM_COUNT) - 1);
    }
    fs_irq_restore(irqState);
    return node;
}

/* Pop the first pending node off the HUD sound list with IRQs briefly disabled,
 * unlinking it and returning it; returns 0 when the list is empty. NOTE (same
 * execution): item_sublist_stream_pop uses the same disable/pop/remove/restore
 * shape but also decrements the owning graphic object's queued-stream count;
 * neither routine is a byte-identical whole-function twin. */
s32 hud_sound_list_pop(void) {
    extern M2C_UNK g_hud_sound_list;
    s32 irqState;
    s32 firstNode;

    irqState = fs_irq_disable();
    firstNode = sound_list_next(&g_hud_sound_list, 0);
    if (firstNode) {
        sound_list_remove(&g_hud_sound_list, firstNode);
    }
    fs_irq_restore(irqState);
    return firstNode;
}

/* Return a HUD sound/stream node to the free list with IRQs briefly disabled:
 * append it to g_hud_sound_list, the 12-byte header seeded with the eight
 * g_hud_sound_entries records by hud_graphic_system_init and popped by
 * hud_sound_list_pop. hud_graphic_release_object_streams removes nodes before
 * handing them here. NOTE (same execution): the disable/list-op/restore
 * skeleton is shared with hud_sound_list_pop, item_sublist_stream_pop and
 * hud_graphic_release_object_streams; no byte-identical whole-function twin. */
void hud_sound_node_recycle(M2C_UNK node) {
    M2C_UNK sound_list_append(M2C_UNK *, M2C_UNK);
    s32 fs_irq_disable();
    M2C_UNK fs_irq_restore(s32);
    extern M2C_UNK g_hud_sound_list;
    s32 irqState;

    irqState = fs_irq_disable();
    sound_list_append(&g_hud_sound_list, node);
    fs_irq_restore(irqState);
}

/* Release callback for a HUD graphic slot's managed payload object.  A release
 * whose handle does not match HUD_GRAPHIC_OBJECT is ignored; otherwise clear the
 * cached handle, size and payload count and stop any active playback.
 * NOTE (same execution): no byte-identical twin.  hud_graphic_slot_teardown
 * shares the two-mutex guard but tears down the graphic object itself instead. */
void hud_graphic_slot_object_release(s32 objectHandle, M2C_UNK objectSize, void *slot) {
    M2C_UNK hud_graphic_stop_playback(void *);
    M2C_UNK hud_graphic_slot_teardown(void *);
    M2C_UNK mutex_lock(M2C_UNK *);
    M2C_UNK mutex_unlock(M2C_UNK *);
    extern M2C_UNK g_hud_graphic_system;
    extern M2C_UNK g_hud_graphic_slot_mutex;
    (void)objectSize;

    if (objectHandle != M2C_FIELD(slot, s32 *, HUD_GRAPHIC_OBJECT)) {
        return;
    }
    mutex_lock(&g_hud_graphic_slot_mutex);
    if (M2C_FIELD(&g_hud_graphic_system, s32 *, HUD_SYS_CONTEXT) != 0) {
        mutex_lock((void *)((s8 *)M2C_FIELD(&g_hud_graphic_system, s32 *, HUD_SYS_CONTEXT) + ITEM_SUBLIST_MUTEX));
    }
    hud_graphic_slot_teardown(slot);
    M2C_FIELD(slot, s32 *, HUD_GRAPHIC_OBJECT) = 0;
    M2C_FIELD(slot, s32 *, HUD_GRAPHIC_SIZE) = 0;
    M2C_FIELD(slot, s8 *, HUD_GRAPHIC_COUNT) = 0;
    if ((s32)M2C_FIELD(slot, s32 *, HUD_GRAPHIC_REFCOUNT) > 0) {
        hud_graphic_stop_playback(slot);
        M2C_FIELD(slot, s32 *, HUD_GRAPHIC_REFCOUNT) = 0;
    }
    mutex_unlock(&g_hud_graphic_slot_mutex);
    if (M2C_FIELD(&g_hud_graphic_system, s32 *, HUD_SYS_CONTEXT) == 0) {
        return;
    }
    mutex_unlock((void *)((s8 *)M2C_FIELD(&g_hud_graphic_system, s32 *, HUD_SYS_CONTEXT) + ITEM_SUBLIST_MUTEX));
}

#pragma opt_strength_reduction off
/* Execution is identical to the original. The only byte-level difference is
 * the callee-saved register homes (target obj=r5/node=r6, ours obj=r6/node=r5),
 * a compiler register-allocation artefact that no C form reproduces here. */
