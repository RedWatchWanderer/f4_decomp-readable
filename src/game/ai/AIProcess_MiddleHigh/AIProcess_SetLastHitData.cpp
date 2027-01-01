#include "f4_common.h"
#include "MemoryManager.h"

// src: PC_PDB_2019 0x140e788b0

class HitData;

inline void* operator new(size_t auiSize)
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

class HitData {
public:
    HitData(HitData const& arOther);

private:
    void Copy(HitData const& arOther);
    friend class AIProcess;

    char m_data[224];
};

class MiddleHighProcessData {
public:
    char m_pad0[0x228];
    HitData* pLastHitData;
};

class AIProcess {
public:
    void SetLastHitData(HitData const& arData);

private:
    char m_pad0[8];
    MiddleHighProcessData* pMiddleHigh;
};

void AIProcess::SetLastHitData(HitData const& arData)
{
    if (!pMiddleHigh)
        return;

    if (!pMiddleHigh->pLastHitData)
    {
        pMiddleHigh->pLastHitData = new HitData(arData);
    }
    else
    {
        pMiddleHigh->pLastHitData->Copy(arData);
    }
}


