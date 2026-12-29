// Functions of Scaleform/kernel/SF_MemoryHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <string.h>
#include <stdint.h>
#include <windows.h>
#include <intrin.h>

// @f4 0x14210e7e0
namespace ns_Scaleform_MemoryHeap_ctor {
// Scaleform::MemoryHeap's virtual function table.
extern const void* const Scaleform_MemoryHeap_vftable[];

namespace Scaleform {

typedef size_t UPInt;

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template <class T, class B = T>
class List
{
public:
    List() { Clear(); }
    void Clear() { Root.pNext = Root.pPrev = GetListRoot(); }
    T* GetListRoot() { return static_cast<T*>(&Root); }

    ListNode<B> Root;
};

class Lock
{
public:
    Lock(unsigned spinCount = 0);

    void* cs[5];
};

// The virtual function table pointer of MemoryHeap (its abstract interface is not modelled here).
struct MemoryHeapVTable
{
    MemoryHeapVTable() : vtable(Scaleform_MemoryHeap_vftable) {}

    const void* const* vtable;
};

class MemoryHeap : public MemoryHeapVTable, public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
        HeapDesc(unsigned flags = 0, UPInt minAlign = 16, UPInt granularity = 8 * 1024,
                 UPInt reserve = 8 * 1024, UPInt threshold = ~UPInt(0), UPInt limit = 0,
                 UPInt heapId = 0, UPInt arena = 0)
            : Flags(flags), MinAlign(minAlign), Granularity(granularity), Reserve(reserve),
              Threshold(threshold), Limit(limit), HeapId(heapId), Arena(arena) {}

        unsigned Flags;
        UPInt    MinAlign;
        UPInt    Granularity;
        UPInt    Reserve;
        UPInt    Threshold;
        UPInt    Limit;
        UPInt    HeapId;
        UPInt    Arena;
    };

    struct HeapInfo
    {
        HeapDesc    Desc;
        MemoryHeap* pParent;
        char*       pName;
    };

    MemoryHeap();

    UPInt                         SelfSize;
    volatile unsigned             RefCount;
    UPInt                         OwnerThreadId;
    void*                         pAutoRelease;
    HeapInfo                      Info;
    List<MemoryHeap, MemoryHeap>  ChildHeaps;
    Lock                          HeapLock;
    bool                          UseLocks;
    bool                          TrackDebugInfo;
};

// src: PC_PDB_2019 0x14210e7e0
MemoryHeap::MemoryHeap()
    : SelfSize(0),
      RefCount(1),
      OwnerThreadId(0),
      pAutoRelease(0),
      UseLocks(true),
      TrackDebugInfo(true)
{
    memset(&Info, 0, sizeof(Info));
}

} // namespace Scaleform
}   // namespace ns_Scaleform_MemoryHeap_ctor

// @f4 0x14210e890
namespace ns_Scaleform_MemoryHeap_AssignToCurrentThread {
void Scaleform_MemoryHeap_AssignToCurrentThread(uint64_t self)
{
    const uint32_t callResult1 = static_cast<uint32_t>(GetCurrentThreadId());
    *reinterpret_cast<uint64_t*>(self + 0x28) = static_cast<uint64_t>(callResult1);
    return;
}
}   // namespace ns_Scaleform_MemoryHeap_AssignToCurrentThread

// @f4 0x14210ea00
namespace ns_Scaleform_MemoryHeap_ReleaseOnFree {
// mov qword ptr [rcx + 0x30], rdx. // src: reasoned name

void Scaleform_MemoryHeap_ReleaseOnFree(void* self, void* ptr, void* a3, void* a4)
{
    *(void**)((char*)self + 0x30) = ptr;
}
}   // namespace ns_Scaleform_MemoryHeap_ReleaseOnFree

// @f4 0x14210ea10
namespace ns_Scaleform_MemoryHeap_UltimateCheck {
class Type;

class Type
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
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
};

extern Type* Scaleform_Memory_pGlobalHeap;

void Scaleform_MemoryHeap_UltimateCheck()
{
	Scaleform_Memory_pGlobalHeap->V30();
}
}   // namespace ns_Scaleform_MemoryHeap_UltimateCheck
