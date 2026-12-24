// Functions of Scaleform/kernel/heappt/HeapPT_MemoryHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x142120000
namespace ns_Scaleform_MemoryHeapPT_ctor {
struct Object
{
	void** pVtable;
	char pad08[0xc0];
	unsigned __int64 uc8;
	unsigned __int64 ud0;
};
extern void* Scaleform_MemoryHeapPT_vftable[];
void Scaleform_MemoryHeap_ctor(Object* apThis);

Object* Scaleform_MemoryHeapPT_ctor(Object* apThis)
{
	Scaleform_MemoryHeap_ctor(apThis);
	apThis->pVtable = Scaleform_MemoryHeapPT_vftable;
	apThis->uc8 = 0;
	apThis->ud0 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_MemoryHeapPT_ctor

// @f4 0x142120060
namespace ns_Scaleform_HeapPT_HeapRoot_scalar_deleting_dtor {
void Scaleform_HeapPT_HeapRoot_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Scaleform_HeapPT_HeapRoot_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_HeapPT_HeapRoot_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_HeapPT_HeapRoot_scalar_deleting_dtor

// @f4 0x142120090
namespace ns_Scaleform_MemoryHeapPT_scalar_deleting_dtor {
extern "C" {
    extern char Scaleform_MemoryHeap_vftable[];
    void Scaleform_Lock_dtor(void* base);
    void operator_delete_void(void* block);
}

struct TargetObject {
    void* vptr;             // offset 0
    char pad[0x90];         // offsets 8..0x97
    char subobject;         // offset 0x98
};

extern "C" void* Scaleform_MemoryHeapPT_scalar_deleting_dtor(TargetObject* self, int flags) {
    self->vptr = Scaleform_MemoryHeap_vftable;
    Scaleform_Lock_dtor(&self->subobject);
    if (flags & 1)
        operator_delete_void(self);
    return self;
}
}   // namespace ns_Scaleform_MemoryHeapPT_scalar_deleting_dtor

// @f4 0x1421200e0
namespace ns_Scaleform_MemoryHeapPT_AddRef {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);
extern "C" void* Scaleform_HeapPT_GlobalRoot;

extern "C" void Scaleform_MemoryHeapPT_AddRef(void* self)
{
    void* global = Scaleform_HeapPT_GlobalRoot;
    EnterCriticalSection(reinterpret_cast<uint8_t*>(global) + 0x888);
    ++*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x20);
    LeaveCriticalSection(reinterpret_cast<uint8_t*>(global) + 0x888);
}
}   // namespace ns_Scaleform_MemoryHeapPT_AddRef

// @f4 0x142120230
namespace ns_Scaleform_MemoryHeapPT_AllocAutoHeap_void_u_int64_u_int64_Scaleform_AllocInfo {
// A bucket of the engine's hierarchical global-object table: each bucket holds
// two pointer slots, one of which is selected at every level of the lookup.
struct TableBucket {
    void* slots[2];
};

struct TableManager;

// The leaf produced by the final index; its 0x28 field owns the manager.
struct TableEntry {
    char pad[0x28];
    TableManager* manager;
};

// The manager carries a Windows critical section and a lock-required flag.
struct TableManager {
    char pad0[0x98];
    void* lockStorage;
    char pad1[0x20];
    bool useLock;
    char pad2[7];
    void* helperTarget;
};

extern "C" TableBucket* Scaleform_HeapPT_GlobalPageTable;
extern "C" void* Scaleform_HeapPT_AllocEngine_Alloc_u_int64_u_int64(void* target, void* arg3, void* arg4);
extern "C" void __declspec(dllimport) EnterCriticalSection(void* lock);
extern "C" void __declspec(dllimport) LeaveCriticalSection(void* lock);

// A scoped lock over the manager's critical section.
struct LockGuard {
    void* lock;
    LockGuard(void* value) : lock(value) { EnterCriticalSection(lock); }
    ~LockGuard() { LeaveCriticalSection(lock); }
};

// src: reasoned name -- resolve a global object from the packed table key and
// dispatch into its helper, taking the object's critical section when needed.
void* LookupAndDispatchGlobal(void* /*context*/, uint64_t key, void* arg3, void* arg4)
{
    TableBucket* level0 = (TableBucket*)Scaleform_HeapPT_GlobalPageTable[(key >> 52) & 0xfff].slots[1];
    TableBucket* level1 = (TableBucket*)level0[(key >> 40) & 0xfff].slots[0];
    TableBucket* level2 = (TableBucket*)level1[(key >> 28) & 0xfff].slots[0];
    void** leaf = (void**)(level2[(key >> 20) & 0xff].slots[0]);
    TableEntry* entry = (TableEntry*)leaf[(key >> 12) & 0xff];
    TableManager* manager = entry->manager;

    if (manager->useLock) {
        LockGuard guard(&manager->lockStorage);
        return Scaleform_HeapPT_AllocEngine_Alloc_u_int64_u_int64(manager->helperTarget, arg3, arg4);
    }
    return Scaleform_HeapPT_AllocEngine_Alloc_u_int64_u_int64(manager->helperTarget, arg3, arg4);
}
}   // namespace ns_Scaleform_MemoryHeapPT_AllocAutoHeap_void_u_int64_u_int64_Scaleform_AllocInfo

// @f4 0x142120400
namespace ns_Scaleform_MemoryHeapPT_AllocSysDirect {
extern void* Scaleform_HeapPT_GlobalRoot;
void Scaleform_HeapPT_HeapRoot_AllocSysDirect(void*);

void Scaleform_MemoryHeapPT_AllocSysDirect()
{
    Scaleform_HeapPT_HeapRoot_AllocSysDirect(Scaleform_HeapPT_GlobalRoot);
}
}   // namespace ns_Scaleform_MemoryHeapPT_AllocSysDirect

// @f4 0x142120410
namespace ns_Scaleform_MemoryHeapPT_ArenaIsEmpty {
extern void* Scaleform_HeapPT_GlobalRoot;
void Scaleform_HeapPT_HeapRoot_ArenaIsEmpty(void*);

void Scaleform_MemoryHeapPT_ArenaIsEmpty()
{
    Scaleform_HeapPT_HeapRoot_ArenaIsEmpty(Scaleform_HeapPT_GlobalRoot);
}
}   // namespace ns_Scaleform_MemoryHeapPT_ArenaIsEmpty

// @f4 0x142120420
namespace ns_Scaleform_HeapPT_AllocBitSet2_CheckIntegrity {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Object k10;
};

void Scaleform_HeapPT_FreeBin_CheckIntegrity(void*, unsigned __int64);

void Scaleform_HeapPT_AllocBitSet2_CheckIntegrity(Object* apThis)
{
	Scaleform_HeapPT_FreeBin_CheckIntegrity(&apThis->k10, apThis->u0);
}
}   // namespace ns_Scaleform_HeapPT_AllocBitSet2_CheckIntegrity

// @f4 0x142120430
namespace ns_Scaleform_HeapPT_AllocEngine_CheckIntegrity {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x38 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x28];
    Item* item;
    char unknown030[0x8];
    Member member;

    void Scaleform_HeapPT_AllocEngine_CheckIntegrity();
};

void Scaleform_HeapPT_FreeBin_CheckIntegrity(Member* member, Item* item);

// Hands the item to the member.
void Owner::Scaleform_HeapPT_AllocEngine_CheckIntegrity()
{
    Scaleform_HeapPT_FreeBin_CheckIntegrity(&member, item);
}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_CheckIntegrity

// @f4 0x142120440
namespace ns_Scaleform_MemoryHeap_CleanUpPT {
extern void* Scaleform_HeapPT_GlobalPageTable;
extern void* Scaleform_HeapPT_GlobalRoot;
void Scaleform_HeapPT_HeapRoot_dtor(void*);
void Scaleform_HeapPT_HeapRoot_DestroyAllArenas(void*);

void Scaleform_MemoryHeap_CleanUpPT()
{
    if (Scaleform_HeapPT_GlobalPageTable != 0)
    {
        if (Scaleform_HeapPT_GlobalRoot != 0)
        {
            Scaleform_HeapPT_HeapRoot_DestroyAllArenas(Scaleform_HeapPT_GlobalRoot);
            Scaleform_HeapPT_GlobalPageTable = 0;
            Scaleform_HeapPT_HeapRoot_dtor(Scaleform_HeapPT_GlobalRoot);
            Scaleform_HeapPT_GlobalRoot = 0;
        }
    }
}
}   // namespace ns_Scaleform_MemoryHeap_CleanUpPT

// @f4 0x142120490
namespace ns_Scaleform_MemoryHeapPT_CreateArena {
extern void* Scaleform_HeapPT_GlobalRoot;
void Scaleform_HeapPT_HeapRoot_CreateArena(void*);

void Scaleform_MemoryHeapPT_CreateArena()
{
    Scaleform_HeapPT_HeapRoot_CreateArena(Scaleform_HeapPT_GlobalRoot);
}
}   // namespace ns_Scaleform_MemoryHeapPT_CreateArena

// @f4 0x142120560
namespace ns_Scaleform_MemoryHeap_CreateRootHeapPT_Scaleform_MemoryHeap_HeapDesc {
struct GlobalManager
{
    uint8_t unk00[0x888];
    CRITICAL_SECTION criticalSection;
};

struct Data
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern GlobalManager* Scaleform_HeapPT_GlobalRoot;
extern void* Scaleform_Memory_pGlobalHeap;

void* Scaleform_HeapPT_HeapRoot_CreateHeap(GlobalManager* manager, const char* name, int mode, Data* data);

void* Scaleform_MemoryHeap_CreateRootHeapPT(const Data* source)
{
    if (Scaleform_HeapPT_GlobalRoot != 0)
    {
        CRITICAL_SECTION* criticalSection = &Scaleform_HeapPT_GlobalRoot->criticalSection;
        EnterCriticalSection(criticalSection);
        if (Scaleform_Memory_pGlobalHeap != 0)
        {
            LeaveCriticalSection(criticalSection);
            return 0;
        }
        Data data = *source;
        data.unk30 = 1;
        Scaleform_Memory_pGlobalHeap = Scaleform_HeapPT_HeapRoot_CreateHeap(Scaleform_HeapPT_GlobalRoot, "Global", 0, &data);
        LeaveCriticalSection(criticalSection);
        return Scaleform_Memory_pGlobalHeap;
    }
    return 0;
}
}   // namespace ns_Scaleform_MemoryHeap_CreateRootHeapPT_Scaleform_MemoryHeap_HeapDesc

// @f4 0x142120620
namespace ns_Scaleform_MemoryHeap_CreateRootHeapPT_void {
struct DisplayHeapDescriptor {
  DisplayHeapDescriptor() {
    arena = 0;
    flags = 8;
    minimumAlignment = 16;
    granularity = 0x4000;
    reserve = 0x4000;
    threshold = 0x40000;
    limit = 0;
    heapId = 1;
  }
  uint32_t flags;
  uint64_t minimumAlignment;
  uint64_t granularity;
  uint64_t reserve;
  uint64_t threshold;
  uint64_t limit;
  uint64_t heapId;
  uint64_t arena;
};
extern void *Scaleform_MemoryHeap_CreateRootHeapPT(const DisplayHeapDescriptor *descriptor);

// src: reasoned creation of the global display heap with its default descriptor.
void *CreateDefaultDisplayHeap() {
  DisplayHeapDescriptor descriptor;
  return Scaleform_MemoryHeap_CreateRootHeapPT(&descriptor);
}
}   // namespace ns_Scaleform_MemoryHeap_CreateRootHeapPT_void

// @f4 0x142120670
namespace ns_Scaleform_MemoryHeapPT_DestroyArena {
extern void* Scaleform_HeapPT_GlobalRoot;
void Scaleform_HeapPT_HeapRoot_DestroyArena(void*);

void Scaleform_MemoryHeapPT_DestroyArena()
{
    Scaleform_HeapPT_HeapRoot_DestroyArena(Scaleform_HeapPT_GlobalRoot);
}
}   // namespace ns_Scaleform_MemoryHeapPT_DestroyArena

// @f4 0x142120770
namespace ns_Scaleform_MemoryHeapPT_FreeSysDirect {
extern void* Scaleform_HeapPT_GlobalRoot;
void Scaleform_HeapPT_HeapRoot_FreeSysDirect(void*);

void Scaleform_MemoryHeapPT_FreeSysDirect()
{
    Scaleform_HeapPT_HeapRoot_FreeSysDirect(Scaleform_HeapPT_GlobalRoot);
}
}   // namespace ns_Scaleform_MemoryHeapPT_FreeSysDirect

// @f4 0x142120780
namespace ns_Scaleform_MemoryHeapPT_GetAllocHeap {
extern uint64_t Scaleform_HeapPT_GlobalPageTable;

uint64_t Scaleform_MemoryHeapPT_GetAllocHeap(uint64_t argument1,uint64_t argument2)

{

  return *(uint64_t *)

          (*(int64_t *)

            (*(int64_t *)

              (*(int64_t *)

                (*(int64_t *)

                  (*(int64_t *)(Scaleform_HeapPT_GlobalPageTable + 8 + (argument2 >> 0x34) * 0x10) +

                  (uint64_t)((uint32_t)(argument2 >> 0x28) & 0xfff) * 0x10) +

                (uint64_t)((uint32_t)(argument2 >> 0x1c) & 0xfff) * 0x10) +

              (argument2 >> 0x14 & 0xff) * 0x10) + (argument2 >> 0xc & 0xff) * 8) + 0x28);

}
}   // namespace ns_Scaleform_MemoryHeapPT_GetAllocHeap

// @f4 0x142120850
namespace ns_Scaleform_MemoryHeapPT_GetRootStats {
struct Arg1;
class Type;

struct Arg1
{
	char pad00[0x40];
	unsigned __int64 u40;
	unsigned __int64 u48;
};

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
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34(Arg1*);
};

