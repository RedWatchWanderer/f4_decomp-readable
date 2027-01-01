// BSGeometry: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiBound.h"
#include "layout/NiPointer_Instance.h"
#include "layout/NiPointer_NiProperty.h"
#include "layout/NiTFlags_unsigned_int64.h"

namespace layout {
struct BSGeometry
{
    char pad00[0x108];
    NiTFlags_unsigned_int64 m_uFlags;   // 0x108
    char pad110[0x10];
    NiBound kModelBound;   // 0x120
    NiPointer_NiProperty spProperties[2];   // 0x130
    NiPointer_Instance spSkinInstance;   // 0x140
    void* pRendererData;   // 0x148
    unsigned __int64 uiVertexDesc;   // 0x150
    char pad158[0x1];
    bool Registered;   // 0x159
    char pad15a[0x6];
};   // 0x160
}
