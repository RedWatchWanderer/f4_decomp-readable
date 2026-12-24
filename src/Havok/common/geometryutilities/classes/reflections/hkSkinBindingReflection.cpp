// Functions of Havok/common/geometryutilities/classes/reflections/hkSkinBindingReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0e10
namespace ns_finishLoadedObjecthkSkinBinding {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkSkinBinding_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkSkinBinding(void* apThis)
{
	if (apThis)
		hkSkinBinding_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkSkinBinding

// @f4 0x141df0e30
namespace ns_cleanupLoadedObjecthkSkinBinding {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkSkinBinding(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkSkinBinding

// @f4 0x141df0e40
namespace ns_getVtablehkSkinBinding {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void hkSkinBinding_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehkSkinBinding()
{
    Result result;
    hkSkinBinding_ctor_hkFinishLoadedObjectFlag(&result, 0);
    return result.value;
}
}   // namespace ns_getVtablehkSkinBinding

// @f4 0x142b06750
namespace ns_init_hkSkinBindingClass {
extern unsigned char hkSkinBinding_Members[];
extern unsigned char hkMeshShapeClass[];
extern unsigned char hkSkinBindingClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSkinBindingClass()
{
    hkClass_ctor(hkSkinBindingClass, "hkSkinBinding", hkMeshShapeClass, 56, 0, 0, 0, 0, hkSkinBinding_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkSkinBindingClass

// @f4 0x142b067c0
namespace ns_init_hkSkinBindingTypeInfo {
extern const void* hkSkinBindingTypeInfo;
extern const void* hkSkinBindingTypeInfo_m_scopedName;
extern void (*hkSkinBindingTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkSkinBindingTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkSkinBindingTypeInfo_m_vtable;
extern unsigned __int64 hkSkinBindingTypeInfo_m_size;
extern char str_hkSkinBinding[];
extern char str_hkSkinBinding_2[];
void* getVtablehkSkinBinding();
void finishLoadedObjecthkSkinBinding();
void cleanupLoadedObjecthkSkinBinding();

void init_hkSkinBindingTypeInfo()
{
	void* pResult = getVtablehkSkinBinding();
	hkSkinBindingTypeInfo = str_hkSkinBinding;
	hkSkinBindingTypeInfo_m_scopedName = str_hkSkinBinding_2;
	hkSkinBindingTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkSkinBinding;
	hkSkinBindingTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkSkinBinding;
	hkSkinBindingTypeInfo_m_vtable = pResult;
	hkSkinBindingTypeInfo_m_size = 0x38;
}
}   // namespace ns_init_hkSkinBindingTypeInfo
