// TES: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiPointer_NiTexture.h"
#include "layout/NiPointer_QueuedFile.h"

class GridCellArray;
class NiNode;
class Sky;
class TESObjectCELL;

namespace layout {
struct TESWorldSpace;

struct TES
{
    char pad00[0x18];
    ::GridCellArray* pGridCellA;   // 0x18
    ::NiNode* pObjRoot;   // 0x20
    char pad28[0x30];
    ::TESObjectCELL* pInteriorCell;   // 0x58
    char pad60[0x8];
    ::TESObjectCELL** pExteriorBuffer;   // 0x68
    char pad70[0x8];
    int iSaveGridX;   // 0x78
    int iSaveGridY;   // 0x7c
    char pad80[0x18];
    ::Sky* pSky;   // 0x98
    char pada0[0x38];
    TESWorldSpace* pWorldSpace;   // 0xd8
    char pade0[0x18];
    NiPointer_QueuedFile spPreloadedAddonNodes;   // 0xf8
    NiPointer_NiTexture BloodDecalPreload1;   // 0x100
    NiPointer_QueuedFile spPreloadedForms;   // 0x108
    NiPointer_QueuedFile spPreloadedDefaultModels;   // 0x110
    char pad118[0x20];
};   // 0x138
}
