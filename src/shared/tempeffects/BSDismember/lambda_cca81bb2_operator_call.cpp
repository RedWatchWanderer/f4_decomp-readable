#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiAVObject.h"
#include <new>
#include "BSTArray_inst.h"

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class NiNode;


struct CloneNodesVisitor;

namespace BSDismember
{
    // src: PC_PDB_2019 (BSDismember::CloneBoneFunctor::DoClone)
    class CloneBoneFunctor
    {
        friend struct ::CloneNodesVisitor;

    private:
        NiNode* DoClone(NiNode* apNode, bool abFlag, bool abOther);
    };
}

// The visitor that clones every node it is given and collects the clones.
struct CloneNodesVisitor
{
    BSContainer::ForEachResult BSDismember_lambda_cca81bb2_operator_call(NiAVObject* apObject);

    BSDismember::CloneBoneFunctor* __this;
    const bool* bcloneNeeded;
    const bool* abParentNeedsClone;
    const bool* bcollisionNeeded;
    BSTArray<NiNode*, BSScrapArrayAllocator>* childCloneA;
};

// src: reasoned from the code (a visitor of BSDismember::CloneBoneFunctor)
BSContainer::ForEachResult CloneNodesVisitor::BSDismember_lambda_cca81bb2_operator_call(NiAVObject* apChild)
{
    NiNode* pnode = apChild->IsNode();
    if (pnode)
    {
        NiNode* pchildclone = __this->DoClone(pnode, *bcloneNeeded | *abParentNeedsClone, *bcollisionNeeded);
        if (pchildclone)
        {
            BSTArray<NiNode*, BSScrapArrayAllocator>& rClones = *childCloneA;
            const uint32_t uiCapacity = rClones.capacity;
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kAllocFunctor(&rClones);
            const uint32_t uiIndex = rClones.AddUninitialized(kAllocFunctor, uiCapacity, sizeof(NiNode*));
            if (uiIndex != (uint32_t)-1)
                new (&static_cast<NiNode**>(rClones.data)[uiIndex]) NiNode*(pchildclone);
        }
    }
    return BSContainer::Continue;
}
