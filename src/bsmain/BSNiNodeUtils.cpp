// Functions of bsmain/BSNiNodeUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "enums/BSVisit.h"

// @f4 0x141cf9ab0  bsmain/BSNiNodeUtils.cpp:59
void BSVisit_TraverseScenegraphAVObjects_BSNiNodeUtils(void* object, void** item);

// src: reasoned; BSVisit_TraverseScenegraphAVObjects_BSNiNodeUtils with the address of a copy of the item, when there is one. Name unknown.
void BSNiNodeUtils_ReparentSkinInstances(void* apRoot, void* apNewParent)
{
    if (apNewParent) {
        void* functor = apNewParent;
        BSVisit_TraverseScenegraphAVObjects_BSNiNodeUtils(apRoot, &functor);
    }
}

// @f4 0x141cf9ad0  bsmain/bsnodevisitation.h:394
namespace ns_BSVisit_TraverseScenegraphAVObjects_BSNiNodeUtils {
struct NiNode;
struct Leaf_141cf9ad0;

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf_141cf9ad0* IsGeometry();
};

struct Leaf_141cf9ad0 {
    uint8_t field00[0x140];
    void* target;
};

struct NiNode {
    uint8_t field00[0x128];
    NiAVObject** m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
};

int BSVisit_TraverseScenegraphAVObjects_BSNiNodeUtils(NiAVObject* apAVObject, void** visitor)
{
    int econtrol = 0;
    if (apAVObject) {
        if (Leaf_141cf9ad0* leaf = apAVObject->IsGeometry()) {
            if (leaf->target)
                *(void**)((uint8_t*)leaf->target + 0x48) = *visitor;
        }
        if (NiNode* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->m_kChildren_m_usSize;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == 1)
                    break;
                NiAVObject* child = pnode->m_kChildren_m_pBase[i];
                econtrol = BSVisit_TraverseScenegraphAVObjects_BSNiNodeUtils(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_BSNiNodeUtils

// @f4 0x141cf9ba0  bsmain/BSNiNodeUtils.cpp:25
struct GeometryVisitTarget {
    char pad000[0x48];
    void* pRootParent;
};

struct VisitedGeometry {
    char pad000[0x140];
    GeometryVisitTarget* spSkinInstance;
};

class VisitedObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual VisitedGeometry* IsGeometry();
};

struct GeometryValueVisitor {
    void* pNewParent;
};

// src: reasoned name (scene-graph visit callback: copies the visitor's value into each geometry's target, keeps going)
int GeometryValueVisitor_Visit(GeometryValueVisitor* visitor, VisitedObject* apAVObject)
{
    if (apAVObject) {
        VisitedGeometry* pgeom = apAVObject->IsGeometry();
        if (pgeom && pgeom->spSkinInstance)
            pgeom->spSkinInstance->pRootParent = visitor->pNewParent;
    }
    return BSVisit::Continue;
}
