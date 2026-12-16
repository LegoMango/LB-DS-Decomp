#ifndef EVENT_LISTENER_H
#define EVENT_LISTENER_H
#include "common.h"

/* One-byte value passed by value where the original ABI keeps the argument in
 * the low byte of a register (e.g. event refs and message cursors). */
typedef struct {
    u8 x;
} One;

#pragma cplusplus on
/* Event listener base: slot 0 is the non-deleting destructor, slot 1 releases
 * the listener back to its allocator. */
struct EventListener {
    virtual void dummy();
    virtual void destroy();
};
#define Cls0204a0e8 EventListener /* legacy name used elsewhere */
#pragma cplusplus off

/* Intrusive s_list node: +4 is the next link.  A list head keeps first (+4),
 * last (+8) and count (+0xC). */
typedef struct {
    u8 pad0[4];
    void *field;
    u8 pad1[8];
} EventListenerNode;
typedef EventListenerNode Entry020098e4; /* legacy name used elsewhere */
typedef EventListenerNode SListNode;

/* Event listener manager: the listener list head is at +8, the 65 live
 * buckets at +0x18 and the 65 pending-removal buckets at +0x428. */
typedef struct {
    s32 unk00;
    s32 unk04;
    u8 pad08[16];
    EventListenerNode a[65];
    EventListenerNode b[65];
} EventListenerMgr;
typedef EventListenerMgr H020098e4; /* legacy name used elsewhere */

void event_listener_release(M2C_UNK arg0);
void *event_listener_construct(void *arg0, s32 arg1, s32 arg2, s32 arg3);
M2C_UNK event_listener_alloc(s32 arg0, s32 arg1, s32 arg2);

#endif
