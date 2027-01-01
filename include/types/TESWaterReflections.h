// TESWaterReflections: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "types/CubeMapSide.h"
#include "types/NiPlane.h"

class BSCubeMapCamera;
class BSCullingProcess;
class BSShaderAccumulator;

class TESWaterReflections : public NiRefObject
{
public:
    // src: PC_PDB_2019
    enum eReflectionFlag
    {
        REFLECTION_FLAG_DIRTY = 1,
        REFLECTION_FLAG_STATIC_CUBEMAP,
        REFLECTION_FLAG_DYNAMIC_CUBEMAP = 4,
        REFLECTION_FLAG_INTERIOR = 8,
        REFLECTION_FLAG_SILHOUETTE = 16,
        REFLECTION_FLAG_LOD_SCENE = 32,
        REFLECTION_FLAG_FULL_SCENE = 64,
        REFLECTION_FLAG_LAND = 128,
        REFLECTION_FLAG_SKY = 256,
        REFLECTION_FLAG_EXPLOSIONS = 512,
        REFLECTION_FLAG_SELECTIVE = 1024,
        REFLECTION_FLAG_DONT_UPDATE = 2048,
        REFLECTION_FLAG_MAP_MODE = 4096,
    };

    virtual ~TESWaterReflections();
    bool Update();
    bool GetFlag(int);

    unsigned short usFlags;   // 0x10
    NiPlane ReflectWaterPlane;   // 0x14
    NiPointer<BSCubeMapCamera> spCubeMapCamera;   // 0x28
    NiPointer<BSShaderAccumulator> spSorter;   // 0x30
    BSCullingProcess *pCullingProcess;   // 0x38
    __declspec(align(8)) uint8_t spWaterMaterial[0x8];   // BSTSmartPointer<BSWaterShaderMaterial,BSTSmartPointerIntrusiveRefCount>, 0x40
    float fReflectionUpdateTimer;   // 0x48
    unsigned int uiCurrentCubeMapFace;   // 0x4c
    CubeMapSide SortedCubeMapSideA[6];   // 0x50
    bool bActiveThisFrame;   // 0x80
};   // 0x88