extern unsigned __int64 Scaleform_HeapPT_GlobalRoot;
extern Type* Scaleform_Memory_pGlobalHeap;
void Scaleform_HeapPT_HeapRoot_GetStats(unsigned __int64);

void Scaleform_MemoryHeapPT_GetRootStats(void*, Arg1* apArg1)
{
	Scaleform_HeapPT_HeapRoot_GetStats(Scaleform_HeapPT_GlobalRoot);
	apArg1->u40 = 0;
	apArg1->u48 = 0;
	Scaleform_Memory_pGlobalHeap->V34(apArg1);
}
}   // namespace ns_Scaleform_MemoryHeapPT_GetRootStats

// @f4 0x142120a00
namespace ns_Scaleform_MemoryHeapPT_GetTotalFootprint {
class ListNode;

// The operating system's lock; its fields are opaque here.
struct CriticalSection {
    uint64_t storage[5];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* section);

// The link part of a list node.
struct ListLink {
    __forceinline ListNode* End() throw();

    uint64_t unk00;
    ListNode* next;
};

// A list node; the 22nd virtual function reports how large it is.
class ListNode : public ListLink {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual void Slot05() throw();
    virtual void Slot06() throw();
    virtual void Slot07() throw();
    virtual void Slot08() throw();
    virtual void Slot09() throw();
    virtual void Slot10() throw();
    virtual void Slot11() throw();
    virtual void Slot12() throw();
    virtual void Slot13() throw();
    virtual void Slot14() throw();
    virtual void Slot15() throw();
    virtual void Slot16() throw();
    virtual void Slot17() throw();
    virtual void Slot18() throw();
    virtual void Slot19() throw();
    virtual void Slot20() throw();
    virtual size_t GetSize() throw();
};

// Holds a critical section for as long as it lives.
struct LockGuard {
    LockGuard(CriticalSection* section) throw() : section(section) { EnterCriticalSection(section); }
    ~LockGuard() throw() { LeaveCriticalSection(section); }

    CriticalSection* section;
};

__forceinline ListNode* ListLink::End() throw() { return static_cast<ListNode*>(this); }

size_t Scaleform_HeapPT_AllocEngine_GetFootprint(void* source) throw();

struct Registry {
    size_t Scaleform_MemoryHeapPT_GetTotalFootprint() throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t flags;
    uint32_t unk3C;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    ListLink list;
    CriticalSection lock;
    uint64_t unkC0;
    void* source;
};

// Adds up the size of the source and of every node in the list while holding the lock.
size_t Registry::Scaleform_MemoryHeapPT_GetTotalFootprint() throw()
{
    LockGuard guard(&lock);
    size_t total = 0;
    if (!(flags & 0x1000)) {
        total = Scaleform_HeapPT_AllocEngine_GetFootprint(source);
    }
    for (ListNode* node = list.next; node != list.End(); node = node->next) {
        total += node->GetSize();
    }
    return total;
}
}   // namespace ns_Scaleform_MemoryHeapPT_GetTotalFootprint

// @f4 0x142120c80
namespace ns_Scaleform_MemoryHeap_InitPT {
extern unsigned char RootMem[];
extern void* Scaleform_HeapPT_GlobalPageTable;
extern void* Scaleform_HeapPT_GlobalRoot;

void Scaleform_HeapPT_PageTable_Init(void*);
void Scaleform_HeapPT_HeapRoot_ctor(void*, void*);

void Scaleform_MemoryHeap_InitPT(void* object)
{
    if (Scaleform_HeapPT_GlobalPageTable == 0) {
        if (Scaleform_HeapPT_GlobalRoot == 0) {
            Scaleform_HeapPT_PageTable_Init(object);
            Scaleform_HeapPT_HeapRoot_ctor(RootMem, object);
        }
    }
}
}   // namespace ns_Scaleform_MemoryHeap_InitPT

// @f4 0x142120fd0
namespace ns_Scaleform_MemoryHeapPT_SetLimitHandler {
// Scaleform::MemoryHeapPT::SetLimitHandler  // src: PDB 1.10.155

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

struct CriticalSectionGuard {
    explicit CriticalSectionGuard(void* section) : target(section) { EnterCriticalSection(target); }
    ~CriticalSectionGuard() { LeaveCriticalSection(target); }
    void* target;
};

void Scaleform_MemoryHeapPT_SetLimitHandler(void* heap, void* handler)
{
    CriticalSectionGuard guard((char*)heap + 0x98);
    *(void**)((char*)(*(void**)((char*)heap + 0xc8)) + 0x748) = handler;
}
}   // namespace ns_Scaleform_MemoryHeapPT_SetLimitHandler
