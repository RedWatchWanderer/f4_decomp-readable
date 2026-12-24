// Functions of bshavok/bhkPhysicsSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142af7a10
namespace ns_init_bhkPhysicsSystem_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkPhysicsSystem_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkPhysicsSystem type by name.  src: STRING "bhkPhysicsSystem"
void init_bhkPhysicsSystem_ms_RTTI()
{
    NiRTTI_ctor(&bhkPhysicsSystem_ms_RTTI, "bhkPhysicsSystem", &NiObject_ms_RTTI);
}
}   // namespace ns_init_bhkPhysicsSystem_ms_RTTI

// @f4 0x142af7a30
namespace ns_init_bhkRagdollSystem_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkRagdollSystem_ms_RTTI;
extern TypeInfo bhkPhysicsSystem_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkRagdollSystem type by name.  src: STRING "bhkRagdollSystem"
void init_bhkRagdollSystem_ms_RTTI()
{
    NiRTTI_ctor(&bhkRagdollSystem_ms_RTTI, "bhkRagdollSystem", &bhkPhysicsSystem_ms_RTTI);
}
}   // namespace ns_init_bhkRagdollSystem_ms_RTTI

// @f4 0x142af7a50
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkPhysicsSystem {
extern float fHk2BSScaleSC_bhkPhysicsSystem;
extern float fBS2HkScaleSC_bhkPhysicsSystem;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkPhysicsSystem()
{
    fBS2HkScaleSC_bhkPhysicsSystem = 1.0f / fHk2BSScaleSC_bhkPhysicsSystem;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkPhysicsSystem

// @f4 0x142af7a70
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkPhysicsSystem {
extern float fBS2HkScaleSC_bhkPhysicsSystem;
extern float vBS2HkScaleSC_bhkPhysicsSystem;
extern float vBS2HkScaleSC_m128_f32_1_bhkPhysicsSystem;
extern float vBS2HkScaleSC_m128_f32_2_bhkPhysicsSystem;

void init_bhkConvert_vBS2HkScaleSC_bhkPhysicsSystem()
{
	vBS2HkScaleSC_bhkPhysicsSystem = fBS2HkScaleSC_bhkPhysicsSystem;
	vBS2HkScaleSC_m128_f32_1_bhkPhysicsSystem = fBS2HkScaleSC_bhkPhysicsSystem;
	vBS2HkScaleSC_m128_f32_2_bhkPhysicsSystem = fBS2HkScaleSC_bhkPhysicsSystem;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkPhysicsSystem
