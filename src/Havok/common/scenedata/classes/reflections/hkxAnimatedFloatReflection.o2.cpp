// Functions of Havok/common/scenedata/classes/reflections/hkxAnimatedFloatReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142aeaaf0
namespace ns_init_hkxAnimatedFloatClass {
extern unsigned char hkxAnimatedFloatClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxAnimatedFloatClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAnimatedFloatClass()
{
    hkClass_ctor(hkxAnimatedFloatClass, "hkxAnimatedFloat", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hkxAnimatedFloatClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hkxAnimatedFloatClass

// @f4 0x142aeab60
namespace ns_init_hkxAnimatedFloatClass_Members {
extern uint64_t hkxAttributeHintEnum;
extern uint64_t hkxAnimatedFloatClass_Members_1_m_enum;

void init_hkxAnimatedFloatClass_Members()
{
    hkxAnimatedFloatClass_Members_1_m_enum = hkxAttributeHintEnum;
}
}   // namespace ns_init_hkxAnimatedFloatClass_Members

// @f4 0x142aeab70
namespace ns_init_hkxAnimatedFloatTypeInfo {

extern uint64_t hkxAnimatedFloatTypeInfo_m_size;
extern const char* hkxAnimatedFloatTypeInfo;
extern void* hkxAnimatedFloatTypeInfo_m_vtable;
extern const char* hkxAnimatedFloatTypeInfo_m_scopedName;
extern void (*hkxAnimatedFloatTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkxAnimatedFloatTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkxAnimatedFloat();
void finishLoadedObjecthkxAnimatedFloat();
void cleanupLoadedObjecthkxAnimatedFloat();

// Fills a global class descriptor record.
void init_hkxAnimatedFloatTypeInfo()
{
    void* parent = getVtablehkxAnimatedFloat();
    hkxAnimatedFloatTypeInfo_m_size = 0x28;
    hkxAnimatedFloatTypeInfo = "hkxAnimatedFloat";
    hkxAnimatedFloatTypeInfo_m_scopedName = "!hkxAnimatedFloat";
    hkxAnimatedFloatTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxAnimatedFloat;
    hkxAnimatedFloatTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxAnimatedFloat;
    hkxAnimatedFloatTypeInfo_m_vtable = parent;
}

}   // namespace ns_init_hkxAnimatedFloatTypeInfo
