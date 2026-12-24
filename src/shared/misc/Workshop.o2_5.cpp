// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x14022b0f0
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_0ea8e36a_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            result = lambda_0ea8e36a_operator_call(visitor, leaf);
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a

// @f4 0x14022b1b0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_a927b49a {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_a927b49a_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_a927b49a(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_a927b49a_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_a927b49a(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_a927b49a

// @f4 0x14022b290
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_21945b2c {
// BSVisit::TraverseScenegraphNPCollision<<lambda_21945b2c6aac364fe12c1c26eb244ac0> >
// src: PC_PDB_2019 0x14022b290
class NiNode;

class NiCollisionObject
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24();
    virtual void* IsNPCollisionObject();     // slot 25
    virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33();
    virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37();
    virtual void vf38(); virtual void vf39(); virtual void vf40(); virtual void vf41();
    virtual void vf42(); virtual void vf43(); virtual void vf44();
    virtual void Apply(void* apData);         // slot 45
};

template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class NiAVObject
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual NiNode* IsNode();          // slot 4
    char pad008[0x100 - 0x8];
    NiPointer<NiCollisionObject> spCollisionObject; // +0x100
};

template <class T> class NiTObjectArray
{
public:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

class NiNode : public NiAVObject
{
public:
    char pad108[0x128 - 0x108];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren; // +0x128
};

namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };

template <class F> BSVisitControl TraverseScenegraphNPCollision(NiAVObject* apAVObject, const F& visitor)
{
    BSVisitControl eResult = kContinue;
    if (apAVObject)
    {
        NiCollisionObject* pCollision = apAVObject->spCollisionObject;
        if (pCollision && pCollision->IsNPCollisionObject())
            eResult = visitor(pCollision);
        NiNode* pNode = apAVObject->IsNode();
        if (pNode)
        {
            unsigned int uiCount = pNode->m_kChildren.GetSize();
            for (unsigned int i = 0; i < uiCount && eResult != kStop; ++i)
                eResult = TraverseScenegraphNPCollision(pNode->m_kChildren.GetAt(i), visitor);
        }
    }
    return eResult;
}
}

struct Lambda
{
    void** ppData;
    BSVisit::BSVisitControl operator()(NiCollisionObject* apCollision) const
    {
        apCollision->Apply(*ppData);
        return BSVisit::kContinue;
    }
};

template BSVisit::BSVisitControl BSVisit::TraverseScenegraphNPCollision<Lambda>(NiAVObject*, const Lambda&);
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_21945b2c

