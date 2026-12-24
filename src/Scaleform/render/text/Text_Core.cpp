// Functions of Scaleform/render/text/Text_Core in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <stdarg.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14226dc40
namespace ns_Scaleform_HashSetBase_Add_void_Scaleform_Render_Text_ParagraphFormat {
extern void Scaleform_HashSetBase_add_void_Scaleform_Render_Text_ParagraphFormat_u_int64(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_Render_Text_ParagraphFormat_HashFunctor_CalcHash(uint64_t);

void Scaleform_HashSetBase_Add_void_Scaleform_Render_Text_ParagraphFormat(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = Scaleform_Render_Text_ParagraphFormat_HashFunctor_CalcHash((uint64_t)(*argument3));
  Scaleform_HashSetBase_add_void_Scaleform_Render_Text_ParagraphFormat_u_int64((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_HashSetBase_Add_void_Scaleform_Render_Text_ParagraphFormat

// @f4 0x14226dc80
namespace ns_Scaleform_HashSetBase_Add_void_Scaleform_Render_Text_TextFormat {
extern void Scaleform_HashSetBase_add_void_Scaleform_Render_Text_TextFormat_u_int64(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_Render_Text_TextFormat_HashFunctor_CalcHash(uint64_t);

void Scaleform_HashSetBase_Add_void_Scaleform_Render_Text_TextFormat(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = Scaleform_Render_Text_TextFormat_HashFunctor_CalcHash((uint64_t)(*argument3));
  Scaleform_HashSetBase_add_void_Scaleform_Render_Text_TextFormat_u_int64((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_HashSetBase_Add_void_Scaleform_Render_Text_TextFormat

// @f4 0x14226dcf0
namespace ns_Scaleform_HashSetBase_Get_Scaleform_Render_Text_ParagraphFormat {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Data
{
    uint8_t unknown000[0x20];
    Element unknown020[1];
};

struct Object
{
    Data* unknown000;
};

int64_t Scaleform_HashSetBase_findIndex_Scaleform_Render_Text_ParagraphFormat();

void* Scaleform_HashSetBase_Get_Scaleform_Render_Text_ParagraphFormat(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndex_Scaleform_Render_Text_ParagraphFormat();
    if (index >= 0)
        return &object->unknown000->unknown020[index];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_Get_Scaleform_Render_Text_ParagraphFormat

// @f4 0x14226dd20
namespace ns_Scaleform_HashSetBase_Get_Scaleform_Render_Text_TextFormat {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Data
{
    uint8_t unknown000[0x20];
    Element unknown020[1];
};

struct Object
{
    Data* unknown000;
};

int64_t Scaleform_HashSetBase_findIndex_Scaleform_Render_Text_TextFormat();

void* Scaleform_HashSetBase_Get_Scaleform_Render_Text_TextFormat(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndex_Scaleform_Render_Text_TextFormat();
    if (index >= 0)
        return &object->unknown000->unknown020[index];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_Get_Scaleform_Render_Text_TextFormat

// @f4 0x14226dd80
namespace ns_Scaleform_HashSetBase_RemoveAlt_Scaleform_Render_Text_ParagraphFormat {
// src: PC_PDB_2019 0x14226dd80
// Scaleform HashSetBase<Render::Text::ParagraphFormat*>::RemoveAlt: finds the paragraph format in its natural bucket chain
// (cached hashes) and unlinks it: a chain head is replaced by the next entry, a later entry is skipped over by its
// predecessor; the freed entry is marked empty and the entry count drops.


namespace Scaleform
{
namespace Render
{
namespace Text
{
class ParagraphFormat
{
public:
    struct HashFunctor
    {
        unsigned __int64 operator()(const ParagraphFormat* const& data) const { return CalcHash(*data); }
        __declspec(noalias) static unsigned __int64 CalcHash(const ParagraphFormat& data);
    };
};
}
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
    {
    }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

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

    template <class K>
    void RemoveAlt(const K& key);

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef Render::Text::ParagraphFormat* FormatPtr;
typedef Render::Text::ParagraphFormat::HashFunctor FormatHash;
typedef HashsetCachedEntry<FormatPtr, FormatHash> FormatEntry;

template <>
template <>
void HashSetBase<FormatPtr, FormatHash, FormatHash, AllocatorLH<FormatPtr, 74>, FormatEntry>::RemoveAlt<FormatPtr>(
    const FormatPtr& key)
{
    TableType* ptable = pTable;
    if (ptable == 0)
        return;
    const FormatPtr k = key;
    __int64 index = FormatHash()(k);
    index &= ptable->SizeMask;
    FormatEntry* e = &reinterpret_cast<FormatEntry*>(ptable + 1)[index];
    if (e->IsEmpty() || ((unsigned __int64)e->GetCachedHash(ptable->SizeMask) != (unsigned __int64)index))
        return;

    unsigned __int64 naturalIndex = index;
    __int64 prevIndex = -1;
    while ((e->GetCachedHash(ptable->SizeMask) != naturalIndex) || !(e->Value == k))
    {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1)
            return;
        e = &reinterpret_cast<FormatEntry*>(ptable + 1)[index];
    }

    if (naturalIndex == (unsigned __int64)index)
    {
        if (!e->IsEndOfChain())
        {
            FormatEntry* enext = &reinterpret_cast<FormatEntry*>(ptable + 1)[e->NextInChain];
            e->Clear();
            new (e) FormatEntry(*enext);
            e = enext;
        }
    }
    else
    {
        reinterpret_cast<FormatEntry*>(ptable + 1)[prevIndex].NextInChain = e->NextInChain;
    }
    e->Clear();
    pTable->EntryCount--;
}
}
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_Scaleform_Render_Text_ParagraphFormat

// @f4 0x14226de60
namespace ns_Scaleform_HashSetBase_RemoveAlt_Scaleform_Render_Text_TextFormat {
// src: PC_PDB_2019 0x14226de60
// Scaleform HashSetBase<Render::Text::TextFormat*>::RemoveAlt: finds the text format in its natural bucket chain
// (cached hashes) and unlinks it: a chain head is replaced by the next entry, a later entry is skipped over by its
// predecessor; the freed entry is marked empty and the entry count drops.


namespace Scaleform
{
namespace Render
{
namespace Text
{
class TextFormat
{
public:
    struct HashFunctor
    {
        unsigned __int64 operator()(const TextFormat* const& data) const { return CalcHash(*data); }
        static unsigned __int64 CalcHash(const TextFormat& data);
    };
};
}
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
    {
    }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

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

    template <class K>
    void RemoveAlt(const K& key);

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef Render::Text::TextFormat* FormatPtr;
typedef Render::Text::TextFormat::HashFunctor FormatHash;
typedef HashsetCachedEntry<FormatPtr, FormatHash> FormatEntry;

template <>
template <>
void HashSetBase<FormatPtr, FormatHash, FormatHash, AllocatorLH<FormatPtr, 74>, FormatEntry>::RemoveAlt<FormatPtr>(
    const FormatPtr& key)
{
    if (pTable == 0)
        return;
    unsigned __int64 hashValue = FormatHash()(key);
    __int64 index = hashValue & pTable->SizeMask;
    FormatEntry* e = &E(index);
    if (e->IsEmpty() || ((unsigned __int64)e->GetCachedHash(pTable->SizeMask) != (unsigned __int64)index))
        return;

    unsigned __int64 naturalIndex = index;
    __int64 prevIndex = -1;
    while ((e->GetCachedHash(pTable->SizeMask) != naturalIndex) || !(e->Value == key))
    {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1)
            return;
        e = &E(index);
    }

    if (naturalIndex == (unsigned __int64)index)
    {
        if (!e->IsEndOfChain())
        {
            FormatEntry* enext = &E(e->NextInChain);
            e->Clear();
            new (e) FormatEntry(*enext);
            e = enext;
        }
    }
    else
    {
        E(prevIndex).NextInChain = e->NextInChain;
    }
    e->Clear();
    pTable->EntryCount--;
}
}
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_Scaleform_Render_Text_TextFormat

// @f4 0x14226df40
namespace ns_Scaleform_HashSetBase_Iterator_RemoveAlt_Scaleform_Render_Text_TextFormat {
namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

template <class T, int Stat> struct AllocatorLH {};

template <class C, class HashF> class HashsetCachedEntry {
public:
    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    UPInt GetCachedHash(UPInt) const { return HashValue; }
    void Clear() { NextInChain = -2; }
    void CopyFrom(const HashsetCachedEntry& other) {
        NextInChain = other.NextInChain;
        HashValue = other.HashValue;
        Value = other.Value;
    }

    SPInt NextInChain; // +0x00
    UPInt HashValue;   // +0x08
    C Value;           // +0x10
};

namespace Render {
namespace Text {

class TextFormat {
public:
    struct HashFunctor {
        UPInt operator()(const TextFormat* const& data) const { return CalcHash(*data); }
        static UPInt CalcHash(const TextFormat& data);
    };
};

} // namespace Text
} // namespace Render

template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase {
public:
    struct TableType {
        UPInt EntryCount; // +0x00
        UPInt SizeMask;   // +0x08
    };

    Entry& E(UPInt index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    struct Iterator {
        // Removes the entry that matches key, but only when it is the entry this iterator points at.
        template <class K> void RemoveAlt(const K& key) {
            HashSetBase* phash = const_cast<HashSetBase*>(pHash);
            UPInt hashValue = AltHashF()(key);
            SPInt index = hashValue & phash->pTable->SizeMask;
            Entry* e = &phash->E(index);
            if (e->IsEmpty() || e->GetCachedHash(phash->pTable->SizeMask) != static_cast<UPInt>(index)) {
                return;
            }
            SPInt naturalIndex = index;
            SPInt prevIndex = -1;
            while (e->GetCachedHash(phash->pTable->SizeMask) != static_cast<UPInt>(naturalIndex) || !(e->Value == key)) {
                prevIndex = index;
                index = e->NextInChain;
                if (index == -1) {
                    return;
                }
                e = &phash->E(index);
            }
            if (index == Index) {
                if (naturalIndex == index) {
                    if (!e->IsEndOfChain()) {
                        Entry* enext = &phash->E(e->NextInChain);
                        e->Clear();
                        e->CopyFrom(*enext);
                        e = enext;
                        --Index;
                    }
                } else {
                    phash->E(prevIndex).NextInChain = e->NextInChain;
                }
                e->Clear();
                phash->pTable->EntryCount--;
            }
        }

        const HashSetBase* pHash; // +0x00
        SPInt Index;              // +0x08
    };

    TableType* pTable;
};

// src: PC_PDB_2019 0x14226df40
template void HashSetBase<Render::Text::TextFormat*, Render::Text::TextFormat::HashFunctor, Render::Text::TextFormat::HashFunctor,
                          AllocatorLH<Render::Text::TextFormat*, 74>,
                          HashsetCachedEntry<Render::Text::TextFormat*, Render::Text::TextFormat::HashFunctor> >::Iterator::
    RemoveAlt<Render::Text::TextFormat*>(Render::Text::TextFormat* const& key);

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_Iterator_RemoveAlt_Scaleform_Render_Text_TextFormat

// @f4 0x14226e040
namespace ns_Scaleform_HashSetBase_Set_void_Scaleform_Render_Text_ParagraphFormat {
namespace Scaleform {

template <class C, class H>
class HashsetCachedEntry
{
public:
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    bool IsEmpty() const { return NextInChain == (int64_t)-2; }
    int64_t NextInChain;        // 0x00
    uint64_t HashValue;         // 0x08
    C Value;                    // 0x10
};

template <class C, int Id>
struct AllocatorLH {};

namespace Render { namespace Text {

class ParagraphFormat
{
public:
    struct HashFunctor
    {
        static uint64_t CalcHash(const ParagraphFormat& f);
    };
    void* pAllocator;
    uint32_t RefCount;
    uint32_t* pTabStops;
};

} }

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

    template <class CRef>
    void Set(void* pmemAddr, const CRef& key);

    int64_t FindIndex(C key, uint64_t hashValue) const
    {
        uint64_t index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != index)
            return -1;
        for (;;)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                return index;
            index = e->NextInChain;
            if (index == (uint64_t)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, uint64_t hashValue);
};

// src: PC_PDB_2019 0x14226e040
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class CRef>
void HashSetBase<C, HashF, AltHashF, Allocator, Entry>::Set(void* pmemAddr, const CRef& key)
{
    C k = key;
    uint64_t hashValue = HashF::CalcHash(*k);
    if (pTable)
    {
        int64_t index = FindIndex(k, hashValue & pTable->SizeMask);
        if (index >= 0)
        {
            E(index).Value = k;
            return;
        }
    }
    add(pmemAddr, key, hashValue);
}

typedef Render::Text::ParagraphFormat PF;
template void HashSetBase<PF*, PF::HashFunctor, PF::HashFunctor, AllocatorLH<PF*, 74>, HashsetCachedEntry<PF*, PF::HashFunctor> >::Set<PF*>(void*, PF* const&);

}
}   // namespace ns_Scaleform_HashSetBase_Set_void_Scaleform_Render_Text_ParagraphFormat

// @f4 0x14226e100
namespace ns_Scaleform_HashSetBase_Set_void_Scaleform_Render_Text_TextFormat {
namespace Scaleform {
namespace Render { namespace Text {
class TextFormat {
public:
    struct HashFunctor {
        static size_t CalcHash(const TextFormat& format);
        size_t operator()(TextFormat* format) const { return CalcHash(*format); }
    };
};
} }

template<class T, int Stat> struct AllocatorLH;

template<class T, class Hash> class HashsetCachedEntry {
public:
    intptr_t NextInChain;
    size_t HashValue;
    T Value;
};

template<class T, class Hash, class AltHash, class Alloc, class Entry>
class HashSetBase {
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
        Entry Entries[1];
    };
    TableType* pTable;

    template<class K> void add(void* pmemAddr, const K& key, size_t hash);

    template<class K> intptr_t findIndexCore(const K& key, size_t hash) const {
        if (!pTable)
            return -1;
        size_t bucket = hash & pTable->SizeMask;
        intptr_t index = bucket;
        const Entry* entry = &pTable->Entries[index];
        if (entry->NextInChain != -2 && entry->HashValue == bucket) {
            for (;;) {
                if (entry->HashValue == bucket && entry->Value == key)
                    return index;
                index = entry->NextInChain;
                if (index == -1)
                    break;
                entry = &pTable->Entries[index];
            }
        }
        return -1;
    }
public:
    // src: PC_PDB_2019 0x14226e100
    template<class K> void Set(void* pmemAddr, const K& key) {
        size_t hash = Hash()(key);
        intptr_t index = findIndexCore(key, hash);
        if (index >= 0)
            pTable->Entries[index].Value = key;
        else
            add(pmemAddr, key, hash);
    }
};

typedef Render::Text::TextFormat TextFormat;
typedef TextFormat::HashFunctor TextHash;
typedef HashSetBase<TextFormat*, TextHash, TextHash, AllocatorLH<TextFormat*, 74>,
                    HashsetCachedEntry<TextFormat*, TextHash> > TextFormatSet;
template void TextFormatSet::Set<TextFormat*>(void*, TextFormat* const&);
}
}   // namespace ns_Scaleform_HashSetBase_Set_void_Scaleform_Render_Text_TextFormat

// @f4 0x14226e1c0
namespace ns_Scaleform_HashSetBase_add_void_Scaleform_Render_Text_ParagraphFormat_u_int64 {
// src: PC_PDB_2019 0x14226e1c0

extern void Scaleform_HashSetBase_setRawCapacity_Text_Core(void* self, void* out, unsigned long long newCap);

struct Bucket {
    unsigned long long next;
    unsigned long long key;
    unsigned long long val;
};

struct Table {
    unsigned long long count;
    unsigned long long mask;
    Bucket buckets[1];
};

struct Hash {
    Table* tab;
};

void fn_14226e1c0(Hash* self, void* out, unsigned long long* val, unsigned long long hash) {
    Table* t = self->tab;
    if (!t) {
        Scaleform_HashSetBase_setRawCapacity_Text_Core(self, out, 8);
    } else if (t->count * 5 > t->mask * 4 + 4) {
        Scaleform_HashSetBase_setRawCapacity_Text_Core(self, out, t->mask * 2 + 2);
    }
    t = self->tab;
    hash &= t->mask;
    self->tab->count++;
    t = self->tab;
    Bucket* b = &t->buckets[hash];
    unsigned long long next = b->next;
    unsigned long long v;
    if (next == (unsigned long long)-2) {
        b->next = (unsigned long long)-1;
        v = *val;
    } else {
        unsigned long long mask = t->mask;
        unsigned long long idx = hash;
        do {
            idx = (idx + 1) & mask;
        } while (t->buckets[idx].next != (unsigned long long)-2);
        Bucket* freeB = &t->buckets[idx];
        if (b->key == hash) {
            if (freeB) {
                freeB->next = next;
                freeB->key = b->key;
                freeB->val = b->val;
            }
            v = *val;
            b->next = idx;
        } else {
            unsigned long long prev = b->key;
            Bucket* p = &t->buckets[prev];
            while (p->next != hash) {
                prev = p->next;
                p = &t->buckets[prev];
            }
            if (freeB) {
                freeB->next = next;
                freeB->key = b->key;
                freeB->val = b->val;
            }
            p->next = idx;
            v = *val;
            b->next = (unsigned long long)-1;
        }
    }
    b->key = hash;
    b->val = v;
}
}   // namespace ns_Scaleform_HashSetBase_add_void_Scaleform_Render_Text_ParagraphFormat_u_int64

// @f4 0x14226e310
namespace ns_Scaleform_HashSetBase_add_void_Scaleform_Render_Text_TextFormat_u_int64 {
// src: PC_PDB_2019 0x14226e310

extern void Scaleform_HashSetBase_setRawCapacity_Text_Core_2(void* self, void* out, unsigned long long newCap);

struct Bucket {
    unsigned long long next;
    unsigned long long key;
    unsigned long long val;
};

struct Table {
    unsigned long long count;
    unsigned long long mask;
    Bucket buckets[1];
};

struct Hash {
    Table* tab;
};

void fn_14226e310(Hash* self, void* out, unsigned long long* val, unsigned long long hash) {
    Table* t = self->tab;
    if (!t) {
        Scaleform_HashSetBase_setRawCapacity_Text_Core_2(self, out, 8);
    } else if (t->count * 5 > t->mask * 4 + 4) {
        Scaleform_HashSetBase_setRawCapacity_Text_Core_2(self, out, t->mask * 2 + 2);
    }
    t = self->tab;
    hash &= t->mask;
    self->tab->count++;
    t = self->tab;
    Bucket* b = &t->buckets[hash];
    unsigned long long next = b->next;
    unsigned long long v;
    if (next == (unsigned long long)-2) {
        b->next = (unsigned long long)-1;
        v = *val;
    } else {
        unsigned long long mask = t->mask;
        unsigned long long idx = hash;
        do {
            idx = (idx + 1) & mask;
        } while (t->buckets[idx].next != (unsigned long long)-2);
        Bucket* freeB = &t->buckets[idx];
        if (b->key == hash) {
            if (freeB) {
                freeB->next = next;
                freeB->key = b->key;
                freeB->val = b->val;
            }
            v = *val;
            b->next = idx;
        } else {
            unsigned long long prev = b->key;
            Bucket* p = &t->buckets[prev];
            while (p->next != hash) {
                prev = p->next;
                p = &t->buckets[prev];
            }
            if (freeB) {
                freeB->next = next;
                freeB->key = b->key;
                freeB->val = b->val;
            }
            p->next = idx;
            v = *val;
            b->next = (unsigned long long)-1;
        }
    }
    b->key = hash;
    b->val = v;
}
}   // namespace ns_Scaleform_HashSetBase_add_void_Scaleform_Render_Text_TextFormat_u_int64

// @f4 0x14226e460
namespace ns_Scaleform_HashSetBase_findIndex_Scaleform_Render_Text_ParagraphFormat {
__int64 Scaleform_Render_Text_ParagraphFormat_HashFunctor_CalcHash(__int64);

__int64 Scaleform_HashSetBase_findIndex_Scaleform_Render_Text_ParagraphFormat(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1007;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 t3;
    __int64 t4;
    __int64 t10;
    __int64 t11;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    if (v1004 == (__int64)0) {
        v1005 = (__int64)((__int64)(-1));
        return (__int64)(v1005);
    }
    v1007 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
    v1023 = (__int64)((__int64)Scaleform_Render_Text_ParagraphFormat_HashFunctor_CalcHash((__int64)(v1007)) & (__int64)*(__int64*)((char*)(v1004) + 8));
    v1024 = (__int64)(v1023);
    v1025 = (__int64)(v1023 + (__int64)1);
    t3 = (__int64)(v1025 << (int)1);
    v1026 = (__int64)(v1023 + t3);
    t4 = (__int64)(v1026 << (int)3);
    v1027 = (__int64)(v1004 + t4);
    if ((__int64)*(__int64*)((char*)(v1027)) != (__int64)(-2)) {
        if ((__int64)*(__int64*)((char*)(v1027) + 8) == v1023) {
            L14226e4b0:;
            if ((__int64)*(__int64*)((char*)(v1027) + 8) == v1023) {
                if ((__int64)*(__int64*)((char*)(v1027) + 16) == v1007) goto L14226e4d7;
            }
            v1024 = (__int64)(*(__int64*)((char*)(v1027)));
            if (v1024 != (__int64)(-1)) {
                v1028 = (__int64)(v1024 + (__int64)1);
                t10 = (__int64)(v1028 << (int)1);
                v1029 = (__int64)(v1024 + t10);
                t11 = (__int64)(v1029 << (int)3);
                v1027 = (__int64)(v1004 + t11);
                goto L14226e4b0;
            }
        }
    }
    v1024 = (__int64)((__int64)(-1));
    L14226e4d7:;
    return (__int64)(v1024);
}
}   // namespace ns_Scaleform_HashSetBase_findIndex_Scaleform_Render_Text_ParagraphFormat

// @f4 0x14226e4f0
namespace ns_Scaleform_HashSetBase_findIndex_Scaleform_Render_Text_TextFormat {
// src: PC_PDB_2019 0x14226e4f0
// Scaleform HashSetBase<Render::Text::TextFormat*>::findIndex<const TextFormat*>: -1 for an empty table, otherwise
// hashes the format and returns the index of the matching entry in its bucket chain, or -1.


namespace Scaleform
{
namespace Render
{
namespace Text
{
class TextFormat
{
public:
    struct HashFunctor
    {
        unsigned __int64 operator()(const TextFormat* const& data) const { return CalcHash(*data); }
        unsigned __int64 operator()(TextFormat* const& data) const { return CalcHash(*data); }
        static unsigned __int64 CalcHash(const TextFormat& data);
    };
};
}
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
    {
    }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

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
    __int64 findIndex(const K& key) const;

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

typedef Render::Text::TextFormat* FormatPtr;
typedef Render::Text::TextFormat::HashFunctor FormatHash;
typedef HashsetCachedEntry<FormatPtr, FormatHash> FormatEntry;

typedef const Render::Text::TextFormat* ConstFormatPtr;

template <>
template <>
__int64 HashSetBase<FormatPtr, FormatHash, FormatHash, AllocatorLH<FormatPtr, 74>, FormatEntry>::findIndex<ConstFormatPtr>(
    const ConstFormatPtr& key) const
{
    if (!pTable)
        return -1;
    unsigned __int64 hashValue = FormatHash()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndex_Scaleform_Render_Text_TextFormat

// @f4 0x14226e780
namespace ns_Scaleform_Render_Text_ParagraphFormat_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned short m18; // +0x18
    unsigned short m1a; // +0x1a
    unsigned short m1c; // +0x1c
    unsigned short m1e; // +0x1e
    unsigned short m20; // +0x20
    unsigned short m22; // +0x22
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    unsigned short m18; // +0x18
    unsigned short m1a; // +0x1a
    unsigned short m1c; // +0x1c
    unsigned short m1e; // +0x1e
    unsigned short m20; // +0x20
    unsigned short m22; // +0x22
};

void Scaleform_Render_Text_ParagraphFormat_CopyTabStops(Object*, void*, void*);

Object* Scaleform_Render_Text_ParagraphFormat_ctor(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg1->m0 = apArg3;
    apArg1->m8 = 1;
    apArg1->m10 = 0;
    apArg1->m18 = apArg2->m18;
    apArg1->m1a = apArg2->m1a;
    apArg1->m1c = apArg2->m1c;
    apArg1->m1e = apArg2->m1e;
    apArg1->m20 = apArg2->m20;
    apArg1->m22 = apArg2->m22;
    Scaleform_Render_Text_ParagraphFormat_CopyTabStops(apArg1, apArg2->m10, apArg3);
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_ctor

// @f4 0x14226e800
namespace ns_Scaleform_Render_Text_TextFormat_ctor_Text_Core {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    unsigned short m44; // +0x44
    unsigned short m46; // +0x46
    unsigned char m48; // +0x48
    uint8_t pad49[0x1];
    unsigned short m4a; // +0x4a
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    Object3* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    unsigned short m44; // +0x44
    unsigned short m46; // +0x46
    unsigned char m48; // +0x48
    uint8_t pad49[0x1];
    unsigned short m4a; // +0x4a
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_StringDH_CopyConstructHelper(void*, void*, void*);

Object* Scaleform_Render_Text_TextFormat_ctor_Text_Core(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg1->m0 = apArg3;
    apArg1->m8 = 1;
    Scaleform_StringDH_CopyConstructHelper(&apArg1->m10, &apArg2->m10, apArg2->m18);
    Scaleform_StringDH_CopyConstructHelper(&apArg1->m20, &apArg2->m20, apArg2->m18);
    if (apArg2->m30 != 0)
    {
        ++apArg2->m30->m8;
    }
    apArg1->m30 = apArg2->m30;
    if (apArg2->m38 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m38);
    }
    apArg1->m38 = apArg2->m38;
    apArg1->m40 = apArg2->m40;
    apArg1->m44 = apArg2->m44;
    apArg1->m46 = apArg2->m46;
    apArg1->m48 = apArg2->m48;
    apArg1->m4a = apArg2->m4a;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_ctor_Text_Core

// @f4 0x14226e8a0
namespace ns_Scaleform_Render_Text_TextFormat_ctor_Scaleform_Render_Text_Allocator {
struct MemoryHeap
{
};

struct StringDH
{
    void* data;
    uint64_t length;
};

struct Allocator
{
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    MemoryHeap* pHeap;
};

struct SpacingFields
{
    uint16_t LetterSpacingValue;
    uint16_t FontSize;
};

union Spacing
{
    uint32_t volatile LetterSpacing;
    SpacingFields Fields;
};

struct TextFormat
{
    Allocator* pAllocator;
    uint32_t RefCount;
    StringDH FontList;
    StringDH Url;
    void* volatile pImageDesc;
    void* volatile pFontHandle;
    uint32_t volatile ColorV;
    Spacing spacing;
    uint8_t volatile FormatFlags;
    uint16_t volatile PresentMask;

    TextFormat* Scaleform_Render_Text_TextFormat_ctor_Scaleform_Render_Text_Allocator(Allocator* allocator);
};

extern "C" {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_StringDH_ctor_Scaleform_MemoryHeap(StringDH*, MemoryHeap*);
}

TextFormat* TextFormat::Scaleform_Render_Text_TextFormat_ctor_Scaleform_Render_Text_Allocator(Allocator* allocator)
{
    pAllocator = allocator;
    RefCount = 1;
    MemoryHeap* heap;
    if (allocator != 0)
        heap = allocator->pHeap;
    else
        heap = Scaleform_Memory_pGlobalHeap;
    Scaleform_StringDH_ctor_Scaleform_MemoryHeap(&FontList, heap);
    if (allocator != 0)
        heap = allocator->pHeap;
    else
        heap = Scaleform_Memory_pGlobalHeap;
    Scaleform_StringDH_ctor_Scaleform_MemoryHeap(&Url, heap);
    pImageDesc = 0;
    pFontHandle = 0;
    spacing.LetterSpacing = 0;
    FormatFlags = 0;
    PresentMask = 0;
    ColorV = 0xff000000;
    return this;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_ctor_Scaleform_Render_Text_Allocator

// @f4 0x14226e920
namespace ns_Scaleform_Render_Text_TextFormat_ctor_Scaleform_MemoryHeap {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    void* m30; // +0x30
    void* m38; // +0x38
    unsigned int m40; // +0x40
    int m44; // +0x44
    unsigned char m48; // +0x48
    uint8_t pad49[0x1];
    unsigned short m4a; // +0x4a
};

extern void* Scaleform_Memory_pGlobalHeap;
void Scaleform_StringDH_ctor_Scaleform_MemoryHeap(void*, void*);

Object* Scaleform_Render_Text_TextFormat_ctor_Scaleform_MemoryHeap(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 1;
    apArg1->m0 = 0;
    Scaleform_StringDH_ctor_Scaleform_MemoryHeap(&apArg1->m10, (apArg2 != 0 ? apArg2 : Scaleform_Memory_pGlobalHeap));
    Scaleform_StringDH_ctor_Scaleform_MemoryHeap(&apArg1->m20, (apArg2 != 0 ? apArg2 : Scaleform_Memory_pGlobalHeap));
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m44 = 0;
    apArg1->m48 = 0;
    apArg1->m4a = 0;
    apArg1->m40 = 0xff000000;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_ctor_Scaleform_MemoryHeap

// @f4 0x14226e9b0
namespace ns_Scaleform_Render_Text_ParagraphFormat_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object3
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

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_HashSetBase_RemoveAlt_Scaleform_Render_Text_ParagraphFormat(void*, void*);

void Scaleform_Render_Text_ParagraphFormat_dtor(Object* apArg1)
{
    void* tmp;
    if (apArg1->m0 != 0)
    {
        void* value = &apArg1->m0->m18;
        tmp = apArg1;
        Scaleform_HashSetBase_RemoveAlt_Scaleform_Render_Text_ParagraphFormat(value, &tmp);
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m10);
    apArg1->m10 = 0;
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_dtor

// @f4 0x14226eab0
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_HTMLImageTagDesc_operator_assign_Scaleform_Render_Text_HTMLImageTagDesc {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_Render_Text_HTMLImageTagDesc_operator_assign_Scaleform_Render_Text_HTMLImageTagDesc(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_HTMLImageTagDesc_operator_assign_Scaleform_Render_Text_HTMLImageTagDesc

// @f4 0x14226eb00
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_FontHandle_operator_assign_Text_Core {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_Text_FontHandle_operator_assign_Scaleform_Render_Text_FontHandle(Object* apArg1, void* apArg2)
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
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_FontHandle_operator_assign_Text_Core

// @f4 0x14226eb40
namespace ns_Scaleform_Render_Text_ParagraphFormat_operator_assign {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    unsigned short m18; // +0x18
    unsigned short m1a; // +0x1a
    unsigned short m1c; // +0x1c
    unsigned short m1e; // +0x1e
    unsigned short m20; // +0x20
    unsigned short m22; // +0x22
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned short m18; // +0x18
    unsigned short m1a; // +0x1a
    unsigned short m1c; // +0x1c
    unsigned short m1e; // +0x1e
    unsigned short m20; // +0x20
    unsigned short m22; // +0x22
};

void Scaleform_Render_Text_ParagraphFormat_CopyTabStops(Object2*, void*);

void* Scaleform_Render_Text_ParagraphFormat_operator_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m18 = apArg2->m18;
    apArg1->m1a = apArg2->m1a;
    apArg1->m1c = apArg2->m1c;
    apArg1->m1e = apArg2->m1e;
    apArg1->m20 = apArg2->m20;
    apArg1->m22 = apArg2->m22;
    Scaleform_Render_Text_ParagraphFormat_CopyTabStops(apArg1, apArg2->m10);
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_operator_assign

// @f4 0x14226ed80
namespace ns_Scaleform_Render_Text_ParagraphFormat_AllocTabStops {
struct Allocator {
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
    virtual uint32_t* unk50(size_t size, uint32_t flags);
    virtual void unk58();
    virtual void unk60(void* ptr);
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t* data;
};

extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_Text_ParagraphFormat_AllocTabStops(Target* target, uint32_t value)
{
    (*reinterpret_cast<Allocator**>(&Scaleform_Memory_pGlobalHeap))->unk60(target->data);
    target->data = 0;

    uint32_t* data = (*reinterpret_cast<Allocator**>(&Scaleform_Memory_pGlobalHeap))->unk50((size_t)(value + 1) * 4, 0);
    target->data = data;
    *data = value;
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_AllocTabStops

// @f4 0x14226f100
namespace ns_Scaleform_Render_Text_ParagraphFormat_HashFunctor_CalcHash {
// src: PC_PDB_2019 0x14226f100 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layout, enum types)
namespace Scaleform
{
    // src: PDB 1.10.155 (SDBM_Hash)
    template <class T>
    class FixedSizeHash
    {
    public:
        static unsigned __int64 SDBM_Hash(const void* data, unsigned __int64 size, unsigned __int64 seed = 5381)
        {
            const unsigned char* bytes = static_cast<const unsigned char*>(data);
            unsigned __int64 hash = seed;
            while (size > 0)
            {
                --size;
                hash = hash * 65599 + bytes[size];
            }
            return hash;
        }
    };

    namespace Render
    {
        namespace Text
        {
            class Allocator;

            // src: PDB 1.10.155 (members, AlignType and DisplayType values, presence tests and getters, HashFunctor)
            // The presence bits are literals: the PDB names no constants for them.
            class ParagraphFormat
            {
            public:
                enum AlignType
                {
                    Align_Left = 0,
                    Align_Right = 1,
                    Align_Justify = 2,
                    Align_Center = 3
                };

                enum DisplayType
                {
                    Display_Inline = 0,
                    Display_Block = 1,
                    Display_None = 2
                };

                struct HashFunctor
                {
                    static unsigned __int64 CalcHash(const ParagraphFormat& data);
                };

                AlignType GetAlignment() const { return AlignType((PresentMask & 0x600) >> 9); }
                bool IsBulletSet() const { return (PresentMask & 0x80) != 0; }
                bool IsBullet() const { return IsBulletSet() && (PresentMask & 0x8000) != 0; }
                unsigned int GetBlockIndent() const { return BlockIndent; }
                bool IsBlockIndentSet() const { return (PresentMask & 0x2) != 0; }
                int GetIndent() const { return Indent; }
                bool IsIndentSet() const { return (PresentMask & 0x4) != 0; }
                int GetLeading() const { return Leading; }
                bool IsLeadingSet() const { return (PresentMask & 0x8) != 0; }
                unsigned int GetLeftMargin() const { return LeftMargin; }
                bool IsLeftMarginSet() const { return (PresentMask & 0x10) != 0; }
                unsigned int GetRightMargin() const { return RightMargin; }
                bool IsRightMarginSet() const { return (PresentMask & 0x20) != 0; }
                bool IsTabStopsSet() const { return (PresentMask & 0x40) != 0; }
                DisplayType GetDisplay() const { return DisplayType((PresentMask & 0x1800) >> 11); }

                Allocator* pAllocator;
                unsigned int RefCount;
                unsigned int* pTabStops;
                unsigned short BlockIndent;
                short Indent;
                short Leading;
                unsigned short LeftMargin;
                unsigned short RightMargin;
                unsigned short PresentMask;
            };

            unsigned __int64 ParagraphFormat::HashFunctor::CalcHash(const ParagraphFormat& data)
            {
                unsigned __int64 hash = 0;
                if (data.IsTabStopsSet() && data.pTabStops)
                {
                    hash ^= FixedSizeHash<unsigned int>::SDBM_Hash(data.pTabStops,
                                                                   (data.pTabStops[0] + 1) * sizeof(unsigned int));
                }
                if (data.IsBlockIndentSet())
                {
                    hash ^= data.GetBlockIndent();
                }
                if (data.IsIndentSet())
                {
                    hash ^= static_cast<unsigned __int64>(data.GetIndent()) << 8;
                }
                if (data.IsLeadingSet())
                {
                    hash ^= static_cast<unsigned __int64>(data.GetLeading()) << 12;
                }
                if (data.IsLeftMarginSet())
                {
                    hash ^= static_cast<unsigned __int64>(data.GetLeftMargin()) << 16;
                }
                if (data.IsRightMarginSet())
                {
                    hash ^= static_cast<unsigned __int64>(data.GetRightMargin()) << 18;
                }
                hash ^= (static_cast<unsigned __int64>(data.PresentMask) << 9) |
                        (static_cast<unsigned __int64>(data.GetAlignment()) << 1) |
                        static_cast<unsigned __int64>(data.IsBullet());
                hash ^= static_cast<unsigned __int64>(data.GetDisplay()) << 10;
                return hash;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_HashFunctor_CalcHash

// @f4 0x14226f440
namespace ns_Scaleform_HashSetBase_Clear_Text_Core {
// src: PC_PDB_2019 0x14226f440
// Scaleform HashSetBase<Render::Text::ParagraphFormat*>::Clear: marks every used entry empty, frees the table through the global
// heap and leaves the set without a table.

namespace Scaleform
{
namespace Render
{
namespace Text
{
class ParagraphFormat
{
public:
    struct HashFunctor
    {
    };
};
}
}

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorLH
{
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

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

    void Clear();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef Render::Text::ParagraphFormat* FormatPtr;
typedef Render::Text::ParagraphFormat::HashFunctor FormatHash;

template <>
void HashSetBase<FormatPtr, FormatHash, FormatHash, AllocatorLH<FormatPtr, 74>, HashsetCachedEntry<FormatPtr, FormatHash> >::Clear()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            HashsetCachedEntry<FormatPtr, FormatHash>* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        AllocatorLH<FormatPtr, 74>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_Text_Core

// @f4 0x14226f4a0
namespace ns_Scaleform_HashSetBase_Clear_Text_Core_2 {
// src: PC_PDB_2019 0x14226f4a0
// Scaleform HashSetBase<Render::Text::TextFormat*>::Clear: marks every used entry empty, frees the table through the global
// heap and leaves the set without a table.

namespace Scaleform
{
namespace Render
{
namespace Text
{
class TextFormat
{
public:
    struct HashFunctor
    {
    };
};
}
}

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorLH
{
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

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

    void Clear();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef Render::Text::TextFormat* FormatPtr;
typedef Render::Text::TextFormat::HashFunctor FormatHash;

template <>
void HashSetBase<FormatPtr, FormatHash, FormatHash, AllocatorLH<FormatPtr, 74>, HashsetCachedEntry<FormatPtr, FormatHash> >::Clear()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            HashsetCachedEntry<FormatPtr, FormatHash>* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        AllocatorLH<FormatPtr, 74>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_Text_Core_2

// @f4 0x14226f540
namespace ns_Scaleform_Render_Text_TextFormat_ClearFontHandle {
struct Object
{
    char unk00[0x38];
    void* unk38;
    char unk40[0x0a];
    uint16_t flags;
};

void Scaleform_RefCountImpl_Release(void* ptr);

void Scaleform_Render_Text_TextFormat_ClearFontHandle(Object* object)
{
    if (object->unk38 != 0)
        Scaleform_RefCountImpl_Release(object->unk38);
    object->unk38 = 0;
    object->flags &= 0xf7ff;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_ClearFontHandle

// @f4 0x14226f5c0
namespace ns_Scaleform_Render_Text_ParagraphFormat_ClearTabStops {
extern void* Scaleform_Memory_pGlobalHeap;

struct Manager {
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
    virtual void unk60(void* ptr);
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    void* pointer;
    uint16_t unk18;
    uint16_t unk1a;
    uint16_t unk1c;
    uint16_t unk1e;
    uint16_t unk20;
    uint16_t flags;
};

void Scaleform_Render_Text_ParagraphFormat_ClearTabStops(Target* target)
{
    Manager* manager = (Manager*)Scaleform_Memory_pGlobalHeap;
    manager->unk60(target->pointer);
    target->pointer = 0;
    target->flags &= 0xffbf;
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_ClearTabStops

// @f4 0x14226f600
namespace ns_Scaleform_Render_Text_TextFormat_ClearUrl {
extern void Scaleform_String_Clear(uint64_t);

void Scaleform_Render_Text_TextFormat_ClearUrl(int64_t argument1)
{
  Scaleform_String_Clear((uint64_t)(argument1 + 0x20));
  *(uint16_t *)(argument1 + 0x4a) = *(uint16_t *)(argument1 + 0x4a) & 0xfeff;
  return;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_ClearUrl

// @f4 0x14226f650
namespace ns_Scaleform_Render_Text_ParagraphFormat_CopyTabStops {
namespace Scaleform {
struct AllocInfo;
class MemoryHeap { public: virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void* Alloc(size_t size, const AllocInfo* info = 0); virtual void v58(); virtual void Free(void* p); };
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap
namespace Scaleform { namespace Render { namespace Text {
class ParagraphFormat {
protected:
    void CopyTabStops(const unsigned* psrcTabStops);
    void FreeTabStops() {
        Scaleform_Memory_pGlobalHeap->Free(pTabStops);
        pTabStops = 0;
    }
public:
    uint64_t unk00, unk08;
    unsigned* pTabStops;   // 10
};
}}}

using namespace Scaleform::Render::Text;

// src: PC_PDB_2019 0x14226f650
void ParagraphFormat::CopyTabStops(const unsigned* psrcTabStops) {
    if (psrcTabStops) {
        unsigned n = psrcTabStops[0];
        if (!pTabStops || pTabStops[0] != n) {
            FreeTabStops();
            pTabStops = static_cast<unsigned*>(Scaleform_Memory_pGlobalHeap->Alloc((n + 1) * sizeof(unsigned)));
            pTabStops[0] = n;
        }
        memcpy(pTabStops + 1, psrcTabStops + 1, n * sizeof(unsigned));
    } else
        FreeTabStops();
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_CopyTabStops

// @f4 0x14226f730
namespace ns_Scaleform_Render_Text_Allocator_FlushParagraphFormatCache {
struct ParagraphStorage
{
    uint64_t count;
    uint64_t unk08;
    uint64_t unk10;
};

struct StorageView
{
    uint64_t count;
};

struct AllocatorView
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    StorageView* paragraphStorage;
};

struct Allocator
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ParagraphStorage* paragraphStorage;
    uint32_t unk20;
    uint32_t paragraphStorageCap;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

void Scaleform_HashSetBase_setRawCapacity_Text_Core(ParagraphStorage** storage, ParagraphStorage** other, uint64_t hint);

// src: PC_PDB_2019 0x14226f730
bool Scaleform_Render_Text_Allocator_FlushParagraphFormatCache(Allocator* allocator, bool noAllocationsAllowed)
{
    ParagraphStorage* storage = allocator->paragraphStorage;
    uint64_t oldCount = 0;
    if (storage)
        oldCount = storage->count;

    if (!noAllocationsAllowed)
    {
        uint64_t n = 0;
        if (storage)
            n = storage->count;
        uint64_t threshold = n * 5 / 4;
        StorageView* secondPtr = (StorageView*)storage;
        uint64_t second = !secondPtr ? 0 : secondPtr->count;
        if (threshold > second)
            Scaleform_HashSetBase_setRawCapacity_Text_Core(&allocator->paragraphStorage, &allocator->paragraphStorage, threshold);
    }

    ParagraphStorage* currentStorage = (&allocator->paragraphStorage)[0];
    uint64_t current = 0;
    if (currentStorage)
        current = currentStorage->count;
    if (current >= allocator->paragraphStorageCap)
    {
        uint64_t adjusted = 0;
        if (currentStorage)
            adjusted = currentStorage->count;
        (&allocator->paragraphStorageCap)[0] = (uint32_t)adjusted + 10;
    }
    else if ((currentStorage ? currentStorage->count : 0) <= 100)
    {
        (&allocator->paragraphStorageCap)[0] = 100;
    }

    StorageView* finalStorage = ((AllocatorView*)allocator)->paragraphStorage;
    uint64_t newCount = !finalStorage ? 0 : finalStorage->count;
    return oldCount != newCount;
}
}   // namespace ns_Scaleform_Render_Text_Allocator_FlushParagraphFormatCache

// @f4 0x14226f800
namespace ns_Scaleform_Render_Text_Allocator_FlushTextFormatCache {
// src: PC_PDB_2019 0x14226f800
namespace Scaleform { namespace Render { namespace Text {

class TextFormat;

struct HashTable
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

class TextFormatSet
{
public:
    unsigned __int64 GetSize() const { return pTable == 0 ? 0 : pTable->EntryCount; }
    void Scaleform_HashSetBase_setRawCapacity_Text_Core_2(void* pheapAddr, unsigned __int64 newSize); // HashSetBase<TextFormat*,...>::setRawCapacity
    void SetCapacity(void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 newRawSize = (newSize * 5) / 4;
        if (newRawSize <= GetSize())
            return;
        Scaleform_HashSetBase_setRawCapacity_Text_Core_2(pheapAddr, newRawSize);
    }
    HashTable* pTable;
};

// Scaleform::Render::Text::Allocator (bound by address: the class name collides with a shared type under Q5)
struct TextAllocator
{
    char pad00[0x10];
    TextFormatSet TextFormatStorage;   // +0x10
    char pad18[8];
    unsigned int MaxNumTextFormats;              // +0x20
};

bool Scaleform_Render_Text_Allocator_FlushTextFormatCache(TextAllocator* pThis, bool noAllocationsAllowed) // Allocator::FlushTextFormatCache
{
    TextFormatSet& TextFormatStorage = pThis->TextFormatStorage;
    unsigned int& MaxNumTextFormats = pThis->MaxNumTextFormats;
    unsigned __int64 oldSize = TextFormatStorage.GetSize();
    if (!noAllocationsAllowed)
        TextFormatStorage.SetCapacity(&TextFormatStorage, TextFormatStorage.GetSize());
    if (TextFormatStorage.GetSize() >= MaxNumTextFormats)
        MaxNumTextFormats = (unsigned int)TextFormatStorage.GetSize() + 10;
    else if (TextFormatStorage.GetSize() <= 100)
        MaxNumTextFormats = 100;
    return oldSize != TextFormatStorage.GetSize();
}

} } }
}   // namespace ns_Scaleform_Render_Text_Allocator_FlushTextFormatCache

// @f4 0x14226f8d0
namespace ns_Scaleform_Render_Text_ParagraphFormat_FreeTabStops {
struct Object;
struct Object2;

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

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

extern Object* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_Text_ParagraphFormat_FreeTabStops(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m10);
    apArg1->m10 = 0;
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_FreeTabStops

// @f4 0x14226f980
namespace ns_Scaleform_Render_Text_TextFormat_GetFontList {
// Stand-in for the one-pointer Scaleform string used by the shared empty-string global.
struct FontListString
{
	void* pData;
};

// Scaleform::StringDH holds two pointers; the format has a font list and a URL of that type.
struct FontListStringDH
{
	void* pData;
	void* m_heap;
};

// The real layout of TextFormat: the presentation mask at 0x4a selects the font list at 0x10.
struct FontListFormat
{
	void* pAllocator;                                   // 00
	unsigned int RefCount;                              // 08
	FontListStringDH FontList;                          // 10
	FontListStringDH Url;                               // 20
	void* pImageDesc;                                   // 30
	void* pFontHandle;                                  // 38
	unsigned long ColorV;                               // 40
	short LetterSpacing;                                // 44
	unsigned short FontSize;                            // 46
	unsigned char FormatFlags;                          // 48
	unsigned short PresentMask;                         // 4a

	bool IsFontListSet() const { return (PresentMask & 4) != 0; }
	FontListString const& Scaleform_Render_Text_TextFormat_GetFontList() const;
};

extern FontListString emptyStr_Text_Core;
extern unsigned int S1_Text_Core;

void Scaleform_String_ctor_void(FontListString* a_string);
void atexit_Scaleform_Render_Text_TextFormat_GetFontList_emptyStr();
int atexit_atonexit(void (*a_function)());

// src: PC_PDB_2019 0x14226f980
FontListString const& FontListFormat::Scaleform_Render_Text_TextFormat_GetFontList() const
{
	unsigned int state = S1_Text_Core;
	if (!(state & 1)) {
		S1_Text_Core = state | 1;
		Scaleform_String_ctor_void(&emptyStr_Text_Core);
		atexit_atonexit(atexit_Scaleform_Render_Text_TextFormat_GetFontList_emptyStr);
	}
	// The mask bit selects the format's own font list over the shared empty string.
	if (IsFontListSet()) {
		return *(FontListString const*)&FontList;
	}
	return emptyStr_Text_Core;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_GetFontList

// @f4 0x14226fc40
namespace ns_Scaleform_Render_Text_ParagraphFormat_GetTabStops_u_int {
// src: PC_PDB_2019 0x14226fc40
// Scaleform::Render::Text::ParagraphFormat::GetTabStops

namespace Scaleform { namespace Render { namespace Text {

class ParagraphFormat
{
public:
    const unsigned int* GetTabStops(unsigned int* pnum) const;

private:
    void* pAllocator;           // 0x00
    unsigned int RefCount;      // 0x08
    unsigned int* pTabStops;    // 0x10
};

const unsigned int* ParagraphFormat::GetTabStops(unsigned int* pnum) const
{
    if (pTabStops)
    {
        if (pnum)
            *pnum = *pTabStops;
        return pTabStops + 1;
    }
    return 0;
}

} } } // namespace Scaleform::Render::Text
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_GetTabStops_u_int

// @f4 0x14226fc60
namespace ns_Scaleform_Render_Text_ParagraphFormat_GetTabStops_void {
// Scaleform_Render_Text_ParagraphFormat_GetTabStops: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_Render_Text_ParagraphFormat_GetTabStops(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_GetTabStops_void

// @f4 0x14226fc70
namespace ns_Scaleform_Render_Text_ParagraphFormat_InitByDefaultValues {
namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void Free(void* ptr);
};

}  // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {
namespace Text {

class Allocator;

class ParagraphFormat {
public:
    Allocator* pAllocator;
    unsigned int RefCount;
    unsigned int* pTabStops;
    unsigned short BlockIndent;
    short Indent;
    short Leading;
    unsigned short LeftMargin;
    unsigned short RightMargin;
    unsigned short PresentMask;

    void InitByDefaultValues();
};

// src: PC_PDB_2019 0x14226fc70
void ParagraphFormat::InitByDefaultValues() {
    PresentMask &= ~0x0600;
    PresentMask |= 0x0001;
    BlockIndent = 0;
    PresentMask &= ~0x0002;
    Indent = 0;
    PresentMask &= ~0x0004;
    Leading = 0;
    PresentMask &= ~0x0008;
    LeftMargin = 0;
    PresentMask &= ~0x0010;
    RightMargin = 0;
    PresentMask &= ~0x0020;
    PresentMask &= ~0x8080;
    Scaleform_Memory_pGlobalHeap->Free(pTabStops);
    pTabStops = nullptr;
    PresentMask &= 0xFFBF;
}

}  // namespace Text
}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_InitByDefaultValues

// @f4 0x14226fcd0
namespace ns_Scaleform_Render_Text_TextFormat_InitByDefaultValues {
namespace Scaleform
{
    // src: PC_PDB_2019 (Scaleform::String, reduced)
    class String
    {
    public:
        void Clear();

        void* pData;
    };

    // src: PC_PDB_2019 (Scaleform::StringDH)
    class StringDH : public String
    {
    public:
        void* pHeap;
    };

    class RefCountImpl;
}

// Scaleform::RefCountImpl::Release (not bound yet)
void Scaleform_RefCountImpl_Release(Scaleform::RefCountImpl* pObject);

namespace Scaleform
{
    // src: PC_PDB_2019 (Scaleform::RefCountImpl, reduced)
    class RefCountImpl
    {
    public:
        void Release() { Scaleform_RefCountImpl_Release(this); }
    };

    // src: PC_PDB_2019 (Scaleform::Ptr<C>, reduced)
    template <class C>
    class Ptr
    {
    public:
        Ptr& operator=(C* p)
        {
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            class Allocator;
            class HTMLImageTagDesc;

            // src: PC_PDB_2019 (Scaleform::Render::Text::FontHandle)
            class FontHandle : public RefCountImpl
            {
            };

            // src: PC_PDB_2019 (Scaleform::Render::Text::TextFormat)
            class TextFormat
            {
            public:
                enum
                {
                    Format_Bold = 0x1,
                    Format_Italic = 0x2,
                    Format_Underline = 0x4,
                    Format_Kerning = 0x8
                };

                enum
                {
                    PresentMask_Color = 0x1,
                    PresentMask_LetterSpacing = 0x2,
                    PresentMask_FontList = 0x4,
                    PresentMask_FontSize = 0x8,
                    PresentMask_Bold = 0x10,
                    PresentMask_Italic = 0x20,
                    PresentMask_Underline = 0x40,
                    PresentMask_Kerning = 0x80,
                    PresentMask_Url = 0x100,
                    PresentMask_ImageDesc = 0x200,
                    PresentMask_Alignment = 0x400,
                    PresentMask_FontHandle = 0x800
                };

                void InitByDefaultValues();
                void SetFontList(const char* pfontList, unsigned __int64 fontListSz = ~(unsigned __int64)0);

                void SetColor32(unsigned int color)
                {
                    ColorV = (ColorV & 0xFF000000u) | (color & 0xFFFFFFu);
                    PresentMask |= PresentMask_Color;
                }
                void SetAlpha(unsigned char alpha)
                {
                    ColorV = (ColorV & 0xFFFFFFu) | ((unsigned long)alpha << 24);
                }
                void SetFontSizeInTwips(unsigned int twips)
                {
                    FontSize = (unsigned short)twips;
                    PresentMask |= PresentMask_FontSize;
                }
                bool IsBold() const { return (FormatFlags & Format_Bold) != 0; }
                bool IsItalic() const { return (FormatFlags & Format_Italic) != 0; }
                bool IsFontHandleSet() const { return (PresentMask & PresentMask_FontHandle) != 0; }
                void ClearFontHandle()
                {
                    pFontHandle = 0;
                    PresentMask &= ~PresentMask_FontHandle;
                }
                void SetBold(bool bold = true)
                {
                    if (IsFontHandleSet() && IsBold() != bold)
                        ClearFontHandle();
                    if (bold)
                        FormatFlags |= Format_Bold;
                    else
                        FormatFlags &= ~Format_Bold;
                    PresentMask |= PresentMask_Bold;
                }
                void SetItalic(bool italic = true)
                {
                    if (IsFontHandleSet() && IsItalic() != italic)
                        ClearFontHandle();
                    if (italic)
                        FormatFlags |= Format_Italic;
                    else
                        FormatFlags &= ~Format_Italic;
                    PresentMask |= PresentMask_Italic;
                }
                void SetUnderline(bool underline = true)
                {
                    if (underline)
                        FormatFlags |= Format_Underline;
                    else
                        FormatFlags &= ~Format_Underline;
                    PresentMask |= PresentMask_Underline;
                }
                void SetKerning(bool kerning = true)
                {
                    if (kerning)
                        FormatFlags |= Format_Kerning;
                    else
                        FormatFlags &= ~Format_Kerning;
                    PresentMask |= PresentMask_Kerning;
                }
                void ClearLetterSpacing()
                {
                    LetterSpacing = 0;
                    PresentMask &= ~PresentMask_LetterSpacing;
                }
                void ClearAlignment() { PresentMask &= ~PresentMask_Alignment; }
                void ClearUrl()
                {
                    Url.Clear();
                    PresentMask &= ~PresentMask_Url;
                }

                Allocator* pAllocator;              // 00
                unsigned int RefCount;              // 08
                StringDH FontList;                  // 10
                StringDH Url;                       // 20
                Ptr<HTMLImageTagDesc> pImageDesc;   // 30
                Ptr<FontHandle> pFontHandle;        // 38
                unsigned long ColorV;               // 40
                short LetterSpacing;                // 44
                unsigned short FontSize;            // 46
                unsigned char FormatFlags;          // 48
                unsigned short PresentMask;         // 4a
            };

            // src: PC_PDB_2019 0x14226fcd0
            // Black 12 pt Times New Roman, no styles, no letter spacing, alignment or URL.
            void TextFormat::InitByDefaultValues()
            {
                SetColor32(0);
                SetFontList("Times New Roman");
                SetFontSizeInTwips(240);
                SetBold(false);
                SetItalic(false);
                SetUnderline(false);
                SetKerning(false);
                SetAlpha(255);
                ClearLetterSpacing();
                ClearAlignment();
                ClearUrl();
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_InitByDefaultValues

// @f4 0x142270790
namespace ns_Scaleform_Render_Text_TextFormat_IsFontSame {
// src: PC_PDB_2019 0x142270790
namespace Scaleform {

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile int RefCount;
        char Data[1];
    };
    unsigned __int64 HeapTypeBits;
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(unsigned __int64)3); }
    const char* ToCStr() const { return GetData()->Data; }
    static int CompareNoCase(const char* a, const char* b);
};

namespace Render { namespace Text {

class FontHandle;

class TextFormat
{
public:
    enum
    {
        Format_Bold = 0x1,
        Format_Italic = 0x2,
        PresentMask_FontName = 0x4,
        PresentMask_FontHandle = 0x800
    };
    char pad[0x10];
    String FontName;              // +0x10
    char pad18[0x20];
    FontHandle* pFontHandle;      // +0x38
    char pad40[8];
    unsigned char FormatFlags;    // +0x48
    char pad49;
    unsigned short PresentMask;   // +0x4a

    bool IsFontNameSet() const { return (PresentMask >> 2) & 1; }
    bool IsFontHandleSet() const { return (PresentMask >> 11) & 1; }
    bool IsBold() const { return (FormatFlags & Format_Bold) != 0; }
    bool IsItalic() const { return (FormatFlags & Format_Italic) != 0; }

    bool IsFontSame(const TextFormat& fmt) const;
};

bool TextFormat::IsFontSame(const TextFormat& fmt) const
{
    return ((IsFontNameSet() && fmt.IsFontNameSet() && String::CompareNoCase(FontName.ToCStr(), fmt.FontName.ToCStr()) == 0) ||
            (IsFontHandleSet() && fmt.IsFontHandleSet() && pFontHandle == fmt.pFontHandle)) &&
           IsBold() == fmt.IsBold() && IsItalic() == fmt.IsItalic();
}

} } }
}   // namespace ns_Scaleform_Render_Text_TextFormat_IsFontSame

// @f4 0x142270840
namespace ns_Scaleform_Render_Text_TextFormat_IsHTMLFontTagSame {
// src: PC_PDB_2019 0x142270840 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, enum values, helpers)
namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (members, HeapType, GetData, ToCStr, CompareNoCase)
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        union DataDescUnion
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
            uint8_t unknown000[0x8];
        };

        DataDesc* GetData() const
        {
            DataDescUnion bits;
            bits.pData = pData;
            bits.HeapTypeBits = bits.HeapTypeBits & ~(unsigned __int64)HT_Mask;
            return bits.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }

        static int CompareNoCase(const char*, const char*);
        int CompareNoCase(const String& str) const { return CompareNoCase(GetData()->Data, str.ToCStr()); }

        union
        {
            DataDesc* pData;
            uint8_t unknown000[0x8];
        };
    };

    // src: PDB 1.10.155 (base, member)
    class StringDH : public String
    {
    public:
        MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (member)
    template <class T>
    class Ptr
    {
    public:
        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            class Allocator;
            class HTMLImageTagDesc;
            class FontHandle;

            // src: PDB 1.10.155 (FixpToPixels)
            template <class T>
            inline T FixpToPixels(T x)
            {
                return (T)(x / 20);
            }

            template <>
            inline float FixpToPixels(float x)
            {
                return x * 0.05f;
            }

            // src: PDB 1.10.155 (members, flags, accessors, IsHTMLFontTagSame)
            class TextFormat
            {
            public:
                enum
                {
                    Format_Kerning = 0x8
                };

                enum
                {
                    PresentMask_FontList = 0x4,
                    PresentMask_FontHandle = 0x800
                };

                bool IsKerning() const { return (FormatFlags & Format_Kerning) != 0; }
                unsigned int GetColor32() const { return ColorV; }
                unsigned char GetAlpha() const { return (unsigned char)((ColorV >> 24) & 0xff); }
                float GetLetterSpacing() const { return FixpToPixels(LetterSpacing); }
                float GetFontSize() const { return FixpToPixels((float)FontSize); }
                bool IsFontListSet() const { return (PresentMask & PresentMask_FontList) != 0; }
                bool IsFontHandleSet() const { return (PresentMask & PresentMask_FontHandle) != 0; }

                bool IsHTMLFontTagSame(const TextFormat& fmt) const;

                Allocator* pAllocator;
                unsigned int RefCount;
                StringDH FontList;
                StringDH Url;
                Ptr<HTMLImageTagDesc> pImageDesc;
                Ptr<FontHandle> pFontHandle;
                unsigned long ColorV;
                short LetterSpacing;
                unsigned short FontSize;
                unsigned char FormatFlags;
                unsigned short PresentMask;
            };

            // same font (by name or handle), colour, alpha, size, kerning and letter spacing
            bool TextFormat::IsHTMLFontTagSame(const TextFormat& fmt) const
            {
                bool sameFont = (IsFontListSet() && fmt.IsFontListSet() && FontList.CompareNoCase(fmt.FontList) == 0) ||
                                (IsFontHandleSet() && fmt.IsFontHandleSet() &&
                                 pFontHandle.pObject == fmt.pFontHandle.pObject);
                return sameFont && (GetColor32() & 0xffffffu) == (fmt.GetColor32() & 0xffffffu) &&
                       GetAlpha() == fmt.GetAlpha() && GetFontSize() == fmt.GetFontSize() &&
                       IsKerning() == fmt.IsKerning() && GetLetterSpacing() == fmt.GetLetterSpacing();
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_IsHTMLFontTagSame

// @f4 0x142270a40
namespace ns_Scaleform_Render_Text_TextFormat_IsUrlCleared {
void* Scaleform_String_GetLength(void* object);

struct FlaggedObject
{
    uint8_t unk00[0x20];
    uint8_t sub[0x2a];
    uint16_t flags;
};

bool Scaleform_Render_Text_TextFormat_IsUrlCleared(FlaggedObject* object)
{
    if ((object->flags & 0x100) != 0)
    {
        if (Scaleform_String_GetLength(&object->sub) == 0)
            return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_IsUrlCleared

// @f4 0x142271210
namespace ns_Scaleform_Render_Text_Allocator_Remove_Scaleform_Render_Text_ParagraphFormat {
extern void Scaleform_HashSetBase_RemoveAlt_Scaleform_Render_Text_ParagraphFormat(uint64_t, uint64_t);

void Scaleform_Render_Text_Allocator_Remove_Scaleform_Render_Text_ParagraphFormat(int64_t argument1,uint64_t argument2)
{

  Scaleform_HashSetBase_RemoveAlt_Scaleform_Render_Text_ParagraphFormat((uint64_t)(argument1 + 0x18), (uint64_t)(&argument2));
  return;
}
}   // namespace ns_Scaleform_Render_Text_Allocator_Remove_Scaleform_Render_Text_ParagraphFormat

// @f4 0x142271230
namespace ns_Scaleform_Render_Text_Allocator_Remove_Scaleform_Render_Text_TextFormat {
extern void Scaleform_HashSetBase_RemoveAlt_Scaleform_Render_Text_TextFormat(uint64_t, uint64_t);

void Scaleform_Render_Text_Allocator_Remove_Scaleform_Render_Text_TextFormat(int64_t argument1,uint64_t argument2)
{

  Scaleform_HashSetBase_RemoveAlt_Scaleform_Render_Text_TextFormat((uint64_t)(argument1 + 0x10), (uint64_t)(&argument2));
  return;
}
}   // namespace ns_Scaleform_Render_Text_Allocator_Remove_Scaleform_Render_Text_TextFormat

// @f4 0x1422712d0
namespace ns_Scaleform_Render_Text_TextFormat_SetBold {
struct StateObject
{
    uint8_t unk00[0x38];
    void* unk38;
    uint8_t unk40[0x08];
    uint8_t flags48;
    uint8_t unk49;
    uint16_t flags4a;
};

void Scaleform_RefCountImpl_Release(void* object);

void Scaleform_Render_Text_TextFormat_SetBold(StateObject* self, uint8_t enable)
{
    uint16_t flags = self->flags4a;
    if (((uint8_t)(flags >> 11) & 1) != 0 && (self->flags48 & 1) != enable)
    {
        void* object = self->unk38;
        if (object != 0)
            Scaleform_RefCountImpl_Release(object);
        self->unk38 = 0;
        self->flags4a &= 0xF7FF;
    }

    if (enable != 0)
        self->flags48 |= 1;
    else
        self->flags48 &= 0xFE;
    self->flags4a |= 0x10;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_SetBold

// @f4 0x142271490
namespace ns_Scaleform_Render_Text_TextFormat_SetFontHandle {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38;
    uint8_t pad40[0xa];
    unsigned short m4a;
};

void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Render_Text_TextFormat_SetFontHandle(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2);
    }
    if (apArg1->m38 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m38);
    }
    (&apArg1->m38)[0] = apArg2;
    apArg1->m4a |= 0x800;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_SetFontHandle

// @f4 0x1422714e0
namespace ns_Scaleform_Render_Text_TextFormat_SetFontList_Scaleform_String {
struct TaggedString {
    void* data;
};

struct Object {
    uint8_t unk00[0x10];
    TaggedString string;
    uint8_t unk18[0x20];
    void* cleanup;
    uint8_t unk40[0x0a];
    uint16_t flags;
};
void* Scaleform_String_GetLength(void*);
int Scaleform_String_CompareNoCase_char_char(const char*,const char*);
void Scaleform_RefCountImpl_Release(void* target);
void Scaleform_String_operator_assign_Scaleform_String(TaggedString* dest, TaggedString* src);
extern "C" char* strchr_2(const char* str, int ch);

static inline char* stringData(void* tagged)
{
    return (char*)((uintptr_t)tagged & ~(uintptr_t)3) + 0xc;
}

void Scaleform_Render_Text_TextFormat_SetFontList_Scaleform_String(Object* self, TaggedString* other)
{
    if (((uint8_t)(self->flags >> 11) & 1) != 0) {
        void* first = Scaleform_String_GetLength((void*)&self->string);
        void* second = Scaleform_String_GetLength((void*)other);
        if (first != second || Scaleform_String_CompareNoCase_char_char((const char*)(stringData(self->string.data)), (const char*)(stringData(other->data)))) {
            if (self->cleanup)
                Scaleform_RefCountImpl_Release(self->cleanup);
            self->cleanup = 0;
            self->flags &= 0xf7ff;
        }
    }

    Scaleform_String_operator_assign_Scaleform_String(&self->string, other);
    void* tagged = self->string.data;
    self->flags |= 4;
    if (!strchr_2(stringData(tagged), ','))
        self->flags |= 0x1000;
    else
        self->flags &= 0xefff;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_SetFontList_Scaleform_String

// @f4 0x1422715c0
namespace ns_Scaleform_Render_Text_TextFormat_SetFontList_char_u_int64 {
extern const char* strchr_2(const char*, int);

namespace Scaleform {
struct String {
    uintptr_t taggedData;
    const char* text() const {
        return reinterpret_cast<const char*>(taggedData & ~uintptr_t(3)) + 12;
    }
    size_t Scaleform_String_GetLength() const;
    static int CompareNoCase(const char*, const char*, ptrdiff_t);
    void Scaleform_String_Clear();
    void Scaleform_String_AppendString_char_int64(const char*, ptrdiff_t);
};
struct FontHandle { void Scaleform_RefCountImpl_Release(); };
namespace Render { namespace Text {
struct TextFormat {
    char formatHeader[16];
    String fontList;
    char textAttributes[32];
    FontHandle* font;
    char fontAttributes[10];
    unsigned short presentMask;
    bool hasFontHandle() const { return (presentMask & 0x800) != 0; }
    void SetFontList(const char*, size_t);
};

// src: PC_PDB_2019 0x1422715c0
void TextFormat::SetFontList(const char* names, size_t length) {
    if (length == size_t(-1))
        length = strlen(names);
    if (hasFontHandle() &&
        (fontList.Scaleform_String_GetLength() != length || String::CompareNoCase(fontList.text(), names, length))) {
        if (font)
            font->Scaleform_RefCountImpl_Release();
        font = 0;
        presentMask &= ~0x800;
    }
    fontList.Scaleform_String_Clear();
    fontList.Scaleform_String_AppendString_char_int64(names, length);
    presentMask |= 4;
    if (!strchr_2(fontList.text(), ','))
        presentMask |= 0x1000;
    else
        presentMask &= ~0x1000;
}
}}
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_SetFontList_char_u_int64

// @f4 0x1422717d0
namespace ns_Scaleform_Render_Text_TextFormat_SetFontName_Scaleform_String {
void Scaleform_Render_Text_TextFormat_SetFontList_Scaleform_String();

void Scaleform_Render_Text_TextFormat_SetFontName_Scaleform_String(void)
{
    Scaleform_Render_Text_TextFormat_SetFontList_Scaleform_String();
    return;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_SetFontName_Scaleform_String

// @f4 0x1422717e0
namespace ns_Scaleform_Render_Text_TextFormat_SetFontName_char_u_int64 {
namespace Scaleform { namespace Render { namespace Text {

class TextFormat
{
public:
    void SetFontList(char const* pfontName, unsigned __int64 fontNameSz);
    void SetFontName(char const* pfontName, unsigned __int64 fontNameSz);
};

} } }

// src: PC_PDB_2019 0x1422717e0
void Scaleform::Render::Text::TextFormat::SetFontName(char const* pfontName, unsigned __int64 fontNameSz)
{
    if (fontNameSz == -1)
        fontNameSz = strlen(pfontName);
    SetFontList(pfontName, fontNameSz);
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_SetFontName_char_u_int64

// @f4 0x142271800
namespace ns_Scaleform_Render_Text_TextFormat_SetFontName_wchar_t_u_int64 {
extern uint64_t Scaleform_SFwcslen(uint64_t);
extern void Scaleform_Render_Text_TextFormat_SetFontList_wchar_t_u_int64(uint64_t, uint64_t, uint64_t);

void Scaleform_Render_Text_TextFormat_SetFontName_wchar_t_u_int64(uint64_t argument1,uint64_t argument2,int64_t argument3)
{
  if (argument3 == -1) {
    argument3 = Scaleform_SFwcslen((uint64_t)(argument2));
  }
  Scaleform_Render_Text_TextFormat_SetFontList_wchar_t_u_int64((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_SetFontName_wchar_t_u_int64

// @f4 0x142271840
namespace ns_Scaleform_Render_Text_TextFormat_SetFontSize {
extern float real_454ccccd;
extern float real_41a00000;

struct Value
{
    uint8_t unk00[0x46];
    uint16_t field46;
    uint8_t unk48[0x4a - 0x48];
    uint16_t flags4a;
};

void Scaleform_Render_Text_TextFormat_SetFontSize(Value* value, float amount)
{
    if (real_454ccccd > amount)
    {
        amount = amount * real_41a00000;
        value->flags4a |= 8;
        value->field46 = (uint16_t)(int64_t)amount;
    }
    else
    {
        value->flags4a |= 8;
        value->field46 = 0xffff;
    }
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_SetFontSize

// @f4 0x142271880
namespace ns_Scaleform_Render_Text_TextFormat_SetFontSizeInFixp {
// src: PC_PDB_2019 0x142271880
void Scaleform_Render_Text_TextFormat_SetFontSizeInFixp(void* self, unsigned int value) {
    unsigned short out = 0xffff;
    if (value <= 0x10000) out = (unsigned short)value;
    *(unsigned short*)((char*)self + 0x4a) |= 8;
    *(unsigned short*)((char*)self + 0x46) = out;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_SetFontSizeInFixp

// @f4 0x1422718a0
namespace ns_Scaleform_Render_Text_TextFormat_SetImageDesc {
void Scaleform_RefCountNTSImpl_Release(void* ptr);

struct RefCounted
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;
};

struct Object
{
    uint8_t unk00[0x30];
    RefCounted* ref;
    uint8_t unk38[0x12];
    uint16_t flags;
};

void Scaleform_Render_Text_TextFormat_SetImageDesc(Object* self, RefCounted* ref)
{
    if (ref != nullptr)
        ++ref->refCount;

    if (self->ref != nullptr)
        Scaleform_RefCountNTSImpl_Release(self->ref);

    uint16_t* flags = &self->flags;
    self->ref = ref;
    *flags |= 0x200;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_SetImageDesc

// @f4 0x1422718f0
namespace ns_Scaleform_Render_Text_TextFormat_SetItalic {
namespace Scaleform
{
    // Out-of-line reference release shared by the virtual ref-counted classes.
    class RefCountVImpl
    {
    public:
        void Scaleform_RefCountImpl_Release();
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;

        Ptr& operator=(C* p)
        {
            if (pObject)
                pObject->Scaleform_RefCountImpl_Release();
            pObject = p;
            return *this;
        }
    };

    struct StringDH
    {
        void* pData;
        void* pHeap;
    };

namespace Render
{
namespace Text
{
    class Allocator;
    class HTMLImageTagDesc;

    class FontHandle : public RefCountVImpl
    {
    };

    class TextFormat
    {
    public:
        Allocator* pAllocator;
        uint32_t RefCount;
        StringDH FontList;
        StringDH Url;
        Ptr<HTMLImageTagDesc> pImageDesc;
        Ptr<FontHandle> pFontHandle;
        uint32_t ColorV;
        int16_t LetterSpacing;
        uint16_t FontSize;
        uint8_t FormatFlags;
        uint16_t PresentMask;

        bool IsFontHandleSet() const { return (PresentMask >> 11) & 1; }
        bool IsItalic() const { return (FormatFlags >> 1) & 1; }
        void ClearFontHandle()
        {
            pFontHandle = 0;
            PresentMask &= ~0x800;
        }

        void SetItalic(bool italic);
    };

    // Sets the italic flag; a cached font handle that no longer fits the style is dropped.
    // src: PC_PDB_2019 0x1422718f0
    void TextFormat::SetItalic(bool italic)
    {
        if (IsFontHandleSet() && IsItalic() != italic)
            ClearFontHandle();
        if (italic)
            FormatFlags |= 2;
        else
            FormatFlags &= ~2;
        PresentMask |= 0x20;
    }
}
}
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_SetItalic

// @f4 0x142271970
namespace ns_Scaleform_Render_Text_TextFormat_SetKerning {
struct Object
{
    uint8_t unk00[0x48];
    uint8_t flags48;
    uint8_t unk49;
    uint16_t flags4a;
};

void Scaleform_Render_Text_TextFormat_SetKerning(Object* object, bool enabled)
{
    if (enabled)
        object->flags48 |= 8;
    else
        object->flags48 &= 0xf7;

    object->flags4a |= 0x80;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_SetKerning

// @f4 0x142271990
namespace ns_Scaleform_Render_Text_ParagraphFormat_SetLeading {
struct FlagsObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint16_t unk1a;
    uint16_t value;
    uint16_t unk1e;
    uint16_t unk20;
    uint16_t flags;
};

void Scaleform_Render_Text_ParagraphFormat_SetLeading(FlagsObject* object, uint16_t value)
{
    object->flags |= 8;
    object->value = value;
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_SetLeading

// @f4 0x1422719a0
namespace ns_Scaleform_Render_Text_ParagraphFormat_SetLeftMargin {
// src: REASONED 0x1422719a0 - paragraph-format setter: it stores one of the numeric format
// fields and sets its dirty bit in the flag word, exactly like its neighbours.

namespace Scaleform
{
namespace Render
{
namespace Text
{
class ParagraphFormat
{
public:
    void SetLeftMargin(unsigned short value);

private:
    unsigned __int64 m_unknown0[2];
    void* m_tabStops;
    unsigned int m_unknown18;
    unsigned short m_value1;
    unsigned short m_value2;
    unsigned short m_value3;
    unsigned short m_flags;
};

void ParagraphFormat::SetLeftMargin(unsigned short value)
{
    m_flags |= 0x10;
    m_value2 = value;
}
}
}
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_SetLeftMargin

// @f4 0x1422719b0
namespace ns_Scaleform_Render_Text_TextFormat_SetLetterSpacingInFixp {
struct Object
{
    uint8_t unk00[0x44];
    uint16_t value;
    uint8_t unk46[0x04];
    uint16_t flags;
};

void Scaleform_Render_Text_TextFormat_SetLetterSpacingInFixp(Object* object, uint16_t value)
{
    object->flags |= 2;
    object->value = value;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_SetLetterSpacingInFixp

// @f4 0x1422719c0
namespace ns_Scaleform_Render_Text_ParagraphFormat_SetRightMargin {
struct FlagsObject
{
    uint8_t unk00[0x20];
    uint16_t value;
    uint16_t flags;
};

void Scaleform_Render_Text_ParagraphFormat_SetRightMargin(FlagsObject* object, uint16_t value)
{
    object->flags |= 0x20;
    object->value = value;
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_SetRightMargin

// @f4 0x1422719d0
namespace ns_Scaleform_Render_Text_ParagraphFormat_SetTabStops_Text_Core {
namespace Scaleform
{
	typedef size_t UPInt;

	struct AllocInfo;
	struct HeapDesc;
	class SysAllocPaged;

	// src: Scaleform 4 SDK (virtual function order; MSVC places the two Alloc overloads in reverse order)
	class MemoryHeap
	{
	public:
		class LimitHandler;

		virtual ~MemoryHeap();
		virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
		virtual void DestroyArena(UPInt arena);
		virtual bool ArenaIsEmpty(UPInt arena);
		virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
		virtual void SetLimitHandler(LimitHandler* handler);
		virtual void SetLimit(UPInt newLimit);
		virtual void AddRef();
		virtual void Release();
		virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
		virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

	extern MemoryHeap* Scaleform_Memory_pGlobalHeap; // Memory::pGlobalHeap

	namespace Render
	{
		namespace Text
		{
			class Allocator;

			class ParagraphFormat
			{
			public:
				enum
				{
					PresentMask_TabStops = 0x40
				};

				void SetTabStops(unsigned num, ...);

				void FreeTabStops()
				{
					Scaleform_Memory_pGlobalHeap->Free(pTabStops);
					pTabStops = 0;
				}
				void AllocTabStops(unsigned num)
				{
					FreeTabStops();
					pTabStops = (unsigned*)Scaleform_Memory_pGlobalHeap->Alloc((num + 1) * sizeof(unsigned));
					pTabStops[0] = num;
				}
				void ClearTabStops()
				{
					FreeTabStops();
					PresentMask &= ~PresentMask_TabStops;
				}

				Allocator* pAllocator;
				unsigned RefCount;
				unsigned* pTabStops;
				unsigned short BlockIndent;
				short Indent;
				short Leading;
				unsigned short LeftMargin;
				unsigned short RightMargin;
				unsigned short PresentMask;
			};

			// src: PC_PDB_2019 0x1422719d0 (Scaleform 4 Text_Core.cpp)
			void ParagraphFormat::SetTabStops(unsigned num, ...)
			{
				if (num > 0)
				{
					if (!pTabStops || pTabStops[0] != num)
					{
						FreeTabStops();
						AllocTabStops(num);
					}
					va_list vl;
					va_start(vl, num);
					for (unsigned i = 0; i < num; ++i)
					{
						unsigned v = va_arg(vl, unsigned);
						pTabStops[i + 1] = v;
					}
					va_end(vl);
					PresentMask |= PresentMask_TabStops;
				}
				else
					ClearTabStops();
			}
		}
	}
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_SetTabStops_Text_Core

// @f4 0x142271ad0
namespace ns_Scaleform_Render_Text_ParagraphFormat_SetTabStops_Text_Core_2 {
struct MemoryManager;

struct HandleObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* handle;
    uint64_t unk18;
    uint16_t unk20;
    uint16_t flags;
};

class HandleManager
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
    virtual void unk60(void* handle);
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_Text_ParagraphFormat_CopyTabStops(HandleObject* object, void* arg);

void Scaleform_Render_Text_ParagraphFormat_SetTabStops(HandleObject* object, uint32_t* count)
{
    if (count != 0 && *count > 0)
    {
        Scaleform_Render_Text_ParagraphFormat_CopyTabStops(object, count);
        object->flags |= 0x40;
        return;
    }

    (*reinterpret_cast<HandleManager**>(&Scaleform_Memory_pGlobalHeap))->unk60(object->handle);
    object->handle = 0;
    object->flags &= 0xffbf;
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_SetTabStops_Text_Core_2

// @f4 0x142271b20
namespace ns_Scaleform_Render_Text_ParagraphFormat_SetTabStopsElement {
void Scaleform_Render_Text_ParagraphFormat_SetTabStopsElement(int64_t argument1,uint32_t argument2,uint32_t argument3)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(argument1 + 0x10);
  if ((value1 != (uint32_t *)0x0) && (argument2 < *value1)) {
    value1[argument2 + 1] = argument3;
  }
  return;
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_SetTabStopsElement

// @f4 0x142271b40
namespace ns_Scaleform_Render_Text_TextFormat_SetUnderline {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct TextFormat
{
    uint8_t unknown000[0x48];
    uint8_t flags;
    uint16_t unknown04a;
};

void Scaleform_Render_Text_TextFormat_SetUnderline(TextFormat* object, bool underline)
{
    if (underline)
    {
        object->flags |= 4;
        object->unknown04a |= 0x40;
    }
    else
    {
        object->flags &= 0xfb;
        object->unknown04a |= 0x40;
    }
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_SetUnderline

// @f4 0x142271b60
namespace ns_Scaleform_Render_Text_TextFormat_SetUrl_Scaleform_String {
extern void Scaleform_String_operator_assign_Scaleform_String(uint64_t);

void Scaleform_Render_Text_TextFormat_SetUrl_Scaleform_String(int64_t argument1)
{
  Scaleform_String_operator_assign_Scaleform_String((uint64_t)(argument1 + 0x20));
  *(uint16_t *)(argument1 + 0x4a) = *(uint16_t *)(argument1 + 0x4a) | 0x100;
  return;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_SetUrl_Scaleform_String

// @f4 0x142271b90
namespace ns_Scaleform_Render_Text_TextFormat_SetUrl_char_u_int64 {
extern void Scaleform_String_AppendString_char_int64(uint64_t, uint64_t, uint64_t);
extern void Scaleform_String_Clear(uint64_t);

void Scaleform_Render_Text_TextFormat_SetUrl_char_u_int64(int64_t argument1,int64_t argument2,int64_t argument3)
{
  if (argument3 == -1) {
    argument3 = -1;
    do {
      argument3 = argument3 + 1;
    } while (*(char *)(argument2 + argument3) != '\0');
  }
  Scaleform_String_Clear((uint64_t)(argument1 + 0x20));
  Scaleform_String_AppendString_char_int64((uint64_t)(argument1 + 0x20), (uint64_t)(argument2), (uint64_t)(argument3));
  *(uint16_t *)(argument1 + 0x4a) = *(uint16_t *)(argument1 + 0x4a) | 0x100;
  return;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_SetUrl_char_u_int64

// @f4 0x142271c00
namespace ns_Scaleform_Render_Text_TextFormat_SetUrl_wchar_t_u_int64 {
extern uint64_t Scaleform_SFwcslen(uint64_t);
extern void Scaleform_String_AppendString_wchar_t_int64(uint64_t, uint64_t, uint64_t);
extern void Scaleform_String_Clear(uint64_t);

void Scaleform_Render_Text_TextFormat_SetUrl_wchar_t_u_int64(int64_t argument1,uint64_t argument2,int64_t argument3)
{
  if (argument3 == -1) {
    argument3 = Scaleform_SFwcslen((uint64_t)(argument2));
  }
  Scaleform_String_Clear((uint64_t)(argument1 + 0x20));
  Scaleform_String_AppendString_wchar_t_int64((uint64_t)(argument1 + 0x20), (uint64_t)(argument2), (uint64_t)(argument3));
  *(uint16_t *)(argument1 + 0x4a) = *(uint16_t *)(argument1 + 0x4a) | 0x100;
  return;
}
}   // namespace ns_Scaleform_Render_Text_TextFormat_SetUrl_wchar_t_u_int64

// @f4 0x142271c70
namespace ns_Scaleform_Render_Text_ParagraphFormat_TabStopsEqual {
bool Scaleform_Render_Text_ParagraphFormat_TabStopsEqual(int64_t argument1,uint32_t *argument2)
{
  uint32_t *value1;
  int value2;

  value1 = *(uint32_t **)(argument1 + 0x10);
  if (value1 == argument2) {
    return true;
  }
  if ((value1 != (uint32_t *)0x0) && (argument2 != (uint32_t *)0x0)) {
    if (*value1 == *argument2) {
      value2 = memcmp((const void *)(value1 + 1), (const void *)(argument2 + 1), (size_t)(((uint64_t)*value1) << 2));
      return value2 == 0;
    }
  }
  return false;
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_TabStopsEqual

// @f4 0x142271cc0
namespace ns_Scaleform_Render_Text_Allocator_VisitTextFormatCache {
// src: PC_PDB_2019 0x142271cc0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members, constructor, IsEmpty, IsEndOfChain, GetCachedHash, Clear)
    template <class T, class Hashing>
    class HashsetCachedEntry
    {
    public:
        HashsetCachedEntry(const HashsetCachedEntry& other)
            : NextInChain(other.NextInChain), HashValue(other.HashValue), Value(other.Value)
        {
        }

        bool IsEmpty() const { return NextInChain == -2; }
        bool IsEndOfChain() const { return NextInChain == -1; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
        void Clear() { NextInChain = -2; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (member, TableType, E, ConstIterator, Iterator, Begin, End)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        typedef HashSetBase<T, Hasher, AltHasher, Allocation, EntryType> OwnType;

        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        // the entries follow the table's header
        EntryType& E(unsigned __int64 index) const { return reinterpret_cast<EntryType*>(pTable + 1)[index]; }

        struct ConstIterator
        {
            ConstIterator(const OwnType* owner, __int64 index) : pHash(owner), Index(index) {}

            // step to the next entry that is in use
            void operator++()
            {
                if (Index <= static_cast<__int64>(pHash->pTable->SizeMask))
                {
                    Index++;
                    while (static_cast<unsigned __int64>(Index) <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        Index++;
                    }
                }
            }

            bool IsEnd() const
            {
                return pHash == 0 || pHash->pTable == 0 || Index > static_cast<__int64>(pHash->pTable->SizeMask);
            }

            bool operator==(const ConstIterator& other) const
            {
                if (IsEnd() && other.IsEnd())
                {
                    return true;
                }
                return pHash == other.pHash && Index == other.Index;
            }

            bool operator!=(const ConstIterator& other) const { return !(*this == other); }

            const OwnType* pHash;
            __int64 Index;
        };

        struct Iterator : public ConstIterator
        {
            Iterator(const OwnType* owner, __int64 index) : ConstIterator(owner, index) {}

            T& operator*() const { return const_cast<OwnType*>(this->pHash)->E(this->Index).Value; }

            void Remove() { RemoveAlt(operator*()); }

            template <class Arg>
            void RemoveAlt(const Arg& key)
            {
                OwnType* owner = const_cast<OwnType*>(this->pHash);
                const unsigned __int64 hashValue = AltHasher()(key);
                __int64 index = hashValue & owner->pTable->SizeMask;

                EntryType* entry = &owner->E(index);

                // nothing to do for an empty slot or one taken by another chain
                if (entry->IsEmpty() || entry->GetCachedHash(owner->pTable->SizeMask) != static_cast<unsigned __int64>(index))
                {
                    return;
                }

                const __int64 homeIndex = index;
                __int64 before = -1;

                while (entry->GetCachedHash(owner->pTable->SizeMask) != static_cast<unsigned __int64>(homeIndex) || !(entry->Value == key))
                {
                    before = index;
                    index = entry->NextInChain;
                    if (index == -1)
                    {
                        return;
                    }
                    entry = &owner->E(index);
                }

                if (index == this->Index)
                {
                    if (homeIndex == index)
                    {
                        // the chain's head goes: its follower moves up into the head slot
                        if (!entry->IsEndOfChain())
                        {
                            EntryType* follower = &owner->E(entry->NextInChain);
                            entry->Clear();
                            ::new (entry) EntryType(*follower);
                            entry = follower;
                            --this->Index;
                        }
                    }
                    else
                    {
                        owner->E(before).NextInChain = entry->NextInChain;
                    }

                    entry->Clear();
                    owner->pTable->EntryCount--;
                }
            }
        };

        Iterator Begin()
        {
            if (pTable == 0)
            {
                return Iterator(0, 0);
            }

            // the first entry in use
            unsigned __int64 first = 0;
            while (first <= pTable->SizeMask && E(first).IsEmpty())
            {
                first++;
            }
            return Iterator(this, first);
        }

        Iterator End() { return Iterator(0, 0); }

        TableType* pTable;
    };

    // src: PDB 1.10.155 (base)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>
    {
    };

    // src: PDB 1.10.155 (base)
    template <class T, class Hasher, class AltHasher, int Id, class EntryType>
    class HashSetLH : public HashSet<T, Hasher, AltHasher, AllocatorLH<T, Id>, EntryType>
    {
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (HashFunctor and its members)
            class TextFormat
            {
            public:
                struct HashFunctor
                {
                    static unsigned __int64 CalcHash(const TextFormat& data);
                    unsigned __int64 operator()(const TextFormat* data) const { return CalcHash(*data); }
                };
            };

            // src: PDB 1.10.155 (members, TextFormatVisitor and its slots, VisitTextFormatCache)
            class Allocator
            {
            public:
                struct TextFormatVisitor
                {
                    virtual ~TextFormatVisitor();
                    virtual bool Visit(const TextFormat& format) = 0;
                };

                void VisitTextFormatCache(TextFormatVisitor& visitor);

                uint8_t unknown000[0x10];
                HashSetLH<TextFormat*, TextFormat::HashFunctor, TextFormat::HashFunctor, 74,
                          HashsetCachedEntry<TextFormat*, TextFormat::HashFunctor> > TextFormatStorage;
            };

            void Allocator::VisitTextFormatCache(TextFormatVisitor& visitor)
            {
                typedef HashSetLH<TextFormat*, TextFormat::HashFunctor, TextFormat::HashFunctor, 74,
                                  HashsetCachedEntry<TextFormat*, TextFormat::HashFunctor> > StorageType;

                // every cached format the visitor turns down (and every empty one) leaves the cache
                for (StorageType::Iterator it = TextFormatStorage.Begin(); it != TextFormatStorage.End(); ++it)
                {
                    TextFormat*& format = *it;
                    if (!format || !visitor.Visit(*format))
                    {
                        it.Remove();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_Allocator_VisitTextFormatCache

// @f4 0x142271e80
namespace ns_Scaleform_HashSetBase_setRawCapacity_Text_Core {
struct AllocInfo {
    uint32_t StatId;
};

struct MemoryHeap {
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
    virtual void* Alloc(uintptr_t size, const AllocInfo* info);
    virtual void v11();
    virtual void Free(void* ptr);
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, uintptr_t size, const AllocInfo* info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_Alg_UpperBit(uintptr_t v);
extern uintptr_t Scaleform_Render_Text_ParagraphFormat_HashFunctor_CalcHash(void* p);


struct Entry {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    void* Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Clear() {

        NextInChain = -2;
    }
};

struct TableType {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase {
    TableType* pTable;

    __forceinline Entry& E(uintptr_t index) {
        return *(((Entry*)(pTable + 1)) + index);
    }
    void setRawCapacity(void* pmemAddr, uintptr_t newSize);
};

extern void Scaleform_HashSetBase_Clear_Text_Core(HashSetBase* self);
extern void Scaleform_HashSetBase_add_void_Scaleform_Render_Text_ParagraphFormat_u_int64(HashSetBase* self, void* pmemAddr, void* const& key, uintptr_t hashValue);

// src: PC_PDB_2019 0x142271e80
void HashSetBase::setRawCapacity(void* pmemAddr, uintptr_t newSize) {
    if (newSize == 0) {
        Scaleform_HashSetBase_Clear_Text_Core(this);
        return;
    }
    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = ((uintptr_t)1) << (Scaleform_Alg_UpperBit(newSize - 1) + 1);
    }

    HashSetBase newHash;
    newHash.pTable = 0;
    AllocInfo info;
    info.StatId = 0x4au;
    newHash.pTable = (TableType*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pmemAddr, sizeof(TableType) + sizeof(Entry) * newSize, &info);
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (uintptr_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uintptr_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            Entry* e = &E(i);
            if (!e->IsEmpty()) {
                uintptr_t hashValue = Scaleform_Render_Text_ParagraphFormat_HashFunctor_CalcHash(e->Value);
                Scaleform_HashSetBase_add_void_Scaleform_Render_Text_ParagraphFormat_u_int64(&newHash, pmemAddr, e->Value, hashValue);
                e->Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_Text_Core

// @f4 0x142271fc0
namespace ns_Scaleform_HashSetBase_setRawCapacity_Text_Core_2 {
struct AllocInfo {
    uint32_t StatId;
};

struct MemoryHeap {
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
    virtual void* Alloc(uintptr_t size, const AllocInfo* info);
    virtual void v11();
    virtual void Free(void* ptr);
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, uintptr_t size, const AllocInfo* info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_Alg_UpperBit(uintptr_t v);
extern uintptr_t Scaleform_Render_Text_TextFormat_HashFunctor_CalcHash(void* p);


struct Entry {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    void* Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Clear() {

        NextInChain = -2;
    }
};

struct TableType {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase {
    TableType* pTable;

    __forceinline Entry& E(uintptr_t index) {
        return *(((Entry*)(pTable + 1)) + index);
    }
    void setRawCapacity(void* pmemAddr, uintptr_t newSize);
};

extern void Scaleform_HashSetBase_Clear_Text_Core_2(HashSetBase* self);
extern void Scaleform_HashSetBase_add_void_Scaleform_Render_Text_TextFormat_u_int64(HashSetBase* self, void* pmemAddr, void* const& key, uintptr_t hashValue);

// src: PC_PDB_2019 0x142271fc0
void HashSetBase::setRawCapacity(void* pmemAddr, uintptr_t newSize) {
    if (newSize == 0) {
        Scaleform_HashSetBase_Clear_Text_Core_2(this);
        return;
    }
    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = ((uintptr_t)1) << (Scaleform_Alg_UpperBit(newSize - 1) + 1);
    }

    HashSetBase newHash;
    newHash.pTable = 0;
    AllocInfo info;
    info.StatId = 0x4au;
    newHash.pTable = (TableType*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pmemAddr, sizeof(TableType) + sizeof(Entry) * newSize, &info);
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (uintptr_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uintptr_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            Entry* e = &E(i);
            if (!e->IsEmpty()) {
                uintptr_t hashValue = Scaleform_Render_Text_TextFormat_HashFunctor_CalcHash(e->Value);
                Scaleform_HashSetBase_add_void_Scaleform_Render_Text_TextFormat_u_int64(&newHash, pmemAddr, e->Value, hashValue);
                e->Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_Text_Core_2

// @f4 0x142c01760
namespace ns_atexit_Scaleform_Render_Text_TextFormat_GetFontList_emptyStr {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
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
    virtual void vf12(Object*);
};


extern Object2* Scaleform_Memory_pGlobalHeap;
extern void* emptyStr_Text_Core;

void atexit_Scaleform_Render_Text_TextFormat_GetFontList_emptyStr()
{
    Object* sub = (Object*)(((unsigned __int64)emptyStr_Text_Core) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
        return;
    }
}
}   // namespace ns_atexit_Scaleform_Render_Text_TextFormat_GetFontList_emptyStr
