#include <new>
#include <stddef.h>
class SpellItem;
class TESLevSpell;
class TESShout;
struct SpellMemory {
    void* MemoryManager_Allocate(size_t size, unsigned alignment, bool aligned);
    void MemoryManager_Deallocate(void* block, bool aligned);
    void MemoryManager_UpdateInitState(unsigned* state);
};
extern SpellMemory MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
static SpellMemory& spellMemory() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}
struct SpellData {
    SpellItem** pSpellsA;
    TESLevSpell** pLevSpellsA;
    TESShout** pShoutsA;
    unsigned uiNumSpells, uiNumLevSpells, uiNumShouts;
    SpellData() : pSpellsA(0), pLevSpellsA(0), pShoutsA(0), uiNumSpells(0), uiNumLevSpells(0), uiNumShouts(0) {}
    static void* operator new(size_t size) {
        return spellMemory().MemoryManager_Allocate(size, 0, false);
    }
};
enum SpellAllocation { spellArray };
inline void* operator new[](size_t size, SpellAllocation) {
    return spellMemory().MemoryManager_Allocate(size, 0, false);
}
struct TESSpellList {
    void* vtable;
    SpellData* pSpellData;
    bool AddSpell(SpellItem* spell);
};
bool TESSpellList::AddSpell(SpellItem* apSpellIn) {
    if (apSpellIn) {
        bool found = false;
        if (pSpellData) {
            for (unsigned i = 0; i < pSpellData->uiNumSpells; ++i) {
                if (pSpellData->pSpellsA[i] == apSpellIn) {
                    found = true;
                    i = pSpellData->uiNumSpells;
                }
            }
        }
        if (found)
            return false;
        bool bexpandarray = true;
        if (!pSpellData)
            pSpellData = new SpellData();
        else if (pSpellData->pSpellsA) {
            for (unsigned i = 0; i < pSpellData->uiNumSpells; ++i) {
                if (!pSpellData->pSpellsA[i]) {
                    pSpellData->pSpellsA[i] = apSpellIn;
                    i = pSpellData->uiNumSpells;
                    bexpandarray = false;
                }
            }
        }
        if (bexpandarray) {
            SpellItem** ppnewspells = new (spellArray) SpellItem*[pSpellData->uiNumSpells + 1];
            if (pSpellData->pSpellsA) {
                for (unsigned i = 0; i < pSpellData->uiNumSpells; ++i)
                    ppnewspells[i] = pSpellData->pSpellsA[i];
            }
            ppnewspells[pSpellData->uiNumSpells] = apSpellIn;
            SpellItem** old = pSpellData->pSpellsA;
            spellMemory().MemoryManager_Deallocate(old, false);
            pSpellData->pSpellsA = ppnewspells;
            ++pSpellData->uiNumSpells;
        }
        return true;
    }
    return false;
}