// @f4 0x14022b360
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4a399da0 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_4a399da0_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_4a399da0(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_4a399da0_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_4a399da0(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4a399da0

// @f4 0x14022b440
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_c99006e5_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_c99006e5_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5

// @f4 0x14022b520
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_d513ff40 {
struct NiRTTI;
struct NiNode;
struct NiSwitchNode;
struct NiAVObject;
struct NiTimeController;
struct NiExtraDataContainer;
struct NiCollisionObject;
struct BhkNPCollisionObject;

struct NiObject
{
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual NiAVObject* IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual BhkNPCollisionObject* IsBhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();

    uint32_t referenceCount;
};

struct NiCollisionObject : NiObject
{
    NiAVObject* sceneObject;
};

struct NiTransform
{
    float rotation[3][4];
    float translation[3];
    float scale;
};

struct NiBound
{
    float center[3];
    float radius;
};

struct NiAVObject : NiObject
{
    const void* name;
    NiTimeController* controllers;
    NiExtraDataContainer* extraData;
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType;
    int8_t meshLodFadeLevel;
    int8_t currentMeshLod;
    int8_t previousMeshLod;
};

struct ChildArray
{
    const void* vtable;
    NiAVObject** entries;
    uint16_t capacity;
    uint16_t length;
};

struct NiNode : NiAVObject
{
    ChildArray children;
};

struct AxisAlignedBox
{
    __m128 minimum;
    __m128 maximum;
};

struct BoundsAccumulator
{
    AxisAlignedBox* bounds;
};

enum TraversalResult { Continue, Stop };

void bhkNPCollisionObject_GetAabb(NiCollisionObject* collision, AxisAlignedBox* bounds);

TraversalResult BSVisit_TraverseScenegraphNPCollision_lambda_d513ff40(NiAVObject* object, const BoundsAccumulator& accumulator)
{
    uint32_t index = 0;
    TraversalResult result = Continue;
    if (object)
    {
        NiCollisionObject* collision = object->collisionObject;
        if (collision && collision->IsBhkNPCollisionObject())
        {
            AxisAlignedBox bounds;
            bhkNPCollisionObject_GetAabb(collision, &bounds);
            AxisAlignedBox* combined = accumulator.bounds;
            const __m128 minimum = combined->minimum;
            const __m128 maximum = combined->maximum;
            combined->minimum = _mm_min_ps(minimum, bounds.minimum);
            combined->maximum = _mm_max_ps(maximum, bounds.maximum);
        }

        if (NiNode* node = object->IsNode())
        {
            const uint32_t count = node->children.length;
            for (; index < count; ++index)
            {
                if (result == Stop)
                {
                    break;
                }
                NiAVObject* child = node->children.entries[index];
                result = BSVisit_TraverseScenegraphNPCollision_lambda_d513ff40(child, accumulator);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_d513ff40

// @f4 0x14022b600
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_df449300 {
namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };
}

class NiAVObject;
class NiNode;

class bhkNPCollisionObject {
public:
    bool GetAabb(hkAabb& aabb) const;
};

extern hkVector4 Workshop_EditItemAABB;
extern hkVector4 Workshop_EditItemAABB_m_max_m_quad_m128_f32_0;

typedef void* (*VirtualSlotFn)(void* self);

template <int Slot>
inline void* CallVirtualSlot(void* self) {
    VirtualSlotFn* vtable = *reinterpret_cast<VirtualSlotFn**>(self);
    return vtable[Slot](self);
}

inline unsigned int NodeChildCount(NiNode* node) {
    return *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(node) + 0x132);
}

inline NiAVObject* NodeChildAt(NiNode* node, unsigned int index) {
    NiAVObject** children = *reinterpret_cast<NiAVObject***>(reinterpret_cast<char*>(node) + 0x128);
    return children[index];
}

BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_df449300(NiAVObject* apAVObject, const void* visitor)
{
    unsigned int i = 0;
    BSVisit::BSVisitControl result = BSVisit::kContinue;
    if (apAVObject != nullptr) {
        bhkNPCollisionObject* collision =
            *reinterpret_cast<bhkNPCollisionObject**>(reinterpret_cast<char*>(apAVObject) + 0x100);
        if (collision != nullptr && CallVirtualSlot<25>(collision) != nullptr) {
            hkAabb aabb;
            collision->GetAabb(aabb);
            Workshop_EditItemAABB.setMin(Workshop_EditItemAABB, aabb.m_min);
            Workshop_EditItemAABB_m_max_m_quad_m128_f32_0.setMax(Workshop_EditItemAABB_m_max_m_quad_m128_f32_0, aabb.m_max);
        }
        NiNode* node = static_cast<NiNode*>(CallVirtualSlot<4>(apAVObject));
        if (node != nullptr) {
            unsigned int count = NodeChildCount(node);
            if (count != 0) {
                do {
                    if (result == BSVisit::kStop) {
                        break;
                    }
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_df449300(NodeChildAt(node, i), visitor);
                    ++i;
                } while (i < count);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_df449300

// @f4 0x14022b6f0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e42b014b {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_e42b014b_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_e42b014b(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_e42b014b_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_e42b014b(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e42b014b

// @f4 0x14022b7d0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f4853aa7 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_f4853aa7_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_f4853aa7(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_f4853aa7_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_f4853aa7(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f4853aa7

// @f4 0x14022b8b0
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_c4c3ab25 {
// BSVisit_TraverseScenegraphNodes_lambda_c4c3ab25: walks a scene graph depth first. Each node is handed to lambda_c4c3ab25_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_c4c3ab25_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_c4c3ab25(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_c4c3ab25_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_c4c3ab25(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_c4c3ab25

// @f4 0x140236010
namespace ns_Workshop_IsLocationValidPrimitiveVisitor_ctor {
// src: reasoned name. Copies three words, clears two fields, nudges the float.
struct S
{
    int field00;        // 0x00
    int field04;        // 0x04
    float field08;      // 0x08
    int field0C;        // 0x0C
    unsigned char field10;  // 0x10
};

S* Workshop_IsLocationValidPrimitiveVisitor_ctor(S* self, S* src)
{
    int* counter = &self->field0C;
    self->field00 = src->field00;
    self->field04 = src->field04;
    self->field08 = src->field08;
    *counter = 0;
    self->field10 = 0;
    self->field08 += 3.0f;
    return self;
}
}   // namespace ns_Workshop_IsLocationValidPrimitiveVisitor_ctor

// @f4 0x140236050
namespace ns_Workshop_ItemScrappedEvent_ctor {
// Returns the object it is given, unchanged.
void* Workshop_ItemScrappedEvent_ctor(void* object)
{
    return object;
}
}   // namespace ns_Workshop_ItemScrappedEvent_ctor

// @f4 0x140236060
namespace ns_BSTObjectArena_Iterator_ctor_Workshop {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTObjectArena_Iterator_ctor_Workshop(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_Workshop

// @f4 0x140236070
namespace ns_BSTObjectArena_Iterator_ctor_Workshop_2 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTObjectArena_Iterator_ctor_Workshop_2(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_Workshop_2

// @f4 0x140236090
namespace ns_BSTObjectArena_Iterator_ctor_Workshop_3 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTObjectArena_Iterator_ctor_Workshop_3(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_Workshop_3

// @f4 0x1402360a0
namespace ns_BSTObjectArena_Iterator_ctor_Workshop_4 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTObjectArena_Iterator_ctor_Workshop_4(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_Workshop_4

// @f4 0x1402360c0
namespace ns_BSTObjectArena_Iterator_ctor_Workshop_5 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTObjectArena_Iterator_ctor_Workshop_5(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_Workshop_5

// @f4 0x1402360d0
namespace ns_BSTObjectArena_Iterator_ctor_Workshop_6 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTObjectArena_Iterator_ctor_Workshop_6(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_Workshop_6

// @f4 0x1402360f0
namespace ns_BSTObjectArena_Iterator_ctor_Workshop_7 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTObjectArena_Iterator_ctor_Workshop_7(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_Workshop_7

// @f4 0x140236100
namespace ns_BSTObjectArena_Iterator_ctor_Workshop_8 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTObjectArena_Iterator_ctor_Workshop_8(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_Workshop_8

// @f4 0x140236120
namespace ns_BSTScatterTableBase_Iterator_ctor_Workshop {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_Iterator_ctor_Workshop(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTScatterTableBase_Iterator_ctor_Workshop

// @f4 0x140236130
namespace ns_Workshop_MainStatusHandler_ctor {
namespace Workshop
{
    class MainStatusHandler
    {
    public:
        MainStatusHandler() {}
        virtual void unknown000();
    };
}

void MainStatus_RegisterForStageEvents(void* object);

Workshop::MainStatusHandler* Workshop_MainStatusHandler_ctor(Workshop::MainStatusHandler* object)
{
    object->MainStatusHandler::MainStatusHandler();
    MainStatus_RegisterForStageEvents(object);
    return object;
}
}   // namespace ns_Workshop_MainStatusHandler_ctor

// @f4 0x140236160
namespace ns_Workshop_MatchingConnectPoint_ctor {
void NiTransform_MakeIdentity(void* bounds);

struct BoundedValue
{
    uint32_t unk00;
    uint8_t unk04[0x1c];
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint8_t unk34[0x0c];
    float unk40;
    float unk44;
};

BoundedValue* Workshop_MatchingConnectPoint_ctor(BoundedValue* self)
{
    uint8_t* bounds = (uint8_t*)self + 0x20;
    *(uint32_t*)(bounds - 0x20) = 0;
    *(uint32_t*)(bounds + 0x3c) = 0x3f800000;
    *(uint64_t*)(bounds - 0x18) = 0;
    *(uint64_t*)(bounds - 0x10) = 0;
    *(uint32_t*)(bounds + 0x40) = 0x7f7fffff;
    *(uint32_t*)(bounds + 0x44) = 0x7f7fffff;
    NiTransform_MakeIdentity(bounds);
    return self;
}
}   // namespace ns_Workshop_MatchingConnectPoint_ctor

// @f4 0x140236390
namespace ns_Workshop_PlacementItemData_ctor_TESObjectREFR {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

void BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
void BSTArrayBase_ctor(uint32_t* count);

struct RuntimeArray
{
    ArrayStorage storage;
    uint32_t count;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&count);
    }
};

struct Reference;
struct ReferenceState;
void Workshop_PlacementItemData_Set(ReferenceState* state, Reference* reference);

struct ReferenceState
{
    uint32_t referenceId;
    RuntimeArray attachedObjects;
    RuntimeArray activeEffects;
    RuntimeArray pendingUpdates;
    void* attachment;

    ReferenceState* Workshop_PlacementItemData_ctor(Reference* reference);
};

ReferenceState* ReferenceState::Workshop_PlacementItemData_ctor(Reference* reference)
{
    referenceId = 0;
    attachedObjects.Initialize();
    activeEffects.Initialize();
    pendingUpdates.Initialize();
    attachment = 0;
    Workshop_PlacementItemData_Set(this, reference);
    return this;
}
}   // namespace ns_Workshop_PlacementItemData_ctor_TESObjectREFR

// @f4 0x140236410
namespace ns_Workshop_PlacementItemData_ctor_void {
// Workshop::PlacementItemData, from Workshop.cpp.  // src: PDB 1.10.155
namespace Workshop {

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void Workshop_PlacementItemData_Clear(struct PlacementItemData* self);

// A handle to the workshop object being placed.  src: PDB 1.10.155
struct PlacementItemHandle {
    PlacementItemHandle()
        : iBits(0)
    {
    }

    uint32_t iBits;
};

// One of the item's object arrays: the allocator block, then the element count.
struct PlacementItemArray {
    PlacementItemArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct PlacementItemData {
    PlacementItemData();

    PlacementItemHandle hPlacementItem;
    PlacementItemArray DropProxyA;
    PlacementItemArray BodyA;
    PlacementItemArray SnapPointsA;
    void* spRecenterPoint;
};

PlacementItemData::PlacementItemData()
{
    spRecenterPoint = nullptr;
    Workshop_PlacementItemData_Clear(this);
}

}
}   // namespace ns_Workshop_PlacementItemData_ctor_void

// @f4 0x140236490
namespace ns_PowerUtils_PowerGrid_ctor {
// The end marks of the hash maps.  src: reasoned (.data)
extern uint32_t BSTScatterTableKernel_deadbeef_47;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace PowerUtils {
// The objects of a workshop joined by power wires.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class PowerGrid {
public:
    PowerGrid();

    BSTHashMap<&BSTScatterTableKernel_deadbeef_47> nodes;
    BSTArray generators;
    void* unknown48;
    BSTArray consumers;
    void* workshop;
};

// src: modding community (Buffout 4 PDB)
PowerGrid::PowerGrid() : workshop(0)
{
}
}
}   // namespace ns_PowerUtils_PowerGrid_ctor

// @f4 0x140236510
namespace ns_TESObjectREFR_RemoveItemData_ctor {
// The allocator that keeps a bounded array's first elements inside itself.  src: RTTI
template <unsigned int InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlags;

    union {
        uint32_t inlineEntries[InlineBytes / sizeof(uint32_t)];
        uint32_t* heapEntries;
    };

    uint32_t* Data()
    {
        return capacityAndFlags & 0x80000000u ? inlineEntries : heapEntries;
    }
};

typedef BSTSmallArrayHeapAllocator<16> IndexStorage;
typedef BSTArrayAllocatorFunctor<IndexStorage> IndexAllocatorFunctor;

void BSTArrayBase_ctor(BSTArrayBase* size);

// A selection over a range of element indices, with its small index array inline.
struct IndexSelection {
    IndexStorage storage;
    BSTArrayBase size;
    void* source;
    uint32_t first;
    uint32_t length;
    void* owner;
    void* filter;
    void* context;
};

// Fills in a selection and seeds its index array with the initial index.
IndexSelection* TESObjectREFR_RemoveItemData_ctor(IndexSelection* selection, void* source, uint32_t first, uint32_t length,
                             uint32_t initialIndex, void* owner, void* filter, void* context)
{
    selection->storage.capacityAndFlags = 0x80000000u;
    BSTArrayBase_ctor(&selection->size);
    selection->source = source;
    selection->owner = owner;
    selection->filter = filter;
    selection->first = first;
    selection->length = length;
    selection->context = context;

    if (initialIndex != UINT32_MAX)
    {
        IndexAllocatorFunctor allocator(&selection->storage);
        uint32_t index = selection->size.AddUninitialized(
            allocator, selection->storage.capacityAndFlags & 0x7fffffffu, sizeof(initialIndex));
        if (index != UINT32_MAX)
            new (selection->storage.Data() + index) uint32_t(initialIndex);
    }
    return selection;
}
}   // namespace ns_TESObjectREFR_RemoveItemData_ctor

// @f4 0x1402365f0
namespace ns_Workshop_RequestRepairCallback_ctor {
class CallbackBase
{
public:
    CallbackBase() throw() : refCount(0) {}
    virtual ~CallbackBase() throw();

    uint32_t refCount;      // 0x08
};

struct Handle
{
    Handle() throw() : value(0) {}
    Handle(const Handle& other) throw() : value(other.value) {}
    Handle& operator=(const Handle& other) throw() { value = other.value; return *this; }
    uint32_t value;
};
class TESObjectREFR
{
public:
    Handle TESObjectREFR_GetHandle() throw();
};
namespace Workshop
{
    class RequestRepairCallback : public CallbackBase
    {
    public:
        RequestRepairCallback(TESObjectREFR* object, void* owner) throw();
        virtual ~RequestRepairCallback() throw();
        Handle handle;        // 0x10
        void* owner;            // 0x18
    };
    RequestRepairCallback::RequestRepairCallback(TESObjectREFR* object, void* ownerRef) throw()
    {
        handle = object->TESObjectREFR_GetHandle();
        owner = ownerRef;
    }
}
}   // namespace ns_Workshop_RequestRepairCallback_ctor

// @f4 0x140236640
namespace ns_Workshop_RequestScrapCallback_ctor {
struct Object;
struct Arg2;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	Member10_Object k10;
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	char pad3c[0x4];
	unsigned __int64 u40;
	unsigned __int64 u48;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned __int64 u28;
};

extern void* Workshop_RequestScrapCallback_vftable[];
void TESObjectREFR_GetHandle(unsigned __int64, void*);

Object* Workshop_RequestScrapCallback_ctor(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	apThis->u8 = 0;
	apThis->pVtable = Workshop_RequestScrapCallback_vftable;
	TESObjectREFR_GetHandle(auiArg1, &apThis->k10);
	unsigned int v0 = apArg2->u0;
	apThis->u18 = auiArg3;
	apThis->u20 = v0;
	apThis->u24 = apArg2->u4;
	apThis->u28 = apArg2->u8;
	apThis->u2c = apArg2->uc;
	apThis->u30 = apArg2->u10;
	apThis->u34 = apArg2->u14;
	apThis->u38 = apArg2->u18;
	apThis->u40 = apArg2->u20;
	apThis->u48 = apArg2->u28;
	return apThis;
}
}   // namespace ns_Workshop_RequestScrapCallback_ctor

// @f4 0x1402366d0
namespace ns_Workshop_RequestStoreCallback_ctor {
struct Handle {
  uint64_t value;
};

struct SmartPtr {
  uint64_t value;
};

extern const uint32_t *TESObjectREFR_GetHandle(void *ref, Handle &buffer);
bool ResolveHandle(const uint32_t *handle, SmartPtr &out);

struct RequestData {
  uint32_t a;
  uint32_t b;
  uint32_t c;
  uint32_t d;
  uint32_t e;
  uint32_t f;
  uint32_t g;
  uint64_t h;
  uint64_t i;
};

struct RequestStoreBase {
  uint32_t status;
  RequestStoreBase() : status(0) {}
};

namespace Workshop {

// src: RTTI
class RequestStoreCallback : public RequestStoreBase {
public:
  virtual ~RequestStoreCallback();

  RequestStoreCallback(void *ref, const RequestData *source);

private:
  SmartPtr smart;
  RequestData data;
};

RequestStoreCallback::RequestStoreCallback(void *ref, const RequestData *source)
{
  Handle buffer;
  const uint32_t *handle = TESObjectREFR_GetHandle(ref, buffer);
  smart.value = 0;
  ResolveHandle(handle, smart);
  data.a = source->a;
  data.b = source->b;
  data.c = source->c;
  data.d = source->d;
  data.e = source->e;
  data.f = source->f;
  data.g = source->g;
  data.h = source->h;
  data.i = source->i;
}

} // namespace Workshop
}   // namespace ns_Workshop_RequestStoreCallback_ctor

// @f4 0x1402367f0
namespace ns_Workshop_WorkshopMenuNode_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace Workshop {
// One entry of the workshop build menu.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class WorkshopMenuNode {
public:
    WorkshopMenuNode();

    void* form;
    void* recipe;
    BSTArray children;
    void* parent;
    void* keyword;
    void* filter;
    int32_t row;
    uint32_t column;
    bool selected;
};

// src: modding community (Buffout 4 PDB)
WorkshopMenuNode::WorkshopMenuNode() : form(0), recipe(0), parent(0), keyword(0), filter(0), row(-1), column(0), selected(false)
{
}
}
}   // namespace ns_Workshop_WorkshopMenuNode_ctor

// @f4 0x140236a60
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpBody_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
struct hkVector4f {
    __m128 m_quad;
};
// A rotation.  src: modding community (Buffout 4 PDB)
struct hkQuaternionf {
    hkVector4f m_vec;
};
class hknpShape;
// A rotation matrix as three columns.  src: modding community (Buffout 4 PDB)
struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct hkTransformf {
    // Loads all four columns before storing them.  src: reasoned
    HK_FORCE_INLINE hkTransformf(const hkTransformf& t)
    {
        const __m128 c0 = t.m_rotation.m_col0.m_quad;
        const __m128 c1 = t.m_rotation.m_col1.m_quad;
        const __m128 c2 = t.m_rotation.m_col2.m_quad;
        const __m128 c3 = t.m_translation.m_quad;
        m_rotation.m_col0.m_quad = c0;
        m_rotation.m_col1.m_quad = c1;
        m_rotation.m_col2.m_quad = c2;
        m_translation.m_quad = c3;
    }
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
// A box in 16-bit integer coordinates.  src: modding community (Havok headers)
struct hkAabb16 {
    // Copies the box as one 16-byte block.  src: reasoned
    HK_FORCE_INLINE hkAabb16(const hkAabb16& other) { _mm_storeu_ps(reinterpret_cast<float*>(this), _mm_load_ps(reinterpret_cast<const float*>(&other))); }
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};
// A 16-bit float.  src: modding community (Havok headers)
struct hkHalf {
    short m_value;
};
// A unit vector packed into N 16-bit values.  src: modding community (Havok headers)
template <int N>
struct hkPackedUnitVector {
    unsigned short m_vec[N];
};
// Havok's bit flags stored in a smaller integer.  src: modding community (Havok headers)
template <typename BITS, typename STORAGE>
struct hkFlags {
    STORAGE m_storage;
};
// Small id types of the physics system.  src: PC_PDB_2019 (type names); layouts src: reasoned
struct hknpCollisionFlags {
    unsigned int m_storage;
};
struct hknpBodyId {
    unsigned int m_serialAndIndex;
};
struct hknpMotionId {
    unsigned int m_value;
};
struct hknpMaterialId {
    unsigned short m_value;
};
struct hknpBodyQualityId {
    unsigned char m_value;
};

// A rigid body of the physics world.  src: PC_PDB_2019 (class name, field names and types of 0x140236a60)
class hknpBody {
public:
    enum SpuFlagsEnum { FORCE_NARROW_PHASE_PPU = 1 };

    // The game's copy is the one the compiler writes: every member in order.  src: PC_PDB_2019 0x140236a60
    hknpBody(const hknpBody& other);

    hkTransformf m_transform;                                  // +00
    hknpCollisionFlags m_flags;                                // +40
    unsigned int m_collisionFilterInfo;                        // +44
    const hknpShape* m_shape;                                  // +48
    hkAabb16 m_aabb;                                           // +50
    hknpBodyId m_id;                                           // +60
    hknpBodyId m_nextAttachedBodyId;                           // +64
    hknpMotionId m_motionId;                                   // +68
    unsigned int m_broadPhaseId;                               // +6C
    hknpMaterialId m_materialId;                               // +70
    hknpBodyQualityId m_qualityId;                             // +72
    unsigned char m_timAngle;                                  // +73
    unsigned short m_maxTimDistance;                           // +74
    unsigned short m_maxContactDistance;                       // +76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // +78
    hkHalf m_radiusOfComCenteredBoundingSphere;                // +7C
    hkFlags<SpuFlagsEnum, unsigned char> m_spuFlags;           // +7E
    unsigned char m_shapeSizeDiv16;                            // +7F
    hkPackedUnitVector<4> m_motionToBodyRotation;              // +80
    unsigned __int64 m_userData;                               // +88
};

// src: PC_PDB_2019 0x140236a60
hknpBody::hknpBody(const hknpBody& other) :
    m_transform(other.m_transform), m_flags(other.m_flags), m_collisionFilterInfo(other.m_collisionFilterInfo),
    m_shape(other.m_shape), m_aabb(other.m_aabb), m_id(other.m_id), m_nextAttachedBodyId(other.m_nextAttachedBodyId),
    m_motionId(other.m_motionId), m_broadPhaseId(other.m_broadPhaseId), m_materialId(other.m_materialId),
    m_qualityId(other.m_qualityId), m_timAngle(other.m_timAngle), m_maxTimDistance(other.m_maxTimDistance),
    m_maxContactDistance(other.m_maxContactDistance),
    m_indexIntoActiveListOrDeactivatedIslandId(other.m_indexIntoActiveListOrDeactivatedIslandId),
    m_radiusOfComCenteredBoundingSphere(other.m_radiusOfComCenteredBoundingSphere), m_spuFlags(other.m_spuFlags),
    m_shapeSizeDiv16(other.m_shapeSizeDiv16), m_motionToBodyRotation(other.m_motionToBodyRotation),
    m_userData(other.m_userData)
{
}
}   // namespace ns_hknpBody_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x140236b20
namespace ns_hknpCapsuleShape_ctor_hkVector4f_hkVector4f_float {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??0hknpCapsuleShape@@IEAA@AEBVhkVector4f@@0M@Z
// unit:   -Zi -Wall -WX -O2 -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -YuAppPCH.h -Gd -TP
// source: Shared/misc/Workshop.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0> class hkRelArray;
class hkRefCountedProperties;
class hkcdVertex;
class hknpCapsuleShape;
struct hknpCollisionDispatchType;
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpShape;
template<class T0> class hkRelArray
{
public:
	unsigned short m_size;
	unsigned short m_offset;
};
class hkcdVertex : public hkVector4f
{
public:
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
class hknpConvexShape : public hknpShape
{
public:
	hkRelArray<hkcdVertex> m_vertices;
	unsigned char pad_0034[0xc];
};
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	struct Face;
	struct Face
	{
		unsigned short m_firstIndex;
		unsigned char m_numIndices;
		unsigned char m_minHalfAngle;
	};
	hkRelArray<hkVector4f> m_planes;
	hkRelArray<hknpConvexPolytopeShape::Face> m_faces;
	hknpConvexPolytopeShape(float radius) throw()
	{
		m_convexRadius = radius;
		m_properties = 0;
		m_userData = 0;
		m_vertices.m_offset = 64;
		m_numShapeKeyBits = 0;
		m_dispatchType = (hknpCollisionDispatchType::Enum)1;
		m_planes.m_size = 8;
		m_planes.m_offset = 176;
		m_flags = 0x103;
		m_vertices.m_size = 8;
		m_faces.m_size = 6;
		m_faces.m_offset = 300;
		m_indices.m_size = 24;
		m_indices.m_offset = 328;
	}
	hkRelArray<unsigned char> m_indices;
};
class hknpCapsuleShape : public hknpConvexPolytopeShape
{
public:
protected:
	hknpCapsuleShape(hkVector4f const & posA, hkVector4f const & posB, float radius) throw();
	void init(hkVector4f const & a, hkVector4f const & b);
public:
	hkVector4f m_a;
	hkVector4f m_b;
};
hknpCapsuleShape::hknpCapsuleShape(hkVector4f const & posA, hkVector4f const & posB, float radius) throw()
	: hknpConvexPolytopeShape(radius)
{
	init(posA, posB);
}
}   // namespace ns_hknpCapsuleShape_ctor_hkVector4f_hkVector4f_float

// @f4 0x140236b90
namespace ns_Workshop_hknpCheckShelterHitsCollector_ctor {
// addr: 0x140236b90
// src: public symbol name, PC_PDB_2019 0x140236b90

extern void* hknpCollisionQueryCollector_vftable[];             // hknpCollisionQueryCollector vftable
extern void* hknpAllHitsCollector_vftable[];             // hknpAllHitsCollector vftable
extern void* Workshop_hknpCheckShelterHitsCollector_vftable[];             // Workshop::hknpCheckShelterHitsCollector vftable
extern "C" const __m128 g_vectorfConstants_34_m128_f32_0;    // early out hit fraction reset value

extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* self);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* self, unsigned int bytes);

struct BodyInfo
{
    uint32_t bodyId;      // 0x00
    uint16_t shapeTag;    // 0x04
    uint32_t shapeKey;    // 0x08
    uint32_t filterInfo;  // 0x0c
    void* userData;       // 0x10
};

struct Hit
{
    __m128 position;                    // 0x00
    __m128 normal;                      // 0x10
    float fraction;                     // 0x20
    BodyInfo queryBodyInfo;   // 0x28
    BodyInfo hitBodyInfo;     // 0x40
    void* hitResult;                    // 0x58
};

struct ScrapSet
{
    void* arena;         // 0x00
    uint32_t count;      // 0x08
    uint32_t entrySize;  // 0x0c
    void* nodes;         // 0x10
    void* root;          // 0x18
};

struct Collector
{
    void* vftable;                             // 0x000
    uint32_t hints;                            // 0x008
    uint8_t pad0c[0x10 - 0x0c];                // 0x00c
    __m128 earlyOutHitFraction;                // 0x010
    Hit* hits;                       // 0x020
    uint32_t hitCount;                         // 0x028
    uint32_t capacityAndFlags;                 // 0x02c
    Hit inlineHits[10];              // 0x030
    ScrapSet visited;                // 0x3f0
};

Collector* Workshop_hknpCheckShelterHitsCollector_ctor(Collector* self)
{
    self->vftable = hknpCollisionQueryCollector_vftable;
    ((uint32_t*)self)[2] = 0;
    self->earlyOutHitFraction = g_vectorfConstants_34_m128_f32_0;
    self->vftable = hknpAllHitsCollector_vftable;
    self->hitCount = 0;
    Hit* hits = self->inlineHits;
    self->hits = hits;
    self->capacityAndFlags = 0x8000000a;
    Hit* hit = hits;
    for (int i = 9; i >= 0; --i)
    {
        hit->hitResult = 0;
        hit->position = _mm_setzero_ps();
        hit->normal = _mm_setzero_ps();
        hit->fraction = 3.402820018375656e+38f;
        hit->queryBodyInfo.bodyId = 0x7fffffff;
        hit->queryBodyInfo.shapeKey = 0xffffffff;
        hit->queryBodyInfo.shapeTag = 0xffff;
        hit->queryBodyInfo.filterInfo = 0;
        hit->queryBodyInfo.userData = 0;
        hit->hitBodyInfo.bodyId = 0x7fffffff;
        hit->hitBodyInfo.shapeKey = 0xffffffff;
        hit->hitBodyInfo.shapeTag = 0xffff;
        hit->hitBodyInfo.filterInfo = 0;
        hit->hitBodyInfo.userData = 0;
        ++hit;
    }
    self->earlyOutHitFraction = g_vectorfConstants_34_m128_f32_0;
    ((uint32_t*)self)[10] = 0;
    self->vftable = Workshop_hknpCheckShelterHitsCollector_vftable;
    ScrapSet* visited = &self->visited;
    BSTObjectArenaScrapAllocBase_ctor(visited);
    visited->count = 0;
    visited->entrySize = 8;
    visited->nodes = 0;
    visited->root = 0;
    void* block = BSTObjectArenaScrapAlloc_Allocate(visited, 0x80);
    ((uint32_t*)block)[0x68 / 4] = 0;
    ((uint64_t*)block)[0x20 / 8] = 0;
    visited->nodes = block;
    return self;
}
}   // namespace ns_Workshop_hknpCheckShelterHitsCollector_ctor

// @f4 0x140236ca0
namespace ns_Workshop_hknpClosestConnectPointCollector_ctor {
struct NiMatrix3 {
    bool ToEulerAnglesZXY(float& z, float& x, float& y) const throw();
    float entry[3][4];
};

struct NiTransform {
    NiTransform() throw() : m_fScale(1.0f) {}
    void MakeIdentity() throw();

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class TESObjectREFR;
class bhkWorld;

class hknpUniqueBodyIdHitCollector {
public:
    hknpUniqueBodyIdHitCollector() throw();
    virtual ~hknpUniqueBodyIdHitCollector();
    char base_data[1016];
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self) throw();
extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();
extern const float NiPoint3_ZERO_2;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

namespace Workshop {

struct MatchingConnectPoint;

// Stand-in for BSTArray<MatchingConnectPoint*, BSTArrayHeapAllocator>.
struct ConnectPointArray {
    ConnectPointArray() throw()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t reserved[3];
};

struct MatchingConnectPoint {
    MatchingConnectPoint() throw()
        : uiIndex(0)
    {
        (&pConnectPoint)[0] = 0;
        fDistanceSquared = 3.402823466e+38f;
        pParent = 0;
        fZRotateDifference = 3.402823466e+38f;
        Transform.MakeIdentity();
    }

    unsigned int uiIndex;
    void* pConnectPoint;
    void* pParent;
    void* pReserved;
    NiTransform Transform;
    float fDistanceSquared;
    float fZRotateDifference;
    char pad[8];
};

struct MatchingConnectPointA {
    MatchingConnectPointA() throw()
        : uiIndex(0)
    {
        (&pConnectPoint)[0] = 0;
        pParent = 0;
        fDistanceSquared = 3.402823466e+38f;
        fZRotateDifference = 3.402823466e+38f;
        Transform.MakeIdentity();
    }

    unsigned int uiIndex;
    void* pConnectPoint;
    void* pParent;
    void* pReserved;
    NiTransform Transform;
    float fDistanceSquared;
    float fZRotateDifference;
    char pad[8];
};

class hknpClosestConnectPointCollector : public hknpUniqueBodyIdHitCollector {
public:
    hknpClosestConnectPointCollector(const TESObjectREFR* apWorkshopItem, float afRadius, const NiTransform& arDetectTransfWS, const bhkWorld& arWorld) throw();

    const NiTransform& DetectTransfWS;
    NiPoint3 kParentConnectPointLocation;
    const bhkWorld& rWorld;
    ConnectPointArray CandidatesA;
    MatchingConnectPointA ClosestConnectPoint;
    MatchingConnectPoint SmallestZRotationConnectPoint;
    NiTransform ClosestSnapPointTransf;
    void* spParentConnectPoint;
    const TESObjectREFR* pWorkshopItem;
    unsigned int uiRejectedReferences;
    unsigned int uiMatchingReferences;
    float fRadiusSquared;
    float fWorkshopItemZRotate;
};

// src: PC_PDB_2019 0x140236ca0
hknpClosestConnectPointCollector::hknpClosestConnectPointCollector(const TESObjectREFR* apWorkshopItem, float afRadius, const NiTransform& arDetectTransfWS, const bhkWorld& arWorld) throw()
    : DetectTransfWS(arDetectTransfWS), rWorld(arWorld), spParentConnectPoint(0), pWorkshopItem(apWorkshopItem),
      uiRejectedReferences(0), uiMatchingReferences(0), fRadiusSquared(0)
{
    (&fRadiusSquared)[0] = afRadius * afRadius;
    (&kParentConnectPointLocation.x)[0] = NiPoint3_ZERO_2;
    (&kParentConnectPointLocation.x)[1] = NiPoint3_ZERO_y;
    (&kParentConnectPointLocation.x)[2] = NiPoint3_ZERO_z;
    NiPoint3 krefrCurrentRotate;
    DetectTransfWS.m_Rotate.ToEulerAnglesZXY(krefrCurrentRotate.z, krefrCurrentRotate.x, krefrCurrentRotate.y);
    fWorkshopItemZRotate = krefrCurrentRotate.z;
}

}
}   // namespace ns_Workshop_hknpClosestConnectPointCollector_ctor

// @f4 0x140236e50
namespace ns_hknpCollisionQueryDispatcher_ctor {
struct hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;
class hknpShape;
class hknpCollisionQueryCollector;

typedef void ClosestPointsFunc(hknpCollisionQueryContext *, const hknpClosestPointsQuery &,
    const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &,
    const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *);
typedef void ShapeCastFunc(hknpCollisionQueryContext *, const hknpShapeCastQuery &,
    const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &,
    const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *,
    hknpCollisionQueryCollector *);

extern ClosestPointsFunc notImplementedClosestPoints_Workshop;
extern ClosestPointsFunc nopClosestPoints_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_convexVsConvex_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_convexVsCompressedMesh_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_2;
extern ClosestPointsFunc hknpClosestPointFuncs_convexVsExternMesh_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_4;
extern ClosestPointsFunc hknpClosestPointFuncs_convexVsStaticCompound_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_6;
extern ClosestPointsFunc hknpClosestPointFuncs_convexVsDynamicCompound_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_3;
extern ClosestPointsFunc hknpClosestPointFuncs_convexVsHeightField_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_5;
extern ClosestPointsFunc hknpClosestPointFuncs_compressedMeshVsCompressedMesh_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_heightFieldVsCompressedMesh_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_8;
extern ClosestPointsFunc hknpClosestPointFuncs_heightFieldVsHeightfield_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_externMeshVsShape_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_7;
extern ClosestPointsFunc hknpClosestPointFuncs_compoundVsShape_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_compoundVsCompound_Workshop;
extern ClosestPointsFunc unwrapMaskedShapeClosestPointsFunc_0_Workshop;
extern ClosestPointsFunc unwrapMaskedShapeClosestPointsFunc_1_Workshop;
extern ClosestPointsFunc unwrapMaskedShapeClosestPointsFunc_2_Workshop;
extern ClosestPointsFunc unwrapLodShapeClosestPointsFunc_0_Workshop;
extern ClosestPointsFunc unwrapLodShapeClosestPointsFunc_1_Workshop;
extern ClosestPointsFunc unwrapLodShapeClosestPointsFunc_2_Workshop;
extern ClosestPointsFunc unwrapScaledConvexShapeClosestPointsFunc_0_Workshop;
extern ClosestPointsFunc unwrapScaledConvexShapeClosestPointsFunc_1_Workshop;
extern ClosestPointsFunc unwrapScaledConvexShapeClosestPointsFunc_2_Workshop;

extern ShapeCastFunc notImplementedShapeCast_Workshop;
extern ShapeCastFunc nopShapeCast_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_castShapeConvex_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_shapeCastFlipped_Workshop_4;
extern ShapeCastFunc hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_shapeCastFlipped_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_shapeCastFlipped_Workshop_3;
extern ShapeCastFunc hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_shapeCastFlipped_Workshop_5;
extern ShapeCastFunc hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_shapeCastFlipped_Workshop_2;
extern ShapeCastFunc unwrapMaskedShapeShapeCastFunc_0_Workshop;
extern ShapeCastFunc unwrapMaskedShapeShapeCastFunc_1_Workshop;
extern ShapeCastFunc unwrapMaskedShapeShapeCastFunc_2_Workshop;
extern ShapeCastFunc unwrapLodShapeShapeCastFunc_0_Workshop;
extern ShapeCastFunc unwrapLodShapeShapeCastFunc_1_Workshop;
extern ShapeCastFunc unwrapLodShapeShapeCastFunc_2_Workshop;
extern ShapeCastFunc unwrapScaledConvexShapeShapeCastFunc_0_Workshop;
extern ShapeCastFunc unwrapScaledConvexShapeShapeCastFunc_1_Workshop;
extern ShapeCastFunc unwrapScaledConvexShapeShapeCastFunc_2_Workshop;

namespace hknpShapeType {
enum Enum {
  CONVEX, CONVEX_POLYTOPE, SPHERE, CAPSULE, TRIANGLE,
  COMPRESSED_MESH, EXTERN_MESH, STATIC_COMPOUND, DYNAMIC_COMPOUND,
  HEIGHT_FIELD, COMPRESSED_HEIGHT_FIELD, SCALED_CONVEX,
  MASKED_FIRST, MASKED_LAST, LOD, EMPTY, USER_FIRST, USER_LAST = 19, COUNT
};
}

class hknpCollisionQueryDispatcherBase {
protected:
  enum BaseType {
    EMPTY, CONVEX, MESH, EXTERN, STATIC, DYNAMIC, HEIGHT, LOD, MASKED, SCALED, USER, COUNT
  };

  static __forceinline BaseType getBaseType(int shapeType) {
    switch (shapeType) {
    case hknpShapeType::EMPTY: return EMPTY;
    case hknpShapeType::CONVEX:
    case hknpShapeType::CONVEX_POLYTOPE:
    case hknpShapeType::SPHERE:
    case hknpShapeType::CAPSULE:
    case hknpShapeType::TRIANGLE: return CONVEX;
    case hknpShapeType::COMPRESSED_MESH: return MESH;
    case hknpShapeType::EXTERN_MESH: return EXTERN;
    case hknpShapeType::STATIC_COMPOUND: return STATIC;
    case hknpShapeType::DYNAMIC_COMPOUND: return DYNAMIC;
    case hknpShapeType::HEIGHT_FIELD:
    case hknpShapeType::COMPRESSED_HEIGHT_FIELD: return HEIGHT;
    case hknpShapeType::USER_FIRST:
    case hknpShapeType::USER_FIRST + 1:
    case hknpShapeType::USER_FIRST + 2:
    case hknpShapeType::USER_LAST: return USER;
    case hknpShapeType::LOD: return LOD;
    case hknpShapeType::MASKED_FIRST:
    case hknpShapeType::MASKED_LAST: return MASKED;
    case hknpShapeType::SCALED_CONVEX: return SCALED;
    default: return COUNT;
    }
  }

  static const unsigned defaultShapeMask = ~0u;

  template <class Func> struct DispatchTable {
    Func m_functions[COUNT][COUNT];

    void set(int queryType, int targetType, Func func, unsigned mask) {
      const unsigned required = (1 << queryType) | (1 << targetType);
      if ((mask & required) == required)
        m_functions[queryType][targetType] = func;
    }

    void init(Func unsupported, Func empty) {
      for (int i = 0; i < COUNT; ++i) {
        for (int j = 0; j < COUNT; ++j)
          set(i, j, unsupported, defaultShapeMask);
        set(i, EMPTY, empty, defaultShapeMask);
        set(EMPTY, i, empty, defaultShapeMask);
      }
    }
  };

  BaseType m_baseTypeMap[hknpShapeType::COUNT];
  DispatchTable<ClosestPointsFunc *> m_closestPointsDispatchTable;
  DispatchTable<ShapeCastFunc *> m_shapeCastDispatchTable;
};

class hknpCollisionQueryDispatcher : public hknpCollisionQueryDispatcherBase {
public:
  explicit hknpCollisionQueryDispatcher(unsigned shapeMask);
};

// src: PC_PDB_2019 0x140236e50
hknpCollisionQueryDispatcher::hknpCollisionQueryDispatcher(unsigned shapeMask) {
  for (int i = 0; i < hknpShapeType::COUNT; ++i)
    m_baseTypeMap[i] = getBaseType(i);

  DispatchTable<ClosestPointsFunc *> &closest = m_closestPointsDispatchTable;
  closest.init(notImplementedClosestPoints_Workshop, nopClosestPoints_Workshop);
  closest.set(CONVEX, CONVEX, hknpClosestPointFuncs_convexVsConvex_Workshop, shapeMask);
  closest.set(CONVEX, MESH, hknpClosestPointFuncs_convexVsCompressedMesh_Workshop, shapeMask);
  closest.set(MESH, CONVEX, hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_2, shapeMask);
  closest.set(CONVEX, EXTERN, hknpClosestPointFuncs_convexVsExternMesh_Workshop, shapeMask);
  closest.set(EXTERN, CONVEX, hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_4, shapeMask);
  closest.set(CONVEX, STATIC, hknpClosestPointFuncs_convexVsStaticCompound_Workshop, shapeMask);
  closest.set(STATIC, CONVEX, hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_6, shapeMask);
  closest.set(CONVEX, DYNAMIC, hknpClosestPointFuncs_convexVsDynamicCompound_Workshop, shapeMask);
  closest.set(DYNAMIC, CONVEX, hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_3, shapeMask);
  closest.set(CONVEX, HEIGHT, hknpClosestPointFuncs_convexVsHeightField_Workshop, shapeMask);
  closest.set(HEIGHT, CONVEX, hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_5, shapeMask);
  closest.set(MESH, MESH, hknpClosestPointFuncs_compressedMeshVsCompressedMesh_Workshop, shapeMask);
  closest.set(HEIGHT, MESH, hknpClosestPointFuncs_heightFieldVsCompressedMesh_Workshop, shapeMask);
  closest.set(MESH, HEIGHT, hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_8, shapeMask);
  closest.set(HEIGHT, HEIGHT, hknpClosestPointFuncs_heightFieldVsHeightfield_Workshop, shapeMask);
  closest.set(EXTERN, EXTERN, hknpClosestPointFuncs_externMeshVsShape_Workshop, shapeMask);
  closest.set(EXTERN, MESH, hknpClosestPointFuncs_externMeshVsShape_Workshop, shapeMask);
  closest.set(MESH, EXTERN, hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_7, shapeMask);
  closest.set(EXTERN, HEIGHT, hknpClosestPointFuncs_externMeshVsShape_Workshop, shapeMask);
  closest.set(HEIGHT, EXTERN, hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_7, shapeMask);
  closest.set(STATIC, MESH, hknpClosestPointFuncs_compoundVsShape_Workshop, shapeMask);
  closest.set(MESH, STATIC, hknpClosestPointFuncs_getClosestPointsFlipped_Workshop, shapeMask);
  closest.set(STATIC, EXTERN, hknpClosestPointFuncs_compoundVsShape_Workshop, shapeMask);
  closest.set(EXTERN, STATIC, hknpClosestPointFuncs_getClosestPointsFlipped_Workshop, shapeMask);
  closest.set(STATIC, HEIGHT, hknpClosestPointFuncs_compoundVsShape_Workshop, shapeMask);
  closest.set(HEIGHT, STATIC, hknpClosestPointFuncs_getClosestPointsFlipped_Workshop, shapeMask);
  closest.set(STATIC, STATIC, hknpClosestPointFuncs_compoundVsCompound_Workshop, shapeMask);
  closest.set(STATIC, DYNAMIC, hknpClosestPointFuncs_compoundVsCompound_Workshop, shapeMask);
  closest.set(DYNAMIC, MESH, hknpClosestPointFuncs_compoundVsShape_Workshop, shapeMask);
  closest.set(MESH, DYNAMIC, hknpClosestPointFuncs_getClosestPointsFlipped_Workshop, shapeMask);
  closest.set(DYNAMIC, EXTERN, hknpClosestPointFuncs_compoundVsShape_Workshop, shapeMask);
  closest.set(EXTERN, DYNAMIC, hknpClosestPointFuncs_getClosestPointsFlipped_Workshop, shapeMask);
  closest.set(DYNAMIC, STATIC, hknpClosestPointFuncs_compoundVsCompound_Workshop, shapeMask);
  closest.set(DYNAMIC, DYNAMIC, hknpClosestPointFuncs_compoundVsCompound_Workshop, shapeMask);
  closest.set(DYNAMIC, HEIGHT, hknpClosestPointFuncs_compoundVsShape_Workshop, shapeMask);
  closest.set(HEIGHT, DYNAMIC, hknpClosestPointFuncs_getClosestPointsFlipped_Workshop, shapeMask);

  for (int i = 0; i < COUNT; ++i) {
    closest.set(MASKED, i, unwrapMaskedShapeClosestPointsFunc_0_Workshop, shapeMask);
    closest.set(i, MASKED, unwrapMaskedShapeClosestPointsFunc_1_Workshop, shapeMask);
    closest.set(LOD, i, unwrapLodShapeClosestPointsFunc_0_Workshop, shapeMask);
    closest.set(i, LOD, unwrapLodShapeClosestPointsFunc_1_Workshop, shapeMask);
    closest.set(SCALED, i, unwrapScaledConvexShapeClosestPointsFunc_0_Workshop, shapeMask);
    closest.set(i, SCALED, unwrapScaledConvexShapeClosestPointsFunc_1_Workshop, shapeMask);
  }
  closest.set(MASKED, MASKED, unwrapMaskedShapeClosestPointsFunc_2_Workshop, shapeMask);
  closest.set(LOD, LOD, unwrapLodShapeClosestPointsFunc_2_Workshop, shapeMask);
  closest.set(SCALED, SCALED, unwrapScaledConvexShapeClosestPointsFunc_2_Workshop, shapeMask);

  DispatchTable<ShapeCastFunc *> &casts = m_shapeCastDispatchTable;
  casts.init(notImplementedShapeCast_Workshop, nopShapeCast_Workshop);
  casts.set(CONVEX, CONVEX, hknpCastShapeFuncs_castShapeConvex_Workshop, shapeMask);
  if (shapeMask & (1 << HEIGHT)) {
    for (int i = 0; i < USER; ++i) {
      if (i == CONVEX)
        casts.set(HEIGHT, CONVEX, hknpCastShapeFuncs_shapeCastFlipped_Workshop_4, shapeMask);
      casts.set(i, HEIGHT, hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_Workshop, shapeMask);
    }
  }
  if (shapeMask & (1 << MESH)) {
    for (int i = 0; i < USER; ++i) {
      if (i == CONVEX)
        casts.set(MESH, CONVEX, hknpCastShapeFuncs_shapeCastFlipped_Workshop, shapeMask);
      casts.set(i, MESH, hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_Workshop, shapeMask);
    }
  }
  if (shapeMask & (1 << EXTERN)) {
    for (int i = 0; i < USER; ++i) {
      if (i == CONVEX)
        casts.set(EXTERN, CONVEX, hknpCastShapeFuncs_shapeCastFlipped_Workshop_3, shapeMask);
      casts.set(i, EXTERN, hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_Workshop, shapeMask);
    }
  }
  if (shapeMask & (1 << STATIC)) {
    for (int i = 0; i < USER; ++i) {
      if (i == CONVEX)
        casts.set(STATIC, CONVEX, hknpCastShapeFuncs_shapeCastFlipped_Workshop_5, shapeMask);
      casts.set(i, STATIC, hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_Workshop, shapeMask);
    }
  }
  if (shapeMask & (1 << DYNAMIC)) {
    for (int i = 0; i < USER; ++i) {
      if (i == CONVEX)
        casts.set(DYNAMIC, CONVEX, hknpCastShapeFuncs_shapeCastFlipped_Workshop_2, shapeMask);
      casts.set(i, DYNAMIC, hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_Workshop, shapeMask);
    }
  }

  for (int i = 0; i < COUNT; ++i) {
    casts.set(MASKED, i, unwrapMaskedShapeShapeCastFunc_0_Workshop, shapeMask);
    casts.set(i, MASKED, unwrapMaskedShapeShapeCastFunc_1_Workshop, shapeMask);
    casts.set(LOD, i, unwrapLodShapeShapeCastFunc_0_Workshop, shapeMask);
    casts.set(i, LOD, unwrapLodShapeShapeCastFunc_1_Workshop, shapeMask);
    casts.set(SCALED, i, unwrapScaledConvexShapeShapeCastFunc_0_Workshop, shapeMask);
    casts.set(i, SCALED, unwrapScaledConvexShapeShapeCastFunc_1_Workshop, shapeMask);
  }
  casts.set(MASKED, MASKED, unwrapMaskedShapeShapeCastFunc_2_Workshop, shapeMask);
  casts.set(LOD, LOD, unwrapLodShapeShapeCastFunc_2_Workshop, shapeMask);
  casts.set(SCALED, SCALED, unwrapScaledConvexShapeShapeCastFunc_2_Workshop, shapeMask);
}
}   // namespace ns_hknpCollisionQueryDispatcher_ctor

// @f4 0x140250000
namespace ns_std_Func_impl_Target_type_Workshop_10 {
// src: reasoned name

extern unsigned char lambda_c29ad068_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_Workshop_10()
{
    return lambda_c29ad068_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_Workshop_10

// @f4 0x140250010
namespace ns_std_Func_impl_Target_type_Workshop_11 {
// src: reasoned name

extern unsigned char lambda_e0e04721_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_Workshop_11()
{
    return lambda_e0e04721_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_Workshop_11

// @f4 0x140250020
namespace ns_std_Func_impl_Target_type_Workshop_12 {
// src: reasoned name

extern unsigned char lambda_f84b8c60_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_Workshop_12()
{
    return lambda_f84b8c60_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_Workshop_12

// @f4 0x140250030
namespace ns_std_Func_class_Tidy_Workshop {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_Workshop(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_Workshop

// @f4 0x140250060
namespace ns_std_Func_class_Tidy_Workshop_2 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_Workshop_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_Workshop_2

// @f4 0x140250090
namespace ns_hkArrayBase_hknpShapeInstance_clearAndDeallocate {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x140250090
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

class hknpShape : public hkReferencedObject
{
};

struct hknpShapeInstance
{
    hkTransformf              m_transform;
    hkVector4f                m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short            m_shapeTag;
    unsigned short            m_destructionTag;
    unsigned char             m_padding[30];
};

template void hkArrayBase<hknpShapeInstance>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hknpShapeInstance_clearAndDeallocate

// @f4 0x140250170
namespace ns_hkArrayBase_hkAabb_clearAndDeallocate {
// hkArrayBase_hkAabb_clearAndDeallocate: empties an array of 32-byte entries. Unless bit 31 of the capacity word says
// the storage is not owned, the buffer goes back to a_allocator; the array is then left empty
// and marked as not owning any storage.

class ScrapAllocator
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Deallocate(void* a_block, unsigned int a_bytes);
};

struct Entry32
{
    unsigned char pad00[0x20];
};

struct Entry32Array
{
    Entry32* data;
    unsigned int size;
    int capacity;
};

void hkArrayBase_hkAabb_clearAndDeallocate(Entry32Array* a_array, ScrapAllocator* a_allocator)
{
    a_array->size = 0;
    if (a_array->capacity >= 0) {
        a_allocator->Deallocate(a_array->data, (a_array->capacity & 0x3fffffff) * sizeof(Entry32));
    }
    a_array->data = 0;
    a_array->capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkAabb_clearAndDeallocate

// @f4 0x1402501d0
namespace ns_dispatchClosestPointsQuery_Workshop {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId(const hknpMaterialId& other) : m_value(other.m_value) {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const void* m_shapeKeyMask;
    float m_shapeConvexRadius;
    hkUint32 m_shapeIsScaled;
    hkUint32 m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    const hknpShape* m_shape;
    float m_maxDistance;
    const hknpBody* m_body;
};

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[1];
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

namespace
{
// src: PC_PDB_2019 0x1402501d0
void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace ns_dispatchClosestPointsQuery_Workshop

// @f4 0x140250370
namespace ns_dispatchShapeCastQuery_Workshop {
class Shape
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual unsigned int GetType();
};

struct Key
{
    uint16_t a;
    uint32_t b;
    uint64_t c;
};

struct Transform
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint32_t d;
};

struct Info
{
    Info(const Key& k, const Transform& t, Shape* s) throw()
    {
        key.a = k.a;
        key.b = k.b;
        key.c = k.c;
        transform.a = t.a;
        transform.b = t.b;
        transform.c = t.c;
        transform.d = t.d;
        shape = s;
    }

    Key key;
    Transform transform;
    Shape* shape;
};

class Filter
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual bool Check(int mode, bool flag, const Info* a, const Info* b);
};

struct Body
{
    Filter* filter;
    Key key;
    uint64_t pad18;
    Shape* shape;
};

struct Context
{
    int* typeIndex;
};

typedef bool (*CollideFn)(Context* ctx, Body* a, const Transform* ta,
    Shape* shapeB, const Key* keyB, const Transform* tb,
    void* p8, bool p9, void* p10, void* p11);

struct Dispatcher
{
    CollideFn fns[1];
};

void dispatchShapeCastQuery_Workshop(Dispatcher* dispatchTable, Context* ctx, Body* a,
    const Transform* ta, Shape* shapeB, const Key* keyB,
    const Transform* tb, void* p8, bool p9, void* p10, void* p11)
{
    if (a->filter)
    {
        Info infoA(a->key, *ta, a->shape);
        Info infoB(*keyB, *tb, shapeB);
        if (!a->filter->Check(2, !p9, &infoA, &infoB))
            return;
    }
    int typeA = ctx->typeIndex[(int)a->shape->GetType()];
    dispatchTable->fns[ctx->typeIndex[(int)shapeB->GetType()] + typeA * 11](ctx, a, ta, shapeB, keyB, tb, p8, p9, p10, p11);
}
}   // namespace ns_dispatchShapeCastQuery_Workshop

// @f4 0x140250520
namespace ns_hkArrayBase_hknpBodyCinfo_expandOne {
// One 0x60-byte record of the array below.  src: reasoned (the record's
// constructor at hknpBodyCinfo_ctor_void initialises these fields).
struct Element {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// A growable block of Element records.  src: reasoned (the growth helper
// hkArrayUtil_reserveMore reads the same three fields).
struct ElementArray {
    Element* data;
    int32_t size;
    uint32_t capacityFlags;
};

void hkArrayUtil_reserveMore(void* allocator, ElementArray* array, uint32_t itemSize);
void hknpBodyCinfo_ctor_void(Element* element);

// Appends one default-constructed record and returns it.
Element* hkArrayBase_hknpBodyCinfo_expandOne(ElementArray* array, void* allocator)
{
    if (array->size == (int32_t)(array->capacityFlags & 0x3FFFFFFFu))
        hkArrayUtil_reserveMore(allocator, array, sizeof(Element));

    Element* element = &array->data[array->size];
    if (element)
        hknpBodyCinfo_ctor_void(element);

    return &array->data[array->size++];
}
}   // namespace ns_hkArrayBase_hknpBodyCinfo_expandOne

// @f4 0x1402506e0
namespace ns_initializeGetClosestPoints_Workshop {
// Fills a square table of handler pointers: defaults first, then entries enabled by the type mask.
struct HandlerTable {
    void* entry[11][11];
};

extern char notImplementedClosestPoints_Workshop;
extern char hknpClosestPointFuncs_convexVsCompressedMesh_Workshop;
extern char hknpClosestPointFuncs_convexVsExternMesh_Workshop;
extern char hknpClosestPointFuncs_convexVsStaticCompound_Workshop;
extern char hknpClosestPointFuncs_convexVsDynamicCompound_Workshop;
extern char hknpClosestPointFuncs_convexVsHeightField_Workshop;
extern char hknpClosestPointFuncs_compressedMeshVsCompressedMesh_Workshop;
extern char hknpClosestPointFuncs_heightFieldVsCompressedMesh_Workshop;
extern char hknpClosestPointFuncs_heightFieldVsHeightfield_Workshop;
extern char nopClosestPoints_Workshop;
extern char hknpClosestPointFuncs_convexVsConvex_Workshop;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_2;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_4;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_6;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_3;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_5;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_8;
extern char hknpClosestPointFuncs_externMeshVsShape_Workshop;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_7;
extern char hknpClosestPointFuncs_compoundVsShape_Workshop;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_Workshop;
extern char hknpClosestPointFuncs_compoundVsCompound_Workshop;
extern char unwrapMaskedShapeClosestPointsFunc_0_Workshop;
extern char unwrapMaskedShapeClosestPointsFunc_1_Workshop;
extern char unwrapLodShapeClosestPointsFunc_0_Workshop;
extern char unwrapLodShapeClosestPointsFunc_1_Workshop;
extern char unwrapScaledConvexShapeClosestPointsFunc_0_Workshop;
extern char unwrapScaledConvexShapeClosestPointsFunc_1_Workshop;
extern char unwrapMaskedShapeClosestPointsFunc_2_Workshop;
extern char unwrapLodShapeClosestPointsFunc_2_Workshop;
extern char unwrapScaledConvexShapeClosestPointsFunc_2_Workshop;

inline void RegisterEntry(unsigned int mask, HandlerTable* table, int a, int b, void* fn)
{
    int bits = (1 << a) | (1 << b);
    if ((mask & bits) == bits) {
        table->entry[a][b] = fn;
    }
}

void initializeGetClosestPoints_Workshop(unsigned int mask, HandlerTable* table)
{
    for (int row = 0; row < 11; ++row) {
        for (int column = 0; column < 11; ++column) {
            RegisterEntry(0xFFFFFFFFu, table, row, column, &notImplementedClosestPoints_Workshop);
        }
        table->entry[row][0] = &nopClosestPoints_Workshop;
        table->entry[0][row] = &nopClosestPoints_Workshop;
    }
    RegisterEntry(mask, table, 1, 1, &hknpClosestPointFuncs_convexVsConvex_Workshop);
    RegisterEntry(mask, table, 1, 2, &hknpClosestPointFuncs_convexVsCompressedMesh_Workshop);
    RegisterEntry(mask, table, 2, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_2);
    RegisterEntry(mask, table, 1, 3, &hknpClosestPointFuncs_convexVsExternMesh_Workshop);
    RegisterEntry(mask, table, 3, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_4);
    RegisterEntry(mask, table, 1, 4, &hknpClosestPointFuncs_convexVsStaticCompound_Workshop);
    RegisterEntry(mask, table, 4, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_6);
    RegisterEntry(mask, table, 1, 5, &hknpClosestPointFuncs_convexVsDynamicCompound_Workshop);
    RegisterEntry(mask, table, 5, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_3);
    RegisterEntry(mask, table, 1, 6, &hknpClosestPointFuncs_convexVsHeightField_Workshop);
    RegisterEntry(mask, table, 6, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_5);
    RegisterEntry(mask, table, 2, 2, &hknpClosestPointFuncs_compressedMeshVsCompressedMesh_Workshop);
    RegisterEntry(mask, table, 6, 2, &hknpClosestPointFuncs_heightFieldVsCompressedMesh_Workshop);
    RegisterEntry(mask, table, 2, 6, &hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_8);
    RegisterEntry(mask, table, 6, 6, &hknpClosestPointFuncs_heightFieldVsHeightfield_Workshop);
    RegisterEntry(mask, table, 3, 3, &hknpClosestPointFuncs_externMeshVsShape_Workshop);
    RegisterEntry(mask, table, 3, 2, &hknpClosestPointFuncs_externMeshVsShape_Workshop);
    RegisterEntry(mask, table, 2, 3, &hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_7);
    RegisterEntry(mask, table, 3, 6, &hknpClosestPointFuncs_externMeshVsShape_Workshop);
    RegisterEntry(mask, table, 6, 3, &hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_7);
    RegisterEntry(mask, table, 4, 2, &hknpClosestPointFuncs_compoundVsShape_Workshop);
    RegisterEntry(mask, table, 2, 4, &hknpClosestPointFuncs_getClosestPointsFlipped_Workshop);
    RegisterEntry(mask, table, 4, 3, &hknpClosestPointFuncs_compoundVsShape_Workshop);
    RegisterEntry(mask, table, 3, 4, &hknpClosestPointFuncs_getClosestPointsFlipped_Workshop);
    RegisterEntry(mask, table, 4, 6, &hknpClosestPointFuncs_compoundVsShape_Workshop);
    RegisterEntry(mask, table, 6, 4, &hknpClosestPointFuncs_getClosestPointsFlipped_Workshop);
    RegisterEntry(mask, table, 4, 4, &hknpClosestPointFuncs_compoundVsCompound_Workshop);
    RegisterEntry(mask, table, 4, 5, &hknpClosestPointFuncs_compoundVsCompound_Workshop);
    RegisterEntry(mask, table, 5, 2, &hknpClosestPointFuncs_compoundVsShape_Workshop);
    RegisterEntry(mask, table, 2, 5, &hknpClosestPointFuncs_getClosestPointsFlipped_Workshop);
    RegisterEntry(mask, table, 5, 3, &hknpClosestPointFuncs_compoundVsShape_Workshop);
    RegisterEntry(mask, table, 3, 5, &hknpClosestPointFuncs_getClosestPointsFlipped_Workshop);
    RegisterEntry(mask, table, 5, 4, &hknpClosestPointFuncs_compoundVsCompound_Workshop);
    RegisterEntry(mask, table, 5, 5, &hknpClosestPointFuncs_compoundVsCompound_Workshop);
    RegisterEntry(mask, table, 5, 6, &hknpClosestPointFuncs_compoundVsShape_Workshop);
    RegisterEntry(mask, table, 6, 5, &hknpClosestPointFuncs_getClosestPointsFlipped_Workshop);
    for (int index = 0; index < 11; ++index) {
        RegisterEntry(mask, table, 8, index, &unwrapMaskedShapeClosestPointsFunc_0_Workshop);
        RegisterEntry(mask, table, index, 8, &unwrapMaskedShapeClosestPointsFunc_1_Workshop);
        RegisterEntry(mask, table, 7, index, &unwrapLodShapeClosestPointsFunc_0_Workshop);
        RegisterEntry(mask, table, index, 7, &unwrapLodShapeClosestPointsFunc_1_Workshop);
        RegisterEntry(mask, table, 9, index, &unwrapScaledConvexShapeClosestPointsFunc_0_Workshop);
        RegisterEntry(mask, table, index, 9, &unwrapScaledConvexShapeClosestPointsFunc_1_Workshop);
    }
    RegisterEntry(mask, table, 8, 8, &unwrapMaskedShapeClosestPointsFunc_2_Workshop);
    RegisterEntry(mask, table, 7, 7, &unwrapLodShapeClosestPointsFunc_2_Workshop);
    RegisterEntry(mask, table, 9, 9, &unwrapScaledConvexShapeClosestPointsFunc_2_Workshop);
}
}   // namespace ns_initializeGetClosestPoints_Workshop

// @f4 0x140250ab0
namespace ns_initializeShapeCast_Workshop {
extern "C" {
void notImplementedShapeCast_Workshop();
void nopShapeCast_Workshop();
void hknpCastShapeFuncs_castShapeConvex_Workshop();
void hknpCastShapeFuncs_shapeCastFlipped_Workshop_4();
void hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_Workshop();
void hknpCastShapeFuncs_shapeCastFlipped_Workshop();
void hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_Workshop();
void hknpCastShapeFuncs_shapeCastFlipped_Workshop_3();
void hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_Workshop();
void hknpCastShapeFuncs_shapeCastFlipped_Workshop_5();
void hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_Workshop();
void hknpCastShapeFuncs_shapeCastFlipped_Workshop_2();
void hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_Workshop();
void unwrapMaskedShapeShapeCastFunc_0_Workshop();
void unwrapMaskedShapeShapeCastFunc_1_Workshop();
void unwrapLodShapeShapeCastFunc_0_Workshop();
void unwrapLodShapeShapeCastFunc_1_Workshop();
void unwrapScaledConvexShapeShapeCastFunc_0_Workshop();
void unwrapScaledConvexShapeShapeCastFunc_1_Workshop();
void unwrapMaskedShapeShapeCastFunc_2_Workshop();
void unwrapLodShapeShapeCastFunc_2_Workshop();
void unwrapScaledConvexShapeShapeCastFunc_2_Workshop();
}

typedef void (*DispatchFn)();

struct DispatchTable {
    DispatchFn entries[11][11];

    inline void set(int mask, int a, int b, DispatchFn fn) {
        int req = (1 << a) | (1 << b);
        if ((mask & req) == req) {
            entries[a][b] = fn;
        }
    }

    inline void setSymmetric(int mask, int a, int b, DispatchFn fnAB, DispatchFn fnBA) {
        set(mask, a, b, fnAB);
        set(mask, b, a, fnBA);
    }
};

static __forceinline void SetCastBlock(int shapeMask, DispatchTable& table, int col, DispatchFn fnPair1, DispatchFn fnCol) {
    int bit = 1 << col;
    if (shapeMask & bit) {
        for (int i = 0; i < 10; ++i) {
            if (i == 1) {
                table.set(shapeMask, col, 1, fnPair1);
            }
            table.set(shapeMask, i, col, fnCol);
        }
    }
}

// Initializes the 11x11 Havok shape-cast dispatch table from the enabled shape type bitmask.
// src: reasoned name
void InitializeCastShapeFunctions(int shapeMask, DispatchTable& table) {
    for (int i = 0; i < 11; ++i) {
        for (int j = 0; j < 11; ++j) {
            table.set(-1, i, j, notImplementedShapeCast_Workshop);
        }
        table.set(-1, i, 0, nopShapeCast_Workshop);
        table.set(-1, 0, i, nopShapeCast_Workshop);
    }
    table.set(shapeMask, 1, 1, hknpCastShapeFuncs_castShapeConvex_Workshop);

    SetCastBlock(shapeMask, table, 6, hknpCastShapeFuncs_shapeCastFlipped_Workshop_4, hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_Workshop);
    SetCastBlock(shapeMask, table, 2, hknpCastShapeFuncs_shapeCastFlipped_Workshop, hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_Workshop);
    SetCastBlock(shapeMask, table, 3, hknpCastShapeFuncs_shapeCastFlipped_Workshop_3, hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_Workshop);
    SetCastBlock(shapeMask, table, 4, hknpCastShapeFuncs_shapeCastFlipped_Workshop_5, hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_Workshop);
    SetCastBlock(shapeMask, table, 5, hknpCastShapeFuncs_shapeCastFlipped_Workshop_2, hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_Workshop);

    for (int i = 0; i < 11; ++i) {
        table.setSymmetric(shapeMask, 8, i, unwrapMaskedShapeShapeCastFunc_0_Workshop, unwrapMaskedShapeShapeCastFunc_1_Workshop);
        table.setSymmetric(shapeMask, 7, i, unwrapLodShapeShapeCastFunc_0_Workshop, unwrapLodShapeShapeCastFunc_1_Workshop);
        table.setSymmetric(shapeMask, 9, i, unwrapScaledConvexShapeShapeCastFunc_0_Workshop, unwrapScaledConvexShapeShapeCastFunc_1_Workshop);
    }
    table.set(shapeMask, 8, 8, unwrapMaskedShapeShapeCastFunc_2_Workshop);
    table.set(shapeMask, 7, 7, unwrapLodShapeShapeCastFunc_2_Workshop);
    table.set(shapeMask, 9, 9, unwrapScaledConvexShapeShapeCastFunc_2_Workshop);
}
}   // namespace ns_initializeShapeCast_Workshop

// @f4 0x140250dd0
namespace ns_initializeUnwrapClosestPointsFunctions_Workshop {
class hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ClosestPointsHandler)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*);

void unwrapMaskedShapeClosestPointsFunc_0_Workshop(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_1_Workshop(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_0_Workshop(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_1_Workshop(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_0_Workshop(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_1_Workshop(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_2_Workshop(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_2_Workshop(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_2_Workshop(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsHandler>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ClosestPointsHandler func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x140250dd0
void _initializeUnwrapClosestPointsHandlertions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsHandler>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, unwrapMaskedShapeClosestPointsFunc_0_Workshop);
        SetPairFunction(dispatchTable, shapeMask, i, 8, unwrapMaskedShapeClosestPointsFunc_1_Workshop);
        SetPairFunction(dispatchTable, shapeMask, 7, i, unwrapLodShapeClosestPointsFunc_0_Workshop);
        SetPairFunction(dispatchTable, shapeMask, i, 7, unwrapLodShapeClosestPointsFunc_1_Workshop);
        SetPairFunction(dispatchTable, shapeMask, 9, i, unwrapScaledConvexShapeClosestPointsFunc_0_Workshop);
        SetPairFunction(dispatchTable, shapeMask, i, 9, unwrapScaledConvexShapeClosestPointsFunc_1_Workshop);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, unwrapMaskedShapeClosestPointsFunc_2_Workshop);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, unwrapLodShapeClosestPointsFunc_2_Workshop);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, unwrapScaledConvexShapeClosestPointsFunc_2_Workshop);
}
}
}   // namespace ns_initializeUnwrapClosestPointsFunctions_Workshop

// @f4 0x140250f00
namespace ns_initializeUnwrapShapeCastFunctions_Workshop {
class hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

void unwrapMaskedShapeShapeCastFunc_0_Workshop(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_1_Workshop(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_0_Workshop(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_1_Workshop(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_0_Workshop(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_1_Workshop(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_2_Workshop(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_2_Workshop(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_2_Workshop(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ShapeCastFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x140250f00
void _initializeUnwrapShapeCastFunctions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, unwrapMaskedShapeShapeCastFunc_0_Workshop);
        SetPairFunction(dispatchTable, shapeMask, i, 8, unwrapMaskedShapeShapeCastFunc_1_Workshop);
        SetPairFunction(dispatchTable, shapeMask, 7, i, unwrapLodShapeShapeCastFunc_0_Workshop);
        SetPairFunction(dispatchTable, shapeMask, i, 7, unwrapLodShapeShapeCastFunc_1_Workshop);
        SetPairFunction(dispatchTable, shapeMask, 9, i, unwrapScaledConvexShapeShapeCastFunc_0_Workshop);
        SetPairFunction(dispatchTable, shapeMask, i, 9, unwrapScaledConvexShapeShapeCastFunc_1_Workshop);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, unwrapMaskedShapeShapeCastFunc_2_Workshop);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, unwrapLodShapeShapeCastFunc_2_Workshop);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, unwrapScaledConvexShapeShapeCastFunc_2_Workshop);
}
}
}   // namespace ns_initializeUnwrapShapeCastFunctions_Workshop
