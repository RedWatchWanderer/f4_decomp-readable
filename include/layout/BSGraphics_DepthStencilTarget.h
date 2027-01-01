// BSGraphics::DepthStencilTarget: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

struct ID3D11DepthStencilView;
struct ID3D11ShaderResourceView;
struct ID3D11Texture2D;

namespace layout {
struct BSGraphics_DepthStencilTarget
{
    ::ID3D11Texture2D* pTexture;   // 0x00
    ::ID3D11DepthStencilView* pDSView[4];   // 0x08
    ::ID3D11DepthStencilView* pDSViewReadOnlyDepth[4];   // 0x28
    ::ID3D11DepthStencilView* pDSViewReadOnlyStencil[4];   // 0x48
    ::ID3D11DepthStencilView* pDSViewReadOnlyDepthStencil[4];   // 0x68
    ::ID3D11ShaderResourceView* pSRViewDepth;   // 0x88
    ::ID3D11ShaderResourceView* pSRViewStencil;   // 0x90
};   // 0x98
}
