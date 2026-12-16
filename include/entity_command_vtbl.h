#ifndef ENTITY_COMMAND_VTBL_H
#define ENTITY_COMMAND_VTBL_H

#include "common.h"

#pragma cplusplus on
/* Slot interface every simulated entity command exposes through the pointer at +0.
 * Slots 0-10 are the command lifecycle/state hooks; slot 11 is the reject gate
 * (nonzero means the command ignores the entity); slots 12-16 are additional hooks
 * used by the larger command classes. */
struct EntityCommandVtbl {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual s32 m11(M2C_UNK);
    virtual void m12();
    virtual void m13();
    virtual void m14(s32);
    virtual void m15(s32);
    virtual void m16(s32);
};

#pragma cplusplus off

#endif
