// Functions of Havok/cloth/cloth/classes/reflections/hclGatherSomeVerticesOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b0c700
namespace ns_init_hclGatherSomeVerticesOperatorClass {
extern unsigned char hclGatherSomeVerticesOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclGatherSomeVerticesOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclGatherSomeVerticesOperatorClass()
{
    hkClass_ctor(hclGatherSomeVerticesOperatorClass, "hclGatherSomeVerticesOperator", hclOperatorClass, 64, 0, 0, 0, 0, hclGatherSomeVerticesOperatorClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hclGatherSomeVerticesOperatorClass

// @f4 0x142b0c770
namespace ns_init_hclGatherSomeVerticesOperatorTypeInfo {
extern const char* hclGatherSomeVerticesOperatorTypeInfo;
extern const char* hclGatherSomeVerticesOperatorTypeInfo_m_scopedName;
extern void* hclGatherSomeVerticesOperatorTypeInfo_m_finishLoadedObjectFunction;
extern void* hclGatherSomeVerticesOperatorTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclGatherSomeVerticesOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclGatherSomeVerticesOperatorTypeInfo_m_size;
void* getVtablehclGatherSomeVerticesOperator();
void finishLoadedObjecthclGatherSomeVerticesOperator(void* apObject);
void cleanupLoadedObjecthclGatherSomeVerticesOperator(void* apObject);

void init_hclGatherSomeVerticesOperatorTypeInfo()
{
	void* pType = getVtablehclGatherSomeVerticesOperator();
	hclGatherSomeVerticesOperatorTypeInfo = "hclGatherSomeVerticesOperator";
	hclGatherSomeVerticesOperatorTypeInfo_m_scopedName = "!hclGatherSomeVerticesOperator";
	hclGatherSomeVerticesOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclGatherSomeVerticesOperator;
	hclGatherSomeVerticesOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclGatherSomeVerticesOperator;
	hclGatherSomeVerticesOperatorTypeInfo_m_vtable = pType;
	hclGatherSomeVerticesOperatorTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hclGatherSomeVerticesOperatorTypeInfo

// @f4 0x142b0c7d0
namespace ns_init_hclGatherSomeVerticesOperatorVertexPairClass {
struct hkClass;
struct hkClassInterface;
struct hkClassEnum;
struct hkClassMember;
struct hkClassDefaults;
struct hkCustomAttributes;

extern hkClass hclGatherSomeVerticesOperatorVertexPairClass;
extern const hkClassMember hclGatherSomeVerticesOperator_VertexPairClass_Members[];
hkClass* hkClass_ctor(hkClass* descriptor, const char* name, const hkClass* parent, int objectSize,
                       const hkClassInterface* interfaces, int interfaceCount,
                       const hkClassEnum* enums, int enumCount,
                       const hkClassMember* members, int memberCount,
                       const hkClassDefaults* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, int version);

void init_hclGatherSomeVerticesOperatorVertexPairClass()
{
    hkClass_ctor(&hclGatherSomeVerticesOperatorVertexPairClass, "hclGatherSomeVerticesOperatorVertexPair", 0, 4,
                  0, 0, 0, 0, hclGatherSomeVerticesOperator_VertexPairClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hclGatherSomeVerticesOperatorVertexPairClass
