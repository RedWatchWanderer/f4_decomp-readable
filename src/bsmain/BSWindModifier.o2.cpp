// Functions of bsmain/BSWindModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142af4770
namespace ns_init_BSWindModifier_WindDir {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float BSWindModifier_WindDir;
extern float BSWindModifier_WindDir_y;
extern float BSWindModifier_WindDir_z;

void init_BSWindModifier_WindDir()
{
    BSWindModifier_WindDir = NiPoint3_ZERO_2;
    BSWindModifier_WindDir_y = NiPoint3_ZERO_y;
    BSWindModifier_WindDir_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_BSWindModifier_WindDir

// @f4 0x142af47b0
namespace ns_init_BSWindModifier_ms_RTTI {
extern uint8_t BSWindModifier_ms_RTTI;
extern uint8_t NiPSysModifier_ms_RTTI;

void NiRTTI_ctor(void* owner, const char* name, void* info);

// Tail-calls NiRTTI_ctor with two static records and the class name "BSWindModifier".
void init_BSWindModifier_ms_RTTI() {
    return NiRTTI_ctor(&BSWindModifier_ms_RTTI, "BSWindModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace ns_init_BSWindModifier_ms_RTTI
