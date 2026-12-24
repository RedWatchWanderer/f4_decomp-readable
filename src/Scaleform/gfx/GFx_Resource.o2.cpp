// Functions of Scaleform/gfx/GFx_Resource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x142126560
namespace ns_Scaleform_HashSet_Add_Scaleform_GFx_ResourceWeakLib_ResourceNode {
uint64_t Scaleform_GFx_ResourceWeakLib_ResourceNode_HashOp_operator_call(void*, void*);
void Scaleform_HashSetBase_add_void_Scaleform_GFx_ResourceWeakLib_ResourceNode_u_int64(void*, void*, void*, uint64_t);

void Scaleform_HashSet_Add_Scaleform_GFx_ResourceWeakLib_ResourceNode(void* apArg1, void* apArg2)
{
    uint64_t result;
    {
        int tmp;
        result = Scaleform_GFx_ResourceWeakLib_ResourceNode_HashOp_operator_call(&tmp, apArg2);
    }
    return Scaleform_HashSetBase_add_void_Scaleform_GFx_ResourceWeakLib_ResourceNode_u_int64(apArg1, apArg1, apArg2, result);
}
}   // namespace ns_Scaleform_HashSet_Add_Scaleform_GFx_ResourceWeakLib_ResourceNode

// @f4 0x1421265a0
namespace ns_Scaleform_HashSetBase_Add_void_Scaleform_GFx_ResourceWeakLib_ResourceNode {
uint64_t Scaleform_GFx_ResourceWeakLib_ResourceNode_HashOp_operator_call(void*, void*, void*);
void Scaleform_HashSetBase_add_void_Scaleform_GFx_ResourceWeakLib_ResourceNode_u_int64(void*, void*, void*, uint64_t);

struct HashSetBase
{
    void Add(void* pmemAddr, void* key);
};

void HashSetBase::Add(void* pmemAddr, void* key)
{
    uint64_t hashValue;
    {
        int hashOp;
        hashValue = Scaleform_GFx_ResourceWeakLib_ResourceNode_HashOp_operator_call(&hashOp, key, key);
    }
    return Scaleform_HashSetBase_add_void_Scaleform_GFx_ResourceWeakLib_ResourceNode_u_int64(this, pmemAddr, key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_Add_void_Scaleform_GFx_ResourceWeakLib_ResourceNode

// @f4 0x1421265f0
namespace ns_Scaleform_HashSetBase_Get_Scaleform_GFx_Resource {
class Resource;

struct Entry
{
    int64_t nextInChain;            // 0x00
    Resource* value;                // 0x08
};

struct TableType
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    Entry entries[1];     // 0x10
};

// Scaleform HashSetBase<Resource*, ResourcePtrHashFunc, ...>
class Set
{
public:
    int64_t Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_Resource_u_int64(Resource* const& key, uint64_t hashValue) const;     // findIndexCore
    Resource** Scaleform_HashSetBase_Get_Scaleform_GFx_Resource(Resource* const& key);                            // Get

    TableType* pTable;
};

// src: PC_PDB_2019 0x1421265f0
Resource** Set::Scaleform_HashSetBase_Get_Scaleform_GFx_Resource(Resource* const& key)
{
    TableType* table = pTable;
    if (table)
    {
        int64_t index = Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_Resource_u_int64(key, (((uint64_t)key >> 6) ^ (uint64_t)key) & table->sizeMask);
        if (index >= 0)
            return &table->entries[index].value;
    }
    return 0;
}
}   // namespace ns_Scaleform_HashSetBase_Get_Scaleform_GFx_Resource

// @f4 0x142126630
namespace ns_Scaleform_HashSetBase_Get_Scaleform_GFx_ResourceKey {
namespace Scaleform
{
typedef size_t UPInt;
typedef ptrdiff_t SPInt;

class Resource;

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;

        Entry& E(UPInt index) { return reinterpret_cast<Entry*>(this + 1)[index]; }
    };

    template <class K>
    C* Get(const K& key);

private:
    template <class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const;

    template <class K>
    SPInt findIndex(const K& key) const
    {
        if (pTable == 0)
        {
            return -1;
        }
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    TableType* pTable;
};

namespace GFx
{
class ResourceKey
{
public:
    class KeyInterface
    {
    public:
        virtual ~KeyInterface();
        virtual void AddRef(void* data);
        virtual void Release(void* data);
        virtual int GetKeyType(void* data) const;
        virtual UPInt GetHashCode(void* data) const;
    };

    UPInt GetHashCode() const { return pKeyInterface ? pKeyInterface->GetHashCode(hKeyData) : 0; }

    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class ResourceWeakLib
{
public:
    struct ResourceNode
    {
        struct HashOp
        {
            UPInt operator()(const ResourceKey& key) const { return key.GetHashCode(); }
        };

        int Type;
        Resource* pResource;
    };
};
}

typedef HashSetBase<GFx::ResourceWeakLib::ResourceNode, GFx::ResourceWeakLib::ResourceNode::HashOp,
                    GFx::ResourceWeakLib::ResourceNode::HashOp, AllocatorGH<GFx::ResourceWeakLib::ResourceNode, 2>,
                    HashsetCachedEntry<GFx::ResourceWeakLib::ResourceNode, GFx::ResourceWeakLib::ResourceNode::HashOp> >
    ResourceNodeHashSetBase;

// src: PC_PDB_2019 0x142126630
template <>
template <>
GFx::ResourceWeakLib::ResourceNode* ResourceNodeHashSetBase::Get<GFx::ResourceKey>(const GFx::ResourceKey& key)
{
    SPInt index = findIndex(key);
    if (index >= 0)
    {
        return &pTable->E(index).Value;
    }
    return 0;
}
}
}   // namespace ns_Scaleform_HashSetBase_Get_Scaleform_GFx_ResourceKey

// @f4 0x1421266c0
namespace ns_Scaleform_HashSetBase_RemoveAlt_Scaleform_GFx_Resource {
struct HashEntry
{
    uint64_t next;
    uint64_t key;
};

struct HashMap
{
    uint64_t count;
    uint64_t mask;
    HashEntry entries[1];
};

void Scaleform_HashSetBase_RemoveAlt_Scaleform_GFx_Resource(HashMap** mapPtr, uint64_t* keyPtr)
{
    HashMap* map = *mapPtr;
    if (map == 0)
        return;

    uint64_t key = *keyPtr;
    uint64_t mask = map->mask;
    uint64_t bucket = (key ^ (key >> 6)) & mask;

    HashEntry* entry = &map->entries[bucket];
    if (entry->next == 0xFFFFFFFFFFFFFFFE)
        return;

    uint64_t entryHash = entry->key ^ (entry->key >> 6);
    if ((entryHash & mask) != bucket)
        return;

    uint64_t prev = 0xFFFFFFFFFFFFFFFF;
    uint64_t current = bucket;

    for (;;)
    {
        uint64_t entryKey = entry->key;
        uint64_t hash = (entryKey ^ (entryKey >> 6)) & mask;
        if (hash == current && entryKey == key)
            break;

        prev = bucket;
        bucket = entry->next;
        if (bucket == 0xFFFFFFFFFFFFFFFF)
            return;
        entry = &map->entries[bucket];
    }

    if (current == bucket)
    {
        uint64_t next = entry->next;
        if (next != 0xFFFFFFFFFFFFFFFF)
        {
            entry->next = 0xFFFFFFFFFFFFFFFE;
            HashEntry* nextEntry = &map->entries[next];
            entry->next = nextEntry->next;
            entry->key = nextEntry->key;
            entry = nextEntry;
        }
    }
    else
    {
        map->entries[prev].next = entry->next;
    }

    entry->next = 0xFFFFFFFFFFFFFFFE;
    --(*mapPtr)->count;
}
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_Scaleform_GFx_Resource

// @f4 0x1421267c0
namespace ns_Scaleform_HashSetBase_RemoveAlt_Scaleform_GFx_ResourceKey {
// src: PC_PDB_2019

namespace Scaleform {

template <class T, int SID>
struct AllocatorGH {};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;

    HashsetCachedEntry() : NextInChain(-2) {}
    HashsetCachedEntry(const HashsetCachedEntry& e)
        : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
    void SetCachedHash(unsigned __int64 hashValue) { HashValue = hashValue; }
    void Clear() {
        NextInChain = -2;
    }
    void Free() { Clear(); }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };
    TableType* pTable;

    Entry& E(unsigned __int64 index) {
        return *(((Entry*)(pTable + 1)) + index);
    }

    template <class K>
    void RemoveAlt(const K& key);
};

namespace GFx {

class ResourceKey {
public:
    class KeyInterface {
    public:
        virtual ~KeyInterface() {}
        virtual void AddRef(void* hdata) {}
        virtual void Release(void* hdata) {}
        virtual int GetKeyType(void* hdata) const { return 0; }
        virtual unsigned __int64 GetHashCode(void* hdata) const = 0;
    };

    KeyInterface* pKeyInterface;
    void* hKeyData;

    unsigned __int64 CalcHash() const {
        return pKeyInterface ? pKeyInterface->GetHashCode(hKeyData) : 0;
    }
};

class ResourceWeakLib {
public:
    struct ResourceNode {
        void* pResource;
        void* pResolver;

        bool operator==(const ResourceKey& key) const;

        struct HashOp {
            unsigned __int64 operator()(const ResourceKey& key) const {
                return key.CalcHash();
            }
        };
    };
};

} // namespace GFx

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
void HashSetBase<C, HashF, AltHashF, Allocator, Entry>::RemoveAlt(const K& key)
{
    if (!pTable)
        return;

    unsigned __int64 hashValue = AltHashF()(key);
    unsigned __int64 index = hashValue & pTable->SizeMask;

    Entry* pe = &E(index);

    if (pe->IsEmpty() || (pe->GetCachedHash(pTable->SizeMask) != index))
        return;

    unsigned __int64 naturalIndex = index;
    unsigned __int64 prevIndex = (unsigned __int64)-1;

    while (1)
    {
        if ((pe->GetCachedHash(pTable->SizeMask) == naturalIndex) && (pe->Value == key))
            break;

        prevIndex = index;
        index = pe->NextInChain;
        if (index == (unsigned __int64)-1)
            return;
        pe = &E(index);
    }

    if (naturalIndex == index)
    {
        unsigned __int64 next = pe->NextInChain;
        if (next != (unsigned __int64)-1)
        {
            Entry* pnext = &E(next);
            pe->Clear();
            *pe = *pnext;
            pe = pnext;
        }
        pe->Clear();
        --pTable->EntryCount;
    }
    else
    {
        E(prevIndex).NextInChain = pe->NextInChain;
        pe->Clear();
        --pTable->EntryCount;
    }
}

} // namespace Scaleform

typedef Scaleform::GFx::ResourceWeakLib::ResourceNode Node;
typedef Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp HashOp;

template void Scaleform::HashSetBase<
    Node,
    HashOp,
    HashOp,
    Scaleform::AllocatorGH<Node, 2>,
    Scaleform::HashsetCachedEntry<Node, HashOp>
>::RemoveAlt<Scaleform::GFx::ResourceKey>(const Scaleform::GFx::ResourceKey&);
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_Scaleform_GFx_ResourceKey

// @f4 0x1421268f0
namespace ns_Scaleform_HashSetBase_add_void_Scaleform_GFx_Resource_u_int64 {
extern void Scaleform_HashSetBase_setRawCapacity_GFx_Resource(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {

struct Entry {
    intptr_t NextInChain;
    uint64_t Value;
    Entry(const Entry& o) : NextInChain(o.NextInChain), Value(o.Value) {}
    void SetValue(const uint64_t& key) { Value = key; }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return ((Entry*)(pTable + 1))[index]; }
    void add(void* pmemAddr, const uint64_t& key, size_t hashValue);
};

// Inserts an entry into the coalesced Scaleform hash set.
// src: PC_PDB_2019 0x1421268f0
void HashSetBase::add(void* pmemAddr, const uint64_t& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_GFx_Resource(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_GFx_Resource(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->SetValue(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = (((size_t)pe->Value >> 6) ^ (size_t)pe->Value) & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_void_Scaleform_GFx_Resource_u_int64

// @f4 0x142126a30
namespace ns_Scaleform_HashSetBase_add_void_Scaleform_GFx_ResourceWeakLib_ResourceNode_u_int64 {
namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    SPInt NextInChain;
    UPInt HashValue;
    T Value;

    HashsetCachedEntry() : NextInChain(-2) {}
    HashsetCachedEntry(const HashsetCachedEntry& e)
        : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    HashsetCachedEntry(const T& key, SPInt next)
        : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    UPInt GetCachedHash(UPInt maskValue) const { (void)maskValue; return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
};

namespace GFx {

class Resource;

class ResourceLib {
public:
    class ResourceSlot;
};

class ResourceWeakLib {
public:
    struct ResourceNode {
        enum NodeType {
            Node_Resolver,
            Node_Resource
        };

        struct HashOp {};

        NodeType Type;
        union {
            ResourceLib::ResourceSlot* pResolver;
            Resource* pResource;
        };
    };
};

} // namespace GFx

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
    enum { HashMinSize = 8 };

    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    TableType* pTable;

    Entry& E(UPInt index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void setRawCapacity(void* pmemAddr, UPInt newSize);

    void checkExpand(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, HashMinSize);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    // src: PC_PDB_2019 0x142126a30
    template <class K>
    void add(void* pmemAddr, const K& key, UPInt hashValue) {
        checkExpand(pmemAddr);
        hashValue &= pTable->SizeMask;

        pTable->EntryCount++;

        SPInt index = hashValue;
        Entry* naturalEntry = &E(index);

        if (naturalEntry->IsEmpty()) {
            naturalEntry->NextInChain = -1;
            naturalEntry->Value = key;
        } else {
            SPInt blankIndex = index;
            do {
                blankIndex = (blankIndex + 1) & pTable->SizeMask;
            } while (!E(blankIndex).IsEmpty());

            Entry* blankEntry = &E(blankIndex);

            if (naturalEntry->GetCachedHash(pTable->SizeMask) == static_cast<UPInt>(index)) {
                ::new (blankEntry) Entry(*naturalEntry);
                naturalEntry->Value = key;
                naturalEntry->NextInChain = blankIndex;
            } else {
                SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                for (;;) {
                    Entry* e = &E(collidedIndex);
                    if (e->NextInChain == index) {
                        ::new (blankEntry) Entry(*naturalEntry);
                        e->NextInChain = blankIndex;
                        break;
                    }
                    collidedIndex = e->NextInChain;
                }

                naturalEntry->Value = key;
                naturalEntry->NextInChain = -1;
            }
        }

        naturalEntry->SetCachedHash(hashValue);
    }
};

template void HashSetBase<
    GFx::ResourceWeakLib::ResourceNode,
    GFx::ResourceWeakLib::ResourceNode::HashOp,
    GFx::ResourceWeakLib::ResourceNode::HashOp,
    AllocatorGH<GFx::ResourceWeakLib::ResourceNode, 2>,
    HashsetCachedEntry<GFx::ResourceWeakLib::ResourceNode, GFx::ResourceWeakLib::ResourceNode::HashOp>
>::add<GFx::ResourceWeakLib::ResourceNode>(
    void* pmemAddr,
    const GFx::ResourceWeakLib::ResourceNode& key,
    UPInt hashValue);

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_void_Scaleform_GFx_ResourceWeakLib_ResourceNode_u_int64

// @f4 0x142126bd0
namespace ns_Scaleform_HashSetBase_findIndex_Scaleform_GFx_ResourceKey {
// src: PC_PDB_2019 0x142126bd0
// Scaleform HashSetBase<ResourceWeakLib::ResourceNode>::findIndex<ResourceKey> (const): -1 when the table is empty;
// otherwise hashes the resource key through its key interface (0 without one) and searches the bucket chain.

namespace Scaleform
{
namespace GFx
{
class ResourceKey
{
public:
    class KeyInterface
    {
    public:
        virtual void AddRef(void* hdata) = 0;
        virtual void Release(void* hdata) = 0;
        virtual int GetKeyType(void* hdata) const = 0;
        virtual void* GetFileInfo(void* hdata) const = 0;
        virtual unsigned __int64 GetHashCode(void* hdata) const = 0;
    };

    unsigned __int64 GetHashCode() const { return pKeyInterface ? pKeyInterface->GetHashCode(hKeyData) : 0; }

    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class ResourceWeakLib
{
public:
    struct ResourceNode
    {
        struct HashOp
        {
            unsigned __int64 operator()(const ResourceKey& key) const { return key.GetHashCode(); }
        };

        int Type;
        void* pResource;
    };
};
}

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

private:
    template <class K>
    __int64 findIndex(const K& key) const;

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

typedef GFx::ResourceWeakLib::ResourceNode WeakNode;

template <>
template <>
__int64 HashSetBase<WeakNode, WeakNode::HashOp, WeakNode::HashOp, AllocatorGH<WeakNode, 2>,
                    HashsetCachedEntry<WeakNode, WeakNode::HashOp> >::findIndex<GFx::ResourceKey>(
    const GFx::ResourceKey& key) const
{
    if (!pTable)
        return -1;
    unsigned __int64 hashValue = WeakNode::HashOp()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndex_Scaleform_GFx_ResourceKey

// @f4 0x142126c30
namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_Resource_u_int64 {
// src: PC_PDB_2019 0x142126c30
// Scaleform HashSetBase<GFx::Resource*>::findIndexCore<Resource*>: walks the natural bucket chain (pointer hashes
// recomputed) and returns the entry index of the resource, or -1.

namespace Scaleform
{
namespace GFx
{
class Resource;

class ResourceLib
{
public:
    struct ResourcePtrHashFunc
    {
        unsigned __int64 operator()(Resource* const& ptr) const
        {
            unsigned __int64 p = (unsigned __int64)ptr;
            return (p >> 6) ^ p;
        }
    };
};
}

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    bool operator==(const C& key) const { return First == key; }
    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        for (;;)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

typedef GFx::Resource* ResourcePtr;
typedef GFx::ResourceLib::ResourcePtrHashFunc ResourceHash;
typedef HashsetEntry<ResourcePtr, ResourceHash> ResourceEntry;

template <>
template <>
__int64 HashSetBase<ResourcePtr, ResourceHash, ResourceHash, AllocatorGH<ResourcePtr, 2>, ResourceEntry>::findIndexCore<
    ResourcePtr>(const ResourcePtr& key, unsigned __int64 hashValue) const
{
    unsigned __int64 index = hashValue;
    const ResourceEntry* e = &E(index);
    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
        return -1;
    for (;;)
    {
        if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
            return index;
        index = e->NextInChain;
        if (index == (unsigned __int64)-1)
            break;
        e = &E(index);
    }
    return -1;
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_Resource_u_int64

// @f4 0x142126cc0
namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_ResourceKey_u_int64 {
namespace Scaleform {
namespace GFx {

class ResourceKey {
public:
    class KeyInterface {
    public:
        virtual void f0();
        virtual void f1();
        virtual void Release(void* data);
        virtual void f3();
        virtual void f4();
        virtual bool KeyEquals(void* data, const ResourceKey& key) const;
    };

    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class Resource {
public:
    virtual void f0();
    virtual ResourceKey* GetKey(ResourceKey* pkey);

    char pad[0x20];
    ResourceKey::KeyInterface* pKeyInterface;
    void* hKeyData;
};

namespace ResourceWeakLib {

struct ResourceNode {
    unsigned int keyType;
    unsigned int pad;
    Resource* pResource;

    bool operator==(const ResourceKey& key) const
    {
        bool result = false;
        if (keyType == 0)
        {
            ResourceKey resourceKey;
            ResourceKey* pkey = pResource->GetKey(&resourceKey);
            result = (pkey->pKeyInterface && key.pKeyInterface)
                ? pkey->pKeyInterface->KeyEquals(pkey->hKeyData, key) : false;
            if (resourceKey.pKeyInterface)
                resourceKey.pKeyInterface->Release(resourceKey.hKeyData);
        }
        else
        {
            bool r = (pResource->pKeyInterface && key.pKeyInterface)
                ? pResource->pKeyInterface->KeyEquals(pResource->hKeyData, key) : false;
            result = r;
        }
        return result;
    }

    struct HashOp {
    };
};

} // namespace ResourceWeakLib
} // namespace GFx

template <class T, int SID>
struct AllocatorGH {
};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;

    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    TableType* pTable;

    const Entry& E(unsigned __int64 index) const
    {
        return ((const Entry*)(pTable + 1))[index];
    }

private:
    // src: PC_PDB_2019 0x142126cc0
    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
__int64 HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexCore(
    const K& key, unsigned __int64 hashValue) const
{
    unsigned __int64 index = hashValue;
    const Entry* e = &E(index);

    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
        return -1;

    while (1)
    {
        if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            return index;

        index = e->NextInChain;
        if (index == (unsigned __int64)-1)
            break;

        e = &E(index);
    }
    return -1;
}

} // namespace Scaleform

typedef Scaleform::GFx::ResourceWeakLib::ResourceNode ResourceNode;
typedef ResourceNode::HashOp HashOp;
typedef Scaleform::HashsetCachedEntry<ResourceNode, HashOp> Entry;
typedef Scaleform::AllocatorGH<ResourceNode, 2> TableAllocator;
typedef Scaleform::HashSetBase<ResourceNode, HashOp, HashOp, TableAllocator, Entry> Table;

// src: PC_PDB_2019 0x142126cc0
template __int64 Table::findIndexCore<Scaleform::GFx::ResourceKey>(
    const Scaleform::GFx::ResourceKey&, unsigned __int64) const;
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_ResourceKey_u_int64

// @f4 0x142129020
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_Resource {
namespace Scaleform {

template<class T, int N> struct AllocatorGH {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace GFx { class Resource; }

template<class T> class Ptr { public: T* pObject; };

template<class T> struct ConstructorMov
{
    static void DestructArray(T* p, size_t count);
};

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
    T* Data;
    uint64_t Size;
    P Policy;
};

// src: PC_PDB_2019 0x142129020
template<>
void ArrayDataBase<Ptr<GFx::Resource>, AllocatorGH<Ptr<GFx::Resource>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
{
    uint64_t oldSize = Size;
    if (newSize < oldSize)
    {
        ConstructorMov<Ptr<GFx::Resource> >::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_Resource

// @f4 0x1421293e0
namespace ns_Scaleform_GFx_ResourceLib_BindHandle_WaitForResolve {
void Scaleform_Event_Wait(void*, int);
extern "C" void Scaleform_RefCountImpl_Release(void* slot);

namespace Scaleform
{
namespace GFx
{
struct Resource
{
    uint8_t pad0[0x8];
    long RefCount;

    void AddRef()
    {
        _InterlockedExchangeAdd(&RefCount, 1);
    }
};

struct ResourceSlot
{
    uint8_t pad0[0x8];
    long RefCount;
    uint8_t pad1[0x14];
    Resource* volatile pResource;
    uint8_t pad2[0x18];
    uint8_t Event[0x10];
};

namespace ResourceLib
{
class BindHandle
{
public:
    Resource* WaitForResolve();

private:
    int State;
    union
    {
        Resource* volatile pResource;
        ResourceSlot* volatile pSlot;
    };
};

Resource* BindHandle::WaitForResolve()
{
    if (State == 1)
    {
        pResource->AddRef();
        return pResource;
    }
    if (State == 4)
        return 0;

    ResourceSlot* slot = pSlot;
    Scaleform_Event_Wait(&slot->Event, -1);

    if (slot->pResource)
        slot->pResource->AddRef();

    Resource* resolved = slot->pResource;
    if (resolved)
    {
        State = 1;
        pResource = resolved;
        resolved->AddRef();
        Scaleform_RefCountImpl_Release(slot);
        return resolved;
    }

    State = 4;
    return 0;
}
}
}
}
}   // namespace ns_Scaleform_GFx_ResourceLib_BindHandle_WaitForResolve

// @f4 0x142129490
namespace ns_Scaleform_GFx_ResourceLib_ResourceSlot_WaitForResolve {
namespace Scaleform {
class Event { public: bool Wait(unsigned delay); };
namespace GFx {
class Resource {
public:
    virtual ~Resource();
    void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
    volatile long RefCount;   // 08
};
class ResourceLib {
public:
    class ResourceSlot {
    public:
        Resource* WaitForResolve();
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        Resource* volatile pResource;   // 20
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        Event ResolveComplete; // 40
    };
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x142129490
Resource* ResourceLib::ResourceSlot::WaitForResolve() {
    ResolveComplete.Wait(0xffffffff);
    if (pResource)
        pResource->AddRef();
    return pResource;
}
}   // namespace ns_Scaleform_GFx_ResourceLib_ResourceSlot_WaitForResolve

// @f4 0x1421294d0
namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_Resource {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

namespace GFx {
class Resource {};
class ResourceLib {
public:
    struct ResourcePtrHashFunc {
        __forceinline uint64_t operator()(Resource* const& p) const {
            uint64_t v = reinterpret_cast<uint64_t>(p);
            return (v >> 6) ^ v;
        }
    };
};
}

typedef GFx::Resource* ValT;
typedef GFx::ResourceLib::ResourcePtrHashFunc HashT;
typedef HashsetEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421294d0
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_Resource

// @f4 0x142129600
namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_Resource_2 {
namespace Scaleform {

// src: reasoned name (Scaleform Kernel AllocInfo; release build keeps only the stat id)
struct AllocInfo
{
    unsigned StatId;

    AllocInfo(unsigned statId = 0) : StatId(statId) {}
};

// src: PC_PDB_2019 vtable order of Scaleform::MemoryHeap (the two Alloc overloads are laid out in reverse)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, void* psysAlloc);
    virtual void DestroyArena(uint64_t arena);
    virtual bool ArenaIsEmpty(uint64_t arena);
    virtual MemoryHeap* CreateHeap(const char* pname, const void* pdesc);
    virtual void SetLimitHandler(void* phandler);
    virtual void SetLimit(uint64_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(uint64_t size, const AllocInfo* info);
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, uint64_t newSize);
    virtual void Free(void* ptr);
};

namespace Alg {
unsigned char UpperBit(uint64_t val);
}

template <class T, class HashF>
class HashsetCachedEntry
{
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, int SID>
struct AllocatorGH
{
};

namespace GFx {

class Resource;

namespace ResourceLib {
class ResourceSlot;
}

class ResourceWeakLib
{
public:
    struct ResourceNode
    {
        enum NodeType
        {
            Node_Resource = 0,
            Node_Resolver = 1
        };

        struct HashOp
        {
            uint64_t operator()(const ResourceNode& node) const;
        };

        NodeType Type;
        union
        {
            ResourceLib::ResourceSlot* pResolver;
            Resource* pResource;
        };
    };
};

}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;   // Q14: no default constructor here; setRawCapacity stores pTable = 0 itself, where the game does


    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key)
    {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

typedef GFx::ResourceWeakLib::ResourceNode ValT;
typedef GFx::ResourceWeakLib::ResourceNode::HashOp HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x142129600
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    TargetHashSet newHash;
    {   // Q14: AllocInfo scope opened at the top so its slot is zeroed first and reused after the allocation, as in the game
    AllocInfo info;
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    newHash.pTable = 0;
    info.StatId = 2;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    }
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_Resource_2
