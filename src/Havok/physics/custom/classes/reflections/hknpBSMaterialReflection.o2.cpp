// Functions of Havok/physics/custom/classes/reflections/hknpBSMaterialReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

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
