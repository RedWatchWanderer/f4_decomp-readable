#include "f4_common.h"
#include <string.h>
#include <new>
#include "MemoryManager.h"

inline void* LocalAllocate(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

struct SpellData
{
    void** pSpellsA;           // 0x00
    void* pad08;
    void* pad10;
    uint32_t uiNumSpells;      // 0x18
    uint32_t uiNumLevSpells;          // 0x1c
    uint32_t pad20;

    SpellData() : pSpellsA(0), pad08(0), pad10(0), uiNumSpells(0), uiNumLevSpells(0), pad20(0) {}
    static void* operator new(size_t size) { return LocalAllocate(size); }
};

struct TESSpellList
{
    void* pad00;
    SpellData* pSpellData;     // 0x08

    void TESSpellList_AllocateNewSpellList(uint32_t count);
};

void* operator new[](size_t size)
{
    return LocalAllocate(size);
}

void TESSpellList::TESSpellList_AllocateNewSpellList(uint32_t auiCount)
{
    if (!pSpellData)
        pSpellData = new SpellData();
    if (!pSpellData->pSpellsA)
    {
        pSpellData->pSpellsA = new void*[auiCount];
        memset(pSpellData->pSpellsA, 0, auiCount * sizeof(void*));
        pSpellData->uiNumSpells = auiCount;
    }
}
