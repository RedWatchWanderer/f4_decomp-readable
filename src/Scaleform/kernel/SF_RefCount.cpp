// Functions of Scaleform/kernel/SF_RefCount in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <string.h>
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include "shared/RefCounted.h"
#include "types/Scaleform_MemoryHeap.h"

// @f4 0x14210ead0  Scaleform/kernel/SF_RefCount.cpp:33
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char Scaleform_RefCountImplCore_vftable[];
}

void Scaleform_RefCountImplCore_dtor(void* self)
{
    *(void**)self = Scaleform_RefCountImplCore_vftable;
}

// @f4 0x14210eae0  Scaleform/kernel/SF_RefCount.cpp:52
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char Scaleform_RefCountNTSImplCore_vftable[];
}

void Scaleform_RefCountNTSImplCore_dtor(void* self)
{
    *(void**)self = Scaleform_RefCountNTSImplCore_vftable;
}

// @f4 0x14210eaf0  Scaleform/kernel/SF_RefCount.cpp:107
namespace ns_Scaleform_RefCountWeakSupportImpl_dtor {
struct RefCountWeakSupportImpl;
struct WeakPtrProxy { int RefCount; char pad04[0x4]; RefCountWeakSupportImpl* pObject; };   // the members used here
struct RefCountWeakSupportImpl { char pad00[0x10]; WeakPtrProxy* pWeakProxy; };   // the members used here

extern uint8_t* Scaleform_RefCountNTSImplCore_vftable;
extern uint8_t Scaleform_RefCountWeakSupportImpl_vftable;
extern int64_t * Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountWeakSupportImpl_dtor(RefCountWeakSupportImpl* self)
{
    WeakPtrProxy* oldWeakProxy;

    *(uint8_t ***)self = (uint8_t **)(&Scaleform_RefCountWeakSupportImpl_vftable);
    if (self->pWeakProxy != 0) {
        self->pWeakProxy->pObject = nullptr;
        oldWeakProxy = self->pWeakProxy;
        oldWeakProxy->RefCount = oldWeakProxy->RefCount + -1;
        if (oldWeakProxy->RefCount == 0) {
            ((Scaleform::MemoryHeap *)Scaleform_Memory_pGlobalHeap)->Free(reinterpret_cast<int*>(oldWeakProxy));
            *(uint8_t ***)self = &Scaleform_RefCountNTSImplCore_vftable;
            return;
        }
    }
    *(uint8_t ***)self = &Scaleform_RefCountNTSImplCore_vftable;
    return;
}
}   // namespace ns_Scaleform_RefCountWeakSupportImpl_dtor

// @f4 0x14210eb50  Scaleform/kernel/sf_memory.h:238
namespace ns_Scaleform_NewOverrideBase_2_operator_new {
namespace Scaleform {

class SysAllocPaged;
// Where an object lives; operator new uses it to pick the owner's heap.  class key unknown (no RTTI)
struct MemAddressStub;

// The statistics tag of one allocation.  src: modding community (CommonLibF4)
struct AllocInfo {
    AllocInfo(uint32_t statId) : StatId(statId) {}

    uint32_t StatId;
};

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, uint64_t newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* owner, uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* owner, uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

// Gives a class operator new that allocates from the heap of the object it is placed in, under statistic Stat.
// src: modding community (Buffout 4 PDB)
template <int Stat>
class NewOverrideBase {
public:
    static void* operator new(size_t size, MemAddressStub* owner);
    static void operator delete(void*, MemAddressStub*) {}
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from.  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

// Allocates size bytes from the owner's heap, counted under statistic 2.  src: modding community (Buffout 4 PDB)
template <>
void* NewOverrideBase<2>::operator new(size_t size, MemAddressStub* owner)
{
    AllocInfo info(2);
    return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(owner, size, &info);
}

}
}   // namespace ns_Scaleform_NewOverrideBase_2_operator_new

// @f4 0x14210eb80
namespace ns_Scaleform_RefCountWeakSupportImpl_scalar_deleting_dtor {
struct WeakPtrProxy {
    int RefCount;
    void* pObject;
};

struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

extern void* Scaleform_RefCountWeakSupportImpl_vftable;
extern void* Scaleform_RefCountNTSImplCore_vftable;
extern HeapInterface* Scaleform_Memory_pGlobalHeap;

extern "C" void operator_delete_BGSAIWorldLocation(void* block);

namespace Scaleform {

class RefCountNTSImpl {
public:
    void** vtable;
    char pad08[8];
};

class RefCountWeakSupportImpl : public RefCountNTSImpl {
public:
    WeakPtrProxy* pWeakProxy;

