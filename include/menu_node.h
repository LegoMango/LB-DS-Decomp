#ifndef MENU_NODE_H
#define MENU_NODE_H
#include "common.h"

#pragma cplusplus on
/* Vtable of the game's menu-tree nodes, shared by the menu-screen units.
 * Slot 0/1 are the non-deleting and deleting destructors, slot 3 (next)
 * returns the node's next child/sibling, and slot 12 (m12) is the
 * teardown/selection-reset veto gate (0 refuses the reset).  Units that only
 * use the first four slots share this full layout. */
struct MenuNodeVtbl {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *next();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual s32 m12(s32);
};
/* Early units called this same 4-slot view TreeNode. */
typedef MenuNodeVtbl TreeNode;
/* main_020D6184.c calls the full 13-slot view by its generated name. */
#define C020d5788V MenuNodeVtbl
#pragma cplusplus off

#endif
