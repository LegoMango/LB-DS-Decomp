/* 65 functions from 0x02009808 to 0x0200A808 (main), found by ds-decomp. */
#include "common.h"

#include "event_listener.h"

void *event_listener_mgr_init(void *mgr, s32 mode) {
    void s_list_init(void *);
    void s_list_dtor(void *);
    void zero_four_words(void *);
    void event_listener_mgr_destroy();
    s32 cxx_construct_array(void *, s32, s32, void (*)(void *), void (*)(void *));
    s32 effect_task_create(void *, void *, s32, void *, s32, s32);
    extern M2C_UNK g_event_listener_mgr_vtable;
    extern M2C_UNK g_effect_task_mgr;
    M2C_UNK *type;
    s32 taskKind;

    /* Initialise an event listener manager: clear its task handle, store the mode,
       build the listener list plus the 65 live and 65 pending-removal buckets,
       zero its three mutexes and register an effect-task with a mode-specific kind.
       No other function shares this exact body: event_listener_mgr_clear_buckets
       and event_listener_mgr_destroy tear the manager down in different ways. */
    M2C_FIELD(mgr, s32 *, EVENT_LISTENER_TASK_HANDLE_OFF) = 0;
    M2C_FIELD(mgr, s32 *, EVENT_LISTENER_MODE_OFF) = mode;
    s_list_init((u8 *)mgr + EVENT_LISTENER_HEAD_OFF);
    cxx_construct_array((u8 *)mgr + EVENT_LISTENER_LIVE_BUCKETS_OFF, EVENT_LISTENER_BUCKET_COUNT, EVENT_LISTENER_BUCKET_SIZE, s_list_init, s_list_dtor);
    cxx_construct_array((u8 *)mgr + EVENT_LISTENER_PENDING_BUCKETS_OFF, EVENT_LISTENER_BUCKET_COUNT, EVENT_LISTENER_BUCKET_SIZE, s_list_init, s_list_dtor);
    zero_four_words((u8 *)mgr + EVENT_LISTENER_LIST_LOCK_OFF);
    zero_four_words((u8 *)mgr + EVENT_LISTENER_PENDING_LOCK_OFF);
    zero_four_words((u8 *)mgr + EVENT_LISTENER_LOCK_C_OFF);
    type = &g_event_listener_mgr_vtable;
    switch (M2C_FIELD(mgr, s32 *, EVENT_LISTENER_MODE_OFF)) {
    case EVENT_LISTENER_MODE_STANDALONE:
        taskKind = EVENT_LISTENER_TASK_KIND_STANDALONE;
        break;
    case EVENT_LISTENER_MODE_SIMULATION:
        taskKind = EVENT_LISTENER_TASK_KIND_SIMULATION;
        break;
    }
    M2C_FIELD(mgr, s32 *, EVENT_LISTENER_TASK_HANDLE_OFF) = effect_task_create(&g_effect_task_mgr, type, taskKind, event_listener_mgr_destroy, (s32)mgr, 0);
    return mgr;
}
