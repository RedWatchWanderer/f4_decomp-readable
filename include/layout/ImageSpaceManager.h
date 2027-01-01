// ImageSpaceManager: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ImageSpaceData.h"
#include "layout/NiPointer_BSTriShape.h"
#include "layout/NiTPrimitiveArray_ImageSpaceEffect.h"

struct ImageSpaceBaseData;

namespace layout {
struct ImageSpaceManager
{
    char pad00[0x10];
    NiTPrimitiveArray_ImageSpaceEffect pEffectList;   // 0x10
    NiPointer_BSTriShape spScreenTriShape;   // 0x28
    char pad30[0x30];
    const ::ImageSpaceBaseData* pBaseData;   // 0x60
    const ::ImageSpaceBaseData* pOverRideBaseData;   // 0x68
    char pad70[0x10];
    ImageSpaceData kCurrentEOFData;   // 0x80
    char pad130[0x78];
    float MotionBlurIntensity;   // 0x1a8
    char pad1ac[0xa];
    bool UseBokehDepthOfField;   // 0x1b6
    char pad1b7[0x1];
};   // 0x1b8
}
