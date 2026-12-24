// Functions of Havok/behavior/behavior/variables/hkbVariableValueSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <cstdint>

// @f4 0x1418dea30
namespace ns_hkbVariableValueSet_setObject {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x18];
    void* m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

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

void hkbVariableValueSet_setObject(Object* apArg1, int apArg2, void* apArg3)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m30 + (__int64)((int*)apArg1->m10)[(__int64)apArg2] * 8);
    if ((void*)((void**)apArg1->m30)[(__int64)((int*)apArg1->m10)[(__int64)apArg2]] != (void*)apArg3 && (void*)sub->m0 != (void*)apArg3)
    {
        if (apArg3 != 0)
        {
            HkAddReference(apArg3);
        }
        if (sub->m0 != 0)
        {
            HkRemoveReference(sub->m0);
        }
        sub->m0 = apArg3;
    }
}
}   // namespace ns_hkbVariableValueSet_setObject

// @f4 0x1418def00
namespace ns_hkMemoryAllocator_bufAlloc_hkbVariableValue {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc_hkbVariableValue(Object* object, int& value)
{
    int scaled = value * 4;
    void* result = object->unknown018(&scaled);
    value = scaled / 4;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkbVariableValue
