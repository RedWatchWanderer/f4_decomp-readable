// Functions of Havok/physics/custom/classes/reflections/hknpBSMaterialReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e12540
namespace ns_hknpBSMaterialProperties_postFinish {
extern uint8_t hknpBSMaterial_vftable[];

void hknpBSMaterialProperties_postFinish(int64_t argument1)
{
  int value1;
  uint64_t *value2;
  int64_t value3;

  value1 = 0;
  if (0 < *(int *)(argument1 + 0x18)) {
    value3 = 0;
    do {
      value2 = (uint64_t *)(*(int64_t *)(argument1 + 0x10) + value3);
      if (value2 != (uint64_t *)0x0) {
        *value2 = reinterpret_cast<uint64_t>(hknpBSMaterial_vftable);
      }
      value1 = value1 + 1;
      value3 = value3 + 0x18;
    } while (value1 < *(int *)(argument1 + 0x18));
  }
  return;
}
}   // namespace ns_hknpBSMaterialProperties_postFinish

// @f4 0x141e12570
namespace ns_hknpBSMaterial_staticClass {
extern unsigned char hknpBSMaterialClass[];

void* hknpBSMaterial_staticClass()
{
    return hknpBSMaterialClass;
}
}   // namespace ns_hknpBSMaterial_staticClass

// @f4 0x141e12580
namespace ns_hknpBSMaterialProperties_staticClass {
extern unsigned char hknpBSMaterialPropertiesClass[];

void* hknpBSMaterialProperties_staticClass()
{
    return hknpBSMaterialPropertiesClass;
}
}   // namespace ns_hknpBSMaterialProperties_staticClass

// @f4 0x141e12590
namespace ns_finishLoadedObjecthknpBSMaterial {
extern uint8_t hknpBSMaterial_vftable;

void finishLoadedObjecthknpBSMaterial(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpBSMaterial_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpBSMaterial

// @f4 0x141e125b0
namespace ns_cleanupLoadedObjecthknpBSMaterial {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpBSMaterial(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpBSMaterial

// @f4 0x141e125c0
namespace ns_getVtablehknpBSMaterial {
extern unsigned char hknpBSMaterial_vftable[];

void* getVtablehknpBSMaterial()
{
    return hknpBSMaterial_vftable;
}
}   // namespace ns_getVtablehknpBSMaterial

// @f4 0x141e125d0
namespace ns_finishLoadedObjecthknpBSMaterialProperties {
extern uint8_t hknpBSMaterialProperties_vftable;

void finishLoadedObjecthknpBSMaterialProperties(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpBSMaterialProperties_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpBSMaterialProperties

// @f4 0x141e125f0
namespace ns_cleanupLoadedObjecthknpBSMaterialProperties {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpBSMaterialProperties(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpBSMaterialProperties

// @f4 0x141e12600
namespace ns_getVtablehknpBSMaterialProperties {
extern unsigned char hknpBSMaterialProperties_vftable[];

void* getVtablehknpBSMaterialProperties()
{
    return hknpBSMaterialProperties_vftable;
}
}   // namespace ns_getVtablehknpBSMaterialProperties

// @f4 0x141e12610
namespace ns_hkArray_hknpBSMaterial_hkContainerHeapAllocator_ctor {
struct Obj
{
    void* hkArray_hknpBSMaterial_hkContainerHeapAllocator_ctor();
};

void* Obj::hkArray_hknpBSMaterial_hkContainerHeapAllocator_ctor()
{
    return this;
}
}   // namespace ns_hkArray_hknpBSMaterial_hkContainerHeapAllocator_ctor

// @f4 0x141e12620
namespace ns_hkArrayBase_hknpBSMaterial_ctor {
struct Obj
{
    void* hkArrayBase_hknpBSMaterial_ctor();
};

void* Obj::hkArrayBase_hknpBSMaterial_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hknpBSMaterial_ctor

// @f4 0x141e12630
namespace ns_hknpBSMaterial_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpBSMaterial_vftable[];

Object* hknpBSMaterial_ctor(Object* apArg1)
{
    apArg1->m0 = hknpBSMaterial_vftable;
    return apArg1;
}
}   // namespace ns_hknpBSMaterial_ctor

// @f4 0x141e12640
namespace ns_hknpBSMaterialProperties_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpBSMaterialProperties_vftable[];

Object* hknpBSMaterialProperties_ctor(Object* apArg1)
{
    apArg1->m0 = hknpBSMaterialProperties_vftable;
    return apArg1;
}
}   // namespace ns_hknpBSMaterialProperties_ctor

// @f4 0x141e12650
namespace ns_hknpBSMaterial_operator_new {
// src: PC_PDB_2019 0x141e12650
class hknpBSMaterialProperties {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpBSMaterialProperties::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hknpBSMaterial_operator_new

// @f4 0x141e12660
namespace ns_hknpBSMaterialProperties_operator_new_u_int64_void {
void* hknpBSMaterialProperties_operator_new_u_int64_void(__int64, void* p)
{
    return p;
}
}   // namespace ns_hknpBSMaterialProperties_operator_new_u_int64_void
