// Functions of Havok/common/scenedata/classes/reflections/hkxMaterialReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae9d20
namespace ns_init_hkxMaterial_Members {
extern uint64_t hkxMaterialUVMappingAlgorithmEnum;
extern uint64_t hkxMaterial_Members_11_m_enum;
extern uint64_t hkxMaterialTransparencyEnum;
extern uint64_t hkxMaterial_Members_14_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkxMaterial_Members() {
    hkxMaterial_Members_11_m_enum = hkxMaterialUVMappingAlgorithmEnum;
    hkxMaterial_Members_14_m_enum = hkxMaterialTransparencyEnum;
}
}   // namespace ns_init_hkxMaterial_Members

// @f4 0x142ae9d40
namespace ns_init_hkxMaterialClass {
extern unsigned char hkxMaterialEnums[];
extern unsigned char hkxMaterial_Default[];
extern unsigned char hkxMaterial_Members[];
extern unsigned char hkxAttributeHolderClass[];
extern unsigned char hkxMaterialClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkxMaterialClass()
{
    hkClass_ctor(hkxMaterialClass, "hkxMaterial", hkxAttributeHolderClass, 224, 0, 0, hkxMaterialEnums, 4, hkxMaterial_Members, 17, hkxMaterial_Default, 0, 0, 5);
}
}   // namespace ns_init_hkxMaterialClass

// @f4 0x142ae9dc0
namespace ns_init_hkxMaterialPropertyClass {
extern const char hkxMaterial_PropertyClass_Members[];
extern unsigned char hkxMaterialPropertyClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hkxMaterialPropertyClass()
{
    hkClass_ctor(hkxMaterialPropertyClass, "hkxMaterialProperty", 0, 8, 0, 0, 0, 0, hkxMaterial_PropertyClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkxMaterialPropertyClass

// @f4 0x142ae9e20
namespace ns_init_hkxMaterialTextureStageClass {
struct hkClass
{
    uint8_t classData[0x50];
};
struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

extern hkClass hkxMaterialTextureStageClass;
extern hkClassMember hkxMaterial_TextureStageClass_Members;
extern const uint8_t hkxMaterialTextureStage_Default[];

void hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int objectSize, const hkClass** interfaces,
                   int interfaceCount, const hkClassEnum* enums, int enumCount, const hkClassMember* members,
                   int memberCount, const void* defaults, const hkCustomAttributes* attributes, uint32_t flags,
                   uint32_t version);

// Static initializer: builds the reflection class of hkxMaterialTextureStage.
void init_hkxMaterialTextureStageClass()
{
    hkClass_ctor(&hkxMaterialTextureStageClass, "hkxMaterialTextureStage", 0, 0x10, 0, 0, 0, 0, &hkxMaterial_TextureStageClass_Members, 3, hkxMaterialTextureStage_Default, 0, 0,
                  1);
}
}   // namespace ns_init_hkxMaterialTextureStageClass

// @f4 0x142ae9e90
namespace ns_init_hkxMaterialTypeInfo {
extern const void* hkxMaterialTypeInfo;
extern const void* hkxMaterialTypeInfo_m_scopedName;
extern void (*hkxMaterialTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkxMaterialTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkxMaterialTypeInfo_m_vtable;
extern unsigned __int64 hkxMaterialTypeInfo_m_size;
extern char string_1611[];
extern char string_1881[];
void* getVtablehkxMaterial();
void finishLoadedObjecthkxMaterial();
void cleanupLoadedObjecthkxMaterial();

void init_hkxMaterialTypeInfo()
{
	void* pResult = getVtablehkxMaterial();
	hkxMaterialTypeInfo = string_1611;
	hkxMaterialTypeInfo_m_scopedName = string_1881;
	hkxMaterialTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxMaterial;
	hkxMaterialTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxMaterial;
	hkxMaterialTypeInfo_m_vtable = pResult;
	hkxMaterialTypeInfo_m_size = 0xe0;
}
}   // namespace ns_init_hkxMaterialTypeInfo

// @f4 0x142ae9ef0
namespace ns_init_hkxMaterial_TextureStageClass_Members {
extern uint64_t hkxMaterialTextureTypeEnum;
extern uint64_t hkxMaterial_TextureStageClass_Members_1_m_enum;

void init_hkxMaterial_TextureStageClass_Members()
{
    hkxMaterial_TextureStageClass_Members_1_m_enum = hkxMaterialTextureTypeEnum;
}
}   // namespace ns_init_hkxMaterial_TextureStageClass_Members
