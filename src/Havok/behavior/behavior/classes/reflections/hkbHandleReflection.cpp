// Functions of Havok/behavior/behavior/classes/reflections/hkbHandleReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de47c0
namespace ns_finishLoadedObjecthkbHandle {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbHandle_vftable;

void finishLoadedObjecthkbHandle(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbHandle_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbHandle

// @f4 0x141de47e0
namespace ns_cleanupLoadedObjecthkbHandle {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbHandle(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbHandle

// @f4 0x141de47f0
namespace ns_getVtablehkbHandle {
extern unsigned char hkbHandle_vftable[];

void* getVtablehkbHandle()
{
    return hkbHandle_vftable;
}
}   // namespace ns_getVtablehkbHandle

// @f4 0x141de4800
namespace ns_hkbHandle_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbHandle_vftable[];

Object* hkbHandle_ctor(Object* apArg1)
{
    apArg1->m0 = hkbHandle_vftable;
    return apArg1;
}
}   // namespace ns_hkbHandle_ctor

// @f4 0x141de4810
namespace ns_hkbHandle_operator_new {
class hkbHandle {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbHandle::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbHandle_operator_new

// @f4 0x142afd0a0
namespace ns_init_hkbHandleClass {
extern unsigned char hkbHandleClass_Members[];
extern unsigned char hkbHandle_Default[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbHandleClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbHandleClass()
{
    hkClass_ctor(hkbHandleClass, "hkbHandle", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkbHandleClass_Members, 4, hkbHandle_Default, 0, 0, 2);
}
}   // namespace ns_init_hkbHandleClass

// @f4 0x142afd110
namespace ns_init_hkbHandleTypeInfo {
extern const char* hkbHandleTypeInfo;
extern const char* hkbHandleTypeInfo_m_scopedName;
extern void* hkbHandleTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbHandleTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbHandleTypeInfo_m_vtable;
extern unsigned __int64 hkbHandleTypeInfo_m_size;
void* getVtablehkbHandle();
void finishLoadedObjecthkbHandle(void* apObject);
void cleanupLoadedObjecthkbHandle(void* apObject);

void init_hkbHandleTypeInfo()
{
	void* pType = getVtablehkbHandle();
	hkbHandleTypeInfo = "hkbHandle";
	hkbHandleTypeInfo_m_scopedName = "!hkbHandle";
	hkbHandleTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbHandle;
	hkbHandleTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbHandle;
	hkbHandleTypeInfo_m_vtable = pType;
	hkbHandleTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbHandleTypeInfo
