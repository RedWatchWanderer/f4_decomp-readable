// Functions of Havok/common/scenedata/classes/reflections/hkxAnimatedVectorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142aeabd0
namespace ns_init_hkxAnimatedVectorClass {
extern unsigned char hkxAnimatedVectorClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxAnimatedVectorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAnimatedVectorClass()
{
    hkClass_ctor(hkxAnimatedVectorClass, "hkxAnimatedVector", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hkxAnimatedVectorClass_Members, 2, 0, 0, 0, 2);
}
}   // namespace ns_init_hkxAnimatedVectorClass

// @f4 0x142aeac40
namespace ns_init_hkxAnimatedVectorClass_Members {
extern uint64_t hkxAttributeHintEnum;
extern uint64_t hkxAnimatedVectorClass_Members_1_m_enum;

void init_hkxAnimatedVectorClass_Members()
{
    hkxAnimatedVectorClass_Members_1_m_enum = hkxAttributeHintEnum;
}
}   // namespace ns_init_hkxAnimatedVectorClass_Members

// @f4 0x142aeac50
namespace ns_init_hkxAnimatedVectorTypeInfo {

extern uint64_t hkxAnimatedVectorTypeInfo_m_size;
extern const char* hkxAnimatedVectorTypeInfo;
extern void* hkxAnimatedVectorTypeInfo_m_vtable;
extern const char* hkxAnimatedVectorTypeInfo_m_scopedName;
extern void (*hkxAnimatedVectorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkxAnimatedVectorTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkxAnimatedVector();
void finishLoadedObjecthkxAnimatedVector();
void cleanupLoadedObjecthkxAnimatedVector();

// Fills a global class descriptor record.
void init_hkxAnimatedVectorTypeInfo()
{
    void* parent = getVtablehkxAnimatedVector();
    hkxAnimatedVectorTypeInfo_m_size = 0x28;
    hkxAnimatedVectorTypeInfo = "hkxAnimatedVector";
    hkxAnimatedVectorTypeInfo_m_scopedName = "!hkxAnimatedVector";
    hkxAnimatedVectorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxAnimatedVector;
    hkxAnimatedVectorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxAnimatedVector;
    hkxAnimatedVectorTypeInfo_m_vtable = parent;
}

}   // namespace ns_init_hkxAnimatedVectorTypeInfo
