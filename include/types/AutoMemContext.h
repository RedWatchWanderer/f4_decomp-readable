// AutoMemContext: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#if defined(AUTOMEMCONTEXT_SPECIAL_MEMBERS)
#include "enums/MEM_CONTEXT.h"
extern __declspec(thread) uint32_t etMemContextS;   // the context of the running thread
#endif

class AutoMemContext
{
public:
#if defined(AUTOMEMCONTEXT_SPECIAL_MEMBERS)
    // opt-in, inline as in the game: another context until the end of the block. The record names four parameters; only the
    // first leaves a trace in the code, and the default values of the others are this project's.
    AutoMemContext(MEM_CONTEXT aeContext, bool ab = false, const char* ap = nullptr, int ai = 0) { Enter(aeContext, ab, ap, ai); }
    ~AutoMemContext() { Leave(); }
    void Enter(MEM_CONTEXT aeContext, bool, const char*, int) { iOldMemContext = etMemContextS; etMemContextS = aeContext; }
    void Leave() { etMemContextS = iOldMemContext; }
#else
    void Enter(int, bool, const char *, int);
    void Leave();
#endif

    int iOldMemContext;   // 0x0
};   // 0x4
