// Functions of shared/formcomponents/TESLeveledList in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include <stddef.h>
#include <string.h>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "BaseFormComponent.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include <new>
#include "shared/BGSLocalizedStringDL.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSPreloadable.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "types/ContainerItemExtra.h"
#include "types/BGSKeyword.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSMaterialType.h"
#include "types/BGSInstanceNamingRules.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSoundTagComponent.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSEquipType.h"
#include "types/BGSMessageIcon.h"
#include "types/BGSPickupPutdownSounds.h"
#include "types/BGSBlockBashData.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSInstanceNamingRulesForm.h"
#include "Actor.h"
#include "types/LEVELED_OBJECT.h"
#include "types/BGSTransform.h"

// @f4 0x14015bb10  shared/formcomponents/TESLeveledList.cpp:311
namespace ns_TESLeveledList_AddLeveledObject {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryManager {
  void UpdateInitState(unsigned *);
  void *Allocate(size_t, size_t, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
struct MemoryScope {
  unsigned previous;
  MemoryScope() : previous(etMemContextS) { etMemContextS = 98; }
  void restore() { etMemContextS = previous; }
};
struct LEVELED_OBJECT {
  TESForm *pForm;
  ContainerItemExtra *pItemExtra;
  unsigned short sCount, sLevel;
  signed char cChanceNone;
  LEVELED_OBJECT() : pForm(0), pItemExtra(0), sCount(1), sLevel(1), cChanceNone(0) {}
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
  void *dispatch, *pChanceGlobal, *pKeywordChanceA;
  LEVELED_OBJECT *pLeveledListA;
  LEVELED_OBJECT **pScriptAddedListA;
  unsigned char ucScriptListCount, ucBaseListCount;
  LEVELED_OBJECT *InsertLeveledEntry(unsigned short level, unsigned short amount,
                                signed char chanceNone, TESForm *form,
                                ContainerItemExtra *itemExtra);
};
LEVELED_OBJECT *TESLeveledList::InsertLeveledEntry(unsigned short asLevel,
                                              unsigned short asCount,
                                              signed char acChanceNone,
                                              TESForm *apForm,
                                              ContainerItemExtra *apExtra) {
  MemoryScope memory;
  unsigned char pos = 0;
  LEVELED_OBJECT *poldList = pLeveledListA;
  LEVELED_OBJECT *pnewList = 0;
  if (poldList) {
    for (; pos < ucBaseListCount; ++pos) {
      if (poldList[pos].sLevel > asLevel)
        break;
      if (!poldList[pos].pForm) {
        pnewList = poldList;
        break;
      }
    }
  }
  if (!pnewList)
    pnewList = new LEVELED_OBJECT[ucBaseListCount + 1];
  LEVELED_OBJECT *pnew = &pnewList[pos];
  pnew->pForm = apForm;
  pnew->sLevel = asLevel;
  pnew->sCount = asCount;
  pnew->pItemExtra = apExtra;
  pnew->cChanceNone = acChanceNone;
  if (pnewList != poldList) {
    if (pos)
      memcpy_s(pnewList, (ucBaseListCount + 1) * sizeof(LEVELED_OBJECT), poldList,
               pos * sizeof(LEVELED_OBJECT));
    if (pos < ucBaseListCount)
      memcpy_s(pnew + 1, (ucBaseListCount + 1) * sizeof(LEVELED_OBJECT), poldList + pos,
               (ucBaseListCount - pos) * sizeof(LEVELED_OBJECT));
    for (unsigned i = 0; i < ucScriptListCount; ++i) {
      unsigned uioldindex =
          static_cast<unsigned>((reinterpret_cast<size_t>(pScriptAddedListA[i]) -
                                 reinterpret_cast<size_t>(poldList)) /
                                sizeof(LEVELED_OBJECT));
      if (uioldindex >= pos)
        ++uioldindex;
      pScriptAddedListA[i] = pnewList + uioldindex;
    }
    memset(poldList, 0, ucBaseListCount * sizeof(LEVELED_OBJECT));
    ++ucBaseListCount;
    pLeveledListA = pnewList;
    if (poldList)
      poldList->LEVELED_OBJECT_vector_deleting_dtor(3);
  }
  memory.restore();
  return pnew;
}
}   // namespace ns_TESLeveledList_AddLeveledObject

// @f4 0x14015c690  shared/formcomponents/TESLeveledList.cpp:1263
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

// Files the thread's allocations under another memory context while it lives.
struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = saved; }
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
    LEVELED_OBJECT() : pForm(0), pItemExtra(0), sCount(1), sLevel(1), cChanceNone(0) {}
    ~LEVELED_OBJECT()
    {
        ContextScope context(98);
        delete pItemExtra;
    }

