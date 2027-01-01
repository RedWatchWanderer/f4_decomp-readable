// Functions of gamebryo/corelibs/nimain/NiDefaultAVObjectPalette in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "shared/ChainTarget.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "NiAVObject.h"
#include "shared/ScatterTableEntry.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/NameString.h"
#include "MemoryManager.h"
#include "types/NiDefaultAVObjectPalette.h"
#include "types/NiAVObjectPalette.h"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

// @f4 0x141bbf9d0  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:259
namespace ns_RecurseAndAddObjectsToPalette {
class NiAVObject;

class NiObjectNET
{
public:
    uint8_t pad00[0x10];
    uint8_t m_kName[0x10];
};

class NiAVObject : public NiObjectNET
{
public:
    uint8_t pad20[0x108];
    NiAVObject** m_ppkChildren;
    uint16_t pad130;
    uint16_t m_usNumChildren;
    uint8_t pad134[0x154];
};


extern "C" const char* BSFixedString_QString(void* name);
void RecurseAndAddObjectsToPalette_NiAVObject_NiDefaultAVObjectPalette(NiAVObject* apObj3D, NiDefaultAVObjectPalette* apPalette);

// src: PC_PDB_2019 0x141bbf9d0
void RecurseAndAddObjectsToPalette(NiAVObject* apObj3D, NiDefaultAVObjectPalette* apPalette)
{
    if (!apObj3D)
        return;
    if (!apPalette)
        return;

    if (BSFixedString_QString((uint8_t*)apObj3D + 0x10))
    {
        apPalette->SetAVObject(*(const BSFixedString *)((uint8_t*)apObj3D + 0x10), (::NiAVObject *)apObj3D);
    }

    NiAVObject* parent = (NiAVObject *)((::NiAVObject *)apObj3D)->IsNode();
    if (parent)
    {
        uint32_t i = 0;
        uint32_t count = parent->m_usNumChildren;
        if (i < count)
        {
            do
            {
                RecurseAndAddObjectsToPalette_NiAVObject_NiDefaultAVObjectPalette(parent->m_ppkChildren[i], apPalette);
                ++i;
                count = parent->m_usNumChildren;
            } while (i < count);
        }
    }
}
}   // namespace ns_RecurseAndAddObjectsToPalette

// @f4 0x141bbfa70  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:275
namespace ns_RecurseAndRemoveObjectsFromPalette {
const char* BSFixedString_QString(NameString* name);

class NiNode;

class NiDefaultAVObjectPalette {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void GetAVObject();
    virtual void SetAVObject(NameString* name, uint32_t flags);
};

class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual NiNode* IsNode();

    uint64_t unk08;
    NameString* m_kName;
};

class NiNode : public NiAVObject {
public:
    struct ChildArray {
        NiAVObject* GetAt(uint32_t index) const { return m_pBase[index]; }
        uint16_t GetSize() const { return m_usSize; }

        void* vtable;
        NiAVObject** m_pBase;
        uint16_t m_usMaxSize;
        uint16_t m_usSize;
    };

    uint8_t unk018[0x108];
    ChildArray m_kChildren;
};

// Visits the names of the object and its whole subtree.
void RecurseAndRemoveObjectsFromPalette(NiAVObject* apObj3D, NiDefaultAVObjectPalette* apPalette) {
    if (apObj3D && apPalette) {
        if (BSFixedString_QString(reinterpret_cast<NameString*>(&apObj3D->m_kName))) {
            apPalette->SetAVObject(reinterpret_cast<NameString*>(&apObj3D->m_kName), 0);
        }
        NiNode* pnode = apObj3D->IsNode();
        if (pnode) {
            for (uint32_t i = 0; i < pnode->m_kChildren.GetSize(); ++i) {
                RecurseAndRemoveObjectsFromPalette(pnode->m_kChildren.GetAt(i), apPalette);
            }
        }
    }
}
}   // namespace ns_RecurseAndRemoveObjectsFromPalette

