// Functions of Scaleform/gfx/GFx_Resource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x142127000
namespace ns_Scaleform_GFx_ResourceFileInfo_ctor_Scaleform_GFx_ResourceFileInfo {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

extern unsigned char Scaleform_GFx_ResourceFileInfo_vftable[];
void Scaleform_String_ctor_Scaleform_String(void*, void*);

void* Scaleform_GFx_ResourceFileInfo_ctor_Scaleform_GFx_ResourceFileInfo(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = 1;
    apArg1->m0 = Scaleform_GFx_ResourceFileInfo_vftable;
    Scaleform_String_ctor_Scaleform_String(&apArg1->m20, &apArg2->m20);
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceFileInfo_ctor_Scaleform_GFx_ResourceFileInfo

// @f4 0x142127050
namespace ns_Scaleform_GFx_ResourceFileInfo_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

extern unsigned char Scaleform_GFx_ResourceFileInfo_vftable[];
void Scaleform_String_ctor_void(void*);

void* Scaleform_GFx_ResourceFileInfo_ctor_void(Object* apArg1)
{
    apArg1->m8 = 1;
    apArg1->m0 = Scaleform_GFx_ResourceFileInfo_vftable;
    Scaleform_String_ctor_void(&apArg1->m20);
    apArg1->m10 = 1;
    apArg1->m18 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceFileInfo_ctor_void

// @f4 0x142127090
namespace ns_Scaleform_GFx_ResourceKey_ctor_Scaleform_GFx_ResourceKey {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(void*);
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void* Scaleform_GFx_ResourceKey_ctor_Scaleform_GFx_ResourceKey(Object3* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        apArg2->m0->vf1(apArg2->m8);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceKey_ctor_Scaleform_GFx_ResourceKey

// @f4 0x1421270d0
namespace ns_Scaleform_GFx_ResourceKey_ctor_Scaleform_GFx_ResourceKey_KeyInterface_void {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*, void*);
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void* Scaleform_GFx_ResourceKey_ctor_Scaleform_GFx_ResourceKey_KeyInterface_void(Object2* apArg1, Object* apArg2, void* apArg3)
{
    if (apArg2 != 0)
    {
        apArg2->vf1(apArg3, apArg3);
    }
    apArg1->m8 = apArg3;
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceKey_ctor_Scaleform_GFx_ResourceKey_KeyInterface_void

// @f4 0x142127120
namespace ns_Scaleform_GFx_ResourceKey_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_GFx_ResourceKey_ctor_void(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceKey_ctor_void

// @f4 0x142127130
namespace ns_Scaleform_GFx_ResourceLib_ctor {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x142127130 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_GFx_ResourceLib_vftable[];
uint8_t* Scaleform_GFx_ResourceWeakLib_ctor(uint8_t*, uint8_t*);

struct Vol_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

struct Vol_18_uint64_t
{
    uint8_t pad0[0x18];
    uint64_t volatile f;
};

struct Vol_20_uint8_t
{
    uint8_t pad0[0x20];
    uint8_t volatile f;
};

uint64_t Scaleform_GFx_ResourceLib_ctor(uint8_t* a0, uint8_t a1)
{
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint8_t* r4;
    *(uint64_t*)(a0) = (uint64_t)Scaleform_RefCountImplCore_vftable;
    ((Vol_8_uint32_t*)(a0))->f = 1;
    *(uint64_t*)(a0) = (uint64_t)Scaleform_GFx_ResourceLib_vftable;
    ((Vol_18_uint64_t*)(a0))->f = (uint64_t)0;
    ((Vol_20_uint8_t*)(a0))->f = a1;
    t0 = Scaleform_Memory_pGlobalHeap;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, 0x50, 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        r4 = Scaleform_GFx_ResourceWeakLib_ctor((uint8_t*)r2, a0);
        *(uint64_t*)(a0 + 0x10) = (uint64_t)r4;
        return (uint64_t)a0;
    } else {
        *(uint64_t*)(a0 + 0x10) = (uint64_t)0;
        return (uint64_t)a0;
    }
}
}   // namespace ns_Scaleform_GFx_ResourceLib_ctor

// @f4 0x1421272a0
namespace ns_Scaleform_GFx_ResourceWeakLib_ctor {
// src: PC_PDB_2019 0x1421272a0 (Scaleform/GFx/GFx_Resource.cpp)

// Scaleform::GFx::ResourceWeakLib's virtual function table (no name in the shared map).
extern const void* const Scaleform_GFx_ResourceWeakLib_vftable[];
// The name of the image heap: "_ResourceLib_Images".
extern const char string_2448[];

namespace Scaleform {

typedef size_t UPInt;

// src: Scaleform (Lock)
class Lock
{
public:
    Lock(unsigned spinCount = 0);

    void* cs[5];
};

// src: Scaleform (MemoryHeap, reduced to the virtual functions used here)
class MemoryHeap
{
public:
    enum HeapFlags
    {
        Heap_FixedGranularity = 0x4,
        Heap_UserDebug = 0x1000
    };

    struct HeapDesc
    {
        HeapDesc(unsigned flags = 0, UPInt minAlign = 16, UPInt granularity = 8 * 1024,
                 UPInt reserve = 0, UPInt threshold = ~UPInt(0), UPInt limit = 0,
                 UPInt heapId = 0, UPInt arena = 0)
        {
            Arena = arena;
            Flags = flags;
            MinAlign = minAlign;
            Granularity = granularity;
            Reserve = reserve;
            Threshold = threshold;
            Limit = limit;
            HeapId = heapId;
        }

        unsigned Flags;
        UPInt    MinAlign;
        UPInt    Granularity;
        UPInt    Reserve;
        UPInt    Threshold;
        UPInt    Limit;
        UPInt    HeapId;
        UPInt    Arena;
    };

    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(void* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

// src: Scaleform (HeapId)
enum HeapId
{
    HeapId_Images = 5
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

// src: Scaleform (Ptr<C>, reduced)
template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}

    // Takes over the reference the object comes with.
    const Ptr<C>& operator=(C& robj)
    {
        if (pObject)
            pObject->Release();
        pObject = &robj;
        return *this;
    }

    C* pObject;
};

// src: Scaleform (RefCountImplCore)
class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

    volatile int RefCount;      // 08
};

namespace GFx {

class ResourceWeakLib;

// src: PC_PDB_2019 (Scaleform::GFx::ResourceLib)
class ResourceLib : public RefCountImplCore
{
public:
    bool IsDebugHeap() const { return DebugFlag; }

    ResourceWeakLib* pWeakLib;  // 10
    void* PinSet;               // 18
    bool DebugFlag;             // 20
};

// src: PC_PDB_2019 (Scaleform::GFx::ResourceLibBase)
class __declspec(novtable) ResourceLibBase : public RefCountImplCore
{
public:
    // The derived library passes its own vtable.
    ResourceLibBase(const void* const* apVtable) { *reinterpret_cast<const void* const**>(this) = apVtable; }
};

// src: PC_PDB_2019 (HashSet: a single table pointer)
class ResourceNodeHashSet
{
public:
    ResourceNodeHashSet() : pTable(0) {}

    void* pTable;
};

// src: PC_PDB_2019 (Scaleform::GFx::ResourceWeakLib)
class __declspec(novtable) ResourceWeakLib : public ResourceLibBase
{
public:
    ResourceWeakLib(ResourceLib* pstrongLib) throw();

    ResourceLib* pStrongLib;            // 10
    Lock ResourceLock;                  // 18
    ResourceNodeHashSet Resources;      // 40
    Ptr<MemoryHeap> pImageHeap;         // 48
};

ResourceWeakLib::ResourceWeakLib(ResourceLib* pstrongLib) throw()
    : ResourceLibBase(Scaleform_GFx_ResourceWeakLib_vftable)
{
    pStrongLib = pstrongLib;

    unsigned flags = (pstrongLib && pstrongLib->IsDebugHeap()) ? MemoryHeap::Heap_UserDebug : 0;
    MemoryHeap::HeapDesc desc(flags | MemoryHeap::Heap_FixedGranularity, 64, 4096);
    desc.HeapId = HeapId_Images;
    pImageHeap = *Scaleform_Memory_pGlobalHeap->CreateHeap(string_2448, desc);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ResourceWeakLib_ctor

// @f4 0x142127380
namespace ns_Scaleform_HashSet_dtor_GFx_Resource {
struct Entry
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Entry entries[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSet_dtor_GFx_Resource(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->entries[i].unknown000 != -2)
                object->buffer->entries[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_GFx_Resource

// @f4 0x1421273e0
namespace ns_Scaleform_HashSet_dtor_GFx_Resource_2 {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class Memory
{
public:
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class C, int Id>
struct AllocatorGH {};

template <class C, class H>
struct HashsetCachedEntry
{
    bool IsEmpty() const { return NextInChain == (int64_t)-2; }
    void Clear() { NextInChain = (int64_t)-2; }

    int64_t NextInChain;        // 0x00
    uint64_t HashValue;         // 0x08
    C Value;                    // 0x10
};

namespace GFx {
class ResourceWeakLib
{
public:
    struct ResourceNode
    {
        struct HashOp {};
        void* pLib;
        void* pResource;
    };
};
}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;    // 0x00
        uint64_t SizeMask;      // 0x08
    };

    Entry& E(uint64_t index) const { return *(Entry*)((char*)pTable + sizeof(TableType) + index * sizeof(Entry)); }

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    ~HashSet();
};

typedef GFx::ResourceWeakLib::ResourceNode Node;
typedef GFx::ResourceWeakLib::ResourceNode::HashOp NodeHash;

// src: PC_PDB_2019 0x1421273e0
template <>
HashSet<Node, NodeHash, NodeHash, AllocatorGH<Node, 2>, HashsetCachedEntry<Node, NodeHash> >::~HashSet()
{
    if (pTable)
    {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            HashsetCachedEntry<Node, NodeHash>* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        Memory::Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace ns_Scaleform_HashSet_dtor_GFx_Resource_2

// @f4 0x142127440
namespace ns_Scaleform_HashSetBase_dtor_GFx_Resource {
struct Entry
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Entry entries[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor_GFx_Resource(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->entries[i].unknown000 != -2)
                object->buffer->entries[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_GFx_Resource

// @f4 0x1421274a0
namespace ns_Scaleform_HashSetBase_dtor_GFx_Resource_2 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

namespace GFx
{
namespace ResourceWeakLib
{
struct ResourceNode
{
    struct HashOp;

    void* m_links[2];
};
}
}

template <class Node, class Hash>
class HashsetCachedEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase();
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef Scaleform::GFx::ResourceWeakLib::ResourceNode ResourceNode;
typedef ResourceNode::HashOp ResourceHashOp;
typedef HashsetCachedEntry<ResourceNode, ResourceHashOp> ResourceEntry;

// src: PC_PDB_2019 0x1421274a0
template <>
HashSetBase<ResourceNode, ResourceHashOp, ResourceHashOp,
             AllocatorGH<ResourceNode, 2>, ResourceEntry>::~HashSetBase()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ResourceNode, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_dtor_GFx_Resource_2

// @f4 0x142127500
namespace ns_Scaleform_HashSetUncached_dtor {
struct Entry
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Entry entries[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetUncached_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->entries[i].unknown000 != -2)
                object->buffer->entries[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetUncached_dtor

// @f4 0x1421275e0
namespace ns_Scaleform_GFx_ResourceFileInfo_dtor {
struct RefCountedBlock
{
    uint64_t unk00;
    long refCount;
};

struct Owner
{
    uint8_t unk00[0x20];
    uintptr_t block;
};

struct Object_1421275e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern Object_1421275e0* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountNTSImplCore_dtor(Owner* owner);

void Scaleform_GFx_ResourceFileInfo_dtor(Owner* owner)
{
    RefCountedBlock* block = (RefCountedBlock*)(owner->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->unk60(block);
    Scaleform_RefCountNTSImplCore_dtor(owner);
}
}   // namespace ns_Scaleform_GFx_ResourceFileInfo_dtor

// @f4 0x142127620
namespace ns_Scaleform_GFx_ResourceLib_dtor {
struct Object_1421275e0;

class Manager
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern Object_1421275e0* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    int64_t key;
    uint64_t unk08;
};

struct Table
{
    uint64_t unk00;
    uint64_t lastIndex;
    TableEntry entries[1];
};

struct TableRef
{
    Table* table;

    void Clear()
    {
        if (table)
        {
            uint64_t last = table->lastIndex;
            for (uint64_t index = 0; index <= last; ++index)
            {
                TableEntry* entries = table->entries;
                if (entries[index].key != -2)
                    entries[index].key = -2;
            }
            if (table)
                ((Manager*)(*reinterpret_cast<void**>(&Scaleform_Memory_pGlobalHeap)))->unk60(table);
            table = 0;
        }
    }
};

struct Object_142127620
{
    const void* vtable;
    uint64_t unk08;
    void* member10;
    TableRef tableRef;
};

extern const char Scaleform_GFx_ResourceLib_vftable;

void Scaleform_GFx_ResourceWeakLib_UnpinAll(void* member);
void Scaleform_RefCountImpl_Release(void* member);
void Scaleform_RefCountImplCore_dtor(void* object);

void Scaleform_GFx_ResourceLib_dtor(Object_142127620* object)
{
    object->vtable = &Scaleform_GFx_ResourceLib_vftable;

    if (object->member10)
    {
        Scaleform_GFx_ResourceWeakLib_UnpinAll(object->member10);
        Scaleform_RefCountImpl_Release(object->member10);
    }

    object->tableRef.Clear();

    Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace ns_Scaleform_GFx_ResourceLib_dtor

// @f4 0x1421276c0
namespace ns_Scaleform_GFx_ResourceLib_ResourceSlot_dtor {
// Scaleform::GFx::ResourceLib::ResourceSlot's virtual table (it has no name in the shared symbol map)
extern const void* const Scaleform_GFx_ResourceLib_ResourceSlot_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // Scaleform's typed atomic operations (SF_Atomic.h): the raw 4-byte operation behind them
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef long T;

        static T ExchangeAdd_NoSync(volatile T* p, T val)
        {
            return _InterlockedExchangeAdd(p, val);
        }
    };

    template <int Size>
    struct AtomicOpsRaw;

    template <>
    struct AtomicOpsRaw<4> : AtomicOpsRaw_4ByteImpl
    {
    };

    // Q14: the value goes to the raw type and back through a union, as the SDK does it; this spelling of the
    // string data's reference drop is what gives the game's choice of the saved registers
    template <class C>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(C)> Ops;
        typedef typename Ops::T T;
        typedef volatile T* PT;

        union C2T_union
        {
            C c;
            T t;
        };

    public:
        static C ExchangeAdd_NoSync(volatile C* p, C val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };

    // Stand-in for Scaleform::MemoryHeap: only the free slot (0x60) is reached here
    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    // Q14: the virtual table pointer is a plain first member, so that ResourceSlot's destructor below can store the
    // table itself; the destructor of the base is called by its address (no name in the shared symbol map)
    class RefCountImplCore
    {
    public:
        void Scaleform_RefCountImplCore_dtor();

        const void* const* vfptr;
        volatile int RefCount;
    };

    class RefCountVImpl
    {
    public:
        // RefCountVImpl::Release (called by its address: no name in the shared symbol map)
        void Scaleform_RefCountImpl_Release();

        const void* const* vfptr;
        volatile int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }

        C* pObject;
    };

    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            void Unlock() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    class String
    {
    public:
        // Q14: the reference count drops through the typed atomic helper; the result tells whether it reached zero
        struct DataDesc
        {
            bool Release()
            {
                return AtomicOps<unsigned long>::ExchangeAdd_NoSync(&RefCount, (unsigned long)-1) - 1 == 0;
            }

            UPInt Size;
            volatile unsigned long RefCount;
        };

        // The two low bits of the data pointer carry the heap type
        DataDesc* GetData() const { return (DataDesc*)(pData & ~(UPInt)3); }

        UPInt pData;
    };

    // Stand-in for Scaleform::Event: only its destructor is reached here (called by its address)
    class Event
    {
    public:
        void Scaleform_Event_dtor();
    };

    template <class T, int SID>
    struct AllocatorGH
    {
    };

    template <class C, class HashF>
    class HashsetCachedEntry
    {
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        template <class K>
        void RemoveAlt(const K& key);

        void* pTable;
    };

    namespace GFx
    {
        class Resource;

        // Stand-in for the library base of a resource: only the release notification (slot 1) is reached here
        class ResourceLibBase
        {
        public:
            virtual void vf00();
            virtual void RemoveResourceOnRelease(Resource* pres);
        };

        class Resource
        {
        public:
            virtual ~Resource();

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    if (pLib)
                    {
                        pLib->RemoveResourceOnRelease(this);
                        pLib = 0;
                    }
                    delete this;
                }
            }

            volatile long RefCount;
            ResourceLibBase* pLib;
        };

        class ResourceKey
        {
        public:
            typedef void* KeyHandle;

            // Stand-in for the key's interface: only the handle release (slot 2) is reached here
            class KeyInterface
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void Release(KeyHandle hdata);
            };

            KeyInterface* pKeyInterface;
            KeyHandle hKeyData;
        };

        class ResourceWeakLib : public RefCountVImpl
        {
        public:
            struct ResourceNode
            {
                struct HashOp
                {
                };
            };

            void* pStrongLib;
            Lock ResourceLock;
            HashSetBase<ResourceNode, ResourceNode::HashOp, ResourceNode::HashOp, AllocatorGH<ResourceNode, 2>, HashsetCachedEntry<ResourceNode, ResourceNode::HashOp> > Resources;
        };

        class ResourceLib
        {
        public:
            enum ResolveState
            {
                RS_Unbound,
                RS_Waiting,
                RS_Available,
                RS_Error
            };

            class ResourceSlot : public RefCountImplCore
            {
            public:
                ~ResourceSlot();

                Ptr<ResourceWeakLib> pLib;
                volatile ResolveState State;
                Resource* volatile pResource;
                ResourceKey Key;
                String ErrorMessage;
                Event ResolveComplete;
            };
        };

        // src: PC_PDB_2019 0x1421276c0
        // Drops the slot's resource or its table entry under the library's lock, then destroys the members in
        // reverse order (event, error message, key, library pointer) and the base.
        ResourceLib::ResourceSlot::~ResourceSlot()
        {
            // Q14: a virtual destructor begins by storing its own virtual table; the table has no name in the
            // shared symbol map, so the destructor is declared without the compiler's own store and writes it itself
            vfptr = Scaleform_GFx_ResourceLib_ResourceSlot_vftable;

            {
                Lock::Locker lock(&pLib->ResourceLock);

                if (State == RS_Unbound)
                {
                    pLib->Resources.RemoveAlt(Key);
                }
                else if (pResource)
                {
                    pResource->Release();
                }

                lock.Unlock();
            }

            ResolveComplete.Scaleform_Event_dtor();

            String::DataDesc* pdesc = ErrorMessage.GetData();
            if (pdesc->Release())
                Scaleform_Memory_pGlobalHeap->Free(pdesc);

            if (Key.pKeyInterface)
                Key.pKeyInterface->Release(Key.hKeyData);

            if (pLib.pObject)
                pLib.pObject->Scaleform_RefCountImpl_Release();

            RefCountImplCore::Scaleform_RefCountImplCore_dtor();
        }
    }
}
}   // namespace ns_Scaleform_GFx_ResourceLib_ResourceSlot_dtor

// @f4 0x142127940
namespace ns_Scaleform_Ptr_Scaleform_MemoryHeap_operator_assign {
struct RefCounted {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
};

struct Holder {
    RefCounted* ptr;
};

Holder* Scaleform_Ptr_Scaleform_MemoryHeap_operator_assign(Holder* holder, RefCounted* value)
{
    RefCounted* current = holder->ptr;
    if (current)
        current->unk40();
    holder->ptr = value;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_MemoryHeap_operator_assign

// @f4 0x142127980
namespace ns_Scaleform_GFx_ResourceKey_operator_assign {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(void*);
};

struct Object3
{
    Object4* m0; // +0x0
    void* m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};


void* Scaleform_GFx_ResourceKey_operator_assign(Object3* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        apArg2->m0->vf1(apArg2->m8);
    }
    if (apArg1->m0 != 0)
    {
        apArg1->m0->vf2(apArg1->m8);
    }
    apArg1->m0 = (Object4*)apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceKey_operator_assign

// @f4 0x142127aa0
namespace ns_Scaleform_GFx_ResourceWeakLib_ResourceNode_operator_eq {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    int m0;
    uint8_t pad4[0x4];
    Object2* m8;
};

struct Object2
{
    virtual void vf0();
    virtual Object3* vf1(void*);
    uint8_t pad8[0x20];
    Object7* m28;
    void* m30;
};

struct Object3
{
    Object5* m0;
    void* m8;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual bool vf5(void*, void*);
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual bool vf5(void*, void*);
};

struct StackObj20
{
    Object6* m0;
    void* m8;
};

bool Scaleform_GFx_ResourceWeakLib_ResourceNode_operator_eq(Object* node, Object4* key)
{
    if (node->m0 == 0)
    {
        StackObj20 tmp;
        Object3* r = (Object3*)node->m8->vf1(&tmp);
        bool result;
        if (r->m0 != 0 && key->m0 != 0)
            result = r->m0->vf5(r->m8, key);
        else
            result = false;
        if (tmp.m0 != 0)
            tmp.m0->vf2(tmp.m8);
        return result;
    }
    else
    {
        Object7* res = node->m8->m28;
        if (res != 0 && key->m0 != 0)
            return res->vf5(node->m8->m30, key);
        return false;
    }
}
}   // namespace ns_Scaleform_GFx_ResourceWeakLib_ResourceNode_operator_eq

// @f4 0x142127ea0
namespace ns_Scaleform_Ptr_Scaleform_GFx_Resource_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0(int);
    int m8; // +0x8
    uint8_t padc[0x4];
    Object3* m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(void*);
};


void operator_delete_void(Object*);

Object* Scaleform_Ptr_Scaleform_GFx_Resource_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    void* value2 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            if (value->m10 != 0)
            {
                value->m10->vf1(value);
                value->m10 = 0;
            }
            value->vf0(1);
        }
        value2 = value;
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Resource_scalar_deleting_dtor

// @f4 0x142127f10
namespace ns_Scaleform_RefCountBase_Scaleform_GFx_ResourceLib_2_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_Scaleform_GFx_ResourceLib_2_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_GFx_ResourceLib_2_scalar_deleting_dtor

// @f4 0x142127f50
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFx_Resource {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_GFx_Resource(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFx_Resource

// @f4 0x142127f90
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFx_Resource_2 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_GFx_Resource_2(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFx_Resource_2

// @f4 0x142127fd0
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_GFx_Resource {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseNTS_scalar_deleting_dtor_GFx_Resource(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_GFx_Resource

// @f4 0x142128010
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_GFx_Resource {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_GFx_Resource(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_GFx_Resource

// @f4 0x142128050
namespace ns_Scaleform_GFx_ResourceFileInfo_scalar_deleting_dtor {
struct Object_1421275e0;
struct Owner;

struct Allocator
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Free(void* block);
};

extern Object_1421275e0* Scaleform_Memory_pGlobalHeap;

struct Object_142128050
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};
void Scaleform_RefCountNTSImplCore_dtor(Owner*);

Object_142128050* Scaleform_GFx_ResourceFileInfo_scalar_deleting_dtor(Object_142128050* object, int flags)
{
    uint32_t* refCount = (uint32_t*)(object->unk20 & ~(uint64_t)3);
    if (_InterlockedDecrement((long*)(refCount + 2)) == 0)
        (*reinterpret_cast<Allocator**>(&Scaleform_Memory_pGlobalHeap))->Free(refCount);

    Scaleform_RefCountNTSImplCore_dtor(reinterpret_cast<Owner*>(object));

    if (flags & 1)
        (*reinterpret_cast<Allocator**>(&Scaleform_Memory_pGlobalHeap))->Free(object);

    return object;
}
}   // namespace ns_Scaleform_GFx_ResourceFileInfo_scalar_deleting_dtor

// @f4 0x1421280b0
namespace ns_Scaleform_GFx_ResourceLib_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_ResourceLib_dtor(void*, int);

void* Scaleform_GFx_ResourceLib_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_ResourceLib_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceLib_scalar_deleting_dtor

// @f4 0x1421280f0
namespace ns_Scaleform_GFx_ResourceLibBase_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_GFx_ResourceLibBase_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceLibBase_scalar_deleting_dtor

// @f4 0x142128130
namespace ns_Scaleform_GFx_ResourceLib_ResourceSlot_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_ResourceLib_ResourceSlot_dtor(void*, int);

void* Scaleform_GFx_ResourceLib_ResourceSlot_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_ResourceLib_ResourceSlot_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceLib_ResourceSlot_scalar_deleting_dtor

// @f4 0x142128170
namespace ns_Scaleform_GFx_ResourceWeakLib_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_ResourceWeakLib_dtor(void*, int);

void* Scaleform_GFx_ResourceWeakLib_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_ResourceWeakLib_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceWeakLib_scalar_deleting_dtor

// @f4 0x1421281b0
namespace ns_Scaleform_GFx_Resource_AddRef {
struct RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

int Scaleform_GFx_Resource_AddRef(RefCounted* object)
{
    return _InterlockedIncrement(&object->refCount) - 1;
}
}   // namespace ns_Scaleform_GFx_Resource_AddRef

// @f4 0x1421281c0
namespace ns_Scaleform_GFx_Resource_AddRef_NotZero {
// src: PC_PDB_2019 0x1421281c0

namespace Scaleform
{
template <class Item>
class AtomicInt
{
public:
    volatile Item Value;
};

namespace GFx
{
class ResourceLibBase;

// A GFx resource: the reference count and the library that owns it.
class Resource
{
public:
    virtual void V0();
    virtual void V1();

    AtomicInt<long> RefCount;   // +0x08
    ResourceLibBase* pLib;      // +0x10

    bool AddRef_NotZero();
};
}
}

bool Scaleform::GFx::Resource::AddRef_NotZero()
{
    for (;;)
    {
        long oldValue = RefCount.Value;
        if (oldValue == 0)
            return false;
        if (_InterlockedCompareExchange(&RefCount.Value, oldValue + 1, oldValue) == oldValue)
            return true;
    }
}
}   // namespace ns_Scaleform_GFx_Resource_AddRef_NotZero

// @f4 0x1421281f0
namespace ns_Scaleform_HashSetBase_Begin_GFx_Resource {
// src: reasoned
struct Entry { int64_t NextInChain; int64_t data; };
struct Table { int64_t EntryCount; int64_t SizeMask; };
struct Iterator { void* pHash; int64_t Index; };
struct HashSet { Table* pTable; Iterator Scaleform_HashSetBase_Begin_GFx_Resource(); };
Iterator HashSet::Scaleform_HashSetBase_Begin_GFx_Resource()
{
    Iterator it;
    HashSet* self = this;
    int64_t i = 0;
    Table* t = self->pTable;
    if (!t) {
        it.pHash = 0;
        it.Index = i;
        return it;
    }
    int64_t mask = t->SizeMask;
    Entry* e = reinterpret_cast<Entry*>(t + 1);
    do {
        if (e->NextInChain != -2)
            break;
        i++;
        e++;
    } while ((uint64_t)i <= (uint64_t)mask);
    it.pHash = self;
    it.Index = i;
    return it;
}
}   // namespace ns_Scaleform_HashSetBase_Begin_GFx_Resource

// @f4 0x142128230
namespace ns_Scaleform_HashSetBase_Begin_GFx_Resource_2 {
// src: reasoned
struct Entry { int64_t NextInChain; int64_t data[3]; };
struct Table { int64_t EntryCount; int64_t SizeMask; };
struct Iterator { void* pHash; int64_t Index; };
struct HashSet { Table* pTable; Iterator Scaleform_HashSetBase_Begin_GFx_Resource_2(); };
Iterator HashSet::Scaleform_HashSetBase_Begin_GFx_Resource_2()
{
    Iterator it;
    HashSet* self = this;
    int64_t i = 0;
    Table* t = self->pTable;
    if (!t) {
        it.pHash = 0;
        it.Index = i;
        return it;
    }
    int64_t mask = t->SizeMask;
    Entry* e = reinterpret_cast<Entry*>(t + 1);
    do {
        if (e->NextInChain != -2)
            break;
        i++;
        e++;
    } while ((uint64_t)i <= (uint64_t)mask);
    it.pHash = self;
    it.Index = i;
    return it;
}
}   // namespace ns_Scaleform_HashSetBase_Begin_GFx_Resource_2

// @f4 0x142128270
namespace ns_Scaleform_GFx_ResourceWeakLib_BindResourceKey {
struct WL { CRITICAL_SECTION* p; };

struct Pending { uint32_t state; uint32_t unk04; void* object; };
struct SharedObject { uint64_t unk00; long refCount; };
struct Entry { uint32_t state; uint32_t unk04; SharedObject* object; uint64_t unk10; uint64_t unk18; };
struct Table { uint64_t unk00; uint64_t mask; uint64_t unk10; uint64_t unk18; Entry entries[1]; };
struct QueryObject { virtual uint64_t unk00()=0; virtual uint64_t unk08()=0; virtual uint64_t unk10()=0; virtual uint64_t unk18()=0; virtual uint64_t computeHash(void* value)=0; };
struct Key { QueryObject* object; void* value; };
struct Result { uint32_t code; uint32_t unk04; void* object; };
struct Allocator { virtual void unk00()=0; virtual void unk08()=0; virtual void unk10()=0; virtual void unk18()=0; virtual void unk20()=0; virtual void unk28()=0; virtual void unk30()=0; virtual void unk38()=0; virtual void unk40()=0; virtual void unk48()=0; virtual void* allocate(uint32_t size, uint32_t flags)=0; };
struct Cache { uint64_t unk00; uint64_t unk08; uint64_t unk10; CRITICAL_SECTION section; Table* table; };
struct WorkItem { void* unk00; };

extern Allocator* Scaleform_Memory_pGlobalHeap;
int64_t Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_ResourceKey_u_int64(Table** table, Key* key, uint64_t mask);
void Scaleform_HashSetBase_RemoveAlt_Scaleform_GFx_ResourceKey(Table** table, Key* key);
SharedObject* Scaleform_GFx_ResourceLib_ResourceSlot_ctor(void* memory, Cache* cache, Key* key);
void* Scaleform_GFx_ResourceWeakLib_ResourceNode_HashOp_operator_call(WorkItem* work, Pending* pending);
void Scaleform_HashSetBase_add_void_Scaleform_GFx_ResourceWeakLib_ResourceNode_u_int64(Table** table, Table** tableAgain, Pending* pending, void* item);
void Scaleform_RefCountImpl_AddRef(SharedObject* object);

int Scaleform_GFx_ResourceWeakLib_BindResourceKey(Cache* cache, Result* out, Key* key)
{
    WL _sec = { &cache->section };
    EnterCriticalSection(_sec.p);
    Table** _res = &cache->table;
    int status;
    if (*_res != 0)
    {
        uint64_t hash = (uint64_t)(uintptr_t)key->object;
        if (hash != 0) hash = ((QueryObject*)(uintptr_t)hash)->computeHash(key->value);
        int64_t index = Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_ResourceKey_u_int64(_res, key, hash & (*_res)->mask);
        if (index >= 0)
        {
            Entry* entry = &(*_res)->entries[index];
            if (entry != 0)
            {
                if (entry->state == 0)
                {
                    SharedObject* object = entry->object;
                    long refs = object->refCount;
                    while (refs != 0)
                    {
                        if (_InterlockedCompareExchange(&object->refCount, refs + 1, refs) == refs)
                        {
                            out->object = entry->object;
                            status = 1;
                            out->code = status;
                            goto finish;
                        }
                        refs = object->refCount;
                    }
                    Scaleform_HashSetBase_RemoveAlt_Scaleform_GFx_ResourceKey(_res, key);
                }
                else
                {
                    SharedObject* object = entry->object;
                    out->code = 2;
                    out->object = object;
                    Scaleform_RefCountImpl_AddRef(object);
                    status = out->code;
                    goto finish;
                }
            }
        }
    }

    void* memory = Scaleform_Memory_pGlobalHeap->allocate(0x98, 0);
    if (memory != 0)
    {
        SharedObject* created = Scaleform_GFx_ResourceLib_ResourceSlot_ctor(memory, cache, key);
        if (created != 0)
        {
            Pending pending;
            WorkItem work;
            status = 1;
            pending.state = status;
            pending.object = created;
            void* item = Scaleform_GFx_ResourceWeakLib_ResourceNode_HashOp_operator_call(&work, &pending);
            Scaleform_HashSetBase_add_void_Scaleform_GFx_ResourceWeakLib_ResourceNode_u_int64(_res, _res, &pending, item);
            status = 3;
            out->object = created;
            out->code = status;
            goto finish;
        }
    }
    status = 4;

finish:
    LeaveCriticalSection(_sec.p);
    return status;
}
}   // namespace ns_Scaleform_GFx_ResourceWeakLib_BindResourceKey

// @f4 0x1421284e0
namespace ns_Scaleform_HashSetBase_Clear_GFx_Resource {
struct Entry
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Entry entries[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_Clear_GFx_Resource(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->entries[i].unknown000 != -2)
                object->buffer->entries[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_GFx_Resource

// @f4 0x142128540
namespace ns_Scaleform_HashSetBase_Clear_GFx_Resource_2 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

namespace GFx
{
namespace ResourceWeakLib
{
struct ResourceNode
{
    struct HashOp;

    void* m_links[2];
};
}
}

template <class Node, class Hash>
class HashsetCachedEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef Scaleform::GFx::ResourceWeakLib::ResourceNode ResourceNode;
typedef ResourceNode::HashOp ResourceHashOp;
typedef HashsetCachedEntry<ResourceNode, ResourceHashOp> ResourceEntry;

// src: PC_PDB_2019 0x142128540
template <>
void HashSetBase<ResourceNode, ResourceHashOp, ResourceHashOp,
                 AllocatorGH<ResourceNode, 2>, ResourceEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ResourceNode, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_GFx_Resource_2

// @f4 0x142128600
namespace ns_Scaleform_ConstructorMov_Scaleform_Ptr_Scaleform_GFx_Resource_Destruct {
namespace Scaleform {

namespace GFx {

    class Resource;

    class ResourceWeakLib {
    public:
        virtual ~ResourceWeakLib();
        virtual void RemoveResource(Resource* pres);
    };

    class Resource {
    public:
        virtual ~Resource();

        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0) {
                if (pLib) {
                    pLib->RemoveResource(this);
                    pLib = 0;
                }
                delete this;
            }
        }

        long RefCount;
        ResourceWeakLib* pLib;
    };

}  // namespace GFx

template <class C>
class Ptr {
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov {
    static void Destruct(T* p);
};

// src: PC_PDB_2019 0x142128600
template <>
void ConstructorMov<Ptr<GFx::Resource> >::Destruct(Ptr<GFx::Resource>* p)
{
    p->~Ptr();
}

}  // namespace Scaleform
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Ptr_Scaleform_GFx_Resource_Destruct

// @f4 0x142128650
namespace ns_Scaleform_ConstructorMov_DestructArray_Scaleform_Ptr_Scaleform_GFx_Resource_u_int64 {
// src: PC_PDB_2019 0x142128650
// Scaleform ConstructorMov<Ptr<GFx::Resource>>::DestructArray: drops count resource references, last first; a resource
// whose count reaches zero is removed from its library and deleted.

namespace Scaleform
{
namespace GFx
{
class Resource;

class ResourceLib
{
public:
    virtual void v00();
    virtual void RemoveResource(Resource* pres);
};

class Resource
{
public:
    virtual ~Resource();

    void Release()
    {
        if (_InterlockedDecrement(&RefCount) == 0)
        {
            if (pLib)
            {
                pLib->RemoveResource(this);
                pLib = 0;
            }
            delete this;
        }
    }

    volatile long RefCount;
    ResourceLib* pLib;
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
    static void Destruct(T* p);
};

template <>
void ConstructorMov<Ptr<GFx::Resource>>::DestructArray(Ptr<GFx::Resource>* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~Ptr();
}
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_Scaleform_Ptr_Scaleform_GFx_Resource_u_int64

// @f4 0x142128860
namespace ns_Scaleform_GFx_ResourceLib_ResourceSlot_GetError {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

uint64_t Scaleform_GFx_ResourceLib_ResourceSlot_GetError(UnkObject* obj)
{
    return (obj->unk38 & ~(uint64_t)3) + 0xc;
}
}   // namespace ns_Scaleform_GFx_ResourceLib_ResourceSlot_GetError

// @f4 0x142128870
namespace ns_Scaleform_GFx_ResourceFileInfo_GetHashCode {
extern uint64_t Scaleform_String_BernsteinHashFunction(uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_GFx_ResourceFileInfo_GetHashCode(int64_t argument1)
{
  uint64_t value1;
  uint64_t *value2;

  value2 = (uint64_t *)(*(uint64_t *)(argument1 + 0x20) & 0xfffffffffffffffc);
  value1 = Scaleform_String_BernsteinHashFunction((uint64_t)((int64_t)value2 + 0xc), (uint64_t)(*value2 & 0x7fffffffffffffff), (uint64_t)(0x1505));
  return value1 ^ (int64_t)*(int *)(argument1 + 0x10);
}
}   // namespace ns_Scaleform_GFx_ResourceFileInfo_GetHashCode

// @f4 0x142128bd0
namespace ns_Scaleform_GFx_ResourceWeakLib_IsPinned {
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
namespace Scaleform {
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
class Mutex
{
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker
    {
    public:
        Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Mutex* pMutex;
    };
    CRITICAL_SECTION cs;
};
class Lock : public Mutex
{
};
template <class C, int SID> struct AllocatorGH {};
template <class C, class HashF>
class HashsetEntry
{
public:
    SPInt NextInChain;
    C Value;
};
// src: Scaleform GFx SDK (Kernel/SF_Hash.h)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    template <class K> C* Get(const K& key)
    {
        TableType* table = pTable;
        SPInt index = findIndex(key);
        if (index >= 0)
            return &((Entry*)(table + 1))[index].Value;
        return 0;
    }
private:
    // findIndexCore only reads the table and the key
    template <class K> __declspec(noalias) SPInt findIndexCore(const K& key, UPInt hashValue) const throw();
    template <class K> SPInt findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        UPInt hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    Entry& E(UPInt index) const { return ((Entry*)(pTable + 1))[index]; }
    TableType* pTable;
};
namespace GFx {
class ResourceLibBase;
class Resource;
// src: Scaleform GFx SDK (GFx/GFx_Resource.h)
class ResourceLib
{
public:
    struct ResourcePtrHashFunc
    {
        UPInt operator()(const Resource* ptr) const { return (((UPInt)ptr) >> 6) ^ (UPInt)ptr; }
    };
    typedef HashSetBase<Resource*, ResourcePtrHashFunc, ResourcePtrHashFunc, AllocatorGH<Resource*, 2>,
                        HashsetEntry<Resource*, ResourcePtrHashFunc> > PinSetType;
    void* vtable;
    volatile long RefCount;
    void* pWeakLib;
    PinSetType PinSet;   // 18
};
// src: PC_PDB_2019 0x142128bd0 (Scaleform/GFx/GFx_Resource.cpp)
class ResourceWeakLib
{
public:
    bool IsPinned(Resource* pres);
    void* vtable;
    volatile long RefCount;
    ResourceLib* pStrongLib;   // 10
    Lock ResourceLock;         // 18
};
// src: PC_PDB_2019 0x142128bd0
bool ResourceWeakLib::IsPinned(Resource* pres)
{
    Lock::Locker lock(&ResourceLock);
    if (pStrongLib && pStrongLib->PinSet.Get(pres))
        return true;
    return false;
}
}
}
}   // namespace ns_Scaleform_GFx_ResourceWeakLib_IsPinned

// @f4 0x142128c60
namespace ns_Scaleform_GFx_ResourceLib_ResourceSlot_IsResolved {
// src: PC_PDB_2019 0x142128c60
namespace Scaleform
{
namespace GFx
{

class ResourceWeakLib;

// Owner lock guarding a slot's state; the critical section sits at +0x18 of the weak library.
class SlotLock
{
public:
    class Locker
    {
    public:
        explicit Locker(SlotLock* pLock) : m_pLock(pLock)
        {
            EnterCriticalSection(&m_pLock->m_CriticalSection);
        }
        ~Locker()
        {
            LeaveCriticalSection(&m_pLock->m_CriticalSection);
        }

    private:
        SlotLock* m_pLock;
    };

    CRITICAL_SECTION m_CriticalSection;      // 0x00
};

class ResourceWeakLib
{
public:
    uint8_t unk00[0x18];
    SlotLock OwnerLock;                      // 0x18
};

class ResourceLib
{
public:
    class ResourceSlot
    {
    public:
        enum ResolveState
        {
            Resolved_Unresolved = 0,
            Resolved_Resolving,
            Resolved_Resolved
        };

        bool IsResolved() const;

        uint8_t unk00[0x10];
        ResourceWeakLib* pLib;               // 0x10
        volatile ResolveState State;         // 0x18
    };
};

} // namespace GFx
} // namespace Scaleform

bool Scaleform::GFx::ResourceLib::ResourceSlot::IsResolved() const
{
    SlotLock::Locker locker(&pLib->OwnerLock);
    return State != Resolved_Unresolved;
}
}   // namespace ns_Scaleform_GFx_ResourceLib_ResourceSlot_IsResolved

// @f4 0x142128d60
namespace ns_Scaleform_ArrayBase_PushBack_Scaleform_Ptr_Scaleform_GFx_Resource {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_Resource(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_Scaleform_Ptr_Scaleform_GFx_Resource(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_Resource((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value2 != (int64_t *)0x0) {
    if (*argument2 != 0) {
      value1 = (int *)(*argument2 + 8);
_InterlockedExchangeAdd((long *)(value1), 1);
    }
    *value2 = *argument2;
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Scaleform_Ptr_Scaleform_GFx_Resource

// @f4 0x142128dc0
namespace ns_Scaleform_ArrayData_PushBack_Scaleform_Ptr_Scaleform_GFx_Resource {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_Resource(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_Scaleform_Ptr_Scaleform_GFx_Resource(int64_t *argument1,int64_t *argument2)
{
  int *value1;
  int64_t *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_Resource((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  value2 = (int64_t *)(*argument1 + (argument1[1] + -1) * 8);
  if (value2 != (int64_t *)0x0) {
    if (*argument2 != 0) {
      value1 = (int *)(*argument2 + 8);
_InterlockedExchangeAdd((long *)(value1), 1);
    }
    *value2 = *argument2;
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Scaleform_Ptr_Scaleform_GFx_Resource

// @f4 0x142128e20
namespace ns_Scaleform_GFx_Resource_Release {
struct RefCounted
{
    virtual void unk00(int flags);
    virtual void unk08(RefCounted* self);

    long refCount;
    uint32_t unk0c;
    RefCounted* linked;
};

void Scaleform_GFx_Resource_Release(RefCounted* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
    {
        RefCounted* linked = object->linked;
        if (linked)
        {
            linked->unk08(object);
            object->linked = 0;
        }
        object->unk00(1);
    }
}
}   // namespace ns_Scaleform_GFx_Resource_Release

// @f4 0x142128f80
namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_Resource {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class Resource;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142128f80
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::Resource>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::Resource>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::Resource>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::Resource>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::Resource>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::Resource>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::Resource>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_Resource
