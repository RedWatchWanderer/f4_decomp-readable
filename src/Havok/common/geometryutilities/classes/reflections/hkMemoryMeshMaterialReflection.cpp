// Functions of Havok/common/geometryutilities/classes/reflections/hkMemoryMeshMaterialReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0230
namespace ns_finishLoadedObjecthkMemoryMeshMaterial {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkMemoryMeshMaterial_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkMemoryMeshMaterial(void* apThis)
{
	if (apThis)
		hkMemoryMeshMaterial_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkMemoryMeshMaterial

// @f4 0x141df0250
namespace ns_cleanupLoadedObjecthkMemoryMeshMaterial {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkMemoryMeshMaterial(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkMemoryMeshMaterial

// @f4 0x141df0260
namespace ns_getVtablehkMemoryMeshMaterial {
// src: REASONED 0x141df0260
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkMemoryMeshMaterial
{
public:
	hkMemoryMeshMaterial(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkMemoryMeshMaterial()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkMemoryMeshMaterial obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehkMemoryMeshMaterial

// @f4 0x142b05d40
namespace ns_init_hkMemoryMeshMaterialClass {
extern unsigned char hkMemoryMeshMaterialClass_Members[];
extern unsigned char hkMeshMaterialClass[];
extern unsigned char hkMemoryMeshMaterialClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMemoryMeshMaterialClass()
{
    hkClass_ctor(hkMemoryMeshMaterialClass, "hkMemoryMeshMaterial", hkMeshMaterialClass, 128, 0, 0, 0, 0, hkMemoryMeshMaterialClass_Members, 9, 0, 0, 0, 2);
}
}   // namespace ns_init_hkMemoryMeshMaterialClass

// @f4 0x142b05db0
namespace ns_init_hkMemoryMeshMaterialTypeInfo {
extern const void* hkMemoryMeshMaterialTypeInfo;
extern const void* hkMemoryMeshMaterialTypeInfo_m_scopedName;
extern void (*hkMemoryMeshMaterialTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkMemoryMeshMaterialTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkMemoryMeshMaterialTypeInfo_m_vtable;
extern unsigned __int64 hkMemoryMeshMaterialTypeInfo_m_size;
extern char string_2106[];
extern char string_2107[];
void* getVtablehkMemoryMeshMaterial_hkMemoryMeshMaterialReflection();
void finishLoadedObjecthkMemoryMeshMaterial();
void cleanupLoadedObjecthkMemoryMeshMaterial();

void init_hkMemoryMeshMaterialTypeInfo()
{
	void* pResult = getVtablehkMemoryMeshMaterial_hkMemoryMeshMaterialReflection();
	hkMemoryMeshMaterialTypeInfo = string_2106;
	hkMemoryMeshMaterialTypeInfo_m_scopedName = string_2107;
	hkMemoryMeshMaterialTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkMemoryMeshMaterial;
	hkMemoryMeshMaterialTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkMemoryMeshMaterial;
	hkMemoryMeshMaterialTypeInfo_m_vtable = pResult;
	hkMemoryMeshMaterialTypeInfo_m_size = 0x80;
}
}   // namespace ns_init_hkMemoryMeshMaterialTypeInfo
