// Scaleform::GFx::TextField: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/AutoPtr_CSSHolderBase.h"
#include "layout/Ptr_DocView.h"

namespace layout {
struct ASMovieRootBase;
struct TextField_ShadowParams;

struct TextField
{
    char pad00[0x20];
    ASMovieRootBase* pASRoot;   // 0x20
    char pad28[0x42];
    unsigned short Flags;   // 0x6a
    char pad6c[0x74];
    Ptr_DocView pDocument;   // 0xe0
    char pade8[0x20];
    AutoPtr_CSSHolderBase pCSSData;   // 0x108
    TextField_ShadowParams* pShadow;   // 0x118
    char pad120[0x28];
};   // 0x148
}
