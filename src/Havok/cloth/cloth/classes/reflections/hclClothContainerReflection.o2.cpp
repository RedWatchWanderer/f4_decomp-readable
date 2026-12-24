// Functions of Havok/cloth/cloth/classes/reflections/hclClothContainerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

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
