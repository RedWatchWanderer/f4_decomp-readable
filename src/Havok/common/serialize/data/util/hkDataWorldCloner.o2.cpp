// Functions of Havok/common/serialize/data/util/hkDataWorldCloner in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x14193cd40
namespace ns_hkDataWorldCloner_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
};


Object* hkDataWorldCloner_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m1c = 0xffffffff;
    return apArg1;
}
}   // namespace ns_hkDataWorldCloner_ctor

// @f4 0x14193cd70
namespace ns_hkDataWorldCloner_clone {
struct hkDataWorld;
struct hkDataObject;

struct hkResult
{
    int m_enum;
};

struct hkRefCounted
{
    void* vtable;
    uint16_t refCount16;
    uint16_t pad0a;
    int refCount32;
};

struct hkDataWorldVtable
{
    void* pad00[8];
    hkDataObject* (*getRoot)(void* world, hkRefCounted** out);
};

struct hkDataWorld_14193cd70
{
    hkDataWorldVtable* vtable;
};

class hkDataWorldCloner
{
public:
    hkResult clone();

private:
    void* m_dstWorld;
    const hkDataWorld_14193cd70* m_srcWorld;
    uint8_t m_copied[16];
};

extern "C" void hkDataWorldCloner_copyObject(hkDataWorldCloner* cloner, hkRefCounted** out, hkDataObject* source);

static inline void hkDataWorldCloner_decRef(hkRefCounted* ref, int delta)
{
    if (ref != nullptr)
    {
        ref->refCount16 = (uint16_t)(ref->refCount16 + (uint16_t)delta);
        if (--ref->refCount32 == 0)
        {
            void** vtable = (void**)ref->vtable;
            ((void (*)(hkRefCounted*, int))vtable[0])(ref, 1);
        }
    }
}

// src: PC_PDB_2019 0x14193cd70
hkResult hkDataWorldCloner::clone()
{
    hkRefCounted* sourceRef;
    hkDataObject* source = m_srcWorld->vtable->getRoot((void*)m_srcWorld, &sourceRef);

    hkRefCounted* copiedRef;
    hkDataWorldCloner_copyObject(this, &copiedRef, source);

    hkDataWorldCloner_decRef(copiedRef, -1);
    hkDataWorldCloner_decRef(sourceRef, -1);

    hkResult result;
    result.m_enum = 0;
    return result;
}
}   // namespace ns_hkDataWorldCloner_clone
