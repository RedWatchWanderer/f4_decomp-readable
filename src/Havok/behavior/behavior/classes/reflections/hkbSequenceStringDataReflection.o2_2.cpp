// Functions of Havok/behavior/behavior/classes/reflections/hkbSequenceStringDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae6710
namespace ns_init_hkbSequenceStringDataClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkbSequenceStringDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbSequenceStringDataClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbSequenceStringDataClass()
{
    hkClass_ctor(hkbSequenceStringDataClass, "hkbSequenceStringData", hkReferencedObjectClass_2, 48,
                  0, 0, 0, 0, hkbSequenceStringDataClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbSequenceStringDataClass

// @f4 0x142ae6780
namespace ns_init_hkbSequenceStringDataTypeInfo {
extern const char* hkbSequenceStringDataTypeInfo;
extern const char* hkbSequenceStringDataTypeInfo_m_scopedName;
extern void* hkbSequenceStringDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbSequenceStringDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbSequenceStringDataTypeInfo_m_vtable;
extern unsigned __int64 hkbSequenceStringDataTypeInfo_m_size;
void* getVtablehkbSequenceStringData();
void finishLoadedObjecthkbSequenceStringData(void* apObject);
void cleanupLoadedObjecthkbSequenceStringData(void* apObject);

void init_hkbSequenceStringDataTypeInfo()
{
	void* pType = getVtablehkbSequenceStringData();
	hkbSequenceStringDataTypeInfo = "hkbSequenceStringData";
	hkbSequenceStringDataTypeInfo_m_scopedName = "!hkbSequenceStringData";
	hkbSequenceStringDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbSequenceStringData;
	hkbSequenceStringDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbSequenceStringData;
	hkbSequenceStringDataTypeInfo_m_vtable = pType;
	hkbSequenceStringDataTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbSequenceStringDataTypeInfo
