/* 35 functions from 0x0212137C to 0x02122060 (main), found by ds-decomp. */
#include "common.h"


/* State block exc_search_catch_types fills while searching the exception region table
   for the entry covering a return address. */
typedef struct EHSearch {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    u8 unk_10;
    u8 unk_11;
    u8 unk_12;
    u8 unk_13;
    s32 unk_14;
    u8 unk_18;
    u8 unk_19;
    u8 unk_1A;
    u8 unk_1B;
    s32 unk_1C;
    u8 unk_20;
    u8 unk_21;
    u8 unk_22;
    u8 unk_23;
} EHSearch;

void exc_search_catch_types(s32 base, s32 len, EHSearch *ctx);

/* MSL C++ EH action-stream dispatcher: copy the unwind/action context and exception state
 * into a scratch frame, then walk action records (via exc_fetch_action) until one matches.
 * Case 12 compares the thrown type against a catch clause (exc_match_type_name) and returns
 * on a hit; case 15 checks exception specs and installs the selected handler (exc_setup_catch);
 * cases 1, 14 and unknown opcodes take the fatal exc_terminate path. Returns the chosen record.
 * No same-execution twin: the related exc_find_catch_handler walker returns 0 instead of terminating
 * and performs the catch-type search, so its behaviour is different. */
u8 *exc_process_actions(excContext, actionCtx, outParam) void *excContext;
void *actionCtx;
s32 *outParam;
{
    M2C_UNK exc_peek_action_opcode(void *);
    void *exc_read_varint_unsigned(void *, s32 *);
    s32 exc_read_varint_signed(void *, s32 *);
    s32 exc_match_type_name(u8 *, u8 *, s32 *);
    s32 exc_check_exception_spec(s32, void *);
    void exc_setup_catch(void *, s32 *, void *, s32);
    M2C_UNK exc_terminate(void);
    s32 exc_fetch_action(void *);
    typedef struct {
        u32 w[21];
    } WordBlock;
    s32 state[41];
    s32 action, matched;
    u8 *cur;
    state[7] = ((s32 *)actionCtx)[0];
    state[8] = ((s32 *)actionCtx)[1];
    state[9] = ((s32 *)actionCtx)[2];
    state[10] = ((s32 *)actionCtx)[3];
    state[11] = ((s32 *)actionCtx)[4];
    state[12] = ((s32 *)actionCtx)[5];
    state[13] = ((s32 *)excContext)[0];
    state[14] = ((s32 *)excContext)[1];
    state[15] = ((s32 *)excContext)[2];
    state[16] = ((s32 *)excContext)[3];
    state[17] = ((s32 *)excContext)[4];
    state[18] = ((s32 *)excContext)[5];
    state[19] = ((s32 *)excContext)[6];
    *(WordBlock *)&state[20] = *(WordBlock *)&((s32 *)excContext)[7];
    action = exc_peek_action_opcode(&state[7]);
    for (;;) {
        switch (action) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            break;
        case 12: {
            u8 *actionRec = (u8 *)state[9];
            state[4] = (s32)actionRec[1] | ((s32)actionRec[2] << 8) | ((s32)actionRec[3] << 16) | ((s32)actionRec[4] << 24);
            cur = exc_read_varint_unsigned(actionRec + 5, &state[5]);
            exc_read_varint_signed(cur, &state[6]);
            matched = exc_match_type_name((u8 *)((s32 *)excContext)[0], (u8 *)state[4], outParam);
            if (matched != 0)
                goto done;
            break;
        }
        case 13:
            break;
        case 15:
            cur = exc_read_varint_unsigned((u8 *)state[9] + 1, &state[0]);
            cur = exc_read_varint_unsigned(cur, &state[1]);
            state[3] = exc_read_varint_signed(cur, &state[2]);
            matched = exc_check_exception_spec(((s32 *)excContext)[0], &state[0]);
            if (matched == 0)
                exc_setup_catch(excContext, (s32 *)actionCtx, &state[0], state[9]);
            break;
        case 16:
        case 17:
        case 18:
        case 19:
            break;
        case 1:
        case 14:
        default:
            exc_terminate();
            goto done;
        }
        action = exc_fetch_action(&state[7]);
    }
