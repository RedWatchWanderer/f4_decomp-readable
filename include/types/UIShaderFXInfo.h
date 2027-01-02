// UIShaderFXInfo: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "shared/NiRect.h"
#include "shared/UIShaderColors.h"

struct UIShaderColors;

struct __declspec(align(16)) UIShaderFXInfo
{
public:
    UIShaderFXInfo(const NiRect<float> &, const UIShaderColors &);
    UIShaderFXInfo();
    NiRect<float> QScreenSpaceBackgroundRect() const;
    NiRect<float> RenderQuad;   // 0x0
    UIShaderColors ShaderFX;   // 0x10
};   // size 0x50

static_assert(sizeof(UIShaderFXInfo) == 0x50, "sizeof(UIShaderFXInfo)");
static_assert(offsetof(UIShaderFXInfo, RenderQuad) == 0x0, "offsetof(UIShaderFXInfo, RenderQuad)");
static_assert(offsetof(UIShaderFXInfo, ShaderFX) == 0x10, "offsetof(UIShaderFXInfo, ShaderFX)");
