// Functions of Havok/behavior/behavior/classes/reflections/hkbGeneratorTransitionEffectInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afc900
namespace ns_init_hkbGeneratorTransitionEffectInternalStateClass {
extern unsigned char hkbGeneratorTransitionEffectInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbGeneratorTransitionEffectInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbGeneratorTransitionEffectInternalStateClass()
{
    hkClass_ctor(hkbGeneratorTransitionEffectInternalStateClass, "hkbGeneratorTransitionEffectInternalState", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hkbGeneratorTransitionEffectInternalStateClass_Members, 10, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbGeneratorTransitionEffectInternalStateClass

// @f4 0x142afc970
namespace ns_init_hkbGeneratorTransitionEffectInternalStateClass_Members {
extern void* hkbTransitionEffectSelfTransitionModeEnum;
extern void* hkbGeneratorTransitionEffectStageEnum;
extern void* hkbGeneratorTransitionEffectToGeneratorStateEnum;
extern void* hkbGeneratorTransitionEffectInternalStateClass_Members_4_m_enum;
extern void* hkbGeneratorTransitionEffectInternalStateClass_Members_6_m_enum;
extern void* hkbGeneratorTransitionEffectInternalStateClass_Members_9_m_enum;

void* init_hkbGeneratorTransitionEffectInternalStateClass_Members()
{
    hkbGeneratorTransitionEffectInternalStateClass_Members_4_m_enum = hkbGeneratorTransitionEffectToGeneratorStateEnum;
    hkbGeneratorTransitionEffectInternalStateClass_Members_6_m_enum = hkbTransitionEffectSelfTransitionModeEnum;
    hkbGeneratorTransitionEffectInternalStateClass_Members_9_m_enum = hkbGeneratorTransitionEffectStageEnum;
    return hkbGeneratorTransitionEffectStageEnum;
}
}   // namespace ns_init_hkbGeneratorTransitionEffectInternalStateClass_Members

// @f4 0x142afc9a0
namespace ns_init_hkbGeneratorTransitionEffectInternalStateTypeInfo {
extern uint64_t hkbGeneratorTransitionEffectInternalStateTypeInfo_m_size;
extern const char* hkbGeneratorTransitionEffectInternalStateTypeInfo;
extern void* hkbGeneratorTransitionEffectInternalStateTypeInfo_m_vtable;
extern const char* hkbGeneratorTransitionEffectInternalStateTypeInfo_m_scopedName;
extern void (*hkbGeneratorTransitionEffectInternalStateTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbGeneratorTransitionEffectInternalStateTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkbGeneratorTransitionEffectInternalState();
void finishLoadedObjecthkbGeneratorTransitionEffectInternalState();
void cleanupLoadedObjecthkbGeneratorTransitionEffectInternalState();

// Fills a global class descriptor record.
void init_hkbGeneratorTransitionEffectInternalStateTypeInfo()
{
    void* parent = getVtablehkbGeneratorTransitionEffectInternalState();
    hkbGeneratorTransitionEffectInternalStateTypeInfo_m_size = 0x28;
    hkbGeneratorTransitionEffectInternalStateTypeInfo = "hkbGeneratorTransitionEffectInternalState";
    hkbGeneratorTransitionEffectInternalStateTypeInfo_m_scopedName = "!hkbGeneratorTransitionEffectInternalState";
    hkbGeneratorTransitionEffectInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbGeneratorTransitionEffectInternalState;
    hkbGeneratorTransitionEffectInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbGeneratorTransitionEffectInternalState;
    hkbGeneratorTransitionEffectInternalStateTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbGeneratorTransitionEffectInternalStateTypeInfo
