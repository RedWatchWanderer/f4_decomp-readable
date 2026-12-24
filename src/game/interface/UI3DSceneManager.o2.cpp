// Functions of game/interface/UI3DSceneManager in the original source (src: PDB 1.10.155).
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

// @f4 0x1412b5fd0
namespace ns_UI3DSceneManager_ctor {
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
    uint64_t unk10;
    uint64_t unk18;
    SpinLockInit lock20;
    uint64_t pad28;
    uint64_t arr30[8];
    ArrWrap arr70;
    uint64_t pad88;
    ArrWrap arr90;
    ArrWrap arrA8;
    uint8_t padC0[0x40];
    Sub100 sub100;

protected:
    void InitLightingSchemes();
};

UI3DSceneManager::UI3DSceneManager()
    : SingletonBase()
    , unk10(0)
    , unk18(0)
    , lock20()
    , arr70()
    , arr90()
    , arrA8()
    , sub100()
{
    std::memset(arr30, 0, sizeof(arr30));
    InitLightingSchemes();
}
}   // namespace ns_UI3DSceneManager_ctor

// @f4 0x1412b7bf0
namespace ns_BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_Add {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class ImageSpaceModifierInstance : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>
struct ImageSpaceModifierInstanceNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<ImageSpaceModifierInstance>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t ImageSpaceModifierInstanceNiPtrArray::Add(const NiPointer<ImageSpaceModifierInstance>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<ImageSpaceModifierInstance>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<ImageSpaceModifierInstance>*>(data)[index]) NiPointer<ImageSpaceModifierInstance>(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_ImageSpaceModifierInstance_BSTArrayHeapAllocator_Add

// @f4 0x1412b7c60
namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_Add {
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
uint32_t BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_Add(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace ns_BSTArray_INTERFACE_LIGHT_SCHEME_BSTArrayHeapAllocator_Add

// @f4 0x1412b7cc0
namespace ns_BSTArray_AddUninitialized_ImageSpaceModifierInstance {
struct NiPointerImageSpaceModifierInstance;  // NiPointer<ImageSpaceModifierInstance>

// BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>
struct NiPointerImageSpaceModifierInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerImageSpaceModifierInstanceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<ImageSpaceModifierInstance>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_ImageSpaceModifierInstance

// @f4 0x1412b7d00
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
