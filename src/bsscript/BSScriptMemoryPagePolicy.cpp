// Functions of bsscript/BSScriptMemoryPagePolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14271d270
namespace ns_BSScript_SimpleAllocMemoryPagePolicy_ctor {
// The engine's spin lock, created unlocked.
struct UnlockedSpinLock : BSSpinLock
{
    UnlockedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace BSScript
{
    class IMemoryPagePolicy
    {
    public:
        virtual ~IMemoryPagePolicy();
    };

    class SimpleAllocMemoryPagePolicy : public IMemoryPagePolicy
    {
    public:
        SimpleAllocMemoryPagePolicy(unsigned int aMinPageSize, unsigned int aMaxPageSize, unsigned int aMaxAllocatedMemory, unsigned int aMaxStackDepth);
        virtual ~SimpleAllocMemoryPagePolicy();

        const unsigned int uiMinPageSizeC;          // 0x08
        const unsigned int uiMaxPageSizeC;          // 0x0C
        const unsigned int uiMaxAllocatedMemoryC;   // 0x10
        const unsigned int MaxStackDepthC;          // 0x14
        bool bIgnoreMemoryLimit;                    // 0x18
        bool bOutOfMemory;                          // 0x19
        UnlockedSpinLock kDataLock;                     // 0x1C
        unsigned int uiCurrentMemorySize;           // 0x24
        unsigned int uiMaxAdditionalAllocations;    // 0x28
    };

    static inline unsigned int ClampValue(unsigned int aValue, unsigned int aMin, unsigned int aMax)
    {
        if (aValue > aMax)
            return aMax;
        if (aValue < aMin)
            return aMin;
        return aValue;
    }

    // Keeps the page sizes, memory budget and stack depth inside their supported ranges.
    // src: PC_PDB_2019 0x14271d270
    SimpleAllocMemoryPagePolicy::SimpleAllocMemoryPagePolicy(unsigned int aMinPageSize, unsigned int aMaxPageSize, unsigned int aMaxAllocatedMemory, unsigned int aMaxStackDepth)
        : uiMinPageSizeC(ClampValue(aMinPageSize, 0x40, 0x2000)),
          uiMaxPageSizeC(ClampValue(aMaxPageSize, 0x40, 0x2000)),
          uiMaxAllocatedMemoryC(ClampValue(aMaxAllocatedMemory, 0x12c00, 0x100000)),
          MaxStackDepthC(ClampValue(aMaxStackDepth, 0x32, 0x1f4)),
          bIgnoreMemoryLimit(false),
          bOutOfMemory(false),
          uiCurrentMemorySize(0),
          uiMaxAdditionalAllocations(0)
    {
    }
}
}   // namespace ns_BSScript_SimpleAllocMemoryPagePolicy_ctor

// @f4 0x14271d310
namespace ns_BSScript_SimpleAllocMemoryPagePolicy_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSScript_IMemoryPagePolicy_vftable[];
}

void BSScript_SimpleAllocMemoryPagePolicy_dtor(void* self)
{
    *(void**)self = BSScript_IMemoryPagePolicy_vftable;
}
}   // namespace ns_BSScript_SimpleAllocMemoryPagePolicy_dtor

// @f4 0x14271d330
namespace ns_BSScript_SimpleAllocMemoryPagePolicy_MaximumPageSize {
// Returns the signed integer in the fourth slot of the block.
int BSScript_SimpleAllocMemoryPagePolicy_MaximumPageSize(int* block)
{
    return block[3];
}
}   // namespace ns_BSScript_SimpleAllocMemoryPagePolicy_MaximumPageSize

// @f4 0x14271d340
namespace ns_BSScript_SimpleAllocMemoryPagePolicy_MaximumStackDepth {
struct Obj
{
    void* unk00;
    void* unk08;
    int unk10;
    int value14;
};

int BSScript_SimpleAllocMemoryPagePolicy_MaximumStackDepth(const Obj* self)
{
    return self->value14;
}
}   // namespace ns_BSScript_SimpleAllocMemoryPagePolicy_MaximumStackDepth

// @f4 0x14271d5a0
namespace ns_BSScript_SimpleAllocMemoryPagePolicy_DisposePage {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw(); // lock

extern __declspec(thread) uint32_t etMemContextS_2; // the calling thread's current memory context

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = previous; }

    uint32_t previous;
};

// Holds a spin lock until the scope ends.
struct Locker
{
    Locker(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, NULL); }
    ~Locker()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: the import's mangled name
class MemoryManager
{
public:
    void Deallocate(void* block, bool aligned) throw();
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// A block whose first word is its size.
struct BSScript_SimpleAllocMemoryPagePolicy_DisposePage_Block
{
    uint32_t size;
};

// Reasoned: a pool that tracks the bytes it has handed out (lock at 0x1c, total at 0x24).
struct BSScript_SimpleAllocMemoryPagePolicy_DisposePage_Pool
{
    void BSScript_SimpleAllocMemoryPagePolicy_DisposePage(BSScript_SimpleAllocMemoryPagePolicy_DisposePage_Block** block);

    uint8_t    unk00[0x1c];
    BSSpinLock lock;      // 0x1c
    uint32_t   allocated; // 0x24
};

// Returns a block to the pool: subtracts its size, clears it and frees it.
void BSScript_SimpleAllocMemoryPagePolicy_DisposePage_Pool::BSScript_SimpleAllocMemoryPagePolicy_DisposePage(BSScript_SimpleAllocMemoryPagePolicy_DisposePage_Block** block)
{
    MemoryContextScope context(0x12);
    if (*block)
    {
        Locker locker(&lock);
        allocated -= (*block)->size;
        if (*block)
            (*block)->size = 0;
        BSScript_SimpleAllocMemoryPagePolicy_DisposePage_Block* freed = *block;
        if (freed)
        {
            *block = NULL;
            MemoryManager::GetSingleton().Deallocate(freed, false);
        }
    }
}
}   // namespace ns_BSScript_SimpleAllocMemoryPagePolicy_DisposePage

