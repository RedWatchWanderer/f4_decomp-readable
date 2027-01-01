// BSGraphics::RendererShadowState: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

struct ID3D11Buffer;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;

namespace layout {
struct BSGraphics_DomainShader;
struct BSGraphics_HullShader;
struct BSGraphics_PixelShader;
struct BSGraphics_VertexShader;

struct BSGraphics_RendererShadowState
{
    int uiDirty;   // 0x00
    int uiVSTextureDirty;   // 0x04
    int uiVSTextureStateDirty;   // 0x08
    int uiDSTextureDirty;   // 0x0c
    int uiDSTextureStateDirty;   // 0x10
    int uiPSTextureDirty;   // 0x14
    int uiPSTextureStateDirty;   // 0x18
    int uiCSTextureDirty;   // 0x1c
    int uiCSTextureStateDirty;   // 0x20
    int uiCSUAVDirty;   // 0x24
    char pad28[0x5c];
    int CurrentRenderTargetIndex;   // 0x84
    int CurrentDepthStencilTargetIndex;   // 0x88
    int CurrentCubeMapRenderTargetIndex;   // 0x8c
    char pad90[0x210];
    ::ID3D11ShaderResourceView* pDSTexture[16];   // 0x2a0
    char pad320[0x2c0];
    ::ID3D11UnorderedAccessView* pCSUAV[8];   // 0x5e0
    ::ID3D11Buffer* pVertexConstantBuffer[3];   // 0x620
    ::ID3D11Buffer* pPixelConstantBuffer[3];   // 0x638
    ::ID3D11Buffer* pDomainConstantBuffer[3];   // 0x650
    ::ID3D11Buffer* pHullConstantBuffer[3];   // 0x668
    char pad680[0x8];
    BSGraphics_VertexShader* pCurrentVertexShader;   // 0x688
    BSGraphics_DomainShader* pCurrentDomainShader;   // 0x690
    BSGraphics_HullShader* pCurrentHullShader;   // 0x698
    BSGraphics_PixelShader* pCurrentPixelShader;   // 0x6a0
    char pad6a8[0x258];
    unsigned char ClearStencil;   // 0x900
    char pad901[0xf];
};   // 0x910
}
