// Functions of Havok/common/base/classes/reflections/BaseObjecthkReferencedObjectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1417b9d30
namespace ns_hkReferencedObject_staticClass {
extern unsigned char hkReferencedObjectClass_2[];

void* hkReferencedObject_staticClass()
{
    return hkReferencedObjectClass_2;
}
}   // namespace ns_hkReferencedObject_staticClass

// @f4 0x1417b9d40
namespace ns_finishLoadedObjecthkReferencedObject {
extern uint8_t hkReferencedObject_vftable;

void finishLoadedObjecthkReferencedObject(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkReferencedObject_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkReferencedObject

// @f4 0x1417b9d60
namespace ns_cleanupLoadedObjecthkReferencedObject {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkReferencedObject(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkReferencedObject

// @f4 0x1417b9d70
namespace ns_getVtablehkReferencedObject {
extern unsigned char hkReferencedObject_vftable[];

void* getVtablehkReferencedObject()
{
    return hkReferencedObject_vftable;
}
}   // namespace ns_getVtablehkReferencedObject

// @f4 0x1417b9d80
namespace ns_hkReferencedObject_operator_new_BaseObjecthkReferencedObjectReflection {
// src: PC_PDB_2019 0x1417b9d80  static void* hkReferencedObject::operator new(unsigned __int64, void* p)
void* hkReferencedObject_operator_new_BaseObjecthkReferencedObjectReflection(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkReferencedObject_operator_new_BaseObjecthkReferencedObjectReflection

// @f4 0x142ae1ae0
namespace ns_init_hkReferencedObjectClass {
extern unsigned char hkReferencedObject_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkBaseObjectClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkReferencedObjectClass()
{
    hkClass_ctor(hkReferencedObjectClass_2, "hkReferencedObject", hkBaseObjectClass_2, 16, 0, 0, 0, 0, hkReferencedObject_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkReferencedObjectClass

// @f4 0x142ae1b50
namespace ns_init_hkReferencedObjectTypeInfo {
extern const char* hkReferencedObjectTypeInfo;
extern const char* hkReferencedObjectTypeInfo_m_scopedName;
extern void* hkReferencedObjectTypeInfo_m_finishLoadedObjectFunction;
extern void* hkReferencedObjectTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkReferencedObjectTypeInfo_m_vtable;
extern unsigned __int64 hkReferencedObjectTypeInfo_m_size;
void* getVtablehkReferencedObject();
void finishLoadedObjecthkReferencedObject(void* apObject);
void cleanupLoadedObjecthkReferencedObject(void* apObject);

void init_hkReferencedObjectTypeInfo()
{
	void* pType = getVtablehkReferencedObject();
	hkReferencedObjectTypeInfo = "hkReferencedObject";
	hkReferencedObjectTypeInfo_m_scopedName = "!hkReferencedObject";
	hkReferencedObjectTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkReferencedObject;
	hkReferencedObjectTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkReferencedObject;
	hkReferencedObjectTypeInfo_m_vtable = pType;
	hkReferencedObjectTypeInfo_m_size = 0x10;
}
}   // namespace ns_init_hkReferencedObjectTypeInfo
