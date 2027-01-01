// Functions of shared/magic/EffectSettingCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"
#include <new>
#include "shared/ManagedObject.h"
#include "shared/EffectSetting.h"
#include "types/TESFullName.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140072120  shared/magic/EffectSettingCollection.cpp:153
namespace ns_EffectSettingCollection_GetEffectSettings_uint {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, size_t, bool) throw();

struct FullNameComponent;
struct FullNameMethods {
  void (*componentMethods[8])();
  const char *(*getName)(const FullNameComponent *);
};
struct FullNameComponent {
  const FullNameMethods *methods;
  const char *name() const { return methods->getName(this); }
};
struct EffectSetting {
  char recordData[0x20];
  FullNameComponent displayName;
};
template <class T> struct BSSimpleList {
  T m_item;
  BSSimpleList *m_pkNext;
  BSSimpleList(T entry = 0) : m_item(entry), m_pkNext(0) {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
  }
  void addHead(const T &value) {
    if (!value)
      return;
    if (m_item) {
      BSSimpleList *node = new BSSimpleList(m_item);
      node->m_pkNext = m_pkNext;
      m_pkNext = node;
      m_item = value;
    } else {
      m_item = value;
    }
  }
};
typedef BSSimpleList<EffectSetting *> RecordList;
extern RecordList EffectSettingCollection_Instance;
bool EffectSetting_FilterCompare(EffectSetting *, const EffectSetting *, bool, unsigned);

RecordList *EffectSettingCollection_GetEffectSettings(const EffectSetting *apFilter, bool abAnyFlags,
                          unsigned aiFlagsNotSet, bool abSortByEffectName) {
  RecordList *presult = new RecordList;
  for (RecordList *source = &EffectSettingCollection_Instance; source; source = source->m_pkNext) {
    EffectSetting *peffect = source->m_item;
    if (!peffect)
      break;
    if (apFilter && !EffectSetting_FilterCompare(peffect, apFilter, abAnyFlags, aiFlagsNotSet))
      continue;
    if (abSortByEffectName) {
      bool inserted = false;
      RecordList *node = presult;
      RecordList *previous = 0;
      while (node && !inserted) {
        if (!node->m_item) {
          node->m_item = peffect;
          inserted = true;
        } else if (strcmp(peffect->displayName.name(),
                          node->m_item->displayName.name()) <= 0) {
          if (!previous) {
            presult->addHead(peffect);
          } else {
            RecordList *added = new RecordList(peffect);
            previous->m_pkNext = added;
            added->m_pkNext = node;
          }
          inserted = true;
        } else if (!node->m_pkNext) {
          node->m_pkNext = new RecordList(peffect);
          inserted = true;
        }
        previous = node;
        node = node->m_pkNext;
      }
    } else {
      presult->addHead(peffect);
    }
  }
  return presult;
}
}   // namespace ns_EffectSettingCollection_GetEffectSettings_uint

// @f4 0x140072420  shared/magic/EffectSettingCollection.cpp:178
namespace ns_EffectSettingCollection_GetEffectSettings_BSSimpleList {

class EffectSetting : public TESForm, public TESFullName {
};

// The list's members; the shared BSSimpleList holds only its layout so far.
class EffectSettingList : public BSSimpleList<EffectSetting*> {
public:
    EffectSettingList()
    {
        m_item = 0;
        m_pkNext = 0;
    }
    explicit EffectSettingList(EffectSetting* const& item)
    {
        m_item = item;
        m_pkNext = 0;
    }

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    bool IsEmpty() const { return !m_item; }
    EffectSettingList* GetNext() const { return static_cast<EffectSettingList*>(m_pkNext); }

    bool IsInList(EffectSetting* item) const
    {
        const BSSimpleList<EffectSetting*>* node = this;
        while (node) {
            if (node->m_item == item)
                return true;
            node = node->m_pkNext;
        }
        return false;
    }

    __forceinline void AddHead(EffectSetting* item)
    {
        if (m_item) {
            EffectSettingList* node = new EffectSettingList(m_item);
            node->m_pkNext = m_pkNext;
            m_pkNext = node;
            m_item = item;
        } else {
            m_item = item;
        }
    }
};

class EffectSettingCollection : public EffectSettingList {
public:
    static BSSimpleList<EffectSetting*>* GetEffectSettings(BSSimpleList<EffectSetting*> const& aExclusionList, bool abSortByEffectName);
};

extern EffectSettingCollection EffectSettingCollection_Instance;

static __forceinline int CompareNames(EffectSetting& left, EffectSetting& right)
{
    const char* r = right.GetFullName();
    const char* l = left.GetFullName();
    return strcmp(l, r);
}

// src: PC_PDB_2019 0x140072420
BSSimpleList<EffectSetting*>* EffectSettingCollection::GetEffectSettings(BSSimpleList<EffectSetting*> const& aExclusionList, bool abSortByEffectName)
{
    EffectSettingList* presult = new EffectSettingList;

    for (EffectSettingList* pnode = &EffectSettingCollection_Instance; pnode; pnode = pnode->GetNext()) {
        EffectSetting* peffect = pnode->m_item;
        if (!peffect)
            break;

        if (static_cast<const EffectSettingList&>(aExclusionList).IsInList(peffect))
            continue;

        if (abSortByEffectName) {
            bool added = false;
            EffectSettingList* current = presult;
            EffectSettingList* previous = 0;
            for (; current && !added; current = current->GetNext()) {
                if (!current->m_item) {
                    current->m_item = peffect;
                    added = true;
                } else if (CompareNames(*peffect, *current->m_item) <= 0) {
                    if (!previous) {
                        presult->AddHead(peffect);
                    } else {
                        EffectSettingList* inserted = new EffectSettingList(peffect);
                        previous->m_pkNext = inserted;
                        inserted->m_pkNext = current;
                    }
                    added = true;
                } else if (!current->m_pkNext) {
                    current->m_pkNext = new EffectSettingList(peffect);
                    added = true;
                }
                previous = current;
            }
        } else {
            presult->AddHead(peffect);
        }
    }

    return presult;
}
}   // namespace ns_EffectSettingCollection_GetEffectSettings_BSSimpleList

// @f4 0x140072710  shared/magic/EffectSettingCollection.cpp:94
namespace ns_EffectSettingCollection_GetEffectSetting {
struct EffectSetting {
    virtual ~EffectSetting() {}
    // vtable +0x1d0 = slot 58 (0x1d0 / 8 = 58)
    virtual const char* GetFormComponentType(); virtual const char* InitializeDataComponent(); virtual const char* ClearDataComponent(); virtual const char* InitComponent();
    virtual const char* v05(); virtual const char* v06(); virtual const char* InitializeData(); virtual const char* ClearData();
    virtual const char* Load(); virtual const char* LoadPartial(); virtual const char* LoadEdit(); virtual const char* CreateDuplicateForm();
    virtual const char* AddChange(); virtual const char* RemoveChange(); virtual const char* FindInFileFast(); virtual const char* CheckSaveGame();
    virtual const char* SaveGame(); virtual const char* LoadGame(); virtual const char* InitLoadGame(); virtual const char* FinishLoadGame();
    virtual const char* Revert(); virtual const char* InitItemImpl(); virtual const char* GetRevertFile(); virtual const char* GetDescriptionOwnerFile();
    virtual const char* GetSavedFormType(); virtual const char* GetFormDetailedString(); virtual const char* GetKnown(); virtual const char* GetRandomAnim();
    virtual const char* GetPlayable(); virtual const char* IsHeadingMarker(); virtual const char* IsHeadtrackMarker(); virtual const char* GetDangerous();
    virtual const char* QHasCurrents(); virtual const char* GetObstacle(); virtual const char* QIsLODLandObject(); virtual const char* GetOnLocalMap();
    virtual const char* GetMustUpdate(); virtual const char* SetOnLocalMap(); virtual const char* GetIgnoredBySandbox(); virtual const char* SetDelete();
    virtual const char* SetAltered(); virtual const char* SaveObjectBound(); virtual const char* LoadObjectBound(); virtual const char* SavePreviewTransform();
    virtual const char* LoadPreviewTransform(); virtual const char* IsBoundObject(); virtual const char* IsObject(); virtual const char* IsMagicItem();
    virtual const char* IsWater(); virtual const char* v50(); virtual const char* v51(); virtual const char* GetRefCount();
    virtual const char* GetTextForParsedSubTag(); virtual const char* Copy(); virtual const char* BelongsInGroup(); virtual const char* CreateGroupData();
    virtual const char* GetFormEditorIDLength();
    virtual const char* GetFormEditorID();
};

extern "C" {
extern BSSimpleList<EffectSetting*> EffectSettingCollection_Instance;
}

// src: PC_PDB_2019 0x140072710
EffectSetting* LocalFn(const char* apEffectID) {
    BSSimpleList<EffectSetting*>* pnode = &EffectSettingCollection_Instance;
    do {
        EffectSetting* psetting = pnode->m_item;
        if (!psetting) {
            break;
        }
        if (strcmp(psetting->GetFormEditorID(), apEffectID) == 0) {
            return psetting;
        }
        pnode = pnode->m_pkNext;
    } while (pnode);
    return 0;
}
}   // namespace ns_EffectSettingCollection_GetEffectSetting

// @f4 0x1400727a0  shared/magic/EffectSettingCollection.cpp:106
namespace ns_EffectSettingCollection_IsEffectDisabled {
struct NamedStateFlags {
    bool enabled : 1;
};
class EffectSetting {
public:
    bool IsNamedStateEnabled() const
    {
        return reinterpret_cast<const NamedStateFlags*>(reinterpret_cast<const uint8_t*>(this) + 0x73)->enabled;
    }
};
extern EffectSetting* EffectSettingCollection_GetEffectSetting(const char* name);

bool EffectSettingCollection_IsEffectDisabled(const char* apEffectID)
{
    EffectSetting* peffect = EffectSettingCollection_GetEffectSetting(apEffectID);
    if (peffect)
        return peffect->IsNamedStateEnabled();
    return false;
}
}   // namespace ns_EffectSettingCollection_IsEffectDisabled

// @f4 0x1400727d0  shared/magic/EffectSettingCollection.cpp:115
namespace ns_EffectSettingCollection_DisableEffect {
class EffectSetting;
extern EffectSetting* EffectSettingCollection_GetEffectSetting(const char* name);

void EffectSettingCollection_DisableEffect(const char* apEffectID)
{
    EffectSetting* peffect = EffectSettingCollection_GetEffectSetting(apEffectID);
    if (peffect)
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(peffect) + 0x70) |= 0x1000000;
}
}   // namespace ns_EffectSettingCollection_DisableEffect

// @f4 0x1400727f0  shared/magic/EffectSettingCollection.cpp:125
class EffectSetting;
extern EffectSetting* EffectSettingCollection_GetEffectSetting(const char* name);

void EffectSettingCollection_EnableEffect(const char* name)
{
    EffectSetting* peffect = EffectSettingCollection_GetEffectSetting(name);
    if (peffect)
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(peffect) + 0x70) &= ~0x1000000u;
}

// @f4 0x140072810  shared/magic/EffectSettingCollection.cpp:198
// src: PDB 1.10.155 name EffectSettingCollection::SortByName.
inline const char *QueryComparableText(const void *owner) {
  const void *component = static_cast<const uint8_t *>(owner) + 0x20;
  typedef const char *(*Query)(const void *);
  return reinterpret_cast<Query>(
      (*static_cast<void *const *const *>(component))[8])(component);
}

// src: reasoned comparison of the text supplied by two embedded interfaces.
int EffectSettingCollection_SortByName(const void *first, const void *second) {
  const char *right = QueryComparableText(second);
  const char *left = QueryComparableText(first);
  return strcmp(left, right);
}

// @f4 0x140072880  shared/magic/EffectSettingCollection.cpp:70
namespace ns_EffectSettingCollection_ClearData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

class EffectSetting
{
public:
    virtual ~EffectSetting();
};

void BSSimpleList_EffectSetting_RemoveAll(BSSimpleList<EffectSetting*>* list, void (*fn)(EffectSetting*, void*), void* context);

// src: PC_PDB_2019 0x140072880
class EffectSettingCollection : public BSSimpleList<EffectSetting*>
{
public:
    void ClearData();
};

void EffectSettingCollection::ClearData()
{
    for (BSSimpleList<EffectSetting*>* it = this; it && it->m_item; it = it->m_pkNext)
    {
        delete it->m_item;
    }
    while (m_pkNext)
    {
        BSSimpleList<EffectSetting*>* next = m_pkNext->m_pkNext;
        m_pkNext->m_pkNext = 0;
        BSSimpleList<EffectSetting*>* node = m_pkNext;
        if (node)
        {
            BSSimpleList_EffectSetting_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(node, false);
        }
        m_pkNext = next;
    }
    m_item = 0;
}
}   // namespace ns_EffectSettingCollection_ClearData

// @f4 0x140072950  shared/magic/EffectSettingCollection.cpp:303
namespace ns_EffectSettingCollection_AddEffect {
extern char MemoryManager_Instance_cbuffer[];         // MemoryManager singleton storage
extern unsigned MemoryManager_Instance_uiinitFence;       // MemoryManager init state
class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* apInstance, unsigned* apState);
};

class EffectSettingCollection : public BSSimpleList<EffectSetting*> {
public:
    static void AddEffect(EffectSetting* apSetting);
};
extern EffectSetting* EffectSettingCollection_Instance;                      // global effect list head item
extern BSSimpleList<EffectSetting*>* EffectSettingCollection_Instance_m_pkNext;      // global effect list head next

// src: PC_PDB_2019 0x140072950
void EffectSettingCollection::AddEffect(EffectSetting* apSetting) {
    if (!apSetting)
        return;
    if (EffectSettingCollection_Instance) {
        BSSimpleList<EffectSetting*>* pNode = static_cast<BSSimpleList<EffectSetting*>*>(MemoryManager::GetSingleton().Allocate(sizeof(BSSimpleList<EffectSetting*>), 0, false));
        if (pNode) {
            pNode->m_item = EffectSettingCollection_Instance;
            pNode->m_pkNext = 0;
        } else {
            pNode = 0;
        }
        pNode->m_pkNext = EffectSettingCollection_Instance_m_pkNext;
        EffectSettingCollection_Instance_m_pkNext = pNode;
        EffectSettingCollection_Instance = apSetting;
    } else {
        EffectSettingCollection_Instance = apSetting;
    }
}
}   // namespace ns_EffectSettingCollection_AddEffect

// @f4 0x1400729f0  shared/magic/EffectSettingCollection.cpp:309
namespace ns_EffectSettingCollection_RemoveEffect {
// src: PC_PDB_2019 0x1400729f0
class EffectSetting;extern BSSimpleList<EffectSetting*>EffectSettingCollection_Instance;
extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Heap MemoryManager_Instance_cbuffer;void BSSimpleList_EffectSetting_RemoveAll(BSSimpleList<EffectSetting*>*,bool,bool);
class EffectSettingCollection:public BSSimpleList<EffectSetting*>{public:static void RemoveEffect(EffectSetting*);};
void EffectSettingCollection::RemoveEffect(EffectSetting*apSetting){if(apSetting){BSSimpleList<EffectSetting*>*next=EffectSettingCollection_Instance.m_pkNext;if(next||EffectSettingCollection_Instance.m_item){BSSimpleList<EffectSetting*>*current=&EffectSettingCollection_Instance;BSSimpleList<EffectSetting*>*previous=current;while(current){if(current->m_item==apSetting)break;previous=current;current=current->m_pkNext;}if(current){if(current==&EffectSettingCollection_Instance){if(next){EffectSettingCollection_Instance.m_pkNext=next->m_pkNext;EffectSettingCollection_Instance.m_item=next->m_item;next->m_pkNext=0;BSSimpleList_EffectSetting_RemoveAll(next,false,false);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(next,false);}else EffectSettingCollection_Instance.m_item=0;}else{previous->m_pkNext=current->m_pkNext;current->m_pkNext=0;BSSimpleList_EffectSetting_RemoveAll(current,false,false);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(current,false);}}}
}}
}   // namespace ns_EffectSettingCollection_RemoveEffect

// @f4 0x140072b20  shared/magic/EffectSettingCollection.cpp:81
namespace ns_EffectSettingCollection_ClearKnownEffects {
// A node of a global singly linked list: the element pointer, then the next node.
struct BSSimpleList_EffectSetting_ptr {
    void* m_item;
    BSSimpleList_EffectSetting_ptr* m_pkNext;
};

extern BSSimpleList_EffectSetting_ptr EffectSettingCollection_Instance;

void TESForm_SetKnownFlag(void* item, int32_t mode);

void EffectSettingCollection_ClearKnownEffects(void)
{
    BSSimpleList_EffectSetting_ptr* pnode = &EffectSettingCollection_Instance;
    do {
        if (pnode->m_item == 0) {
            break;
        }
        TESForm_SetKnownFlag(pnode->m_item, 0);
        pnode = pnode->m_pkNext;
    } while (pnode != 0);
}
}   // namespace ns_EffectSettingCollection_ClearKnownEffects

// @f4 0x140072b60  shared/magic/EffectSettingCollection.cpp:207
namespace ns_EffectSettingCollection_Reset {
extern uint8_t EffectSettingCollection_Instance;
void* EffectSettingCollection_ClearData(void*);

void EffectSettingCollection_Reset(void) {
    EffectSettingCollection_ClearData(&EffectSettingCollection_Instance);
}
}   // namespace ns_EffectSettingCollection_Reset

// @f4 0x140072b80  shared/magic/EffectSettingCollection.cpp:214
namespace ns_EffectSettingCollection_InitItems {
class EffectSetting {
public:
    virtual ~EffectSetting();
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void Process() = 0;
};
struct BSSimpleList_EffectSetting_ptr {
    EffectSetting* m_item;
    BSSimpleList_EffectSetting_ptr* m_pkNext;
};
extern BSSimpleList_EffectSetting_ptr EffectSettingCollection_Instance;

// src: reasoned name; visits the registered objects until the end of the list or an empty entry.
void ProcessRegisteredObjects()
{
    BSSimpleList_EffectSetting_ptr* pnode = &EffectSettingCollection_Instance;
    do {
        if (!pnode->m_item)
            break;
        pnode->m_item->Process();
        pnode = pnode->m_pkNext;
    } while (pnode);
}
}   // namespace ns_EffectSettingCollection_InitItems

// @f4 0x140072bc0  shared/magic/EffectSettingCollection.cpp:287
namespace ns_EffectSettingCollection_CreateDefaultEffects {

// src: reasoned name (the form the effect strings describe)
struct EffectSetting;

typedef void (*EffectInitFn)(EffectSetting *self, uint32_t formId, bool flag);
typedef void (*EffectSetEditorIdFn)(EffectSetting *self, const char *editorId);

struct EffectSetting {
    void **vtbl;               // 0x00
    uint8_t unk08[0x68];
    int32_t data_iFlags;             // 0x70
    float data_fBaseCost;             // 0x74
    uint8_t unk78[0x8];
    void *data_pAssociatedSkill;               // 0x80
    void *data_pResistVariable;               // 0x88
    uint8_t unk90[0x3c];
    float data_fSecondaryAVWeight;             // 0xcc
    uint8_t unkD0[0x8];
    void *data_pPrimaryAV;               // 0xd8
    uint8_t unkE0[0x10];
    int64_t unkF0;             // 0xf0
    void *data_pSecondaryAV;               // 0xf8
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern EffectSetting* pUsageMonitorEffectSetting;

void *TESForm_GetFormByNumericID(uint32_t formId);
void MemoryManager_UpdateInitState(void *lock, void *state);
void *EffectSetting_ctor(void *object);
void EffectSetting_SetEffectName(EffectSetting *effect, const char *name);
void EffectSetting_SetEffectArchetype(EffectSetting *effect, int32_t value);
void TESDataHandler_AddFormToDataHandler(void *manager, EffectSetting *effect);

// Builds the "Usage Monitor Effect" form (editor id "UMON", form id 0x14b)
// and publishes it through the global effect pointer.
void EffectSettingCollection_CreateDefaultEffects(void)
{
    if (TESForm_GetFormByNumericID(0x14b) != 0) {
        pUsageMonitorEffectSetting = 0;
        return;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void *storage = MemoryManager_Instance_cbuffer.Allocate(0x1b0, 0, false);
    EffectSetting *effect;
    if (storage != 0)
        effect = (EffectSetting *)EffectSetting_ctor(storage);
    else
        effect = 0;
    reinterpret_cast<TESForm*>(effect)->SetFormID(0x14b, true);
    reinterpret_cast<TESForm*>(effect)->SetFormEditorID("UMON");
    effect->data_iFlags = 2;
    EffectSetting_SetEffectName(effect, "Usage Monitor Effect");
    effect->data_fBaseCost = 0;
    effect->data_pPrimaryAV = 0;
    effect->data_pSecondaryAV = 0;
    effect->data_fSecondaryAVWeight = 0;
    effect->data_pAssociatedSkill = 0;
    effect->data_pResistVariable = 0;
    EffectSetting_SetEffectArchetype(effect, EffectArchetypes::SCRIPT);
    effect->unkF0 = 1;
    TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler, effect);
    pUsageMonitorEffectSetting = effect;
}
}   // namespace ns_EffectSettingCollection_CreateDefaultEffects

// @f4 0x140072ce0  shared/magic/EffectSettingCollection.cpp:32
// src: PDB 1.10.155 name EffectSettingCollection::GetUsageMonitorEffectSetting.
class EffectSetting;
extern EffectSetting* pUsageMonitorEffectSetting;

// description (ours): returns the shared effect-setting reference.
EffectSetting* EffectSettingCollection_GetUsageMonitorEffectSetting()
{
    return pUsageMonitorEffectSetting;
}

// @f4 0x140072cf0  shared/magic/EffectSettingCollection.cpp:58
// src: PDB 1.10.155 name EffectSettingCollection::EffectSettingCollection; description (ours): clears two adjacent eight-byte values.
void* EffectSettingCollection_ctor(void* storage)
{
    return memset(storage, 0, 2 * sizeof(uint64_t));
}

// @f4 0x140072d10  shared/magic/EffectSettingCollection.cpp:64
// src: PDB 1.10.155 name EffectSettingCollection::~EffectSettingCollection.
struct EffectSettingCollection;
extern void EffectSettingCollection_ClearData(EffectSettingCollection* collection);
extern void BSSimpleList_EffectSetting_dtor(EffectSettingCollection* collection);

// description (ours): performs both stages of collection cleanup.
void EffectSettingCollection_dtor(EffectSettingCollection* collection)
{
    EffectSettingCollection_ClearData(collection);
    BSSimpleList_EffectSetting_dtor(collection);
}

// @f4 0x140072eb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_EffectSettingCollection_lambda_902cedc1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool EffectSettingCollection_lambda_902cedc1_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_EffectSettingCollection_lambda_902cedc1_operator_call

// @f4 0x140072f30  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool EffectSettingCollection_lambda_9d2ea231_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140072fc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EffectSettingCollection_lambda_88dd039d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool EffectSettingCollection_lambda_88dd039d_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_EffectSettingCollection_lambda_88dd039d_operator_call

// @f4 0x140072fe0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool EffectSettingCollection_lambda_88dd039d_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140073010  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EffectSettingCollection_lambda_949e8da3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EffectSettingCollection_lambda_949e8da3_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_EffectSettingCollection_lambda_949e8da3_operator_call

// @f4 0x140073060  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EffectSettingCollection_lambda_949e8da3_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140073100  bscore/BSSimpleList.inl:478
namespace ns_BSSimpleList_EffectSetting_Insert {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool alignAligned);

typedef int32_t (*CmpFn)(void* a, void* b);
typedef BSSimpleList<void*>* (*AllocFn)(void* item, void* userData);

extern "C" void BSSimpleList_EffectSetting_AddHead(BSSimpleList<void*>* self, void* const* item, AllocFn alloc, void* userData);

namespace LocalSl {

struct ListNode : BSSimpleList<void*> {
    __forceinline ListNode(void* item) {
        m_item = item;
        m_pkNext = 0;
    }
    __forceinline static void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
};

} // namespace LocalSl

extern "C" void BSSimpleList_EffectSetting_Insert(BSSimpleList<void*>* self, void* const apNewItem, CmpFn apCompareFn, AllocFn apAllocateFn, void* apArg) {
    if (!apNewItem) {
        return;
    }
    void* val = apNewItem;
    bool bdone = false;
    BSSimpleList<void*>* pkPrev = 0;
    BSSimpleList<void*>* pkCur = self;
    while (pkCur && !bdone) {
        if (!pkCur->m_item) {
            pkCur->m_item = val;
            bdone = true;
        } else if (apCompareFn(val, pkCur->m_item) <= 0) {
            if (!pkPrev) {
                BSSimpleList_EffectSetting_AddHead(self, &apNewItem, apAllocateFn, apArg);
            } else {
                BSSimpleList<void*>* n = apAllocateFn ? apAllocateFn(val, apArg) : static_cast<BSSimpleList<void*>*>(new LocalSl::ListNode(val));
                pkPrev->m_pkNext = n;
                n->m_pkNext = pkCur;
            }
            bdone = true;
        } else if (!pkCur->m_pkNext) {
            BSSimpleList<void*>* n = apAllocateFn ? apAllocateFn(val, apArg) : static_cast<BSSimpleList<void*>*>(new LocalSl::ListNode(val));
            pkCur->m_pkNext = n;
            bdone = true;
        }
        pkPrev = pkCur;
        pkCur = pkCur->m_pkNext;
    }
}
}   // namespace ns_BSSimpleList_EffectSetting_Insert

