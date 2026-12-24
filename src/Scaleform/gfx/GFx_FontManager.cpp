// Functions of Scaleform/gfx/GFx_FontManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x1422dd480
namespace ns_Scaleform_HashSetBase_Add_void_Scaleform_GFx_FontHandle {
struct TaggedStringData
{
    uint64_t header;
    uint32_t unk08;
    char text[1];
};

struct StringProvider
{
    virtual void unk00();
    virtual const char* getString();
    uint8_t unk08[0x14];
    uint32_t flags;
};

struct StringNode
{
    uint8_t unk00[0x18];
    uint32_t flags;
    uint8_t unk1c[4];
    void* taggedPointer;
    uint8_t unk28[8];
    StringProvider* provider;
};

struct LookupContext
{
    StringNode* node;
};
uint64_t Scaleform_String_BernsteinHashFunctionCIS(const char*,size_t,uint32_t);
void Scaleform_HashSetBase_add_void_Scaleform_GFx_FontHandle_u_int64(void* arg1, void* arg2, LookupContext* arg3, uint64_t key);

void Scaleform_HashSetBase_Add_void_Scaleform_GFx_FontHandle(void* arg1, void* arg2, LookupContext* arg3)
{
    StringNode* node = arg3->node;
    TaggedStringData* data = (TaggedStringData*)((uintptr_t)node->taggedPointer & ~(uintptr_t)3);
    const char* str;
    if ((0x7fffffffffffffffULL & data->header) == 0)
        str = node->provider->getString();
    else
        str = (const char*)((uintptr_t)data + 0xc);

    StringProvider* provider = node->provider;
    uint32_t nodeFlags = node->flags;
    uint32_t providerFlags = provider->flags;
    uint32_t combined = (nodeFlags | providerFlags) & 3;
    size_t length = strlen(str);
    uint64_t hash = Scaleform_String_BernsteinHashFunctionCIS(str, length, 0x1505);
    return Scaleform_HashSetBase_add_void_Scaleform_GFx_FontHandle_u_int64(arg1, arg2, arg3, (((uint64_t)combined | (uint64_t)providerFlags) & 3) ^ hash);
}
}   // namespace ns_Scaleform_HashSetBase_Add_void_Scaleform_GFx_FontHandle

// @f4 0x1422dd530
namespace ns_Scaleform_HashSetBase_Add_void_Scaleform_GFx_FontManager_NodePtr {
struct TaggedStringData
{
    uint64_t header;
    uint32_t field08;
    char text[1];
};

struct StringProvider
{
    virtual void unk00();
    virtual const char* unk08();
    uint8_t field08[0x14];
    uint32_t flags;
};

struct StringNode
{
    uint8_t unk00[0x18];
    uint32_t flags;
    uint8_t unk1c[4];
    void* taggedPointer;
    uint8_t unk28[8];
    StringProvider* provider;
};

struct LookupContext
{
    StringNode* node;
};
uint64_t Scaleform_String_BernsteinHashFunctionCIS(const char*,size_t,uint32_t);
void Scaleform_HashSetBase_add_void_Scaleform_GFx_FontManager_NodePtr_u_int64(void* arg1, void* arg2, LookupContext* arg3, uint64_t key);

void Scaleform_HashSetBase_Add_void_Scaleform_GFx_FontManager_NodePtr(void* arg1, void* arg2, LookupContext* arg3)
{
    StringNode* node = arg3->node;
    TaggedStringData* data = (TaggedStringData*)((uintptr_t)node->taggedPointer & ~(uintptr_t)3);
    const char* str;
    if ((0x7fffffffffffffffULL & data->header) == 0)
        str = node->provider->unk08();
    else
        str = (const char*)((uintptr_t)data + 0xc);

    StringProvider* provider = node->provider;
    uint32_t nodeFlags = node->flags;
    uint32_t providerFlags = provider->flags;
    uint32_t combined = (nodeFlags | providerFlags) & 3;
    size_t length = strlen(str);
    uint64_t hash = Scaleform_String_BernsteinHashFunctionCIS(str, length, 0x1505);
    return Scaleform_HashSetBase_add_void_Scaleform_GFx_FontManager_NodePtr_u_int64(arg1, arg2, arg3, (((uint64_t)combined | (uint64_t)providerFlags) & 3) ^ hash);
}
}   // namespace ns_Scaleform_HashSetBase_Add_void_Scaleform_GFx_FontManager_NodePtr

// @f4 0x1422dd730
namespace ns_Scaleform_HashSetBase_Get_Scaleform_GFx_FontHandle {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndex_Scaleform_GFx_FontHandle(Object* object);

Element* Scaleform_HashSetBase_Get_Scaleform_GFx_FontHandle(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndex_Scaleform_GFx_FontHandle(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_Get_Scaleform_GFx_FontHandle

// @f4 0x1422dd760
namespace ns_Scaleform_HashSetBase_Get_Scaleform_GFx_FontManager_FontKey {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndex_Scaleform_GFx_FontManager_FontKey(Object* object);

Element* Scaleform_HashSetBase_Get_Scaleform_GFx_FontManager_FontKey(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndex_Scaleform_GFx_FontManager_FontKey(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_Get_Scaleform_GFx_FontManager_FontKey

// @f4 0x1422dd7a0
namespace ns_Scaleform_HashSetBase_RemoveAlt_Scaleform_GFx_FontHandle {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};
template <class T, int SID> struct AllocatorDH {};

class String {
public:
    struct DataDesc {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
    };
    uintptr_t HeapTypeBits;

    __forceinline DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const {
        return GetData()->Size & 0x7fffffffffffffffULL;
    }
    __forceinline const char* ToCStr() const {
        return GetData()->Data;
    }
    static uint64_t BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    template <class K>
    __forceinline bool operator==(const K& src) const { return First == src; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {
        template <class K>
        __forceinline uint64_t operator()(const K& data) const {
            return HashF()(data);
        }
    };
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    __forceinline Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class K>
    void RemoveAlt(const K& key);

    struct Iterator {
        HashSetBase* pHash;
        int64_t Index;

        template <class K>
        void RemoveAlt(const K& key);
    };
};

namespace GFx {
class FontData {
public:
    virtual ~FontData();
    virtual const char* GetName() const;
    uint8_t unk08[0x14];
    uint32_t Flags;
};
class FontHandle {
public:
    uint8_t unk00[0x18];
    uint32_t OverriddenFontFlags;
    uint32_t unk1c;
    String FontName;
    uint64_t unk28;
    FontData* pFont;
};
class FontManager {
public:
    struct NodePtr {
        FontHandle* pNode;
        bool IsSearch;
        __forceinline NodePtr(FontHandle* p) : pNode(p), IsSearch(false) {}
        __forceinline NodePtr(const NodePtr& o) : pNode(o.pNode), IsSearch(o.IsSearch) {}
        bool operator==(const NodePtr& o) const;
    };
    struct NodePtrHashOp {
        __forceinline uint64_t operator()(FontHandle* p) const {
            const char* name;
            if (p->FontName.GetSize() == 0) {
                name = p->pFont->GetName();
            } else {
                name = p->FontName.ToCStr();
            }
            uint32_t f1 = p->OverriddenFontFlags;
            uint32_t f2 = p->pFont->Flags;
            uint32_t flags = (f1 | f2) & 3;
            uint64_t h = String::BernsteinHashFunctionCIS(name, strlen(name), 5381);
            return h ^ ((flags | f2) & 3);
        }
    };
};
}
}

typedef Scaleform::GFx::FontManager::NodePtr NodeT;
typedef Scaleform::GFx::FontManager::NodePtrHashOp AltHashF_T;
typedef Scaleform::HashsetCachedEntry<NodeT, AltHashF_T> EntryT;
typedef Scaleform::HashSetBase<NodeT, AltHashF_T, AltHashF_T, Scaleform::AllocatorLH<NodeT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1422dd7a0
template <>
template <>
void TargetHashSet::RemoveAlt<Scaleform::GFx::FontHandle* >(Scaleform::GFx::FontHandle* const& key)
{
    if (pTable == 0)
        return;

    uint64_t hashValue = AltHashF_T()(key);
    int64_t index = hashValue & pTable->SizeMask;

    EntryT* e = &E(index);

    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != static_cast<uint64_t>(index)))
        return;

    int64_t naturalIndex = index;
    int64_t prevIndex = -1;

    while ((e->GetCachedHash(pTable->SizeMask) != static_cast<uint64_t>(naturalIndex)) || !(e->Value == key)) {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1)
            return;
        e = &E(index);
    }

    if (naturalIndex == index) {
        if (!e->IsEndOfChain()) {
            EntryT* nextEntry = &E(e->NextInChain);
            e->Clear();
            new (e) EntryT(*nextEntry);
            e = nextEntry;
        }
    } else {
        E(prevIndex).NextInChain = e->NextInChain;
    }

    e->Clear();
    pTable->EntryCount--;
}
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_Scaleform_GFx_FontHandle

// @f4 0x1422dd920
namespace ns_Scaleform_HashSetBase_Iterator_RemoveAlt_Scaleform_GFx_FontManager_NodePtr {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};
template <class T, int SID> struct AllocatorDH {};

class String {
public:
    struct DataDesc {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
    };
    uintptr_t HeapTypeBits;

    __forceinline DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const {
        return GetData()->Size & 0x7fffffffffffffffULL;
    }
    __forceinline const char* ToCStr() const {
        return GetData()->Data;
    }
    static uint64_t BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    template <class K>
    __forceinline bool operator==(const K& src) const { return First == src; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {
        template <class K>
        __forceinline uint64_t operator()(const K& data) const {
            return HashF()(data);
        }
    };
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    __forceinline Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class K>
    void RemoveAlt(const K& key);

    struct Iterator {
        HashSetBase* pHash;
        int64_t Index;

        template <class K>
        void RemoveAlt(const K& key);
    };
};

namespace GFx {
class FontData {
public:
    virtual ~FontData();
    virtual const char* GetName() const;
    uint8_t unk08[0x14];
    uint32_t Flags;
};
class FontHandle {
public:
    uint8_t unk00[0x18];
    uint32_t OverriddenFontFlags;
    uint32_t unk1c;
    String FontName;
    uint64_t unk28;
    FontData* pFont;
};
class FontManager {
public:
    struct NodePtr {
        FontHandle* pNode;
        bool IsSearch;
        __forceinline NodePtr(const NodePtr& o) : pNode(o.pNode), IsSearch(o.IsSearch) {}
        bool operator==(const NodePtr& o) const;
    };
    struct NodePtrHashOp {
        __forceinline uint64_t operator()(const NodePtr& n) const {
            FontHandle* p = n.pNode;
            const char* name;
            if (p->FontName.GetSize() == 0) {
                name = p->pFont->GetName();
            } else {
                name = p->FontName.ToCStr();
            }
            uint32_t f1 = p->OverriddenFontFlags;
            uint32_t f2 = p->pFont->Flags;
            uint32_t flags = (f1 | f2) & 3;
            uint64_t h = String::BernsteinHashFunctionCIS(name, strlen(name), 5381);
            return h ^ ((flags | f2) & 3);
        }
    };
};
}
}

typedef Scaleform::GFx::FontManager::NodePtr NodeT;
typedef Scaleform::GFx::FontManager::NodePtrHashOp AltHashF_T;
typedef Scaleform::HashsetCachedEntry<NodeT, AltHashF_T> EntryT;
typedef Scaleform::HashSetBase<NodeT, AltHashF_T, AltHashF_T, Scaleform::AllocatorLH<NodeT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1422dd920
template <>
template <>
void TargetHashSet::Iterator::RemoveAlt<NodeT >(const NodeT& key)
{
    TargetHashSet* ph = pHash;
    uint64_t hashValue = AltHashF_T()(key);
    int64_t index = hashValue & ph->pTable->SizeMask;

    EntryT* e = &ph->E(index);

    if (e->IsEmpty() || (e->GetCachedHash(ph->pTable->SizeMask) != static_cast<uint64_t>(index)))
        return;

    int64_t naturalIndex = index;
    int64_t prevIndex = -1;

    while ((e->GetCachedHash(ph->pTable->SizeMask) != static_cast<uint64_t>(naturalIndex)) || !(e->Value == key)) {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1)
            return;
        e = &ph->E(index);
    }

    if (index == Index) {
        if (naturalIndex == index) {
            if (!e->IsEndOfChain()) {
                EntryT* nextEntry = &ph->E(e->NextInChain);
                e->Clear();
                new (e) EntryT(*nextEntry);
                Index--;
                e = nextEntry;
            }
        } else {
            ph->E(prevIndex).NextInChain = e->NextInChain;
        }

        e->Clear();
        ph->pTable->EntryCount--;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_RemoveAlt_Scaleform_GFx_FontManager_NodePtr

// @f4 0x1422ddaa0
namespace ns_Scaleform_HashSetBase_add_void_Scaleform_GFx_FontHandle_u_int64 {
// src: PC_PDB_2019 0x1422ddaa0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace GFx {
class FontHandle;
}

struct __declspec(align(16)) NodePtr
{
    GFx::FontHandle* pNode;
    bool SearchedForNonDeviceFont;

    NodePtr() { }
    NodePtr(GFx::FontHandle* pnode) : pNode(pnode), SearchedForNonDeviceFont(false) { }
    NodePtr(const NodePtr& o) : pNode(o.pNode), SearchedForNonDeviceFont(o.SearchedForNonDeviceFont) { }
};

struct CachedEntry
{
    SPInt NextInChain;
    UPInt HashValue;
    NodePtr Value;

    CachedEntry() : NextInChain(-2) { }
    CachedEntry(const NodePtr& key, SPInt next) : NextInChain(next), Value(key) { }
    CachedEntry(const CachedEntry& e)
        : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) { }
    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt mask) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
};

struct TableType
{
    UPInt EntryCount;
    UPInt SizeMask;
};

struct HashSetBaseView
{
    TableType* pTable;

    CachedEntry& E(UPInt index)
    {
        return *(((CachedEntry*) (pTable + 1)) + index);
    }
};

} // namespace Scaleform

extern "C" void Scaleform_HashSetBase_setRawCapacity_GFx_FontManager(void* self, void* context, unsigned __int64 capacity);

// src: PC_PDB_2019 0x1422ddaa0
void Scaleform_HashSetBase_add_void_Scaleform_GFx_FontHandle_u_int64(Scaleform::HashSetBaseView* self,
                   void* pmemAddr,
                   Scaleform::GFx::FontHandle* const& key,
                   Scaleform::UPInt hashValue)
{
    // CheckExpand (inlined)
    if (!self->pTable)
        Scaleform_HashSetBase_setRawCapacity_GFx_FontManager(self, pmemAddr, 8);
    else if (self->pTable->EntryCount * 5 > self->pTable->SizeMask * 4 + 4)
        Scaleform_HashSetBase_setRawCapacity_GFx_FontManager(self, pmemAddr, self->pTable->SizeMask * 2 + 2);

    hashValue &= self->pTable->SizeMask;
    ++self->pTable->EntryCount;

    Scaleform::UPInt index = hashValue;
    Scaleform::CachedEntry* naturalEntry = &self->E(index);

    if (naturalEntry->IsEmpty())
    {
        new (naturalEntry) Scaleform::CachedEntry(Scaleform::NodePtr(key), -1);
    }
    else
    {
        Scaleform::UPInt blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & self->pTable->SizeMask;
        } while (!self->E(blankIndex).IsEmpty());

        Scaleform::CachedEntry* blankEntry = &self->E(blankIndex);

        if (naturalEntry->GetCachedHash(self->pTable->SizeMask) == index)
        {
            new (blankEntry) Scaleform::CachedEntry(*naturalEntry);
            unsigned char npbuf[16];
            *(Scaleform::GFx::FontHandle**)npbuf = key;
            npbuf[8] = 0;
            memcpy(&naturalEntry->Value, npbuf, 16);
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            Scaleform::SPInt collidedIndex = (Scaleform::SPInt)naturalEntry->GetCachedHash(self->pTable->SizeMask);
            for (;;)
            {
                Scaleform::CachedEntry* e = &self->E(collidedIndex);
                if (e->NextInChain == (Scaleform::SPInt)index)
                {
                    new (blankEntry) Scaleform::CachedEntry(*naturalEntry);
                    e->NextInChain = (Scaleform::SPInt)blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            unsigned char npbuf[16];
            *(Scaleform::GFx::FontHandle**)npbuf = key;
            npbuf[8] = 0;
            memcpy(&naturalEntry->Value, npbuf, 16);
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_add_void_Scaleform_GFx_FontHandle_u_int64

// @f4 0x1422ddc20
namespace ns_Scaleform_HashSetBase_add_void_Scaleform_GFx_FontManager_NodePtr_u_int64 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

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
    __forceinline uint64_t operator()(const T& data) const {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
    }
};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };

    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void CheckExpand(void* pmemAddr);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);

    __forceinline void checkExpandInline(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, 8);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);
};

namespace GFx {
class FontHandle {};
class FontManager {
public:
    struct NodePtr {
        FontHandle* pNode;
        bool bFlag;
        __forceinline NodePtr(const NodePtr& o) : pNode(o.pNode), bFlag(o.bFlag) {}
    };
    struct NodePtrHashOp {};
};
}

typedef GFx::FontManager::NodePtr ValT;
typedef GFx::FontManager::NodePtrHashOp HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorLH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1422ddc20
template <>
template <>
void TargetHashSet::add<ValT >(void* pmemAddr, const ValT& key, uint64_t hashValue)
{
    CheckExpand(pmemAddr);

    hashValue &= pTable->SizeMask;
    uint64_t index = hashValue;
    pTable->EntryCount++;

    EntryT* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) EntryT(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryT* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;) {
                EntryT* e = &E(collidedIndex);
                if (e->NextInChain == static_cast<int64_t>(index)) {
                    new (blankEntry) EntryT(*naturalEntry);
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
}
}   // namespace ns_Scaleform_HashSetBase_add_void_Scaleform_GFx_FontManager_NodePtr_u_int64

// @f4 0x1422ddd60
namespace ns_Scaleform_HashSetBase_findIndex_Scaleform_GFx_FontHandle {
struct VTableObj;

struct VTableObjVtbl {
    void* unk00;
    const char* (*unk08)(VTableObj* self);
};

struct VTableObj {
    VTableObjVtbl* vtbl;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t flags1c;
};

struct StringObj {
    uint64_t unk00;
    uint32_t unk08;
    char text[1];
};

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t flags18;
    uint32_t unk1c;
    uint64_t taggedString;
    uint64_t unk28;
    VTableObj* obj30;
};

struct TableState {
    uint64_t unk00;
    uint64_t mask;
};

struct Table {
    TableState* state;
};

uint64_t Scaleform_String_BernsteinHashFunctionCIS(const char* text, size_t length, uint32_t seed);
uint64_t Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_FontHandle_u_int64(Table* table, Node** key, uint64_t value);

uint64_t Scaleform_HashSetBase_findIndex_Scaleform_GFx_FontHandle(Table* table, Node** key)
{
    if (table->state == 0)
        return (uint64_t)-1;

    Node* node = *key;
    StringObj* strObj = (StringObj*)(node->taggedString & ~(uint64_t)3);
    const char* text;
    if ((strObj->unk00 & 0x7fffffffffffffffULL) == 0) {
        VTableObj* obj = node->obj30;
        text = obj->vtbl->unk08(obj);
    } else {
        text = strObj->text;
    }

    VTableObj* obj = node->obj30;
    uint32_t flags18 = node->flags18;
    uint32_t objFlags = obj->flags1c;
    uint32_t flags = (flags18 | objFlags) & 3;
    size_t length = strlen(text);
    uint64_t hash = Scaleform_String_BernsteinHashFunctionCIS(text, length, 0x1505);
    uint64_t value = (hash ^ ((flags | objFlags) & 3)) & table->state->mask;
    return Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_FontHandle_u_int64(table, key, value);
}
}   // namespace ns_Scaleform_HashSetBase_findIndex_Scaleform_GFx_FontHandle

// @f4 0x1422dde20
namespace ns_Scaleform_HashSetBase_findIndex_Scaleform_GFx_FontManager_FontKey {
struct HashContext {
    void* table;
};

struct NameInfo {
    const char* name;
    uint32_t flags;
};

struct TableBlock {
    uint64_t unk00;
    uint64_t mask;
};

uint64_t Scaleform_String_BernsteinHashFunctionCIS(const char* name, size_t length, uint32_t seed);
uint64_t Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_FontManager_FontKey_u_int64(HashContext* context, NameInfo* info, uint64_t value);

uint64_t Scaleform_HashSetBase_findIndex_Scaleform_GFx_FontManager_FontKey(HashContext* context, NameInfo* info)
{
    if (context->table == 0)
        return (uint64_t)-1;

    const char* name = info->name;
    size_t length = strlen(name);

    uint32_t flags = info->flags;
    uint64_t hash = Scaleform_String_BernsteinHashFunctionCIS(name, length, 0x1505);
    uint64_t value = (hash ^ (flags & 3)) & ((TableBlock*)context->table)->mask;
    return Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_FontManager_FontKey_u_int64(context, info, value);
}
}   // namespace ns_Scaleform_HashSetBase_findIndex_Scaleform_GFx_FontManager_FontKey

// @f4 0x1422ddea0
namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_FontHandle_u_int64 {
// src: PC_PDB_2019 0x1422ddea0

namespace Scaleform {

class String {
public:
    static int CompareNoCase(const char* pstr1, const char* pstr2);
};

struct StringData {
    unsigned __int64 Size;
    long RefCount;
    char Data[1];
};

class StringLH {
    StringData* pData;

public:
    StringData* GetData() const
    {
        return (StringData*)((unsigned __int64)pData & ~(unsigned __int64)3);
    }
    bool IsEmpty() const
    {
        return (GetData()->Size & 0x7fffffffffffffffull) == 0;
    }
    const char* ToCStr() const { return GetData()->Data; }
};

namespace GFx {

class Font {
public:
    virtual ~Font();
    virtual const char* GetName() const;

    char pad0[0x14];
    unsigned FontFlags;

    unsigned GetFontFlags() const { return FontFlags; }
};

enum FontFlagBits {
    FF_CreateFont_Mask = 0x00000010,
    FF_DeviceFont      = 0x00000100,
    FF_BoldItalic      = 0x00000203
};

class FontHandle {
public:
    char pad0[0x18];
    unsigned OverridenFontFlags;
    unsigned pad1;
    StringLH FontName;
    float FontScaleFactor;
    unsigned pad2;
    Font* pFont;

    Font* GetFont() const { return pFont; }
    unsigned GetFontFlags() const { return pFont->GetFontFlags() | OverridenFontFlags; }
    const char* GetFontName() const
    {
        return FontName.IsEmpty() ? pFont->GetName() : FontName.ToCStr();
    }
};

struct NodePtr {
    FontHandle* pNode;
    mutable bool SearchedForNonDeviceFont;

    NodePtr() { }
    NodePtr(FontHandle* pnode) : pNode(pnode), SearchedForNonDeviceFont(false) { }
    NodePtr(const NodePtr& other) : pNode(other.pNode),
        SearchedForNonDeviceFont(other.SearchedForNonDeviceFont) { }

    bool operator==(const NodePtr& other) const
    {
        if (pNode == other.pNode)
            return true;
        enum { FontFlagsMask = FF_CreateFont_Mask | FF_DeviceFont | FF_BoldItalic };
        unsigned ourFlags   = pNode->GetFontFlags() & FontFlagsMask;
        unsigned otherFlags = other.pNode->GetFontFlags() & FontFlagsMask;
        return ((ourFlags == otherFlags) &&
            !String::CompareNoCase(pNode->GetFontName(), other.pNode->GetFontName()));
    }
};

} // namespace GFx
} // namespace Scaleform

namespace Scaleform {

struct HashTableHeader {
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct CachedEntry {
    __int64 NextInChain;
    unsigned __int64 HashValue;
    GFx::NodePtr Value;
};

struct HashSetBaseView {
    HashTableHeader* pTable;

    const CachedEntry& E(unsigned __int64 index) const
    {
        return ((const CachedEntry*)(pTable + 1))[index];
    }
};

} // namespace Scaleform

// src: PC_PDB_2019 0x1422ddea0
__int64 Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_FontHandle_u_int64(const Scaleform::HashSetBaseView* self,
                      Scaleform::GFx::FontHandle* const& key,
                      unsigned __int64 hashValue)
{
    unsigned __int64 index = hashValue;
    const Scaleform::CachedEntry* e = &self->E(index);

    if (e->NextInChain == -2 || e->HashValue != index)
        return -1;

    for (;;)
    {
        if (e->HashValue == hashValue && e->Value == key)
            return index;

        index = e->NextInChain;
        if (index == (unsigned __int64)-1)
            return -1;

        e = &self->E(index);
    }
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_FontHandle_u_int64

// @f4 0x1422ddfd0
namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_FontManager_FontKey_u_int64 {
// src: PC_PDB_2019 0x1422ddfd0

namespace Scaleform {
class String {
public:
    static int CompareNoCase(const char* a, const char* b);
};
}

struct Font {
    virtual const char* slot0();
    virtual const char* getName();
    char pad08[0x14];               // +0x08..0x1b
    unsigned int Flags;             // +0x1c
};

struct Node {
    void* vptr;                     // +0x00
    char pad08[0x10];               // +0x08..0x17
    unsigned int FontStyle;         // +0x18
    char pad1c[4];                  // +0x1c
    uintptr_t NameData;             // +0x20
    char pad28[8];                  // +0x28..0x2f
    Font* pFont;                    // +0x30
    unsigned int fontFlags() const { return pFont->Flags; }
    const char* fontName() const { return pFont->getName(); }
};

struct FontKey {
    const char* pFontName;          // +0x00
    unsigned int FontStyle;         // +0x08
};

struct NodePtr {
    Node* pNode;                    // +0x00
    char pad08[8];                  // +0x08..0x0f
    bool operator==(const FontKey& key) const
    {
        unsigned int flags = key.FontStyle;
        unsigned int wanted = flags & 0x313u;
        unsigned int mask = ((flags & 0x300u) ? 0x300u : 0u) | (flags & 0x10u) | 3u;
        unsigned int allowed = pNode->fontFlags() | pNode->FontStyle;
        if ((mask & allowed) != wanted)
            return false;
        uintptr_t base = pNode->NameData & ~3ull;
        const char* name;
        if ((*(uint64_t*)base & 0x7fffffffffffffffULL) == 0)
            name = pNode->fontName();
        else
            name = (const char*)(base + 0xc);
        return Scaleform::String::CompareNoCase(name, key.pFontName) == 0;
    }
};

struct Entry {
    int64_t Next;                   // +0x00
    uint64_t Hash;                  // +0x08
    NodePtr Value;                  // +0x10 (16 bytes)
};
struct Table {
    char hdr[0x10];                 // +0x00
    Entry entries[1];               // +0x10
};
struct HashSet {
    Table* pTable;                  // +0x00
};

__int64 Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_FontManager_FontKey_u_int64(HashSet* self, const FontKey* key, uint64_t hashValue)
{
    uint64_t index = hashValue;
    const Entry* e = &self->pTable->entries[index];

    if (e->Next == -2 || e->Hash != index)
        return -1;

    for (;;)
    {
        if (e->Hash == hashValue && e->Value == *key)
            return index;

        index = e->Next;
        if (index == (uint64_t)-1)
            return -1;
        e = &self->pTable->entries[index];
    }
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_FontManager_FontKey_u_int64

// @f4 0x1422de250
namespace ns_Scaleform_GFx_FontHandle_ctor_Scaleform_GFx_FontHandle {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    void* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};

extern unsigned char Scaleform_GFx_FontHandle_vftable[];
void Scaleform_GFx_Resource_AddRef(void*);
void Scaleform_Render_Text_FontHandle_ctor_Scaleform_Render_Text_FontHandle(void*, void*);

void* Scaleform_GFx_FontHandle_ctor_Scaleform_GFx_FontHandle(Object* apArg1, Object2* apArg2)
{
    Scaleform_Render_Text_FontHandle_ctor_Scaleform_Render_Text_FontHandle(apArg1, apArg2);
    apArg1->m0 = Scaleform_GFx_FontHandle_vftable;
    if (apArg2->m38 != 0)
    {
        Scaleform_GFx_Resource_AddRef(apArg2->m38);
    }
    apArg1->m38 = apArg2->m38;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_FontHandle_ctor_Scaleform_GFx_FontHandle

// @f4 0x1422de2a0
namespace ns_Scaleform_Render_Text_FontHandle_ctor_Scaleform_Render_Text_FontHandle {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1422de2a0 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_Render_Text_FontHandle_vftable[];
void Scaleform_RefCountImpl_AddRef(uint8_t*);
void Scaleform_StringLH_CopyConstructHelper(uint8_t*, uint8_t*);

struct Vol_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

uint64_t Scaleform_Render_Text_FontHandle_ctor_Scaleform_Render_Text_FontHandle(uint8_t* a0, uint8_t* a1)
{
    *(uint64_t*)(a0) = (uint64_t)Scaleform_RefCountImplCore_vftable;
    ((Vol_8_uint32_t*)(a0))->f = 1;
    *(uint64_t*)(a0) = (uint64_t)Scaleform_Render_Text_FontHandle_vftable;
    *(uint64_t*)((a0 + 0x20) - 0x10) = *(uint64_t*)(a1 + 0x10);
    *(uint32_t*)((a0 + 0x20) - 0x8) = *(uint32_t*)(a1 + 0x18);
    Scaleform_StringLH_CopyConstructHelper((a0 + 0x20), (a1 + 0x20));
    *(uint32_t*)(a0 + 0x28) = *(uint32_t*)(a1 + 0x28);
    if ((*(uint64_t*)(a1 + 0x30) != (uint64_t)0)) {
        Scaleform_RefCountImpl_AddRef((uint8_t*)*(uint64_t*)(a1 + 0x30));
    }
    *(uint64_t*)(a0 + 0x30) = *(uint64_t*)(a1 + 0x30);
    return (uint64_t)a0;
}
}   // namespace ns_Scaleform_Render_Text_FontHandle_ctor_Scaleform_Render_Text_FontHandle

// @f4 0x1422de3d0
namespace ns_Scaleform_GFx_FontManager_ctor_GFx_FontManager_2 {
// src: PC_PDB_2019 0x1422de3d0
// Scaleform::GFx::FontManager::FontManager(ResourceWeakLib* pweakLib, FontManagerStates* pstate)
// (Scaleform/GFx/GFx_FontManager.cpp): a font manager that looks fonts up through a weak resource library.

extern const void* const Scaleform_GFx_FontManager_vftable[];   // Scaleform::GFx::FontManager vtable

namespace Scaleform
{
    // src: PC_PDB_2019 (Scaleform::String, reduced)
    class String
    {
    public:
        String();
        ~String();

        void* pData;
    };

    // src: Scaleform SDK (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

    // src: Scaleform SDK (Ptr<C>, reduced)
    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    // src: Scaleform SDK (HashSetLH: a pointer to the table)
    template <class C>
    class HashSetLH
    {
    public:
        HashSetLH() : pTable(0) {}

        void* pTable;
    };

    // src: Scaleform SDK (Array: data, size, capacity)
    template <class T>
    class Array
    {
    public:
        Array() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        size_t Size;
        size_t Capacity;
    };

namespace Render
{
namespace Text
{
    // src: PC_PDB_2019 (Scaleform::Render::Text::FontManagerBase, reduced)
    class __declspec(novtable) FontManagerBase : public RefCountImplCore
    {
    protected:
        // The final class's vtable is not named in the symbol map: it is passed in.
        FontManagerBase(const void* const* pvtable) { *reinterpret_cast<const void* const**>(this) = pvtable; }
    };
}
}

namespace GFx
{
    class MovieDataDef;
    class MovieDefImpl;
    class MovieImpl;
    class FontHandle;
    class ResourceWeakLib;
    class FontManagerStates;

    // src: PC_PDB_2019 (Scaleform::GFx::FontMap)
    class FontMap
    {
    public:
        enum MapFontFlags
        {
            MFF_Original = 0x10
        };

        // src: PC_PDB_2019 (Scaleform::GFx::FontMap::MapEntry)
        class MapEntry
        {
        public:
            MapEntry() : ScaleFactor(1.0f), Flags(MFF_Original) {}

            String Name;            // 00
            float ScaleFactor;      // 08
            MapFontFlags Flags;     // 0c
        };
    };

    // src: PC_PDB_2019 (Scaleform::GFx::FontManager)
    class __declspec(novtable) FontManager : public Render::Text::FontManagerBase
    {
    public:
        struct NodePtr;

        FontManager(ResourceWeakLib* pweakLib, FontManagerStates* pstate);

    private:
        void commonInit();

        HashSetLH<NodePtr> CreatedFonts;            // 10
        Array<Ptr<MovieDataDef> > FontMovies;       // 18
        MovieDefImpl* pDefImpl;                     // 30
        ResourceWeakLib* pWeakLib;                  // 38
        FontManagerStates* pState;                  // 40
        Ptr<FontHandle> pEmptyFont;                 // 48
        FontMap::MapEntry FontMapEntry;             // 50
        MovieImpl* pMovie;                          // 60
        Ptr<FontHandle> pIMECandidateFont;          // 68
    };

    FontManager::FontManager(ResourceWeakLib* pweakLib, FontManagerStates* pstate) throw()
        : FontManagerBase(Scaleform_GFx_FontManager_vftable)
    {
        pMovie = 0;
        pDefImpl = 0;
        pWeakLib = pweakLib;
        pState = pstate;
        commonInit();
    }
}
}
}   // namespace ns_Scaleform_GFx_FontManager_ctor_GFx_FontManager_2

// @f4 0x1422de4d0
namespace ns_Scaleform_GFx_FontMap_MapEntry_ctor_void {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

void Scaleform_String_ctor_void(void*);

void* Scaleform_GFx_FontMap_MapEntry_ctor_void(Object* apArg1)
{
    Scaleform_String_ctor_void(apArg1);
    apArg1->m8 = 0x3f800000;
    apArg1->mc = 0x10;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_FontMap_MapEntry_ctor_void

// @f4 0x1422de530
namespace ns_Scaleform_GFx_MovieDefImpl_SearchInfo_ctor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

void Scaleform_String_ctor_void(void*);

void* Scaleform_GFx_MovieDefImpl_SearchInfo_ctor(Object* apArg1)
{
    apArg1->m8 = 0;
    Scaleform_String_ctor_void(&apArg1->m10);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_SearchInfo_ctor

// @f4 0x1422de560
namespace ns_Scaleform_Array_dtor_GFx_FontManager {
void Scaleform_GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_Array_dtor_GFx_FontManager(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_Array_dtor_GFx_FontManager

// @f4 0x1422de5d0
namespace ns_Scaleform_ArrayBase_dtor_GFx_FontManager {
void Scaleform_GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor_GFx_FontManager(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_GFx_FontManager

// @f4 0x1422de640
namespace ns_Scaleform_ArrayData_dtor_GFx_FontManager {
void Scaleform_GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayData_dtor_GFx_FontManager(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_ArrayData_dtor_GFx_FontManager

// @f4 0x1422de6b0
namespace ns_Scaleform_ArrayDataBase_dtor_GFx_FontManager {
void Scaleform_GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_GFx_FontManager(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_GFx_FontManager

// @f4 0x1422de720
namespace ns_Scaleform_HashSet_dtor_GFx_FontManager {
// src: PC_PDB_2019 0x1422de720
// Scaleform HashSet destructor: frees every used entry (NextInChain -2 = empty), then the table through the global heap.
class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void Free(void* p); // slot 12
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

struct Entry
{
    __int64 NextInChain;
    char rest[0x20 - 8];
    bool IsEmpty() const { return NextInChain == -2; }
    void Free() { NextInChain = -2; }
};

struct TableType
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct HashSet_1422de720
{
    Entry& E(unsigned __int64 index) { return ((Entry*)(pTable + 1))[index]; }
    ~HashSet_1422de720()
    {
        if (pTable)
        {
            for (unsigned __int64 i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Scaleform_Memory_pGlobalHeap->Free(pTable);
            pTable = 0;
        }
    }
    TableType* pTable;
};

void Scaleform_HashSet_dtor_GFx_FontManager(HashSet_1422de720* p)
{
    p->~HashSet_1422de720();
}
}   // namespace ns_Scaleform_HashSet_dtor_GFx_FontManager

// @f4 0x1422de790
namespace ns_Scaleform_HashSetBase_dtor_GFx_FontManager {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetCachedEntry {};

namespace GFx {
namespace FontManager {

struct NodePtr
{
    char payload[0x18];
};
struct NodePtrHashOp {};

}
}

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    GFx::FontManager::NodePtr value;
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x1422de790
template <>
HashSetBase<GFx::FontManager::NodePtr, GFx::FontManager::NodePtrHashOp, GFx::FontManager::NodePtrHashOp,
            AllocatorLH<GFx::FontManager::NodePtr, 2>, HashsetCachedEntry<GFx::FontManager::NodePtr, GFx::FontManager::NodePtrHashOp> >::~HashSetBase()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetEntry& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
                entry.nextInChain = -2;
        }
        GlobalHeap::get().Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace ns_Scaleform_HashSetBase_dtor_GFx_FontManager

// @f4 0x1422de7f0
namespace ns_Scaleform_HashSetLH_dtor_GFx_FontManager {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetCachedEntry {};

namespace GFx {
namespace FontManager {

struct NodePtr
{
    char payload[0x18];
};
struct NodePtrHashOp {};

}
}

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    GFx::FontManager::NodePtr value;
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase()
    {
        if (pTable)
        {
            uint64_t mask = pTable->sizeMask;
            for (uint64_t i = 0; i <= mask; ++i)
            {
                SetEntry& entry = pTable->entries[i];
                if (entry.nextInChain != -2)
                    entry.nextInChain = -2;
            }
            GlobalHeap::get().Free(pTable);
            pTable = 0;
        }
    }

    SetTable* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class HashF, class AltHashF, int SID, class Entry>
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
public:
    ~HashSetLH();
};

// src: PC_PDB_2019 0x1422de7f0
template <>
HashSetLH<GFx::FontManager::NodePtr, GFx::FontManager::NodePtrHashOp, GFx::FontManager::NodePtrHashOp, 2,
          HashsetCachedEntry<GFx::FontManager::NodePtr, GFx::FontManager::NodePtrHashOp> >::~HashSetLH()
{
}

}
}   // namespace ns_Scaleform_HashSetLH_dtor_GFx_FontManager

// @f4 0x1422de870
namespace ns_Scaleform_GFx_FontManager_dtor {
// src: PC_PDB_2019 0x1422de870

struct ScaleformHeap {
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
    virtual void Free(void* ptr);
};

extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern void* Scaleform_GFx_FontManager_vftable[];
extern void* Scaleform_Render_Text_FontManagerBase_vftable[];

void Scaleform_RefCountImpl_Release(void* apRefCountVImpl);
void Scaleform_RefCountImplCore_dtor(void* apRefCountImplCore);

namespace Scaleform {

namespace GFx {
class Resource {
public:
    void Release();
};
class MovieDataDef : public Resource {};
class FontHandle;
class MovieDefImpl;
class ResourceWeakLib;
class FontManagerStates;
class MovieImpl;
} // namespace GFx

template <class T>
class RefPtr {
public:
    T* pObject;

    ~RefPtr() {
        if (pObject) {
            Scaleform_RefCountImpl_Release(pObject);
        }
    }
};

template <class T>
class ResourcePtr {
public:
    T* pObject;

    ~ResourcePtr() {
        if (pObject) {
            pObject->Release();
        }
    }
};

struct StringDataDesc {
    size_t Size;
    volatile long RefCount;
};

class String {
public:
    uintptr_t pData;

    ~String() {
        StringDataDesc* desc = reinterpret_cast<StringDataDesc*>(pData & ~uintptr_t(3));
        if (_InterlockedDecrement(&desc->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(desc);
        }
    }
};

struct HashEntry {
    intptr_t NextInChain;
    uint8_t pad08[0x18];
};

struct HashTable {
    size_t EntryCount;
    size_t SizeMask;
    HashEntry Entries[1];
};

class CreatedFontsHashSet {
public:
    HashTable* pTable;

    ~CreatedFontsHashSet() {
        if (pTable) {
            for (size_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
                HashEntry& e = pTable->Entries[i];
                if (e.NextInChain != -2) {
                    e.NextInChain = -2;
                }
            }
            Scaleform_Memory_pGlobalHeap->Free(pTable);
            pTable = 0;
        }
    }
};

class FontMoviesArray {
public:
    ResourcePtr<GFx::MovieDataDef>* Data;
    size_t Size;
    size_t PolicyCapacity;

    ~FontMoviesArray() {
        size_t count = Size;
        ResourcePtr<GFx::MovieDataDef>* p = Data + count - 1;
        while (count) {
            p->~ResourcePtr<GFx::MovieDataDef>();
            --p;
            --count;
        }
        if (Data) {
            Scaleform_Memory_pGlobalHeap->Free(Data);
        }
    }
};

struct FontMapEntryStruct {
    String Name;
    uint64_t Extra;
};

struct FontManager {
    void** vtable;                                  // 00
    int32_t RefCount;                               // 08
    uint32_t pad0C;                                 // 0C
    CreatedFontsHashSet CreatedFonts;               // 10
    FontMoviesArray FontMovies;                     // 18
    GFx::MovieDefImpl* pDefImpl;                    // 30
    GFx::ResourceWeakLib* pWeakLib;                 // 38
    GFx::FontManagerStates* pState;                 // 40
    RefPtr<GFx::FontHandle> pEmptyFont;             // 48
    FontMapEntryStruct FontMapEntry;                // 50
    GFx::MovieImpl* pMovie;                         // 60
    RefPtr<GFx::FontHandle> pIMECandidateFont;      // 68

    void Scaleform_GFx_FontManager_dtor();
};

void FontManager::Scaleform_GFx_FontManager_dtor() {
    vtable = Scaleform_GFx_FontManager_vftable;
    pIMECandidateFont.~RefPtr<GFx::FontHandle>();
    FontMapEntry.Name.~String();
    pEmptyFont.~RefPtr<GFx::FontHandle>();
    FontMovies.~FontMoviesArray();
    CreatedFonts.~CreatedFontsHashSet();
    vtable = Scaleform_Render_Text_FontManagerBase_vftable;
    Scaleform_RefCountImplCore_dtor(this);
}

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_FontManager_dtor

// @f4 0x1422de9b0
namespace ns_Scaleform_GFx_MovieDefImpl_SearchInfo_dtor {
struct Object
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

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uintptr_t blockHandle;
};

extern Object* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor_GFx_MovieDef_5(void* object);

void Scaleform_GFx_MovieDefImpl_SearchInfo_dtor(Owner* owner)
{
    void* block = (void*)(owner->blockHandle & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)((uint8_t*)block + 8)) == 0)
        Scaleform_Memory_pGlobalHeap->unk60(block);
    Scaleform_HashSetBase_dtor_GFx_MovieDef_5(&owner->unk08);
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_SearchInfo_dtor

// @f4 0x1422de9f0
namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_75_operator_new {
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_75_operator_new(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x4b;
    Scaleform_Memory_pGlobalHeap->vf14(apArg2, apArg1, &tmp);
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_75_operator_new

// @f4 0x1422dea20
namespace ns_Scaleform_Ptr_Scaleform_GFx_FontHandle_operator_assign_GFx_FontManager {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_FontHandle_operator_assign(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FontHandle_operator_assign_GFx_FontManager

// @f4 0x1422dea60
namespace ns_Scaleform_Ptr_Scaleform_GFx_FontLib_operator_assign_Scaleform_GFx_FontLib {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_FontLib_operator_assign_Scaleform_GFx_FontLib(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FontLib_operator_assign_Scaleform_GFx_FontLib

// @f4 0x1422deaa0
namespace ns_Scaleform_Ptr_Scaleform_GFx_FontMap_operator_assign {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_FontMap_operator_assign(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FontMap_operator_assign

// @f4 0x1422deae0
namespace ns_Scaleform_Ptr_Scaleform_GFx_FontProvider_operator_assign {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_FontProvider_operator_assign(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FontProvider_operator_assign

// @f4 0x1422deb20
namespace ns_Scaleform_Ptr_Scaleform_GFx_Translator_operator_assign {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_Translator_operator_assign(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Translator_operator_assign

// @f4 0x1422dec00
namespace ns_Scaleform_GFx_FontManager_NodePtr_operator_eq_Scaleform_GFx_FontManager_NodePtr {
namespace Scaleform {
    // src: PC_PDB_2019 (class name). The data pointer's low two bits are flags.
    class String {
    public:
        struct DataDesc {
            unsigned __int64 Size;   // top bit is a flag
            volatile int RefCount;
            char Data[1];
        };

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeData & ~static_cast<unsigned __int64>(3)); }
        unsigned __int64 GetSize() const { return GetData()->Size & 0x7fffffffffffffffull; }
        const char* ToCStr() const { return GetData()->Data; }

        static int CompareNoCase(const char* a, const char* b);

        unsigned __int64 HeapTypeData;
    };

    namespace Render {
        // src: PC_PDB_2019 (class name)
        class Font {
        public:
            virtual ~Font();
            virtual const char* GetName() const;

            unsigned int GetFontFlags() const { return Flags; }

            uint8_t unk08[0x1c - 0x08];
            unsigned int Flags;
        };
    }

    namespace GFx {
        // src: PC_PDB_2019 (class name)
        class FontHandle {
        public:
            const char* GetFontName() const { return FontName.GetSize() == 0 ? pFont->GetName() : FontName.ToCStr(); }
            unsigned int GetFontFlags() const { return pFont->GetFontFlags() | OverridenFontFlags; }

            uint8_t unk00[0x18];
            unsigned int OverridenFontFlags;
            uint8_t unk1C[0x20 - 0x1c];
            String FontName;
            uint8_t unk28[0x30 - 0x28];
            Render::Font* pFont;
        };

        // src: PC_PDB_2019 (class name)
        class FontManager {
        public:
            enum {
                FontFlagsMask = 0x313
            };

            // src: PC_PDB_2019 (pNode, SearchedForNonDeviceFont)
            struct NodePtr {
                bool operator==(const NodePtr& other) const;

                FontHandle* pNode;
                bool SearchedForNonDeviceFont;
            };
        };
    }
}

// src: PC_PDB_2019 0x1422dec00
bool Scaleform::GFx::FontManager::NodePtr::operator==(const NodePtr& other) const
{
    if (pNode == other.pNode) {
        return true;
    }
    return ((pNode->GetFontFlags() ^ other.pNode->GetFontFlags()) & FontFlagsMask) == 0 &&
           String::CompareNoCase(pNode->GetFontName(), other.pNode->GetFontName()) == 0;
}
}   // namespace ns_Scaleform_GFx_FontManager_NodePtr_operator_eq_Scaleform_GFx_FontManager_NodePtr

// @f4 0x1422decc0
namespace ns_Scaleform_GFx_FontManager_NodePtr_operator_eq_Scaleform_GFx_FontManager_FontKey {
// src: PC_PDB_2019 0x1422decc0
namespace Scaleform {

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile int RefCount;
        char Data[1];
        unsigned __int64 GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    unsigned __int64 HeapTypeBits;
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(unsigned __int64)3); }
    const char* ToCStr() const { return GetData()->Data; }
    bool IsEmpty() const { return GetData()->GetSize() == 0; }
    static int CompareNoCase(const char* a, const char* b);
};

namespace GFx {

class Font
{
public:
    virtual ~Font();
    virtual const char* GetName() const;
    char pad[0x14];
    unsigned int Flags; // +0x1c
    unsigned int GetFontFlags() const { return Flags; }
};

class FontHandle
{
public:
    char pad[0x18];
    unsigned int OverridenFontFlags; // +0x18
    String FontName;                 // +0x20
    char pad28[8];
    Font* pFont;                     // +0x30
    const char* GetFontName() const { return FontName.IsEmpty() ? pFont->GetName() : FontName.ToCStr(); }
    unsigned int GetFontFlags() const { return pFont->GetFontFlags() | OverridenFontFlags; }
};

class FontManager
{
public:
    struct FontKey
    {
        const char* pFontName;
        unsigned int FontStyle;
    };
    struct NodePtr
    {
        FontHandle* pNode;
        bool operator==(const FontKey& key) const;
    };
};

bool FontManager::NodePtr::operator==(const FontKey& key) const
{
    unsigned int matchFlags = ((key.FontStyle & 0x300) ? 0x300 : 0) | (key.FontStyle & 0x10) | 3;
    return ((matchFlags & pNode->GetFontFlags()) == (key.FontStyle & 0x313)) &&
           (String::CompareNoCase(pNode->GetFontName(), key.pFontName) == 0);
}

}
}
}   // namespace ns_Scaleform_GFx_FontManager_NodePtr_operator_eq_Scaleform_GFx_FontManager_FontKey

// @f4 0x1422def70
namespace ns_Scaleform_GFx_FontManager_NodePtrHashOp_operator_call_Scaleform_GFx_FontManager_FontKey {
struct HashInput
{
    const char* text;
    uint32_t value;
};

uint64_t Scaleform_String_BernsteinHashFunctionCIS(const char* text, size_t length, uint32_t seed);

uint64_t Scaleform_GFx_FontManager_NodePtrHashOp_operator_call(void* unused, HashInput* input)
{
    const char* text = input->text;
    size_t length = strlen(text);
    uint32_t value = input->value;
    return Scaleform_String_BernsteinHashFunctionCIS(text, length, 0x1505) ^ (value & 3);
}
}   // namespace ns_Scaleform_GFx_FontManager_NodePtrHashOp_operator_call_Scaleform_GFx_FontManager_FontKey

// @f4 0x1422defb0
namespace ns_Scaleform_GFx_FontManager_NodePtrHashOp_operator_call_Scaleform_GFx_FontManager_NodePtr {
namespace Scaleform
{
	class String
	{
	public:
		struct DataDesc
		{
			size_t Size;
			int RefCount;
			char Data[1];
		};

		DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<uintptr_t>(pData) & ~static_cast<uintptr_t>(3)); }
		bool IsEmpty() const { return (GetData()->Size & 0x7FFFFFFFFFFFFFFF) == 0; }
		const char* ToCStr() const { return GetData()->Data; }
		static size_t BernsteinHashFunctionCIS(const void* pdataIn, size_t size, size_t seed = 5381);

		void* pData;
	};

	namespace Render
	{
		class Font
		{
		public:
			virtual void Unk00();
			virtual const char* GetName() const;

			unsigned GetFontFlags() const { return Flags; }

			uint8_t unk08[0x14];
			unsigned Flags;
		};
	}

	namespace GFx
	{
		class FontHandle
		{
		public:
			const char* GetFontName() const { return FontName.IsEmpty() ? pFont->GetName() : FontName.ToCStr(); }
			unsigned GetFontFlags() const { return FontFlags | pFont->GetFontFlags(); }

			uint8_t unk00[0x18];
			unsigned FontFlags;
			uint32_t pad1C;
			String FontName;
			uint64_t unk28;
			Render::Font* pFont;
		};

		class FontManager
		{
		public:
			struct NodePtr
			{
				FontHandle* pNode;
				bool SearchedForNonDeviceFont;
			};

			struct NodePtrHashOp
			{
				size_t operator()(const NodePtr& other) const;
			};
		};

		// src: PC_PDB_2019 0x1422defb0
		size_t FontManager::NodePtrHashOp::operator()(const NodePtr& other) const
		{
			const FontHandle* node = other.pNode;
			const char* name = node->GetFontName();
			const unsigned flags = node->FontFlags;
			const unsigned fontFlags = node->pFont->GetFontFlags();
			const unsigned mergedFlags = (flags | fontFlags) & 3;
			return String::BernsteinHashFunctionCIS(name, strlen(name)) ^ ((fontFlags | mergedFlags) & 3);
		}
	}
}
}   // namespace ns_Scaleform_GFx_FontManager_NodePtrHashOp_operator_call_Scaleform_GFx_FontManager_NodePtr

// @f4 0x1422df030
namespace ns_Scaleform_GFx_FontManager_NodePtrHashOp_operator_call_Scaleform_GFx_FontHandle {
namespace Scaleform {

class String
{
public:
    struct DataDesc
    {
        uintptr_t Size;     // 0x00
        int32_t RefCount;   // 0x08
        char Data[1];       // 0x0c
    };

    static uint64_t BernsteinHashFunctionCIS(const void* data, uint64_t size, uint64_t seed);

    DataDesc* GetData() const { return (DataDesc*)(pData & ~(uintptr_t)3); }
    const char* ToCStr() const { return GetData()->Data; }
    uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }

    uintptr_t pData;
};

namespace GFx {

class Font
{
public:
    virtual void Slot0();
    virtual const char* GetName() const;        // 0x08

    char pad08[0x14];
    uint32_t FontFlags;                         // 0x1c
};

class FontHandle
{
public:
    char pad00[0x18];
    uint32_t Style;                             // 0x18
    char pad1c[4];
    String Name;                                // 0x20
    char pad28[8];
    Font* pFont;                                // 0x30
};

class FontManager
{
public:
    struct NodePtrHashOp
    {
        uint64_t operator()(const FontHandle* pnode) const;
    };
};

// src: PC_PDB_2019 0x1422df030
uint64_t FontManager::NodePtrHashOp::operator()(const FontHandle* pnode) const
{
    const char* name = pnode->Name.GetSize() == 0 ? pnode->pFont->GetName() : pnode->Name.ToCStr();
    uint32_t style = pnode->Style;
    uint32_t fontFlags = pnode->pFont->FontFlags;
    uint32_t combined = (style | fontFlags) & 3;
    uint64_t hash = String::BernsteinHashFunctionCIS(name, strlen(name), 5381);
    return hash ^ ((combined | fontFlags) & 3);
}

}}
}   // namespace ns_Scaleform_GFx_FontManager_NodePtrHashOp_operator_call_Scaleform_GFx_FontHandle

// @f4 0x1422df0b0
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDataDef_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void operator_delete_void(void*);
void Scaleform_GFx_Resource_Release(void*, int);

void* Scaleform_Ptr_Scaleform_GFx_MovieDataDef_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->m0, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDataDef_scalar_deleting_dtor

// @f4 0x1422df0f0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFx_FontManager {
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

void* Scaleform_RefCountBase_scalar_deleting_dtor_GFx_FontManager(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFx_FontManager

// @f4 0x1422df130
namespace ns_Scaleform_GFx_FontManager_scalar_deleting_dtor {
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
void Scaleform_GFx_FontManager_dtor(void*, int);

void* Scaleform_GFx_FontManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_FontManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_FontManager_scalar_deleting_dtor

// @f4 0x1422df170
namespace ns_Scaleform_Render_Text_FontManagerBase_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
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

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_Text_FontManagerBase_vftable[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* Scaleform_Render_Text_FontManagerBase_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_Text_FontManagerBase_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_FontManagerBase_scalar_deleting_dtor

// @f4 0x1422df1c0
namespace ns_Scaleform_GFx_AddSearchInfo_GFx_FontManager {
extern uint8_t string_2[];
extern uint64_t Scaleform_Memory_pGlobalHeap;
extern void Scaleform_StringBuffer_ctor_Scaleform_MemoryHeap(uint64_t, uint64_t);
extern void Scaleform_StringBuffer_dtor(uint64_t);
extern void Scaleform_StringBuffer_AppendString_char_int64(uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_AddSearchInfo_GFx_FontManager_5(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_FontFlagsToString(uint64_t);

void Scaleform_GFx_AddSearchInfo_GFx_FontManager(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6,uint32_t argument7)
{
  uint64_t value1;
  uint8_t *value2;
  uint8_t *buffer38 [6];

  if (argument1 != 0) {
    Scaleform_StringBuffer_ctor_Scaleform_MemoryHeap((uint64_t)(buffer38), (uint64_t)(Scaleform_Memory_pGlobalHeap));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(argument2), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(argument3), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(argument4), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(argument5), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(argument6), (uint64_t)(0xffffffffffffffff));
    value1 = Scaleform_GFx_FontFlagsToString((uint64_t)(argument7));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(value1), (uint64_t)(0xffffffffffffffff));
    value2 = (uint8_t *)string_2;
    if (buffer38[0] != (uint8_t *)0x0) {
      value2 = buffer38[0];
    }
    Scaleform_GFx_AddSearchInfo_GFx_FontManager_5((uint64_t)(argument1), (uint64_t)(value2));
    Scaleform_StringBuffer_dtor((uint64_t)(buffer38));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AddSearchInfo_GFx_FontManager

// @f4 0x1422df2c0
namespace ns_Scaleform_GFx_AddSearchInfo_GFx_FontManager_2 {
extern uint8_t string_2[];
extern uint64_t Scaleform_Memory_pGlobalHeap;
extern void Scaleform_StringBuffer_ctor_Scaleform_MemoryHeap(uint64_t, uint64_t);
extern void Scaleform_StringBuffer_dtor(uint64_t);
extern void Scaleform_StringBuffer_AppendString_char_int64(uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_AddSearchInfo_GFx_FontManager_5(uint64_t, uint64_t);

void Scaleform_GFx_AddSearchInfo_GFx_FontManager_2(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint8_t *value1;
  uint8_t *buffer38 [6];

  if (argument1 != 0) {
    Scaleform_StringBuffer_ctor_Scaleform_MemoryHeap((uint64_t)(buffer38), (uint64_t)(Scaleform_Memory_pGlobalHeap));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(argument2), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(argument3), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(argument4), (uint64_t)(0xffffffffffffffff));
    value1 = (uint8_t *)string_2;
    if (buffer38[0] != (uint8_t *)0x0) {
      value1 = buffer38[0];
    }
    Scaleform_GFx_AddSearchInfo_GFx_FontManager_5((uint64_t)(argument1), (uint64_t)(value1));
    Scaleform_StringBuffer_dtor((uint64_t)(buffer38));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AddSearchInfo_GFx_FontManager_2

// @f4 0x1422df370
namespace ns_Scaleform_GFx_AddSearchInfo_GFx_FontManager_3 {
extern uint8_t string_2[];
extern uint64_t Scaleform_Memory_pGlobalHeap;
extern void Scaleform_StringBuffer_ctor_Scaleform_MemoryHeap(uint64_t, uint64_t);
extern void Scaleform_StringBuffer_dtor(uint64_t);
extern void Scaleform_StringBuffer_AppendString_char_int64(uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_AddSearchInfo_GFx_FontManager_5(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_FontFlagsToString(uint64_t);

void Scaleform_GFx_AddSearchInfo_GFx_FontManager_3(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5,uint64_t argument6,uint64_t argument7,uint64_t argument8, uint32_t argument9)
{
  uint64_t value1;
  uint8_t *value2;
  uint8_t *buffer38 [6];

  if (argument1 != 0) {
    Scaleform_StringBuffer_ctor_Scaleform_MemoryHeap((uint64_t)(buffer38), (uint64_t)(Scaleform_Memory_pGlobalHeap));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(argument2), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(argument3), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(argument4), (uint64_t)(0xffffffffffffffff));
    value1 = Scaleform_GFx_FontFlagsToString((uint64_t)(argument5));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(value1), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(argument6), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(argument7), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(argument8), (uint64_t)(0xffffffffffffffff));
    value1 = Scaleform_GFx_FontFlagsToString((uint64_t)(argument9));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(value1), (uint64_t)(0xffffffffffffffff));
    value2 = (uint8_t *)string_2;
    if (buffer38[0] != (uint8_t *)0x0) {
      value2 = buffer38[0];
    }
    Scaleform_GFx_AddSearchInfo_GFx_FontManager_5((uint64_t)(argument1), (uint64_t)(value2));
    Scaleform_StringBuffer_dtor((uint64_t)(buffer38));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AddSearchInfo_GFx_FontManager_3

// @f4 0x1422df4a0
namespace ns_Scaleform_GFx_AddSearchInfo_GFx_FontManager_4 {
extern uint8_t string_2[];
extern uint64_t Scaleform_Memory_pGlobalHeap;
extern void Scaleform_StringBuffer_ctor_Scaleform_MemoryHeap(uint64_t, uint64_t);
extern void Scaleform_StringBuffer_dtor(uint64_t);
extern void Scaleform_StringBuffer_AppendString_char_int64(uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_AddSearchInfo_GFx_FontManager_5(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_FontFlagsToString(uint64_t);

void Scaleform_GFx_AddSearchInfo_GFx_FontManager_4(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5,uint64_t argument6)
{
  uint64_t value1;
  uint8_t *value2;
  uint8_t *buffer38 [6];

  if (argument1 != 0) {
    Scaleform_StringBuffer_ctor_Scaleform_MemoryHeap((uint64_t)(buffer38), (uint64_t)(Scaleform_Memory_pGlobalHeap));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(argument2), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(argument3), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(argument4), (uint64_t)(0xffffffffffffffff));
    value1 = Scaleform_GFx_FontFlagsToString((uint64_t)(argument5));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(value1), (uint64_t)(0xffffffffffffffff));
    Scaleform_StringBuffer_AppendString_char_int64((uint64_t)(buffer38), (uint64_t)(argument6), (uint64_t)(0xffffffffffffffff));
    value2 = (uint8_t *)string_2;
    if (buffer38[0] != (uint8_t *)0x0) {
      value2 = buffer38[0];
    }
    Scaleform_GFx_AddSearchInfo_GFx_FontManager_5((uint64_t)(argument1), (uint64_t)(value2));
    Scaleform_StringBuffer_dtor((uint64_t)(buffer38));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AddSearchInfo_GFx_FontManager_4

// @f4 0x1422dff50
namespace ns_Scaleform_GFx_FontManager_FontKey_CalcHashCode {
namespace Scaleform {

typedef uint64_t UPInt;
typedef uint32_t UInt32;

class String {
public:
    static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
};

namespace GFx {

class FontManager {
public:
    // A font's name and style, the key of the font cache.
    struct FontKey {
        // The style bits of the font flags that take part in the key.
        enum { FF_Style_Mask = 3 };

        static UPInt CalcHashCode(const char* pname, UPInt namelen, unsigned int fontFlags);

        const char* pFontName;
        unsigned int FontStyle;
    };
};

// The hash of a font key: the case-insensitive hash of the name mixed with the style bits.  src: PC_PDB_2019 0x1422dff50
UPInt FontManager::FontKey::CalcHashCode(const char* pname, UPInt namelen, unsigned int fontFlags)
{
    UPInt hash = String::BernsteinHashFunctionCIS(pname, namelen);
    return hash ^ (fontFlags & FF_Style_Mask);
}

}
}
}   // namespace ns_Scaleform_GFx_FontManager_FontKey_CalcHashCode

// @f4 0x1422dff80
namespace ns_Scaleform_HashSetBase_CheckExpand_GFx_FontManager {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_GFx_FontManager(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_GFx_FontManager(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_GFx_FontManager(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_GFx_FontManager(object, context, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_GFx_FontManager

// @f4 0x1422dffd0
namespace ns_Scaleform_GFx_FontManagerStates_CheckStateChange {
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_RefCountImpl_Release(void*);

namespace Scaleform
{
namespace GFx
{

class FontLib;
class FontMap;
class FontProvider;
class Translator;

template <class T>
class Ptr_2dffd0
{
public:
    T* pObject;

    Ptr_2dffd0& operator=(T* p)
    {
        if (p != nullptr)
            Scaleform_RefCountImpl_AddRef(p);
        if (pObject != nullptr)
            Scaleform_RefCountImpl_Release(pObject);
        pObject = p;
        return *this;
    }

    bool operator!=(T* p) const
    {
        return pObject != p;
    }
};

class FontManagerStates
{
public:
    uint8_t pad00[0x18];
    Ptr_2dffd0<FontLib> pFontLib;
    Ptr_2dffd0<FontMap> pFontMap;
    Ptr_2dffd0<FontProvider> pFontProvider;
    Ptr_2dffd0<Translator> pTranslator;
    void* pDelegate;

    unsigned char CheckStateChange(FontLib* pfontLib, FontMap* pfontMap, FontProvider* pfontProvider, Translator* ptranslator);
};

// src: PC_PDB_2019 0x1422dffd0
unsigned char FontManagerStates::CheckStateChange(FontLib* pfontLib, FontMap* pfontMap, FontProvider* pfontProvider, Translator* ptranslator)
{
    unsigned char changed = 0;

    if (pFontLib != pfontLib)
    {
        changed = 1;
        pFontLib = pfontLib;
    }
    if (pFontMap != pfontMap)
    {
        changed |= 2;
        pFontMap = pfontMap;
    }
    if (pFontProvider != pfontProvider)
    {
        changed |= 4;
        pFontProvider = pfontProvider;
    }
    if (pTranslator != ptranslator)
    {
        changed |= 8;
        pTranslator = ptranslator;
    }
    return changed;
}

}
}
}   // namespace ns_Scaleform_GFx_FontManagerStates_CheckStateChange

// @f4 0x1422e00c0
namespace ns_Scaleform_GFx_FontManager_CleanCache {
// src: PC_PDB_2019 0x1422e00c0

extern "C" void* const Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

struct FontHandle {
    char base[0x10];
    void* pFontManager;
};

struct NodePtr {
    FontHandle* pNode;
    bool SearchedForNonDeviceFont;
    char pad[7];
};

struct HashsetCachedEntry {
    SPInt NextInChain;
    UPInt HashValue;
    NodePtr Value;

    bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType {
    UPInt EntryCount;
    UPInt SizeMask;
    HashsetCachedEntry Entries[1];
};

struct AllocNode {
    void** vtbl;
};

class HashSetLH {
public:
    TableType* pTable;

    HashsetCachedEntry& E(UPInt i) { return pTable->Entries[i]; }
    const HashsetCachedEntry& E(UPInt i) const { return pTable->Entries[i]; }

    struct ConstIterator {
        const HashSetLH* pHash;
        SPInt Index;

        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const HashSetLH* h, SPInt index) : pHash(h), Index(index) {}

        const NodePtr& operator*() const { return pHash->E((UPInt)Index).Value; }
        const NodePtr* operator->() const { return &operator*(); }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                ++Index;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E((UPInt)Index).IsEmpty())
                    ++Index;
            }
        }

        bool IsEnd() const
        {
            return pHash == 0 || pHash->pTable == 0 ||
                   Index > (SPInt)pHash->pTable->SizeMask;
        }
        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd()) return true;
            return pHash == it.pHash && Index == it.Index;
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }
    };

    struct Iterator : public ConstIterator {
        Iterator() : ConstIterator(0, 0) {}
        Iterator(const HashSetLH* h, SPInt index) : ConstIterator(h, index) {}
        NodePtr& operator*() const
        {
            return const_cast<HashSetLH*>(ConstIterator::pHash)->E((UPInt)ConstIterator::Index).Value;
        }
        NodePtr* operator->() const { return &operator*(); }
    };

    Iterator Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            ++i0;
        return Iterator(this, (SPInt)i0);
    }
    Iterator End() { return Iterator(0, 0); }

    void Clear()
    {
        if (pTable)
        {
            for (UPInt i = 0, n = pTable->SizeMask; i <= n; ++i)
            {
                HashsetCachedEntry* e = &E(i);
                if (!e->IsEmpty())
                    e->NextInChain = -2;
            }
            AllocNode* heap = (AllocNode*)Scaleform_Memory_pGlobalHeap;
            void** vt = heap->vtbl;
            ((void(__fastcall*)(AllocNode*, void*))vt[12])(heap, pTable);
            pTable = 0;
        }
    }
};

class FontManager {
    char basePad[8];
    HashSetLH CreatedFonts;
public:
    virtual void CleanCache();
};

void FontManager::CleanCache()
{
    for (HashSetLH::Iterator it = CreatedFonts.Begin(); it != CreatedFonts.End(); ++it)
    {
        FontHandle* phandle = it->pNode;
        phandle->pFontManager = 0;
    }
    CreatedFonts.Clear();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_FontManager_CleanCache

// @f4 0x1422e0290
namespace ns_Scaleform_HashSetBase_Clear_GFx_FontManager {
// src: PC_PDB_2019 0x1422e0290 (Scaleform/GFx/GFx_FontManager.cpp)

namespace Scaleform {
class MemoryHeap;
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual bool ArenaIsEmpty();
    virtual MemoryHeap* CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(UPInt size, const void* info);
    virtual void* Alloc(UPInt size, UPInt align, const void* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
};

// src: Scaleform SDK (Memory)
class Memory
{
public:
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

// src: Scaleform SDK (AllocatorLH)
template <class T, int SID>
class AllocatorLH
{
public:
    static void Free(void* p) { Memory::Free(p); }
};

// src: Scaleform SDK (HashsetCachedEntry)
template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

// src: Scaleform SDK (HashSetBase)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void Clear()
    {
        if (pTable) {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++) {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Clear();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
    }

    TableType* pTable;
};

namespace GFx {

class FontManager
{
public:
    struct Node;

    // src: PC_PDB_2019 (FontManager::NodePtr)
    struct NodePtr
    {
        Node* pNode;
        UPInt unk08;   // second word (the hash entry stride is 0x20)
    };

    struct NodePtrHashOp
    {
    };
};

}

template class HashSetBase<GFx::FontManager::NodePtr, GFx::FontManager::NodePtrHashOp, GFx::FontManager::NodePtrHashOp,
                           AllocatorLH<GFx::FontManager::NodePtr, 2>,
                           HashsetCachedEntry<GFx::FontManager::NodePtr, GFx::FontManager::NodePtrHashOp> >;

}
}   // namespace ns_Scaleform_HashSetBase_Clear_GFx_FontManager

// @f4 0x1422e0700
namespace ns_Scaleform_ConstructorMov_DestructArray_Scaleform_Ptr_Scaleform_GFx_MovieDataDef_u_int64 {
namespace Scaleform {

namespace GFx {
struct MovieDataDef;
}

template <typename T>
struct Ptr {
    T* pObject; // src: PC_PDB_2019 0x1422e0700
};

template <typename T>
struct ConstructorMov {
    static void DestructArray(T* p, unsigned __int64 count); // src: PC_PDB_2019 0x1422e0700
};

} // namespace Scaleform

void Scaleform_GFx_Resource_Release(void* resource);

void Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>>::DestructArray(
    Scaleform::Ptr<Scaleform::GFx::MovieDataDef>* p,
    unsigned __int64 count)
{
    Scaleform::Ptr<Scaleform::GFx::MovieDataDef>* current = p + count - 1;

    if (count == 0)
        return;

    do
    {
        Scaleform::GFx::MovieDataDef* object = current->pObject;
        if (object != nullptr)
            Scaleform_GFx_Resource_Release(object);
        --current;
        --count;
    } while (count != 0);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_Scaleform_Ptr_Scaleform_GFx_MovieDataDef_u_int64

// @f4 0x1422e16d0
namespace ns_Scaleform_GFx_FontFlagsToString {
extern char* StrFlags_GFx_FontManager;
extern char* StrFlags_1;
extern char* StrFlags_2;
extern char* StrFlags_3;
extern char* StrFlags_4;
extern char* StrFlags_5;
extern char* StrFlags_6;
extern char* StrFlags_7;

namespace Scaleform { namespace GFx {

// src: PC_PDB_2019 0x1422e16d0
const char* FontFlagsToString(unsigned int matchFontFlags)
{
    if (matchFontFlags == 0)
        return StrFlags_GFx_FontManager;
    unsigned style = matchFontFlags & 3;
    if (matchFontFlags & 0x10)
    {
        if ((unsigned char)style == 3)
            return StrFlags_7;
        if (matchFontFlags & 2)
            return StrFlags_5;
        char* r = StrFlags_4;
        if (matchFontFlags & 1)
            r = StrFlags_6;
        return r;
    }
    if ((unsigned char)style == 3)
        return StrFlags_3;
    if (matchFontFlags & 2)
        return StrFlags_1;
    char* r = StrFlags_GFx_FontManager;
    if (matchFontFlags & 1)
        r = StrFlags_2;
    return r;
}

}}
}   // namespace ns_Scaleform_GFx_FontFlagsToString

// @f4 0x1422e1740
namespace ns_Scaleform_HashsetCachedEntry_Free_GFx_FontManager {
struct Object;

struct Object
{
    __int64 m0; // +0x0
};


void Scaleform_HashsetCachedEntry_Free_GFx_FontManager(Object* apArg1)
{
    apArg1->m0 = -2;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_Free_GFx_FontManager

// @f4 0x1422e1750
namespace ns_Scaleform_HashsetCachedEntry_GetCachedHash_GFx_FontManager {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedEntry_GetCachedHash_GFx_FontManager();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedEntry_GetCachedHash_GFx_FontManager()
{
    return form;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_GetCachedHash_GFx_FontManager

// @f4 0x1422e1760
namespace ns_Scaleform_GFx_FontManager_GetEmptyFont {
extern void Scaleform_RefCountImpl_AddRef(uint64_t);

uint64_t Scaleform_GFx_FontManager_GetEmptyFont(int64_t argument1)
{
  Scaleform_RefCountImpl_AddRef((uint64_t)(*(uint64_t *)(argument1 + 0x48)));
  return *(uint64_t *)(argument1 + 0x48);
}
}   // namespace ns_Scaleform_GFx_FontManager_GetEmptyFont

// @f4 0x1422e1890
namespace ns_Scaleform_GFx_FontManagerStates_GetStateAddRef {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

void Scaleform_RefCountImpl_AddRef(void*, int);

void* Scaleform_GFx_FontManagerStates_GetStateAddRef(Object* apArg1, int apArg2)
{
    if (apArg2 == 0x14)
    {
        if (apArg1->m8 != 0)
        {
            Scaleform_RefCountImpl_AddRef(apArg1->m8, apArg2);
        }
        return apArg1->m8;
    }
    if (apArg2 == 0x17)
    {
        if (apArg1->m10 != 0)
        {
            Scaleform_RefCountImpl_AddRef(apArg1->m10, apArg2);
        }
        return apArg1->m10;
    }
    if (apArg2 == 0x16)
    {
        if (apArg1->m18 != 0)
        {
            Scaleform_RefCountImpl_AddRef(apArg1->m18, apArg2);
        }
        return apArg1->m18;
    }
    if (apArg2 == 1)
    {
        if (apArg1->m20 != 0)
        {
            Scaleform_RefCountImpl_AddRef(apArg1->m20, apArg2);
        }
        return apArg1->m20;
    }
    return apArg1->m28->vf3(apArg2);
}
}   // namespace ns_Scaleform_GFx_FontManagerStates_GetStateAddRef

// @f4 0x1422e19a0
namespace ns_Scaleform_GFx_FontManager_RemoveFontHandle {
extern void Scaleform_HashSetBase_RemoveAlt_Scaleform_GFx_FontHandle(uint64_t, uint64_t);

void Scaleform_GFx_FontManager_RemoveFontHandle(int64_t argument1,int64_t argument2)
{

  if (argument2 != *(int64_t *)(argument1 + 0x48)) {
    Scaleform_HashSetBase_RemoveAlt_Scaleform_GFx_FontHandle((uint64_t)(argument1 + 0x10), (uint64_t)(&argument2));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_FontManager_RemoveFontHandle

// @f4 0x1422e19d0
namespace ns_Scaleform_SFstrncpy {
void strncpy_s_2(void*);

void* Scaleform_SFstrncpy(void* apArg1)
{
    strncpy_s_2(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_SFstrncpy

// @f4 0x1422e1a00
namespace ns_Scaleform_GFx_FontManager_SetIMECandidateFont {
struct Object;

struct Object
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_GFx_FontManager_SetIMECandidateFont(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m68 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m68);
    }
    apArg1->m68 = apArg2;
}
}   // namespace ns_Scaleform_GFx_FontManager_SetIMECandidateFont

// @f4 0x1422e1bc0
namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_FontManager {
// src: PC_PDB_2019 0x1422e1bc0

extern "C" void Scaleform_RefCountImpl_Release(void* p);

namespace Scaleform {
namespace Alg {
uint8_t UpperBit(size_t val);
}

struct AllocInfo {
    uint32_t StatId;
    __forceinline AllocInfo(uint32_t id) : StatId(id) {}
};

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void* Alloc(size_t size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, size_t newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAutoHeapAlign(const void* pthis, size_t size, size_t align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* pthis, size_t size, const AllocInfo* info = 0);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int SID>
struct AllocatorLH {
    __forceinline static void* Alloc(const void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    __forceinline static void Free(void* ptr) {
        Scaleform_Memory_pGlobalHeap->Free(ptr);
    }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    struct NodeHashF {
        __forceinline size_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetNodeEntry {
public:
    ptrdiff_t NextInChain;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    enum { HashMinSize = 8 };
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    TableType* pTable;

    __forceinline HashSetBase() : pTable(0) {}

    __forceinline Entry& E(size_t index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void Clear();

private:
    template <class CRef>
    void add(void* pheapAddr, const CRef& key, size_t hashValue);
    void setRawCapacity(void* pheapAddr, size_t newSize);
};
}

namespace Scaleform {
class String {
public:
    struct DataDesc {
        size_t Size;
        int32_t RefCount;
        char Data[1];
    };
    uintptr_t HeapTypeBits;
    static size_t BernsteinHashFunctionCIS(const void* pdataIn, size_t size, size_t seed = 5381);
};

namespace GFx {
class Font {
public:
    virtual void vfn0();
    virtual const char* GetName();
    uint64_t fields[2];
    uint32_t flagsPad;
    uint32_t Flags;
};

class FontHandle {
public:
    uint64_t baseFields[3];
    uint32_t OverriddenFontFlags;
    String FontName;
    uint64_t handleMember;
    Font* pFont;
};

struct FontManager {
    struct NodePtr {
        FontHandle* pNode;
        bool SearchedForNonDeviceFont;
    };
    struct NodePtrHashOp {
        __forceinline size_t operator()(const NodePtr& data) const {
            FontHandle* node = data.pNode;
            String::DataDesc* desc = reinterpret_cast<String::DataDesc*>(
                node->FontName.HeapTypeBits & ~uintptr_t(3));
            const char* name;
            if ((desc->Size & 0x7fffffffffffffffULL) == 0) {
                name = node->pFont->GetName();
            } else {
                name = desc->Data;
            }
            uint32_t fontFlags = node->pFont->Flags;
            uint32_t matchFlags = (node->OverriddenFontFlags | fontFlags) & 3;
            size_t len = strlen(name);
            size_t h = String::BernsteinHashFunctionCIS(name, len, 5381);
            return h ^ ((matchFlags | fontFlags) & 3);
        }
    };
};
}}

typedef Scaleform::GFx::FontManager::NodePtr NodeT;
typedef Scaleform::GFx::FontManager::NodePtrHashOp HashFT;
typedef Scaleform::AllocatorLH<NodeT, 2> AllocT;
typedef Scaleform::HashsetCachedEntry<NodeT, HashFT> EntryT;
typedef Scaleform::HashSetBase<NodeT, HashFT, HashFT, AllocT, EntryT> SelfSet;

template <>
void SelfSet::setRawCapacity(void* pheapAddr, size_t newSize) {

    if (newSize == 0) {
        Clear();
        return;
    }
    if (newSize < HashMinSize) {
        newSize = HashMinSize;
    } else {
        newSize = size_t(1) << (Scaleform::Alg::UpperBit(newSize - 1) + 1);
    }
    SelfSet newHash;
    newHash.pTable = static_cast<TableType*>(
        AllocT::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (size_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }
    if (pTable) {
        for (size_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT* e = &E(i);
            if (!e->IsEmpty()) {
                size_t hv = HashFT()(e->Value);
                newHash.add<NodeT>(pheapAddr, e->Value, hv);
                e->Free();
            }
        }
        AllocT::Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_FontManager

// @f4 0x142b241c0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GFx_FontManager {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_FontManager()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GFx_FontManager