done:
    return (u8 *)state[9];
}

void exc_write_catch_frame(void *excContext, s32 catchFrameOffset, s32 catchTypeRank) {
    u8 *ctx = (u8 *)excContext;
    u8 *stackBase = *(u8 **)(ctx + EH_CTX_STACK_BASE);
    u8 *catchFrame = stackBase + catchFrameOffset;
    /* Build a catch frame at stackBase+offset: copy the thrown object, its type info
     * and the extra word, then store the caught value at +12.  A type name starting
     * with '*' instead points +12 at an inline slot (16) holding the thrown pointee
     * advanced by the match rank.  exc_setup_catch copies the first three words but
     * finishes differently; no same-execution twin. */
    *(u8 **)(stackBase + catchFrameOffset) = *(u8 **)(ctx + EH_CTX_THROW_VALUE);
    *(u8 **)(catchFrame + EH_CATCH_FRAME_TYPE_INFO) = *(u8 **)(ctx + EH_CTX_TYPE_INFO);
    *(u32 *)(catchFrame + EH_CATCH_FRAME_EXTRA) = *(u32 *)(ctx + EH_CTX_EXTRA);
    if (**(u8 **)(ctx + EH_CTX_TYPE_INFO) == EH_TYPE_NAME_POINTER_TAG) {
        *(u8 **)(catchFrame + EH_CATCH_FRAME_VALUE) = catchFrame + EH_CATCH_FRAME_INLINE;
        *(u8 **)(catchFrame + EH_CATCH_FRAME_INLINE) = **(u8 ***)(ctx + EH_CTX_THROW_VALUE) + catchTypeRank;
    } else {
        *(u8 **)(catchFrame + EH_CATCH_FRAME_VALUE) = *(u8 **)(ctx + EH_CTX_THROW_VALUE) + catchTypeRank;
    }
}

/* MSL C++ EH throw driver: locate the EH region covering the resume PC, find the
 * selected catch clause and its match rank, run cleanups up to it, write the catch
 * frame and jump to the handler. No same-execution twin: it is the sole caller of
 * exc_process_actions. */
void exc_throw(void *excContext) {
    void exc_setup_unwind_table(s32, void *);
    M2C_UNK exc_terminate(void);
    void exc_setup_action_stream(void *, void *);
    s32 exc_find_catch_handler(void *, void *);
    u8 *exc_process_actions(void *, void *, s32 *);
    void *exc_read_varint_unsigned(void *, s32 *);
    s32 exc_read_varint_signed(void *, s32 *);
    void exc_unwind_actions(void *, void *, void *);
    void exc_resume_at_handler(void *, void *, void (*)(void));
    s32 unwindState[6];
    s32 catchFrameOffset, handlerOffset;
    volatile s32 catchTypeOffset;
    s32 catchTypeRank;
    u8 *catchActionRec;
    exc_setup_unwind_table(M2C_FIELD(excContext, s32 *, EH_CTX_RESUME_PC), unwindState);
    if (unwindState[1] == 0)
        exc_terminate();
    exc_setup_action_stream(excContext, unwindState);
    if (M2C_FIELD(excContext, s32 *, EH_CTX_TYPE_INFO))
        M2C_FIELD(excContext, s32 *, EH_CTX_CATCH_HANDLER) = 0;
    else {
        M2C_FIELD(excContext, s32 *, EH_CTX_CATCH_HANDLER) = exc_find_catch_handler(excContext, unwindState);
        if (!M2C_FIELD(excContext, s32 *, EH_CTX_CATCH_HANDLER))
            exc_terminate();
    }
    catchActionRec = exc_process_actions(excContext, unwindState, &catchTypeRank);
    catchTypeOffset = catchActionRec[1] | catchActionRec[2] << 8 | catchActionRec[3] << 16 | catchActionRec[4] << 24;
    exc_read_varint_signed(exc_read_varint_unsigned(catchActionRec + 5, &handlerOffset), &catchFrameOffset);
    exc_unwind_actions(excContext, unwindState, catchActionRec);
    exc_write_catch_frame(excContext, catchFrameOffset, catchTypeRank);
    exc_resume_at_handler(excContext, unwindState, (void (*)(void))(unwindState[0] + handlerOffset));
}

