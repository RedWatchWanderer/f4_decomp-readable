#include <new>
#include <stddef.h>
#include "BaseFormComponent.h"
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
inline SpellMemory& spellMemory() {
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

class TESSpellList : public BaseFormComponent {
public:
    SpellData* pSpellData;
    void CopyComponent(BaseFormComponent* source);
};
extern void TESSpellList_FreeSpellList(TESSpellList*);
extern void operator_delete_array(void*);
extern void* operator_new_array(size_t);
enum FormAllocation { formArray };
inline void* operator new[](size_t bytes, FormAllocation) {
    return operator_new_array(bytes);
}
// src: TESSpellList RTTI and the component copy virtual.
void TESSpellList::CopyComponent(BaseFormComponent* apCopyFC) {
    TESSpellList* pCopy = dynamic_cast<TESSpellList*>(apCopyFC);
    if (pCopy) {
        if (pCopy->pSpellData) {
            if (!pSpellData)
                pSpellData = new SpellData();
            if (pCopy->pSpellData->uiNumSpells != pSpellData->uiNumSpells) {
                operator_delete_array(pSpellData->pSpellsA);
                pSpellData->pSpellsA = 0;
            }
            if (pCopy->pSpellData->uiNumSpells) {
                if (pCopy->pSpellData->uiNumSpells != pSpellData->uiNumSpells) {
                    pSpellData->pSpellsA = new (formArray) SpellItem*[pCopy->pSpellData->uiNumSpells];
                    pSpellData->uiNumSpells = pCopy->pSpellData->uiNumSpells;
                }
                for (unsigned i = 0; i < pCopy->pSpellData->uiNumSpells; ++i)
                    pSpellData->pSpellsA[i] = pCopy->pSpellData->pSpellsA[i];
            } else {
                pSpellData->uiNumSpells = 0;
            }
            if (pCopy->pSpellData->uiNumLevSpells != pSpellData->uiNumLevSpells) {
                void* old = pSpellData->pLevSpellsA;
                spellMemory().MemoryManager_Deallocate(old, false);
                pSpellData->pLevSpellsA = 0;
            }
            if (pCopy->pSpellData->uiNumLevSpells) {
                if (pCopy->pSpellData->uiNumLevSpells != pSpellData->uiNumLevSpells) {
                    pSpellData->pLevSpellsA = new (spellArray) TESLevSpell*[pCopy->pSpellData->uiNumLevSpells];
                    pSpellData->uiNumLevSpells = pCopy->pSpellData->uiNumLevSpells;
                }
                for (unsigned i = 0; i < pCopy->pSpellData->uiNumLevSpells; ++i)
                    pSpellData->pLevSpellsA[i] = pCopy->pSpellData->pLevSpellsA[i];
            } else {
                pSpellData->uiNumLevSpells = 0;
            }
            if (pCopy->pSpellData->uiNumShouts != pSpellData->uiNumShouts) {
                void* old = pSpellData->pShoutsA;
                spellMemory().MemoryManager_Deallocate(old, false);
                pSpellData->pShoutsA = 0;
            }
            if (pCopy->pSpellData->uiNumShouts) {
                if (pCopy->pSpellData->uiNumShouts != pSpellData->uiNumShouts) {
                    pSpellData->pShoutsA = new (spellArray) TESShout*[pCopy->pSpellData->uiNumShouts];
                    pSpellData->uiNumShouts = pCopy->pSpellData->uiNumShouts;
                }
                for (unsigned i = 0; i < pCopy->pSpellData->uiNumShouts; ++i)
                    pSpellData->pShoutsA[i] = pCopy->pSpellData->pShoutsA[i];
            } else {
                pSpellData->uiNumShouts = 0;
            }
        } else {
            TESSpellList_FreeSpellList(this);
        }
    }
}
