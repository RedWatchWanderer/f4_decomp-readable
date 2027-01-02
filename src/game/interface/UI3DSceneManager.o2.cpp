// Functions of game/interface/UI3DSceneManager in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <cstring>
#include "BSSpinLock.h"
#include <math.h>
#include "Setting.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "types/ImageSpaceModifierInstance.h"
#include "BSTArray.inl"

// @f4 0x1412b5fd0  game/interface/UI3DSceneManager.cpp:571
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);

uint8_t* InitializeFieldsFromArgumentAt18And0And8And10(uint8_t* ptr, uint8_t val);

class UI3DSceneManager;
extern UI3DSceneManager* BSTSingletonSDMBase_pinstanceS_UI3DSceneManager;

struct SpinLockInit : public BSSpinLock {
    SpinLockInit() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct ArrWrap {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    ArrWrap() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct Sub100 {
    uint8_t data[0x20];
    Sub100() {
        InitializeFieldsFromArgumentAt18And0And8And10(data, 0);
    }
};

struct SingletonBase {
    SingletonBase() {
        BSTSingletonSDMBase_pinstanceS_UI3DSceneManager = reinterpret_cast<UI3DSceneManager*>(this);
    }
    uint64_t pad00;
    uint64_t pad08;
};

class UI3DSceneManager : public SingletonBase {
public:
    UI3DSceneManager();
    uint64_t sp3dInterfaceAccum_m_pObject;
    uint64_t spUICamera_m_pObject;
    SpinLockInit ScenegraphLock;
    uint64_t pad28;
    uint64_t pSchemeParentNodesA[8];
    ArrWrap LightingSchemes;
    uint64_t pad88;
    ArrWrap LightSchemeStackA;
    ArrWrap ImageSpaceMods;
    uint8_t padC0[0x40];
    Sub100 sub100;

protected:
    void InitLightingSchemes();
};

UI3DSceneManager::UI3DSceneManager()
    : SingletonBase()
    , sp3dInterfaceAccum_m_pObject(0)
    , spUICamera_m_pObject(0)
    , ScenegraphLock()
    , LightingSchemes()
    , LightSchemeStackA()
    , ImageSpaceMods()
    , sub100()
{
    std::memset(pSchemeParentNodesA, 0, sizeof(pSchemeParentNodesA));
    InitLightingSchemes();
}

// @f4 0x1412b7bf0  bscore/BSTArray.inl:584
template unsigned int BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>::Add(const NiPointer<ImageSpaceModifierInstance>&);

// @f4 0x1412b7c60  bscore/BSTArray.inl:584
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_Add(UInt32Array* array, const uint32_t* aValue)
{
	return array->PushBack(*aValue);
}

// @f4 0x1412b7cc0  bscore/BSTArray.inl:731
template unsigned int BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1412b7d00  bscore/BSTArray.inl:731
namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_AddUninitialized {
struct INTERFACE_LIGHT_SCHEME;  // INTERFACE_LIGHT_SCHEME

// BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>
struct INTERFACE_LIGHT_SCHEMEArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t INTERFACE_LIGHT_SCHEMEArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(INTERFACE_LIGHT_SCHEME) */);
}
}   // namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_AddUninitialized
