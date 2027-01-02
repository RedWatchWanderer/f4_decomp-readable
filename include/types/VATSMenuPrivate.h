// VATSMenuPrivate: what the source file of the V.A.T.S. menu keeps to itself (src: PDB 1.10.155, game/interface/menus/VATSMenu.cpp)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSTSmartPointer.h"
#include "types/VatsEffectTarget.h"
#include "types/bhkCollisionQueryResultHandle.h"

class TESObjectREFR;

namespace VATSMenuPrivate {
struct PotentialVATSTarget
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;                 // 0x00
    bhkCollisionQueryResultHandle hRaycast;                                                 // 0x08
    BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spOcclusionTarget;  // 0x10
    float fDistance;                                                                        // 0x18
    bool bVisible;                                                                          // 0x1c
};
}
