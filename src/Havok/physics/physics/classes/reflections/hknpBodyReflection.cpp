// Functions of Havok/physics/physics/classes/reflections/hknpBodyReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a590
namespace ns_hknpBody_staticClass {
extern unsigned char hknpBodyClass[];

void* hknpBody_staticClass()
{
    return hknpBodyClass;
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

// @f4 0x142ae8370
namespace ns_init_hknpBody_Members {
extern uint64_t hknpBodySpuFlagsEnumEnum;
extern uint64_t hknpBody_Members_16_m_enum;

void init_hknpBody_Members()
{
    hknpBody_Members_16_m_enum = hknpBodySpuFlagsEnumEnum;
}
}   // namespace ns_init_hknpBody_Members

// @f4 0x142ae8380
namespace ns_init_hknpBodyCinfoClass {
extern unsigned char hknpBodyCinfo_Default[];
extern unsigned char hknpBodyCinfoClass_Members[];
extern unsigned char hknpBodyCinfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hknpBodyCinfoClass()
{
    hkClass_ctor(hknpBodyCinfoClass, "hknpBodyCinfo", 0, 96, 0, 0, 0, 0, hknpBodyCinfoClass_Members, 14, hknpBodyCinfo_Default, 0, 0, 2);
}
}   // namespace ns_init_hknpBodyCinfoClass

// @f4 0x142ae83f0
namespace ns_init_hknpBodyCinfoClass_Members {
extern uint64_t hknpBodySpuFlagsEnumEnum;
extern uint64_t hknpBodyCinfoClass_Members_12_m_enum;

void init_hknpBodyCinfoClass_Members()
{
    hknpBodyCinfoClass_Members_12_m_enum = hknpBodySpuFlagsEnumEnum;
}
}   // namespace ns_init_hknpBodyCinfoClass_Members

// @f4 0x142ae8400
namespace ns_init_hknpBodyClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

void hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

extern hkClass hknpBodyClass;             // hknpBodyClass
extern const hkClassEnum hknpBodyEnums[]; // hknpBody enums
extern hkClassMember hknpBody_Members[];     // hknpBody members
extern const char hknpBody_Default[];        // hknpBody defaults

// src: STRING "hknpBody" (static construction of its reflection class)
void InitHknpBodyClass()
{
    hkClass_ctor(&hknpBodyClass, "hknpBody", 0, 0x90, 0, 0, hknpBodyEnums, 2, hknpBody_Members, 0x14, hknpBody_Default, 0,
                  0, 1);
}
}   // namespace ns_init_hknpBodyClass
