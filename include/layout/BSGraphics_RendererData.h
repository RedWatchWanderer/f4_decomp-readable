// BSGraphics::RendererData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSGraphics_DepthStencilTarget.h"
#include "layout/BSGraphics_RendererWindow.h"

class BSD3DResourceCreator;
struct ID3D11Device;
struct ID3D11DeviceContext;

namespace layout {
struct BSGraphics_RendererShadowState;

struct BSGraphics_RendererData
{
    BSGraphics_RendererShadowState* pShadowState;   // 0x00
    ::BSD3DResourceCreator* D3DResourceCreator;   // 0x08
    char pad10[0x20];
    bool bAppFullScreen;   // 0x30
    char pad31[0x3];
    bool bRequestWindowSizeChange;   // 0x34
    char pad35[0x3];
    unsigned int uiNewWidth;   // 0x38
    unsigned int uiNewHeight;   // 0x3c
    char pad40[0x8];
    ::ID3D11Device* pDevice;   // 0x48
    ::ID3D11DeviceContext* pContext;   // 0x50
    BSGraphics_RendererWindow RenderWindowA[32];   // 0x58
    char pada58[0x12f0];
    BSGraphics_DepthStencilTarget pDepthStencilTargetsA[13];   // 0x1d48
    char pad2500[0xc0];
};   // 0x25c0
}
