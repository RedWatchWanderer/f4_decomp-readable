// hkThread: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkThread
{
public:
    static unsigned __int64 getMyThreadId();

    void *m_thread;   // 0x0
    unsigned __int64 m_threadId;   // 0x8
};   // 0x10
