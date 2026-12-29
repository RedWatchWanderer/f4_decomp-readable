// Functions of bsmain/BSBoneMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "Setting.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"

// @f4 0x141cdd430
namespace ns_BSBoneMap_CreateClone {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator MemoryManager_Instance_cbuffer;
extern void* BSBoneMap_TagS[];extern void* BSBoneMap_vftable[];extern void* BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject[];struct Clone;struct Object{void* vtable;void* field08;void* field10;void* field18;unsigned field20;float x,y,z;void* field30;void* field38;void* field40;void NiExtraData_ctor_BSFixedString(void*);void NiExtraData_CopyMembers(Object*,Clone*);Object* BSBoneMap_CreateClone(Clone&);};Object* Object::BSBoneMap_CreateClone(Clone& clone){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);Object* result=(Object*)MemoryManager_Instance_cbuffer.MemoryManager_Allocate(0x48,0,false);if(result){result->NiExtraData_ctor_BSFixedString(BSBoneMap_TagS);result->vtable=BSBoneMap_vftable;result->x=0;result->y=0;result->z=0;result->field30=BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject;result->field40=0;}else result=0;NiExtraData_CopyMembers(result,&clone);return result;}
}   // namespace ns_BSBoneMap_CreateClone

// @f4 0x141cdd4f0
namespace ns_BSBoneMap_LoadBinary {
void NiExtraData_LoadBinary();

void BSBoneMap_LoadBinary(void)
{
    NiExtraData_LoadBinary();
    return;
}
}   // namespace ns_BSBoneMap_LoadBinary

// @f4 0x141cdd500
namespace ns_BSBoneMap_LinkObject {
void NiExtraData_LinkObject();

void BSBoneMap_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace ns_BSBoneMap_LinkObject

// @f4 0x141cdd510
namespace ns_BSBoneMap_RegisterStreamables {
void NiExtraData_RegisterStreamables();

void BSBoneMap_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace ns_BSBoneMap_RegisterStreamables

// @f4 0x141cdd520
namespace ns_BSBoneMap_SaveBinary {
void NiExtraData_SaveBinary();

void BSBoneMap_SaveBinary(void)
{
    NiExtraData_SaveBinary();
    return;
}
}   // namespace ns_BSBoneMap_SaveBinary

// @f4 0x141cdd530
namespace ns_BSBoneMap_IsEqual {
class NiAVObject;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class NiExtraData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* apObject);

    BSFixedString m_kName;
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key first;
    Value second;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    class ConstIterator
    {
    public:
        explicit ConstIterator(const BSTHashMap* apMap)
            : pEntry(0), pEnd(0)
        {
            if (apMap->pEntries)
            {
                pEntry = apMap->pEntries;
                pEnd = apMap->pEntries + apMap->uiCapacity;
                while (!Done())
                {
                    ++pEntry;
                }
            }
        }

        explicit ConstIterator(const Entry* apEntry)
            : pEntry(apEntry), pEnd(apEntry)
        {
        }

        bool Done() const { return pEntry >= pEnd || pEntry->pNext != 0; }
        const Entry* operator->() const { return pEntry; }

        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }

        bool operator!=(const ConstIterator& arRhs) const { return pEntry != arRhs.pEntry; }

        const Entry* pEntry;
        const Entry* pEnd;
    };

    ConstIterator begin() const { return ConstIterator(this); }
    ConstIterator end() const { return ConstIterator(pEntries ? pEntries + uiCapacity : 0); }

    bool GetAt(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pCurrent = &pEntries[uiHash & (uiCapacity - 1)];
            if (pCurrent && pCurrent->pNext)
            {
                do
                {
                    if (pCurrent->first.pData == arKey.pData)
                    {
                        pFound = pCurrent;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent && pCurrent != pSentinel);
            }
        }
        const bool bFound = pFound != 0;
        if (bFound)
        {
            arValue = pFound->second;
        }
        return bFound;
    }

    template <class Func>
    void ForEach(Func& arFunc) const
    {
        ConstIterator it = begin();
        ConstIterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
        {
            eResult = arFunc(it->first, it->second);
        }
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t unk20;
    Entry* pEntries;
};

namespace
{
    class BoneMapCompareFunc
    {
    public:
        explicit BoneMapCompareFunc(const BSTHashMap<BSFixedString, NiAVObject*>& arOther)
            : rOtherMap(arOther), bEqual(false)
        {
        }

