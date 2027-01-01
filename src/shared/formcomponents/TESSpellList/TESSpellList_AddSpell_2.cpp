#include <stddef.h>
class SpellItem;
class TESLevSpell;
class TESShout;
struct SpellMemory {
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
void* AllocateDefaultAlignedBytes(size_t auiBytes);
void* operator new[](size_t auiBytes);
struct SpellData {
    SpellItem** pSpellsA;
    TESLevSpell** pLevSpellsA;
    TESShout** pShoutsA;
    unsigned uiNumSpells, uiNumLevSpells, uiNumShouts;
    SpellData() : pSpellsA(0), pLevSpellsA(0), pShoutsA(0), uiNumSpells(0), uiNumLevSpells(0), uiNumShouts(0) {}
    static void* operator new(size_t size) {
        return AllocateDefaultAlignedBytes(size);
    }
};
class TESSpellList {
public:
    void* vtable;
    SpellData* pSpellData;
    bool AddSpell(TESLevSpell* apSpellIn);
};
class TESActorBase {
public:
    char pad[0xe8];
    TESSpellList spellList;
};
class Actor {
public:
    TESActorBase* GetActorBase() const;
};
extern Actor* pPlayer_2;
static inline TESSpellList* GetPlayerSpellList() {
    TESActorBase* base = pPlayer_2->GetActorBase();
    return base ? &base->spellList : 0;
}

// src: PC_PDB_2019 0x1401674b0
bool TESSpellList::AddSpell(TESLevSpell* apSpellIn) {
    if (apSpellIn) {
        bool found = false;
        if (pSpellData) {
            for (unsigned i = 0; i < pSpellData->uiNumLevSpells; ++i) {
                if (pSpellData->pLevSpellsA[i] == apSpellIn) {
                    found = true;
                    i = pSpellData->uiNumLevSpells;
                }
            }
        }
        if (found || this == GetPlayerSpellList())
            return false;
        if (!pSpellData)
            pSpellData = new SpellData();
        TESLevSpell** ppnewlevspells = new TESLevSpell*[pSpellData->uiNumLevSpells + 1];
        for (unsigned i = 0; i < pSpellData->uiNumLevSpells; ++i)
            ppnewlevspells[i] = pSpellData->pLevSpellsA[i];
        ppnewlevspells[pSpellData->uiNumLevSpells] = apSpellIn;
        TESLevSpell** old = pSpellData->pLevSpellsA;
        spellMemory().MemoryManager_Deallocate(old, false);
        pSpellData->pLevSpellsA = ppnewlevspells;
        ++pSpellData->uiNumLevSpells;
        return true;
    }
    return false;
}
