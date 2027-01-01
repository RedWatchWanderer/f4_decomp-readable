#include "f4_common.h"

struct LocalPair
{
    LocalPair(const LocalPair& o) throw() : First(o.First), Second(o.Second) {}
    uint32_t First;             // 0x00
    uint8_t Second;               // 0x04
};

void* BSFixedString_ctor_2(void* self, const void* src) throw();

struct LocalBSFixedString
{
    explicit LocalBSFixedString(const void* src) throw() { BSFixedString_ctor_2(this, src); }

    void* pData;
};

struct LocalEntry
{
    LocalEntry(void* owner, const void* name, const LocalPair* pair) throw()
        : name(name), pair(*pair), owner(owner) {}
    LocalBSFixedString name;
    LocalPair pair;
    void* owner;
};

inline void* operator new(size_t, void* p) throw() { return p; }

void BSTScatterTableKernel_ConstructEntry_BSTTuple_bool(void* apEntry, void* apNext, const void* aKey, const LocalPair* aValue)
{
    new (apEntry) LocalEntry(apNext, aKey, aValue);
}
