#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"

// src: PC_PDB_2019 0x14061f190
// Shared/TESForms/Character/TESTopicInfo.cpp

class TESResponse
{
public:
    TESResponse();
    void Copy(TESResponse* apCopy);

    void* ResponseText;        // 0x00
    TESResponse* pNext;         // 0x08
    unsigned int Data;          // 0x10
    unsigned int FaceArchetype; // 0x14
};

class ResponseListWrapper
{
public:
    void ClearResponseList();
    void CopyResponseList(TESResponse* apHead);

    TESResponse* pHead; // 0x00
};

inline void* operator new(size_t auiSize)
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class MemoryContext
{
public:
    MemoryContext(unsigned int auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~MemoryContext() { etMemContextS = m_uiPrevious; }

private:
    unsigned int m_uiPrevious;
};

void ResponseListWrapper::CopyResponseList(TESResponse* apHead)
{
    ClearResponseList();

    TESResponse* pprev = 0;
    while (apHead)
    {
        MemoryContext context(87);

        TESResponse* pnewResponse = new TESResponse;
        pnewResponse->Copy(apHead);

        if (pprev)
        {
            pprev->pNext = pnewResponse;
        }
        else if (!pHead)
        {
            pHead = pnewResponse;
        }
        else
        {
            TESResponse* pTail = pHead;
            while (pTail->pNext)
                pTail = pTail->pNext;
            pTail->pNext = pnewResponse;
        }

        pprev = pnewResponse;
        apHead = apHead->pNext;
    }
}