        BSContainer::ForEachResult operator()(const BSFixedString& arName, NiAVObject* apObject)
        {
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            NiAVObject* pOtherObject;
            bEqual = rOtherMap.GetAt(arName, pOtherObject) && pOtherObject == apObject;
            if (!bEqual)
            {
                eResult = BSContainer::kStop;
            }
            return eResult;
        }

        const BSTHashMap<BSFixedString, NiAVObject*>& rOtherMap;
        bool bEqual;
    };
}

class BSBoneMap : public NiExtraData
{
public:
    virtual bool IsEqual(NiObject* apObject);

    BSTHashMap<BSFixedString, NiAVObject*> mBoneNames;
};

// src: PC_PDB_2019 0x141cdd530
bool BSBoneMap::IsEqual(NiObject* apObject)
{
    bool bEqual = NiExtraData::IsEqual(apObject);
    if (bEqual)
    {
        BoneMapCompareFunc kCompare(static_cast<BSBoneMap*>(apObject)->mBoneNames);
        mBoneNames.ForEach(kCompare);
        bEqual = kCompare.bEqual;
    }
    return bEqual;
}
}   // namespace ns_BSBoneMap_IsEqual

// @f4 0x141cdd680
namespace ns_BSBoneMap_CreateObject {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern const char BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject[];

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

extern BSFixedString BSBoneMap_TagS;

class NiExtraData_ctor_BSFixedString_
{
public:
    NiExtraData_ctor_BSFixedString_(const BSFixedString& name) throw();
    virtual ~NiExtraData_ctor_BSFixedString_() throw();

    char pad08[0x18 - 0x8];
};


// src: RTTI
class BSBoneMap : public NiExtraData_ctor_BSFixedString_
{
public:
    BSBoneMap() throw() : NiExtraData_ctor_BSFixedString_(BSBoneMap_TagS), traits(BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject), count(0), count2(0), pad2c(0), tail(0) {}
    virtual ~BSBoneMap() throw();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }

    static NiObject* CreateObject();

    char pad18[0xc];
    uint32_t count;             // 0x24
    uint32_t count2;            // 0x28
    uint32_t pad2c;
    const char* traits;         // 0x30
    char pad38[8];
    void* tail;                 // 0x40
};

// src: PC_PDB_2019 0x141cdd680
NiObject* BSBoneMap::CreateObject()
{
    return (NiObject*)new BSBoneMap;
}
}   // namespace ns_BSBoneMap_CreateObject

// @f4 0x141cdd710
namespace ns_BSBoneMap_ctor {
// vftable of BSBoneMap.  src: RTTI
extern const void* const BSBoneMap_vftable[];
// The base class's type record and the shared empty bone list.
extern char BSBoneMap_TagS[];
extern char BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject[];

// Stand-in for BSBoneMap.
struct BoneMap {
    const void* const* vftable;  // 00
    char pad08[0x1c];
    uint32_t boneCount;          // 24
    uint32_t mapped;             // 28
    uint32_t flags;              // 2C
    void* bones;                 // 30
    char pad38[8];
    void* skin;                  // 40

    BoneMap* BSBoneMap_ctor();
};
// Base class constructor.
void NiExtraData_ctor_BSFixedString(BoneMap* object, void* type);

// src: RTTI - BSBoneMap constructor.
BoneMap* BoneMap::BSBoneMap_ctor()
{
    NiExtraData_ctor_BSFixedString(this, BSBoneMap_TagS);
    vftable = BSBoneMap_vftable;
    boneCount = 0;
    mapped = 0;
    bones = BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject;
    flags = 0;
    skin = NULL;
    return this;
}
}   // namespace ns_BSBoneMap_ctor

// @f4 0x141cdd760
namespace ns_BSBoneMap_ctor_NiAVObject {
class NiAVObject;
class BSFixedString;

extern "C" {
    extern const BSFixedString BSBoneMap_TagS;
    extern char BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject;
}

class NiExtraData {
public:
    virtual ~NiExtraData();
    NiExtraData(const BSFixedString& name);
    uint64_t m_pad08;
    uint64_t m_pad10;
};

struct BSTScatterTableBase {
    uint32_t pad0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    uint64_t padAlloc;
    void* pEntries;
    BSTScatterTableBase() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject), pEntries(0) {}
};

struct MapType {
    void* pad00;
    BSTScatterTableBase table;
};

struct FillBoneMapFunctor {
    void* m_pMap;
    bool m_bFlag;
    FillBoneMapFunctor(void* map) : m_pMap(map), m_bFlag(false) {}
};

extern "C" void BSVisit_TraverseScenegraphAVObjects_FillBoneMapFunctor(NiAVObject* ap3D, FillBoneMapFunctor& functor);

class BSBoneMap : public NiExtraData {
public:
    virtual ~BSBoneMap();
    BSBoneMap(NiAVObject* ap3D);

    MapType mBoneNames;
};

// src: PC_PDB_2019 0x141cdd760
BSBoneMap::BSBoneMap(NiAVObject* ap3D) : NiExtraData(BSBoneMap_TagS) {
    FillBoneMapFunctor functor(&mBoneNames);
    BSVisit_TraverseScenegraphAVObjects_FillBoneMapFunctor(ap3D, functor);
}
}   // namespace ns_BSBoneMap_ctor_NiAVObject

// @f4 0x141cdd880
namespace ns_BSBoneMap_GetBone {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void BSTScatterTableBase_GetAtImpl_BSFixedString_NiAVObject(void*);

void BSBoneMap_GetBone(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BSFixedString_NiAVObject(&apArg1->m20);
}
}   // namespace ns_BSBoneMap_GetBone

// @f4 0x141cdd890
namespace ns_BSBoneMap_RemoveBone {
struct BoneMap;
struct ScatterTable;
struct Name;

struct Name
{
    void* m0; // +0x0
};

struct ScatterTable
{
    uint8_t pad0[0x20]; // +0x0
    void* m20; // +0x20
};

struct BoneMap
{
    uint8_t pad0[0x20]; // +0x0
    ScatterTable m20; // +0x20
};

void BSCRC32_GenerateCRC_uint64(void*, void*, int);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchFunctor(void*, void*, int, void*, void*);

bool BSBoneMap_RemoveBone(BoneMap* apArg1, Name* apArg2)
{
    uint64_t tmp;
    ScatterTable* table = &apArg1->m20;
#ifdef __clang__
    // The original compiler put the hash in a separate stack slot.
    // tmp + 16 bytes overlaps the saved actor register under Clang.
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, apArg2->m0, 0);
    bool result = BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchFunctor(table, table->m20, hash, apArg2, &tmp);
#else
    BSCRC32_GenerateCRC_uint64((uint32_t*)((uint8_t*)&tmp + 0x10), apArg2->m0, 0);
    bool result = BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchFunctor(table, table->m20, *(uint32_t*)((uint8_t*)&tmp + 0x10), apArg2, &tmp);
#endif
    return result;
}
}   // namespace ns_BSBoneMap_RemoveBone

// @f4 0x141cdd8e0
namespace ns_BSBoneMap_AddBone {
struct ChildSet;

// What the visitor collects into, and whether it should recurse.
struct ChildCollector {
    ChildSet* children;
    bool recursive;
};

class SceneNode;
void BSVisit_TraverseScenegraphAVObjects_FillBoneMapFunctor(SceneNode* node, ChildCollector* collector);

struct ChildOwner {
    uint8_t unk00[0x18];
    uint8_t children[8];
};

// Collects node's children (recursively) into the owner's set.
void BSBoneMap_AddBone(ChildOwner* owner, SceneNode* node) {
    ChildCollector collector = { reinterpret_cast<ChildSet*>(owner->children), true };
    BSVisit_TraverseScenegraphAVObjects_FillBoneMapFunctor(node, &collector);
}
}   // namespace ns_BSBoneMap_AddBone

// @f4 0x141cdd910
namespace ns_BSBoneMap_RefreshMap {
struct TableEntry {
    void* key;
    void* value;
    void* next;
};

struct Table {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t count;
    uint32_t unk28;
    uint32_t unk2c;
    uint8_t unk30[0x10];
    TableEntry* buckets;
};

struct IterState {
    Table* table;
    uint8_t done;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_NiAVObject(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void BSVisit_TraverseScenegraphAVObjects_FillBoneMapFunctor(void* out, IterState* state);

void BSBoneMap_RefreshMap(Table* table, void* out)
{
    TableEntry* entry = table->buckets;
    uint32_t remaining;
    if (entry != 0) {
        remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_NiAVObject(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
    } else {
        remaining = 0;
        table->count = 0;
    }
    table->unk28 = table->count;
    table->unk2c = table->count;

    IterState state;
    state.table = (Table*)&table->unk18;
    state.done = 0;
    BSVisit_TraverseScenegraphAVObjects_FillBoneMapFunctor(out, &state);
}
}   // namespace ns_BSBoneMap_RefreshMap

// @f4 0x141cdd9c0
namespace ns_BSBoneMap_Create {
extern "C" void* NiObjectNET_GetExtraData(void* self, void* name);
extern "C" void MemoryManager_UpdateInitState(void* owner, void* lock);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t flags, bool a4);
extern "C" void* BSBoneMap_ctor_NiAVObject(void* entry, void* self);
extern "C" bool NiObjectNET_AddExtraData_BSFixedString(void* self, void* name, void* entry);
extern "C" void BSBoneMap_RefreshMap(void* entry, void* self);

extern "C" uint8_t BSBoneMap_TagS[];
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: reasoned name — adds the object to the named table, creating the entry on demand.
void BSBoneMap_Create(void* self)
{
    if (!self)
        return;

    void* entry = NiObjectNET_GetExtraData(self, BSBoneMap_TagS);
    if (entry)
    {
        BSBoneMap_RefreshMap(entry, self);
        return;
    }

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* created = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, false);
    if (created)
        created = BSBoneMap_ctor_NiAVObject(created, self);

    NiObjectNET_AddExtraData_BSFixedString(self, BSBoneMap_TagS, created);
}
}   // namespace ns_BSBoneMap_Create

// @f4 0x141cdda60
namespace ns_BSBoneMap_CreateBoneMap {
// Registers the sink for the owner.  src: reasoned name
extern "C" void BSVisit_TraverseScenegraphAVObjects_FillBoneMapFunctor(void* aOwner, void* aSink);

// The sink record passed to the call.  src: reasoned name
struct SinkRecord
{
    void* m_pOwner;        // 0x00
    unsigned char m_bEnd;  // 0x08
};

// Registers a sink that points at the owner's sub-object.
// src: reasoned name
void BSBoneMap_CreateBoneMap(void* self, void* a2)
{
    SinkRecord record;
    record.m_pOwner = (char*)self + 0x18;
    record.m_bEnd = 0;
    BSVisit_TraverseScenegraphAVObjects_FillBoneMapFunctor(a2, &record);
}
}   // namespace ns_BSBoneMap_CreateBoneMap

// @f4 0x141cdda90
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchFunctor {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/dtor names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by BSFixedString: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const BSFixedString* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchFunctor

// @f4 0x141cddba0
namespace ns_BSTScatterTableBase_ForEachImpl_BoneMapCompareFunc {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int BoneMapCompareFunc_operator_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_BoneMapCompareFunc(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = BoneMapCompareFunc_operator_call(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BoneMapCompareFunc

// @f4 0x141cddc40
namespace ns_BSTScatterTableKernel_GetAt_NiAVObject_NoOpPreviousValueFunctor {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_NiAVObject_NoOpPreviousValueFunctor(HashTableHeader* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_NiAVObject_NoOpPreviousValueFunctor

// @f4 0x141cddcb0
namespace ns_BSVisit_TraverseScenegraphAVObjects_FillBoneMapFunctor {
struct TraversalVisitor;

int FillBoneMapFunctor_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_FillBoneMapFunctor(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FillBoneMapFunctor_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_FillBoneMapFunctor(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_FillBoneMapFunctor

// @f4 0x141cdde70
namespace ns_BoneMapCompareFunc_operator_call {
struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t pad0c;
    HashEntry* sentinel;
    uint64_t pad18;
    HashEntry* entries;
};

extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

inline HashEntry* Find(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

struct Map
{
    uint64_t pad00;
    HashTable table;
};

// src: PC_PDB_2019 0x141cdde70
struct BoneMapCompareFunc
{
    Map* rmBoneNames;
    bool bIsEqual;

    int operator()(const uint64_t& arObjName, uint64_t apObj);
};

int BoneMapCompareFunc::operator()(const uint64_t& arObjName, uint64_t apObj)
{
    HashTable* table = &rmBoneNames->table;
    int result = 1;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, arObjName, 0);
    HashEntry* found = Find(table, table->entries, hash, &arObjName);
    bool ok = found != 0;
    uint64_t v = 0;
    if (ok)
        v = found->value;
    bIsEqual = ok && v == apObj;
    if (!bIsEqual)
        result = 0;
    return result;
}
}   // namespace ns_BoneMapCompareFunc_operator_call

// @f4 0x141cddf30
namespace ns_FillBoneMapFunctor_operator_call {
void BSCRC32_GenerateCRC_uint64(__int64, __int64, int);
unsigned char BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_NoOpPreviousValueFunctor(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash_BSFixedString_NiAVObject(__int64);
unsigned char BSTScatterTableBase_QContainsKeyImpl_BSFixedString_NiAVObject(__int64, __int64);

int FillBoneMapFunctor_operator_call(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1012;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    unsigned char v1028;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;
    unsigned int v1041;
    __int64 v1042;
    unsigned int v1056;
#ifdef __clang__
    unsigned int v_lh3[8];
#else
    int v_lh3;
#endif
    __int64 v1057;
    __int64 v1058;
    __int64 v1059;
    __int64 v1060;
    unsigned int v1061;
    __int64 v1062;
    unsigned char v1067;
    __int64 v1076;
    __int64 v1090;
    __int64 v1091;
    __int64 v1092;
    __int64 v1093;
    unsigned int v1094;
    __int64 v1095;
    unsigned char v1100;
    unsigned int v1110;
    __int64 v_lh2;
    v1004 = (__int64)((__int64)(a1));
    v1005 = (__int64)((__int64)(a0));
    if ((__int64)(a1) != (__int64)0) {
        v1006 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
        v1007 = (__int64)((__int64)(a1));
        v1012 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1006) + 64)))((__int64)(v1007));
        if (v1012 == (__int64)0) {
            if ((unsigned char)*(unsigned char*)((char*)(v1005) + 8) != (unsigned char)(v1012)) {
                v1021 = (__int64)(*(__int64*)((char*)(v1005)));
                v1022 = (__int64)(v1004 + (__int64)16);
                v1023 = (__int64)(v1021 + (__int64)8);
                v1028 = (unsigned char)BSTScatterTableBase_QContainsKeyImpl_BSFixedString_NiAVObject((__int64)(v1023), (__int64)(v1022));
                if (v1028 != (unsigned char)0) goto LocalL;
            }
            v1037 = (__int64)(*(__int64*)((char*)(v1004) + 16));
            v1038 = (__int64)(v1004 + (__int64)16);
            v1039 = (__int64)(*(__int64*)((char*)(v1005)));
            v1040 = (__int64)((__int64)((char*)&v_lh3 + 0x18));
            v1041 = (unsigned int)((unsigned int)0);
            v1042 = (__int64)(v1039 + (__int64)8);
            BSCRC32_GenerateCRC_uint64((__int64)(v1040), (__int64)(v1037), (int)((int)(v1041)));
            v1056 = *(unsigned int*)((char*)&v_lh3 + 0x18);
            v1057 = (__int64)(*(__int64*)((char*)(v1042) + 32));
            v1058 = (__int64)((__int64)&v_lh2);
            v1059 = (__int64)(v1038);
            v1060 = (__int64)((__int64)&a1);
            v1061 = (unsigned int)(v1056);
            v1062 = (__int64)(v1042);
            v1067 = (unsigned char)BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_NoOpPreviousValueFunctor((__int64)(v1062), (__int64)(v1057), (int)((int)(v1061)), (__int64)(v1059), (__int64)(v1060), (__int64)(v1058));
            if (v1067 == (unsigned char)0) {
                do {
                    v1076 = (__int64)(v1042);
                    BSTScatterTableBase_Rehash_BSFixedString_NiAVObject((__int64)(v1076));
                    v1090 = (__int64)(*(__int64*)((char*)(v1042) + 32));
                    v1091 = (__int64)((__int64)&v_lh2);
                    v1092 = (__int64)((__int64)&a1);
                    v1093 = (__int64)(v1038);
                    v1094 = (unsigned int)(v1056);
                    v1095 = (__int64)(v1042);
                    v1100 = (unsigned char)BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_NoOpPreviousValueFunctor((__int64)(v1095), (__int64)(v1090), (int)((int)(v1094)), (__int64)(v1093), (__int64)(v1092), (__int64)(v1091));
                } while (v1100 == (unsigned char)0);
            }
        }
    }
    LocalL:;
    v1110 = (unsigned int)((unsigned int)0);
    return (int)((int)(v1110));
}
}   // namespace ns_FillBoneMapFunctor_operator_call

// @f4 0x141cde010
namespace ns_BSBoneMap_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSBoneMap_dtor(void*, int);

void* BSBoneMap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSBoneMap_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSBoneMap_scalar_deleting_dtor

// @f4 0x141cde0e0
namespace ns_BSBoneMap_GetRTTI {
class NiRTTI;
class BSBoneMap;
extern const NiRTTI BSBoneMap_ms_RTTI;

// src: RTTI identifies the receiver of BSBoneMap_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSBoneMap_GetRTTI(const BSBoneMap*)
{
    return &BSBoneMap_ms_RTTI;
}
}   // namespace ns_BSBoneMap_GetRTTI

// @f4 0x141cde0f0
namespace ns_BSTHashMapBase_QContainsKey_BSFixedString_NiAVObject {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_BSFixedString_NiAVObject(void*);

void BSTHashMapBase_QContainsKey_BSFixedString_NiAVObject(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_BSFixedString_NiAVObject(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BSFixedString_NiAVObject

// @f4 0x141cde100
namespace ns_BSTScatterTableKernel_QContainsKey_BSFixedString_NiAVObject {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_BSFixedString_NiAVObject(HashTableHeader* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_BSFixedString_NiAVObject

// @f4 0x141cde170
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSFixedString_NiAVObject {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains(ScatterTable* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSFixedString_NiAVObject

// @f4 0x141cde210
namespace ns_BSTHashMapBase_Remove_BSFixedString_NiAVObject {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchFunctor(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BSFixedString_NiAVObject(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchFunctor(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSFixedString_NiAVObject

// @f4 0x141cde260
namespace ns_BSTScatterTableKernel_Remove_BSFixedString_NiAVObject {
class BSFixedString;
class StringScatterTable;
class StringScatterBucket;

struct StringScatterPosition {
    StringScatterBucket* current;
    StringScatterBucket* end;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchFunctor(StringScatterTable* table, StringScatterBucket* buckets, uint32_t hash,
                   const BSFixedString& key, StringScatterPosition* position);

// src: reasoned name from removing the hashed fixed-string key and ignoring its iterator output.
bool RemoveHashedStringKey(StringScatterTable* table, StringScatterBucket* buckets, uint32_t hash,
                          const BSFixedString& key)
{
    StringScatterPosition position;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchFunctor(table, buckets, hash, key, &position);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSFixedString_NiAVObject

// @f4 0x141cde280
namespace ns_BSTScatterTableBase_RemoveImpl_BSFixedString_NiAVObject {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchFunctor(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BSFixedString_NiAVObject(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchFunctor(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSFixedString_NiAVObject

// @f4 0x142af4f00
namespace ns_init_BSBoneMap_TagS {
class BSFixedString;

extern BSFixedString BSBoneMap_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSBoneMap_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBOMFixedString()
{
    BSFixedString_ctor_char(&BSBoneMap_TagS, "BOM");
    atexit_atonexit(atexit_BSBoneMap_TagS);
}
}   // namespace ns_init_BSBoneMap_TagS

// @f4 0x142af4f30
namespace ns_init_BSBoneMap_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBoneMap_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBoneMap type by name.  src: STRING "BSBoneMap"
void init_BSBoneMap_ms_RTTI()
{
    NiRTTI_ctor(&BSBoneMap_ms_RTTI, "BSBoneMap", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSBoneMap_ms_RTTI

// @f4 0x142bfe7d0
namespace ns_atexit_BSBoneMap_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSBoneMap_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSBoneMap_TagS() { BSFixedString_dtor(&BSBoneMap_TagS); }
}   // namespace ns_atexit_BSBoneMap_TagS
