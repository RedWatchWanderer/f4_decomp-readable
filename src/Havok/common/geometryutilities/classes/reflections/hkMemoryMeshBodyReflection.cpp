// Functions of Havok/common/geometryutilities/classes/reflections/hkMemoryMeshBodyReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141aab1e0
namespace ns_hkMemoryMeshBody_staticClass {
extern unsigned char hkMemoryMeshBodyClass[];

void* hkMemoryMeshBody_staticClass()
{
    return hkMemoryMeshBodyClass;
}
}   // namespace ns_hkMemoryMeshBody_staticClass

// @f4 0x141aab1f0
namespace ns_finishLoadedObjecthkMemoryMeshBody {
void hkMemoryMeshBody_ctor(void* object);

void finishLoadedObjecthkMemoryMeshBody(void* object)
{
    if (object != 0)
        hkMemoryMeshBody_ctor(object);
}
}   // namespace ns_finishLoadedObjecthkMemoryMeshBody

// @f4 0x141aab210
namespace ns_cleanupLoadedObjecthkMemoryMeshBody {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkMemoryMeshBody(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkMemoryMeshBody

// @f4 0x141aab220
namespace ns_getVtablehkMemoryMeshBody {
// src: REASONED 0x141aab220
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkMemoryMeshBody
{
public:
	hkMemoryMeshBody(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkMemoryMeshBody()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkMemoryMeshBody obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehkMemoryMeshBody

// @f4 0x142aea440
namespace ns_init_hkMemoryMeshBodyClass {
extern unsigned char hkMemoryMeshBody_Members[];
extern unsigned char hkMemoryMeshBodyClass[];
extern unsigned char hkMeshBodyClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMemoryMeshBodyClass()
{
    hkClass_ctor(hkMemoryMeshBodyClass, "hkMemoryMeshBody", hkMeshBodyClass, 128, 0, 0, 0, 0, hkMemoryMeshBody_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMemoryMeshBodyClass

// @f4 0x142aea4b0
namespace ns_init_hkMemoryMeshBodyTypeInfo {
extern const char* hkMemoryMeshBodyTypeInfo;
extern const char* hkMemoryMeshBodyTypeInfo_m_scopedName;
extern void* hkMemoryMeshBodyTypeInfo_m_finishLoadedObjectFunction;
extern void* hkMemoryMeshBodyTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkMemoryMeshBodyTypeInfo_m_vtable;
extern unsigned __int64 hkMemoryMeshBodyTypeInfo_m_size;
void* getVtablehkMemoryMeshBody();
void finishLoadedObjecthkMemoryMeshBody(void* apObject);
void cleanupLoadedObjecthkMemoryMeshBody(void* apObject);

void init_hkMemoryMeshBodyTypeInfo()
{
	void* pType = getVtablehkMemoryMeshBody();
	hkMemoryMeshBodyTypeInfo = "hkMemoryMeshBody";
	hkMemoryMeshBodyTypeInfo_m_scopedName = "!hkMemoryMeshBody";
	hkMemoryMeshBodyTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkMemoryMeshBody;
	hkMemoryMeshBodyTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkMemoryMeshBody;
	hkMemoryMeshBodyTypeInfo_m_vtable = pType;
	hkMemoryMeshBodyTypeInfo_m_size = 0x80;
}
}   // namespace ns_init_hkMemoryMeshBodyTypeInfo
