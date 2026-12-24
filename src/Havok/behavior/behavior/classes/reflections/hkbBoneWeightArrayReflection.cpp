// Functions of Havok/behavior/behavior/classes/reflections/hkbBoneWeightArrayReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a89f80
namespace ns_finishLoadedObjecthkbBoneWeightArray {
// Same code as 0x141de4830 (matched). Original name unknown.

extern uint8_t hkbBoneWeightArray_vftable[];

void finishLoadedObjecthkbBoneWeightArray(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    *(uint32_t *)((int64_t)argument1 + 0x24) = 0x80000000;
    argument1[3] = 0;
    *(uint32_t *)(argument1 + 4) = 0;
    *argument1 = reinterpret_cast<uint64_t>(hkbBoneWeightArray_vftable);
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkbBoneWeightArray

// @f4 0x141a89fb0
namespace ns_cleanupLoadedObjecthkbBoneWeightArray {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBoneWeightArray(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBoneWeightArray

// @f4 0x141a89fc0
namespace ns_getVtablehkbBoneWeightArray {
extern unsigned char hkbBoneWeightArray_vftable[];

void* getVtablehkbBoneWeightArray()
{
    return hkbBoneWeightArray_vftable;
}
}   // namespace ns_getVtablehkbBoneWeightArray

// @f4 0x141a89fd0
namespace ns_hkbBoneWeightArray_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
};

extern unsigned char hkbBoneWeightArray_vftable[];

Object* hkbBoneWeightArray_ctor(Object* apArg1)
{
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m0 = hkbBoneWeightArray_vftable;
    return apArg1;
}
}   // namespace ns_hkbBoneWeightArray_ctor_hkFinishLoadedObjectFlag

// @f4 0x141a89ff0
namespace ns_hkbBoneWeightArray_operator_new_hkbBoneWeightArrayReflection {
// src: PC_PDB_2019 0x141a89ff0  static void* hkbBoneWeightArray::operator new(unsigned __int64, void* p)
void* hkbBoneWeightArray_operator_new_hkbBoneWeightArrayReflection(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbBoneWeightArray_operator_new_hkbBoneWeightArrayReflection

// @f4 0x142ae92a0
namespace ns_init_hkbBoneWeightArrayClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbBoneWeightArrayClass;
extern const hkClass hkbBindableClass;
extern hkClassMember const hkbBoneWeightArrayClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbBoneWeightArray"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbBoneWeightArray()
{
    hkClass_ctor(&hkbBoneWeightArrayClass, "hkbBoneWeightArray", &hkbBindableClass, 0x40, 0, 0,
                  0, 0, hkbBoneWeightArrayClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbBoneWeightArrayClass

// @f4 0x142ae9310
namespace ns_init_hkbBoneWeightArrayTypeInfo {
extern const char* hkbBoneWeightArrayTypeInfo;
extern const char* hkbBoneWeightArrayTypeInfo_m_scopedName;
extern void* hkbBoneWeightArrayTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbBoneWeightArrayTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbBoneWeightArrayTypeInfo_m_vtable;
extern unsigned __int64 hkbBoneWeightArrayTypeInfo_m_size;
void* getVtablehkbBoneWeightArray();
void finishLoadedObjecthkbBoneWeightArray(void* apObject);
void cleanupLoadedObjecthkbBoneWeightArray(void* apObject);

void init_hkbBoneWeightArrayTypeInfo()
{
	void* pType = getVtablehkbBoneWeightArray();
	hkbBoneWeightArrayTypeInfo = "hkbBoneWeightArray";
	hkbBoneWeightArrayTypeInfo_m_scopedName = "!hkbBoneWeightArray";
	hkbBoneWeightArrayTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBoneWeightArray;
	hkbBoneWeightArrayTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBoneWeightArray;
	hkbBoneWeightArrayTypeInfo_m_vtable = pType;
	hkbBoneWeightArrayTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hkbBoneWeightArrayTypeInfo
