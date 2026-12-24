// Functions of Havok/cloth/cloth/classes/reflections/hclGatherAllVerticesOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b0c630
namespace ns_init_hclGatherAllVerticesOperatorClass {
extern unsigned char hclGatherAllVerticesOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclGatherAllVerticesOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclGatherAllVerticesOperatorClass()
{
    hkClass_ctor(hclGatherAllVerticesOperatorClass, "hclGatherAllVerticesOperator", hclOperatorClass, 64, 0, 0, 0, 0, hclGatherAllVerticesOperatorClass_Members, 5, 0, 0, 0, 1);
}
}   // namespace ns_init_hclGatherAllVerticesOperatorClass

// @f4 0x142b0c6a0
namespace ns_init_hclGatherAllVerticesOperatorTypeInfo {
extern const char* hclGatherAllVerticesOperatorTypeInfo;
extern const char* hclGatherAllVerticesOperatorTypeInfo_m_scopedName;
extern void* hclGatherAllVerticesOperatorTypeInfo_m_finishLoadedObjectFunction;
extern void* hclGatherAllVerticesOperatorTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclGatherAllVerticesOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclGatherAllVerticesOperatorTypeInfo_m_size;
void* getVtablehclGatherAllVerticesOperator();
void finishLoadedObjecthclGatherAllVerticesOperator(void* apObject);
void cleanupLoadedObjecthclGatherAllVerticesOperator(void* apObject);

void init_hclGatherAllVerticesOperatorTypeInfo()
{
	void* pType = getVtablehclGatherAllVerticesOperator();
	hclGatherAllVerticesOperatorTypeInfo = "hclGatherAllVerticesOperator";
	hclGatherAllVerticesOperatorTypeInfo_m_scopedName = "!hclGatherAllVerticesOperator";
	hclGatherAllVerticesOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclGatherAllVerticesOperator;
	hclGatherAllVerticesOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclGatherAllVerticesOperator;
	hclGatherAllVerticesOperatorTypeInfo_m_vtable = pType;
	hclGatherAllVerticesOperatorTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hclGatherAllVerticesOperatorTypeInfo