// @f4 0x1400732f0  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_EffectSetting_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct BSSimpleList_EffectSetting_ptr
{
    void* m_item;
    BSSimpleList_EffectSetting_ptr* m_pkNext;
};

typedef void (*NodeDeleter)(BSSimpleList_EffectSetting_ptr* node, void* context);

void BSSimpleList_EffectSetting_RemoveAll(BSSimpleList_EffectSetting_ptr* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_EffectSetting_Remove(BSSimpleList_EffectSetting_ptr* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    BSSimpleList_EffectSetting_ptr* second = list->m_pkNext;
    if (!second && !list->m_item)
        return;
    BSSimpleList_EffectSetting_ptr* prev = list;
    BSSimpleList_EffectSetting_ptr* pkFirst = list;
    do {
        if (pkFirst->m_item == value)
            break;
        prev = pkFirst;
        pkFirst = pkFirst->m_pkNext;
    } while (pkFirst);
    if (!pkFirst)
        return;
    if (pkFirst == list) {
        if (second) {
            list->m_pkNext = second->m_pkNext;
            list->m_item = second->m_item;
            second->m_pkNext = 0;
            if (apDeallocateFn)
                apDeallocateFn(second, apArg);
            else
            {
                BSSimpleList_EffectSetting_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->m_item = 0;
        }
    } else {
        prev->m_pkNext = pkFirst->m_pkNext;
        pkFirst->m_pkNext = 0;
        if (apDeallocateFn)
            apDeallocateFn(pkFirst, apArg);
        else
        {
            BSSimpleList_EffectSetting_RemoveAll(pkFirst, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkFirst, false);
        }
    }
}
}   // namespace ns_BSSimpleList_EffectSetting_Remove

// @f4 0x1429a4150  shared/magic/EffectSettingCollection.cpp:37
namespace ns_init_EffectSettingCollection_Instance {
void atexit_EffectSettingCollection_Instance();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
void init_EffectSettingCollection_Instance()
{
    atexit_atonexit(atexit_EffectSettingCollection_Instance);
}
}   // namespace ns_init_EffectSettingCollection_Instance

// @f4 0x1429a4160  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EffectSettingCollection();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EffectSettingCollection()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EffectSettingCollection);
}

// @f4 0x1429a4170  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EffectSettingCollection {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EffectSettingCollection();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EffectSettingCollection()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EffectSettingCollection);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EffectSettingCollection

// @f4 0x142b530d0
struct GlobalObject;
extern GlobalObject EffectSettingCollection_Instance_address;
void EffectSettingCollection_ClearData(GlobalObject* object);
void EffectSettingCollection_Instance();
int BSSimpleList_EffectSetting_dtor(void (*function)());

// Constructs a global object and schedules its destruction.
void atexit_EffectSettingCollection_Instance()
{
    EffectSettingCollection_ClearData(&EffectSettingCollection_Instance_address);
    BSSimpleList_EffectSetting_dtor(EffectSettingCollection_Instance);
}

// @f4 0x142b530f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EffectSettingCollection {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EffectSettingCollection()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EffectSettingCollection

// @f4 0x142b53100
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EffectSettingCollection()
{
}
