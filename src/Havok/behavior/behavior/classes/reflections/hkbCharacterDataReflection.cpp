// Functions of Havok/behavior/behavior/classes/reflections/hkbCharacterDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418ba9d0
namespace ns_finishLoadedObjecthkbCharacterData {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCharacterData_ctor(void* apThis);

void finishLoadedObjecthkbCharacterData(void* apThis)
{
	if (apThis)
		hkbCharacterData_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthkbCharacterData

// @f4 0x1418ba9f0
namespace ns_cleanupLoadedObjecthkbCharacterData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCharacterData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCharacterData

// @f4 0x1418baa00
namespace ns_getVtablehkbCharacterData {
void hkbCharacterData_ctor(void* buffer, uint32_t flags);

void* getVtablehkbCharacterData()
{
    uint8_t buffer[0xF0];
    hkbCharacterData_ctor(buffer, 0);
    return *(void**)buffer;
}
}   // namespace ns_getVtablehkbCharacterData

// @f4 0x142ae25d0
namespace ns_init_hkbCharacterDataClass {
extern unsigned char hkbCharacterData_Default[];
extern unsigned char hkbCharacterDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbCharacterDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbCharacterDataClass()
{
    hkClass_ctor(hkbCharacterDataClass, "hkbCharacterData", hkReferencedObjectClass_2, 240, 0, 0, 0, 0, hkbCharacterDataClass_Members, 17, hkbCharacterData_Default, 0, 0, 10);
}
}   // namespace ns_init_hkbCharacterDataClass

// @f4 0x142ae2640
namespace ns_init_hkbCharacterDataTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbCharacterData();

extern unsigned char finishLoadedObjecthkbCharacterData[];
extern unsigned char cleanupLoadedObjecthkbCharacterData[];
extern const char* hkbCharacterDataTypeInfo;
extern const char* hkbCharacterDataTypeInfo_m_scopedName;
extern void* hkbCharacterDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbCharacterDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbCharacterDataTypeInfo_m_vtable;
extern uint64_t hkbCharacterDataTypeInfo_m_size;

void init_hkbCharacterDataTypeInfo()
{
    void* parent = getVtablehkbCharacterData();
    hkbCharacterDataTypeInfo_m_size = 0xf0;
    hkbCharacterDataTypeInfo = "hkbCharacterData";
    hkbCharacterDataTypeInfo_m_scopedName = "!hkbCharacterData";
    hkbCharacterDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCharacterData;
    hkbCharacterDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCharacterData;
    hkbCharacterDataTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbCharacterDataTypeInfo
