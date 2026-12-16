/* 3 functions from 0x0216A2E0 to 0x0216A774 (ov005), found by ds-decomp. */
/* Overlay 005 entry-point registration only; the dispatcher lives in ov005_0216A2E8.c. */
#include "common.h"

#pragma thumb on

#pragma thumb on

/* Install overlay 005's event entry trampoline as the active overlay handler.
 * NOTE (same execution): every overlay's registration stub installs its own entry
 * trampoline through overlay_entry_point_set the same way; only the installed
 * trampoline address differs. */
void ov005_register_entry_point(void) {
    extern void ov005_overlay_entry();
    overlay_entry_point_set(&ov005_overlay_entry);
}
