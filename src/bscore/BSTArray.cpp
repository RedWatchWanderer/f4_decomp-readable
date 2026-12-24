// Functions of bscore/BSTArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <cctype>
#include <ctype.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <stddef.h>

// @f4 0x141b10d00
namespace ns_BSTArrayBase_ctor {
struct Integer {
    int value;
};

Integer* BSTArrayBase_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace ns_BSTArrayBase_ctor

// @f4 0x141b10d10
namespace ns_BSTArrayBase_MoveItems {
void BSTArrayBase_MoveItems(uint64_t arg1, uint64_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
    static_cast<uint32_t>(memmove_s(reinterpret_cast<void*>((static_cast<uint64_t>((arg6 * arg3)) + arg2)), static_cast<size_t>((arg5 * arg6)), reinterpret_cast<const void*>((static_cast<uint64_t>((arg4 * arg6)) + arg2)), static_cast<size_t>((arg5 * arg6))));
    return;
}
}   // namespace ns_BSTArrayBase_MoveItems

// @f4 0x141b10d50
namespace ns_BSTArrayBase_InitialReserve {
class Arg1;

class Arg1
{

public:
	virtual unsigned char V0(unsigned int, unsigned int);
};

unsigned char BSTArrayBase_InitialReserve(void*, Arg1* apArg1, unsigned int auiArg2, unsigned int auiArg3)
{
	if ((unsigned int)auiArg2)
	{
	return apArg1->V0((unsigned int)auiArg2, (unsigned int)auiArg3);

	}
	return 1;
}
}   // namespace ns_BSTArrayBase_InitialReserve

// @f4 0x141b10d80
namespace ns_BSTArrayBase_AddUninitialized {
class DispatchInterface_60 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) = 0;
};
class DispatchInterface_38 {
public:

    virtual uint64_t Invoke(uint32_t, uint32_t) = 0;
};

uint32_t BSTArrayBase_AddUninitialized(uint64_t arg1, uint64_t arg2, uint32_t arg3, uint32_t arg4)
{
    const uint32_t value91 = *reinterpret_cast<const uint32_t*>(arg1);
    if (!(value91 >= arg3)) {
        *reinterpret_cast<uint32_t*>(arg1) = static_cast<uint32_t>(static_cast<uint64_t>(value91) + 0x1);
        return value91;
    } else {
        const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg2);
        if (!(arg3 != 0)) {
            const uint64_t callResult561 = reinterpret_cast<DispatchInterface_38*>(arg2)->Invoke(1, arg4);
            if (!(static_cast<uint8_t>(callResult561) == 0)) {
                *reinterpret_cast<uint32_t*>(arg1) = 1;
                return 0;
            } else {
                return (static_cast<uint32_t>(callResult561) | 0xffffffffu);
            }
        } else {
            const uint64_t callResult961 = reinterpret_cast<DispatchInterface_60*>(arg2)->Invoke(static_cast<uint32_t>(static_cast<uint64_t>(value91) + 0x1), value91, 0, 0, arg4);
            if (!(static_cast<uint8_t>(callResult961) == 0)) {
                *reinterpret_cast<uint32_t*>(arg1) = (*reinterpret_cast<const uint32_t*>(arg1) + 1);
                const uint32_t value1051 = *reinterpret_cast<const uint32_t*>(arg1);
                return (value1051 - 1);
            } else {
                return (static_cast<uint32_t>(callResult961) | 0xffffffffu);
            }
        }
    }
}
}   // namespace ns_BSTArrayBase_AddUninitialized

// @f4 0x141b10f40
namespace ns_BSTArrayBase_SetAllocSize {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* apArray, BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiAllocSize, uint32_t auiNewAllocSize, uint32_t auiElemSize)
{
    bool bResult = true;
    uint32_t uiSize = apArray->size;
    if (auiNewAllocSize < uiSize)
    {
        auiNewAllocSize = uiSize;
    }

    if (auiNewAllocSize != auiAllocSize)
    {
        if (auiNewAllocSize == 0)
        {
            arFunctor.Deallocate();
        }
        else if (auiNewAllocSize > auiAllocSize)
        {
            if (auiAllocSize == 0)
            {
                bResult = arFunctor.Allocate(auiNewAllocSize, auiElemSize);
            }
            else
            {
                bResult = arFunctor.Reallocate(auiNewAllocSize, uiSize, 0, 0, auiElemSize);
            }
        }
    }

    return bResult;
}
}   // namespace ns_BSTArrayBase_SetAllocSize

// @f4 0x141b10fc0
namespace ns_BSTArrayBase_dtor {
// Does nothing (an empty override or callback).
void BSTArrayBase_dtor()
{
}
}   // namespace ns_BSTArrayBase_dtor

// @f4 0x141b10fd0
namespace ns_BSTArrayHeapAllocator_ctor {
void** BSTArrayHeapAllocator_ctor(void** apThis)
{
	apThis[0] = 0;
	*reinterpret_cast<int*>(apThis + 1) = 0;
	return apThis;
}
}   // namespace ns_BSTArrayHeapAllocator_ctor

// @f4 0x141b10ff0
namespace ns_BSTArrayHeapAllocator_Allocate {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t count, uint32_t itemSize, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* data;
    uint32_t capacity;
};

extern "C" bool BSTArrayHeapAllocator_Allocate(Cls* self, uint32_t count, uint32_t itemSize)
{
    uint32_t cap = 4;
    if (count > cap) {
        cap = count;
    }
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* ptr = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, cap * itemSize, 0, false);
    self->data = ptr;
    if (ptr != nullptr) {
        self->capacity = cap;
    }
    return ptr != nullptr;
}
}   // namespace ns_BSTArrayHeapAllocator_Allocate

// @f4 0x141b111f0
namespace ns_BSTArrayHeapAllocator_Deallocate {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator)
{
    void* data = allocator->data;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
    allocator->data = 0;
    allocator->capacity = 0;
}
}   // namespace ns_BSTArrayHeapAllocator_Deallocate

// @f4 0x141b11250
namespace ns_BSTArrayHeapAllocator_dtor {
// Does nothing (an empty override or callback).
void BSTArrayHeapAllocator_dtor()
{
}
}   // namespace ns_BSTArrayHeapAllocator_dtor

// @f4 0x141b11260
namespace ns_BSTArrayInternal_SwapElements {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void*, size_t, const void*, size_t);

void BSTArrayInternal_SwapElements(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	memmove_s((void*)auiArg2, (unsigned int)auiArg3, (const void*)auiArg0, (unsigned int)auiArg3);
	memmove_s((void*)auiArg0, (unsigned int)auiArg3, (const void*)auiArg1, (unsigned int)auiArg3);
	memmove_s((void*)auiArg1, (unsigned int)auiArg3, (const void*)auiArg2, (unsigned int)auiArg3);
}
}   // namespace ns_BSTArrayInternal_SwapElements

// @f4 0x141b112d0
namespace ns_BSScrapArrayAllocator_Allocate {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t align);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* heap;
    void* data;
    uint32_t count;
};

extern "C" bool BSScrapArrayAllocator_Allocate(Cls* self, uint32_t count, uint32_t itemSize)
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    self->heap = heap;
    void* data = ScrapHeap_Allocate(heap, count * itemSize, 8);
    self->data = data;
    if (data != nullptr) {
        self->count = count;
        return true;
    }
    return false;
}
}   // namespace ns_BSScrapArrayAllocator_Allocate

// @f4 0x141b114b0
namespace ns_BSScrapArrayAllocator_Deallocate {
class ScrapHeap;

// Frees a block back to its scrap heap.
void ScrapHeap_Deallocate(ScrapHeap* pHeap, void* pBuffer);

// A scratch-pad array allocator that takes its blocks from a ScrapHeap.  src: PDB 1.10.155
struct BSScrapArrayAllocator {
    ScrapHeap* pScrapHeap;   // src: PDB 1.10.155
    void* pBuffer;           // src: PDB 1.10.155
    unsigned int uiAllocSize; // src: PDB 1.10.155

    void Deallocate();       // src: PDB 1.10.155
};

void BSScrapArrayAllocator::Deallocate()
{
    void* pBuffer = this->pBuffer;
    if (pBuffer != nullptr)
    {
        ScrapHeap_Deallocate(this->pScrapHeap, pBuffer);
        this->pBuffer = nullptr;
        this->pScrapHeap = nullptr;
        this->uiAllocSize = 0;
    }
    else
    {
        this->uiAllocSize = 0;
    }
}
}   // namespace ns_BSScrapArrayAllocator_Deallocate

// @f4 0x141b114f0
namespace ns_BSTAlignedHeapArrayAllocatorBase_ctor {
void** BSTAlignedHeapArrayAllocatorBase_ctor(void** apThis)
{
	apThis[0] = 0;
	*reinterpret_cast<int*>(apThis + 1) = 0;
	return apThis;
}
}   // namespace ns_BSTAlignedHeapArrayAllocatorBase_ctor

// @f4 0x141b11510
namespace ns_BSTAlignedHeapArrayAllocatorBase_Allocate {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint32_t, uint64_t, uint8_t);

bool BSTAlignedHeapArrayAllocatorBase_Allocate(int64_t *argument1,uint8_t argument2,uint32_t argument3,int argument4)

{
  int64_t value1;
  uint32_t value2;

  value2 = 4;
  if (4 < argument3) {
    value2 = argument3;
  }
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  value1 = MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint32_t)(value2 * argument4),(uint64_t)(argument2),(uint8_t)(1));
  *argument1 = value1;
  if (value1 != 0) {
    *(uint32_t *)(argument1 + 1) = value2;
  }
  return value1 != 0;
}
}   // namespace ns_BSTAlignedHeapArrayAllocatorBase_Allocate

// @f4 0x141b115a0
namespace ns_BSTAlignedHeapArrayAllocatorBase_Reallocate {
class MemoryManager {
public:
    void* Allocate(size_t aeSize, unsigned int aeAlignment, bool abAligned);
    void Deallocate(void* apMem, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apInitState);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

struct MemoryManagerAccess : MemoryManager {
    static __forceinline void Init() { UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); }
};

static __forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManagerAccess::Init();
    }
    return *(MemoryManager*)MemoryManager_Instance_cbuffer;
}

class BSTAlignedHeapArrayAllocatorBase {
public:
    bool Reallocate(unsigned char aucAlignment, unsigned int aiMinNewSizeInItems, unsigned int aiFrontCopyCount,
                    unsigned int aiShiftCount, unsigned int aiBackCopyCount, unsigned int aiElemSize);

    void* pBuffer;
    unsigned int iAllocSize;
};

// src: PC_PDB_2019 0x141b115a0
bool BSTAlignedHeapArrayAllocatorBase::Reallocate(unsigned char aucAlignment, unsigned int aiMinNewSizeInItems,
                                                   unsigned int aiFrontCopyCount, unsigned int aiShiftCount,
                                                   unsigned int aiBackCopyCount, unsigned int aiElemSize)
{
    unsigned int iNewSize = aiMinNewSizeInItems;
    if (iAllocSize * 2 > iNewSize)
        iNewSize = iAllocSize * 2;

    bool bSuccess;
    if (!pBuffer) {
        unsigned int iInitialSize = 4;
        if (iNewSize > iInitialSize)
            iInitialSize = iNewSize;
        pBuffer = GetMemoryManager().Allocate(iInitialSize * aiElemSize, aucAlignment, true);
        if (pBuffer)
            iAllocSize = iInitialSize;
        bSuccess = pBuffer != 0;
    } else {
        char* pNewBuffer = (char*)GetMemoryManager().Allocate(iNewSize * aiElemSize, aucAlignment, true);
        bSuccess = pNewBuffer != 0;
        if (bSuccess) {
            if (aiFrontCopyCount)
                memmove_s(pNewBuffer, aiFrontCopyCount * aiElemSize, pBuffer, aiFrontCopyCount * aiElemSize);
            if (aiBackCopyCount)
                memmove_s(pNewBuffer + (aiFrontCopyCount + aiShiftCount) * aiElemSize, aiBackCopyCount * aiElemSize,
                          (char*)pBuffer + aiFrontCopyCount * aiElemSize, aiBackCopyCount * aiElemSize);
            void* pOldBuffer = pBuffer;
            if (pOldBuffer)
                GetMemoryManager().Deallocate(pOldBuffer, true);
            pBuffer = pNewBuffer;
            iAllocSize = iNewSize;
        }
    }
    return bSuccess;
}
}   // namespace ns_BSTAlignedHeapArrayAllocatorBase_Reallocate

// @f4 0x141b11720
namespace ns_BSTAlignedHeapArrayAllocatorBase_Deallocate {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void BSTAlignedHeapArrayAllocatorBase_Deallocate(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v0, true);
	apThis->u0 = 0;
	apThis->u8 = 0;
	return;
	}
	apThis->u0 = 0;
	apThis->u8 = 0;
}
}   // namespace ns_BSTAlignedHeapArrayAllocatorBase_Deallocate

