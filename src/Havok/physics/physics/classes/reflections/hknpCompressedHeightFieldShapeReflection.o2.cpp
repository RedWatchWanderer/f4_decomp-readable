// Functions of Havok/physics/physics/classes/reflections/hknpCompressedHeightFieldShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x142b10040
namespace ns_init_hknpCompressedHeightFieldShapeClass {
extern unsigned char hknpCompressedHeightFieldShapeClass_Members[];
extern unsigned char hknpHeightFieldShapeClass[];
extern unsigned char hknpCompressedHeightFieldShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpCompressedHeightFieldShapeClass()
{
    hkClass_ctor(hknpCompressedHeightFieldShapeClass, "hknpCompressedHeightFieldShape", hknpHeightFieldShapeClass, 288, 0, 0, 0, 0, hknpCompressedHeightFieldShapeClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpCompressedHeightFieldShapeClass

// @f4 0x142b100b0
namespace ns_init_hknpCompressedHeightFieldShapeTypeInfo {
extern const void* hknpCompressedHeightFieldShapeTypeInfo;
extern const void* hknpCompressedHeightFieldShapeTypeInfo_m_scopedName;
extern void (*hknpCompressedHeightFieldShapeTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpCompressedHeightFieldShapeTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpCompressedHeightFieldShapeTypeInfo_m_vtable;
extern unsigned __int64 hknpCompressedHeightFieldShapeTypeInfo_m_size;
extern char string_2249[];
extern char string_2250[];
void* getVtablehknpCompressedHeightFieldShape();
void finishLoadedObjecthknpCompressedHeightFieldShape();
void cleanupLoadedObjecthknpCompressedHeightFieldShape();

void init_hknpCompressedHeightFieldShapeTypeInfo()
{
	void* pResult = getVtablehknpCompressedHeightFieldShape();
	hknpCompressedHeightFieldShapeTypeInfo = string_2249;
	hknpCompressedHeightFieldShapeTypeInfo_m_scopedName = string_2250;
	hknpCompressedHeightFieldShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpCompressedHeightFieldShape;
	hknpCompressedHeightFieldShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpCompressedHeightFieldShape;
	hknpCompressedHeightFieldShapeTypeInfo_m_vtable = pResult;
	hknpCompressedHeightFieldShapeTypeInfo_m_size = 0x120;
}
}   // namespace ns_init_hknpCompressedHeightFieldShapeTypeInfo
