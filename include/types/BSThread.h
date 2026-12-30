// BSThread: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSCriticalSection.h"

class BSThread
{
public:
    virtual ~BSThread();
    virtual unsigned int ThreadProc();
    bool Initialize(int, const char *);
    void Close();
    void SetThreadProcessor(unsigned int);
    void SetThreadPriority(int);
    void SetName(const char *);

    BSCriticalSection CriticalSection;   // 0x8
    void *m_ThreadHandle;   // 0x30
    void *m_ParentHandle;   // 0x38
    unsigned int m_ThreadID;   // 0x40
    unsigned int m_ParentID;   // 0x44
    bool bThreadIsActive;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Exit(unsigned __int64);
    unsigned int CallThreadProc();
};   // 0x50
