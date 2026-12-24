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
