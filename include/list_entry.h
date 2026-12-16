#ifndef LIST_ENTRY_H
#define LIST_ENTRY_H

#pragma cplusplus on
/* Two-slot view of the d_list_item vtable: f0 is the non-deleting destructor
 * and f1 the deleting destructor. Shared by the billboard menu-effect units. */
class ListEntryVirtual {
public:
    virtual void f0();
    virtual void f1();
};
#pragma cplusplus off

#endif