// @f4 0x141bc02c0  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:152
namespace ns_NiDefaultAVObjectPalette_RegisterStreamables {
void NiAVObjectPalette_RegisterStreamables();

void NiDefaultAVObjectPalette_RegisterStreamables(void)
{
    NiAVObjectPalette_RegisterStreamables();
    return;
}
}   // namespace ns_NiDefaultAVObjectPalette_RegisterStreamables

// @f4 0x141bc0520  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:81
namespace ns_NiDefaultAVObjectPalette_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject[];

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kDefaultAVObjectPalette = 0x3b
};

extern __declspec(thread) char DAT_tls_pad_0[0x400];
extern __declspec(thread) char DAT_tls_pad_1[0x400];
extern __declspec(thread) char DAT_tls_pad_2[0x1c0];
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    __forceinline explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    __forceinline ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

protected:
    NiObject();
};

class NiDefaultAVObjectPalette;

extern "C" void NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(NiDefaultAVObjectPalette* self);

struct ScatterEntry
{
    void* m_next;
    unsigned char m_pad[0x10];
};

struct ScatterKernel
{
    unsigned char m_traits;
    unsigned char m_hashPolicy;
    unsigned char m_pad02[2];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
};

struct BSTDefaultScatterTable_BSFixedString_NiAVObject_ptr
{
    ScatterKernel m_kernel;
    unsigned char m_heap[7];
    unsigned char m_pad1f;
    void* pTable;
};

class NiDefaultAVObjectPalette : public NiObject
{
public:
    static NiObject* CreateObject();
    virtual ~NiDefaultAVObjectPalette();

private:
    __declspec(nothrow) __forceinline NiDefaultAVObjectPalette()
    {
        void* table;
        unsigned int size = 1;
        int countdown = 0x1f;
        do
        {
            if (countdown-- == 0)
                break;
            size += size;
        } while (size < 0x25);

        m_table.m_kernel.uiSize = size;
        m_table.m_kernel.uiFree = size;
        m_table.m_kernel.pTerminator = BSTScatterTableKernel_deadbeef_BSFixedString_NiAVObject;
        m_table.m_kernel.uiLastFree = size;

        table = MemoryManager::Instance().Allocate((size_t)size * 24, 0, false);
        m_table.pTable = table;
        if (table != nullptr && m_table.m_kernel.uiSize != 0)
        {
            ScatterEntry* entry = reinterpret_cast<ScatterEntry*>(
                reinterpret_cast<char*>(table) + 0x10);
            unsigned int i = m_table.m_kernel.uiSize;
            while (i-- != 0)
            {
                entry->m_next = nullptr;
                ++entry;
            }
        }

        m_pkScene = nullptr;
        NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(this);
    }

    unsigned char m_hashTraits[8];
    BSTDefaultScatterTable_BSFixedString_NiAVObject_ptr m_table;
    NiAVObject* m_pkScene;
};

// src: PC_PDB_2019 0x141bc0520
NiObject* NiDefaultAVObjectPalette::CreateObject()
{
    AutoMemContext context(kDefaultAVObjectPalette);
    return new NiDefaultAVObjectPalette;
}
}   // namespace ns_NiDefaultAVObjectPalette_CreateObject

// @f4 0x141bc08a0  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:291
namespace ns_NiDefaultAVObjectPalette_ResetAndFillFromScenegraph {
struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct EntryPool;
struct NiDefaultAVObjectPalette
{
    void* owner;
    void* allocator;
    Entry* chainEnd;
    uint32_t allocationPolicy;
    uint32_t m_kHash_uiSize;
    uint32_t m_kHash_uiFree;
    uint32_t m_kHash_uiLastFree;
    void* m_kHash_pTerminator;
    void* valuePolicy;
    Entry* m_kHash_pTable;
    EntryPool* m_pkScene;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_NiAVObject(Entry* entry, void** value);
void BSFixedString_dtor(Entry* entry);
void RecurseAndAddObjectsToPalette_NiAVObject_NiDefaultAVObjectPalette(EntryPool* pool, NiDefaultAVObjectPalette* table);

void NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(NiDefaultAVObjectPalette* table)
{
    if (table->m_pkScene)
    {
        Entry* entry = table->m_kHash_pTable;
        if (entry)
        {
            uint32_t remaining = table->m_kHash_uiSize;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_NiAVObject(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            }
        }
        else
        {
            table->m_kHash_uiSize = 0;
        }
        const uint32_t capacity = table->m_kHash_uiSize;
        uint32_t& freeCount = table->m_kHash_uiFree;
        uint32_t& freeHint = table->m_kHash_uiLastFree;
        freeCount = capacity;
        freeHint = capacity;
        RecurseAndAddObjectsToPalette_NiAVObject_NiDefaultAVObjectPalette(table->m_pkScene, table);
    }
}
}   // namespace ns_NiDefaultAVObjectPalette_ResetAndFillFromScenegraph

// @f4 0x141bc0930  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:305
namespace ns_NiDefaultAVObjectPalette_GetObjectCount {
struct NiDefaultAVObjectPalette {
    char m_pad_0x0[0x1c];
    int m_kHash_uiSize;
    int m_kHash_uiFree;
    int GetObjectCount();
};
int NiDefaultAVObjectPalette::GetObjectCount() { return m_kHash_uiSize - m_kHash_uiFree; }
}   // namespace ns_NiDefaultAVObjectPalette_GetObjectCount

// @f4 0x141bc0940  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:81
namespace ns_CreateNS_NiDefaultAVObjectPalette_Create {
void NiDefaultAVObjectPalette_CreateObject();

void CreateNS_NiDefaultAVObjectPalette_Create(void)
{
    NiDefaultAVObjectPalette_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiDefaultAVObjectPalette_Create

// @f4 0x141bc0950  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableEntry*, unsigned int, const BSFixedString&, BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::AlwaysMatchExtractValueFunctor&);

// @f4 0x141bc0a60  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableEntry*, unsigned int, const BSFixedString&, NiAVObject*&) const;

// @f4 0x141bc0ad0  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableBase::KillTable(void (&)(const BSFixedString&, NiAVObject* const&), bool);

// @f4 0x141bc0b90  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<BSFixedString, char const*>::TableBase::KillTable(void (&)(const BSFixedString&, const char* const&), bool);

// @f4 0x141bc0c50  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableEntry*, unsigned int, const BSFixedString&, NiAVObject* const&, BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141bc0dc0  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BSFixedString, char const*>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedString, char const*>::TableEntry*, unsigned int, const BSFixedString&, const char* const&, BSTDefaultScatterTable<BSFixedString, char const*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141bc0f30  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableBase::SetAtImpl(const BSFixedString&, NiAVObject* const&, BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141bc0fc0  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BSFixedString, char const*>::TableBase::SetAtImpl(const BSFixedString&, const char* const&, BSTDefaultScatterTable<BSFixedString, char const*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141bc1050  bscore/BSTScatterTable.h:1679
template BSTDefaultScatterTable<BSFixedString, NiAVObject*>::BSTDefaultScatterTable(unsigned int);

// @f4 0x141bc1090  bscore/bsthashmap.h:455
template BSTHashMap<BSFixedString, NiAVObject*>::BSTHashMap(unsigned int);

// @f4 0x141bc10d0  bscore/bsthashmap.h:153
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiAVObject*, BSTDefaultScatterTable<BSFixedString, NiAVObject*>>>::BSTHashMapBase(unsigned int);

// @f4 0x141bc1110  bscore/BSTScatterTable.h:1593
template BSTScatterTable<BSFixedString, NiAVObject*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable(unsigned int);

// @f4 0x141bc1150  bscore/BSTScatterTable.h:1012
template BSTScatterTableBase<BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableTraits>::BSTScatterTableBase(unsigned int);

// @f4 0x141bc1250  bscore/BSTScatterTable.h:1611
template BSTScatterTableDefaultKVStorage<BSFixedString, char const*>::BSTScatterTableDefaultKVStorage(const BSFixedString&, const char* const&);

// @f4 0x141bc1280  bscore/BSTScatterTable.h:70
template BSTScatterTableEntry<BSFixedString, char const*, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry*, const BSFixedString&, const char* const&);

// @f4 0x141bc13e0  gamebryo/corelibs/nimain/NiAVObjectPalette.h:31
namespace ns_NiAVObjectPalette_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiAVObjectPalette_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiAVObjectPalette_ctor();
};
// Base class constructor.
void NiObject_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiAVObjectPalette_ctor()
{
    NiObject_ctor(this);
    vftable = NiAVObjectPalette_vftable;
    return this;
}
}   // namespace ns_NiAVObjectPalette_ctor

// @f4 0x141bc1410  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.inl:18
namespace ns_NiDefaultAVObjectPalette_ctor {
struct NiDefaultAVObjectPalette;

struct Member18_Object
{
	char data[0x28];
};

struct NiDefaultAVObjectPalette
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
	unsigned __int64 m_pkScene;
};

extern void* NiDefaultAVObjectPalette_vftable[];
void NiObject_ctor();
void BSTScatterTableBase_ctor_NiAVObject_BSTScatterTableHeapAllocator(void*, unsigned int);
void NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(NiDefaultAVObjectPalette*);

NiDefaultAVObjectPalette* NiDefaultAVObjectPalette_ctor(NiDefaultAVObjectPalette* apThis, unsigned __int64 pkScene, unsigned int uiHashSize)
{
	NiObject_ctor();
	apThis->pVtable = NiDefaultAVObjectPalette_vftable;
	BSTScatterTableBase_ctor_NiAVObject_BSTScatterTableHeapAllocator(&apThis->k18, (unsigned int)uiHashSize);
	apThis->m_pkScene = pkScene;
	NiDefaultAVObjectPalette_ResetAndFillFromScenegraph(apThis);
	return apThis;
}
}   // namespace ns_NiDefaultAVObjectPalette_ctor

// @f4 0x141bc14f0  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableBase::~BSTScatterTableBase();

// @f4 0x141bc15c0  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<BSFixedString, char const*>::TableBase::~BSTScatterTableBase();

// @f4 0x141bc1820
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_char {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_char(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_char

// @f4 0x141bc1880
namespace ns_NiAVObjectPalette_scalar_deleting_dtor {
extern volatile long NiRefObject_ms_uiObjects;
extern const void* const NiRefObject_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiAVObjectPalette; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiAVObjectPalette(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiAVObjectPalette_scalar_deleting_dtor

// @f4 0x141bc18e0
namespace ns_NiDefaultAVObjectPalette_scalar_deleting_dtor {
struct NiDefaultAVObjectPalette;

struct NiDefaultAVObjectPalette
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char NiDefaultAVObjectPalette_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTScatterTableBase_dtor_BSFixedString_NiAVObject(void*, int);

void* NiDefaultAVObjectPalette_scalar_deleting_dtor(NiDefaultAVObjectPalette* apArg1, int apArg2)
{
    apArg1->m0 = NiDefaultAVObjectPalette_vftable;
    BSTScatterTableBase_dtor_BSFixedString_NiAVObject(&apArg1->m18, apArg2);
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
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
}   // namespace ns_NiDefaultAVObjectPalette_scalar_deleting_dtor

// @f4 0x141bc1960  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BSFixedString, NiAVObject*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x141bc19b0  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BSFixedString, char const*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, char const*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x141bc1b30  bscore/BSTScatterTable.h:209
template void BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::ConstructEntry(BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableEntry*, BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableEntry*, const BSFixedString&, NiAVObject* const&);

// @f4 0x141bc1b80  bscore/BSTScatterTable.h:209
template void BSTDefaultScatterTable<BSFixedString, char const*>::TableKernel::ConstructEntry(BSTDefaultScatterTable<BSFixedString, char const*>::TableEntry*, BSTDefaultScatterTable<BSFixedString, char const*>::TableEntry*, const BSFixedString&, const char* const&);

// @f4 0x141bc1bd0  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, NiAVObject*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x141bc1c10  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, char const*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, char const*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x141bc1d30  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.inl:28
namespace ns_NiDefaultAVObjectPalette_GetAVObject {
namespace BSStringPool { struct Entry; }
namespace BSCRC32 { void GenerateCRC(uint32_t&, uint64_t, uint32_t); }

struct BSTScatterTableEntry_BSFixedString_NiAVObject_ptr
{
    BSFixedString Key;
    NiAVObject* Value;
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pNext;
};

struct BSTHashMap_BSFixedString_NiAVObject_ptr_BSTDefaultScatterTable
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pTerminator;
    uint64_t unk20;
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pTable;

    const BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* GetAt(const BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* table, uint32_t hash, const BSFixedString& key) const
    {
        const BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* result = 0;
        if (table) {
            const BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* entry = &table[hash & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key.pData == key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }
};

class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    virtual NiAVObject* GetAVObject(const BSFixedString& arName);
    BSTHashMap_BSFixedString_NiAVObject_ptr_BSTDefaultScatterTable m_kHash;
    NiAVObject* m_pkScene;
};

// src: PC_PDB_2019 0x141bc1d30
NiAVObject* NiDefaultAVObjectPalette::GetAVObject(const BSFixedString& arName)
{
    NiAVObject* result = 0;
    if (arName.QString()) {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(arName.pData), 0);
        const BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* entry = m_kHash.GetAt(m_kHash.pTable, hash, arName);
        if (entry)
            result = entry->Value;
    }
    return result;
}
}   // namespace ns_NiDefaultAVObjectPalette_GetAVObject

// @f4 0x141bc1dd0  bscore/bsthashmap.h:388
namespace ns_BSTHashMapBase_GetAt_NiAVObject_BSTScatterTableHeapAllocator {
void BSFixedString_operator_assign(void* source, void* target);

struct BSTScatterTableEntry_BSFixedString_NiAVObject_ptr
{
    uint8_t unknown000[8];
    void* Value;
};

struct BSTScatterTableBase_ConstIterator
{
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pCurr;
};

void BSTHashMapBase_GetAt_NiAVObject_BSTScatterTableHeapAllocator(void* object, BSTScatterTableBase_ConstIterator* aWhere, void* aKey, void** aValue)
{
    if (aWhere->pCurr != NULL)
    {
        BSFixedString_operator_assign(aKey, aWhere->pCurr);
        *aValue = aWhere->pCurr->Value;
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_NiAVObject_BSTScatterTableHeapAllocator

// @f4 0x141bc1e20  bscore/bsthashmap.h:388
namespace ns_BSTHashMapBase_GetAt_char_BSTScatterTableHeapAllocator {
void BSFixedString_operator_assign(void* source, void* target);

struct BSTScatterTableEntry_BSFixedString_char_ptr
{
    uint8_t unknown000[8];
    void* Value;
};

struct BSTScatterTableBase_ConstIterator
{
    BSTScatterTableEntry_BSFixedString_char_ptr* pCurr;
};

void BSTHashMapBase_GetAt_char_BSTScatterTableHeapAllocator(void* object, BSTScatterTableBase_ConstIterator* aWhere, void* aKey, void** aValue)
{
    if (aWhere->pCurr != NULL)
    {
        BSFixedString_operator_assign(aKey, aWhere->pCurr);
        *aValue = aWhere->pCurr->Value;
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_char_BSTScatterTableHeapAllocator

// @f4 0x141bc1e60  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableEntry* BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableEntry*, unsigned int, const BSFixedString&) const;

// @f4 0x141bc1ec0  bscore/BSTScatterTable.h:1406
namespace ns_BSTScatterTableBase_GetAtImpl_NiAVObject_ConstIterator {
void BSFixedString_operator_assign(void* source, void* target);

struct BSTScatterTableEntry_BSFixedString_NiAVObject_ptr
{
    uint8_t unknown000[8];
    void* Value;
};

struct BSTScatterTableBase_ConstIterator
{
    BSTScatterTableEntry_BSFixedString_NiAVObject_ptr* pCurr;
};

void BSTScatterTableBase_GetAtImpl_NiAVObject_ConstIterator(void* object, BSTScatterTableBase_ConstIterator* aWhere, void* aKey, void** aValue)
{
    if (aWhere->pCurr != NULL)
    {
        BSFixedString_operator_assign(aKey, aWhere->pCurr);
        *aValue = aWhere->pCurr->Value;
    }
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiAVObject_ConstIterator

// @f4 0x141bc1f00  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableBase::GetAtImpl(const BSFixedString&, NiAVObject*&) const;

// @f4 0x141bc1fa0  bscore/BSTScatterTable.h:1406
namespace ns_BSTScatterTableBase_GetAtImpl_char_ConstIterator {
void BSFixedString_operator_assign(void* source, void* target);

struct BSTScatterTableEntry_BSFixedString_char_ptr
{
    uint8_t unknown000[8];
    void* Value;
};

struct BSTScatterTableBase_ConstIterator
{
    BSTScatterTableEntry_BSFixedString_char_ptr* pCurr;
};

void BSTScatterTableBase_GetAtImpl_char_ConstIterator(void* object, BSTScatterTableBase_ConstIterator* aWhere, void* aKey, void** aValue)
{
    if (aWhere->pCurr != NULL)
    {
        BSFixedString_operator_assign(aKey, aWhere->pCurr);
        *aValue = aWhere->pCurr->Value;
    }
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_char_ConstIterator

// @f4 0x141bc1fe0  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableEntry* BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableEntry*);

// @f4 0x141bc2040  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BSFixedString, char const*>::TableEntry* BSTDefaultScatterTable<BSFixedString, char const*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BSFixedString, char const*>::TableEntry*);

// @f4 0x141bc20e0  gamebryo/corelibs/nimain/NiAVObjectPalette.h:25
namespace ns_NiAVObjectPalette_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiAVObjectPalette_ms_RTTI;

class NiAVObjectPalette {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAVObjectPalette::GetRTTI() const
{
    return &NiAVObjectPalette_ms_RTTI;
}
}   // namespace ns_NiAVObjectPalette_GetRTTI

// @f4 0x141bc20f0  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.h:42
namespace ns_NiDefaultAVObjectPalette_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiDefaultAVObjectPalette_ms_RTTI;

class NiDefaultAVObjectPalette {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiDefaultAVObjectPalette::GetRTTI() const
{
    return &NiDefaultAVObjectPalette_ms_RTTI;
}
}   // namespace ns_NiDefaultAVObjectPalette_GetRTTI

// @f4 0x141bc2100  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.inl:56
namespace ns_NiDefaultAVObjectPalette_GetScene {
struct NiDefaultAVObjectPalette {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t m_kHash_pTerminator;
    uint64_t unk30;
    uint64_t m_kHash_pTable;
    NiAVObject* m_pkScene;
};

NiAVObject* NiDefaultAVObjectPalette_GetScene(NiDefaultAVObjectPalette* self) {
    return self->m_pkScene;
}
}   // namespace ns_NiDefaultAVObjectPalette_GetScene

// @f4 0x141bc2110  bscore/BSTScatterTable.h:217
template BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableEntry* BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::HashToEntry(BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableEntry*, unsigned int);

// @f4 0x141bc2130  bscore/BSTScatterTable.h:215
template const BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableEntry* BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::HashToEntry(const BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableEntry*, unsigned int) const;

// @f4 0x141bc2150  bscore/BSTScatterTable.h:217
template BSTDefaultScatterTable<BSFixedString, char const*>::TableEntry* BSTDefaultScatterTable<BSFixedString, char const*>::TableKernel::HashToEntry(BSTDefaultScatterTable<BSFixedString, char const*>::TableEntry*, unsigned int);

// @f4 0x141bc2170  bscore/BSTScatterTable.h:213
template unsigned int BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::HashToIndex(unsigned int) const;

// @f4 0x141bc2180  bscore/BSTScatterTable.h:213
template unsigned int BSTDefaultScatterTable<BSFixedString, char const*>::TableKernel::HashToIndex(unsigned int) const;

// @f4 0x141bc2190  bscore/BSTScatterTable.h:701
template void BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::InitializeTable(BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableEntry*);

// @f4 0x141bc21b0  bscore/BSTScatterTable.h:701
template void BSTDefaultScatterTable<BSFixedString, char const*>::TableKernel::InitializeTable(BSTDefaultScatterTable<BSFixedString, char const*>::TableEntry*);

// @f4 0x141bc21d0  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::NoOpFunctor(const BSFixedString&, NiAVObject* const&);

// @f4 0x141bc21e0  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<BSFixedString, char const*>::TableKernel::NoOpFunctor(const BSFixedString&, const char* const&);

// @f4 0x141bc21f0  bscore/BSTScatterTable.h:1615
template const BSFixedString& BSTScatterTableDefaultKVStorage<BSFixedString, char const*>::QKey() const;

// @f4 0x141bc2200  bscore/BSTScatterTable.h:77
template const BSFixedString& BSTScatterTableEntry<BSFixedString, char const*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x141bc2210  bscore/bsthashmap.h:309
template unsigned int BSTHashMap<BSFixedString, NiAVObject*>::MapBase::QSize() const;

// @f4 0x141bc2220  bscore/BSTScatterTable.h:1243
template unsigned int BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableBase::QSizeImpl() const;

// @f4 0x141bc2230  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableEntry* BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::QTerminatorAddr();

// @f4 0x141bc2240  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<BSFixedString, char const*>::TableEntry* BSTDefaultScatterTable<BSFixedString, char const*>::TableKernel::QTerminatorAddr();

// @f4 0x141bc2250  bscore/BSTScatterTable.h:1616
template const char* const& BSTScatterTableDefaultKVStorage<BSFixedString, char const*>::QValue() const;

// @f4 0x141bc2260  bscore/BSTScatterTable.h:78
template const char* const& BSTScatterTableEntry<BSFixedString, char const*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x141bc2270  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableBase::Rehash();

// @f4 0x141bc2380  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BSFixedString, char const*>::TableBase::Rehash();

// @f4 0x141bc2490  bscore/bsthashmap.h:228
template bool BSTHashMap<BSFixedString, NiAVObject*>::MapBase::RemoveAt(const BSFixedString&, NiAVObject*&);

// @f4 0x141bc24f0  bscore/BSTScatterTable.h:681
template bool BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::RemoveAt(BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableEntry*, unsigned int, const BSFixedString&, NiAVObject*&);

// @f4 0x141bc2520  bscore/BSTScatterTable.h:1150
template bool BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableBase::RemoveAtImpl(const BSFixedString&, NiAVObject*&);

// @f4 0x141bc2580  gamebryo/corelibs/nimain/NiAVObjectPalette.h:39


void NiAVObjectPalette::ResetAndFillFromScenegraph()
{
}


// @f4 0x141bc2590  bscore/BSTScatterTable.h:151
template unsigned int BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::RoundUp(unsigned int);

// @f4 0x141bc25c0  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.inl:39
namespace ns_NiDefaultAVObjectPalette_SetAVObject {

void BSCRC32_GenerateCRC_uint64(uint32_t& ruiCRC, uint64_t auiValue, uint32_t auiSeed);


// Receives the value an erased entry held.
struct PreviousValueReceiver
{
    NiAVObject** ppPrevious;
};


class ScatterTableKernel;

bool BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchExtractValueFunctor(ScatterTableKernel* apTable, ScatterTableEntry* apEntries, uint32_t auiHash, const BSFixedString& arKey,
                   PreviousValueReceiver& arPrevious);
bool BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_NoOpPreviousValueFunctor(ScatterTableKernel* apTable, ScatterTableEntry* apEntries, uint32_t auiHash, const BSFixedString& arKey,
                   NiAVObject* const& arValue, NoOpPreviousValueFunctor& arPrevious);
void BSTScatterTableBase_Rehash_BSFixedString_NiAVObject(ScatterTableKernel* apTable);

class ScatterTableKernel
{
public:
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterTableEntry* pSentinel;
    void* pAllocatorReserved;
    ScatterTableEntry* pEntries;

    static uint32_t CalculateHash(const BSFixedString& arKey)
    {
        uint32_t uiHash;
        BSCRC32_GenerateCRC_uint64(uiHash, reinterpret_cast<uint64_t>(arKey.pData), 0);
        return uiHash;
    }

    bool Remove(const BSFixedString& arKey, NiAVObject*& arPrevious)
    {
        uint32_t uiHash = CalculateHash(arKey);
        PreviousValueReceiver kReceiver = {&arPrevious};
        return BSTScatterTableKernel_ConditionalRemoveAt_BSFixedString_NiAVObject_AlwaysMatchExtractValueFunctor(this, pEntries, uiHash, arKey, kReceiver);
    }

    void SetAt(const BSFixedString& arKey, NiAVObject* const& arValue)
    {
        uint32_t uiHash = CalculateHash(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_NoOpPreviousValueFunctor(this, pEntries, uiHash, arKey, arValue, kFunctor))
        {
            BSTScatterTableBase_Rehash_BSFixedString_NiAVObject(this);
        }
    }
};

class BSTHashMap
{
public:
    void* pVTable;
    ScatterTableKernel kTable;
};

class NiDefaultAVObjectPalette
{
public:
    virtual void SetAVObject(BSFixedString const& arName, NiAVObject* pkObj);

    void* pReserved08;
    BSTHashMap m_kHash;
    NiAVObject* m_pkScene;
};

// src: PC_PDB_2019 0x141bc25c0
void NiDefaultAVObjectPalette::SetAVObject(BSFixedString const& arName, NiAVObject* pkObj)
{
    if (!pkObj)
    {
        m_kHash.kTable.Remove(arName, pkObj);
    }
    else
    {
        ScatterTableKernel& rTable = m_kHash.kTable;
        uint32_t uiHash = ScatterTableKernel::CalculateHash(arName);
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt_BSFixedString_NiAVObject_NoOpPreviousValueFunctor(&rTable, rTable.pEntries, uiHash, arName, pkObj, kFunctor))
        {
            BSTScatterTableBase_Rehash_BSFixedString_NiAVObject(&rTable);
        }
    }
}
}   // namespace ns_NiDefaultAVObjectPalette_SetAVObject

// @f4 0x141bc26d0  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableEntry*);

// @f4 0x141bc2820  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BSFixedString, char const*>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedString, char const*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BSFixedString, char const*>::TableEntry*);

// @f4 0x141bc2970  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableBase::SetAtImpl(const BSFixedString&, NiAVObject* const&);

// @f4 0x141bc2a00  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BSFixedString, char const*>::TableBase::SetAtImpl(const BSFixedString&, const char* const&);

// @f4 0x141bc2a90  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.inl:51

void NiDefaultAVObjectPalette_SetScene(NiDefaultAVObjectPalette* self, NiAVObject* value) {
    self->m_pkScene = value;
}

// @f4 0x141bc2aa0  bscore/BSTScatterTable.h:221
template void BSTDefaultScatterTable<BSFixedString, NiAVObject*>::TableKernel::SetTableCounters(unsigned int);

// @f4 0x141bc2ab0  bscore/BSTScatterTable.h:221
template void BSTDefaultScatterTable<BSFixedString, char const*>::TableKernel::SetTableCounters(unsigned int);

// @f4 0x141bc2ac0  bscore/BSTScatterTable.h:1617
template void BSTScatterTableDefaultKVStorage<BSFixedString, char const*>::SetValue(const char* const&);

// @f4 0x141bc2ad0  bscore/BSTScatterTable.h:79
template void BSTScatterTableEntry<BSFixedString, char const*, BSTScatterTableDefaultKVStorage>::SetValue(const char* const&);

// @f4 0x142aef4a0  gamebryo/corelibs/nimain/NiDefaultAVObjectPalette.cpp:25
namespace ns_init_NiDefaultAVObjectPalette_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiDefaultAVObjectPalette_ms_RTTI;
extern TypeInfo NiAVObjectPalette_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiDefaultAVObjectPalette type by name.  src: STRING "NiDefaultAVObjectPalette"
void init_NiDefaultAVObjectPalette_ms_RTTI()
{
    NiRTTI_ctor(&NiDefaultAVObjectPalette_ms_RTTI, "NiDefaultAVObjectPalette", &NiAVObjectPalette_ms_RTTI);
}
}   // namespace ns_init_NiDefaultAVObjectPalette_ms_RTTI
