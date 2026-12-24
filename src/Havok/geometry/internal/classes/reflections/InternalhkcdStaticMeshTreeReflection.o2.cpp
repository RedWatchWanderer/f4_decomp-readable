// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdStaticMeshTreeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b04750
namespace ns_init_hkcdStaticMeshTreeBaseClass {
extern unsigned char hkcdStaticMeshTreeBaseEnums[];
extern unsigned char hkcdStaticMeshTreeBaseClass_Members[];
extern unsigned char hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class[];
extern unsigned char hkcdStaticMeshTreeBaseClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreeBaseClass()
{
    hkClass_ctor(hkcdStaticMeshTreeBaseClass, "hkcdStaticMeshTreeBase", hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class, 112, 0, 0, hkcdStaticMeshTreeBaseEnums, 1, hkcdStaticMeshTreeBaseClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticMeshTreeBaseClass

// @f4 0x142b047c0
namespace ns_init_hkcdStaticMeshTreeBasePrimitiveClass {
extern unsigned char hkcdStaticMeshTreeBasePrimitiveEnums[];
extern unsigned char hkcdStaticMeshTreeBase_PrimitiveClass_Members[];
extern unsigned char hkcdStaticMeshTreeBasePrimitiveClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreeBasePrimitiveClass()
{
    hkClass_ctor(hkcdStaticMeshTreeBasePrimitiveClass, "hkcdStaticMeshTreeBasePrimitive", 0, 4, 0, 0, hkcdStaticMeshTreeBasePrimitiveEnums, 1, hkcdStaticMeshTreeBase_PrimitiveClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticMeshTreeBasePrimitiveClass

// @f4 0x142b04830
namespace ns_init_hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass {
extern unsigned char hkcdStaticMeshTreeBase_PrimitiveDataRunBase_unsigned_short_Members[];
extern unsigned char hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass()
{
    hkClass_ctor(hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass, "hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshort", 0, 4, 0, 0, 0, 0, hkcdStaticMeshTreeBase_PrimitiveDataRunBase_unsigned_short_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass

// @f4 0x142b04890
namespace ns_init_hkcdStaticMeshTreeBaseSectionClass {
extern unsigned char hkcdStaticMeshTreeBaseSectionEnums[];
extern unsigned char hkcdStaticMeshTreeBase_SectionClass_Members[];
extern unsigned char hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class[];
extern unsigned char hkcdStaticMeshTreeBaseSectionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkcdStaticMeshTreeBaseSectionClass()
{
    hkClass_ctor(hkcdStaticMeshTreeBaseSectionClass, "hkcdStaticMeshTreeBaseSection", hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class, 96, 0, 0, hkcdStaticMeshTreeBaseSectionEnums, 1, hkcdStaticMeshTreeBase_SectionClass_Members, 12, 0, 0, 0, 3);
}
}   // namespace ns_init_hkcdStaticMeshTreeBaseSectionClass

// @f4 0x142b04900
namespace ns_init_hkcdStaticMeshTreeBaseSectionDataRunsClass {
extern unsigned char hkcdStaticMeshTreeBase_Section_DataRuns_Members[];
extern unsigned char hkcdStaticMeshTreeBaseSectionDataRunsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreeBaseSectionDataRunsClass()
{
    hkClass_ctor(hkcdStaticMeshTreeBaseSectionDataRunsClass, "hkcdStaticMeshTreeBaseSectionDataRuns", 0, 4, 0, 0, 0, 0, hkcdStaticMeshTreeBase_Section_DataRuns_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticMeshTreeBaseSectionDataRunsClass

// @f4 0x142b04960
namespace ns_init_hkcdStaticMeshTreeBaseSectionPrimitivesClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkcdStaticMeshTreeBaseSectionPrimitivesClass;
extern const hkClassMember hkcdStaticMeshTreeBase_Section_Primitives_Members;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkcdStaticMeshTreeBaseSectionPrimitivesClass()
{
    hkClass_ctor(&hkcdStaticMeshTreeBaseSectionPrimitivesClass, "hkcdStaticMeshTreeBaseSectionPrimitives", 0, 4,
        0, 0, 0, 0, &hkcdStaticMeshTreeBase_Section_Primitives_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticMeshTreeBaseSectionPrimitivesClass

// @f4 0x142b049c0
namespace ns_init_hkcdStaticMeshTreeBaseSectionSharedVerticesClass {
extern unsigned char hkcdStaticMeshTreeBase_Section_SharedVertices_Members[];
extern unsigned char hkcdStaticMeshTreeBaseSectionSharedVerticesClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreeBaseSectionSharedVerticesClass()
{
    hkClass_ctor(hkcdStaticMeshTreeBaseSectionSharedVerticesClass, "hkcdStaticMeshTreeBaseSectionSharedVertices", 0, 4, 0, 0, 0, 0, hkcdStaticMeshTreeBase_Section_SharedVertices_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticMeshTreeBaseSectionSharedVerticesClass

// @f4 0x142b04a20
namespace ns_init_hkcdStaticMeshTreeDefaultDataRunClass {
extern unsigned char hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass[];
extern unsigned char hkcdStaticMeshTreeDefaultDataRunClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreeDefaultDataRunClass()
{
    hkClass_ctor(hkcdStaticMeshTreeDefaultDataRunClass, "hkcdStaticMeshTreeDefaultDataRun", hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticMeshTreeDefaultDataRunClass
