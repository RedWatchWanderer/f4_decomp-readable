// Functions of Scaleform/gfx/GFx_MovieDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x1421ee6a0
namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_9 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

namespace GFx { class ResourceId { public: uint32_t Id; }; }

typedef HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId> > ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceId, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ee6a0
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
}   // namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_9

// @f4 0x1421ee810
namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_10 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef HashNode<String, bool, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<bool, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ee810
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
}   // namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_10

// @f4 0x1421ee960
namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_11 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef StringLH_HashNode<uint32_t, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<uint32_t, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ee960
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
}   // namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_11

// @f4 0x1421eeab0
namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_12 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH_HashNode& operator=(const StringLH_HashNode& src);
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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
class Resource {
public:
    void AddRef();
    void Release();
};
class ResourceHandle {
public:
    uint32_t HType;
    uint32_t unk04;
    Resource* pResource;
    __forceinline ResourceHandle(const ResourceHandle& src) : HType(src.HType), pResource(src.pResource) {
        if (HType == 0 && pResource) {
            pResource->AddRef();
        }
    }
};
class ResourceId {
public:
    uint32_t Id;
    class HashOp {};
};
}

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceHandle, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421eeab0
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
}   // namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_12

// @f4 0x1421eefd0
namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_15 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

namespace GFx { class ResourceId { public: uint32_t Id; }; }

typedef HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId> > ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceId, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421eefd0
template <>
template <>
void TargetHashSet::add<ValT::NodeRef >(void* pmemAddr, const ValT::NodeRef& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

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
}   // namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_15

// @f4 0x1421ef180
namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_16 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef HashNode<String, bool, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<bool, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ef180
template <>
template <>
void TargetHashSet::add<ValT::NodeRef >(void* pmemAddr, const ValT::NodeRef& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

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
}   // namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_16

// @f4 0x1421ef310
namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_17 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef StringLH_HashNode<uint32_t, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<uint32_t, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ef310
template <>
template <>
void TargetHashSet::add<ValT::NodeRef >(void* pmemAddr, const ValT::NodeRef& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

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
}   // namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_17

// @f4 0x1421ef4a0
namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_18 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    void operator=(const NodeRef& src);

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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
class Resource {
public:
    void AddRef();
    void Release();
};
class ResourceHandle {
public:
    uint32_t HType;
    uint32_t unk04;
    Resource* pResource;
    __forceinline ResourceHandle(const ResourceHandle& src) : HType(src.HType), pResource(src.pResource) {
        if (HType == 0 && pResource) {
            pResource->AddRef();
        }
    }
};
class ResourceId {
public:
    uint32_t Id;
    class HashOp {};
};
}

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceHandle, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ef4a0
template <>
template <>
void TargetHashSet::add<ValT::NodeRef >(void* pmemAddr, const ValT::NodeRef& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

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
}   // namespace ns_Scaleform_HashSetBase_add_GFx_MovieDef_18

// @f4 0x1421ef630
namespace ns_Scaleform_HashSetBase_add_void_Scaleform_String_u_int64 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef String ValT;
typedef String::NoCaseHashFunctor HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<String, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ef630
template <>
template <>
void TargetHashSet::add<String >(void* pmemAddr, const String& key, uint64_t hashValue)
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
}   // namespace ns_Scaleform_HashSetBase_add_void_Scaleform_String_u_int64

// @f4 0x1421ef780
namespace ns_Scaleform_HashSetBase_add_void_Scaleform_StringLH_u_int64 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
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

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (p) {
            p->AddRef();
        }
    }
    __forceinline Ptr(const Ptr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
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
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    struct NodeRef {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH First;
    U Second;

    __forceinline StringLH_HashNode(const StringLH_HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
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

typedef String ValT;
typedef String::NoCaseHashFunctor HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<String, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ef780
template <>
template <>
void TargetHashSet::add<StringLH >(void* pmemAddr, const StringLH& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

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
}   // namespace ns_Scaleform_HashSetBase_add_void_Scaleform_StringLH_u_int64

// @f4 0x1421f7cf0
namespace ns_Scaleform_HashSetBase_Clear_GFx_MovieDef_6 {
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

class String
{
public:
    struct NoCaseHashFunctor
    {
        size_t operator()(const String& key) const
        {
            return static_cast<size_t>(key.HeapTypeBits);
        }
    };

    struct DataDesc
    {
        size_t Size;
        long RefCount;
        char Data[1];
    };

    const DataDesc* GetData() const
    {
        return reinterpret_cast<const DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

private:
    uintptr_t HeapTypeBits;
};

class StringLH : public String
{
public:
    ~StringLH()
    {
        DataDesc* data = const_cast<DataDesc*>(GetData());
        if (_InterlockedDecrement(&data->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }
};

namespace GFx
{
class Resource
{
public:
    void Release();
};

class ResourceHandle
{
public:
    ~ResourceHandle()
    {
        if (Flags == 0 && pResource)
            pResource->Release();
    }

    unsigned int Flags;
    Resource* pResource;
};
}

template <class T, int SID>
struct AllocatorLH
{
    static void Free(void* address)
    {
        Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

template <class V, class Hash>
struct StringLH_HashNode
{
    struct NodeHashF
    {
        size_t operator()(const StringLH_HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    StringLH First;
    V Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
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

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ResourceNode;
typedef HashsetCachedNodeEntry<ResourceNode, ResourceNode::NodeHashF> ResourceEntry;

// src: PC_PDB_2019 0x1421f7cf0
template <>
void HashSetBase<ResourceNode, ResourceNode::NodeHashF, ResourceNode::NodeAltHashF,
                 AllocatorLH<GFx::ResourceHandle, 2>, ResourceEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorLH<GFx::ResourceHandle, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_GFx_MovieDef_6

// @f4 0x1421fc2f0
namespace ns_Scaleform_GFx_LoadUpdateSync_NotifyLoadFinished {

namespace Scaleform
{
class Mutex
{
public:
    void DoLock();
    void Unlock();

    unsigned char m_pad_0000[40];
};

class WaitCondition
{
public:
    void NotifyAll();

    unsigned char m_pad_0000[8];
};

namespace GFx
{
class LoadUpdateSync
{
public:
    void NotifyLoadFinished();

    unsigned char m_pad_0000[16];           // +0x00
    Mutex mMutex;                           // +0x10
    WaitCondition WC;                       // +0x38
    bool LoadFinished;                      // +0x40
};

class MutexLocker
{
public:
    explicit MutexLocker(Mutex& rMutex) : m_rMutex(rMutex) { m_rMutex.DoLock(); }
    ~MutexLocker() { m_rMutex.Unlock(); }

private:
    Mutex& m_rMutex;
};
}
}

// src: PC_PDB_2019 0x1421fc2f0
void Scaleform::GFx::LoadUpdateSync::NotifyLoadFinished()
{
    Scaleform::GFx::MutexLocker kLock(mMutex);

    LoadFinished = true;
    WC.NotifyAll();
}
}   // namespace ns_Scaleform_GFx_LoadUpdateSync_NotifyLoadFinished

// @f4 0x1421ff070
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_WaitForFrame {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDataDef::LoadTaskData::WaitForFrame
// src: PC_PDB_2019 0x1421ff070
namespace Scaleform {

void Scaleform_Mutex_DoLock(void* pmutex);
void Scaleform_Mutex_Unlock(void* pmutex);
void Scaleform_WaitCondition_Wait(void* pcond, void* pmutex, unsigned timeout);

class Mutex
{
public:
    char Data[40];
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* m) : pMutex(m) { Scaleform_Mutex_DoLock(pMutex); }
        ~Locker() { Scaleform_Mutex_Unlock(pMutex); }
    };
};

namespace GFx {

template<class T> class Ptr
{
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

class LoadUpdateSync
{
public:
    Mutex& GetMutex() { return mMutex; }
    void WaitForNotify() { Scaleform_WaitCondition_Wait(&WC, &mMutex, (unsigned)-1); }

private:
    char   pad0[16];
    Mutex  mMutex;
    char   WC[8];
    bool   LoadFinished;
};

class MovieDataDef
{
public:
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };

    class LoadTaskData
    {
    public:
        void WaitForFrame(unsigned frame);
    private:
        char                    pad0[228];
        MovieLoadState          LoadState;
        unsigned                LoadingFrame;
        char                    pad1[8];
        Ptr<LoadUpdateSync>     pFrameUpdate;
    };
};

void MovieDataDef::LoadTaskData::WaitForFrame(unsigned frame)
{
    if (LoadState <= LS_LoadingFrames && LoadingFrame <= frame)
    {
        Mutex::Locker lock(&pFrameUpdate->GetMutex());
        while (LoadState <= LS_LoadingFrames && LoadingFrame <= frame)
            pFrameUpdate->WaitForNotify();
    }
}

}
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_WaitForFrame

// @f4 0x1421ff130
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_WaitForLoadFinish {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDataDef::LoadTaskData::WaitForLoadFinish
// src: PC_PDB_2019 0x1421ff130
namespace Scaleform {

void Scaleform_Mutex_DoLock(void* pmutex);
void Scaleform_Mutex_Unlock(void* pmutex);
void Scaleform_WaitCondition_Wait(void* pcond, void* pmutex, unsigned timeout);

class Mutex
{
public:
    char Data[40];
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* m) : pMutex(m) { Scaleform_Mutex_DoLock(pMutex); }
        ~Locker() { Scaleform_Mutex_Unlock(pMutex); }
    };
};

namespace GFx {

template<class T> class Ptr
{
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

class LoadUpdateSync
{
public:
    void WaitForLoadFinished()
    {
        Mutex::Locker lock(&mMutex);
        while (!IsLoadFinished())
            WaitForNotify();
    }
private:
    bool IsLoadFinished() const { return LoadFinished; }
    void WaitForNotify() { Scaleform_WaitCondition_Wait(&WC, &mMutex, (unsigned)-1); }

    char   pad0[16];
    Mutex  mMutex;
    char   WC[8];
    bool   LoadFinished;
};

class MovieDataDef
{
public:
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };

    class LoadTaskData
    {
    public:
        void WaitForLoadFinish();
    private:
        char                    pad0[228];
        MovieLoadState          LoadState;
        char                    pad1[16];
        Ptr<LoadUpdateSync>     pFrameUpdate;
    };
};

void MovieDataDef::LoadTaskData::WaitForLoadFinish()
{
    if (LoadState <= LS_LoadingFrames)
    {
        pFrameUpdate->WaitForLoadFinished();
    }
}

}
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_WaitForLoadFinish

// @f4 0x1421ff1d0
namespace ns_Scaleform_GFx_MovieDefImpl_WaitForLoadFinish {
// src: PC_PDB_2019 0x1421ff1d0
namespace Scaleform {

class Mutex
{
public:
    char pad[0x28];
    void DoLock();
    void Unlock();
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };
};

class WaitCondition
{
public:
    void* pad;
    bool Wait(Mutex* pmutex, unsigned int delay = 0xFFFFFFFF);
};

namespace GFx {

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        char pad[0xe4];
        int LoadState;
        int pad2;
        bool LoadingCanceled;
        void WaitForLoadFinish();
    };
    char pad[0x40];
    LoadTaskData* pData;
};

struct BindWait
{
    char pad[0x10];
    Mutex BindingFrameLock;
    WaitCondition BindingFrameCond;
    bool BindingFinished;
};

class MovieDefImpl
{
public:
    class BindTaskData
    {
    public:
        char pad[0x18];
        MovieDataDef* pDataDef;
        char pad2[0xc8];
        BindWait* pWait;
    };
    void* vtbl;
    char pad[0x30];
    BindTaskData* pBindData;

    void WaitForLoadFinish(bool cancel) const;
};

void MovieDefImpl::WaitForLoadFinish(bool cancel) const
{
    MovieDataDef* pdataDef = pBindData->pDataDef;
    if (cancel)
    {
        MovieDataDef::LoadTaskData* pld = pdataDef->pData;
        if (pld->LoadState <= 1)
            pld->LoadingCanceled = true;
    }
    pdataDef->pData->WaitForLoadFinish();
    BindWait* pw = pBindData->pWait;
    Mutex::Locker lock(&pw->BindingFrameLock);
    while (!pw->BindingFinished)
        pw->BindingFrameCond.Wait(&pw->BindingFrameLock);
}

}
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_WaitForLoadFinish

// @f4 0x1421ff260
namespace ns_Scaleform_GFx_LoadUpdateSync_WaitForLoadFinished {
namespace Scaleform
{
class Mutex
{
public:
    void DoLock();
    void Unlock();

    unsigned char m_pad_0000[40];
};

class WaitCondition
{
public:
    bool Wait(Mutex* pMutex, unsigned int timeout);

    unsigned char m_pad_0000[8];
};

namespace GFx
{
class LoadUpdateSync
{
public:
    void WaitForLoadFinished();

    unsigned char m_pad_0000[16];           // +0x00
    Mutex mMutex;                           // +0x10
    WaitCondition WC;                       // +0x38
    bool LoadFinished;                      // +0x40
};

class MutexLocker
{
public:
    explicit MutexLocker(Mutex& rMutex) : m_rMutex(rMutex) { m_rMutex.DoLock(); }
    ~MutexLocker() { m_rMutex.Unlock(); }

private:
    Mutex& m_rMutex;
};
}
}

// src: PC_PDB_2019 0x1421ff260
void Scaleform::GFx::LoadUpdateSync::WaitForLoadFinished()
{
    Scaleform::GFx::MutexLocker kLock(mMutex);

    while (!LoadFinished)
        WC.Wait(&mMutex, 0xFFFFFFFFu);
}
}   // namespace ns_Scaleform_GFx_LoadUpdateSync_WaitForLoadFinished

// @f4 0x1421ffa50
namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_6 {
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

template <class T, int SID>
struct AllocatorDH {};

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
};

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace GFx {
class Resource {
public:
    void Release();
};
class ResourceHandle {
public:
    uint32_t HType;
    uint32_t unk04;
    Resource* pResource;
    __forceinline ~ResourceHandle() {
        if (HType == 0 && pResource) {
            pResource->Release();
        }
    }
};
}

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceHandle, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ffa50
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
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize, &info));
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
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_GFx_MovieDef_6
