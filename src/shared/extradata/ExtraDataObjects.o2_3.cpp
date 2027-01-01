// Functions of shared/extradata/ExtraDataObjects in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include "BSScrapArray.h"
#include "BSTArray.inl"
#include "BSFixedString.h"
#include "shared/BSTTuple.h"

// @f4 0x1400d8350  bscore/BSTArray.inl:584
template unsigned int BSTArray<bool, BSScrapArrayAllocator>::Add(const bool&);

// @f4 0x1400d83b0  bscore/BSTArray.inl:731
template unsigned int BSTArray<float, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1400d83f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSMagicShaderParticles {
struct BSMagicShaderParticles;  // BSMagicShaderParticles

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSMagicShaderParticles*, BSTSmallArrayHeapAllocator<40>>
struct BSMagicShaderParticlesPtrArraySmall40 : BSTSmallArrayHeapAllocator<40>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMagicShaderParticlesPtrArraySmall40::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSMagicShaderParticles*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSMagicShaderParticles

// @f4 0x1400d8430  bscore/BSTArray.inl:731
class DismemberedLimb;
template unsigned int BSTArray<DismemberedLimb*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1400d8470  bscore/BSTArray.inl:731
class bhkNPCollisionObject;
template unsigned int BSTArray<bhkNPCollisionObject*, BSScrapArrayAllocator>::AddUninitialized();

// @f4 0x1400d84b0  bscore/BSTArray.inl:731
class IKeywordFormBase;
template unsigned int BSTArray<IKeywordFormBase const*, BSScrapArrayAllocator>::AddUninitialized();

// @f4 0x1400d84f0  bscore/BSTArray.inl:731
class BGSKeyword;
template unsigned int BSTArray<BSTTuple<BGSKeyword const*,bool>, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1400d8530  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint

// @f4 0x1400d8570  bscore/BSTArray.inl:731
class TESForm;
template unsigned int BSTArray<BSTTuple<BSFixedString,TESForm*>, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1400d85b0  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSTTuple<BSFixedString,BSFixedString>, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1400d85f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BreakableFXManager {
struct ActiveFX {
    uint64_t f[5];   // size 0x28
};
}   // namespace ns_BSTArray_AddUninitialized_BreakableFXManager
template unsigned int BSTArray<ns_BSTArray_AddUninitialized_BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1400d8630  bscore/BSTArray.inl:731
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_AddUninitialized {
struct FACTION_RANK {
    uint64_t f[2];   // size 0x10
};
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_AddUninitialized
template unsigned int BSTArray<ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_AddUninitialized::FACTION_RANK, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1400d8670  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ExtraGuardedRefData {
struct GuardInfo {
    uint64_t f[3];   // size 0x18
};
}   // namespace ns_BSTArray_AddUninitialized_ExtraGuardedRefData
template unsigned int BSTArray<ns_BSTArray_AddUninitialized_ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1400d86b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ExtraLinkedRef {
struct ExtraLinkedRef_LinkedRef;  // ExtraLinkedRef::LinkedRef

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>
struct ExtraLinkedRef_LinkedRefArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ExtraLinkedRef_LinkedRefArraySmall16::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(ExtraLinkedRef::LinkedRef) */);
}
}   // namespace ns_BSTArray_AddUninitialized_ExtraLinkedRef

// @f4 0x1400d86f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_AddUninitialized {
struct MarkerUsedData {
    uint32_t f[3];   // size 0xc
};
}   // namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_AddUninitialized
template unsigned int BSTArray<ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_AddUninitialized::MarkerUsedData, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1400d8730  bscore/BSTArray.inl:731
namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_AddUninitialized {
struct SubGraphData;  // SubGraphData

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112>>
struct SubGraphDataArraySmall112 : BSTSmallArrayHeapAllocator<112>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SubGraphDataArraySmall112::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 112  /* sizeof(SubGraphData) */);
}
}   // namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_AddUninitialized

// @f4 0x1400d8770  bscore/BSTArray.inl:731
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_AddUninitialized {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_AddUninitialized(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_AddUninitialized

// @f4 0x1400d87b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_AddUninitialized {
struct BSStaticStringT260;  // BSStaticStringT<260>
class ScrapHeap;

// BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>
struct BSStaticStringT260ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSStaticStringT260ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 280  /* sizeof(BSStaticStringT<260>) */);
}
}   // namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1400d87f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_AddUninitialized {
struct AITimeStamp {
    uint32_t f[1];   // size 0x4
};
}   // namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_AddUninitialized
template unsigned int BSTArray<ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_AddUninitialized::AITimeStamp, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1400d8830  bscore/BSTArray.inl:731
template unsigned int BSTArray<bool, BSScrapArrayAllocator>::AddUninitialized();
