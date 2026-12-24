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
namespace ns_hknpBSMaterialProperties_operator_new_hknpBSMaterialReflection {
void* hknpBSMaterialProperties_operator_new_hknpBSMaterialReflection(__int64, void* p)
{
    return p;
}
}   // namespace ns_hknpBSMaterialProperties_operator_new_hknpBSMaterialReflection

// @f4 0x142b139d0
namespace ns_init_hknpBSMaterialClass {
// Havok type-info registration tables filled in by this helper.
extern uint8_t hknpBSMaterialClass[];
extern uint8_t hkReferencedObjectClass_2[];
extern uint8_t hknpBSMaterialClass_Members[];

void hkClass_ctor(void* dst, const char* name, void* parent, uint32_t size,
                   uint64_t a5, uint32_t a6, uint64_t a7, uint32_t a8,
                   const void* info, uint32_t flags, uint64_t a11, uint64_t a12,
                   uint32_t a13, uint32_t a14);

// src: "hknpBSMaterial" string in the executable
void hknpBSMaterial_RegisterClass()
{
    hkClass_ctor(&hknpBSMaterialClass, "hknpBSMaterial", &hkReferencedObjectClass_2, 0x18,
                  0, 0, 0, 0, &hknpBSMaterialClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpBSMaterialClass

// @f4 0x142b13a40
namespace ns_init_hknpBSMaterialPropertiesClass {
extern unsigned char hknpBSMaterialProperties_Attributes[];
extern unsigned char hknpBSMaterialPropertiesClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpBSMaterialPropertiesClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, void*, int, int);

void init_hknpBSMaterialPropertiesClass()
{
    hkClass_ctor(hknpBSMaterialPropertiesClass, "hknpBSMaterialProperties", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hknpBSMaterialPropertiesClass_Members, 1, 0, hknpBSMaterialProperties_Attributes, 0, 0);
}
}   // namespace ns_init_hknpBSMaterialPropertiesClass

// @f4 0x142b13ab0
namespace ns_init_hknpBSMaterialPropertiesTypeInfo {
extern const char* hknpBSMaterialPropertiesTypeInfo;
extern const char* hknpBSMaterialPropertiesTypeInfo_m_scopedName;
extern void* hknpBSMaterialPropertiesTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpBSMaterialPropertiesTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpBSMaterialPropertiesTypeInfo_m_vtable;
extern unsigned __int64 hknpBSMaterialPropertiesTypeInfo_m_size;
void* getVtablehknpBSMaterialProperties();
void finishLoadedObjecthknpBSMaterialProperties(void* apObject);
void cleanupLoadedObjecthknpBSMaterialProperties(void* apObject);

void init_hknpBSMaterialPropertiesTypeInfo()
{
	void* pType = getVtablehknpBSMaterialProperties();
	hknpBSMaterialPropertiesTypeInfo = "hknpBSMaterialProperties";
	hknpBSMaterialPropertiesTypeInfo_m_scopedName = "!hknpBSMaterialProperties";
	hknpBSMaterialPropertiesTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpBSMaterialProperties;
	hknpBSMaterialPropertiesTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpBSMaterialProperties;
	hknpBSMaterialPropertiesTypeInfo_m_vtable = pType;
	hknpBSMaterialPropertiesTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hknpBSMaterialPropertiesTypeInfo

// @f4 0x142b13b10
namespace ns_init_hknpBSMaterialTypeInfo {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hknpBSMaterialTypeInfo;

void finishLoadedObjecthknpBSMaterial(void* object, int finishing);
void cleanupLoadedObjecthknpBSMaterial(void* object);
const void* getVtablehknpBSMaterial();

void init_hknpBSMaterialTypeInfo()
{
    const void* vtable = getVtablehknpBSMaterial();
    hknpBSMaterialTypeInfo.name = "hknpBSMaterial";
    hknpBSMaterialTypeInfo.scopedName = "!hknpBSMaterial";
    hknpBSMaterialTypeInfo.finishLoadedObject = finishLoadedObjecthknpBSMaterial;
    hknpBSMaterialTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthknpBSMaterial;
    hknpBSMaterialTypeInfo.vtable = vtable;
    hknpBSMaterialTypeInfo.objectSize = 0x18;
}
}   // namespace ns_init_hknpBSMaterialTypeInfo
