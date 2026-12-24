// Functions of bshavok/bhkCharacterRigidBody in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141e1d3f0
namespace ns_hknpBSCharacterRigidBody_setWorld {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x80];
    unsigned char ma8; // +0xa8
};


void* hknpBSCharacterRigidBody_removeWorldSubscriptions(Object*, void*);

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

void hknpBSCharacterRigidBody_setWorld(Object* apArg1, void* apArg2)
{
    if ((void*)apArg1->m20 != (void*)apArg2)
    {
        if (apArg1->m20 != 0)
        {
            if (apArg1->ma8 != 0)
            {
                hknpBSCharacterRigidBody_removeWorldSubscriptions(apArg1, apArg2);
            }
            HkRemoveReference(apArg1->m20);
        }
        apArg1->m20 = apArg2;
        if (apArg2 != 0)
        {
            HkAddReference(apArg2);
        }
    }
}
}   // namespace ns_hknpBSCharacterRigidBody_setWorld
