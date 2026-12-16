/* 64 functions from 0x02002F38 to 0x02003F30 (main), found by ds-decomp. */
#include "common.h"

struct Pair { u8 x; u8 y; };

void *callback_base_destroy(void *arg0);

/* Tear down an event listener's callback-entry dispatch list: invoke each
 * entry's callback, release each entry through its vtable unless the head's
 * preserve flag is set (then just clear the head's registered flag), and null
 * the list head. arg1 is unused on this teardown path.
 * NOTE (same execution): dispatches and releases the entries in exactly the
 * same order as the matched func_0200b820. */
s32 event_listener_callback_list_teardown(void *listener, s32 arg1) {
    u8 callback_entry_is_preserved(void *);
    void callback_entry_invoke(void *, s32);
    void callback_base_noop();
    u8 *listenerBytes = (u8 *)listener;
    void *entry;
    s32 releaseEntries;
    void *finishedEntry;
    void *headEntry;

    (void)arg1;
    callback_base_noop(listenerBytes);
    entry = *(void **)(listenerBytes + LISTENER_DISPATCH_HEAD);
    releaseEntries = 1;
    if (entry != NULL) {
        if (callback_entry_is_preserved(entry) != 0) {
            releaseEntries = 0;
        }
    }
    if (entry != NULL) {
        do {
            callback_base_noop(listenerBytes);
            callback_entry_invoke(entry, (s32)listenerBytes);
            callback_base_noop(listenerBytes);
            finishedEntry = entry;
            entry = *(void **)((u8 *)entry + CALLBACK_ENTRY_NEXT);
            if (releaseEntries != 0 && finishedEntry != NULL) {
                ((void (*)(void *))*(void **)(*(void **)finishedEntry + CALLBACK_VTABLE_RELEASE))(finishedEntry);
            }
        } while (entry != NULL);
    }
    if (releaseEntries == 0) {
        headEntry = *(void **)(listenerBytes + LISTENER_DISPATCH_HEAD);
        if (headEntry != NULL) {
            *(u8 *)((u8 *)headEntry + CALLBACK_ENTRY_REGISTERED) = 0;
        }
    }
    *(void **)(listenerBytes + LISTENER_DISPATCH_HEAD) = NULL;
    return 0;
}
