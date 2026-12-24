// Functions of Havok/geometry/collide/classes/reflections/hkcdPlanarCsgOperandReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b013b0
namespace ns_init_hkcdPlanarCsgOperandClass {
extern unsigned char hkcdPlanarCsgOperand_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkcdPlanarCsgOperandClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarCsgOperandClass()
{
    hkClass_ctor(hkcdPlanarCsgOperandClass, "hkcdPlanarCsgOperand", hkReferencedObjectClass_2, 64, 0, 0, 0, 0, hkcdPlanarCsgOperand_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdPlanarCsgOperandClass

// @f4 0x142b01420
namespace ns_init_hkcdPlanarCsgOperandGeomSourceClass {
extern unsigned char hkcdPlanarCsgOperand_GeomSourceClass_Members[];
extern unsigned char hkcdPlanarCsgOperandGeomSourceClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarCsgOperandGeomSourceClass()
{
    hkClass_ctor(hkcdPlanarCsgOperandGeomSourceClass, "hkcdPlanarCsgOperandGeomSource", 0, 24, 0, 0, 0, 0, hkcdPlanarCsgOperand_GeomSourceClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdPlanarCsgOperandGeomSourceClass

// @f4 0x142b01480
namespace ns_init_hkcdPlanarCsgOperandTypeInfo {
extern const char* hkcdPlanarCsgOperandTypeInfo;
extern const char* hkcdPlanarCsgOperandTypeInfo_m_scopedName;
extern void* hkcdPlanarCsgOperandTypeInfo_m_finishLoadedObjectFunction;
extern void* hkcdPlanarCsgOperandTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkcdPlanarCsgOperandTypeInfo_m_vtable;
extern unsigned __int64 hkcdPlanarCsgOperandTypeInfo_m_size;
void* getVtablehkcdPlanarCsgOperand();
void finishLoadedObjecthkcdPlanarCsgOperand(void* apObject);
void cleanupLoadedObjecthkcdPlanarCsgOperand(void* apObject);

void init_hkcdPlanarCsgOperandTypeInfo()
{
	void* pType = getVtablehkcdPlanarCsgOperand();
	hkcdPlanarCsgOperandTypeInfo = "hkcdPlanarCsgOperand";
	hkcdPlanarCsgOperandTypeInfo_m_scopedName = "!hkcdPlanarCsgOperand";
	hkcdPlanarCsgOperandTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkcdPlanarCsgOperand;
	hkcdPlanarCsgOperandTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdPlanarCsgOperand;
	hkcdPlanarCsgOperandTypeInfo_m_vtable = pType;
	hkcdPlanarCsgOperandTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hkcdPlanarCsgOperandTypeInfo
