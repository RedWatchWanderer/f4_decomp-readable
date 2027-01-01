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
struct Node_141cf9ad0;
struct Leaf_141cf9ad0;

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node_141cf9ad0* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf_141cf9ad0* IsGeometry();
};

struct Leaf_141cf9ad0 {
    uint8_t field00[0x140];
    void* target;
};

struct Node_141cf9ad0 {
    uint8_t field00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
};

int BSVisit_TraverseScenegraphAVObjects_BSNiNodeUtils(NiAVObject* apAVObject, void** visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf_141cf9ad0* leaf = apAVObject->IsGeometry()) {
            if (leaf->target)
                *(void**)((uint8_t*)leaf->target + 0x48) = *visitor;
        }
        if (Node_141cf9ad0* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->count;
            for (uint32_t i = 0; i < icount; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = pnode->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_BSNiNodeUtils(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_BSNiNodeUtils

// @f4 0x141cf9ba0  bsmain/BSNiNodeUtils.cpp:25
struct GeometryVisitTarget {
    char pad000[0x48];
    void* value;
};

struct VisitedGeometry {
    char pad000[0x140];
    GeometryVisitTarget* target;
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
    void* value;
};

// src: reasoned name (scene-graph visit callback: copies the visitor's value into each geometry's target, keeps going)
int GeometryValueVisitor_Visit(GeometryValueVisitor* visitor, VisitedObject* apAVObject)
{
    if (apAVObject) {
        VisitedGeometry* pgeom = apAVObject->IsGeometry();
        if (pgeom && pgeom->target)
            pgeom->target->value = visitor->value;
    }
    return BSVisit::Continue;
}
