// Functions of shared/regions/TESRegionList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <new>
#include "TESForm.h"
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>

// @f4 0x140292180
namespace ns_TESRegionList_ctor {
// src: PC_PDB_2019 0x140292180
class BSSimpleListBase { public: void* pItem; void* pNext; BSSimpleListBase() : pItem(0), pNext(0) {} };

class Deletable {
public:
    virtual void* Destroy(unsigned int flags);
};

struct RegionSlot { Deletable* a; Deletable* b; };
extern RegionSlot TESRegionList_pCachedData[8];   // src: reasoned
extern int TESRegionList_iOwnLists;             // src: reasoned

class TESRegionList : public BSSimpleListBase {
public:
    bool bOwnsRegionMemory;
    TESRegionList(bool abOwnsRegionMemory);
    virtual ~TESRegionList();
};

TESRegionList::TESRegionList(bool abOwnsRegionMemory)
{
    bOwnsRegionMemory = abOwnsRegionMemory;
    if (abOwnsRegionMemory) {
        if (TESRegionList_iOwnLists == 0) {
            Deletable** s = &TESRegionList_pCachedData[0].b;
            for (long long n = 8; n != 0; --n, s += 2) {
                Deletable* p = s[-1];
                if (p) { s[-1] = 0; p->Destroy(1); }
                Deletable* q = s[0];
                if (q) { s[0] = 0; q->Destroy(1); }
            }
        }
        ++TESRegionList_iOwnLists;
    }
}
}   // namespace ns_TESRegionList_ctor

// @f4 0x1402922d0
namespace ns_TESRegionList_Add {
class TESRegion; // src: PC_PDB_2019

// src: reasoned name for a list node allocated through the engine heap
class AllocatedRegionNode : public BSSimpleList<TESRegion*> {
public:
    inline explicit AllocatedRegionNode(TESRegion* region)
    {
        m_pkNext = nullptr;
        m_item = region;
    }
};

// src: reasoned name for the inline operations on the region list base
class RegionListOperations : public BSSimpleList<TESRegion*> {
protected:
    typedef BSSimpleList<TESRegion*>* (*Allocator)(TESRegion**, void*);

    bool Contains(TESRegion* const& region) const
    {
        for (const BSSimpleList<TESRegion*>* node = this; node; node = node->m_pkNext) {
            if (node->m_item == region)
                return true;
        }
        return false;
    }

    bool AddHead(TESRegion* const& region, Allocator allocator, void* context)
    {
        if (m_item) {
            BSSimpleList<TESRegion*>* oldHead;
            if (allocator) {
                oldHead = allocator(&m_item, context);
            } else {
                void* storage = MemoryManager::Instance().Allocate(sizeof(AllocatedRegionNode), 0, false);
                oldHead = storage ? new (storage) AllocatedRegionNode(m_item) : nullptr;
            }
            oldHead->m_pkNext = m_pkNext;
            m_pkNext = oldHead;
            m_item = region;
            return true;
        }
        m_item = region;
        return true;
    }
};

// src: PC_PDB_2019 0x1402922d0
class TESRegionList : public RegionListOperations {
public:
    virtual ~TESRegionList();
    bool Add(TESRegion* apRegion);

private:
    bool bOwnsRegionMemory; // src: PC_PDB_2019
};

// src: PC_PDB_2019 0x1402922d0
bool TESRegionList::Add(TESRegion* apRegion)
{
    if (!apRegion)
        return false;
    if (Contains(apRegion))
        return true;
    return AddHead(apRegion, nullptr, nullptr);
}
}   // namespace ns_TESRegionList_Add

// @f4 0x1402923b0
namespace ns_TESRegionList_RemoveRL {
class TESFile;
class TESRegionDataList;
class TESRegionPointList;
class TESWorldSpace;
class TESWeather;
struct NiColor
{
    float r, g, b;
};

// src: PC_PDB_2019 (layout: TESForm at 0, size 0x58)
class TESRegion : public TESForm
{
public:
    TESRegionDataList* pDataList;                    // 0x20
    BSSimpleList<TESRegionPointList*>* pPointLists;  // 0x28
    TESWorldSpace* pWorldSpace;                      // 0x30
    TESWeather* pCurrentWeather;                     // 0x38
    NiColor EmittanceColor;                          // 0x40
    float LODDistanceModifier;                       // 0x4c
    float OcclusionAccuracy;                         // 0x50
};

// MemoryManager::Instance() keeps its object in cbuffer behind uiinitFence (the shared header models the class, not
// its fields); the two protected members are reached by address.
extern unsigned char MemoryManager_Instance_cbuffer[];   // 0x1438cc980: MemoryManager::Instance()::cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // 0x1438cce00: MemoryManager::Instance()::uiinitFence
extern void MemoryManager_UpdateInitState(unsigned char* apBuffer, unsigned int* apInitFence);  // MemoryManager::UpdateInitState
extern void MemoryManager_Deallocate(void* apManager, void* apMemory, bool abAligned);     // MemoryManager::Deallocate
extern TESFile* TESForm_GetFile(TESForm* apOwner, int aIndex);  // TESForm::GetFile
extern bool TESFile_GetMaster(TESFile* apFile);                   // TESFile::GetMaster

// Q14: the base list's inline lookup and Remove, as members of a class on the base subobject (the shared header has no
// such member yet): a member call on the base takes this + 8 as it is, an address-of or a cast of this would test this.
// Remove's body is the list's own (its kept copy for TESObjectREFR* compiles to the same instructions).
template <class T>
class TESRegionListNodes : public BSSimpleList<T>
{
public:
    bool Contains(const T& apItem) const
    {
        const BSSimpleList<T>* pNode = this;
        while (pNode)
        {
            if (pNode->m_item == apItem)
                return true;
            pNode = pNode->m_pkNext;
        }
        return false;
    }

    void Remove(T const& apItem, DeallocateFunction apFreeFn, void* apArg)
    {
        if (!apItem)
            return;
        BSSimpleList<T>* pNext = m_pkNext;
        if (!pNext && !m_item)
            return;
        BSSimpleList<T>* pPrev = this;
        BSSimpleList<T>* pCur = this;
        while (pCur)
        {
            if (pCur->m_item == apItem)
                break;
            pPrev = pCur;
            pCur = pCur->m_pkNext;
        }
        if (!pCur)
            return;
        if (pCur == this)
        {
            if (pNext)
            {
                m_pkNext = pNext->m_pkNext;
                m_item = pNext->m_item;
                pNext->m_pkNext = nullptr;
                if (apFreeFn)
                {
                    apFreeFn(pNext, apArg);
                    return;
                }
                pNext->RemoveAll(nullptr, nullptr);
                // Q14: MemoryManager::Instance() spelled out: inside this many guarded exits the compiler keeps a call
                // to it, the game has it expanded here.
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pNext, false);
            }
            else
            {
                m_item = nullptr;
            }
        }
        else
        {
            pPrev->m_pkNext = pCur->m_pkNext;
            pCur->m_pkNext = nullptr;
            if (apFreeFn)
            {
                apFreeFn(pCur, apArg);
                return;
            }
            pCur->RemoveAll(nullptr, nullptr);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pCur, false);
        }
    }
};

// src: PC_PDB_2019 (layout: vftable at 0, BSSimpleList at 8, bOwnsRegionMemory at 0x18)
class TESRegionList : public TESRegionListNodes<TESRegion*>
{
public:
    virtual ~TESRegionList();

    TESRegion* Find(unsigned int auiFormID)
    {
        BSSimpleList<TESRegion*>* pNode = this;
        while (pNode)
        {
            if (pNode->m_item && pNode->m_item->iFormID == auiFormID)
                return pNode->m_item;
            pNode = pNode->m_pkNext;
        }
        return nullptr;
    }

    bool RemoveRL(TESRegion* apRegion);

    bool bOwnsRegionMemory;  // 0x18
};

// src: PC_PDB_2019 0x1402923b0
bool TESRegionList::RemoveRL(TESRegion* apRegion)
{
    if (!apRegion)
        return false;

    // Q14: the form id in a named local: as an argument expression the compiler would load it inside Find's loop.
    TESRegion* pRegion = apRegion;
    if (!Contains(apRegion))
    {
        unsigned int uiFormID = apRegion->iFormID;
        pRegion = Find(uiFormID);
    }
    if (pRegion)
    {
        if (bOwnsRegionMemory && TESForm_GetFile(pRegion, 0) && TESFile_GetMaster(TESForm_GetFile(pRegion, 0)))
        {
            pRegion->SetDelete(true);
            return true;
        }

        Remove(pRegion, nullptr, nullptr);
        return true;
    }
    return false;
}
}   // namespace ns_TESRegionList_RemoveRL

// @f4 0x1402925f0
namespace ns_TESRegionList_Clear {
// TESRegionList::Clear  // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" void BSSimpleList_TESRegion_RemoveAll(void* a1, void* a2, void* a3);
extern "C" void MemoryManager_UpdateInitState(void* a1, void* a2);
extern "C" void MemoryManager_Deallocate(void* a1, void* a2, void* a3);

struct TESRegion
{
    void** vtable;
};

struct RegionListNode
{
    TESRegion* m_item;         // 0x00
    RegionListNode* m_pkNext;  // 0x08
};

struct TESRegionList
{
    void* vftable;                // 0x00
    TESRegion* m_item;            // 0x08
    RegionListNode* m_pkNext;     // 0x10
    bool bOwnsRegionMemory;       // 0x18
};

void TESRegionList_Clear(TESRegionList* regionList)
{
    TESRegion* region = regionList->m_item;
    if (region == nullptr)
        return;

    for (; region != nullptr; region = regionList->m_item)
    {
        RegionListNode* node = regionList->m_pkNext;
        if (node != nullptr)
        {
            regionList->m_pkNext = node->m_pkNext;
            regionList->m_item = node->m_item;
            node->m_pkNext = nullptr;
            BSSimpleList_TESRegion_RemoveAll(node, nullptr, nullptr);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, node, nullptr);
        }
        else
        {
            regionList->m_item = nullptr;
        }

        if (regionList->bOwnsRegionMemory && region != nullptr)
            ((void (*)(TESRegion*, int))region->vtable[0])(region, 1);
    }
}
}   // namespace ns_TESRegionList_Clear

// @f4 0x1402926b0
namespace ns_TESRegionList_Find_u_int {
struct Item {
    uint8_t unk00[0x14];
    uint32_t id;
};

// A node of a singly linked list whose first node is stored inline.
struct ListNode {
    Item* item;
    ListNode* next;
};

struct Owner {
    void* unk00;
    ListNode items;
};

// The item with the id in the owner's list, or nothing.
Item* TESRegionList_Find_u_int(Owner* owner, uint32_t id)
{
    if (!owner)
        return nullptr;
    for (ListNode* node = &owner->items; node; node = node->next) {
        Item* item = node->item;
        if (item && item->id == id)
            return item;
    }
    return nullptr;
}
}   // namespace ns_TESRegionList_Find_u_int

// @f4 0x1402926e0
namespace ns_TESRegionList_Find_BSStringT_char_1_DynamicMemoryManagementPol {
extern char string_2[];
extern "C" void* TESRegionList_Find_char(void* self, const char* s);

void* TESRegionList_Find_BSStringT_char_1_DynamicMemoryManagementPol(void* self, const char** p)
{
    if (!p)
        return nullptr;
    const char* r = *p;
    const char* s = r ? r : string_2;
    return TESRegionList_Find_char(self, s);
}
}   // namespace ns_TESRegionList_Find_BSStringT_char_1_DynamicMemoryManagementPol

// @f4 0x140292710
namespace ns_TESRegionList_Find_char {
class NamedForm {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual const char* GetName();
};

// A singly linked list node.  src: modding community (BSSimpleList)
struct NamedNode {
    NamedForm* item;
    NamedNode* next;
};

struct NamedList {
    uint64_t unk00;
    NamedNode head;
};

// Returns the list's form named name (case-insensitive), or null.
NamedForm* TESRegionList_Find_char(NamedList* list, const char* name) {
    NamedNode* node = list ? &list->head : 0;
    if (name && node) {
        do {
            NamedForm* item = node->item;
            if (item && !_stricmp(item->GetName(), name)) {
                return node->item;
            }
            node = node->next;
        } while (node);
    }
    return 0;
}
}   // namespace ns_TESRegionList_Find_char

// @f4 0x140292780
namespace ns_TESRegionList_HasData {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint64_t TESRegionDataList_Find(uint64_t, uint32_t);

uint8_t TESRegionList_HasData(int64_t argument1,uint32_t argument2,char argument3)
{
  int64_t *value1;
  char value2;
  int64_t *value3;

  if (argument1 != 0) {
    for (value1 = (int64_t *)(argument1 + 8); (value1 != (int64_t *)0x0 && (*value1 != 0));
        value1 = (int64_t *)value1[1]) {
      value3 = (int64_t *)TESRegionDataList_Find((uint64_t)(*(uint64_t *)(*value1 + 0x20)), (uint32_t)(argument2));
      if ((value3 != (int64_t *)0x0) &&
         ((argument3 == '\0' || (value2 = (char)(((Callback1R)(*(uint64_t *)(*value3 + 0x38))))((uint64_t)(value3)), value2 != '\0')))) {
        return 1;
      }
    }
  }
  return 0;
}
}   // namespace ns_TESRegionList_HasData

// @f4 0x140292850
namespace ns_TESRegionList_GetDerivedData_REGION_DATA_ID_NiPoint2_TESWorldSpace {
struct Local18;
struct Arg2;

struct Local18
{
	float f0;
	float f4;
};

struct Arg2
{
	float f0;
	float f4;
};

void TESRegionPoint_ctor_void(void*);
void TESRegionList_GetDerivedData_REGION_DATA_ID_TESRegionPoint_TESWorldSpace(unsigned __int64, unsigned int, void*, unsigned __int64);

void TESRegionList_GetDerivedData_REGION_DATA_ID_NiPoint2_TESWorldSpace(unsigned __int64 auiArg0, unsigned int auiArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	Local18 kLocal18;
	TESRegionPoint_ctor_void(&kLocal18);
	float v0 = apArg2->f0;
	float v1 = apArg2->f4;
	kLocal18.f0 = v0;
	kLocal18.f4 = v1;
	TESRegionList_GetDerivedData_REGION_DATA_ID_TESRegionPoint_TESWorldSpace(auiArg0, (unsigned int)auiArg1, &kLocal18, auiArg3);
}
}   // namespace ns_TESRegionList_GetDerivedData_REGION_DATA_ID_NiPoint2_TESWorldSpace

// @f4 0x1402928c0
namespace ns_TESRegionList_GetDerivedData_REGION_DATA_ID_NiPoint3_TESWorldSpace {
struct Local18;
struct Arg2;

struct Local18
{
	float f0;
	float f4;
};

struct Arg2
{
	float f0;
	float f4;
};

void TESRegionPoint_ctor_void(void*);
void TESRegionList_GetDerivedData_REGION_DATA_ID_TESRegionPoint_TESWorldSpace(unsigned __int64, unsigned int, void*, unsigned __int64);

void TESRegionList_GetDerivedData_REGION_DATA_ID_NiPoint3_TESWorldSpace(unsigned __int64 auiArg0, unsigned int auiArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	Local18 kLocal18;
	TESRegionPoint_ctor_void(&kLocal18);
	float v0 = apArg2->f0;
	float v1 = apArg2->f4;
	kLocal18.f0 = v0;
	kLocal18.f4 = v1;
	TESRegionList_GetDerivedData_REGION_DATA_ID_TESRegionPoint_TESWorldSpace(auiArg0, (unsigned int)auiArg1, &kLocal18, auiArg3);
}
}   // namespace ns_TESRegionList_GetDerivedData_REGION_DATA_ID_NiPoint3_TESWorldSpace

// @f4 0x140292930
namespace ns_TESRegionList_GetDerivedData_REGION_DATA_ID_TESRegionPoint_TESWorldSpace {
class TESRegionPoint;
class TESRegionPointList;
class TESWorldSpace;
class TESRegionDataList;

enum REGION_DATA_ID {};

template <class T> struct ListIterator {
    BSSimpleList<T>* node;

    operator bool() const { return node != 0; }
    T operator*() const { return node->m_item; }
    ListIterator& operator++() {
        node = node->m_pkNext;
        return *this;
    }
};

class TESRegion : public TESForm {
public:
    bool TestFlag(unsigned int bit) const {
        return (static_cast<unsigned char>(iFormFlags >> bit) & 1) != 0;
    }
    TESRegionDataList* pDataList;
    BSSimpleList<TESRegionPointList*>* pPointLists;
    TESWorldSpace* pWorldSpace;
};

class TESRegionData {
public:
    virtual ~TESRegionData();
    virtual bool LoadRegionData(void*);
    virtual void Initialize(void*);
    virtual unsigned GetID() const;
    virtual TESRegionData* Copy() const;
    virtual TESRegionData* Blend(const TESRegionData*) const;
    virtual void BlendInto(const TESRegionData*, unsigned int);
    bool bOverride;
    bool bIgnore;
    unsigned char cPriority;
};

typedef BSSimpleList<TESRegion*> RegionNode;
// Each detached node runs its destructor before the allocator releases its memory.
extern void BSSimpleList_TESRegion_dtor(RegionNode*);
class TESRegionDataList {
public:
    TESRegionData* Find(REGION_DATA_ID);
};

class TESRegionPointList {
public:
    bool IsInsideRegion(const TESRegionPoint*) const;
};

template <class List> static __forceinline void ClearRegionNodes(List& head) {
    while (head.m_pkNext) {
        RegionNode* next = head.m_pkNext->m_pkNext;
        head.m_pkNext->m_pkNext = 0;
        RegionNode* node = head.m_pkNext;
        if (node) {
            BSSimpleList_TESRegion_dtor(node);
            MemoryManager::Instance().Deallocate(node, false);
        }
        head.m_pkNext = next;
    }
    head.m_item = 0;
}

class TESRegionList : public RegionNode {
public:
    static void* operator new(size_t bytes) throw() {
        return MemoryManager::Instance().Allocate(bytes, 0, false);
    }
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    static RegionNode Empty() {
        RegionNode head = {0, 0};
        return head;
    }
    explicit TESRegionList(bool own) : RegionNode(Empty()), bOwnsRegionMemory(own) {}
    bool Add(TESRegion*);
    virtual ~TESRegionList();
    bool bOwnsRegionMemory;
    TESRegionData* GetDerivedData(REGION_DATA_ID aeFind, TESRegionPoint* apPoint,
                                  const TESWorldSpace* apWorldSpace);
};

static inline bool SameRegions(const TESRegionList* cached, const TESRegionList* current) {
    const RegionNode* a = cached;
    const RegionNode* b = current;
    if (a && b) {
        do {
            if (a->m_item != b->m_item)
                return false;
            a = a->m_pkNext;
            b = b->m_pkNext;
        } while (a && b);
        return !a && !b;
    }
    return false;
}

struct DerivedRegionCache {
    TESRegionData* data;
    TESRegionList* regions;
};
extern DerivedRegionCache TESRegionList_pCachedData[];

// src: PC_PDB_2019 0x140292930
TESRegionData* TESRegionList::GetDerivedData(REGION_DATA_ID aeFind, TESRegionPoint* apPoint,
                                             const TESWorldSpace* apWorldSpace) {
    TESRegionData* highest = 0;
    TESRegionData* result = 0;
    unsigned short priority = 0;
    bool overriding = false;
    ListIterator<TESRegion*> current = {this};
    TESRegionList* regions = new TESRegionList(false);
    for (; current && *current; ++current) {
        TESRegion* region = *current;
        if (region->TestFlag(5) || (apWorldSpace && apWorldSpace != region->pWorldSpace))
            continue;
        TESRegionData* data = region->pDataList->Find(aeFind);
        if (!data || data->bIgnore)
            continue;
        if (apPoint) {
            ListIterator<TESRegionPointList*> area = {region->pPointLists};
            for (; area && *area; ++area) {
                if ((*area)->IsInsideRegion(apPoint)) {
                    regions->Add(region);
                    break;
                }
            }
        } else {
            regions->Add(region);
        }
    }

    if (TESRegionList_pCachedData[aeFind].data && TESRegionList_pCachedData[aeFind].regions &&
        SameRegions(TESRegionList_pCachedData[aeFind].regions, regions)) {
        ClearRegionNodes(*regions);
        delete regions;
        result = TESRegionList_pCachedData[aeFind].data;
    } else {
        TESRegionData* oldData = TESRegionList_pCachedData[aeFind].data;
        if (oldData) {
            TESRegionList_pCachedData[aeFind].data = 0;
            delete oldData;
        }
        TESRegionList* oldRegions = TESRegionList_pCachedData[aeFind].regions;
        if (oldRegions) {
            TESRegionList_pCachedData[aeFind].regions = 0;
            delete oldRegions;
        }

        ListIterator<TESRegion*> it = {regions};
        while (it && *it) {
            TESRegionData* data = (*it)->pDataList->Find(aeFind);
            if (!data) {
                ++it;
                continue;
            }
            if (data->bOverride) {
                overriding = true;
                if (result) {
                    delete result;
                    result = 0;
                }
                if (data->cPriority > priority) {
                    highest = data;
                    priority = data->cPriority;
                }
            } else if (!overriding) {
                if (result) {
                    unsigned int count = 0;
                    for (RegionNode* item = regions; item; item = item->m_pkNext)
                        if (item->m_item)
                            ++count;
                    result->BlendInto(data, count);
                } else {
                    result = data->Copy();
                }
            }
            ++it;
        }

        if (overriding)
            result = highest->Copy();
        if (result) {
            delete TESRegionList_pCachedData[aeFind].data;
            TESRegionList_pCachedData[aeFind].data = result;
            if (TESRegionList_pCachedData[aeFind].regions) {
                ClearRegionNodes<RegionNode>(*TESRegionList_pCachedData[aeFind].regions);
                delete TESRegionList_pCachedData[aeFind].regions;
            }
            TESRegionList_pCachedData[aeFind].regions = regions;
            regions = 0;
        }

        if (regions) {
            ClearRegionNodes<RegionNode>(*regions);
            delete regions;
        }
    }
    return result;
}
}   // namespace ns_TESRegionList_GetDerivedData_REGION_DATA_ID_TESRegionPoint_TESWorldSpace

// @f4 0x140292dd0
namespace ns_lambda_f10ab772_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f10ab772_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_f10ab772_operator_call

// @f4 0x140292e60
namespace ns_lambda_278cbd02_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_278cbd02_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_278cbd02_operator_call

// @f4 0x140292e80
namespace ns_lambda_278cbd02_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_278cbd02_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_278cbd02_helper_func_cdecl

// @f4 0x140292ec0
namespace ns_BSSimpleList_TESRegion_dtor {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESRegion_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESRegion_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_TESRegion_dtor

// @f4 0x140292f60
namespace ns_BSSimpleList_TESRegion_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_TESRegion_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_TESRegion_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_TESRegion_scalar_deleting_dtor(int flags)
{
    BSSimpleList_TESRegion_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_TESRegion_scalar_deleting_dtor

// @f4 0x140292fc0
namespace ns_TESRegionList_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESRegionList_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESRegionList_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESRegionList_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESRegionList_scalar_deleting_dtor

// @f4 0x1402930b0
namespace ns_BSSimpleList_TESRegion_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_TESRegion_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_TESRegion_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                BSSimpleList_TESRegion_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            BSSimpleList_TESRegion_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_TESRegion_Remove

// @f4 0x1402931e0
namespace ns_BSSimpleList_TESRegion_RemoveAll {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDisposer)(ListNode* node, void* context);

inline void FreeListNode(ListNode* node)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
}

void BSSimpleList_TESRegion_RemoveAll(ListNode* head, NodeDisposer dispose, void* context)
{
    while (head->next)
    {
        ListNode* following = head->next->next;
        head->next->next = 0;
        if (dispose)
        {
            dispose(head->next, context);
        }
        else if (ListNode* node = head->next)
        {
            BSSimpleList_TESRegion_RemoveAll(node, 0, 0);
            FreeListNode(node);
        }
        head->next = following;
    }
    head->item = 0;
}
}   // namespace ns_BSSimpleList_TESRegion_RemoveAll

// @f4 0x1402932b0
namespace ns_BSSimpleList_TESRegion_RemoveHead {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_TESRegion_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_TESRegion_RemoveHead(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            BSSimpleList_TESRegion_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace ns_BSSimpleList_TESRegion_RemoveHead
