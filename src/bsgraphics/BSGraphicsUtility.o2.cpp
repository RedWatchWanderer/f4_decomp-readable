// Functions of bsgraphics/BSGraphicsUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <wchar.h>
#include "BSScrapArray.h"
#include <new>
#include <emmintrin.h>
#include "NiAVObject.h"

// @f4 0x141d2f3e0
namespace ns_NiParticlesData_SortData_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);

class ScrapHeap;


// BSTArrayBase with its out-of-line destructor (not declared in the shared header yet).
struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { BSTArrayBase_dtor(this); }
};

template <class T>
class BSScrapArray
{
public:
    ~BSScrapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBaseOwner base;
};

class NiParticlesData
{
public:
    struct SortData
    {
        ~SortData();

        float SortDir[4];
        BSScrapArray<unsigned short> usRenderOrderA;
        BSScrapArray<float> fDepthA;
    };
};

// src: PC_PDB_2019 0x141d2f3e0
NiParticlesData::SortData::~SortData()
{
}
}   // namespace ns_NiParticlesData_SortData_dtor

// @f4 0x141d2f7c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_AddUninitialized_BSGraphicsUtility {
// the game's functor, with its destructor
struct IAllocatorFunctor {
    virtual bool Allocate(uint32_t count, uint32_t itemSize) const = 0;
    virtual bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) const = 0;
    virtual void Deallocate() const = 0;
    virtual ~IAllocatorFunctor() {}
};
template <class Allocator> struct Functor : IAllocatorFunctor {
    Functor(Allocator* allocator) : allocator(allocator) {}
    bool Allocate(uint32_t count, uint32_t itemSize) const;
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) const;
    void Deallocate() const;
    Allocator* allocator;
};
// src: PC_PDB_2019 0x141d2f7c0 (BSGraphics/BSGraphicsUtility.cpp)
// BSTArray<NiAVObject const*, BSTArrayHeapAllocator>::AddUninitialized()



template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	unsigned int AddUninitialized()
	{
		Functor<A> functor(this);
		return BSTArrayBase::AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
	}
};

template unsigned int BSTArray<const NiAVObject*, BSTArrayHeapAllocator>::AddUninitialized();
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_AddUninitialized_BSGraphicsUtility

