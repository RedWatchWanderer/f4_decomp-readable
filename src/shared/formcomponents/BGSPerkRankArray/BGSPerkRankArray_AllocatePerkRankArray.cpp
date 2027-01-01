#include "f4_common.h"
#include "BaseFormComponent.h"
#include "types/BGSPerk.h"
#include "MemoryManager.h"

// src: PC_PDB_2019 0x140146a10
// Shared/FormComponents/BGSPerkRankArray.cpp



struct PerkRankData
{
    BGSPerk* pPerk;   // 0x00
    uint8_t cCurrentRank;     // 0x08

    PerkRankData() : pPerk(0), cCurrentRank(1) {}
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

inline void* operator new[](size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

void BGSPerkRankArray::AllocatePerkRankArray(unsigned int auiCount)
{
    if (pPerksA)
        ClearPerks(false);

    pPerksA = new PerkRankData[auiCount];
    uiPerkCount = auiCount;
}
