#ifndef ANIM_INSTANCE_H
#define ANIM_INSTANCE_H
#include "common.h"

#pragma cplusplus on
/* Vtable interface shared by the animation instances held in an animation group:
 * m1 release, m2 tick, m3 play, m4 stop, m8 "still active". */
struct C200D300 {
    virtual s32 m0();
    virtual s32 m1();
    virtual s32 m2(s32 = 0);
    virtual s32 m3();
    virtual s32 m4();
    virtual s32 m5();
    virtual s32 m6();
    virtual s32 m7();
    virtual s32 m8();
};
#pragma cplusplus off

#endif
