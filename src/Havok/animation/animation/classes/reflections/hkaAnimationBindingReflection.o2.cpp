// Functions of Havok/animation/animation/classes/reflections/hkaAnimationBindingReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae2250
namespace ns_init_hkaAnimationBindingClass {
extern unsigned char hkaAnimationBindingEnums[];
extern unsigned char hkaAnimationBinding_Default[];
extern unsigned char hkaAnimationBindingClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkaAnimationBindingClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkaAnimationBindingClass()
{
    hkClass_ctor(hkaAnimationBindingClass_2, "hkaAnimationBinding", hkReferencedObjectClass_2, 88, 0, 0, hkaAnimationBindingEnums, 1, hkaAnimationBindingClass_Members, 6, hkaAnimationBinding_Default, 0, 0, 3);
}
}   // namespace ns_init_hkaAnimationBindingClass

// @f4 0x142ae22d0
namespace ns_init_hkaAnimationBindingClass_Members {
extern uint64_t hkaAnimationBindingBlendHintEnum;
extern uint64_t hkaAnimationBindingClass_Members_5_m_enum;

void init_hkaAnimationBindingClass_Members()
{
    hkaAnimationBindingClass_Members_5_m_enum = hkaAnimationBindingBlendHintEnum;
}
}   // namespace ns_init_hkaAnimationBindingClass_Members

// @f4 0x142ae22e0
namespace ns_init_hkaAnimationBindingTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkaAnimationBinding_hkaAnimationBindingReflection();
void finishLoadedObjecthkaAnimationBinding();
void cleanupLoadedObjecthkaAnimationBinding();

extern const char* hkaAnimationBindingTypeInfo;
extern const char* hkaAnimationBindingTypeInfo_m_scopedName;
extern void (*hkaAnimationBindingTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkaAnimationBindingTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkaAnimationBindingTypeInfo_m_vtable;
extern uint64_t hkaAnimationBindingTypeInfo_m_size;

void init_hkaAnimationBindingTypeInfo()
{
    void* parent = getVtablehkaAnimationBinding_hkaAnimationBindingReflection();
    hkaAnimationBindingTypeInfo_m_size = 0x58;
    hkaAnimationBindingTypeInfo = "hkaAnimationBinding";
    hkaAnimationBindingTypeInfo_m_scopedName = "!hkaAnimationBinding";
    hkaAnimationBindingTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaAnimationBinding;
    hkaAnimationBindingTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaAnimationBinding;
    hkaAnimationBindingTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkaAnimationBindingTypeInfo
