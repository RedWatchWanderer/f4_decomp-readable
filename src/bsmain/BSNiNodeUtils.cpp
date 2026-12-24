// Functions of bsmain/BSNiNodeUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x141cf9ab0
namespace ns_BSNiNodeUtils_ReparentSkinInstances {
void BSVisit_TraverseScenegraphAVObjects_NiAVObject_BSNiNodeUtils_ReparentSkinInstanceFunctor(void* object, void** item);

// src: reasoned; BSVisit_TraverseScenegraphAVObjects_NiAVObject_BSNiNodeUtils_ReparentSkinInstanceFunctor with the address of a copy of the item, when there is one. Name unknown.
void BSNiNodeUtils_ReparentSkinInstances(void* object, void* item)
{
    if (item) {
        void* local = item;
        BSVisit_TraverseScenegraphAVObjects_NiAVObject_BSNiNodeUtils_ReparentSkinInstanceFunctor(object, &local);
    }
}
}   // namespace ns_BSNiNodeUtils_ReparentSkinInstances

// @f4 0x141cf9ad0
namespace ns_BSVisit_TraverseScenegraphAVObjects_NiAVObject_BSNiNodeUtils_ReparentSkinInstanceFunctor {
struct Node_141cf9ad0;
struct Leaf_141cf9ad0;

class Object_141cf9ad0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_141cf9ad0* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf_141cf9ad0* unk40();
};

struct Leaf_141cf9ad0 {
    uint8_t field00[0x140];
    void* target;
};

struct Node_141cf9ad0 {
    uint8_t field00[0x128];
    Object_141cf9ad0** children;
    uint16_t capacity;
    uint16_t count;
};

int BSVisit_TraverseScenegraphAVObjects_NiAVObject_BSNiNodeUtils_ReparentSkinInstanceFunctor(Object_141cf9ad0* object, void** visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_141cf9ad0* leaf = object->unk40()) {
            if (leaf->target)
                *(void**)((uint8_t*)leaf->target + 0x48) = *visitor;
        }
        if (Node_141cf9ad0* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_141cf9ad0* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_NiAVObject_BSNiNodeUtils_ReparentSkinInstanceFunctor(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_NiAVObject_BSNiNodeUtils_ReparentSkinInstanceFunctor

// @f4 0x141cf9ba0
namespace ns_BSNiNodeUtils_ReparentSkinInstanceFunctor_operator_call {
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
    virtual VisitedGeometry* AsGeometry();
};

struct GeometryValueVisitor {
    void* value;
};

// src: reasoned name (scene-graph visit callback: copies the visitor's value into each geometry's target, keeps going)
int GeometryValueVisitor_Visit(GeometryValueVisitor* visitor, VisitedObject* object)
{
    if (object) {
        VisitedGeometry* geometry = object->AsGeometry();
        if (geometry && geometry->target)
            geometry->target->value = visitor->value;
    }
    return 0;
}
}   // namespace ns_BSNiNodeUtils_ReparentSkinInstanceFunctor_operator_call
