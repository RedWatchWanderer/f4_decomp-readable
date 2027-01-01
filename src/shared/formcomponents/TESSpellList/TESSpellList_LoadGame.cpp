#include "BaseFormComponent.h"
#include <stddef.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "types/TESShout.h"

class SpellItem : public TESForm {};
class TESLevSpell : public TESForm {};
class BGSLoadGameBuffer;
extern unsigned BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadGameBuffer *);
extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer *, unsigned &);
extern TESForm *TESForm_GetFormByNumericID(unsigned);
class BGSLoadGameBuffer {
public:
  template <class T> T *LoadForm() {
    unsigned formID = 0;
    BGSLoadGameBuffer_LoadFormID(this, formID);
    return dynamic_cast<T *>(TESForm_GetFormByNumericID(formID));
  }
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
public:
  char bufferState[0x40];
  unsigned iChangeFlags;
  bool HasChange(unsigned bit) const { return ((iChangeFlags >> bit) & 1) != 0; }
};
extern void operator_delete_array(void *);
extern void *operator_new_array(size_t);
enum FormAllocation { formArray };
inline void *operator new[](size_t bytes, FormAllocation) {
  return operator_new_array(bytes);
}
enum SpellAllocation { spellArray };
inline void *operator new[](size_t bytes, SpellAllocation) {
  return MemoryManager::Instance().Allocate(bytes, 0, false);
}
inline void FreeSpellArray(void *block) {
  MemoryManager::Instance().Deallocate(block, false);
}
class TESSpellList : public BaseFormComponent {
public:
  struct SpellData {
    SpellItem **pSpellsA;
    TESLevSpell **pLevSpellsA;
    TESShout **pShoutsA;
    unsigned uiNumSpells, uiNumLevSpells, uiNumShouts;
  };
  SpellData *pSpellData;
  void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x140167e20
void TESSpellList::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
  if (!apLoadGameBuffer->HasChange(4))
    return;
  unsigned iloadCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
  if (!iloadCount) {
    if (pSpellData) {
      operator_delete_array(pSpellData->pSpellsA);
      pSpellData->pSpellsA = 0;
      pSpellData->uiNumSpells = 0;
    }
  } else {
    if (iloadCount != pSpellData->uiNumSpells) {
      operator_delete_array(pSpellData->pSpellsA);
      pSpellData->pSpellsA = new (formArray) SpellItem *[iloadCount];
      pSpellData->uiNumSpells = iloadCount;
    }
    for (unsigned i = 0; i < iloadCount; ++i) {
      SpellItem *&slot = pSpellData->pSpellsA[i];
      slot = apLoadGameBuffer->LoadForm<SpellItem>();
    }
  }
  iloadCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
  if (!iloadCount) {
    if (pSpellData) {
      FreeSpellArray(pSpellData->pLevSpellsA);
      pSpellData->pLevSpellsA = 0;
      pSpellData->uiNumLevSpells = 0;
    }
  } else {
    if (iloadCount != pSpellData->uiNumLevSpells) {
      FreeSpellArray(pSpellData->pLevSpellsA);
      pSpellData->pLevSpellsA = new (spellArray) TESLevSpell *[iloadCount];
      pSpellData->uiNumLevSpells = iloadCount;
    }
    for (unsigned i = 0; i < iloadCount; ++i) {
      TESLevSpell *&slot = pSpellData->pLevSpellsA[i];
      slot = apLoadGameBuffer->LoadForm<TESLevSpell>();
    }
  }
  iloadCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
  if (!iloadCount) {
    if (pSpellData) {
      FreeSpellArray(pSpellData->pShoutsA);
      pSpellData->pShoutsA = 0;
      pSpellData->uiNumShouts = 0;
    }
  } else {
    if (iloadCount != pSpellData->uiNumShouts) {
      FreeSpellArray(pSpellData->pShoutsA);
      pSpellData->pShoutsA = new (spellArray) TESShout *[iloadCount];
      pSpellData->uiNumShouts = iloadCount;
    }
    for (unsigned i = 0; i < iloadCount; ++i) {
      TESShout *&slot = pSpellData->pShoutsA[i];
      slot = apLoadGameBuffer->LoadForm<TESShout>();
    }
  }
}
