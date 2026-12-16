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

extern void __end__catch(void *p) __attribute__((alias("exc_end_catch")));

#pragma cplusplus on
#pragma exceptions on
extern "C" M2C_UNK exc_terminate(void);
extern "C" void exc_end_catch(void *);
#pragma cplusplus on
#pragma exceptions on
#pragma cpp_exceptions on

#pragma cplusplus on
#pragma exceptions on

#pragma cplusplus on
#pragma exceptions on

#pragma cplusplus off
#pragma exceptions off

/* Recursively walk the ARM exception-handling action table looking for the
   landing pad that can catch the thrown type, recording candidates and flags
   in ctx. A __vmi_class_type_info match iterates its list of base subobjects;
   a __si_class_type_info match follows the single chained table. This routine
   calls itself for every reachable base entry, and both type-identity tests
   below run the same mangled-name comparison used by exc_type_info_equal. */
void exc_search_catch_types(s32 regionBase, s32 tableEntry, EHSearch *ctx)
{
  s32 exc_type_info_equal(void *, void *);
  s32 exc_strcmp(s32, s32);
  extern u32 exc_vmi_class_ehtype; /* EHTYPE for __cxxabiv1::__vmi_class_type_info */
  extern u32 exc_si_class_ehtype; /* EHTYPE for __cxxabiv1::__si_class_type_info */
  s32 i;
  s32 baseCount;
  u8 savedPublic;
  u8 savedMatched;
  s32 ehtype;
  u32 *baseInfo;
  s32 target;
  s32 matched;
  s32 savedCandidate;
  int refTypeInfo;
  s32 savedPublicFlag;
  s32 savedMatchedFlag;
  if ((ctx->unk_00 == regionBase) && exc_type_info_equal((void *) ctx->unk_04, (void *) tableEntry))
  {
    if (ctx->unk_21)
    {
      ctx->unk_12 = 1;
    }
    if (ctx->unk_1C != 0)
    {
      if (ctx->unk_14 == 0)
      {
        ctx->unk_14 = ctx->unk_1C;
      }
      else
        if (ctx->unk_14 != ctx->unk_1C)
      {
        ctx->unk_19 = 1;
      }
      if (ctx->unk_20)
      {
        ctx->unk_18 = 1;
      }
    }
    return;
  }
  savedCandidate = ctx->unk_1C;
  savedPublicFlag = ctx->unk_20;
  savedMatchedFlag = ctx->unk_21;
  if (exc_type_info_equal((void *) ctx->unk_08, (void *) tableEntry))
  {
    if (ctx->unk_0C == 0)
    {
      ctx->unk_0C = regionBase;
    }
    else
    {
      if (ctx->unk_0C != regionBase)
      {
        ctx->unk_11 = 1;
      }
    }
    if (ctx->unk_21)
    {
      ctx->unk_10 = 1;
    }
    ctx->unk_1C = regionBase;
    ctx->unk_20 = 1;
  }
    target = *((s32 *) tableEntry);
    ehtype = target - 8;

    if (ehtype == ((s32) (&exc_vmi_class_ehtype)))
    {
      matched = 1;
    }
    else
      if (ehtype && (refTypeInfo = (*((s32 *) (((s32) (&exc_vmi_class_ehtype)) + 4))), (*((s32 *)(ehtype + 4))) != 0))
    {
      matched = exc_strcmp(*((s32 *) ((*((s32 *) (ehtype + 4))) + 4)), *((s32 *) (refTypeInfo + 4))) == 0;
    }
    else
    {
      matched = 0;
    }
    if (matched)
    {
      baseCount = *((s32 *) (tableEntry + 12));
      savedPublic = ctx->unk_20;
      savedMatched = ctx->unk_21;
      for (i = 0; i < baseCount; i++)
      {
        baseInfo = (u32 *)(tableEntry + 16 + i * 8);
        if (!((*((s32 *) (((s32) baseInfo) + 4))) & 2))
        {
          ctx->unk_20 = 0;
          ctx->unk_21 = 0;
        }
        if ((*((s32 *) (((s32) baseInfo) + 4))) & 1)
        {
          target = regionBase + (*((s32 *) ((*((s32 *) regionBase)) + ((*((s32 *) (((s32) baseInfo) + 4))) >> 8))));
        }
        else
        {
          target = regionBase + ((*((s32 *) (((s32) baseInfo) + 4))) >> 8);
        }
        {
          s32 offset = *((s32 *) baseInfo);
          baseInfo += 2;
          exc_search_catch_types(target, offset, ctx);
        }
        ctx->unk_20 = savedPublic;
        ctx->unk_21 = savedMatched;
      }

    }
    else
    {
      if (ehtype == ((s32) (&exc_si_class_ehtype)))
      {
        matched = 1;
      }
      else
        if (ehtype && (refTypeInfo = (*((s32 *) (((s32) (&exc_si_class_ehtype)) + 4))), (*((s32 *)(ehtype + 4))) != 0))
      {
        matched = exc_strcmp(*((s32 *) ((*((s32 *) (ehtype + 4))) + 4)), *((s32 *) (refTypeInfo + 4))) == 0;
      }
      else
      {
        matched = 0;
      }
      if (matched)
      {
        exc_search_catch_types(regionBase, *((s32 *) (tableEntry + 8)), ctx);
      }
    }
  ctx->unk_1C = savedCandidate;
  ctx->unk_20 = savedPublicFlag;
  ctx->unk_21 = savedMatchedFlag;
}

