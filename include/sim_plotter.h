#ifndef SIM_PLOTTER_H
#define SIM_PLOTTER_H

/* Common vtable prefix shared by the simulation plotters (main_02056A74.c and
 * main_02057588.c). Slot 3 advances one simulation step from a unit and a target
 * tile; each concrete plotter installs its own slot-3 implementation. */
#pragma cplusplus on
class SimPlotterVtbl {
public:
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual s32 slot03Step(void *unit, void *targetTile);
};
static inline s32 sim_plotter_slot_03_call(void *plotter, void *unit, void *targetTile) {
    return ((SimPlotterVtbl *)plotter)->slot03Step(unit, targetTile);
}
#pragma cplusplus off

#endif
