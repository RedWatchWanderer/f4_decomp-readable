// TESEffectShader: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/EffectShaderData.h"
#include "layout/NiPointer_BSGeometry.h"
#include "layout/TESTexture.h"

namespace layout {
struct TESEffectShader
{
    char pad00[0x1a];
    unsigned char cFormType;   // 0x1a
    char pad1b[0x35];
    EffectShaderData Data;   // 0x50
    TESTexture TextureShaderTexture;   // 0xf8
    TESTexture BlockOutTexture;   // 0x108
    TESTexture PaletteTexture;   // 0x118
    NiPointer_BSGeometry spShareableGeometry;   // 0x128
};   // 0x130
}
