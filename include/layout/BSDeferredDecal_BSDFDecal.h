// BSDeferredDecal::BSDFDecal: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSResource_RHandleType_Entry_NiTexture.h"
#include "layout/NiPointer_NiAVObject.h"

class BSMultiBound;

namespace layout {
struct BSDeferredDecal_BSDFDecal
{
    char pad00[0x10];
    BSResource_RHandleType_Entry_NiTexture hTextureHandles[10];   // 0x10
    NiPointer_NiAVObject spDynamicObject;   // 0x60
    ::BSMultiBound* pMultibound;   // 0x68
    char pad70[0x60];
};   // 0xd0
}
