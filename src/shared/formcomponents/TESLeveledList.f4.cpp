// Functions of shared/formcomponents/TESLeveledList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "Setting.h"
#include <new>

// @f4 0x14015bb10
namespace ns_TESLeveledList_AddLeveledObject {
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryManager {
  void UpdateInitState(unsigned *);
  void *Allocate(size_t, size_t, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
struct MemoryScope {
  unsigned previous;
  MemoryScope() : previous(etMemContextS_2) { etMemContextS_2 = 98; }
  void restore() { etMemContextS_2 = previous; }
};
struct TESForm;
struct ContainerItemExtra;
struct LEVELED_OBJECT {
  TESForm *form;
  ContainerItemExtra *itemExtra;
  unsigned short count, level;
  signed char chanceNone;
  LEVELED_OBJECT() : form(0), itemExtra(0), count(1), level(1), chanceNone(0) {}
  ~LEVELED_OBJECT();
  static void *operator new[](size_t bytes) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(bytes, 0, false);
  }
  void LEVELED_OBJECT_vector_deleting_dtor(unsigned);
};
// src: reasoned from leveled entries and script-added slot maintenance.
struct TESLeveledList {
  void *dispatch, *chanceGlobal, *keywordChances;
  LEVELED_OBJECT *leveledLists;
  LEVELED_OBJECT **scriptAddedLists;
  unsigned char scriptListCount, count;
  LEVELED_OBJECT *InsertLeveledEntry(unsigned short level, unsigned short amount,
                                signed char chanceNone, TESForm *form,
                                ContainerItemExtra *itemExtra);
};
LEVELED_OBJECT *TESLeveledList::InsertLeveledEntry(unsigned short level,
                                              unsigned short amount,
                                              signed char chanceNone,
                                              TESForm *form,
                                              ContainerItemExtra *itemExtra) {
  MemoryScope memory;
  unsigned char pos = 0;
  LEVELED_OBJECT *old = leveledLists;
  LEVELED_OBJECT *replacement = 0;
  if (old) {
    for (; pos < count; ++pos) {
      if (old[pos].level > level)
        break;
      if (!old[pos].form) {
        replacement = old;
        break;
      }
    }
  }
  if (!replacement)
    replacement = new LEVELED_OBJECT[count + 1];
  LEVELED_OBJECT *entry = &replacement[pos];
  entry->form = form;
  entry->level = level;
  entry->count = amount;
  entry->itemExtra = itemExtra;
  entry->chanceNone = chanceNone;
  if (replacement != old) {
    if (pos)
      memcpy_s(replacement, (count + 1) * sizeof(LEVELED_OBJECT), old,
               pos * sizeof(LEVELED_OBJECT));
    if (pos < count)
      memcpy_s(entry + 1, (count + 1) * sizeof(LEVELED_OBJECT), old + pos,
               (count - pos) * sizeof(LEVELED_OBJECT));
    for (unsigned i = 0; i < scriptListCount; ++i) {
      unsigned index =
          static_cast<unsigned>((reinterpret_cast<size_t>(scriptAddedLists[i]) -
                                 reinterpret_cast<size_t>(old)) /
                                sizeof(LEVELED_OBJECT));
      if (index >= pos)
        ++index;
      scriptAddedLists[i] = replacement + index;
    }
    memset(old, 0, count * sizeof(LEVELED_OBJECT));
    ++count;
    leveledLists = replacement;
    if (old)
      old->LEVELED_OBJECT_vector_deleting_dtor(3);
  }
  memory.restore();
  return entry;
}
}   // namespace ns_TESLeveledList_AddLeveledObject

// @f4 0x14015bdb0
namespace ns_TESLeveledList_CalculateCurrentFormList {
class Actor;
class TESGlobal;
class TESBoundObject;
class BGSKeyword;
class TESLeveledList;
struct INSTANCE_FILTER;
enum LeveledListAllBelowForce {};

extern unsigned short Actor_GetLevel(const Actor *self);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);

extern void RunEpicAdjustment_u_short_int_INSTANCE_FILTER(unsigned short aPlayerLevel, int &arTargetLevel, INSTANCE_FILTER &arOutInstanceFilter);

template <class T, class U>
struct BSTTuple {
    T first;
    U second;
};

typedef BSTArray<BSTTuple<BGSKeyword *, unsigned>, BSScrapArrayAllocator> KeywordArray;
extern bool BSTArray_CopyTo_BSTArray_BSTTuple_BGSKeyword_u_int_BSScrapArrayAllocator(const KeywordArray *self, KeywordArray &dest);
extern void BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_BSTArray_BSTTuple_BGSKeyword_u_int_BSScrapArrayAllocator(KeywordArray *self, const KeywordArray &other);

struct KeywordChances : KeywordArray {
    KeywordChances() {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    KeywordChances(const KeywordChances &other) { BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_BSTArray_BSTTuple_BGSKeyword_u_int_BSScrapArrayAllocator(this, other); }
    KeywordChances &operator=(const KeywordChances &other) {
        BSTArray_CopyTo_BSTArray_BSTTuple_BGSKeyword_u_int_BSScrapArrayAllocator(&other, *this);
        return *this;
    }
    ~KeywordChances() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned auiReserve) {
        this->heap = 0;
        this->data = 0;
        this->capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        this->InitialReserve(functor, auiReserve, sizeof(T));
    }
    ~BSScrapArray() {
        if (this->data) {
            T *pItem = static_cast<T *>(this->data);
            const unsigned count = this->size;
            for (unsigned i = 0; i < count; ++i, ++pItem)
                pItem->~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T &operator[](unsigned index) { return static_cast<T *>(this->data)[index]; }
    void PopBack() {
        (*this)[this->size - 1].~T();
        --this->size;
    }
};

class ContainerItemExtra {
public:
    ~ContainerItemExtra();

    TESForm *pOwnerForm;
    void *pOwnerGlobal;
    float fHealthMult;
};

struct INSTANCE_FILTER {
    INSTANCE_FILTER() : levelOverride(0), tierStartLevel(0), altLevelsPerTier(0), epic(false) {}
    INSTANCE_FILTER &operator=(const INSTANCE_FILTER &arOther) {
        levelOverride = arOther.levelOverride;
        tierStartLevel = arOther.tierStartLevel;
        altLevelsPerTier = arOther.altLevelsPerTier;
        keywordChances = arOther.keywordChances;
        epic = arOther.epic;
        return *this;
    }

    unsigned levelOverride;
    unsigned char tierStartLevel;
    unsigned char altLevelsPerTier;
    bool epic;
    KeywordChances keywordChances;
};

struct CALCED_OBJECT {
    TESBoundObject *object;
    const char *overrideName;
    int count;
    ContainerItemExtra itemExtra;
    INSTANCE_FILTER instanceFilter;
};

struct LEVELED_OBJECT {
    TESForm *pForm;
    ContainerItemExtra *pItemExtra;
    unsigned short sCount;
    unsigned short sLevel;
    unsigned char cChanceNone;
};

class TESGlobal : public TESForm {
public:
    char globalData[0x10];
    float value;
};

namespace BSRandom {
unsigned UnsignedInt(unsigned aMin, unsigned aMax);
unsigned UnsignedInt(unsigned aMax);
}

struct KeywordChanceApplier {
    INSTANCE_FILTER *pFilter;
};
extern void BGSTypedFormValuePair_ForEachPair_lambda_41c785e8(KeywordChanceApplier *self, void *apKeywordChances);

class TESBoundObject : public TESForm {
public:
    char boundObjectData[0x48];
};

class TESLeveledList : public BaseFormComponent {
public:
    virtual unsigned char GetChanceNone();
    virtual bool GetMultCalc();
    virtual int GetMaxLevelDifference();
    virtual const char *GetOverrideName();

    void CalculateCurrentFormList(unsigned short asLevel, unsigned short asCount, BSScrapArray<CALCED_OBJECT> &arOutCont,
                                  LeveledListAllBelowForce aeAllBelowForce, bool abClampToPlayer,
                                  INSTANCE_FILTER *apInstanceFilter, const char *apOverrideName);
    static TESLeveledList *AddCalcedObject(BSScrapArray<CALCED_OBJECT> &arCont, TESBoundObject *apObject, int aiCount,
                                           const ContainerItemExtra *apExtra, const INSTANCE_FILTER *apInstanceFilter,
                                           const char *apOverrideName);
    TESGlobal *GetSpecialGlobal() const;

protected:
    void CalculateCurrentForm(unsigned short asLevel, TESForm *&apOutForm, unsigned short &asOutCount,
                              ContainerItemExtra *&apOutExtra, INSTANCE_FILTER &arOutInstanceFilter, bool abRecurse,
                              LeveledListAllBelowForce aeAllBelowForce, bool abEpicLoot, bool abClampToPlayer);

    TESGlobal *pChanceGlobal;
    void *pKeywordChanceA;
    LEVELED_OBJECT *pLeveledListA;
    LEVELED_OBJECT **pScriptAddedListA;
    unsigned char ucScriptListCount;
    unsigned char ucBaseListCount;
    unsigned char cChanceNone;
    unsigned char cLLFlags;
    unsigned char cMaxUseAllCount;
};

class TESLevItem : public TESBoundObject, public TESLeveledList {
};

class TESLevCharacter : public TESBoundObject, public TESLeveledList {
};
class TESLevSpell : public TESBoundObject, public TESLeveledList {
};
static inline TESLeveledList *GetLeveledList(TESForm *apForm) {
    int eType = apForm->cFormType;
    if (eType == 0x2e)
        return &static_cast<TESLevCharacter &>(*apForm);
    else if (eType == 0x38)
        return &static_cast<TESLevItem &>(*apForm);
    else if (eType == 0x55)
        return &static_cast<TESLevSpell &>(*apForm);
    return 0;
}

extern Actor *pPlayer_2;

// src: PC_PDB_2019 0x14015bdb0
void TESLeveledList::CalculateCurrentFormList(unsigned short asLevel, unsigned short asCount,
                                              BSScrapArray<CALCED_OBJECT> &arOutCont,
                                              LeveledListAllBelowForce aeAllBelowForce, bool abClampToPlayer,
                                              INSTANCE_FILTER *apInstanceFilter, const char *apOverrideName) {
    if (asLevel < 1)
        asLevel = 1;
    if (asCount == 0)
        return;

    INSTANCE_FILTER localfilter;
    INSTANCE_FILTER *instancefilter = apInstanceFilter ? apInstanceFilter : &localfilter;
    BSScrapArray<CALCED_OBJECT> tempcalcA(16);
    if (!apOverrideName || !*apOverrideName)
        apOverrideName = GetOverrideName();

    if (GetMultCalc()) {
        for (int i = 0; i < asCount; ++i) {
            TESForm *pcalcform = 0;
            unsigned short uscalccount = 0;
            ContainerItemExtra *pcalcextra = 0;
            INSTANCE_FILTER localfilter2;
            localfilter2 = *instancefilter;
            CalculateCurrentForm(asLevel, pcalcform, uscalccount, pcalcextra, localfilter2, false, aeAllBelowForce, false,
                                 abClampToPlayer);
            if (pcalcform && uscalccount) {
                unsigned short count = uscalccount;
                TESForm *form = pcalcform;
                TESLeveledList *pList = GetLeveledList(form);
                if (pList) {
                    pList->CalculateCurrentFormList(asLevel, count, tempcalcA, aeAllBelowForce, abClampToPlayer,
                                                    &localfilter2, apOverrideName);
                } else if (form->IsBoundObject()) {
                    TESLeveledList *pAdded = AddCalcedObject(tempcalcA, static_cast<TESBoundObject *>(form),
                                                             count, pcalcextra, &localfilter2, apOverrideName);
                    if (pAdded)
                        pAdded->CalculateCurrentFormList(asLevel, count, tempcalcA, aeAllBelowForce,
                                                         abClampToPlayer, &localfilter2, 0);
                }
            }
        }
    } else {
        {
            TESForm *pcalcform = 0;
            unsigned short uscalccount = 0;
            ContainerItemExtra *pcalcextra = 0;
            // The flag test follows initialization. The other path reuses all three output slots.
            if (cLLFlags & 4)
                goto useAll;

            CalculateCurrentForm(asLevel, pcalcform, uscalccount, pcalcextra, *instancefilter, false, aeAllBelowForce,
                                 false, abClampToPlayer);
            if (pcalcform && uscalccount) {
                unsigned short count = uscalccount;
                TESForm *form = pcalcform;
                TESLeveledList *pList = GetLeveledList(form);
                if (pList) {
                    pList->CalculateCurrentFormList(asLevel, count, tempcalcA, aeAllBelowForce, abClampToPlayer,
                                                    instancefilter, apOverrideName);
                } else if (form->IsBoundObject()) {
                    // The single draw checks the virtual predicate again before adding the form.
                    form->IsBoundObject();
                    TESLeveledList *pAdded = AddCalcedObject(tempcalcA, static_cast<TESBoundObject *>(form),
                                                             count, pcalcextra, instancefilter, apOverrideName);
                    if (pAdded)
                        pAdded->CalculateCurrentFormList(asLevel, count, tempcalcA, aeAllBelowForce,
                                                         abClampToPlayer, instancefilter, 0);
                }
            }
        }
        // Both paths join at the count loop, skipping the chance roll after a single draw.
        goto scaleCounts;

    useAll:
        {
            unsigned char ucChanceNone = GetChanceNone();
            if (BSRandom::UnsignedInt(0, 100) >= ucChanceNone) {
                {
                    KeywordChanceApplier applier;
                    applier.pFilter = instancefilter;
                    BGSTypedFormValuePair_ForEachPair_lambda_41c785e8(&applier, pKeywordChanceA);
                }
                TESGlobal *pSpecial = GetSpecialGlobal();
                if (pSpecial) {
                    int itargetlevel = asLevel;
                    unsigned uiRoll = BSRandom::UnsignedInt(100);
                    unsigned short usPlayerLevel = Actor_GetLevel(pPlayer_2);
                    if (uiRoll < static_cast<unsigned>(pSpecial->value)) {
                        RunEpicAdjustment_u_short_int_INSTANCE_FILTER(usPlayerLevel, itargetlevel, *instancefilter);
                        instancefilter->epic = true;
                        asLevel = static_cast<unsigned short>(itargetlevel);
                    }
                }
                LEVELED_OBJECT *pList = pLeveledListA;
                if (pList) {
                    unsigned uiAdded = 0;
                    for (unsigned char i = 0; i < ucBaseListCount; ++i) {
                        if (asLevel < pList[i].sLevel)
                            continue;
                        if (pList[i].cChanceNone && BSRandom::UnsignedInt(0, 100) <= pList[i].cChanceNone)
                            continue;
                        TESForm *pForm = pList[i].pForm;
                        unsigned short usCount = pList[i].sCount;
                        ContainerItemExtra *pExtra = pList[i].pItemExtra;
                        if (pForm && usCount) {
                            TESLeveledList *pSubList = 0;
                            int type = pForm->cFormType;
                            if (type == 0x2e)
                                pSubList = &static_cast<TESLevCharacter &>(*pForm);
                            else if (type == 0x38)
                                pSubList = &static_cast<TESLevItem &>(*pForm);
                            else if (type == 0x55)
                                pSubList = &static_cast<TESLevSpell &>(*pForm);
                            unsigned uiOldSize = tempcalcA.size;
                            if (pSubList) {
                                INSTANCE_FILTER localfilter2(*instancefilter);
                                pSubList->CalculateCurrentFormList(asLevel, usCount, tempcalcA, aeAllBelowForce,
                                                                   abClampToPlayer, &localfilter2, apOverrideName);
                            } else if (pForm->IsBoundObject()) {
                                instancefilter->levelOverride = asLevel;
                                TESLeveledList *pAdded =
                                    AddCalcedObject(tempcalcA, static_cast<TESBoundObject *>(pForm), usCount, pExtra,
                                                    instancefilter, apOverrideName);
                                if (pAdded) {
                                    INSTANCE_FILTER localfilter2(*instancefilter);
                                    pAdded->CalculateCurrentFormList(asLevel, usCount, tempcalcA, aeAllBelowForce,
                                                                     abClampToPlayer, &localfilter2, 0);
                                }
                            }
                            if (uiOldSize < tempcalcA.size) {
                                uiAdded += tempcalcA.size - uiOldSize;
                                if (cMaxUseAllCount && uiAdded >= cMaxUseAllCount) {
                                    while (tempcalcA.size > cMaxUseAllCount)
                                        tempcalcA.PopBack();
                                    i = ucBaseListCount;
                                }
                            }
                        }
                    }
                }
            }
        }

    scaleCounts:
        for (unsigned i = 0; i < tempcalcA.size; ++i)
            tempcalcA[i].count *= asCount;
    }
    for (unsigned i = 0; i < tempcalcA.size; ++i)
        AddCalcedObject(arOutCont, tempcalcA[i].object, tempcalcA[i].count, &tempcalcA[i].itemExtra,
                        &tempcalcA[i].instanceFilter, tempcalcA[i].overrideName);
}
}   // namespace ns_TESLeveledList_CalculateCurrentFormList

// @f4 0x14015c690
namespace ns_TESLeveledList_RemoveArrayIndices {
// Removes the entries at the given indices from a leveled list, moving the kept entries into a new array.

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

class TESForm;
// Files the thread's allocations under another memory context while it lives.
struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (ContainerItemExtra)
class ContainerItemExtra {
public:
    // src: PC_PDB_2019
    ~ContainerItemExtra();

    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
};

// One entry of a leveled list.  src: PC_PDB_2019 (LEVELED_OBJECT)
struct LEVELED_OBJECT {
    LEVELED_OBJECT() : form(0), itemExtra(0), count(1), level(1), chanceNone(0) {}
    ~LEVELED_OBJECT()
    {
        ContextScope context(98);
        delete itemExtra;
    }

    static void* operator new[](size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
    static void operator delete[](void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    TESForm* form;
    ContainerItemExtra* itemExtra;
    uint16_t count;
    uint16_t level;
    int8_t chanceNone;
};

// A BSTArray whose block comes from a scrap heap.  src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray {
public:
    enum { kNotFound = 0xFFFFFFFF };  // src: reasoned name

    uint32_t size() const { return base.size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(allocator.data)[index]; }

    // Returns the index of the first item equal to value, or kNotFound.
    uint32_t Find(const T& value) const
    {
        uint32_t found = kNotFound;
        for (uint32_t i = 0; i < size() && found == kNotFound; ++i) {
            if ((*this)[i] == value) {
                found = i;
            }
        }
        return found;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 (TESLeveledList)
class TESLeveledList {
public:
    void RemoveArrayIndices(const BSScrapArray<uint8_t>& indices);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LEVELED_OBJECT* leveledLists;
    uint64_t unk20;
    uint8_t unk28;
    uint8_t baseListCount;
};

// src: PC_PDB_2019 0x14015c690
void TESLeveledList::RemoveArrayIndices(const BSScrapArray<uint8_t>& indices)
{
    uint8_t newCount = baseListCount - static_cast<uint8_t>(indices.size());
    if (newCount < baseListCount) {
        LEVELED_OBJECT* newLists = 0;
        if (newCount) {
            newLists = new LEVELED_OBJECT[newCount];
            uint32_t keptCount = 0;
            for (uint8_t i = 0; i < baseListCount; ++i) {
                if (indices.Find(i) == BSScrapArray<uint8_t>::kNotFound) {
                    LEVELED_OBJECT& kept = newLists[keptCount++];
                    LEVELED_OBJECT& old = leveledLists[i];
                    kept.form = old.form;
                    kept.count = old.count;
                    kept.level = old.level;
                    kept.chanceNone = old.chanceNone;
                    kept.itemExtra = old.itemExtra;
                    leveledLists[i].itemExtra = 0;
                }
            }
        }
        delete[] leveledLists;
        leveledLists = newLists;
        baseListCount = newCount;
    }
}
}   // namespace ns_TESLeveledList_RemoveArrayIndices

// @f4 0x14015cc40
namespace ns_TESLeveledList_CopyComponent {
class TESForm;
class TESGlobal;

// src: PC_PDB_2019 0x141b0f450
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& Instance() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 0x14007e920, field names describe the ownership and condition data.
class ContainerItemExtra {
public:
    ContainerItemExtra() throw();
    void Copy(const ContainerItemExtra* source);
    bool IsDefault() const;

    static void* operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

private:
    TESForm* owner;
    union {
        TESGlobal* global;
        int rank;
    } ownership;
    float healthMult;
};

// src: PC_PDB_2019 0x14015b4d0, field names describe the leveled-list entry.
struct LEVELED_OBJECT {
    LEVELED_OBJECT() throw() : form(nullptr), extra(nullptr), count(1), level(1), chanceNone(0) {}
    ~LEVELED_OBJECT();

    static void* operator new[](size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    TESForm* form;
    ContainerItemExtra* extra;
    unsigned short count;
    unsigned short level;
    unsigned char chanceNone;
};

// src: PC_PDB_2019 0x14015cc40
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* form);
    virtual bool CompareComponent(BaseFormComponent* component);
    virtual void CopyComponent(BaseFormComponent* component, TESForm* form);
    virtual void CopyComponent(BaseFormComponent* component);
};

// src: PC_PDB_2019 0x14015cc40
class TESLeveledList : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual unsigned char GetChanceNone();
    virtual bool GetCalcForEachItemInCount();

    TESGlobal* GetSpecialGlobal() const;
    void SetSpecialGlobal(TESGlobal* global);
    void FreeLeveledList();

private:
    // src: reasoned from the list flags copied by the component.
    enum ListFlags {
        CalcFromAllLevels = 1,
        CalcForEachItemInCount = 2,
        UseAll = 4
    };

    TESGlobal* pChanceGlobal;
    // The keyword-chance array is managed separately from the base entry array.
    class KeywordChanceArray;
    KeywordChanceArray* pKeywordChanceA;
    LEVELED_OBJECT* pLeveledListA;
    LEVELED_OBJECT** pScriptAddedListA;
    unsigned char ucScriptListCount;
    unsigned char ucBaseListCount;
    unsigned char cChanceNone;
    unsigned char cLLFlags;
    unsigned char cMaxUseAllCount;
};

// src: PC_PDB_2019 0x1400078e0
enum MEM_CONTEXT {
    LeveledListContext = 98
};

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2) {
        etMemContextS_2 = context;
    }

    ~AutoMemContext() {
        etMemContextS_2 = previousContext;
    }

private:
    unsigned int previousContext;
};

// src: PC_PDB_2019 0x14015cc40
void TESLeveledList::CopyComponent(BaseFormComponent* apCopyFC) {
    AutoMemContext memoryContext(LeveledListContext);

    TESLeveledList* source = dynamic_cast<TESLeveledList*>(apCopyFC);
    if (source) {
        FreeLeveledList();
        if ((ucBaseListCount = source->ucBaseListCount) != 0) {
            LEVELED_OBJECT* entries = new LEVELED_OBJECT[ucBaseListCount];
            pLeveledListA = entries;
            const LEVELED_OBJECT* sourceEntries = source->pLeveledListA;
            for (unsigned char index = 0; index < ucBaseListCount; ++index) {
                LEVELED_OBJECT& entry = entries[index];
                const LEVELED_OBJECT& sourceEntry = sourceEntries[index];
                entry.form = sourceEntry.form;
                entry.count = sourceEntry.count;
                entry.level = sourceEntry.level;
                entry.chanceNone = sourceEntry.chanceNone;
                entry.extra = sourceEntry.extra;
                if (sourceEntry.extra && !sourceEntry.extra->IsDefault()) {
                    entry.extra = new ContainerItemExtra;
                    entry.extra->Copy(sourceEntry.extra);
                } else {
                    entry.extra = nullptr;
                }
            }
        }

        pChanceGlobal = source->pChanceGlobal;
        cChanceNone = source->GetChanceNone();
        if (source->cLLFlags & CalcFromAllLevels) {
            cLLFlags |= CalcFromAllLevels;
        } else {
            cLLFlags &= ~CalcFromAllLevels;
        }
        if (source->GetCalcForEachItemInCount()) {
            cLLFlags |= CalcForEachItemInCount;
        } else {
            cLLFlags &= ~CalcForEachItemInCount;
        }
        if (source->cLLFlags & UseAll) {
            cLLFlags |= UseAll;
        } else {
            cLLFlags &= ~UseAll;
        }
        SetSpecialGlobal(source->GetSpecialGlobal());
        cMaxUseAllCount = source->cMaxUseAllCount;
    }
}
}   // namespace ns_TESLeveledList_CopyComponent

// @f4 0x14015d1e0
namespace ns_TESLeveledList_RemoveAllScriptAddedLeveledObjects {
class MemoryManager;
struct LEVELED_OBJECT;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, size_t aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired);
extern void *LEVELED_OBJECT_vector_deleting_dtor(LEVELED_OBJECT *self, unsigned flags);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
inline MemoryManager *GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryScope {
    unsigned previous;
    MemoryScope() : previous(etMemContextS_2) { etMemContextS_2 = 0x62; }
    ~MemoryScope() { etMemContextS_2 = previous; }
};
class TESForm;
class ContainerItemExtra;
struct LEVELED_OBJECT {
    TESForm *pForm;
    ContainerItemExtra *pItemExtra;
    unsigned short sCount, sLevel;
    unsigned char cChanceNone;
    LEVELED_OBJECT() : pForm(0), pItemExtra(0), sCount(1), sLevel(1), cChanceNone(0) {}
    ~LEVELED_OBJECT();
    static void *operator new[](size_t size) throw() {
        return MemoryManager_Allocate(GetMemoryManager(), size, 0, false);
    }

};
class TESLeveledList {
public:
    void *vtable, *pChanceGlobal, *pKeywordChanceA;
    LEVELED_OBJECT *pLeveledListA, **pScriptAddedListA;
    unsigned char ucScriptListCount, ucBaseListCount;
    void RemoveAllScriptAddedLeveledObjects();
};

// src: PC_PDB_2019 0x14015d1e0
void TESLeveledList::RemoveAllScriptAddedLeveledObjects() {
    MemoryScope context;
    unsigned char count = ucBaseListCount - ucScriptListCount;
    LEVELED_OBJECT *replacement = 0;
    if (count != ucBaseListCount) {
        if (count) {
            replacement = new LEVELED_OBJECT[count];
            LEVELED_OBJECT *dest = replacement;
            for (unsigned char i = 0; i < ucBaseListCount; ++i) {
                bool found = false;
                LEVELED_OBJECT *entry = &pLeveledListA[i];
                for (unsigned j = 0; j < ucScriptListCount && !found; ++j)
                    found = entry == pScriptAddedListA[j];
                if (!found) {
                    LEVELED_OBJECT &slot = *dest++;
                    slot.pForm = entry->pForm;
                    slot.sCount = entry->sCount;
                    slot.sLevel = entry->sLevel;
                    slot.cChanceNone = entry->cChanceNone;
                    slot.pItemExtra = entry->pItemExtra;
                    entry->pItemExtra = 0;
                }
            }
        }
        if (pLeveledListA)
            LEVELED_OBJECT_vector_deleting_dtor(pLeveledListA, 3);
        pLeveledListA = replacement;
        ucBaseListCount = count;
    }
    ucScriptListCount = 0;
    LEVELED_OBJECT **scriptEntries = pScriptAddedListA;
    MemoryManager_Deallocate(GetMemoryManager(), scriptEntries, false);
    pScriptAddedListA = 0;
}
}   // namespace ns_TESLeveledList_RemoveAllScriptAddedLeveledObjects

// @f4 0x14015d3d0
namespace ns_TESLeveledList_AddScriptAddedLeveledObject {
extern __declspec(thread) uint32_t etMemContextS_2;

struct AutoMemoryContext {
    uint32_t uiSavedContext;
    AutoMemoryContext(uint32_t auiContext) {
        uiSavedContext = etMemContextS_2;
        etMemContextS_2 = auiContext;
    }
    ~AutoMemoryContext() {
        etMemContextS_2 = uiSavedContext;
    }
};

struct LEVELED_OBJECT;
struct ContainerItemExtra;

struct BaseFormComponent {
    virtual ~BaseFormComponent() {}
};

struct TESForm : public BaseFormComponent {
    virtual void vfn1() {}
    virtual void vfn2() {}
    virtual void vfn3() {}
    virtual void vfn4() {}
    virtual void vfn5() {}
    virtual void vfn6() {}
    virtual void vfn7() {}
    virtual void vfn8() {}
    virtual void vfn9() {}
    virtual void vfn10() {}
    virtual void vfn11() {}
    virtual void vfn12() {}
    virtual void AddChange(uint32_t auiChangeFlags) {}
};

class TESLeveledList : public BaseFormComponent {
public:
    LEVELED_OBJECT* InsertLeveledEntry(uint16_t asLevel, uint16_t asCount, int8_t acChanceNone, TESForm* apForm, ContainerItemExtra* apExtra);
    void AppendPointerToScriptAddedList(LEVELED_OBJECT* apEntry);
    void AddScriptAddedLeveledObject(TESForm* apOwner, unsigned short asLevel, unsigned short asCount, TESForm* apForm);
};

// src: PC_PDB_2019 0x14015d3d0
void TESLeveledList::AddScriptAddedLeveledObject(TESForm* apOwner, unsigned short asLevel, unsigned short asCount, TESForm* apForm) {
    AutoMemoryContext guard(0x62);
    LEVELED_OBJECT* pEntry = InsertLeveledEntry(asLevel, asCount, 0, apForm, nullptr);
    if (pEntry) {
        AppendPointerToScriptAddedList(pEntry);
        apOwner->AddChange(0x80000000);
    }
}
}   // namespace ns_TESLeveledList_AddScriptAddedLeveledObject

// @f4 0x14015e180
namespace ns_BSTArray_ConstructItems_u_int_u_int_CALCED_OBJECT {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;

    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};

extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArray_CopyTo_BSTArray_BSTTuple_BGSKeyword_u_int_BSScrapArrayAllocator(void const* self, void* arDestArray);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
private:
    template<class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

class TESBoundObject;
class TESForm;
class TESGlobal;
class BGSKeyword;
class ContainerItemExtra;
extern void ContainerItemExtra_ctor(ContainerItemExtra*);
extern void ContainerItemExtra_Copy(ContainerItemExtra* self, ContainerItemExtra const* apCopy);

class ContainerItemExtra {
    TESForm* pOwnerForm;
    union {
        TESGlobal* pOwnerGlobal;
        int iOwnerRank;
        void* pUnion;
    };
    float fHealthMult;
public:
    ContainerItemExtra() { ContainerItemExtra_ctor(this); }
};

template<class T, class U> struct BSTTuple {
    T first;
    U second;
};

struct INSTANCE_FILTER {
    unsigned levelOverride;
    unsigned char tierStartLevel, altLevelsPerTier;
    bool epic;
    BSTArray<BSTTuple<BGSKeyword*, unsigned>, BSScrapArrayAllocator> keywordChances;

    INSTANCE_FILTER() : levelOverride(0), tierStartLevel(0), altLevelsPerTier(0), epic(false) {}
};

struct CALCED_OBJECT {
    TESBoundObject* object;
    const char* overrideName;
    int count;
    ContainerItemExtra itemExtra;
    INSTANCE_FILTER instanceFilter;

    CALCED_OBJECT(const CALCED_OBJECT& other) {
        object = other.object;
        overrideName = other.overrideName;
        count = other.count;
        ContainerItemExtra_Copy(&itemExtra, &other.itemExtra);
        instanceFilter.levelOverride = other.instanceFilter.levelOverride;
        instanceFilter.tierStartLevel = other.instanceFilter.tierStartLevel;
        instanceFilter.altLevelsPerTier = other.instanceFilter.altLevelsPerTier;
        BSTArray_CopyTo_BSTArray_BSTTuple_BGSKeyword_u_int_BSScrapArrayAllocator(&other.instanceFilter.keywordChances, &instanceFilter.keywordChances);
        instanceFilter.epic = other.instanceFilter.epic;
    }
};

template<> template<>
// src: PC_PDB_2019 0x14015e180
void BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::ConstructItems<const CALCED_OBJECT&>(
    unsigned aiStartIndex, unsigned aiCount, const CALCED_OBJECT& aP0)
{
    CALCED_OBJECT* next = static_cast<CALCED_OBJECT*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CALCED_OBJECT(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_CALCED_OBJECT

// @f4 0x1429ac360
namespace ns_init_fSpecialLootMaxPCLevelBase {
// src: PC_PDB_2019 0x1429ac360: fSpecialLootMaxPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac360 and its atexit
// destructor 0x142b57e80.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelBase("fEpicLootMaxPCLevelBase", 0.0f);
}   // namespace ns_init_fSpecialLootMaxPCLevelBase

// @f4 0x1429ac3d0
namespace ns_init_fSpecialLootMaxPCLevelMult {
// src: PC_PDB_2019 0x1429ac3d0: fSpecialLootMaxPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac3d0 and its atexit
// destructor 0x142b57ec0.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelMult("fEpicLootMaxPCLevelMult", 1.0f);
}   // namespace ns_init_fSpecialLootMaxPCLevelMult

// @f4 0x1429ac440
namespace ns_init_fSpecialLootMaxZoneLevelBase {
// src: PC_PDB_2019 0x1429ac440: fSpecialLootMaxZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac440 and its atexit
// destructor 0x142b57f00.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelBase("fEpicLootMaxZoneLevelBase", 0.0f);
}   // namespace ns_init_fSpecialLootMaxZoneLevelBase

// @f4 0x1429ac4b0
namespace ns_init_fSpecialLootMaxZoneLevelMult {
// src: PC_PDB_2019 0x1429ac4b0: fSpecialLootMaxZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac4b0 and its atexit
// destructor 0x142b57f40.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelMult("fEpicLootMaxZoneLevelMult", 1.5f);
}   // namespace ns_init_fSpecialLootMaxZoneLevelMult

// @f4 0x1429ac520
namespace ns_init_fSpecialLootMinPCLevelBase {
// src: PC_PDB_2019 0x1429ac520: fSpecialLootMinPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac520 and its atexit
// destructor 0x142b57f80.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelBase("fEpicLootMinPCLevelBase", 0.0f);
}   // namespace ns_init_fSpecialLootMinPCLevelBase

// @f4 0x1429ac590
namespace ns_init_fSpecialLootMinPCLevelMult {
// src: PC_PDB_2019 0x1429ac590: fSpecialLootMinPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac590 and its atexit
// destructor 0x142b57fc0.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelMult("fEpicLootMinPCLevelMult", 0.5f);
}   // namespace ns_init_fSpecialLootMinPCLevelMult

// @f4 0x1429ac600
namespace ns_init_fSpecialLootMinZoneLevelBase {
// src: PC_PDB_2019 0x1429ac600: fSpecialLootMinZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac600 and its atexit
// destructor 0x142b58000.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelBase("fEpicLootMinZoneLevelBase", 0.0f);
}   // namespace ns_init_fSpecialLootMinZoneLevelBase

// @f4 0x1429ac670
namespace ns_init_fSpecialLootMinZoneLevelMult {
// src: PC_PDB_2019 0x1429ac670: fSpecialLootMinZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac670 and its atexit
// destructor 0x142b58040.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelMult("fEpicLootMinZoneLevelMult", 0.5f);
}   // namespace ns_init_fSpecialLootMinZoneLevelMult

// @f4 0x1429ac6e0
namespace ns_init_fSpecialLootWeighting {
// src: PC_PDB_2019 0x1429ac6e0: fSpecialLootWeighting. One definition, two functions: its dynamic initializer 0x1429ac6e0 and its atexit
// destructor 0x142b58080.
SettingT<GameSettingCollection> fSpecialLootWeighting("fEpicLootWeighting", 4.0f);
}   // namespace ns_init_fSpecialLootWeighting

// @f4 0x1429ac750
namespace ns_init_iDefaultLLKeywordChance {
// src: PC_PDB_2019 0x1429ac750: iDefaultLLKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac750 and its atexit
// destructor 0x142b580c0.
SettingT<GameSettingCollection> iDefaultLLKeywordChance("iDefaultLLKeywordChance", 50);
}   // namespace ns_init_iDefaultLLKeywordChance

// @f4 0x1429ac7b0
namespace ns_init_iSpecialLootEpicKeywordChance {
// src: PC_PDB_2019 0x1429ac7b0: iSpecialLootEpicKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac7b0 and its atexit
// destructor 0x142b58100.
SettingT<GameSettingCollection> iSpecialLootEpicKeywordChance("iEpicLootEpicKeywordChance", 20);
}   // namespace ns_init_iSpecialLootEpicKeywordChance

// @f4 0x142b57e80
namespace ns_atexit_fSpecialLootMaxPCLevelBase {
// src: PC_PDB_2019 0x1429ac360: fSpecialLootMaxPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac360 and its atexit
// destructor 0x142b57e80.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelBase("fEpicLootMaxPCLevelBase", 0.0f);
}   // namespace ns_atexit_fSpecialLootMaxPCLevelBase

// @f4 0x142b57ec0
namespace ns_atexit_fSpecialLootMaxPCLevelMult {
// src: PC_PDB_2019 0x1429ac3d0: fSpecialLootMaxPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac3d0 and its atexit
// destructor 0x142b57ec0.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelMult("fEpicLootMaxPCLevelMult", 1.0f);
}   // namespace ns_atexit_fSpecialLootMaxPCLevelMult

// @f4 0x142b57f00
namespace ns_atexit_fSpecialLootMaxZoneLevelBase {
// src: PC_PDB_2019 0x1429ac440: fSpecialLootMaxZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac440 and its atexit
// destructor 0x142b57f00.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelBase("fEpicLootMaxZoneLevelBase", 0.0f);
}   // namespace ns_atexit_fSpecialLootMaxZoneLevelBase

// @f4 0x142b57f40
namespace ns_atexit_fSpecialLootMaxZoneLevelMult {
// src: PC_PDB_2019 0x1429ac4b0: fSpecialLootMaxZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac4b0 and its atexit
// destructor 0x142b57f40.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelMult("fEpicLootMaxZoneLevelMult", 1.5f);
}   // namespace ns_atexit_fSpecialLootMaxZoneLevelMult

// @f4 0x142b57f80
namespace ns_atexit_fSpecialLootMinPCLevelBase {
// src: PC_PDB_2019 0x1429ac520: fSpecialLootMinPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac520 and its atexit
// destructor 0x142b57f80.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelBase("fEpicLootMinPCLevelBase", 0.0f);
}   // namespace ns_atexit_fSpecialLootMinPCLevelBase

// @f4 0x142b57fc0
namespace ns_atexit_fSpecialLootMinPCLevelMult {
// src: PC_PDB_2019 0x1429ac590: fSpecialLootMinPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac590 and its atexit
// destructor 0x142b57fc0.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelMult("fEpicLootMinPCLevelMult", 0.5f);
}   // namespace ns_atexit_fSpecialLootMinPCLevelMult

// @f4 0x142b58000
namespace ns_atexit_fSpecialLootMinZoneLevelBase {
// src: PC_PDB_2019 0x1429ac600: fSpecialLootMinZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac600 and its atexit
// destructor 0x142b58000.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelBase("fEpicLootMinZoneLevelBase", 0.0f);
}   // namespace ns_atexit_fSpecialLootMinZoneLevelBase

// @f4 0x142b58040
namespace ns_atexit_fSpecialLootMinZoneLevelMult {
// src: PC_PDB_2019 0x1429ac670: fSpecialLootMinZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac670 and its atexit
// destructor 0x142b58040.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelMult("fEpicLootMinZoneLevelMult", 0.5f);
}   // namespace ns_atexit_fSpecialLootMinZoneLevelMult

// @f4 0x142b58080
namespace ns_atexit_fSpecialLootWeighting {
// src: PC_PDB_2019 0x1429ac6e0: fSpecialLootWeighting. One definition, two functions: its dynamic initializer 0x1429ac6e0 and its atexit
// destructor 0x142b58080.
SettingT<GameSettingCollection> fSpecialLootWeighting("fEpicLootWeighting", 4.0f);
}   // namespace ns_atexit_fSpecialLootWeighting

// @f4 0x142b580c0
namespace ns_atexit_iDefaultLLKeywordChance {
// src: PC_PDB_2019 0x1429ac750: iDefaultLLKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac750 and its atexit
// destructor 0x142b580c0.
SettingT<GameSettingCollection> iDefaultLLKeywordChance("iDefaultLLKeywordChance", 50);
}   // namespace ns_atexit_iDefaultLLKeywordChance

// @f4 0x142b58100
namespace ns_atexit_iSpecialLootEpicKeywordChance {
// src: PC_PDB_2019 0x1429ac7b0: iSpecialLootEpicKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac7b0 and its atexit
// destructor 0x142b58100.
SettingT<GameSettingCollection> iSpecialLootEpicKeywordChance("iEpicLootEpicKeywordChance", 20);
}   // namespace ns_atexit_iSpecialLootEpicKeywordChance
