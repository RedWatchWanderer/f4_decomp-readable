// Sun: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/SkyObject.h"

class BSShaderAccumulator;
class BSTriShape;
class NiBillboardNode;
class NiCamera;
class NiDirectionalLight;
class NiNode;
class Sky;

class Sun : public SkyObject
{
public:
    virtual ~Sun();
    float GetSunOcclusionPercent();
    void Init(NiNode *);
    virtual void Update(Sky *, float);
    void CalculateSunGlare(unsigned int, BSShaderAccumulator *, NiCamera *);
    void SetAccumulator(BSShaderAccumulator *);

    NiPointer<NiBillboardNode> spSunBaseNode;   // 0x10
    NiPointer<NiBillboardNode> spSunGlareNode;   // 0x18
    NiPointer<BSTriShape> spSunBase;   // 0x20
    NiPointer<BSTriShape> spSunQuery;   // 0x28
    NiPointer<BSTriShape> spSunGlare;   // 0x30
    NiPointer<NiDirectionalLight> spLight;   // 0x38
    NiPointer<NiDirectionalLight> spCloudLight;   // 0x40
    float fGlareScale;   // 0x48
    bool bDoOcclusionTests;   // 0x4c
    NiPointer<BSShaderAccumulator> spSunAccumulator;   // 0x50
};   // 0x58
