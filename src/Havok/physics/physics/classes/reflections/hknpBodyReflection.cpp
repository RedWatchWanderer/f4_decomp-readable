// Functions of Havok/physics/physics/classes/reflections/hknpBodyReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141a6a590
namespace ns_hknpBody_staticClass {
extern unsigned char hknpBodyClass_2[];

void* hknpBody_staticClass()
{
    return hknpBodyClass_2;
}
}   // namespace ns_hknpBody_staticClass

// @f4 0x141a6a5a0
namespace ns_hknpBodyCinfo_staticClass {
extern unsigned char hknpBodyCinfoClass[];

void* hknpBodyCinfo_staticClass()
{
    return hknpBodyCinfoClass;
}
}   // namespace ns_hknpBodyCinfo_staticClass

// @f4 0x141a6a5b0
namespace ns_cleanupLoadedObjecthknpBody {
void cleanupLoadedObjecthknpBody()
{
}
}   // namespace ns_cleanupLoadedObjecthknpBody

// @f4 0x141a6a5c0
namespace ns_finishLoadedObjecthknpBodyCinfo {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* ptr);

void finishLoadedObjecthknpBodyCinfo(void* object)
{
    if (object != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((uint8_t*)object + 0x20);
}
}   // namespace ns_finishLoadedObjecthknpBodyCinfo

// @f4 0x141a6a5e0
namespace ns_cleanupLoadedObjecthknpBodyCinfo {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x37];
    void* m58; // +0x58
};


void hkStringPtr_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void cleanupLoadedObjecthknpBodyCinfo(Object* apArg1)
{
    if (apArg1->m58 != 0)
    {
        HkRemoveReference(apArg1->m58);
    }
    apArg1->m58 = 0;
    hkStringPtr_dtor(&apArg1->m20);
}
}   // namespace ns_cleanupLoadedObjecthknpBodyCinfo

// @f4 0x141a6a640
namespace ns_hknpBodyCinfo_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hknpBodyCinfo_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m20);
    return apArg1;
}
}   // namespace ns_hknpBodyCinfo_ctor_hkFinishLoadedObjectFlag
