#ifndef STORE_ITEM_CATALOG_VTBL_H
#define STORE_ITEM_CATALOG_VTBL_H
#include "common.h"

#pragma cplusplus on
/* Vtable of a store-item catalog object, shared by the user-store tabs.  Slots
 * 0..7 are the object's callbacks; slot 8 (m8) returns its rank (1..3) and
 * slot 2 (m2) the extra-item predicate. */
struct StoreItemCatalogVtbl {
    virtual void m0();
    virtual void m1();
    virtual s32 m2();
    virtual void *m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual s32 m8();
};
#pragma cplusplus off

#endif
