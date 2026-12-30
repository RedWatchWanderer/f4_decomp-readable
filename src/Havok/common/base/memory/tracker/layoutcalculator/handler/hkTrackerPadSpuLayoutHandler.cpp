// Functions of Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerPadSpuLayoutHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

class hkTrackerLayoutCalculator;
class hkTrackerPadSpuLayoutHandler;
struct hkTrackerLayoutBlock;
// @f4 0x141ac5eb0
struct hkTrackerTypeTreeNode
{
    int m_type;                              // 0x00
    void* m_name_m_start;                        // 0x08
    void* m_name_m_end;                       // 0x10
    int m_dimension;                         // 0x18
    int m_unknown1C;                         // 0x1c
    const hkTrackerTypeTreeNode* m_contains; // 0x20
};

void hkTrackerLayoutCalculator_getReferencesRecursive(void* apCalc, void* apBlock, const void* apData, const hkTrackerTypeTreeNode* apType, void* apArray);

// src: PC_PDB_2019 0x141ac5eb0
void hkTrackerPadSpuLayoutHandler_getReferences(hkTrackerPadSpuLayoutHandler* apThis, hkTrackerLayoutBlock* apBlock, const void* apData, const hkTrackerTypeTreeNode* apType, hkTrackerLayoutCalculator* apCalc, void* apArray)
{
    hkTrackerLayoutCalculator_getReferencesRecursive(apCalc, apBlock, apData, apType->m_contains, apArray);
}

// @f4 0x141ac5ed0
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int hkTrackerPadSpuLayoutHandler_getSize()
{
    return 8;
}

// @f4 0x141ac5ee0
// src: PC_PDB_2019 0x141ac5ee0  void*& hkPadSpu<void*>::ref() const
struct hkPadSpu_void_ref
{
    hkPadSpu_void_ref();
};

hkPadSpu_void_ref::hkPadSpu_void_ref()
{
}
