// Functions of Havok/common/scenedata/classes/reflections/hkxAttributeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab9b90
namespace ns_hkxAttribute_staticClass {
extern unsigned char hkxAttributeClass[];

void* hkxAttribute_staticClass()
{
    return hkxAttributeClass;
}
}   // namespace ns_hkxAttribute_staticClass

// @f4 0x141ab9ba0
namespace ns_finishLoadedObjecthkxAttribute {
void hkxAttribute_ctor_hkFinishLoadedObjectFlag(void* pThis, int flag);

void finishLoadedObjecthkxAttribute(void* p, int flag)
{
    if (p)
        hkxAttribute_ctor_hkFinishLoadedObjectFlag(p, flag);
}
}   // namespace ns_finishLoadedObjecthkxAttribute

// @f4 0x141ab9bc0
namespace ns_cleanupLoadedObjecthkxAttribute {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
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

void cleanupLoadedObjecthkxAttribute(Object* apArg1)
{
    if (apArg1->m8 != 0)
    {
        HkRemoveReference(apArg1->m8);
    }
    apArg1->m8 = 0;
    hkStringPtr_dtor(apArg1);
}
}   // namespace ns_cleanupLoadedObjecthkxAttribute

// @f4 0x142aeae60
namespace ns_init_hkxAttributeClass {
extern unsigned char hkxAttributeEnums[];
extern unsigned char hkxAttributeClass_Members[];
extern unsigned char hkxAttributeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAttributeClass()
{
    hkClass_ctor(hkxAttributeClass, "hkxAttribute", 0, 16, 0, 0, hkxAttributeEnums, 1, hkxAttributeClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hkxAttributeClass