s32 exc_dynamic_cast(u32 *object, s32 srcTypeInfo, s32 dstTypeInfo) {
    /* Core of the MSL C++ dynamic_cast: read the object's dynamic type from the
     * EHTYPE descriptor preceding its vtable typeinfo, seed an EHSearch with the
     * source and destination typeinfos, and let exc_search_catch_types walk the
     * exception table.  Prefer the source-type subobject when it is public and
     * unambiguous, otherwise return the destination subobject when the source
     * matched exactly and the destination is public and unambiguous.  Callers
     * that pass a fourth cast-hint argument have it ignored here.
     * No same-execution twin. */
    EHSearch search;
    u32 ehtype;

    ehtype = *object - EH_TYPEINFO_EHTYPE_OFFSET;
    if (*(s32 *)(ehtype + EH_EHTYPE_NAME_OFFSET) == 0) {
        return 0;
    }
    search.unk_00 = (s32)object;
    search.unk_04 = srcTypeInfo;
    search.unk_08 = dstTypeInfo;
    search.EH_DST_REGION = 0;
    search.EH_DST_PUBLIC = 0;
    search.EH_DST_AMBIGUOUS = 0;
    search.EH_SRC_MATCHED = 0;
    search.EH_SRC_REGION = 0;
    search.EH_SRC_PUBLIC = 0;
    search.EH_SRC_AMBIGUOUS = 0;
    search.unk_1C = 0;
    search.unk_20 = 0;
    search.unk_21 = 1;
    exc_search_catch_types((s32)object + *(s32 *)ehtype, *(s32 *)(ehtype + EH_EHTYPE_NAME_OFFSET), &search);
    if (search.EH_SRC_REGION != 0 && search.EH_SRC_PUBLIC != 0) {
        if (search.EH_SRC_AMBIGUOUS == 0) {
            return search.EH_SRC_REGION;
        }
    }
    if (search.EH_DST_REGION != 0 && search.EH_DST_PUBLIC != 0 && search.EH_SRC_MATCHED != 0) {
        if (search.EH_DST_AMBIGUOUS == 0) {
            return search.EH_DST_REGION;
        }
    }
    return 0;
}

void exc_default_terminate_handler(void) {
    /* Default MSL terminate handler: abort the process on an uncaught exception.
     * Same execution: shares the msl_abort fatal-exit tail with assertion_failure
     * and exc_default_unexpected_handler (via exc_terminate), but no byte-identical twin. */
    void msl_abort(void);
    msl_abort();
}

/* Tail-call thunk: forwards unconditionally to exc_terminate, the MSL C++ EH
 * terminate dispatcher (which calls the installed handler, by default
 * exc_default_terminate_handler -> msl_abort). SAME EXECUTION (shape): the body
 * is the same parameterless ldr r12 / bx r12 tail call as
 * exc_default_terminate_handler and catalog_object_resolve (main_020016AC.c);
 * only the target symbol differs. */
void exc_default_unexpected_handler(void) {
    M2C_UNK exc_terminate();
    exc_terminate();
}

M2C_UNK exc_terminate(void) {
    /* Dispatch to the handler installed in slot +0 of the MSL EH handler vector
     * (default exc_default_terminate_handler -> msl_abort).  NOTE (same execution):
     * exc_default_unexpected_handler reaches the same msl_abort path via this
     * dispatcher, but no matched function shares this body; no same-execution twin. */
    extern MslTerminateHandler g_msl_terminate_handler;
    return g_msl_terminate_handler();
}

/* Push a shutdown-cleanup record onto the head of g_msl_cleanup_list: node->next
 * saves the old head, node keeps the destructor and the instance it destroys, and
 * the node becomes the new head. msl_run_cleanup_handlers later pops each node and
 * calls its destructor on the instance with -1. NOTE (same execution): the many
 * .init static initializers build the same object/destructor/node triple and pass it
 * here, and msl_exit's atexit registration uses the same push-to-head skeleton with
 * a different list and no instance, but no other matched function is a byte-identical
 * whole-function twin of this push. */
void register_cleanup(void *instance, void *destructor, CleanupListNode *node) {
    extern CleanupListNode *g_msl_cleanup_list;
    node->next = g_msl_cleanup_list;
    node->destructor = destructor;
    node->instance = instance;
    g_msl_cleanup_list = node;
}

/* Match a thrown C++ exception's mangled type name (thrownName) against a catch
   clause's name (catchName), writing the parsed qualification rank to *outRank.
   Handles MSL RTTI pointer ('P'), reference ('R'), cv-qualifier ('V'/'K'),
   void ('v'), wildcard ('*') and '!' rank-suffix encodings. exc_type_info_equal
   and exc_strcmp are plain name comparisons, not equivalent to this parser.
   No same-execution twin. */
s32 exc_match_type_name(u8 *thrownName, u8 *catchName, s32 *outRank) {
    u8 *pThrown = thrownName, *pCatch = catchName;
    u8 c1, c2;
    s32 rank;
    *outRank = 0;
    if (catchName == NULL)
        return 1;
    if (*catchName == 'P') {
        if (*++pCatch == 'V')
            pCatch++;
        if (*pCatch == 'K')
            pCatch++;
        if (*pCatch == 'v') {
            if (*thrownName == 'P' || *thrownName == '*')
                return 1;
        }
        pCatch = catchName;
    }
    c2 = *(volatile u8 *)pThrown;
    if (c2 != '!' && c2 != '*')
        goto L_PR;
    c1 = *pThrown++;
    c2 = *pCatch++;
    if (c1 != c2)
        return 0;
L_char:
    c1 = *pThrown;
    c2 = *pCatch++;
    if (c1 != c2)
        goto L_skip;
    pThrown++;
    if (c1 != '!')
        goto L_char;
    rank = 0;
    if (*pThrown != '!')
        do {
            rank = rank * 10 + *pThrown++ - '0';
        } while (*pThrown != '!');
    *outRank = rank;
    return 1;
L_skip:
    do {
        c1 = *pThrown++;
    } while (c1 != '!');
    do {
        c1 = *pThrown++;
    } while (c1 != '!');
    if (*pThrown == 0)
        return 0;
    pCatch = catchName + 1;
    goto L_char;
L_quals:
    c2 = *++pCatch;
    pThrown++;
    if (c2 == 'K') {
        if (*pThrown == 'K')
            pThrown++;
        pCatch++;
    }
    if (*pThrown == 'K')
        return 0;
    c2 = *pThrown;
    if (*pCatch == 'V') {
        if (c2 == 'V')
            pThrown++;
        pCatch++;
    }
    if (*pThrown == 'V')
        return 0;
L_PR:
    c2 = *pThrown;
    if (c2 == 'P' || c2 == 'R') {
        if (c2 == *pCatch)
            goto L_quals;
    }
    if (c2 != *pCatch)
        goto L_ret0;
    for (;;) {
        if (c2 == 0)
            return 1;
        c2 = *++pThrown;
        c1 = *++pCatch;
        if (c2 != c1)
            goto L_ret0;
    }
L_ret0:
    return 0;
}

/* Restore the saved registers of the next outer C++ EH frame: for every bit set
   in the r0..r15 mask, pop a word downward from stackBase + frameOffset (minus 16
   when the flag-32 byte is set) into the context's saved-register array, then
   publish the new stack end and return the unwound frame's PC.
   NOTE (same execution): the target emits the very same instructions; only the
   register homes differ (frame offset r12 vs r4, loop index r4 vs r12), so the
   execution is identical. */
s32 exc_unwind_regs(void *excContext, s32 reg, s32 *src) {
    s32 frameOffset = *(s32 *)((u8 *)excContext + EH_CTX_FRAME_OFFSET);
    s32 adjust = *(u8 *)((u8 *)excContext + EH_CTX_ACTION_FLAG_32) ? 16 : 0;
    src = (s32 *)(*(u8 **)((u8 *)excContext + EH_CTX_STACK_BASE) + frameOffset - adjust);
    for (reg = 15; reg >= 0; reg--) {
        if (*(u16 *)((u8 *)excContext + EH_CTX_UNWIND_REG_MASK) & (1 << reg))
            ((s32 *)((u8 *)excContext + EH_CTX_REG_SAVE))[reg] = *--src;
    }
    *(u8 **)((u8 *)excContext + EH_CTX_STACK_END) = *(u8 **)((u8 *)excContext + EH_CTX_STACK_BASE) + frameOffset;
    return *(s32 *)((u8 *)excContext + EH_CTX_UNWIND_PC);
}

/* Decodes the MSL EH action-stream header from the located unwind state into the
   throw context: copies the three byte-0 flags, folds byte 1 into the action
   flags, reads one or two varints, then selects the active stack-base word from
   EH_CTX_STACK_END, EH_CTX_STACK_ALT_72 or EH_CTX_STACK_ALT_56 according to the
   flags.
   NOTE (same execution): exc_skip_action_stream_header performs the same two
   header varint reads but discards the decoded values; no byte-identical twin
   installs them. */
void exc_setup_action_stream(void *excContext, void *unwindState) {
    void *exc_read_varint_unsigned(void *, M2C_UNK *);
    u8 *actionStream = *(u8 **)((u8 *)unwindState + EH_UCB_ACTION_STREAM);
    u32 header = actionStream[0];
    u32 hasSecondVarint = header & EH_ACTION_FLAG_64;
    u32 flagValue;
    u32 selectAltStack;
    if (hasSecondVarint)
        flagValue = 1;
    else
        flagValue = 0;
    *(u8 *)((u8 *)excContext + EH_CTX_ACTION_FLAG_64) = flagValue;
    if (header & EH_ACTION_FLAG_32)
        flagValue = 1;
    else
        flagValue = 0;
    selectAltStack = header & EH_ACTION_FLAG_128;
    *(u8 *)((u8 *)excContext + EH_CTX_ACTION_FLAG_32) = flagValue;
    if (selectAltStack)
        header = 1;
    else
        header = 0;
    *(u8 *)((u8 *)excContext + EH_CTX_ACTION_FLAG_128) = header;
    *(u16 *)((u8 *)excContext + EH_CTX_ACTION_FLAGS) = actionStream[1] << 4;
    *(u16 *)((u8 *)excContext + EH_CTX_ACTION_FLAGS) |= EH_ACTION_FLAGS_BASE;
    actionStream = exc_read_varint_unsigned(actionStream + 2, (M2C_UNK *)((u8 *)excContext + EH_CTX_ACTION_VARINT_0));
    if (hasSecondVarint) {
        exc_read_varint_unsigned(actionStream, (M2C_UNK *)((u8 *)excContext + EH_CTX_ACTION_VARINT_1));
    }
    if (hasSecondVarint) {
        if (selectAltStack) {
            *(u32 *)((u8 *)excContext + EH_CTX_STACK_BASE) = *(u32 *)((u8 *)excContext + EH_CTX_STACK_ALT_56);
        } else {
            *(u32 *)((u8 *)excContext + EH_CTX_STACK_BASE) = *(u32 *)((u8 *)excContext + EH_CTX_STACK_ALT_72);
        }
    } else {
        *(u32 *)((u8 *)excContext + EH_CTX_STACK_BASE) = *(u32 *)((u8 *)excContext + EH_CTX_STACK_END);
    }
}

s32 exc_find_exception_table(EHUnwindControl *ucb) {
    extern void *__exception_table_start__;
    extern void *__exception_table_end__;

    /* Fill the unwind control block with the linker's exception-region table
       bounds and report success. No same-execution twin: exc_find_eh_region
       performs the later region lookup, not this table-locator step. */
    ucb->tableStart = &__exception_table_start__;
    ucb->tableEnd = &__exception_table_end__;
    return 1;
}

void exc_skip_action_stream_header(u8 *actionStream) {
    void *exc_read_varint_unsigned(void *, M2C_UNK *);
    M2C_UNK decoded;
    u8 headerFlags;
    void *afterFirstVarint;

    /* Skip an MSL EH action-stream header: decode its first varint and, when the
       header says a second follows, decode that one too, discarding both values.
       NOTE (same execution): exc_setup_action_stream performs the same two varint
       reads but installs the decoded values in the throw context; this routine
       only advances past them. */
    headerFlags = *actionStream;
    afterFirstVarint = exc_read_varint_unsigned(actionStream + 2, &decoded);
    if (!(headerFlags & EH_ACTION_FLAG_64)) {
        return;
    }
    exc_read_varint_unsigned(afterFirstVarint, &decoded);
}

void exc_resume_at_handler(void *arg0, void *arg1, void (*arg2)(void)) {
    volatile u32 *p = (volatile u32 *)arg0;
    register u32 a = p[11], b = p[12], c = p[13], d = p[14];
    register u32 e = p[15], f = p[16], g = p[17], h = p[18];
    register u32 s = p[23], q = p[25];
    (void)a;
    (void)b;
    (void)c;
    (void)d;
    (void)e;
    (void)f;
    (void)g;
    (void)h;
    (void)s;
    (void)q;
    return arg2();
}

void func_02122008(void) {
    u32 buf[28];
    buf[0] = buf[1] = buf[2] = 0;
    buf[5] = (u32)(buf + 28);
    buf[23] = (u32)(buf + 28);
    exc_throw(buf);
}

/* Low-level MSL process exit: tail-calls the ARM semihosting SYS_EXIT stub with
 * the incoming arguments untouched, terminating the process without unwinding.
 * NOTE (same execution): effect_allocator_free_thunk and catalog_get_by_gfx_id use
 * the byte-identical ldr r12 / bx r12 tail-call shape; only the relocated target
 * differs. */
void msl_process_exit(void) {
    M2C_UNK msl_semihosting_exit();
    msl_semihosting_exit();
}
/* EH runtime: throw/catch type resolution over ARM exception-handling tables. */
