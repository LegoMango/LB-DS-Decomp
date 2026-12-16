/* 3 functions from 0x0216A2E0 to 0x0216A454 (ov003), found by ds-decomp. */
#include "common.h"

void ov003_overlay_entry(void *, s32);

#pragma thumb on
/* Overlay 003's entry trampoline: forwards the overlay event (owner, eventId)
 * to the overlay's event dispatcher, ov003_event_dispatch.
 * Same execution in every overlay: each ovNNN entry trampoline just tail-jumps
 * to its own ovNNN_event_dispatch; only the target function differs. */
void ov003_overlay_entry(void *owner, s32 eventId) {
    void ov003_event_dispatch(void *, s32);
    ov003_event_dispatch(owner, eventId);
}
