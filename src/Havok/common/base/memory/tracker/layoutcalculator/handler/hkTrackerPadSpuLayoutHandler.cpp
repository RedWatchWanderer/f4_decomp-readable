// Functions of Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerPadSpuLayoutHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ac5eb0
namespace ns_hkTrackerPadSpuLayoutHandler_getReferences {
struct HkTrackerTypeTreeNode
{
    int m_type;                              // 0x00
    void* m_nameData;                        // 0x08
    void* m_nameExtra;                       // 0x10
    int m_dimension;                         // 0x18
    int m_unknown1C;                         // 0x1c
    const HkTrackerTypeTreeNode* m_contains; // 0x20
};

void hkTrackerLayoutCalculator_getReferencesRecursive(void* apCalc, void* apBlock, const void* apData, const HkTrackerTypeTreeNode* apType, void* apArray);

// src: PC_PDB_2019 0x141ac5eb0
void hkTrackerPadSpuLayoutHandler_getReferences(void* apThis, void* apBlock, const void* apData, const HkTrackerTypeTreeNode* apType, void* apCalc, void* apArray)
{
    hkTrackerLayoutCalculator_getReferencesRecursive(apCalc, apBlock, apData, apType->m_contains, apArray);
}
}   // namespace ns_hkTrackerPadSpuLayoutHandler_getReferences

// @f4 0x141ac5ed0
namespace ns_hkTrackerPadSpuLayoutHandler_getSize {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int hkTrackerPadSpuLayoutHandler_getSize()
{
    return 8;
}
}   // namespace ns_hkTrackerPadSpuLayoutHandler_getSize

// @f4 0x141ac5ee0
namespace ns_hkPadSpu_void_ref {
// src: PC_PDB_2019 0x141ac5ee0  void*& hkPadSpu<void*>::ref() const
struct hkPadSpu_void_ref
{
    hkPadSpu_void_ref();
};

hkPadSpu_void_ref::hkPadSpu_void_ref()
{
}
}   // namespace ns_hkPadSpu_void_ref
