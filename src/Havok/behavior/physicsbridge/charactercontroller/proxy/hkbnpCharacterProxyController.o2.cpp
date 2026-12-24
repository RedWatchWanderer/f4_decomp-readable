// Functions of Havok/behavior/physicsbridge/charactercontroller/proxy/hkbnpCharacterProxyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x1419c0010
namespace ns_hknpCharacterProxy_checkSupport {
struct Hit
{
    __m128 unk00;
    __m128 unk10;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint16_t unk2c;
    uint16_t unk2e;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint32_t unk40;
    uint16_t unk44;
    uint16_t unk46;
    uint32_t unk48;
    uint32_t unk4c;
    uint64_t unk50;
    uint64_t unk58;
};

struct hknpAllHitsCollector
{
    void* vptr;
    uint32_t unk08;
    uint32_t unk0c;
    __m128 filter;
    Hit* hits;
    uint32_t size;
    uint32_t capacity;
};

struct Allocator
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t byteCount);
};

extern __m128 g_vectorfConstants_34_m128_f32_0;
extern uint8_t hknpAllHitsCollector_vftable[];
extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hknpCharacterProxy_checkSupportWithCollector(void* arg1, void* arg2, void* arg3, hknpAllHitsCollector* collector);

static inline Allocator* GlobalAllocator()
{
    return reinterpret_cast<Allocator*>(hkContainerHeapAllocator_s_alloc);
}

void hknpCharacterProxy_checkSupport(void* arg1, void* arg2, void* arg3)
{
    hknpAllHitsCollector collector;
    Hit hits[10];
    void** vptrSlot = &collector.vptr;

    collector.hits = hits;
    collector.capacity = 0x8000000a;
    collector.unk08 = 0;
    *vptrSlot = hknpAllHitsCollector_vftable;

    const __m128 zero = _mm_setzero_ps();
    Hit* current = hits;
    int count = 9;
    do {
        --count;
        current->unk58 = 0;
        current->unk00 = zero;
        current->unk10 = zero;
        current->unk20 = 0x7f7fffee;
        current->unk28 = 0x7fffffff;
        current->unk30 = 0xffffffff;
        current->unk2c = 0xffff;
        current->unk34 = 0;
        current->unk38 = 0;
        current->unk40 = 0x7fffffff;
        current->unk48 = 0xffffffff;
        current->unk44 = 0xffff;
        current->unk4c = 0;
        current->unk50 = 0;
        ++current;
    } while (count >= 0);

    collector.filter = g_vectorfConstants_34_m128_f32_0;
    collector.size = 0;
    hknpCharacterProxy_checkSupportWithCollector(arg1, arg2, arg3, &collector);

    uint32_t capacity = collector.capacity;
    *vptrSlot = hknpAllHitsCollector_vftable;
    collector.size = 0;
    collector.filter = g_vectorfConstants_34_m128_f32_0;

    if ((int)capacity >= 0)
        GlobalAllocator()->Free(collector.hits, (capacity & 0x3fffffff) * 96);
}
}   // namespace ns_hknpCharacterProxy_checkSupport

// @f4 0x1419c0380
namespace ns_hkRefPtr_hknpCharacterProxy_setAndDontIncrementRefCount {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1419c0380
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hknpCharacterProxy_setAndDontIncrementRefCount
