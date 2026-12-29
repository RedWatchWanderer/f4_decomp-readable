// BSFadeNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSShaderPropertyLightData.h"
#include "types/NiNode.h"

class BSLeafAnimNode;
class BSTreeNode;
class NiAVObject;
class NiCamera;
class NiCullingProcess;
class NiRTTI;
class NiUpdateData;

class BSFadeNode : public NiNode
{
public:
    virtual ~BSFadeNode();
    virtual BSTreeNode *IsTreeNode();
    virtual const BSLeafAnimNode *IsLeafAnimNode() const;
    virtual BSLeafAnimNode *IsLeafAnimNode();
    virtual const NiRTTI *GetRTTI() const;
    void Init();
    void OnVisible(const NiCamera &, bool);
    virtual void OnVisible(NiCullingProcess &);
    void OnVisibleFrameOnly();
    void OnVisibleFadeInOnly();
    void DetermineMeshLODLevel(float);
    virtual void UpdateTransformAndBounds(NiUpdateData &);
    bool ShouldUpdate(NiCamera *, float);
    void SetRange(float, float);
    void SetLODMultType(int);
    bool IsVisible() const;
    bool IsFullyVisible() const;
    bool CheckFadeRadius(NiCamera *);
    static void InitSDM();
    static BSFadeNode *FindParentFadeNode(NiAVObject *);
    float QCurrentFade() const;
    bool AtomicUpdateGeomArray(bool);
    bool UpdateGeomArray(unsigned int);
    void ComputeGeomArray();
    void MergeWorldBounds();

    BSShaderPropertyLightData kLightData;   // 0x140
    __declspec(align(8)) uint8_t kGeomArray[0x18];   // BSTArray<BSFadeNode::FlattenedGeometryData,BSTArrayHeapAllocator>, 0x168
    __declspec(align(8)) uint8_t MergedGeomBounds[0x18];   // BSTArray<NiBound,BSTAlignedHeapArrayAllocator<16>::Allocator>, 0x180
    float fNearDistSqr;   // 0x198
    float fFarDistSqr;   // 0x19c
    float fCurrentFade;   // 0x1a0
    float fCurrentDecalFade;   // 0x1a4
    float fBoundRadius;   // 0x1a8
    float fTimeSinceUpdate;   // 0x1ac
    int iFrameCounter;   // 0x1b0
    float fPreviousMaxA;   // 0x1b4
    float fCurrentShaderLODLevel;   // 0x1b8
    float fPreviousShaderLODLevel;   // 0x1bc
};   // 0x1c0
