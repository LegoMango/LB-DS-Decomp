/* 65 functions from 0x02009808 to 0x0200A808 (main), found by ds-decomp. */
#include "common.h"

#include "event_listener.h"

#pragma cplusplus on
extern "C" s32 effect_task_release(s32);
extern "C" void s_list_dtor(void *);
extern "C" void *s_list_pop_front(void *);
extern "C" void cxx_destroy_array(s32, s32, s32, void (*)(void *));
#pragma cplusplus on
extern "C" s32 *event_listener_mgr_clear_buckets(s32 *arg0) {
    u32 liveIndex;
    EventListenerNode *liveBucket;
    void *listener;
    u32 pendingIndex;
    EventListenerNode *pendingBucket;

    /* Release the manager's effect task, destroy every listener still queued in
     * the 65 live and 65 pending buckets, then tear down both bucket arrays and
     * the manager's own listener list.  The manager sits at +48 of the owning
     * simulation object.  NOTE (same execution): no other function runs this
     * exact bucket-clear sequence; event_listener_mgr_destroy (func_02009b30)
     * is a related but different routine that moves pending entries back into
     * the live buckets under a lock before draining them. */
    effect_task_release(*(s32 *)arg0);
    *(s32 *)arg0 = 0;
    liveBucket = (EventListenerNode *)((u8 *)arg0 + EVENT_LISTENER_LIVE_BUCKETS_OFF);
    liveIndex = 0;
    goto check_live;
drain_live:
    if (((EventListenerNode *)((u8 *)arg0 + EVENT_LISTENER_LIVE_BUCKETS_OFF))[liveIndex].field != 0) {
        do {
            listener = s_list_pop_front(liveBucket);
            if (listener != 0) {
                ((EventListener *)listener)->destroy();
            }
        } while (((EventListenerNode *)((u8 *)arg0 + EVENT_LISTENER_LIVE_BUCKETS_OFF))[liveIndex].field != 0);
    }
    liveBucket++;
    liveIndex++;
check_live:
    if (liveIndex < EVENT_LISTENER_BUCKET_COUNT) goto drain_live;
    pendingBucket = (EventListenerNode *)((u8 *)arg0 + EVENT_LISTENER_PENDING_BUCKETS_OFF);
    pendingIndex = 0;
    goto check_pending;
drain_pending:
    if (((EventListenerNode *)((u8 *)arg0 + EVENT_LISTENER_PENDING_BUCKETS_OFF))[pendingIndex].field != 0) {
        do {
            listener = s_list_pop_front(pendingBucket);
            if (listener != 0) {
                ((EventListener *)listener)->destroy();
            }
        } while (((EventListenerNode *)((u8 *)arg0 + EVENT_LISTENER_PENDING_BUCKETS_OFF))[pendingIndex].field != 0);
    }
    pendingBucket++;
    pendingIndex++;
check_pending:
    if (pendingIndex < EVENT_LISTENER_BUCKET_COUNT) goto drain_pending;
    cxx_destroy_array((s32)((u8 *)arg0 + EVENT_LISTENER_PENDING_BUCKETS_OFF), EVENT_LISTENER_BUCKET_COUNT, EVENT_LISTENER_BUCKET_SIZE, s_list_dtor);
    cxx_destroy_array((s32)((u8 *)arg0 + EVENT_LISTENER_LIVE_BUCKETS_OFF), EVENT_LISTENER_BUCKET_COUNT, EVENT_LISTENER_BUCKET_SIZE, s_list_dtor);
    s_list_dtor((u8 *)arg0 + EVENT_LISTENER_HEAD_OFF);
    return arg0;
}
#pragma cplusplus off
