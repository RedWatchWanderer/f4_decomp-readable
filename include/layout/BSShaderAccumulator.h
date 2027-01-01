// BSShaderAccumulator: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class ShadowSceneNode;

namespace layout {
struct BSShaderAccumulator
{
    char pad00[0xb0];
    bool b1stPerson;   // 0xb0
    bool bZPrePass;   // 0xb1
    char padb2[0x12];
    bool bRenderDecals;   // 0xc4
    char padc5[0x493];
    ::ShadowSceneNode* pActiveShadowSceneNode;   // 0x558
    char pad560[0x20];
    unsigned int uiDepthPassIndex;   // 0x580
    char pad584[0xc];
};   // 0x590
}
