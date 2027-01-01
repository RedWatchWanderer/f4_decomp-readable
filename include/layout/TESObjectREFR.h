// TESObjectREFR: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTSmartPointer_ExtraDataList.h"
#include "layout/OBJ_REFR.h"

class TESObjectCELL;

namespace layout {
struct TESObjectREFR
{
    char pad00[0x10];
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    char pad18[0x2];
    unsigned char cFormType;   // 0x1a
    char pad1b[0xd];
    unsigned int m_uiRefCount;   // 0x28
    char pad2c[0x8c];
    ::TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    char padf0[0x10];
    BSTSmartPointer_ExtraDataList spExtraList;   // 0x100
    char pad108[0x8];
};   // 0x110
}
