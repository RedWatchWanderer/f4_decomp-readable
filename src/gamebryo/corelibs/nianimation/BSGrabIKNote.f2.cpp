// Functions of gamebryo/corelibs/nianimation/BSGrabIKNote in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"

// @f4 0x141c48540
namespace ns_BSGrabIKNote_IsEqual {
struct NiObject; // forward

// BSAnimNote::IsEqual // src: PDB 1.10.155
bool BSAnimNote_IsEqual(void* pThis, NiObject* apObject);

// BSGrabIKNote : BSAnimNote -> NiObject -> NiRefObject
// PDB class layout: eArm at +0x18, fGain at +0x1C, eState at +0x20
// src: PDB 1.10.155
struct BSGrabIKNote
{
    char pad_0x0[0x18];   // BSAnimNote base
    int32_t eArm;         // GRABIK_ARM
    float fGain;
    int32_t eState;       // GRABIK_STATE
};

// BSGrabIKNote::IsEqual // src: PDB 1.10.155
bool BSGrabIKNote_IsEqual(BSGrabIKNote* pThis, NiObject* apObject)
{
    BSGrabIKNote* pOther = reinterpret_cast<BSGrabIKNote*>(apObject);
    return BSAnimNote_IsEqual(pThis, apObject)
        && pThis->eArm == pOther->eArm
        && pThis->fGain == pOther->fGain
        && pThis->eState == pOther->eState;
}
}   // namespace ns_BSGrabIKNote_IsEqual
