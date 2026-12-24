// Functions of bsanimation/AnimationSpeedInformationUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x141883f70
namespace ns_AnimationSpeedInformationUtils_SetupGraphForSpeedInformation {
struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct StackObj20
{
    float m0; // +0x0
    int m4; // +0x4
    uint8_t m8;
    uint8_t m8_hi; // +0x8
    unsigned char ma; // +0xa
    uint8_t mb;
    uint8_t mb_hi; // +0xb
};

extern unsigned char StateMachineSpeedInformationInitializationFunctor_vftable[];
void hkbContext_ctor_hkbCharacter_hkbPhysicsInterface_hkbAttachmentManager(void*, void*, int, int);
void hkbContext_dtor(void*);
void BShkbUtils_GraphInspectionFromNode(void*, void*, void*, void*);
void hkbCharacter_ctor_void(void*, void*);
void hkbCharacter_dtor(void*);
void hkbCharacter_setBehavior(void*, void*);

void AnimationSpeedInformationUtils_SetupGraphForSpeedInformation(void* apArg1, void* apArg2)
{
    unsigned char tmp[224];
    StackObj20 tmp2;
    StackObj30 tmp3;
    unsigned char tmp4[96];
    tmp2.m4 = 0x1010100;
    tmp2.m8 = 0x0; tmp2.m8_hi = 0x1;
    tmp2.m0 = 0.0f;
    tmp3.m0 = StateMachineSpeedInformationInitializationFunctor_vftable;
    tmp2.mb = 0x0; tmp2.mb_hi = 0x0;
    tmp2.ma = 1;
    tmp3.m8 = apArg2;
    hkbCharacter_ctor_void(tmp, apArg2);
    hkbCharacter_setBehavior(tmp, apArg1);
    hkbContext_ctor_hkbCharacter_hkbPhysicsInterface_hkbAttachmentManager(tmp4, tmp, 0, 0);
    BShkbUtils_GraphInspectionFromNode(&tmp2, &tmp3, tmp4, apArg1);
    hkbContext_dtor(tmp4);
    hkbCharacter_dtor(tmp);
}
}   // namespace ns_AnimationSpeedInformationUtils_SetupGraphForSpeedInformation

// @f4 0x142bfcad0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationUtils
