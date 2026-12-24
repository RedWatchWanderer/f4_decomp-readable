// Functions of Havok/behavior/behavior/classes/reflections/hkbSequenceReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae2dd0
namespace ns_init_hkbSequenceClass {
extern unsigned char hkbSequence_Members[];
extern unsigned char hkbSequence_Default[];
extern unsigned char hkbSequenceClass[];
extern unsigned char hkbModifierClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbSequenceClass()
{
    hkClass_ctor(hkbSequenceClass, "hkbSequence", hkbModifierClass_2, 256, 0, 0, 0, 0, hkbSequence_Members, 15, hkbSequence_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbSequenceClass

// @f4 0x142ae2e40
namespace ns_init_hkbSequenceTypeInfo {
extern const char* hkbSequenceTypeInfo;
extern const char* hkbSequenceTypeInfo_m_scopedName;
extern void* hkbSequenceTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbSequenceTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbSequenceTypeInfo_m_vtable;
extern unsigned __int64 hkbSequenceTypeInfo_m_size;
void* getVtablehkbSequence();
void finishLoadedObjecthkbSequence(void* apObject);
void cleanupLoadedObjecthkbSequence(void* apObject);

void init_hkbSequenceTypeInfo()
{
	void* pType = getVtablehkbSequence();
	hkbSequenceTypeInfo = "hkbSequence";
	hkbSequenceTypeInfo_m_scopedName = "!hkbSequence";
	hkbSequenceTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbSequence;
	hkbSequenceTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbSequence;
	hkbSequenceTypeInfo_m_vtable = pType;
	hkbSequenceTypeInfo_m_size = 0x100;
}
}   // namespace ns_init_hkbSequenceTypeInfo