/* MSL C++ ABI `__end__catch`: finish a catch clause by destroying the caught
 * exception object.  The frame holds the object at +0 and its destructor at +8;
 * when both are present the destructor is called with flag -1.
 * NOTE (same execution): msl_run_cleanup_handlers calls a node's destructor with
 * -1 through the same (object, -1) shape, but drains a global cleanup list rather
 * than one catch frame; no byte-identical whole-function twin. */
void exc_end_catch(void *catchFrame) {
    M2C_UNK (*destructor)(s32, M2C_UNK);
    s32 caughtObject;

    caughtObject = M2C_FIELD(catchFrame, s32 *, EH_CATCH_FRAME_THROWN);
    if (caughtObject != 0) {
        destructor = M2C_FIELD(catchFrame, M2C_UNK(**)(s32, M2C_UNK), EH_CATCH_FRAME_EXTRA);
        if (destructor != NULL) {
            destructor(caughtObject, -1);
        }
    }
}
extern void __end__catch(void *p) __attribute__((alias("exc_end_catch")));

/* Global C++ operator delete: a null block is ignored; otherwise the pointer
 * (left in r0 by the calling convention) is handed to the effect-arena free
 * thunk. NOTE (same execution): this is the same guard-then-call-through shape
 * as func_0204e030 and the other guarded recycle hooks, though it checks r0
 * instead of r1 and calls a different callee, so it is not byte-identical. */
void cxx_operator_delete(s32 block) {
    M2C_UNK effect_free_delete_thunk();
    if (block == 0) {
        return;
    }
    effect_free_delete_thunk();
}

/* Walk the linker's NULL-terminated ARM9_CTOR_START array and call each C++ static
 * constructor. NOTE (same execution): no byte-identical twin in this build;
 * msl_run_cleanup_handlers drains a linked list with a different loop. */
void msl_run_static_constructors(void) {
    MslStaticConstructor *ctor;
    MslStaticConstructor construct;

    ctor = ARM9_CTOR_START;
    goto test;
    do {
        construct();
        ctor++;
    test:
        if (ctor == NULL) {
            break;
        }
        construct = *ctor;
    } while (construct != NULL);
}

/* Destroy every object queued by register_cleanup: pop nodes from the head of
 * g_msl_cleanup_list and call each node's destructor on its instance with -1.
 * NOTE (same execution): msl_exit drains its atexit callbacks with the same
 * pop-and-call loop, but from a different list and with no argument. */
void msl_run_cleanup_handlers(void) {
    typedef void (*Handler)(void *, s32);
    extern void *g_msl_cleanup_list;
    void *current;

    current = g_msl_cleanup_list;
    if (current != NULL) {
        do {
            g_msl_cleanup_list = *(void **)current;
            (*(Handler *)((u8 *)current + 4))(*(void **)((u8 *)current + 8), -1);
            current = g_msl_cleanup_list;
        } while (current != NULL);
    }
}

#pragma cplusplus on
#pragma exceptions on
extern "C" M2C_UNK exc_terminate(void);
extern "C" void exc_end_catch(void *);
#pragma cplusplus on
#pragma exceptions on
#pragma cpp_exceptions on
/* MSL C++ ABI: destroy the elements of an array in reverse order, calling `destroy`
 * on each address from the element just before `last` down to `first`. Used by
 * cxx_construct_array to undo a partially built array when a constructor throws.
 * cxx_destroy_array has the same execution, taking base/count bounds instead. */
extern "C" void cxx_destroy_array_range(unsigned int first, unsigned int last, int size, void (*destroy)(unsigned int)) {
    unsigned int elem = last;
    try {
        if (elem <= first)
            return;
        do {
            elem -= size;
            destroy(elem);
        } while (elem > first);
    }
    catch(void *) {
    }
}
void func_02121794(void) {
    exc_terminate();
    exc_end_catch(NULL);
}

#pragma cplusplus on
#pragma exceptions on
/* MSL C++ ABI: default-construct `count` elements of `size` bytes each starting at `first`.
 * If a constructor throws and a destructor is available, destroy the elements already built
 * (in reverse order) and rethrow. No same-execution twin: cxx_destroy_array only tears down. */
extern "C" void cxx_construct_array(unsigned int first, unsigned int count, int size, void (*construct)(unsigned int),
                              void (*destroy)(unsigned int)) {
    unsigned int cur;
    if (!construct)
        return;
    if (destroy) {
        cur = first;
        try {
            if (count)
                do {
                    construct(cur);
                    cur += size;
                } while (--count);
        }
        catch(...) {
            cxx_destroy_array_range(first, cur, size, destroy);
            throw;
        }
    } else {
        if (count)
            do {
                construct(first);
                first += size;
            } while (--count);
    }
}
#pragma cplusplus on
#pragma exceptions on
/* MSL C++ ABI: destroy `count` elements of `elementSize` bytes each, from the
 * last one back to `first`, swallowing any exception a destructor throws.
 * No same-execution twin: cxx_destroy_array_range takes an end pointer instead
 * of a count and has its own loop. */
extern "C" void cxx_destroy_array(unsigned int first, unsigned int count, unsigned int elementSize, void (*destroyFn)(unsigned int)) {
    unsigned int end;
    if (destroyFn != NULL) {
        end = first + count * elementSize;
        try {
            if (count != 0) {
                do {
                    end -= elementSize;
                    destroyFn(end);
                } while (--count != 0);
            }
        }
        catch(void *) {
        }
    }
}
#pragma cplusplus off
#pragma exceptions off
void func_021218a0(void) {
    int frame;
    exc_terminate();
    exc_end_catch(&frame);
}

/* MSL C++ ABI: trivial destructor of std::type_info (vtable slot 0 of the
 * type_info hierarchy). It has nothing to release, so it is deliberately empty
 * and just returns to the caller. NOTE (same execution): any other empty
 * destructor/thunk in this build compiles to the same lone `bx lr`. */
void cxxabiv1_type_info_trivial_destructor(void) {
}

/* Return 1 when two type_info objects describe the same exception type: either
 * the objects share an address, or their mangled-name strings compare equal via
 * exc_strcmp; otherwise return 0.
 * NOTE (same execution): exc_search_catch_types repeats the same name-string
 * identity check while matching caught types, but it also parses wildcard and
 * pointer-name encodings, so there is no byte-identical whole-function twin. */
s32 exc_type_info_equal(ExcTypeInfo *lhs, ExcTypeInfo *rhs) {
    s32 exc_strcmp(s32, s32);
    if ((lhs == rhs) || (exc_strcmp(lhs->name, rhs->name) == 0)) {
        return 1;
    }
    return 0;
}

/* MSL C++ ABI non-deleting destructor (vtable slot 0) of std::__class_type_info:
 * run the trivial type_info destructor and return `this`. SAME EXECUTION:
 * cxxabiv1_type_info_non_deleting_destructor has the identical body and machine code. */
s32 cxxabiv1_class_type_info_slot_00(s32 self) {
    cxxabiv1_type_info_trivial_destructor();
    return self;
}

s32 cxxabiv1_class_type_info_slot_01(s32 typeInfo) {
    void cxx_operator_delete(s32);
    /* Deleting destructor (vtable slot 1) of std::__class_type_info: run the trivial
     * type_info destructor, free the object through the operator-delete helper, and
     * return `this`. SAME EXECUTION: cxxabiv1_si_class_type_info_slot_01 and
     * cxxabiv1_vmi_class_type_info_slot_01 do the same teardown through cxxabiv1_type_info_non_deleting_destructor;
     * the slot_00 variants are the same destructor without the free. */
    cxxabiv1_type_info_trivial_destructor();
    cxx_operator_delete(typeInfo);
    return typeInfo;
}

/* MSL C++ ABI inherited non-deleting destructor for si/vmi class_type_info: run
 * the trivial base destructor and return `this`. NOTE (same execution):
 * cxxabiv1_class_type_info_slot_00 has the identical call-then-return-`this` body,
 * and the si/vmi slot_00 wrappers call this same teardown before returning. */
s32 cxxabiv1_type_info_non_deleting_destructor(s32 self) {
    cxxabiv1_type_info_trivial_destructor();
    return self;
}

/* MSL C++ ABI non-deleting destructor (vtable slot 0) of __si_class_type_info: run
 * the inherited cxxabiv1_type_info_non_deleting_destructor teardown and return `this`
 * without freeing it (slot 1 adds cxx_operator_delete).
 * NOTE (same execution): byte-for-byte identical to cxxabiv1_vmi_class_type_info_slot_00;
 * cxxabiv1_class_type_info_slot_00 runs the same trivial-destructor teardown and returns
 * `this` directly, and the si/vmi slot_01 wrappers add the free. */
s32 cxxabiv1_si_class_type_info_slot_00(s32 self) {
    M2C_UNK cxxabiv1_type_info_non_deleting_destructor();
    cxxabiv1_type_info_non_deleting_destructor();
    return self;
}

/* MSL C++ ABI deleting vtable slot 1 for si_class_type_info: run the inherited
 * non-deleting teardown through cxxabiv1_type_info_non_deleting_destructor, return a non-null object to the
 * effect arena, and return the object pointer itself. NOTE (same execution):
 * cxxabiv1_vmi_class_type_info_slot_01 has the identical body and machine code —
 * the two are byte-identical twins. */
s32 cxxabiv1_si_class_type_info_slot_01(s32 self) {
    void cxx_operator_delete(s32);
    cxxabiv1_type_info_non_deleting_destructor(self);
    cxx_operator_delete(self);
    return self;
}

/* MSL C++ ABI non-deleting destructor (vtable slot 0) of __vmi_class_type_info:
 * run the inherited non-deleting teardown and return `this` without freeing it.
 * NOTE (same execution): byte-for-byte identical to cxxabiv1_si_class_type_info_slot_00;
 * cxxabiv1_class_type_info_slot_00 runs the same trivial-destructor teardown and
 * returns `this` directly, and the si/vmi slot_01 wrappers add the free. */
s32 cxxabiv1_vmi_class_type_info_slot_00(s32 self) {
    M2C_UNK cxxabiv1_type_info_non_deleting_destructor();
    cxxabiv1_type_info_non_deleting_destructor();
    return self;
}

/* MSL C++ ABI deleting vtable slot 1 for vmi_class_type_info: run the inherited
 * non-deleting teardown, then return a non-null object to the effect arena, and
 * return the object pointer itself. NOTE (same execution):
 * cxxabiv1_si_class_type_info_slot_01 has the identical body and machine code —
 * the two are byte-identical twins. */
s32 cxxabiv1_vmi_class_type_info_slot_01(s32 self) {
    void cxx_operator_delete(s32);
    cxxabiv1_type_info_non_deleting_destructor(self);
    cxx_operator_delete(self);
    return self;
}
