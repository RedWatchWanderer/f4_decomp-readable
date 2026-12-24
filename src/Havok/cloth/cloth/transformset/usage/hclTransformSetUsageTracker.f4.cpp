// Functions of Havok/cloth/cloth/transformset/usage/hclTransformSetUsageTracker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141fb13c0
namespace ns_hclTransformSetUsageTracker_trackClothDataTransformSetUsage {
// The container heap allocator's static instance is not in the symbol map, so the arrays reach it through its placeholder.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hclTransformSetUsageTracker;
struct hclTransformSetUsage;

class hclOperator
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void fillUsage(hclTransformSetUsageTracker& tracker) const;
};

struct hclTransformSetUsage
{
    struct TransformTracker
    {
        ~TransformTracker();
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
    };
};

struct hclUsedTransformSet
{
    int transformSetIndex;
    int pad04;
    hclTransformSetUsage usage;
    uint8_t tail00;
    uint8_t tail01;
    uint8_t tail02;
    uint8_t tail03;
    uint8_t tail04;
    uint8_t tail05;
    uint8_t tail06;
    uint8_t tail07;
    uint8_t tail08;
    uint8_t tail09;
    uint8_t tail0a;
    uint8_t tail0b;
    uint8_t tail0c;
    uint8_t tail0d;
    uint8_t tail0e;
    uint8_t tail0f;
    uint8_t tail10;
    uint8_t tail11;
    uint8_t tail12;
    uint8_t tail13;
    uint8_t tail14;
    uint8_t tail15;
    uint8_t tail16;
};

struct hclClothState
{
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    hkArray<int, ContainerHeap> m_usedOperators;
    uint64_t unk28;
    uint64_t unk30;
    hkArray<hclUsedTransformSet, ContainerHeap> m_usedTransformSets;
};

class hclClothData
{
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    hkArray<hclOperator*, ContainerHeap> m_operators;
    hkArray<hclClothState*, ContainerHeap> m_clothStateDatas;
};

class hclTransformSetUsageTracker
{
public:
    struct ComponentTransformTrackers
    {
        hclTransformSetUsage::TransformTracker m_trackers[2];
    };

    static void trackClothDataTransformSetUsage(hclClothData* clothData);

protected:
    hclTransformSetUsageTracker(const hclClothData* clothData);
    void getTransformSetUsageResult(unsigned int transformSetIndex, hclTransformSetUsage& usage) const;

    const hclClothData* m_clothData;
    hkArray<ComponentTransformTrackers, ContainerHeap> m_transformSetTransformUsage;
};

// src: PC_PDB_2019 0x141fb13c0
void hclTransformSetUsageTracker::trackClothDataTransformSetUsage(hclClothData* clothData)
{
    for (int s = 0; s < clothData->m_clothStateDatas.getSize(); ++s)
    {
        hclClothState* state = clothData->m_clothStateDatas[s];
        hclTransformSetUsageTracker tracker(clothData);
        for (int i = 0; i < state->m_usedOperators.getSize(); ++i)
        {
            clothData->m_operators[state->m_usedOperators[i]]->fillUsage(tracker);
        }
        for (int i = 0; i < state->m_usedTransformSets.getSize(); ++i)
        {
            hclUsedTransformSet& u = state->m_usedTransformSets[i];
            tracker.getTransformSetUsageResult(u.transformSetIndex, u.usage);
        }
    }
}
}   // namespace ns_hclTransformSetUsageTracker_trackClothDataTransformSetUsage

// @f4 0x141fb1c20
namespace ns_hkArrayUtil_destruct_hclTransformSetUsageTracker {
struct Half_hclTransformSetUsage_TransformTracker_dtor
{
    ~Half_hclTransformSetUsage_TransformTracker_dtor();
    char data[0x48];
};

// An element holding two halves, destroyed last to first.
struct Pair
{
    Half_hclTransformSetUsage_TransformTracker_dtor halves[2];
};

// Destroys count elements in reverse order.
void hkArrayUtil_destruct_hclTransformSetUsageTracker(Pair* elements, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; --i)
        elements[i].~Pair();
}
}   // namespace ns_hkArrayUtil_destruct_hclTransformSetUsageTracker

// @f4 0x141fb1e40
namespace ns_hclTransformSetUsageTracker_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int size);
    virtual void BlockFree(void* block, int size);
    virtual void* BufAlloc(int& size);
    virtual void BufFree(void* buffer, int size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Part
{
    uint8_t unk00[0x48];

    ~Part() { hclTransformSetUsage_TransformTracker_dtor(); }
    void hclTransformSetUsage_TransformTracker_dtor();
};

struct PartPair
{
    Part parts[2];

};

struct PartPairArray
{
    PartPair* data;
    int size;
    int capacityAndFlags;
};

struct PartOwner
{
    void* unk00;
    PartPairArray pairs;

    void hclTransformSetUsageTracker_dtor();
};

void PartOwner::hclTransformSetUsageTracker_dtor()
{
    PartPair* items = pairs.data;
    for (int i = pairs.size - 1; i >= 0; --i)
        items[i].~PartPair();
    pairs.size = 0;
    if (pairs.capacityAndFlags >= 0)
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->BufFree(pairs.data, (pairs.capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(PartPair)));
    }
    pairs.data = 0;
    pairs.capacityAndFlags = 0x80000000;
}
}   // namespace ns_hclTransformSetUsageTracker_dtor
