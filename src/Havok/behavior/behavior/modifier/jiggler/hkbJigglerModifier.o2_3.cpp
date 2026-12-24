// Functions of Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ee5bc0
namespace ns_hkbJigglerModifier_ctor_void {
struct hkContainerHeapAllocator;

template <typename T>
class hkArrayBase {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
};

template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    hkEnum(ENUM e) { m_storage = static_cast<STORAGE>(e); }

    STORAGE m_storage;
};

class hkBool {
public:
    hkBool(bool b) { m_bool = static_cast<char>(b); }

    char m_bool;
};

struct hkVector4f {
    float v[4];
};

enum hkbNodeType {
    HKB_NODE_TYPE_JIGGLER_MODIFIER = 0x60,
};

class hkbBehaviorGraph;

class hkbNode {
public:
    hkbNode(hkbNodeType nodeType);
    virtual ~hkbNode();
    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const = 0;

    char m_bindableAndNode[0x48];
};

class hkbModifier : public hkbNode {
public:
    hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}

    hkBool m_enable;
    char m_padModifier[7];
};

struct hkbJigglerGroup;

// src: PC_PDB_2019 (152 bytes)
class hkbJigglerModifier : public hkbModifier {
public:
    enum JiggleCoordinates {
        JIGGLE_IN_WORLD_COORDINATES = 0,
        JIGGLE_IN_MODEL_COORDINATES = 1,
    };

    hkbJigglerModifier();

    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const;

    hkArray<hkbJigglerGroup*, hkContainerHeapAllocator> m_jigglerGroups;
    hkEnum<JiggleCoordinates, signed char> m_jiggleCoordinates;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_currentVelocitiesWS;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_currentPositions;
    float m_timeStep;
    hkBool m_initNextModify;
};

// src: PC_PDB_2019 0x141ee5bc0
hkbJigglerModifier::hkbJigglerModifier()
    : hkbModifier(HKB_NODE_TYPE_JIGGLER_MODIFIER)
    , m_jiggleCoordinates(JIGGLE_IN_WORLD_COORDINATES)
    , m_timeStep(0.0f)
    , m_initNextModify(false)
{
}
}   // namespace ns_hkbJigglerModifier_ctor_void

// @f4 0x141ee5f40
namespace ns_hkbJigglerModifier_collectBindables {
struct Visitor {
    virtual void unk00(void* target);
};

struct Element {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(Visitor* visitor);
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Element** elements;
    int32_t count;
};

void hkbJigglerModifier_collectBindables(Container* container, Visitor* visitor)
{
    visitor->unk00(container);

    int64_t count = container->count;
    for (int64_t i = 0; i < count; ++i) {
        container->elements[i]->unk20(visitor);
    }
}
}   // namespace ns_hkbJigglerModifier_collectBindables

// @f4 0x141ee5fb0
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbJigglerModifier_activate {
#define g_vectorfConstants g_vectorfConstants_2

class hkbContext;

class hkbBoneIndexArray
{
public:
    char m_pad[0x30];
    hkArray<hkInt16> m_boneIndices;
};

class hkbJigglerGroup
{
public:
    char m_pad[0x30];
    hkbBoneIndexArray* m_boneIndices;
};

class hkbJigglerModifier
{
public:
    virtual void activate(const hkbContext& context);

    char m_pad0[0x58 - 8];
    hkArray<hkbJigglerGroup*> m_jigglerGroups;
    char m_pad1[0x70 - 0x68];
    hkArray<hkVector4f> m_currentVelocitiesWS;
    hkArray<hkVector4f> m_currentPositions;
    float m_timeStep;
    hkBool m_initNextModify;
};

// src: PC_PDB_2019 0x141ee5fb0
void hkbJigglerModifier::activate(const hkbContext& context)
{
    int numBones = 0;
    for (int i = 0; i < m_jigglerGroups.getSize(); i++)
    {
        const hkbBoneIndexArray* boneIndices = m_jigglerGroups[i]->m_boneIndices;
        numBones += !boneIndices ? 0 : boneIndices->m_boneIndices.getSize();
    }

    m_currentVelocitiesWS.setSize(0);
    m_currentVelocitiesWS.reserveExactly(numBones);
    m_currentVelocitiesWS.setSize(numBones, hkVector4f::getZero());
    m_currentPositions.reserveExactly(numBones);
    m_currentPositions.setSize(numBones);
    m_timeStep = 0.0f;
    m_initNextModify = true;
}
}   // namespace ns_hkbJigglerModifier_activate
#pragma pop_macro("g_vectorfConstants")
