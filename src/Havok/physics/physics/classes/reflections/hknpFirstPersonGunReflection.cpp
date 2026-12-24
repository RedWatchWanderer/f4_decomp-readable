// Functions of Havok/physics/physics/classes/reflections/hknpFirstPersonGunReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02e10
namespace ns_finishLoadedObjecthknpFirstPersonGun {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpFirstPersonGun(void* apThis)
{
	if (apThis)
		hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthknpFirstPersonGun

// @f4 0x141e02e30
namespace ns_cleanupLoadedObjecthknpFirstPersonGun {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpFirstPersonGun(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpFirstPersonGun

// @f4 0x141e02e40
namespace ns_getVtablehknpFirstPersonGun {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpFirstPersonGun()
{
    Result result;
    hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag(&result, 0);
    return result.value;
}
}   // namespace ns_getVtablehknpFirstPersonGun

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
