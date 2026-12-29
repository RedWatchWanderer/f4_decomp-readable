// BSCuller: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSCompoundFrustum;
class NiAVObject;

class BSCuller
{
public:
    bool TestSingle(NiAVObject &);
    void ProcessVectorFrustum(bool);
    void ProcessCompoundFrustum(bool);

    __declspec(align(8)) uint8_t kPlanes[0x60];   // DirectX::XMFLOAT4A[96], 0x0
    __declspec(align(8)) uint8_t fpSphereBounds[0x2000];   // DirectX::XMFLOAT4A[8192], 0x60
    NiAVObject *pObject[512];   // 0x2060
    __declspec(align(8)) uint8_t pFlags[0xa00];   // BSCuller::GeometryFlags[2560], 0x3060
    BSCompoundFrustum *pCompoundFrustum;   // 0x3a60
    unsigned int uiSize;   // 0x3a68
    bool bBeginGroupingAlphas;   // 0x3a6c
    bool bEndGroupingAlphas;   // 0x3a6d
    bool bNoSortGroupedAlphas;   // 0x3a6e
    bool bIgnorePrecull;   // 0x3a6f
};   // 0x3a70
