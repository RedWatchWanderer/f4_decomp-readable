// Functions of Havok/cloth/cloth/classes/reflections/hclCollidableReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0bf60
namespace ns_init_hclCollidableClass {
extern unsigned char hclCollidableClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hclCollidableClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclCollidableClass()
{
    hkClass_ctor(hclCollidableClass, "hclCollidable", hkReferencedObjectClass_2, 144, 0, 0, 0, 0, hclCollidableClass_Members, 8, 0, 0, 0, 3);
}
}   // namespace ns_init_hclCollidableClass

// @f4 0x142b0bfd0
namespace ns_init_hclCollidableTypeInfo {
extern const void* hclCollidableTypeInfo;
extern const void* hclCollidableTypeInfo_m_scopedName;
extern void (*hclCollidableTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclCollidableTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclCollidableTypeInfo_m_vtable;
extern unsigned __int64 hclCollidableTypeInfo_m_size;
extern char string_1605[];
extern char string_2209[];
void* getVtablehclCollidable();
void finishLoadedObjecthclCollidable();
void cleanupLoadedObjecthclCollidable();

void init_hclCollidableTypeInfo()
{
	void* pResult = getVtablehclCollidable();
	hclCollidableTypeInfo = string_1605;
	hclCollidableTypeInfo_m_scopedName = string_2209;
	hclCollidableTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclCollidable;
	hclCollidableTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclCollidable;
	hclCollidableTypeInfo_m_vtable = pResult;
	hclCollidableTypeInfo_m_size = 0x90;
}
}   // namespace ns_init_hclCollidableTypeInfo