// @f4 0x14271d6a0
namespace ns_BSScript_MemoryPage_ctor {
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

uint64_t BSScript_MemoryPage_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1) = static_cast<uint32_t>(arg2);
    memset_2((arg1 + 4), 0, static_cast<uint32_t>(arg2));
    return arg1;
}
}   // namespace ns_BSScript_MemoryPage_ctor

// @f4 0x14271d6d0
namespace ns_BSScript_MemoryPage_operator_new {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

// Allocates base + extra bytes on the engine heap.
void* BSScript_MemoryPage_operator_new(size_t base, uint32_t extra)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, base + extra, 0, false);
}
}   // namespace ns_BSScript_MemoryPage_operator_new

// @f4 0x14271d720
namespace ns_BSTSmartPointer_operator_assign_BSScript_MemoryPage {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// Replaces the held block, freeing the old one on the engine heap.
void** BSTSmartPointer_operator_assign_BSScript_MemoryPage(void** holder, void* block)
{
    void* old = *holder;
    if (block != old) {
        *holder = block;
        if (old) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(old, false);
        }
    }
    return holder;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScript_MemoryPage

// @f4 0x14271d7d0
namespace ns_BSScript_IMemoryPagePolicy_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

namespace BSScript
{
    class IMemoryPagePolicy
    {
    public:
        virtual ~IMemoryPagePolicy() {}
        virtual void Reset() = 0;
    };
}

BSScript::IMemoryPagePolicy* BSScript_IMemoryPagePolicy_scalar_deleting_dtor(BSScript::IMemoryPagePolicy* policy, uint32_t deleteFlags)
{
    policy->BSScript::IMemoryPagePolicy::~IMemoryPagePolicy();
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, policy, false);
    }
    return policy;
}
}   // namespace ns_BSScript_IMemoryPagePolicy_scalar_deleting_dtor

// @f4 0x14271d820
namespace ns_BSScript_SimpleAllocMemoryPagePolicy_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSScript_IMemoryPagePolicy_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSScript_SimpleAllocMemoryPagePolicy_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSScript_IMemoryPagePolicy_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSScript_SimpleAllocMemoryPagePolicy_scalar_deleting_dtor

// @f4 0x14271d880
namespace ns_BSScript_IMemoryPagePolicy_CreatePage {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void MemoryManager_Deallocate(void* manager, void* mem, bool aligned) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct SizedBuffer
{
    uint32_t size;
    char data[1];
};

bool BSScript_IMemoryPagePolicy_CreatePage(uint32_t size, SizedBuffer** out) throw()
{
    ScopedMemoryContext scope(0x12);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    SizedBuffer* mem = (SizedBuffer*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)size + 4, 0, false);
    SizedBuffer* buf;
    if (mem)
    {
        mem->size = size;
        memset(mem->data, 0, (size_t)size);
        buf = mem;
    }
    else
    {
        buf = 0;
    }
    SizedBuffer* old = *out;
    if (buf != old)
    {
        *out = buf;
        if (old)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
        }
    }
    return *out != 0;
}
}   // namespace ns_BSScript_IMemoryPagePolicy_CreatePage

// @f4 0x142b488b0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptMemoryPagePolicy {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptMemoryPagePolicy;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptMemoryPagePolicy();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptMemoryPagePolicy()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptMemoryPagePolicy, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptMemoryPagePolicy);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptMemoryPagePolicy

// @f4 0x142b488e0
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptMemoryPagePolicy {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BSScriptMemoryPagePolicy[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptMemoryPagePolicy();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptMemoryPagePolicy()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptMemoryPagePolicy, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptMemoryPagePolicy);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptMemoryPagePolicy

// @f4 0x142b48910
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptMemoryPagePolicy {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptMemoryPagePolicy;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptMemoryPagePolicy();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptMemoryPagePolicy()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptMemoryPagePolicy, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptMemoryPagePolicy);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptMemoryPagePolicy

// @f4 0x142b48940
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptMemoryPagePolicy {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptMemoryPagePolicy;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptMemoryPagePolicy();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptMemoryPagePolicy()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptMemoryPagePolicy, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptMemoryPagePolicy);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptMemoryPagePolicy

// @f4 0x142b48970
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptMemoryPagePolicy {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptMemoryPagePolicy[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptMemoryPagePolicy();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptMemoryPagePolicy()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptMemoryPagePolicy, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptMemoryPagePolicy);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptMemoryPagePolicy

// @f4 0x142c07930
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptMemoryPagePolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptMemoryPagePolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptMemoryPagePolicy() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptMemoryPagePolicy); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptMemoryPagePolicy

// @f4 0x142c07940
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptMemoryPagePolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptMemoryPagePolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptMemoryPagePolicy() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptMemoryPagePolicy); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptMemoryPagePolicy

// @f4 0x142c07950
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptMemoryPagePolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptMemoryPagePolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptMemoryPagePolicy() { BSFixedString_dtor(&sSelfVarNameC_BSScriptMemoryPagePolicy); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptMemoryPagePolicy

// @f4 0x142c07960
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptMemoryPagePolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptMemoryPagePolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptMemoryPagePolicy() { BSFixedString_dtor(&sStateVarNameC_BSScriptMemoryPagePolicy); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptMemoryPagePolicy

// @f4 0x142c07970
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptMemoryPagePolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptMemoryPagePolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptMemoryPagePolicy() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptMemoryPagePolicy); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptMemoryPagePolicy
