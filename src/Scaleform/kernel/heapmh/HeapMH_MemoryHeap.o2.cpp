// Functions of Scaleform/kernel/heapmh/HeapMH_MemoryHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x1420390e0
namespace ns_Scaleform_Lock_Locker_ctor {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);

uint64_t * Scaleform_Lock_Locker_ctor(uint64_t *argument1,uint64_t argument2)
{
  *argument1 = argument2;
  EnterCriticalSection((void *)(argument2));
  return argument1;
}
}   // namespace ns_Scaleform_Lock_Locker_ctor

// @f4 0x142039100
namespace ns_Scaleform_LockSafe_Locker_ctor {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);

uint64_t * Scaleform_LockSafe_Locker_ctor(uint64_t *argument1,uint64_t argument2)
{
  *argument1 = argument2;
  EnterCriticalSection((void *)(argument2));
  return argument1;
}
}   // namespace ns_Scaleform_LockSafe_Locker_ctor

// @f4 0x142039120
namespace ns_Scaleform_MemoryHeapMH_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xc0];
    void* mc8; // +0xc8
    void* md0; // +0xd0
};

extern unsigned char Scaleform_MemoryHeapMH_vftable[];
void Scaleform_MemoryHeap_ctor(void*);

void* Scaleform_MemoryHeapMH_ctor(Object* apArg1)
{
    Scaleform_MemoryHeap_ctor(apArg1);
    apArg1->m0 = Scaleform_MemoryHeapMH_vftable;
    apArg1->mc8 = 0;
    apArg1->md0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_MemoryHeapMH_ctor

// @f4 0x1420391c0
namespace ns_Scaleform_MemoryHeap_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x90];
    unsigned char m98; // +0x98
};

extern unsigned char Scaleform_MemoryHeap_vftable[];
void operator_delete_void(void*);
void Scaleform_Lock_dtor(void*, int);

void* Scaleform_MemoryHeap_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_MemoryHeap_vftable;
    Scaleform_Lock_dtor(&apArg1->m98, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_MemoryHeap_scalar_deleting_dtor

// @f4 0x142039210
namespace ns_Scaleform_MemoryHeapMH_scalar_deleting_dtor {
struct ResourceState;
struct ResourceDispatch;
extern const ResourceDispatch Scaleform_MemoryHeap_vftable;

struct Resource
{
    const ResourceDispatch* dispatch;

    ResourceState* State()
    {
        return reinterpret_cast<ResourceState*>(reinterpret_cast<uint8_t*>(this) + 0x98);
    }

    Resource* Scaleform_MemoryHeapMH_scalar_deleting_dtor(uint32_t deleteFlags);
};

void Scaleform_Lock_dtor(ResourceState* state);
void operator_delete_void(void* allocation);

Resource* Resource::Scaleform_MemoryHeapMH_scalar_deleting_dtor(uint32_t deleteFlags)
{
    dispatch = &Scaleform_MemoryHeap_vftable;
    Scaleform_Lock_dtor(State());
    if (deleteFlags & 1)
        operator_delete_void(this);
    return this;
}
}   // namespace ns_Scaleform_MemoryHeapMH_scalar_deleting_dtor

// @f4 0x142039260
namespace ns_Scaleform_HeapMH_RootMH_scalar_deleting_dtor {
void Scaleform_HeapMH_RootMH_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Scaleform_HeapMH_RootMH_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_HeapMH_RootMH_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_HeapMH_RootMH_scalar_deleting_dtor

// @f4 0x142039290
namespace ns_Scaleform_MemoryHeapMH_AddRef {
class hkDefaultImage;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

extern char* Scaleform_HeapMH_GlobalRootMH;  // the image manager (its critical section at +0x8)

// src: RTTI (slot 49 of hkDefaultImage's vtable); the function's name is not known. Adds a reference to the image
// (+0x20) under the manager's critical section.
void Scaleform_MemoryHeapMH_AddRef(hkDefaultImage* object)
{
    char* manager = Scaleform_HeapMH_GlobalRootMH;
    EnterCriticalSection(manager + 8);
    ++*reinterpret_cast<int*>(reinterpret_cast<char*>(object) + 0x20);
    LeaveCriticalSection(manager + 8);
}
}   // namespace ns_Scaleform_MemoryHeapMH_AddRef

// @f4 0x142039780
namespace ns_Scaleform_MemoryHeapMH_ArenaIsEmpty {
// Always true (a trivial override).
bool Scaleform_MemoryHeapMH_ArenaIsEmpty()
{
    return true;
}
}   // namespace ns_Scaleform_MemoryHeapMH_ArenaIsEmpty

// @f4 0x142039790
namespace ns_Scaleform_MemoryHeap_CleanUpMH {
extern void* Scaleform_HeapMH_GlobalRootMH;
void Scaleform_HeapMH_RootMH_dtor(void*);

void Scaleform_MemoryHeap_CleanUpMH()
{
    if (Scaleform_HeapMH_GlobalRootMH != 0)
    {
        Scaleform_HeapMH_RootMH_dtor(Scaleform_HeapMH_GlobalRootMH);
        Scaleform_HeapMH_GlobalRootMH = 0;
    }
}
}   // namespace ns_Scaleform_MemoryHeap_CleanUpMH

// @f4 0x1420397c0
namespace ns_Scaleform_MemoryHeapMH_CreateArena {
// Does nothing (an empty override or callback).
void Scaleform_MemoryHeapMH_CreateArena()
{
}
}   // namespace ns_Scaleform_MemoryHeapMH_CreateArena

// @f4 0x142039890
namespace ns_Scaleform_MemoryHeap_CreateRootHeapMH_Scaleform_MemoryHeap_HeapDesc {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

struct Pool {
    char pad00[8];
    char lock[0x28];            // 0x08 CRITICAL_SECTION
};

struct Params {
    uint64_t data[6];           // 0x00
    uint64_t flag;              // 0x30
    uint64_t tail;              // 0x38
};

struct Node;

extern Pool* Scaleform_HeapMH_GlobalRootMH;
extern Node* Scaleform_Memory_pGlobalHeap;
Node* Scaleform_HeapMH_RootMH_CreateHeap(Pool* pool, const char* name, void* owner, Params* params);

Node* Scaleform_MemoryHeap_CreateRootHeapMH_Scaleform_MemoryHeap_HeapDesc(const Params& source)
{
    Pool* pool = Scaleform_HeapMH_GlobalRootMH;
    if (!pool)
        return 0;
    EnterCriticalSection(pool->lock);
    if (Scaleform_Memory_pGlobalHeap) {
        LeaveCriticalSection(pool->lock);
        return 0;
    }
    Params params = source;
    params.flag = 1;
    Scaleform_Memory_pGlobalHeap = Scaleform_HeapMH_RootMH_CreateHeap(Scaleform_HeapMH_GlobalRootMH, "Global", 0, &params);
    LeaveCriticalSection(pool->lock);
    return Scaleform_Memory_pGlobalHeap;
}
}   // namespace ns_Scaleform_MemoryHeap_CreateRootHeapMH_Scaleform_MemoryHeap_HeapDesc

// @f4 0x142039940
namespace ns_Scaleform_MemoryHeap_CreateRootHeapMH_void {
struct ScaleformHeap;
struct HeapSettings
{
    uint32_t flags;
    uint64_t alignment;
    uint64_t granularity;
    uint64_t reserve;
    uint64_t directAllocationThreshold;
    uint64_t limit;
    uint64_t heapId;
    uint64_t arena;
};

ScaleformHeap* Scaleform_MemoryHeap_CreateRootHeapMH_Scaleform_MemoryHeap_HeapDesc(const HeapSettings& settings);

ScaleformHeap* Scaleform_MemoryHeap_CreateRootHeapMH_void()
{
    HeapSettings settings;
    settings.arena = 0;
    settings.flags = 8;
    settings.alignment = 16;
    settings.granularity = 0x4000;
    settings.reserve = 0x4000;
    settings.directAllocationThreshold = 0x40000;
    settings.limit = 0;
    settings.heapId = 1;
    return Scaleform_MemoryHeap_CreateRootHeapMH_Scaleform_MemoryHeap_HeapDesc(settings);
}
}   // namespace ns_Scaleform_MemoryHeap_CreateRootHeapMH_void

// @f4 0x142039990
namespace ns_Scaleform_MemoryHeapMH_DestroyArena {
// Does nothing (an empty override or callback).
void Scaleform_MemoryHeapMH_DestroyArena()
{
}
}   // namespace ns_Scaleform_MemoryHeapMH_DestroyArena

// @f4 0x1420399a0
namespace ns_Scaleform_Lock_DoLock {
extern void (*imp_EnterCriticalSection)(void);

void Scaleform_Lock_DoLock(void)
{
    imp_EnterCriticalSection();
    return;
}
}   // namespace ns_Scaleform_Lock_DoLock

// @f4 0x1420399b0
namespace ns_Scaleform_LockSafe_DoLock {
extern void (*imp_EnterCriticalSection)(void);

void Scaleform_LockSafe_DoLock(void)
{
    imp_EnterCriticalSection();
    return;
}
}   // namespace ns_Scaleform_LockSafe_DoLock

// @f4 0x1420399c0
namespace ns_Scaleform_RadixTree_FindGrEq_HeapMH_MemoryHeap {
struct Node {
    void* unk00;
    Node* child[2];
};

Node* Scaleform_RadixTree_FindGrEq_HeapMH_MemoryHeap(Node** root, uint64_t key)
{
    Node* best = 0;
    uint64_t bestDist = (uint64_t)-1;
    Node* node = *root;

    if (node != 0) {
        Node* candidate = 0;
        uint64_t shiftedKey = key;

        for (;;) {
            uint64_t diff = (uint64_t)node - key;
            if ((uint64_t)node >= key && diff < bestDist) {
                best = node;
                bestDist = diff;
                if (diff == 0)
                    return node;
            }
            Node* right = node->child[1];
            uint64_t bit = shiftedKey >> 63;
            node = node->child[bit];
            if (right != 0 && right != node)
                candidate = right;
            if (node == 0)
                break;
            shiftedKey += shiftedKey;
        }

        while (candidate != 0) {
            uint64_t diff = (uint64_t)candidate - key;
            if ((uint64_t)candidate >= key && diff < bestDist) {
                bestDist = diff;
                best = candidate;
            }
            uint64_t index = (candidate->child[0] == 0);
            candidate = candidate->child[index];
        }
    }

    return best;
}
}   // namespace ns_Scaleform_RadixTree_FindGrEq_HeapMH_MemoryHeap

// @f4 0x142039a80
namespace ns_Scaleform_MemoryHeapMH_Free {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
};

struct Object2
{
    uint8_t pad0[0x98];
    unsigned char m98;
    uint8_t pad99[0x27];
    unsigned char mc0;
    uint8_t padc1[0x7];
    void* mc8;
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object5
{
    uint8_t pad0[0x98];
    unsigned char m98;
    uint8_t pad99[0x27];
    unsigned char mc0;
    uint8_t padc1[0x7];
    void* mc8;
};

struct Object6
{
    uint8_t pad0[0x30];
    void* m30;
};

extern void* Scaleform_HeapMH_GlobalRootMH;
extern void* imp_LeaveCriticalSection;
extern void* imp_EnterCriticalSection;
Object4* Scaleform_RadixTree_FindGrEq_HeapMH_MemoryHeap(void*, void*);
Object* Scaleform_HeapMH_RootMH_ResolveAddress(uintptr_t, void*);
void Scaleform_HeapMH_AllocEngineMH_Free_Scaleform_HeapMH_NodeMH_void_bool(void*, Object4*, void*, bool);
void Scaleform_HeapMH_AllocEngineMH_Free_Scaleform_HeapMH_PageMH_void_bool(void*, Object*, void*, int);

void Scaleform_MemoryHeapMH_Free(void* apArg1, void* apArg2)
{
    Object* result;
    Object2* value2;
    Object3* value8;
    Object4* result7;
    Object5* sub;
    void* value24;

    if (apArg2 == 0)
        return;

    result = Scaleform_HeapMH_RootMH_ResolveAddress((uintptr_t)Scaleform_HeapMH_GlobalRootMH, apArg2);
    if (result != 0)
    {
        value2 = result->m10;
        if (value2->mc0 != 0)
        {
            ((void (__stdcall*)(void*))imp_EnterCriticalSection)(&value2->m98);
            Scaleform_HeapMH_AllocEngineMH_Free_Scaleform_HeapMH_PageMH_void_bool(value2->mc8, result, apArg2, 0);
            ((void (__stdcall*)(void*))imp_LeaveCriticalSection)(&value2->m98);
        }
        else
        {
            Scaleform_HeapMH_AllocEngineMH_Free_Scaleform_HeapMH_PageMH_void_bool(value2->mc8, result, apArg2, 0);
        }
        value24 = value2;
    }
    else
    {
        value8 = (Object3*)Scaleform_HeapMH_GlobalRootMH;
        ((void (__stdcall*)(void*))imp_EnterCriticalSection)(&value8->m8);
        result7 = Scaleform_RadixTree_FindGrEq_HeapMH_MemoryHeap((uint8_t*)Scaleform_HeapMH_GlobalRootMH + 0x48, apArg2);
        sub = (Object5*)(((uintptr_t)result7->m18) & 0xfffffffffffffffc);
        ((void (__stdcall*)(void*))imp_LeaveCriticalSection)(&value8->m8);

        if (sub->mc0 != 0)
        {
            ((void (__stdcall*)(void*))imp_EnterCriticalSection)(&sub->m98);
            value8 = (Object3*)Scaleform_HeapMH_GlobalRootMH;
            ((void (__stdcall*)(void*))imp_EnterCriticalSection)(&value8->m8);
            Scaleform_HeapMH_AllocEngineMH_Free_Scaleform_HeapMH_NodeMH_void_bool(sub->mc8, result7, apArg2, true);
            ((void (__stdcall*)(void*))imp_LeaveCriticalSection)(&value8->m8);
            ((void (__stdcall*)(void*))imp_LeaveCriticalSection)(&sub->m98);
        }
        else
        {
            value8 = (Object3*)Scaleform_HeapMH_GlobalRootMH;
            ((void (__stdcall*)(void*))imp_EnterCriticalSection)(&value8->m8);
            Scaleform_HeapMH_AllocEngineMH_Free_Scaleform_HeapMH_NodeMH_void_bool(sub->mc8, result7, apArg2, true);
            ((void (__stdcall*)(void*))imp_LeaveCriticalSection)(&value8->m8);
        }
        value24 = sub;
    }

    if (apArg2 == ((Object6*)value24)->m30)
    {
        void** vtable = *(void***)value24;
        ((void (__fastcall*)(void*))vtable[8])(value24);
    }
}
}   // namespace ns_Scaleform_MemoryHeapMH_Free

// @f4 0x142039c00
namespace ns_Scaleform_MemoryHeapMH_FreeSysDirect {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" void* Scaleform_HeapMH_GlobalRootMH;

struct Cls {
    void* vtable;
    uint8_t unk08[0x18];
};

extern "C" void Scaleform_MemoryHeapMH_FreeSysDirect(void* a, void* b, void* c)
{
    void* rbx = Scaleform_HeapMH_GlobalRootMH;
    EnterCriticalSection(reinterpret_cast<uint8_t*>(rbx) + 8);
    void* rax = Scaleform_HeapMH_GlobalRootMH;
    void* rcx = *reinterpret_cast<void**>(rax);
    void* fn = *reinterpret_cast<void**>(rcx);
    reinterpret_cast<void(__fastcall*)(void*, void*, void*, int)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(fn) + 0x20))(rcx, b, c, 8);
    LeaveCriticalSection(reinterpret_cast<uint8_t*>(rbx) + 8);
}
}   // namespace ns_Scaleform_MemoryHeapMH_FreeSysDirect

// @f4 0x142039d10
namespace ns_Scaleform_MemoryHeapMH_GetFootprint {
class CriticalSectionGuard {
    CRITICAL_SECTION* lock_;
public:
    explicit CriticalSectionGuard(CRITICAL_SECTION* lock) : lock_(lock) { EnterCriticalSection(lock_); }
    ~CriticalSectionGuard() { LeaveCriticalSection(lock_); }
};

uint64_t Scaleform_MemoryHeapMH_GetFootprint(uint64_t arg1)
{
    CriticalSectionGuard lockGuard(reinterpret_cast<CRITICAL_SECTION*>(arg1 + 0x98));
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc8);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value291 + 0x230);
    return value391;
}
}   // namespace ns_Scaleform_MemoryHeapMH_GetFootprint

// @f4 0x142039da0
namespace ns_Scaleform_MemoryHeapMH_GetRootStats {
// Layout of the root memory statistics block  // src: PDB 1.10.155
struct RootStats
{
    unsigned __int64 SysMemFootprint;
    unsigned __int64 SysMemUsedSpace;
    unsigned __int64 PageMapFootprint;
    unsigned __int64 PageMapUsedSpace;
    unsigned __int64 BookkeepingFootprint;
    unsigned __int64 BookkeepingUsedSpace;
    unsigned __int64 DebugInfoFootprint;
    unsigned __int64 DebugInfoUsedSpace;
    unsigned __int64 UserDebugFootprint;
    unsigned __int64 UserDebugUsedSpace;
};

// Virtual table of the Scaleform memory heap  // src: PDB 1.10.155
struct MemoryHeapMH
{
    virtual void dtr_MemoryHeap() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void Alloc() = 0;
    virtual void Alloc_2() = 0;
    virtual void Realloc() = 0;
    virtual void Free() = 0;
    virtual void AllocAutoHeap() = 0;
    virtual void AllocAutoHeap_2() = 0;
    virtual void GetAllocHeap() = 0;
    virtual void GetUsableSize() = 0;
    virtual void AllocSysDirect() = 0;
    virtual void FreeSysDirect() = 0;
    virtual void GetStats() = 0;
    virtual unsigned __int64 GetFootprint() = 0;
    virtual unsigned __int64 GetTotalFootprint() = 0;
    virtual unsigned __int64 GetUsedSpace() = 0;
    virtual unsigned __int64 GetTotalUsedSpace() = 0;
    virtual void GetRootStats(RootStats *) = 0;
    virtual void VisitMem() = 0;
    virtual void VisitRootSegments() = 0;
    virtual void VisitHeapSegments() = 0;
    virtual void SetTracer() = 0;
    virtual void destroyItself() = 0;
    virtual void ultimateCheck() = 0;
    virtual void releaseCachedMem() = 0;
    virtual void dumpMemoryLeaks() = 0;
    virtual void checkIntegrity() = 0;
    virtual void getUserDebugStats(RootStats *) = 0;
};

// Scaleform_MemoryHeapMH_GetRootStats  // src: PDB 1.10.155 Scaleform::MemoryHeapMH::GetRootStats
void Scaleform_MemoryHeapMH_GetRootStats(MemoryHeapMH *apHeap, RootStats *apStats)
{
    apStats->UserDebugFootprint = 0;
    apStats->UserDebugUsedSpace = 0;
    apHeap->getUserDebugStats(apStats);
    apStats->DebugInfoFootprint = 0;
    apStats->DebugInfoUsedSpace = 0;
    apStats->SysMemFootprint = apHeap->GetTotalFootprint() + apStats->DebugInfoFootprint + apStats->UserDebugFootprint;

    apStats->SysMemUsedSpace = apHeap->GetTotalUsedSpace() + apStats->DebugInfoFootprint + apStats->UserDebugFootprint;
    apStats->PageMapFootprint = 0;
    apStats->PageMapUsedSpace = 0;
    apStats->BookkeepingFootprint = 0;
    apStats->BookkeepingUsedSpace = 0;
}
}   // namespace ns_Scaleform_MemoryHeapMH_GetRootStats