// @f4 0x141b11790
namespace ns_BSTAlignedHeapArrayAllocatorBase_dtor {
// Does nothing (an empty override or callback).
void BSTAlignedHeapArrayAllocatorBase_dtor()
{
}
}   // namespace ns_BSTAlignedHeapArrayAllocatorBase_dtor

// @f4 0x141b117a0
namespace ns_BSTAlignedScrapArrayAllocatorBase_ctor {
extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Result {
    void* heap;
    void* unk08;
    uint32_t unk10;
};

extern "C" Result* BSTAlignedScrapArrayAllocatorBase_ctor(Result* self)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    self->heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    self->unk08 = nullptr;
    self->unk10 = 0;
    return self;
}
}   // namespace ns_BSTAlignedScrapArrayAllocatorBase_ctor

// @f4 0x141b117f0
namespace ns_BSTAlignedScrapArrayAllocatorBase_Allocate {
uint64_t ScrapHeap_Allocate(uint64_t, uint64_t, uint64_t);

bool BSTAlignedScrapArrayAllocatorBase_Allocate(uint64_t *argument1,uint8_t argument2,uint32_t argument3,int argument4)

{

  int64_t value1;

  uint32_t value2;

  value2 = 4;

  if (4 < argument3) {

    value2 = argument3;

  }

  value1 = ScrapHeap_Allocate((uint64_t)(*argument1),(uint64_t)(value2 * argument4),(uint64_t)(argument2));

  argument1[1] = value1;

  if (value1 != 0) {

    *(uint32_t *)(argument1 + 2) = value2;

  }

  return value1 != 0;

}
}   // namespace ns_BSTAlignedScrapArrayAllocatorBase_Allocate

// @f4 0x141b11850
namespace ns_BSTAlignedScrapArrayAllocatorBase_Reallocate {
extern "C" {
__declspec(dllimport) int __cdecl memmove_s(void* dest, size_t numberOfElements, const void* src, size_t count);
void* ScrapHeap_Allocate(void*, size_t, size_t);
void ScrapHeap_Deallocate(void*, void*);
}

struct ScrapAlloc {
    void* heap;
    void* data;
    uint32_t capacity;
};

extern "C" bool BSTAlignedScrapArrayAllocatorBase_Reallocate(ScrapAlloc* self, uint8_t align, uint32_t minCap, uint32_t frontCount, uint32_t gapCount, uint32_t backCount, uint32_t elemSize) {
    uint32_t doubled = 2 * self->capacity;
    uint32_t newCap = (doubled > minCap) ? doubled : minCap;
    bool result;

    if (!self->data) {
        uint32_t allocCap = (newCap > 4) ? newCap : 4;
        self->data = ScrapHeap_Allocate(self->heap, allocCap * elemSize, align);
        if (self->data) {
            self->capacity = allocCap;
        }
        result = (self->data != 0);
    } else {
        void* newData = ScrapHeap_Allocate(self->heap, newCap * elemSize, align);
        result = (newData != 0);
        if (result) {
            if (frontCount) {
                uint32_t bytes = frontCount * elemSize;
                memmove_s(newData, bytes, self->data, bytes);
            }
            if (backCount) {
                uint32_t bytes = backCount * elemSize;
                memmove_s((char*)newData + (frontCount + gapCount) * elemSize, bytes, (char*)self->data + frontCount * elemSize, bytes);
            }
            ScrapHeap_Deallocate(self->heap, self->data);
            self->data = newData;
            self->capacity = newCap;
        }
    }
    return result;
}
}   // namespace ns_BSTAlignedScrapArrayAllocatorBase_Reallocate

// @f4 0x141b11960
namespace ns_BSTAlignedScrapArrayAllocatorBase_Deallocate {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};

void ScrapHeap_Deallocate(unsigned __int64, unsigned __int64);

void BSTAlignedScrapArrayAllocatorBase_Deallocate(Object* apThis)
{
	ScrapHeap_Deallocate(apThis->u0, apThis->u8);
	apThis->u8 = 0;
	apThis->u10 = 0;
}
}   // namespace ns_BSTAlignedScrapArrayAllocatorBase_Deallocate

// @f4 0x141b11990
namespace ns_BSTAlignedScrapArrayAllocatorBase_dtor {
// Does nothing (an empty override or callback).
void BSTAlignedScrapArrayAllocatorBase_dtor()
{
}
}   // namespace ns_BSTAlignedScrapArrayAllocatorBase_dtor
