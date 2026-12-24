#include "f4_common.h"

// src: PC_PDB_2019 0x140146a10
// Shared/FormComponents/BGSPerkRankArray.cpp

class BGSPerk;

class BaseFormComponent
{
public:
    virtual void v00();
    virtual void v02();
    virtual void v04();
    virtual void v06();
    virtual void v08();
};

struct PerkRankData
{
    BGSPerk* pPerk;   // 0x00
    uint8_t rank;     // 0x08

    PerkRankData() : pPerk(0), rank(1) {}
};

class BGSPerkRankArray : public BaseFormComponent
{
protected:
    void ClearPerks(bool abUnk);

private:
    void AllocatePerkRankArray(unsigned int auiCount);

public:
    PerkRankData* pPerksA;     // 0x08
    unsigned int uiPerkCount;  // 0x10
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
}

inline void* operator new[](size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

void BGSPerkRankArray::AllocatePerkRankArray(unsigned int auiCount)
{
    if (pPerksA)
        ClearPerks(false);

    pPerksA = new PerkRankData[auiCount];
    uiPerkCount = auiCount;
}