    void* Scaleform_RefCountWeakSupportImpl_scalar_deleting_dtor(unsigned int flags);
};

// src: PC_PDB_2019 0x14210eb80
void* RefCountWeakSupportImpl::Scaleform_RefCountWeakSupportImpl_scalar_deleting_dtor(unsigned int flags)
{
    vtable = &Scaleform_RefCountWeakSupportImpl_vftable;
    WeakPtrProxy* proxy = pWeakProxy;
    if (proxy) {
        proxy->pObject = nullptr;
        proxy = pWeakProxy;
        if (--proxy->RefCount == 0) {
            Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, proxy);
        }
    }
    vtable = &Scaleform_RefCountNTSImplCore_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(this);
    }
    return this;
}

}
}   // namespace ns_Scaleform_RefCountWeakSupportImpl_scalar_deleting_dtor

// @f4 0x14210ebf0  Scaleform/kernel/SF_RefCount.cpp:74
// Reasoned: adds a reference; returns the previous count.
struct Scaleform_RefCountImpl_AddRef_RefCounted
{
    uint32_t Scaleform_RefCountImpl_AddRef();

    uint64_t      unk00;
    volatile long RefCount; // 0x08
};

uint32_t Scaleform_RefCountImpl_AddRef_RefCounted::Scaleform_RefCountImpl_AddRef()
{
    return _InterlockedExchangeAdd(&RefCount, 1);
}

// @f4 0x14210ec00  Scaleform/kernel/SF_RefCount.cpp:86

int Scaleform_RefCountVImpl_AddRef(RefCounted* object)
{
    return _InterlockedIncrement(&object->refCount) - 1;
}

// @f4 0x14210ec10  Scaleform/kernel/SF_RefCount.cpp:117
namespace ns_Scaleform_RefCountWeakSupportImpl_CreateWeakProxy {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {

class RefCountWeakSupportImpl;

class WeakPtrProxy
{
public:
    uint32_t RefCount;
    uint8_t unknown004[0x4];
    const RefCountWeakSupportImpl* pObject;
};

class GlobalHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual WeakPtrProxy* AllocAutoHeap(const RefCountWeakSupportImpl* owner, uint32_t size, uint32_t* type);
};

class RefCountWeakSupportImpl
{
public:
    uint8_t unknown000[0x10];
    mutable WeakPtrProxy* pWeakProxy;
    WeakPtrProxy* CreateWeakProxy() const;
};

}

extern Scaleform::GlobalHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

WeakPtrProxy* RefCountWeakSupportImpl::CreateWeakProxy() const
{
    if (!pWeakProxy)
    {
        uint32_t type = 2;
        WeakPtrProxy* proxy = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, 0x10, &type);
        if (proxy)
        {
            proxy->RefCount = 1;
            proxy->pObject = this;
        }
        if (!(pWeakProxy = proxy))
            return proxy;
    }
    ++pWeakProxy->RefCount;
    return pWeakProxy;
}

}
}   // namespace ns_Scaleform_RefCountWeakSupportImpl_CreateWeakProxy

// @f4 0x14210ec90  Scaleform/kernel/SF_RefCount.cpp:78
namespace ns_Scaleform_RefCountImpl_Release {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    long refCount;
};

class RefCountImpl : public RefCountImplCore
{
public:
    void Release();
};
}

void Scaleform::RefCountImpl::Release()
{
    if (_InterlockedDecrement(&refCount) == 0)
        delete this;
}
}   // namespace ns_Scaleform_RefCountImpl_Release

// @f4 0x14210ecb0  Scaleform/kernel/SF_RefCount.cpp:98
namespace ns_Scaleform_RefCountNTSImpl_Release {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {

class RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImplCore();
    mutable uint32_t refCount;
};

class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImpl();
    void Release() const;
};

}

void Scaleform::RefCountNTSImpl::Release() const
{
    if (--refCount == 0)
        delete this;
}
}   // namespace ns_Scaleform_RefCountNTSImpl_Release

// @f4 0x14210ecd0  Scaleform/kernel/SF_RefCount.cpp:90
namespace ns_Scaleform_RefCountVImpl_Release {
namespace Scaleform {

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    volatile long RefCount;
    long reserved;

    virtual void Release();
};

// src: PC_PDB_2019 0x14210ecd0
void RefCountVImpl::Release()
{
    if (_InterlockedDecrement(&RefCount) == 0)
        delete this;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_RefCountVImpl_Release
