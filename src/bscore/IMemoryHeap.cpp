// Functions of bscore/IMemoryHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "shared/DispatchObject.h"

// @f4 0x141b1e0b0
extern const char IMemoryHeap_vftable[];
void IMemoryStore_dtor(DispatchObject* self);

void IMemoryHeap_dtor(DispatchObject* self)
{
    self->dispatch = IMemoryHeap_vftable;
    IMemoryStore_dtor(self);
}

// @f4 0x141b1e0d0
namespace ns_IMemoryHeap_AllocateAlignImpl {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8(unsigned __int64, unsigned int);
};

void IMemoryHeap_AllocateAlignImpl(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->V8(auiArg1, 0);
}
}   // namespace ns_IMemoryHeap_AllocateAlignImpl

// @f4 0x141b1e0e0
namespace ns_IMemoryHeap_DeallocateAlignImpl {
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void* Slot09(void* value, void* extra);
};

// src: reasoned; vtable slot 9 with the value the argument points to and null. Name unknown.
void* IMemoryHeap_DeallocateAlignImpl(Target* target, void* const* value)
{
    return target->Slot09(*value, 0);
}
}   // namespace ns_IMemoryHeap_DeallocateAlignImpl

// @f4 0x141b1e100
namespace ns_IMemoryHeap_ContainsBlockImpl {
// src: PC_PDB_2019 0x141b1e100
// Unidentified virtual members are numbered by slot.
class IMemoryStore
{
    virtual void Slot0() = 0;
    virtual void Size() = 0;
    virtual void GetMemoryStats() = 0;
    virtual bool ContainsBlockImpl(void const* apBlock) const = 0;
};

class IMemoryHeap : public IMemoryStore
{
    virtual bool ContainsBlockImpl(void const* apBlock) const override;
    virtual void AllocateAlignImpl() = 0;
    virtual void DeallocateAlignImpl() = 0;
    virtual void TryAllocateImpl() = 0;
    virtual void GetName() = 0;
    virtual void Allocate() = 0;
    virtual void Deallocate() = 0;

    // src: reasoned from the heap membership query
    virtual bool PointerInHeap(void const* apBlock) const = 0;
};

// src: PC_PDB_2019 0x141b1e100
bool IMemoryHeap::ContainsBlockImpl(void const* apBlock) const
{
    return PointerInHeap(apBlock);
}
}   // namespace ns_IMemoryHeap_ContainsBlockImpl
