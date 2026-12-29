// BSTreeNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "types/BSLeafAnimNode.h"

class BSMultiBoundNode;
class NiCloningProcess;
class NiRTTI;
class NiStream;

class BSTreeNode : public BSLeafAnimNode
{
public:
    virtual ~BSTreeNode();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    BSMultiBoundNode *GetMultiBoundNode();
    virtual void ProcessClone(NiCloningProcess &);

    float fDistanceBetweenLODTrees;   // 0x1e0
    unsigned int uiBranchAnimationRangeStart;   // 0x1e4
    unsigned int uiNumBranchesToAnimate;   // 0x1e8
    BSTArray<NiAVObject *,BSTArrayHeapAllocator> kTrunkBones;   // 0x1f0
    BSTArray<NiAVObject *,BSTArrayHeapAllocator> kBranchBones;   // 0x208
};   // 0x220
