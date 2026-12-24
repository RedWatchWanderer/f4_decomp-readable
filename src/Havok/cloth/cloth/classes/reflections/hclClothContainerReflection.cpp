// Functions of Havok/cloth/cloth/classes/reflections/hclClothContainerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141df8e50
namespace ns_finishLoadedObjecthclClothContainer {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hclClothContainer_ctor(void* apThis);

void finishLoadedObjecthclClothContainer(void* apThis)
{
	if (apThis)
		hclClothContainer_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthclClothContainer

// @f4 0x141df8e70
namespace ns_cleanupLoadedObjecthclClothContainer {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclClothContainer(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclClothContainer

// @f4 0x141df8e80
namespace ns_getVtablehclClothContainer {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x28];
};

void hclClothContainer_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehclClothContainer()
{
    Result result;
    hclClothContainer_ctor(&result, 0);
    return result.value;
}
}   // namespace ns_getVtablehclClothContainer

// @f4 0x142b0bc00
namespace ns_init_hclClothContainerClass {
extern unsigned char hclClothContainerClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hclClothContainerClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclClothContainerClass()
{
    hkClass_ctor(hclClothContainerClass, "hclClothContainer", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hclClothContainerClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hclClothContainerClass

// @f4 0x142b0bc70
namespace ns_init_hclClothContainerTypeInfo {
extern "C" void* getVtablehclClothContainer();
extern const char* hclClothContainerTypeInfo;
extern const char* hclClothContainerTypeInfo_m_scopedName;
extern void* hclClothContainerTypeInfo_m_finishLoadedObjectFunction;
extern void* hclClothContainerTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclClothContainerTypeInfo_m_vtable;
extern uint64_t hclClothContainerTypeInfo_m_size;
extern char finishLoadedObjecthclClothContainer;
extern char cleanupLoadedObjecthclClothContainer;
// Initialize the hclClothContainer type descriptor. src: RTTI symbol ??_R0?AUhclClothContainer@@@8
// and the string literals "hclClothContainer" / "!hclClothContainer" in the image.
void InitHclClothContainerTypeInfo() {
    void* v = getVtablehclClothContainer();
    hclClothContainerTypeInfo_m_size = 0x30;
    hclClothContainerTypeInfo = "hclClothContainer";
    hclClothContainerTypeInfo_m_scopedName = "!hclClothContainer";
    hclClothContainerTypeInfo_m_finishLoadedObjectFunction = (void*)&finishLoadedObjecthclClothContainer;
    hclClothContainerTypeInfo_m_cleanupLoadedObjectFunction = (void*)&cleanupLoadedObjecthclClothContainer;
    hclClothContainerTypeInfo_m_vtable = v;
}
}   // namespace ns_init_hclClothContainerTypeInfo
