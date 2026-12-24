// Functions of Havok/physics/physics/classes/reflections/hknpFirstPersonGunReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0f140
namespace ns_init_hknpFirstPersonGunClass {
extern unsigned char hknpFirstPersonGunEnums[];
extern unsigned char hknpFirstPersonGun_Default[];
extern unsigned char hknpFirstPersonGunClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpFirstPersonGunClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hknpFirstPersonGunClass()
{
    hkClass_ctor(hknpFirstPersonGunClass, "hknpFirstPersonGun", hkReferencedObjectClass_2, 64, 0, 0, hknpFirstPersonGunEnums, 2, hknpFirstPersonGunClass_Members, 5, hknpFirstPersonGun_Default, 0, 0, 0);
}
}   // namespace ns_init_hknpFirstPersonGunClass

// @f4 0x142b0f1c0
namespace ns_init_hknpFirstPersonGunClass_Members {
extern uint64_t hknpFirstPersonGunKeyboardKeyEnum;
extern uint64_t hknpFirstPersonGunClass_Members_2_m_enum;

// src: REASONED; Copies the static scalar value.
void init_hknpFirstPersonGunClass_Members() {
    hknpFirstPersonGunClass_Members_2_m_enum = hknpFirstPersonGunKeyboardKeyEnum;
}
}   // namespace ns_init_hknpFirstPersonGunClass_Members

// @f4 0x142b0f1d0
namespace ns_init_hknpFirstPersonGunTypeInfo {
extern const char* hknpFirstPersonGunTypeInfo;
extern const char* hknpFirstPersonGunTypeInfo_m_scopedName;
extern void* hknpFirstPersonGunTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpFirstPersonGunTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpFirstPersonGunTypeInfo_m_vtable;
extern unsigned __int64 hknpFirstPersonGunTypeInfo_m_size;
void* getVtablehknpFirstPersonGun();
void finishLoadedObjecthknpFirstPersonGun(void* apObject);
void cleanupLoadedObjecthknpFirstPersonGun(void* apObject);

void init_hknpFirstPersonGunTypeInfo()
{
	void* pType = getVtablehknpFirstPersonGun();
	hknpFirstPersonGunTypeInfo = "hknpFirstPersonGun";
	hknpFirstPersonGunTypeInfo_m_scopedName = "!hknpFirstPersonGun";
	hknpFirstPersonGunTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpFirstPersonGun;
	hknpFirstPersonGunTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpFirstPersonGun;
	hknpFirstPersonGunTypeInfo_m_vtable = pType;
	hknpFirstPersonGunTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hknpFirstPersonGunTypeInfo
