// Functions of Havok/behavior/utilities/classes/reflections/hkbBehaviorClientReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142b03d40
namespace ns_init_hkbClientCharacterStateClass {
extern unsigned char hkbClientCharacterStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbClientCharacterStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbClientCharacterStateClass()
{
    hkClass_ctor(hkbClientCharacterStateClass, "hkbClientCharacterState", hkReferencedObjectClass_2, 288, 0, 0, 0, 0, hkbClientCharacterStateClass_Members, 21, 0, 0, 0, 2);
}
}   // namespace ns_init_hkbClientCharacterStateClass

// @f4 0x142b03db0
namespace ns_init_hkbClientCharacterStateTypeInfo {
extern const char* hkbClientCharacterStateTypeInfo;
extern const char* hkbClientCharacterStateTypeInfo_m_scopedName;
extern void* hkbClientCharacterStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbClientCharacterStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbClientCharacterStateTypeInfo_m_vtable;
extern unsigned __int64 hkbClientCharacterStateTypeInfo_m_size;
void* getVtablehkbClientCharacterState_hkbBehaviorClientReflection();
void finishLoadedObjecthkbClientCharacterState(void* apObject);
void cleanupLoadedObjecthkbClientCharacterState(void* apObject);

void init_hkbClientCharacterStateTypeInfo()
{
	void* pType = getVtablehkbClientCharacterState_hkbBehaviorClientReflection();
	hkbClientCharacterStateTypeInfo = "hkbClientCharacterState";
	hkbClientCharacterStateTypeInfo_m_scopedName = "!hkbClientCharacterState";
	hkbClientCharacterStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbClientCharacterState;
	hkbClientCharacterStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbClientCharacterState;
	hkbClientCharacterStateTypeInfo_m_vtable = pType;
	hkbClientCharacterStateTypeInfo_m_size = 0x120;
}
}   // namespace ns_init_hkbClientCharacterStateTypeInfo
