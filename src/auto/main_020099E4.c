/* 65 functions from 0x02009808 to 0x0200A808 (main), found by ds-decomp. */
#include "common.h"

#include "event_listener.h"

void AddText(void *manager, s32 textEffect) {
    void mutex_lock(void *);
    void s_list_push_back(void *, s32);
    void mutex_unlock(void *);

    struct {
        void *ptr;
        volatile u8 flag;
    } lock;

    /* Under the manager's listener/text-list mutex, append a text effect to the
     * list at EVENT_LISTENER_HEAD_OFF and release the mutex. NOTE (same execution):
     * the volatile lock-guard tail is shared with create_menu_entry and the other
     * mutex-protected list edits; only the list and body differ. */
    lock.ptr = (u8 *)manager + EVENT_LISTENER_LIST_LOCK_OFF;
    lock.flag = 1;
    mutex_lock(lock.ptr);
    s_list_push_back((u8 *)manager + EVENT_LISTENER_HEAD_OFF, textEffect);
    if (lock.flag != 0) {
        mutex_unlock(lock.ptr);
    }
    lock.flag = 0;
}

/* Registers a menu event listener: under the manager's pending-list mutex,
 * allocate a MENU_EVENT_OBJ_SIZE event of kind MENU_EVENT_EFFECT_KIND, fill it
 * with the event kind, callback and owner, register it through the hook chosen
 * by its allocator mode, queue it into the manager's pending bucket for that
 * kind and return it. Same execution: effect_arena_alloc_aligned / effect_realloc /
 * custom_allocator_realloc use the same lock-guard tail with a different body. */
void *create_menu_entry(void *manager, s32 eventKind, s32 callback, s32 owner, s32 regData, s32 regId) {
    void mutex_lock(void *);
    void mutex_unlock(void *);
    s32 resource_register_noop(void *, s32, s32);
    M2C_UNK event_listener_register_noop(s32, void *, s32, s32);
    void s_list_push_front_at4(void *, void *);
    extern M2C_UNK g_event_listener_mgr_vtable;
    extern s32 data_02150a98;

    struct {
        void *ptr;
        volatile u8 flag;
    } lock;
    void *listener;

    lock.ptr = (u8 *)manager + EVENT_LISTENER_PENDING_LOCK_OFF;
    lock.flag = 1;
    mutex_lock((u8 *)manager + EVENT_LISTENER_PENDING_LOCK_OFF);
    listener = (void *)event_listener_alloc(MENU_EVENT_OBJ_SIZE, &g_event_listener_mgr_vtable, MENU_EVENT_EFFECT_KIND);
    if (listener != NULL) {
        listener = event_listener_construct(listener, eventKind, callback, owner);
    }
    if (M2C_FIELD(listener, u8 *, MENU_EVENT_ALLOC_MODE_OFF) != 0) {
        event_listener_register_noop(data_02150a98, listener, regData, regId);
    } else {
        resource_register_noop(listener, regData, regId);
    }
    s_list_push_front_at4((u8 *)manager + EVENT_LISTENER_PENDING_BUCKETS_OFF + (eventKind * EVENT_LISTENER_BUCKET_SIZE), listener);
    if (lock.flag != 0) {
        mutex_unlock(lock.ptr);
    }
    lock.flag = 0;
    return listener;
}
void ref_handle_mark_release(void **handleSlot) {
    void *handle;

    /* Mark the object held in a ref-handle slot for release and empty the slot, doing
     * nothing when it is already empty. NOTE (same execution): no byte-identical twin;
     * hud_sound_voice_handle_clear uses the same null-check-then-clear-slot shape but
     * zeroes the held object's first word instead of setting its +12 release flag,
     * and ref_handle_mark_release_value is a variadic wrapper around this function. */
    handle = *handleSlot;
    if (handle == NULL) {
        return;
    }
    M2C_FIELD(handle, s8 *, REF_HANDLE_RELEASE_FLAG) = 1;
    *handleSlot = NULL;
}

void event_listener_release();

