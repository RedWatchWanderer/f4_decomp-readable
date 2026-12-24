// Functions of Havok/behavior/custom/generator/bscyclicblendtransition/BSCyclicBlendTransitionGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141f63b90
namespace ns_BSCyclicBlendTransitionGenerator_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    char pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    void* __restrict m78; // +0x78
    uint8_t pad80[0x10];
    void* m90; // +0x90
    unsigned int m98; // +0x98
    uint8_t pad9c[0x4];
    void* ma0; // +0xa0
    unsigned int ma8; // +0xa8
    uint8_t padac[0x4];
    void* mb0; // +0xb0
    unsigned int mb8; // +0xb8
    uint8_t padbc[0x4];
    void* mc0; // +0xc0
    unsigned int mc8; // +0xc8
    uint8_t padcc[0x4];
    void* md0; // +0xd0
    int md8; // +0xd8
    int mdc; // +0xdc
    unsigned char me0; // +0xe0
    uint8_t pade1[0x7];
    void* me8; // +0xe8
    int mf0; // +0xf0
    unsigned int mf4; // +0xf4
    void* mf8; // +0xf8
    int m100; // +0x100
    unsigned int m104; // +0x104
    void* m108; // +0x108
    unsigned char m110; // +0x110
};

extern unsigned char hkbGenerator_vftable[];
extern unsigned char BSCyclicBlendTransitionGenerator_vftable[];
void hkbGeneratorPartitionInfo_ctor_void(void*);
void hkbNode_ctor_hkbNodeType(void*, int);

void* BSCyclicBlendTransitionGenerator_ctor_void(Object* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, 0x10);
    apArg1->m0 = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor_void(&apArg1->m50);
    apArg1->m78 = 0;
    apArg1->m0 = BSCyclicBlendTransitionGenerator_vftable;
    apArg1->m90 = 0;
    (&apArg1->m98)[0] = 0xffffffff;
    apArg1->ma0 = 0;
    (&apArg1->ma8)[0] = 0xffffffff;
    apArg1->mb0 = 0;
    apArg1->mb8 = 0xffffffff;
    apArg1->mc0 = 0;
    apArg1->mc8 = 0xffffffff;
    apArg1->md0 = 0;
    apArg1->md8 = 0;
    apArg1->mdc = 0x3e4ccccd;
    apArg1->me0 = 0;
    apArg1->me8 = 0;
    apArg1->mf0 = 0;
    apArg1->mf4 = 0x80000000;
    apArg1->mf8 = 0;
    apArg1->m100 = 0;
    apArg1->m104 = 0x80000000;
    (&apArg1->m108)[0] = 0;
    apArg1->m110 = 0xff;
    return apArg1;
}
}   // namespace ns_BSCyclicBlendTransitionGenerator_ctor_void

// @f4 0x141f63d10
namespace ns_BSCyclicBlendTransitionGenerator_activate {
// src: PC_PDB_2019 0x141f63d10

class hkMemoryAllocator {};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void reserve(int n) {
        int cap = getCapacity();
        if (cap < n) {
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, n, sizeof(T));
        }
    }

    void setSize(int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = cap + cap;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, n < cap2 ? cap2 : n, sizeof(T));
        }
        m_size = n;
    }
};

struct LessThan {
    void* m_ptr;
};

namespace hkAlgorithm {
template <typename T, typename Cmp>
void bubbleSort(T* pArr, int count, Cmp cmp);
}

class hkbNode {
public:
    uint8_t m_unk00[0x43];
    uint8_t m_b43;
    uint8_t m_unk44[0x56];
    int16_t m_flags;
    uint8_t m_unk9C[4];
    void* m_unkA0;
    int m_count;
};

class hkbContext;

class hkbBehaviorGraph {
public:
    hkbNode* getOrCreateNodeClone(const hkbContext& context, hkbNode* node, bool reset);
};

class hkbCharacter {
public:
    uint8_t m_unk00[0x80];
    hkbBehaviorGraph* m_rootBehavior;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
};

class BSCyclicBlendTransitionGenerator {
public:
    virtual void activate(const hkbContext& context);

    uint8_t m_unk08[0x88];
    hkbNode* m_gen;
    uint8_t m_unk98[0x60];
    hkArray<int16_t> m_indices;
    uint8_t m_unk108[8];
    uint8_t m_b110;
};

void BSCyclicBlendTransitionGenerator::activate(const hkbContext& context) {
    m_b110 = 0;
    hkbBehaviorGraph* rootBeh = context.m_behavior ? context.m_behavior : context.m_character->m_rootBehavior;
    if (m_gen && rootBeh && m_gen->m_b43 == 3) {
        hkbNode* clone = rootBeh->getOrCreateNodeClone(context, m_gen, false);
        clone->m_flags &= ~0x10;
    }
    hkbNode* gen = m_gen;
    int count = gen->m_count;
    if (m_indices.m_size != count) {
        m_indices.reserve(count);
        m_indices.setSize(count);
        for (int16_t i = 0; i < count; ++i) {
            m_indices.m_data[i] = i;
        }
    }
    LessThan cmp;
    cmp.m_ptr = gen->m_unkA0;
    hkAlgorithm::bubbleSort(m_indices.m_data, count, cmp);
}
}   // namespace ns_BSCyclicBlendTransitionGenerator_activate

// @f4 0x141f63e50
namespace ns_BSCyclicBlendTransitionGenerator_deactivate {
// src: REASONED sets the field to the observed constant.
void SetByteAt110ToFF(uint8_t* fields) {
    fields[272] = 0xff;
}
}   // namespace ns_BSCyclicBlendTransitionGenerator_deactivate
