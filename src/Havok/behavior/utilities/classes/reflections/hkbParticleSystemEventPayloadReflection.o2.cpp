// Functions of Havok/behavior/utilities/classes/reflections/hkbParticleSystemEventPayloadReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b04ce0
namespace ns_init_hkbParticleSystemEventPayloadClass {
extern unsigned char hkbParticleSystemEventPayloadEnums[];
extern unsigned char hkbParticleSystemEventPayload_Default[];
extern unsigned char hkbParticleSystemEventPayloadClass_Members[];
extern unsigned char hkbEventPayloadClass[];
extern unsigned char hkbParticleSystemEventPayloadClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbParticleSystemEventPayloadClass()
{
    hkClass_ctor(hkbParticleSystemEventPayloadClass, "hkbParticleSystemEventPayload", hkbEventPayloadClass, 80, 0, 0, hkbParticleSystemEventPayloadEnums, 1, hkbParticleSystemEventPayloadClass_Members, 6, hkbParticleSystemEventPayload_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbParticleSystemEventPayloadClass

// @f4 0x142b04d60
namespace ns_init_hkbParticleSystemEventPayloadClass_Members {
extern void* hkbParticleSystemEventPayloadSystemTypeEnum;
extern void* hkbParticleSystemEventPayloadClass_Members_0_m_enum;

void* init_hkbParticleSystemEventPayloadClass_Members()
{
    hkbParticleSystemEventPayloadClass_Members_0_m_enum = hkbParticleSystemEventPayloadSystemTypeEnum;
    return hkbParticleSystemEventPayloadSystemTypeEnum;
}
}   // namespace ns_init_hkbParticleSystemEventPayloadClass_Members

// @f4 0x142b04d70
namespace ns_init_hkbParticleSystemEventPayloadTypeInfo {
extern const void* hkbParticleSystemEventPayloadTypeInfo;
extern const void* hkbParticleSystemEventPayloadTypeInfo_m_scopedName;
extern void (*hkbParticleSystemEventPayloadTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbParticleSystemEventPayloadTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbParticleSystemEventPayloadTypeInfo_m_vtable;
extern unsigned __int64 hkbParticleSystemEventPayloadTypeInfo_m_size;
extern char string_2092[];
extern char string_2093[];
void* getVtablehkbParticleSystemEventPayload();
void finishLoadedObjecthkbParticleSystemEventPayload();
void cleanupLoadedObjecthkbParticleSystemEventPayload();

void init_hkbParticleSystemEventPayloadTypeInfo()
{
	void* pResult = getVtablehkbParticleSystemEventPayload();
	hkbParticleSystemEventPayloadTypeInfo = string_2092;
	hkbParticleSystemEventPayloadTypeInfo_m_scopedName = string_2093;
	hkbParticleSystemEventPayloadTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbParticleSystemEventPayload;
	hkbParticleSystemEventPayloadTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbParticleSystemEventPayload;
	hkbParticleSystemEventPayloadTypeInfo_m_vtable = pResult;
	hkbParticleSystemEventPayloadTypeInfo_m_size = 0x50;
}
}   // namespace ns_init_hkbParticleSystemEventPayloadTypeInfo
