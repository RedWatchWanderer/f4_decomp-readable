// Functions of Havok/cloth/cloth/classes/reflections/hclVolumeConstraintMxReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x142b10110
namespace ns_init_hclVolumeConstraintMxApplyBatchDataClass {
struct HkClass;
struct HkClassInterface;
struct HkClassEnum;
struct HkClassMember;
struct HkCustomAttributes;

extern HkClass hclVolumeConstraintMxApplyBatchDataClass;
extern const HkClassMember hclVolumeConstraintMx_ApplyBatchDataClass_Members[];

HkClass* hkClass_ctor(HkClass* descriptor, const char* name, const HkClass* parent,
                      int32_t objectSize, const HkClassInterface* interfaces, int32_t interfaceCount,
                      const HkClassEnum* enums, int32_t enumCount,
                      const HkClassMember* members, int32_t memberCount,
                      const void* defaults, const HkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hclVolumeConstraintMxApplyBatchDataClass()
{
    hkClass_ctor(&hclVolumeConstraintMxApplyBatchDataClass, "hclVolumeConstraintMxApplyBatchData", 0, 0x160,
                  0, 0, 0, 0, hclVolumeConstraintMx_ApplyBatchDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclVolumeConstraintMxApplyBatchDataClass

// @f4 0x142b10170
namespace ns_init_hclVolumeConstraintMxApplySingleDataClass {
extern unsigned char hclVolumeConstraintMx_ApplySingleDataClass_Members[];
extern unsigned char hclVolumeConstraintMxApplySingleDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclVolumeConstraintMxApplySingleDataClass()
{
    hkClass_ctor(hclVolumeConstraintMxApplySingleDataClass, "hclVolumeConstraintMxApplySingleData", 0, 32, 0, 0, 0, 0, hclVolumeConstraintMx_ApplySingleDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclVolumeConstraintMxApplySingleDataClass

// @f4 0x142b101d0
namespace ns_init_hclVolumeConstraintMxClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hclVolumeConstraintMxClass;
extern const hkClass hclConstraintSetClass;
extern const hkClassMember hclVolumeConstraintMxClass_Members;

hkClass* hkClass_ctor(hkClass* destination, const char* name, const hkClass* parent, int objectSize,
                     const hkClass* const* interfaces, int interfaceCount, const hkClassEnum* enums,
                     int enumCount, const hkClassMember* members, int memberCount, const void* defaults,
                     const hkCustomAttributes* attributes, unsigned int flags, int version);

// src: string "hclVolumeConstraintMx" in the reflection descriptor.
void InitializeHclVolumeConstraintMxClass()
{
    hkClass_ctor(&hclVolumeConstraintMxClass, "hclVolumeConstraintMx", &hclConstraintSetClass, 0x60,
                 nullptr, 0, nullptr, 0, &hclVolumeConstraintMxClass_Members, 4, nullptr, nullptr, 0, 0);
}
}   // namespace ns_init_hclVolumeConstraintMxClass

// @f4 0x142b10240
namespace ns_init_hclVolumeConstraintMxFrameBatchDataClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hclVolumeConstraintMx_FrameBatchDataClass_Members[];
extern unsigned char hclVolumeConstraintMxFrameBatchDataClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hclVolumeConstraintMxFrameBatchDataClass()
{
    hkClass_ctor(hclVolumeConstraintMxFrameBatchDataClass, "hclVolumeConstraintMxFrameBatchData", 0, 352,
                  0, 0, 0, 0, hclVolumeConstraintMx_FrameBatchDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclVolumeConstraintMxFrameBatchDataClass

// @f4 0x142b102a0
namespace ns_init_hclVolumeConstraintMxFrameSingleDataClass {
extern unsigned char hclVolumeConstraintMx_FrameSingleDataClass_Members[];
extern unsigned char hclVolumeConstraintMxFrameSingleDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclVolumeConstraintMxFrameSingleDataClass()
{
    hkClass_ctor(hclVolumeConstraintMxFrameSingleDataClass, "hclVolumeConstraintMxFrameSingleData", 0, 32, 0, 0, 0, 0, hclVolumeConstraintMx_FrameSingleDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclVolumeConstraintMxFrameSingleDataClass

// @f4 0x142b10300
namespace ns_init_hclVolumeConstraintMxTypeInfo {
extern const char* hclVolumeConstraintMxTypeInfo;
extern const char* hclVolumeConstraintMxTypeInfo_m_scopedName;
extern void* hclVolumeConstraintMxTypeInfo_m_finishLoadedObjectFunction;
extern void* hclVolumeConstraintMxTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclVolumeConstraintMxTypeInfo_m_vtable;
extern unsigned __int64 hclVolumeConstraintMxTypeInfo_m_size;
void* getVtablehclVolumeConstraintMx();
void finishLoadedObjecthclVolumeConstraintMx(void* apObject);
void cleanupLoadedObjecthclVolumeConstraintMx(void* apObject);

void init_hclVolumeConstraintMxTypeInfo()
{
	void* pType = getVtablehclVolumeConstraintMx();
	hclVolumeConstraintMxTypeInfo = "hclVolumeConstraintMx";
	hclVolumeConstraintMxTypeInfo_m_scopedName = "!hclVolumeConstraintMx";
	hclVolumeConstraintMxTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclVolumeConstraintMx;
	hclVolumeConstraintMxTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclVolumeConstraintMx;
	hclVolumeConstraintMxTypeInfo_m_vtable = pType;
	hclVolumeConstraintMxTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hclVolumeConstraintMxTypeInfo
