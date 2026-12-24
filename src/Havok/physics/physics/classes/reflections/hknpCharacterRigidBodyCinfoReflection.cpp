// Functions of Havok/physics/physics/classes/reflections/hknpCharacterRigidBodyCinfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x1419c81f0
namespace ns_hknpCharacterRigidBodyCinfo_staticClass {
extern unsigned char hknpCharacterRigidBodyCinfoClass[];

void* hknpCharacterRigidBodyCinfo_staticClass()
{
    return hknpCharacterRigidBodyCinfoClass;
}
}   // namespace ns_hknpCharacterRigidBodyCinfo_staticClass

// @f4 0x1419c8200
namespace ns_finishLoadedObjecthknpCharacterRigidBodyCinfo {
extern uint8_t hknpCharacterRigidBodyCinfo_vftable;

void finishLoadedObjecthknpCharacterRigidBodyCinfo(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpCharacterRigidBodyCinfo_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpCharacterRigidBodyCinfo

// @f4 0x1419c8220
namespace ns_cleanupLoadedObjecthknpCharacterRigidBodyCinfo {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpCharacterRigidBodyCinfo(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpCharacterRigidBodyCinfo

// @f4 0x1419c8230
namespace ns_getVtablehknpCharacterRigidBodyCinfo {
extern unsigned char hknpCharacterRigidBodyCinfo_vftable[];

void* getVtablehknpCharacterRigidBodyCinfo()
{
    return hknpCharacterRigidBodyCinfo_vftable;
}
}   // namespace ns_getVtablehknpCharacterRigidBodyCinfo

// @f4 0x1419c8240
namespace ns_hkEnum_hknpWorld_AdditionMode_unsigned_char_ctor {
// src: PC_PDB_2019 0x1419c8240
struct hkEnum_hknpWorld_AdditionMode_unsigned_char_ctor
{
    hkEnum_hknpWorld_AdditionMode_unsigned_char_ctor();
};

hkEnum_hknpWorld_AdditionMode_unsigned_char_ctor::hkEnum_hknpWorld_AdditionMode_unsigned_char_ctor()
{
}
}   // namespace ns_hkEnum_hknpWorld_AdditionMode_unsigned_char_ctor

// @f4 0x1419c8250
namespace ns_hknpCharacterRigidBodyCinfo_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpCharacterRigidBodyCinfo_vftable[];

Object* hknpCharacterRigidBodyCinfo_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hknpCharacterRigidBodyCinfo_vftable;
    return apArg1;
}
}   // namespace ns_hknpCharacterRigidBodyCinfo_ctor_hkFinishLoadedObjectFlag

// @f4 0x1419c8260
namespace ns_hknpCharacterRigidBodyCinfo_operator_new {
// src: PC_PDB_2019 0x1419c8260  static void* hknpCharacterRigidBodyCinfo::operator new(unsigned __int64, void* p)
void* hknpCharacterRigidBodyCinfo_operator_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hknpCharacterRigidBodyCinfo_operator_new

// @f4 0x142ae5e70
namespace ns_init_hknpCharacterRigidBodyCinfoClass {
extern unsigned char hknpCharacterRigidBodyCinfoClass_Members[];
extern unsigned char hknpCharacterRigidBodyCinfo_Default[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpCharacterRigidBodyCinfoClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hknpCharacterRigidBodyCinfoClass()
{
    hkClass_ctor(hknpCharacterRigidBodyCinfoClass, "hknpCharacterRigidBodyCinfo", hkReferencedObjectClass_2, 160, 0, 0, 0, 0, hknpCharacterRigidBodyCinfoClass_Members, 18, hknpCharacterRigidBodyCinfo_Default, 0, 0, 2);
}
}   // namespace ns_init_hknpCharacterRigidBodyCinfoClass

// @f4 0x142ae5ee0
namespace ns_init_hknpCharacterRigidBodyCinfoTypeInfo {
extern const char* hknpCharacterRigidBodyCinfoTypeInfo;
extern const char* hknpCharacterRigidBodyCinfoTypeInfo_m_scopedName;
extern void* hknpCharacterRigidBodyCinfoTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpCharacterRigidBodyCinfoTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpCharacterRigidBodyCinfoTypeInfo_m_vtable;
extern unsigned __int64 hknpCharacterRigidBodyCinfoTypeInfo_m_size;
void* getVtablehknpCharacterRigidBodyCinfo();
void finishLoadedObjecthknpCharacterRigidBodyCinfo(void* apObject);
void cleanupLoadedObjecthknpCharacterRigidBodyCinfo(void* apObject);

void init_hknpCharacterRigidBodyCinfoTypeInfo()
{
	void* pType = getVtablehknpCharacterRigidBodyCinfo();
	hknpCharacterRigidBodyCinfoTypeInfo = "hknpCharacterRigidBodyCinfo";
	hknpCharacterRigidBodyCinfoTypeInfo_m_scopedName = "!hknpCharacterRigidBodyCinfo";
	hknpCharacterRigidBodyCinfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpCharacterRigidBodyCinfo;
	hknpCharacterRigidBodyCinfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpCharacterRigidBodyCinfo;
	hknpCharacterRigidBodyCinfoTypeInfo_m_vtable = pType;
	hknpCharacterRigidBodyCinfoTypeInfo_m_size = 0xa0;
}
}   // namespace ns_init_hknpCharacterRigidBodyCinfoTypeInfo