    static void* operator new[](size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
    static void operator delete[](void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    TESForm* pForm;
    ContainerItemExtra* pItemExtra;
    uint16_t sCount;
    uint16_t sLevel;
    int8_t cChanceNone;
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
    uint64_t pChanceGlobal;
    uint64_t pKeywordChanceA;
    LEVELED_OBJECT* pLeveledListA;
    uint64_t pScriptAddedListA;
    uint8_t ucScriptListCount;
    uint8_t ucBaseListCount;
};

// src: PC_PDB_2019 0x14015c690
void TESLeveledList::RemoveArrayIndices(const BSScrapArray<uint8_t>& arIndices)
{
    uint8_t ucnewSize = ucBaseListCount - static_cast<uint8_t>(arIndices.size());
    if (ucnewSize < ucBaseListCount) {
        LEVELED_OBJECT* pnewList = 0;
        if (ucnewSize) {
            pnewList = new LEVELED_OBJECT[ucnewSize];
            uint32_t keptCount = 0;
            for (uint8_t i = 0; i < ucBaseListCount; ++i) {
                if (arIndices.Find(i) == BSScrapArray<uint8_t>::kNotFound) {
                    LEVELED_OBJECT& kept = pnewList[keptCount++];
                    LEVELED_OBJECT& old = pLeveledListA[i];
                    kept.pForm = old.pForm;
                    kept.sCount = old.sCount;
                    kept.sLevel = old.sLevel;
                    kept.cChanceNone = old.cChanceNone;
                    kept.pItemExtra = old.pItemExtra;
                    pLeveledListA[i].pItemExtra = 0;
                }
            }
        }
        delete[] pLeveledListA;
        pLeveledListA = pnewList;
        ucBaseListCount = ucnewSize;
    }
}
}   // namespace ns_TESLeveledList_RemoveArrayIndices

// @f4 0x14015c940  shared/formcomponents/TESLeveledList.cpp:688
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESLeveledList_AddCalcedObject {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESGlobal;
class TESLevItem;
class TESAmmo;
class TESObjectSTAT;
class EnchantmentItem;
class DestructibleObjectData;
struct LEVELED_OBJECT;

namespace BGSTypedFormValuePair
{
    union SharedVal;
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (this->data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return Allocator::QBuffer()[auiIndex]; }

    template <class T2, class A2>
    bool CopyTo(BSTArray<T2, A2>& arDest) const;

    void Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != static_cast<uint32_t>(-1))
            ConstructItems<const T&>(uiIndex, 1, arItem);
    }

private:
    template <class U>
    void ConstructItems(uint32_t auiIndex, uint32_t auiCount, U aItem);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class T, class A1, class A2>
bool CompareArrays(const BSTArray<T, A1>& arA, const BSTArray<T, A2>& arB);

class ContainerItemExtra
{
public:
    ContainerItemExtra();
    ~ContainerItemExtra();
    bool Compare(const ContainerItemExtra* apOther) const;
    void Copy(const ContainerItemExtra* apOther);
    bool IsDefault() const;

    TESForm* pOwnerForm;
    union
    {
        TESGlobal* pOwnerGlobal;
        int iOwnerRank;
        void* pUnion;
    };
    float fHealthMult;
};

struct INSTANCE_FILTER
{
    INSTANCE_FILTER() : uiLevelOverride(0), cTierStartLevel(0), cAltLevelsPerTier(0), bEpic(false) {}

    bool IsEmpty() const
    {
        return uiLevelOverride == 0 && cTierStartLevel == 0 && cAltLevelsPerTier == 0 && KeywordChanceA.size == 0;
    }
    bool operator==(const INSTANCE_FILTER& arOther) const
    {
        return uiLevelOverride == arOther.uiLevelOverride && cTierStartLevel == arOther.cTierStartLevel
            && cAltLevelsPerTier == arOther.cAltLevelsPerTier && bEpic == arOther.bEpic
            && CompareArrays(KeywordChanceA, arOther.KeywordChanceA);
    }
    INSTANCE_FILTER& operator=(const INSTANCE_FILTER& arOther)
    {
        uiLevelOverride = arOther.uiLevelOverride;
        cTierStartLevel = arOther.cTierStartLevel;
        cAltLevelsPerTier = arOther.cAltLevelsPerTier;
        arOther.KeywordChanceA.CopyTo(KeywordChanceA);
        bEpic = arOther.bEpic;
        return *this;
    }

    uint32_t uiLevelOverride;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA;
};

namespace BGSMod
{
    namespace Template
    {
        class Items : public BaseFormComponent
        {
        public:
            void* pItems;
            uint32_t uiCount;
            uint32_t uiAlloc;
            void* pExtra;
        };
    }
}



class TESObject : public TESForm
{
public:
};

class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        int16_t sMinX;
        int16_t sMinY;
        int16_t sMinZ;
        int16_t sMaxX;
        int16_t sMaxY;
        int16_t sMaxZ;
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

struct CALCED_OBJECT
{
    CALCED_OBJECT() : pObject(0), pOverrideName(0), iCount(0) {}

    TESBoundObject* pObject;
    const char* pOverrideName;
    int iCount;
    ContainerItemExtra ExtraData;
    INSTANCE_FILTER InstanceFilter;
};

class TESLeveledList : public BaseFormComponent
{
public:
    static TESLeveledList* AddCalcedObject(BSScrapArray<CALCED_OBJECT>& arCont, TESBoundObject* apObject, int aiCount, const ContainerItemExtra* apExtra, const INSTANCE_FILTER* apInstanceFilter, const char* apOverrideName);

    TESGlobal* pChanceGlobal;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pKeywordChanceA;
    LEVELED_OBJECT* pLeveledListA;
    LEVELED_OBJECT** pScriptAddedListA;
    uint8_t ucScriptListCount;
    uint8_t ucBaseListCount;
    uint8_t cChanceNone;
    uint8_t cLLFlags;
    uint8_t cMaxUseAllCount;
};

class TESLevItem : public TESBoundObject, public TESLeveledList
{
public:
};


class TESFullName : public BaseFormComponent
{
public:
    BGSLocalizedString FullName;
};

class TESModel : public BaseFormComponent
{
public:
    BSFixedString Model;
    void* pTextures;
    void* pAddons;
    uint32_t* pMaterials;
    uint32_t uiHash;
    uint32_t uiFlags;
};

class TESModelTextureSwap : public TESModel
{
public:
};


class TESTexture : public BaseFormComponent
{
public:
    BSFixedString TextureName;
};

class TESIcon : public TESTexture
{
public:
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    EnchantmentItem* pFormEnchanting;
    uint16_t eCastingType;
    uint16_t iAmountofEnchantment;
};









class TESDescription : public BaseFormComponent
{
public:
    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    BGSLocalizedStringDL DescriptionText;
};


class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
};

class TESObjectWEAP :
    public TESBoundObject,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESIcon,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSEquipType,
    public BGSPreloadable,
    public BGSMessageIcon,
    public BGSPickupPutdownSounds,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        BGSSoundDescriptorForm* pAttackSound;
        BGSSoundDescriptorForm* pAttackSound2D;
        BGSSoundDescriptorForm* pAttackLoop;
        BGSSoundDescriptorForm* pAttackFailSound;
        BGSSoundDescriptorForm* pIdleSound;
        BGSSoundDescriptorForm* pEquipSound;
        BGSSoundDescriptorForm* pUnequipSound;
        BGSSoundDescriptorForm* pFastEquipSound;
        BGSBlockBashData* pBlockBashData;
        TESObjectSTAT* pFirstPersonModel;
        TESAmmo* pAmmo;
        TESLevItem* pNPCAddAmmoList;
    };

    struct Data : public InstanceData
    {
    };

    Data WeaponData;
};

// src: PC_PDB_2019 0x14015c940
TESLeveledList* TESLeveledList::AddCalcedObject(BSScrapArray<CALCED_OBJECT>& arCont, TESBoundObject* apObject, int aiCount, const ContainerItemExtra* apExtra, const INSTANCE_FILTER* apInstanceFilter, const char* apOverrideName)
{
    TESLeveledList* pretLevList = 0;
    bool bFound = false;
    for (uint32_t i = 0; i < arCont.QSize(); ++i)
    {
        if (arCont[i].pObject == apObject
            && ((!apExtra && arCont[i].ExtraData.IsDefault()) || !arCont[i].ExtraData.Compare(apExtra))
            && (!apOverrideName || arCont[i].pOverrideName == apOverrideName))
        {
            CALCED_OBJECT& rCalced = arCont[i];
            if (!apInstanceFilter ? rCalced.InstanceFilter.IsEmpty() : *apInstanceFilter == rCalced.InstanceFilter)
            {
                rCalced.iCount += aiCount;
                bFound = true;
                i = arCont.QSize();
            }
        }
    }
    if (!bFound)
    {
        CALCED_OBJECT temp;
        temp.pObject = apObject;
        temp.iCount = aiCount;
        temp.pOverrideName = apOverrideName;
        if (apInstanceFilter)
            temp.InstanceFilter = *apInstanceFilter;
        if (apExtra)
            temp.ExtraData.Copy(apExtra);
        arCont.Add(temp);
        if (apObject->cFormType == WEAP_ID)
            pretLevList = static_cast<TESObjectWEAP*>(apObject)->WeaponData.pNPCAddAmmoList;
    }
    return pretLevList;
}
}   // namespace ns_TESLeveledList_AddCalcedObject
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14015cc40  shared/formcomponents/TESLeveledList.cpp:1166
namespace ns_TESLeveledList_CopyComponent {
class TESGlobal;

// src: PC_PDB_2019 0x141b0f450
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;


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
    TESForm* pOwnerForm;
    union {
        TESGlobal* global;
        int rank;
    } ownership;
    float fHealthMult;
};

// src: PC_PDB_2019 0x14015b4d0, field names describe the leveled-list entry.
struct LEVELED_OBJECT {
    LEVELED_OBJECT() throw() : pForm(nullptr), pItemExtra(nullptr), sCount(1), sLevel(1), cChanceNone(0) {}
    ~LEVELED_OBJECT();

    static void* operator new[](size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    TESForm* pForm;
    ContainerItemExtra* pItemExtra;
    unsigned short sCount;
    unsigned short sLevel;
    unsigned char cChanceNone;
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
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS) {
        etMemContextS = context;
    }

    ~AutoMemContext() {
        etMemContextS = previousContext;
    }

private:
    unsigned int previousContext;
};

// src: PC_PDB_2019 0x14015cc40
void TESLeveledList::CopyComponent(BaseFormComponent* apCopyFC) {
    AutoMemContext memoryContext(LeveledListContext);

    TESLeveledList* pcopy = dynamic_cast<TESLeveledList*>(apCopyFC);
    if (pcopy) {
        FreeLeveledList();
        if ((ucBaseListCount = pcopy->ucBaseListCount) != 0) {
            LEVELED_OBJECT* entries = new LEVELED_OBJECT[ucBaseListCount];
            pLeveledListA = entries;
            const LEVELED_OBJECT* sourceEntries = pcopy->pLeveledListA;
            for (unsigned char uc = 0; uc < ucBaseListCount; ++uc) {
                LEVELED_OBJECT& entry = entries[uc];
                const LEVELED_OBJECT& sourceEntry = sourceEntries[uc];
                entry.pForm = sourceEntry.pForm;
                entry.sCount = sourceEntry.sCount;
                entry.sLevel = sourceEntry.sLevel;
                entry.cChanceNone = sourceEntry.cChanceNone;
                entry.pItemExtra = sourceEntry.pItemExtra;
                if (sourceEntry.pItemExtra && !sourceEntry.pItemExtra->IsDefault()) {
                    entry.pItemExtra = new ContainerItemExtra;
                    entry.pItemExtra->Copy(sourceEntry.pItemExtra);
                } else {
                    entry.pItemExtra = nullptr;
                }
            }
        }

        pChanceGlobal = pcopy->pChanceGlobal;
        cChanceNone = pcopy->GetChanceNone();
        if (pcopy->cLLFlags & CalcFromAllLevels) {
            cLLFlags |= CalcFromAllLevels;
        } else {
            cLLFlags &= ~CalcFromAllLevels;
        }
        if (pcopy->GetCalcForEachItemInCount()) {
            cLLFlags |= CalcForEachItemInCount;
        } else {
            cLLFlags &= ~CalcForEachItemInCount;
        }
        if (pcopy->cLLFlags & UseAll) {
            cLLFlags |= UseAll;
        } else {
            cLLFlags &= ~UseAll;
        }
        SetSpecialGlobal(pcopy->GetSpecialGlobal());
        cMaxUseAllCount = pcopy->cMaxUseAllCount;
    }
}
}   // namespace ns_TESLeveledList_CopyComponent

// @f4 0x14015ced0  shared/formcomponents/TESLeveledList.cpp:1038
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESLeveledList_InitComponent {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSLoadFormBuffer;
class BGSPreviewTransform;
class BGSSaveFormBuffer;
class BGSSoundTagComponent;
struct FORM;
struct FORM_GROUP;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;
namespace BGSMod { namespace Template {
    class Items;
}}
template<class T0, class T1> struct BSTDefaultScatterTable;
template<class T0, class T1, template<class, class> class T2> class BSTHashMap;

class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* apFile);
    virtual bool LoadPartial(TESFile* apFile);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(
        bool abCreateEditorID,
        BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool CheckSaveGame(BGSSaveFormBuffer* apBuffer) const;
    virtual void FormSlot16();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void Revert(BGSLoadFormBuffer* apBuffer);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData* apInstanceData) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile* apFile);
    virtual void SavePreviewTransform(CHUNK_ID aChunkID);
    virtual void LoadPreviewTransform(TESFile* apFile);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual const TESObjectREFR* IsReference() const;
    virtual TESObjectREFR* IsReference();
    virtual unsigned int GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& aSubTag) const;
    virtual void Copy(TESForm* apCopy);
    virtual bool BelongsInGroup(FORM* apForm, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(uint32_t& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char aFormAlignment[5];
};

class TESGlobal : public TESForm
{
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class AllocatorT = BSTArrayHeapAllocator>
class BSTArray : public AllocatorT, public BSTArrayBase
{
public:
    BSTArray() {}

    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }

    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<AllocatorT> functor(this);
        return BSTArrayBase::AddUninitialized(functor, this->capacity, sizeof(T));
    }

    uint32_t Add(const T& arVal)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFFu)
        {
            T* pElem = static_cast<T*>(this->data) + uiIndex;
            if (pElem)
            {
                new (pElem) T(arVal);
            }
        }
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t i;
        float f;
    };

    void InitItem(
        BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>*& arpPairs,
        TESForm* apOwner);
}

class ContainerItemExtra
{
public:
    void InitItem(TESForm* apOwner);
};

struct LEVELED_OBJECT
{
    TESForm* pForm;
    ContainerItemExtra* pItemExtra;
    uint16_t sCount;
    uint16_t sLevel;
    int8_t cChanceNone;
    uint8_t aObjectAlignment[3];
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& aruiCRC, uint64_t auiVal, uint32_t auiSeed);
}

class TESLeveledList;

struct SpecialGlobalMap
{
    struct Entry
    {
        const TESLeveledList* pKey;
        TESGlobal* pValue;
        Entry* pNext;
    };

    Entry* FindEntry(const TESLeveledList* apKey) const
    {
        uint32_t uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<uint64_t>(apKey), 0);
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                Entry* pSentinel = this->pSentinel;
                Entry* pFound = 0;
                do
                {
                    if (pEntry->pKey == apKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
                return pFound;
            }
        }
        return 0;
    }

    uint8_t aTableHeader[0x0c];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t uiAllocatorField;
    Entry* pEntries;
};

extern SpecialGlobalMap AllSpecialChanceGlobalsMap;

class TESLeveledList : public BaseFormComponent
{
public:
    virtual void InitComponent(TESForm* apOwner);

    void RemoveArrayIndices(const BSScrapArray<uint8_t>& arIndices);
    void SetSpecialGlobal(TESGlobal* apGlobal);

    TESGlobal* GetSpecialGlobalInline() const
    {
        TESGlobal* pGlobal = 0;
        SpecialGlobalMap::Entry* pEntry = AllSpecialChanceGlobalsMap.FindEntry(this);
        if (pEntry)
        {
            pGlobal = pEntry->pValue;
        }
        return pGlobal;
    }

    TESGlobal* pChanceGlobal;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pKeywordChanceA;
    LEVELED_OBJECT* pLeveledListA;
    LEVELED_OBJECT** pScriptAddedListA;
    uint8_t ucScriptListCount;
    uint8_t ucBaseListCount;
    uint8_t cChanceNone;
    uint8_t cLLFlags;
    uint8_t cMaxUseAllCount;
};

struct ScopedLeveledListMemContext
{
    uint32_t uiPrevContext;

    explicit ScopedLeveledListMemContext(uint32_t auiContext)
        : uiPrevContext(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~ScopedLeveledListMemContext()
    {
        etMemContextS = uiPrevContext;
    }
};

static const uint32_t kMemContext_LeveledList = 0x62;

// src: PC_PDB_2019 0x14015ced0
void TESLeveledList::InitComponent(TESForm* apOwner)
{
    ScopedLeveledListMemContext kMemContext(kMemContext_LeveledList);

    BGSTypedFormValuePair::InitItem(pKeywordChanceA, apOwner);

    LEVELED_OBJECT* pList = pLeveledListA;
    TESFile* pFile = apOwner ? apOwner->GetFile(-1) : 0;

    if (pList)
    {
        BSScrapArray<uint8_t> indicesToRemove;
        for (uint8_t i = 0; i < ucBaseListCount; ++i)
        {
            uint32_t uitemp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pList[i].pForm));
            TESForm::AddCompileIndex(uitemp, pFile);
            pList[i].pForm = TESForm::GetFormByNumericID(uitemp);
            if (!pList[i].pForm)
            {
                indicesToRemove.Add(i);
                if (apOwner)
                {
                    apOwner->GetFormEditorIDLength();
                }
            }
            else if (pList[i].pItemExtra)
            {
                pList[i].pItemExtra->InitItem(apOwner);
            }
        }
        RemoveArrayIndices(indicesToRemove);
    }

    if (pChanceGlobal)
    {
        uint32_t tempint = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pChanceGlobal));
        if (tempint && apOwner)
        {
            TESForm::AddCompileIndex(tempint, apOwner->GetFile(-1));
            pChanceGlobal = dynamic_cast<TESGlobal*>(TESForm::GetFormByNumericID(tempint));
            if (!pChanceGlobal)
            {
                apOwner->GetFormEditorIDLength();
            }
        }
    }

    TESGlobal* pglob = GetSpecialGlobalInline();
    if (pglob)
    {
        uint32_t uitempint = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pglob));
        if (uitempint && apOwner)
        {
            TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
            pglob = dynamic_cast<TESGlobal*>(TESForm::GetFormByNumericID(uitempint));
            if (!pglob)
            {
                apOwner->GetFormEditorIDLength();
            }
        }
        SetSpecialGlobal(pglob);
    }
}
}   // namespace ns_TESLeveledList_InitComponent
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14015d1e0  shared/formcomponents/TESLeveledList.cpp:222
namespace ns_TESLeveledList_RemoveAllScriptAddedLeveledObjects {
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
extern __declspec(thread) unsigned etMemContextS;
struct MemoryScope {
    unsigned previous;
    MemoryScope() : previous(etMemContextS) { etMemContextS = 0x62; }
    ~MemoryScope() { etMemContextS = previous; }
};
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
    unsigned char ucnewSize = ucBaseListCount - ucScriptListCount;
    LEVELED_OBJECT *replacement = 0;
    if (ucnewSize != ucBaseListCount) {
        if (ucnewSize) {
            replacement = new LEVELED_OBJECT[ucnewSize];
            LEVELED_OBJECT *dest = replacement;
            for (unsigned char uc = 0; uc < ucBaseListCount; ++uc) {
                bool bfound = false;
                LEVELED_OBJECT *obj = &pLeveledListA[uc];
                for (unsigned uj = 0; uj < ucScriptListCount && !bfound; ++uj)
                    bfound = obj == pScriptAddedListA[uj];
                if (!bfound) {
                    LEVELED_OBJECT &slot = *dest++;
                    slot.pForm = obj->pForm;
                    slot.sCount = obj->sCount;
                    slot.sLevel = obj->sLevel;
                    slot.cChanceNone = obj->cChanceNone;
                    slot.pItemExtra = obj->pItemExtra;
                    obj->pItemExtra = 0;
                }
            }
        }
        if (pLeveledListA)
            LEVELED_OBJECT_vector_deleting_dtor(pLeveledListA, 3);
        pLeveledListA = replacement;
        ucBaseListCount = ucnewSize;
    }
    ucScriptListCount = 0;
    LEVELED_OBJECT **scriptEntries = pScriptAddedListA;
    MemoryManager_Deallocate(GetMemoryManager(), scriptEntries, false);
    pScriptAddedListA = 0;
}
}   // namespace ns_TESLeveledList_RemoveAllScriptAddedLeveledObjects

// @f4 0x14015d3d0  shared/formcomponents/TESLeveledList.cpp:269
namespace ns_TESLeveledList_AddScriptAddedLeveledObject {
extern __declspec(thread) uint32_t etMemContextS;

struct AutoMemoryContext {
    uint32_t uiSavedContext;
    AutoMemoryContext(uint32_t auiContext) {
        uiSavedContext = etMemContextS;
        etMemContextS = auiContext;
    }
    ~AutoMemoryContext() {
        etMemContextS = uiSavedContext;
    }
};

struct LEVELED_OBJECT;
struct ContainerItemExtra;



class TESLeveledList : public BaseFormComponent {
public:
    LEVELED_OBJECT* InsertLeveledEntry(uint16_t asLevel, uint16_t asCount, int8_t acChanceNone, TESForm* apForm, ContainerItemExtra* apExtra);
    void AppendPointerToScriptAddedList(LEVELED_OBJECT* apEntry);
    void AddScriptAddedLeveledObject(TESForm* apOwner, unsigned short asLevel, unsigned short asCount, TESForm* apForm);
};

// src: PC_PDB_2019 0x14015d3d0
void TESLeveledList::AddScriptAddedLeveledObject(TESForm* apOwner, unsigned short asLevel, unsigned short asCount, TESForm* apForm) {
    AutoMemoryContext guard(0x62);
    LEVELED_OBJECT* plev = InsertLeveledEntry(asLevel, asCount, 0, apForm, nullptr);
    if (plev) {
        AppendPointerToScriptAddedList(plev);
        apOwner->AddChange(0x80000000);
    }
}
}   // namespace ns_TESLeveledList_AddScriptAddedLeveledObject

// @f4 0x14015d6d0  shared/formcomponents/TESLeveledList.cpp:482
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESLeveledList_CalculateCurrentForm {
// src: PC_PDB_2019 (TESLeveledList, INSTANCE_FILTER, LEVELED_OBJECT, TESGlobal, TESLevItem, TESLevCharacter, TESLevSpell layouts & signatures)
// src: fnv_decomp src/fallout_shared/tesleveledlist.cpp (TESLeveledList::CalculateCurrentForm structural reference)

#define BSTARRAY_SPECIAL_MEMBERS

struct INSTANCE_FILTER;


extern Actor* pPlayer_2; // PlayerCharacter singleton

namespace BSRandom {
unsigned int UnsignedInt(unsigned int auiMax);                       // 0x141b12c80
unsigned int UnsignedInt(unsigned int auiMin, unsigned int auiMax);  // 0x141b12d20
} // namespace BSRandom

// src: PC_PDB_2019 (TESGlobal, size 0x38)
class TESGlobal : public TESForm {
public:
    char cFormEditorID[0x10]; // BSStringT<char,-1,DynamicMemoryManagementPol> (+0x20)
    float fValue;             // +0x30
};

// src: PC_PDB_2019 (TESBoundObject, size 0x68)
class TESBoundObject : public TESForm {
public:
    unsigned char boundData[0x48]; // +0x20..0x68
};

// src: PC_PDB_2019
template <class T0, class T1>
struct BSTTuple {
    T0 first;
    T1 second;
};

// src: PC_PDB_2019
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(const BSTArray& aCopy);

    ~BSTArray() {
        if (this->QBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
    }

    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& arDestArray) const;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray(const BSScrapArray& aCopy) : BSTArray<T, BSScrapArrayAllocator>(aCopy) {}
};

// src: PC_PDB_2019 (INSTANCE_FILTER, size 0x28)
struct INSTANCE_FILTER {
    unsigned int uiLevelOverride;                                      // +0x00
    unsigned char cTierStartLevel;                                     // +0x04
    unsigned char cAltLevelsPerTier;                                   // +0x05
    bool bEpic;                                                        // +0x06
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA; // +0x08

    const INSTANCE_FILTER& operator=(const INSTANCE_FILTER& arSource) {
        uiLevelOverride = arSource.uiLevelOverride;
        cTierStartLevel = arSource.cTierStartLevel;
        cAltLevelsPerTier = arSource.cAltLevelsPerTier;
        arSource.KeywordChanceA.CopyTo(KeywordChanceA);
        bEpic = arSource.bEpic;
        return *this;
    }
};


enum LeveledListAllBelowForce {
    LL_ALL_BELOW_DEFAULT = 0,
    LL_ALL_BELOW_FORCE = 1,
    LL_ALL_BELOW_SHIFT_UP = 2
};

struct KeywordChanceFunctor {
    INSTANCE_FILTER* arFilter;
};

// BGSTypedFormValuePair::ForEachPair<lambda> (0x14015e4d0)
void BGSTypedFormValuePair_ForEachPair_lambda_41c785e8(const KeywordChanceFunctor& arFunc, const void* apPairs);

namespace {
void RunEpicAdjustment(unsigned short aPlayerLevel, int& arTargetLevel, INSTANCE_FILTER& arOutInstanceFilter);
}

class TESLevItem;
class TESLevCharacter;
class TESLevSpell;

// src: PC_PDB_2019 (TESLeveledList, size 0x30)
class TESLeveledList : public BaseFormComponent {
public:
    virtual unsigned char GetChanceNone();                                   // slot 7 (+0x38)
    virtual bool GetMultCalc();                                              // slot 8 (+0x40)
    virtual int GetMaxLevelDifference();                                     // slot 9 (+0x48)
    virtual const char* GetOverrideName();                                   // slot 10 (+0x50)
    virtual bool GetCanContainFormsOfType(ENUM_FORM_ID aeType) const = 0;    // slot 11 (+0x58)

    TESGlobal* pChanceGlobal;          // +0x08
    void* pKeywordChanceA;             // +0x10
    LEVELED_OBJECT* pLeveledListA;     // +0x18
    LEVELED_OBJECT** pScriptAddedListA;// +0x20
    unsigned char ucScriptListCount;   // +0x28
    unsigned char ucBaseListCount;     // +0x29
    unsigned char cChanceNone;         // +0x2a
    unsigned char cLLFlags;            // +0x2b
    unsigned char cMaxUseAllCount;     // +0x2c

    TESGlobal* GetSpecialGlobal() const;

    bool GetCalcAllBelow() const {
        return (cLLFlags & 1) != 0;
    }

    unsigned int QMaxListIndex() const {
        return 0xff;
    }

    void AddKeywordChancesToInstanceFilter(INSTANCE_FILTER& arFilter) const {
        KeywordChanceFunctor func;
        func.arFilter = &arFilter;
        BGSTypedFormValuePair_ForEachPair_lambda_41c785e8(func, pKeywordChanceA);
    }

    static TESLeveledList* GetFormAsLeveledList(TESForm* apForm);

protected:
    void CalculateCurrentForm(
        unsigned short asLevel,
        TESForm*& apOutForm,
        unsigned short& asOutCount,
        ContainerItemExtra*& apOutExtra,
        INSTANCE_FILTER& arOutInstanceFilter,
        bool abRecurse,
        LeveledListAllBelowForce aeAllBelowForce,
        bool abEpicLoot,
        bool abClampToPlayer);
};

// src: PC_PDB_2019 (TESLevItem, TESLevCharacter, TESLevSpell: TESLeveledList at +0x68)
class TESLevItem : public TESBoundObject, public TESLeveledList {};
class TESLevCharacter : public TESBoundObject, public TESLeveledList {};
class TESLevSpell : public TESBoundObject, public TESLeveledList {};

inline TESLeveledList* TESLeveledList::GetFormAsLeveledList(TESForm* apForm) {
    if (apForm) {
        int iFormType = apForm->cFormType;
        if (iFormType == 0x2e) {
            return static_cast<TESLevItem*>(apForm);
        } else if (iFormType == 0x38) {
            return static_cast<TESLevCharacter*>(apForm);
        } else if (iFormType == 0x55) {
            return static_cast<TESLevSpell*>(apForm);
        }
    }
    return 0;
}

void TESLeveledList::CalculateCurrentForm(
    unsigned short asLevel,
    TESForm*& apOutForm,
    unsigned short& asOutCount,
    ContainerItemExtra*& apOutExtra,
    INSTANCE_FILTER& arOutInstanceFilter,
    bool abRecurse,
    LeveledListAllBelowForce aeAllBelowForce,
    bool abEpicLoot,
    bool abClampToPlayer)
{
    apOutForm = 0;
    asOutCount = 0;
    apOutExtra = 0;

    unsigned char chancenone = GetChanceNone();
    if (chancenone > 0) {
        int iRoll = BSRandom::UnsignedInt(0, 100);
        if (iRoll < chancenone) {
            return;
        }
    }

    int iMaxLevel = asLevel;
    {
        int itargetlevel = iMaxLevel;
        unsigned int uiEpicRoll = BSRandom::UnsignedInt(100);
        unsigned short usplayerLevel = pPlayer_2->GetLevel();

        if (!abEpicLoot) {
            TESGlobal* pSpecial = GetSpecialGlobal();
            if (pSpecial && uiEpicRoll < static_cast<unsigned int>(pSpecial->fValue)) {
                RunEpicAdjustment(usplayerLevel, itargetlevel, arOutInstanceFilter);
                abEpicLoot = true;
                arOutInstanceFilter.bEpic = abEpicLoot;
                iMaxLevel = itargetlevel;
            }
        }

        if (abClampToPlayer && !abEpicLoot) {
            if (usplayerLevel < iMaxLevel) {
                iMaxLevel = usplayerLevel;
            }
        }
    }

    int iminlevel = iMaxLevel;
    if ((GetCalcAllBelow() && aeAllBelowForce == LL_ALL_BELOW_DEFAULT) || aeAllBelowForce == LL_ALL_BELOW_FORCE) {
        int iMaxDiff = GetMaxLevelDifference();
        if (iMaxDiff) {
            iminlevel = asLevel - iMaxDiff;
        } else {
            iminlevel = -1;
        }
    }

    bool bShiftUp = (aeAllBelowForce == LL_ALL_BELOW_SHIFT_UP);
    unsigned int uiFirstIndex = static_cast<unsigned int>(-1);
    bool bDone = false;
    int iLastLevel = 0;
    bool bFoundRange = false;
    unsigned char ucvalidcount = 1;

    LEVELED_OBJECT* pList = pLeveledListA;
    if (pList) {
        for (unsigned char uc = 0; uc < ucBaseListCount && !bDone; ++uc) {
            int iEntryLevel = pList[uc].sLevel;
            if (iEntryLevel > iMaxLevel) {
                if (bShiftUp) {
                    if (iminlevel == iMaxLevel) {
                        ucvalidcount = 1;
                        iLastLevel = 0;
                        uiFirstIndex = static_cast<unsigned int>(-1);
                        iminlevel = iEntryLevel;
                    }
                    iMaxLevel = iEntryLevel;
                    bShiftUp = false;
                } else {
                    bDone = true;
                }
            }
            if (!bDone) {
                if (iEntryLevel > iLastLevel && (iLastLevel == 0 || !bFoundRange)) {
                    if (iEntryLevel >= iminlevel) {
                        bFoundRange = true;
                    }
                    ucvalidcount = 1;
                    uiFirstIndex = uc;
                    iLastLevel = iEntryLevel;
                } else {
                    ++ucvalidcount;
                }
            }
        }
    }

    INSTANCE_FILTER outInstanceFilter(arOutInstanceFilter);
    if (uiFirstIndex <= QMaxListIndex()) {
        unsigned int uiitem = uiFirstIndex + BSRandom::UnsignedInt(0, ucvalidcount);
        if (pList[uiitem].cChanceNone) {
            if (BSRandom::UnsignedInt(0, 100) <= pList[uiitem].cChanceNone) {
                return;
            }
        }

        TESForm* pForm = pList[uiitem].pForm;
        unsigned short usCount = pList[uiitem].sCount;
        AddKeywordChancesToInstanceFilter(outInstanceFilter);
        outInstanceFilter.uiLevelOverride = iMaxLevel;
        ContainerItemExtra* pExtra = pList[uiitem].pItemExtra;

        TESLeveledList* pSubList = GetFormAsLeveledList(pList[uiitem].pForm);
        if (pSubList && abRecurse) {
            TESForm* psubform = 0;
            unsigned short ussubcount = 0;
            ContainerItemExtra* psubextra = 0;
            pSubList->CalculateCurrentForm(
                static_cast<unsigned short>(iMaxLevel),
                psubform,
                ussubcount,
                psubextra,
                outInstanceFilter,
                abRecurse,
                aeAllBelowForce,
                abEpicLoot,
                abClampToPlayer);
            pForm = psubform;
            usCount *= ussubcount;
            if (psubextra) {
                pExtra = psubextra;
            }
        }

        apOutForm = pForm;
        asOutCount = usCount;
        apOutExtra = pExtra;
        arOutInstanceFilter = outInstanceFilter;
    }
}
}   // namespace ns_TESLeveledList_CalculateCurrentForm
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1429ac360  shared/formcomponents/TESLeveledList.cpp:41
namespace ns_init_fSpecialLootMaxPCLevelBase {
// src: PC_PDB_2019 0x1429ac360: fSpecialLootMaxPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac360 and its atexit
// destructor 0x142b57e80.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelBase("fEpicLootMaxPCLevelBase", 0.0f);
}   // namespace ns_init_fSpecialLootMaxPCLevelBase

// @f4 0x1429ac3d0  shared/formcomponents/TESLeveledList.cpp:42
// src: PC_PDB_2019 0x1429ac3d0: fSpecialLootMaxPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac3d0 and its atexit
// destructor 0x142b57ec0.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelMult("fEpicLootMaxPCLevelMult", 1.0f);

// @f4 0x1429ac440  shared/formcomponents/TESLeveledList.cpp:43
namespace ns_init_fSpecialLootMaxZoneLevelBase {
// src: PC_PDB_2019 0x1429ac440: fSpecialLootMaxZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac440 and its atexit
// destructor 0x142b57f00.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelBase("fEpicLootMaxZoneLevelBase", 0.0f);
}   // namespace ns_init_fSpecialLootMaxZoneLevelBase

// @f4 0x1429ac4b0  shared/formcomponents/TESLeveledList.cpp:44
// src: PC_PDB_2019 0x1429ac4b0: fSpecialLootMaxZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac4b0 and its atexit
// destructor 0x142b57f40.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelMult("fEpicLootMaxZoneLevelMult", 1.5f);

// @f4 0x1429ac520  shared/formcomponents/TESLeveledList.cpp:37
namespace ns_init_fSpecialLootMinPCLevelBase {
// src: PC_PDB_2019 0x1429ac520: fSpecialLootMinPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac520 and its atexit
// destructor 0x142b57f80.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelBase("fEpicLootMinPCLevelBase", 0.0f);
}   // namespace ns_init_fSpecialLootMinPCLevelBase

// @f4 0x1429ac590  shared/formcomponents/TESLeveledList.cpp:38
// src: PC_PDB_2019 0x1429ac590: fSpecialLootMinPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac590 and its atexit
// destructor 0x142b57fc0.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelMult("fEpicLootMinPCLevelMult", 0.5f);

// @f4 0x1429ac600  shared/formcomponents/TESLeveledList.cpp:39
namespace ns_init_fSpecialLootMinZoneLevelBase {
// src: PC_PDB_2019 0x1429ac600: fSpecialLootMinZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac600 and its atexit
// destructor 0x142b58000.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelBase("fEpicLootMinZoneLevelBase", 0.0f);
}   // namespace ns_init_fSpecialLootMinZoneLevelBase

// @f4 0x1429ac670  shared/formcomponents/TESLeveledList.cpp:40
// src: PC_PDB_2019 0x1429ac670: fSpecialLootMinZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac670 and its atexit
// destructor 0x142b58040.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelMult("fEpicLootMinZoneLevelMult", 0.5f);

// @f4 0x1429ac6e0  shared/formcomponents/TESLeveledList.cpp:45
namespace ns_init_fSpecialLootWeighting {
// src: PC_PDB_2019 0x1429ac6e0: fSpecialLootWeighting. One definition, two functions: its dynamic initializer 0x1429ac6e0 and its atexit
// destructor 0x142b58080.
SettingT<GameSettingCollection> fSpecialLootWeighting("fEpicLootWeighting", 4.0f);
}   // namespace ns_init_fSpecialLootWeighting

// @f4 0x1429ac750  shared/formcomponents/TESLeveledList.cpp:47
// src: PC_PDB_2019 0x1429ac750: iDefaultLLKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac750 and its atexit
// destructor 0x142b580c0.
SettingT<GameSettingCollection> iDefaultLLKeywordChance("iDefaultLLKeywordChance", 50);

// @f4 0x1429ac7b0  shared/formcomponents/TESLeveledList.cpp:46
namespace ns_init_iSpecialLootEpicKeywordChance {
// src: PC_PDB_2019 0x1429ac7b0: iSpecialLootEpicKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac7b0 and its atexit
// destructor 0x142b58100.
SettingT<GameSettingCollection> iSpecialLootEpicKeywordChance("iEpicLootEpicKeywordChance", 20);
}   // namespace ns_init_iSpecialLootEpicKeywordChance

// @f4 0x142b57e80
// src: PC_PDB_2019 0x1429ac360: fSpecialLootMaxPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac360 and its atexit
// destructor 0x142b57e80.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelBase("fEpicLootMaxPCLevelBase", 0.0f);

// @f4 0x142b57ec0
namespace ns_atexit_fSpecialLootMaxPCLevelMult {
// src: PC_PDB_2019 0x1429ac3d0: fSpecialLootMaxPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac3d0 and its atexit
// destructor 0x142b57ec0.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelMult("fEpicLootMaxPCLevelMult", 1.0f);
}   // namespace ns_atexit_fSpecialLootMaxPCLevelMult

// @f4 0x142b57f00
// src: PC_PDB_2019 0x1429ac440: fSpecialLootMaxZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac440 and its atexit
// destructor 0x142b57f00.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelBase("fEpicLootMaxZoneLevelBase", 0.0f);

// @f4 0x142b57f40
namespace ns_atexit_fSpecialLootMaxZoneLevelMult {
// src: PC_PDB_2019 0x1429ac4b0: fSpecialLootMaxZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac4b0 and its atexit
// destructor 0x142b57f40.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelMult("fEpicLootMaxZoneLevelMult", 1.5f);
}   // namespace ns_atexit_fSpecialLootMaxZoneLevelMult

// @f4 0x142b57f80
// src: PC_PDB_2019 0x1429ac520: fSpecialLootMinPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac520 and its atexit
// destructor 0x142b57f80.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelBase("fEpicLootMinPCLevelBase", 0.0f);

// @f4 0x142b57fc0
namespace ns_atexit_fSpecialLootMinPCLevelMult {
// src: PC_PDB_2019 0x1429ac590: fSpecialLootMinPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac590 and its atexit
// destructor 0x142b57fc0.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelMult("fEpicLootMinPCLevelMult", 0.5f);
}   // namespace ns_atexit_fSpecialLootMinPCLevelMult

// @f4 0x142b58000
// src: PC_PDB_2019 0x1429ac600: fSpecialLootMinZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac600 and its atexit
// destructor 0x142b58000.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelBase("fEpicLootMinZoneLevelBase", 0.0f);

// @f4 0x142b58040
namespace ns_atexit_fSpecialLootMinZoneLevelMult {
// src: PC_PDB_2019 0x1429ac670: fSpecialLootMinZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac670 and its atexit
// destructor 0x142b58040.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelMult("fEpicLootMinZoneLevelMult", 0.5f);
}   // namespace ns_atexit_fSpecialLootMinZoneLevelMult

// @f4 0x142b58080
// src: PC_PDB_2019 0x1429ac6e0: fSpecialLootWeighting. One definition, two functions: its dynamic initializer 0x1429ac6e0 and its atexit
// destructor 0x142b58080.
SettingT<GameSettingCollection> fSpecialLootWeighting("fEpicLootWeighting", 4.0f);

// @f4 0x142b580c0
namespace ns_atexit_iDefaultLLKeywordChance {
// src: PC_PDB_2019 0x1429ac750: iDefaultLLKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac750 and its atexit
// destructor 0x142b580c0.
SettingT<GameSettingCollection> iDefaultLLKeywordChance("iDefaultLLKeywordChance", 50);
}   // namespace ns_atexit_iDefaultLLKeywordChance

// @f4 0x142b58100
// src: PC_PDB_2019 0x1429ac7b0: iSpecialLootEpicKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac7b0 and its atexit
// destructor 0x142b58100.
SettingT<GameSettingCollection> iSpecialLootEpicKeywordChance("iEpicLootEpicKeywordChance", 20);
