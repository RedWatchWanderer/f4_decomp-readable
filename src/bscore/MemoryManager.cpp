// Functions of bscore/MemoryManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <malloc.h>

// @f4 0x141b0de20
namespace ns_MemoryManagement_RegisterSink {
struct Object;
struct Owner;
Owner* BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance(Object* object);
void BSTEventSource_MemoryManagement_PMPEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void MemoryManagement_RegisterSink(Object* object)
{
    BSTEventSource_MemoryManagement_PMPEvent_RegisterSink(BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance(object), object);
}
}   // namespace ns_MemoryManagement_RegisterSink

// @f4 0x141b0de50
namespace ns_MemoryManagement_UnregisterSink {
struct Object;
struct Owner;
Owner* BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance(Object* object);
void BSTEventSource_MemoryManagement_PMPEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void MemoryManagement_UnregisterSink(Object* object)
{
    BSTEventSource_MemoryManagement_PMPEvent_UnregisterSink(BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance(object), object);
}
}   // namespace ns_MemoryManagement_UnregisterSink

// @f4 0x141b0de80
namespace ns_MemoryManager_dtor {
// MemoryManager destructor: destroys the global store, its two owned stores and every heap, frees the heap tables
// and clears the heap map.

// Destroys the global store; the 2019 PC symbols give only a folded, unverified name for this address.
void BSThreadEvent_KillSDM();

// A heap or store owned by the memory manager.  src: reasoned name
class UnkMemoryHeap
{
public:
    virtual ~UnkMemoryHeap();
};

// src: PC_PDB_2019 (class name)
class MemoryManager
{
public:
    ~MemoryManager();

    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    bool initialized;               // src: reasoned name
    uint16_t heapCount;             // src: reasoned name
    uint16_t blockHeapCount;        // src: reasoned name
    UnkMemoryHeap** heaps;          // src: reasoned name
    void* unk10;
    void* heapMap[127];             // src: reasoned name
    uint64_t unk410;
    UnkMemoryHeap** blockHeaps;     // src: reasoned name
    uint64_t unk420;
    uint64_t unk428;
    UnkMemoryHeap* unk430;
    UnkMemoryHeap* unk438;
};

// src: PC_PDB_2019 0x140003ec0
void FreeUnalignedMemory(MemoryManager* manager, void* block);

// src: PC_PDB_2019 0x141b0de80
MemoryManager::~MemoryManager()
{
    BSThreadEvent_KillSDM();
    if (unk438) {
        unk438->~UnkMemoryHeap();
        unk438 = 0;
    }
    if (unk430) {
        unk430->~UnkMemoryHeap();
        unk430 = 0;
    }
    if (heaps) {
        while (heapCount > 0) {
            UnkMemoryHeap* heap = heaps[heapCount - 1];
            heaps[heapCount - 1] = 0;
            --heapCount;
            delete heap;
        }
        UnkMemoryHeap** heapTable = heaps;
        FreeUnalignedMemory(&MemoryManager::Instance(), heapTable);
    }
    memset(heapMap, 0, sizeof(heapMap));
    initialized = false;
    if (unk10) {
        FreeUnalignedMemory(&MemoryManager::Instance(), unk10);
    }
    if (blockHeaps) {
        for (uint16_t i = 0; i < blockHeapCount - 1; ++i) {
            delete blockHeaps[i];
            blockHeaps[i] = 0;
        }
        UnkMemoryHeap** blockHeapTable = blockHeaps;
        FreeUnalignedMemory(&MemoryManager::Instance(), blockHeapTable);
    }
}
}   // namespace ns_MemoryManager_dtor

// @f4 0x141b0dff0
namespace ns_MemoryManager_AllocateCompactable {
extern __declspec(thread) bool ThreadLocalSettings_bAllowCleanCompactingStoreST;

bool CompactingStore_Store_AllocateAlign(void* stream, uint64_t unk1, uint64_t unk2, void* target, uint64_t offset, uint64_t size, void* context, bool retry, bool force);
void CompactingStore_Store_FlushBatchDeallocates(void* stream);
void CompactingStore_Store_RequestCompactForSize(void* stream, uint64_t end);
void BSSmallBlockAllocator_RequestDecommit(void* owner);

struct UnkStreamHost
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    void* unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    void* unk430;
    void* unk438;

    int32_t MemoryManager_ProcessMemoryProblem(void* source, int32_t previous, bool* handled, uint64_t offset);
    bool MemoryManager_AllocateCompactable(void* target, uint64_t offset, uint64_t size, void* context, bool retry, bool force);
};

bool UnkStreamHost::MemoryManager_AllocateCompactable(void* target, uint64_t offset, uint64_t size, void* context, bool retry, bool force)
{
    bool ok = false;
    if (unk438)
    {
        int32_t result = 0;
        bool handled = false;
        bool reopened = false;
        while (!(ok = CompactingStore_Store_AllocateAlign(unk438, 0, 0, target, (uint32_t)offset, (uint32_t)size, context, retry, force)) && retry)
        {
            if (reopened)
            {
                ThreadLocalSettings_bAllowCleanCompactingStoreST = false;
                CompactingStore_Store_FlushBatchDeallocates(unk438);
                result = MemoryManager_ProcessMemoryProblem(unk028, result, &handled, offset);
                ThreadLocalSettings_bAllowCleanCompactingStoreST = true;
            }
            else
            {
                if (unk430)
                    BSSmallBlockAllocator_RequestDecommit(unk430);
                CompactingStore_Store_FlushBatchDeallocates(unk438);
                CompactingStore_Store_RequestCompactForSize(unk438, offset + size);
                reopened = force;
                force = true;
            }
        }
    }
    return ok;
}
}   // namespace ns_MemoryManager_AllocateCompactable

// @f4 0x141b0e1e0
namespace ns_MemoryManager_BeginBatchDeallocateCompactable {
// src: reasoned layout: a handler at +0x438
struct Owner {
    char unk000[0x438];
    void* handler;  // 438
};

void CompactingStore_Store_BeginBatchDeallocate(void* handler, void* a, void* b, void* value);

// src: reasoned; CompactingStore_Store_BeginBatchDeallocate on the handler (two null arguments, then the value) when there is one. Name unknown.
void MemoryManager_BeginBatchDeallocateCompactable(const Owner* owner, void* value)
{
    void* handler = owner->handler;
    if (handler) {
        CompactingStore_Store_BeginBatchDeallocate(handler, 0, 0, value);
    }
}
}   // namespace ns_MemoryManager_BeginBatchDeallocateCompactable

// @f4 0x141b0e210
namespace ns_MemoryManager_AllocateCompactablePinned {
struct IMemoryHeap;
struct IMemoryTracker;
namespace CompactingStore
{
    struct Store;
}

extern void* CompactingStore_Store_AllocateAlignPinned(CompactingStore::Store* store, IMemoryTracker* tracker, bool allowSystemAlloc,
                           unsigned __int64 size, unsigned __int64 alignment);
extern unsigned int MemoryManager_ProcessMemoryProblem(class MemoryManager* manager, IMemoryHeap* heap, int flags, bool* allowSystemAlloc,
                                  unsigned __int64 size);

class MemoryManager
{
public:
    void* AllocateCompactablePinned(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
    uint8_t unk00[0x28];
    IMemoryHeap* unk28;
    uint8_t unk30[0x408];
    CompactingStore::Store* pCompactingStore;
};

// src: PC_PDB_2019 0x141b0e210
void* MemoryManager::AllocateCompactablePinned(unsigned __int64 auiSize, unsigned __int64 auiAlignment)
{
    void* result = nullptr;
    unsigned int hint = 0;
    if (pCompactingStore) {
        bool ballowSystemAlloc = false;
        result = CompactingStore_Store_AllocateAlignPinned(pCompactingStore, nullptr, false, (unsigned int)auiSize, (unsigned int)auiAlignment);
        while (!result) {
            hint = MemoryManager_ProcessMemoryProblem(this, unk28, hint, &ballowSystemAlloc, auiSize);
            result = CompactingStore_Store_AllocateAlignPinned(pCompactingStore, nullptr, false, (unsigned int)auiSize, (unsigned int)auiAlignment);
        }
    }
    return result;
}
}   // namespace ns_MemoryManager_AllocateCompactablePinned

// @f4 0x141b0e2f0
namespace ns_MemoryManager_SetExternalHavokAllocator {
struct Obj {
    char m_pad_0x0[0x440];
    void* m_value;
};

void MemoryManager_SetExternalHavokAllocator(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_MemoryManager_SetExternalHavokAllocator

// @f4 0x141b0e300
namespace ns_MemoryManager_GetExternalHavokAllocatorStats {
class Provider {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void** result);
};

// src: reasoned layout: a provider at +0x440
struct Owner {
    char unk000[0x440];
    Provider* provider;  // 440
};

// src: reasoned; asks the provider (slot 2) for *result, or stores null without one. Name unknown.
void MemoryManager_GetExternalHavokAllocatorStats(const Owner* owner, void** result)
{
    Provider* provider = owner->provider;
    if (provider) {
        provider->Slot02(result);
        return;
    }
    *result = 0;
}
}   // namespace ns_MemoryManager_GetExternalHavokAllocatorStats

// @f4 0x141b0e330
namespace ns_MemoryManager_QExternalHavokAllocator {
struct Obj {
    char m_pad_0x0[0x440];
    void* m_value;
};

void* MemoryManager_QExternalHavokAllocator(Obj* self) { return self->m_value; }
}   // namespace ns_MemoryManager_QExternalHavokAllocator

// @f4 0x141b0e340
namespace ns_MemoryManager_CleanPools {
struct Part;
void BSSmallBlockAllocator_RequestDecommit(Part* part);

// An object with an optional part at +0x430.  src: reasoned name
struct Owner {
    char unknown000[0x430];
    Part* part;

    void MemoryManager_CleanPools();
};

// Hands the part on when there is one.
void Owner::MemoryManager_CleanPools()
{
    if (part)
        BSSmallBlockAllocator_RequestDecommit(part);
}
}   // namespace ns_MemoryManager_CleanPools

// @f4 0x141b0e360
namespace ns_MemoryManager_CleanCompactingStore {
extern __declspec(thread) bool ThreadLocalSettings_bAllowCleanCompactingStoreST;  // per-thread flag

struct HeapImpl
{
	void CompactingStore_Store_FlushBatchDeallocates();
	void CompactingStore_Store_RequestDecommit(bool a_flag);
};

// src: reasoned - forwards to the implementation at +0x438; the second step only on threads with the flag set.
struct HeapWrapper
{
	void MemoryManager_CleanCompactingStore(bool a_flag);

	uint8_t   unk000[0x438];
	HeapImpl* impl;  // 438
};

void HeapWrapper::MemoryManager_CleanCompactingStore(bool a_flag)
{
	if (impl) {
		impl->CompactingStore_Store_FlushBatchDeallocates();
		if (ThreadLocalSettings_bAllowCleanCompactingStoreST)
			impl->CompactingStore_Store_RequestDecommit(a_flag);
	}
}
}   // namespace ns_MemoryManager_CleanCompactingStore

// @f4 0x141b0e3d0
namespace ns_MemoryManager_CompactCompactingStore {
void CompactingStore_Store_FlushBatchDeallocates(void* session);
void CompactingStore_Store_RequestFullCompact(void* session);

struct Owner {
    char unk000[0x438];
    void* session;  // 438
};

// src: reasoned; CompactingStore_Store_FlushBatchDeallocates then CompactingStore_Store_RequestFullCompact on the session when there is one. Name unknown.
void MemoryManager_CompactCompactingStore(const Owner* owner)
{
    if (owner->session) {
        CompactingStore_Store_FlushBatchDeallocates(owner->session);
        CompactingStore_Store_RequestFullCompact(owner->session);
    }
}
}   // namespace ns_MemoryManager_CompactCompactingStore

// @f4 0x141b0e410
namespace ns_MemoryManager_StepCompactingStoreMerge {
void CompactingStore_Store_FlushBatchDeallocates(void* session);
void CompactingStore_Store_RequestStepMerge(void* session);

struct Owner {
    char unk000[0x438];
    void* session;  // 438
};

// src: reasoned; CompactingStore_Store_FlushBatchDeallocates then CompactingStore_Store_RequestStepMerge on the session when there is one. Name unknown.
void MemoryManager_StepCompactingStoreMerge(const Owner* owner)
{
    if (owner->session) {
        CompactingStore_Store_FlushBatchDeallocates(owner->session);
        CompactingStore_Store_RequestStepMerge(owner->session);
    }
}
}   // namespace ns_MemoryManager_StepCompactingStoreMerge

// @f4 0x141b0e570
namespace ns_MemoryManager_GetHeapStats {
class DispatchInterface_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint8_t MemoryManager_GetHeapStats(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x2);
    if (!(static_cast<uint32_t>(arg2) >= static_cast<uint32_t>(value1))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
        if (!(value3 == 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            const uint64_t callResult1 = reinterpret_cast<DispatchInterface_34*>(value3)->Invoke(arg4);
            return 1;
        }
        return 0;
    }
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg1 + 0x4);
    if (!((static_cast<uint32_t>(arg2) - static_cast<uint32_t>(value1)) >= static_cast<uint32_t>(value2))) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x418);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + (static_cast<uint64_t>((static_cast<uint32_t>(arg2) - static_cast<uint32_t>(value1))) * 8));
        if (!(value4 == 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
            const uint64_t callResult1 = reinterpret_cast<DispatchInterface_34*>(value4)->Invoke(arg4);
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_MemoryManager_GetHeapStats

// @f4 0x141b0e5c0
namespace ns_MemoryManager_GetPhysicalHeapStats {
class Handler {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void Handle(void* data, void* extra);
};

struct HandlerStack {
    bool MemoryManager_GetPhysicalHeapStats(uint32_t index, void* extra, void* data);

    uint16_t unk00;
    uint16_t localCount;
    uint16_t globalCount;
    uint16_t pad06;
    Handler** local;
    uint8_t unk10[0x408];
    Handler** global;
};

// Dispatches data to the handler at index.
bool HandlerStack::MemoryManager_GetPhysicalHeapStats(uint32_t index, void* extra, void* data) {
    uint32_t base = localCount;
    uint32_t slot = base + index;
    Handler* handler;
    if (slot < base) {
        handler = local[slot];
    } else {
        slot -= base;
        if (slot >= globalCount) {
            return false;
        }
        handler = global[slot];
    }
    if (handler) {
        handler->Handle(data, extra);
        return true;
    }
    return false;
}
}   // namespace ns_MemoryManager_GetPhysicalHeapStats

// @f4 0x141b0e610
namespace ns_MemoryManager_GetDefaultHeapStats {
class DispatchInterface_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint8_t MemoryManager_GetDefaultHeapStats(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x2);
    if (!(static_cast<uint32_t>(arg2) >= static_cast<uint32_t>(value1))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
        if (!(value3 == 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            const uint64_t callResult1 = reinterpret_cast<DispatchInterface_34*>(value3)->Invoke(arg4);
            return 1;
        }
        return 0;
    }
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg1 + 0x4);
    if (!((static_cast<uint32_t>(arg2) - static_cast<uint32_t>(value1)) >= static_cast<uint32_t>(value2))) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x418);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + (static_cast<uint64_t>((static_cast<uint32_t>(arg2) - static_cast<uint32_t>(value1))) * 8));
        if (!(value4 == 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
            const uint64_t callResult1 = reinterpret_cast<DispatchInterface_34*>(value4)->Invoke(arg4);
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_MemoryManager_GetDefaultHeapStats

// @f4 0x141b0e660
namespace ns_MemoryManager_GetCompactingStoreHeapStats {
void CompactingStore_Store_GetHeapStats(void* session, void* value, bool flag);

struct Owner {
    char unk000[0x438];
    void* session;  // 438
};

// src: reasoned; CompactingStore_Store_GetHeapStats on the session with the value and flag; true when there is a session. Name unknown.
bool MemoryManager_GetCompactingStoreHeapStats(const Owner* owner, bool flag, void* value)
{
    void* session = owner->session;
    bool ok = session != 0;
    if (ok) {
        CompactingStore_Store_GetHeapStats(session, value, flag);
    }
    return ok;
}
}   // namespace ns_MemoryManager_GetCompactingStoreHeapStats

// @f4 0x141b0e6a0
namespace ns_MemoryManager_GetCompactingStoreMemoryStats {
class Session {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void** result);
};

struct Owner {
    char unk000[0x438];
    Session* session;  // 438
};

// src: reasoned; asks the session (slot 2) for *result, or stores null; true when there is a session. Name unknown.
bool MemoryManager_GetCompactingStoreMemoryStats(const Owner* owner, void** result)
{
    Session* session = owner->session;
    bool ok = session != 0;
    if (ok) {
        session->Slot02(result);
    } else {
        *result = 0;
    }
    return ok;
}
}   // namespace ns_MemoryManager_GetCompactingStoreMemoryStats

// @f4 0x141b0e700
namespace ns_MemoryManager_QPoolExists {
// An object with an optional array at +0x430.  src: reasoned name
struct Holder {
    char pad00[0x430];  // +0x000
    void* array;        // +0x430
};

// Returns the number of entries in the array.  src: reasoned name
extern "C" uint32_t BSSmallBlockAllocator_QTotalPools(void* array);

// Reports whether the index is inside the holder's array.  src: reasoned name
bool IsValidIndex(Holder* self, uint32_t index)
{
    void* array = self->array;
    if (array != NULL && index < BSSmallBlockAllocator_QTotalPools(array))
        return true;

    return false;
}
}   // namespace ns_MemoryManager_QPoolExists

// @f4 0x141b0e7a0
namespace ns_MemoryManager_GetPoolContextInfo {
extern "C" void* __cdecl memset(void* destination, int value, unsigned long long size);

// src: reasoned; clears the 0x1fc-byte block and returns false. Name unknown.
bool MemoryManager_GetPoolContextInfo(void* unused0, void* unused1, void* block)
{
    memset(block, 0, 0x1fc);
    return false;
}
}   // namespace ns_MemoryManager_GetPoolContextInfo

// @f4 0x141b0e7d0
namespace ns_MemoryManager_Size {
// src: PC_PDB_2019 (IMemoryHeap: the size query is its second virtual)
class IMemoryHeap {
public:
    virtual ~IMemoryHeap();
    virtual size_t Size(const void* apPtr) const;
};

// src: PC_PDB_2019 (BSSmallBlockAllocator: the size query is its second virtual)
class BSSmallBlockAllocator {
public:
    virtual ~BSSmallBlockAllocator();
    virtual size_t Size(const void* apPtr) const;

    // src: BSSmallBlockAllocator::QBlockInStore
    bool QBlockInStore(const void* apPtr) const;
};

namespace CompactingStore {
// The compacting store: the pinned block range sits at 0x10..0x20.
class Store {
public:
    // src: CompactingStore::Store::QSizePinned
    size_t QSizePinned(const void* apPtr) const;

    uint8_t unk00[0x10];
    const void* pPinnedBegin;   // 10
    uint8_t unk18[8];
    const void* pPinnedEnd;     // 20
};
}  // namespace CompactingStore

// Address handed out for zero-byte allocations; it flips between two values each time it is handed out.
extern void* pZeroAddress_2;

inline void* NextZeroAddress()
{
    void* address = pZeroAddress_2;
    pZeroAddress_2 = (void*)((uintptr_t)pZeroAddress_2 ^ 0x10);
    return address;
}

// src: PC_PDB_2019 (layout, 0x480 bytes)
class MemoryManager {
public:
    size_t Size(const void* apPtr) const;

    // src: MemoryManager::GetHeapForPointer
    IMemoryHeap* GetHeapForPointer(const void* apPtr) const;
    // src: MemoryManager::GetHeapForPhysicalPointer
    IMemoryHeap* MemoryManager_GetHeapForPhysicalPointer(const void* apPtr) const;

    uint8_t unk000[0x430];
    BSSmallBlockAllocator* pSmallBlockAllocator;   // 430
    CompactingStore::Store* pCompactingStore;      // 438
    uint8_t unk440[0x40];
};

// Size of the block at apPtr: asks the small block allocator, the compacting store, then the heap or physical
// heap that owns the pointer; the zero-size addresses are 0 bytes and anything else came from the CRT.
// src: PC_PDB_2019 0x141b0e7d0
size_t MemoryManager::Size(const void* apPtr) const
{
    if (pSmallBlockAllocator && pSmallBlockAllocator->QBlockInStore(apPtr))
        return pSmallBlockAllocator->Size(apPtr);
    if (pCompactingStore && apPtr >= pCompactingStore->pPinnedBegin && apPtr <= pCompactingStore->pPinnedEnd)
        return pCompactingStore->QSizePinned(apPtr);
    IMemoryHeap* heap = GetHeapForPointer(apPtr);
    if (heap)
        return heap->Size(apPtr);
    heap = MemoryManager_GetHeapForPhysicalPointer(apPtr);
    if (heap)
        return heap->Size(apPtr);
    if (apPtr == NextZeroAddress() || apPtr == NextZeroAddress())
        return 0;
    return _msize((void*)apPtr);
}
}   // namespace ns_MemoryManager_Size

// @f4 0x141b0e8e0
namespace ns_MemoryManager_OutputDebugInfo {
// Stub that always reports zero.
int MemoryManager_OutputDebugInfo() { return 0; }
}   // namespace ns_MemoryManager_OutputDebugInfo

// @f4 0x141b0e8f0
namespace ns_MemoryManager_GetMemoryInThreadStacks {
int MemoryManager_GetMemoryInThreadStacks()
{
    return 0;
}
}   // namespace ns_MemoryManager_GetMemoryInThreadStacks

// @f4 0x141b0e900
namespace ns_MemoryManager_SetReallocOnCrossPageBoundary {
extern __declspec(thread) uint8_t ThreadLocalSettings_bReallocOnCrossPageBoundaryST;
extern __declspec(thread) uint32_t ThreadLocalSettings_uiReallocOnCrossPageBoundaryPaddingST;

void MemoryManager_SetReallocOnCrossPageBoundary(uint64_t arg1, uint64_t arg2)
{
    ThreadLocalSettings_bReallocOnCrossPageBoundaryST = static_cast<uint8_t>(arg1);
    ThreadLocalSettings_uiReallocOnCrossPageBoundaryPaddingST = static_cast<uint32_t>(arg2);
}
}   // namespace ns_MemoryManager_SetReallocOnCrossPageBoundary

// @f4 0x141b0e930
namespace ns_MemoryManager_EnableFailedAlloc {
extern __declspec(thread) bool ThreadLocalSettings_bEnableFailedAllocST;

// src: reasoned; sets the thread-local flag and returns its previous value. Name unknown.
bool MemoryManager_EnableFailedAlloc(bool value)
{
    bool previous = ThreadLocalSettings_bEnableFailedAllocST;
    ThreadLocalSettings_bEnableFailedAllocST = value;
    return previous;
}
}   // namespace ns_MemoryManager_EnableFailedAlloc

// @f4 0x141b0e960
namespace ns_MemoryManager_GetHeapByIndex {
struct Table {
    unsigned short unk00;     // 00
    unsigned short local;     // 02
    unsigned short remote;    // 04
    unsigned short unk06;     // 06
    void** localItems;        // 08
    char unk010[0x408];
    void** remoteItems;       // 418
};

// src: reasoned; item i from the first list, then from the second, or null past both. Name unknown.
void* MemoryManager_GetHeapByIndex(const Table* table, unsigned int i)
{
    if (i < table->local) {
        return table->localItems[i];
    }
    i -= table->local;
    if (i < table->remote) {
        return table->remoteItems[i];
    }
    return 0;
}
}   // namespace ns_MemoryManager_GetHeapByIndex

// @f4 0x141b0e9a0
namespace ns_MemoryManager_GetHeapForPointer {
// src: PC_PDB_2019 0x141b0e9a0
// Finds the heap that owns a pointer by asking each registered heap in turn.

class IMemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual bool PointerInHeap(const void* apMem) const;
};

class MemoryManager
{
public:
    IMemoryHeap* GetHeapForPointer(const void* apMem) const;

    bool bInitialized;
    uint8_t unk01;
    uint16_t usNumHeaps;
    uint32_t unk04;
    IMemoryHeap** ppHeaps;
};

IMemoryHeap* MemoryManager::GetHeapForPointer(const void* apMem) const
{
    IMemoryHeap* pHeap = 0;
    for (uint16_t i = 0; i < usNumHeaps && !pHeap; ++i)
    {
        IMemoryHeap* pCandidate = ppHeaps[i];
        if (pCandidate->PointerInHeap(apMem))
            pHeap = pCandidate;
    }
    return pHeap;
}
}   // namespace ns_MemoryManager_GetHeapForPointer

// @f4 0x141b0ea30
namespace ns_MemoryManager_GetHeapForPhysicalPointer {
class Item
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual bool Matches(void* key);    // 0x50
};

struct Container
{
    char pad00[4];
    uint16_t count;                     // 0x04
    char pad06[0x412];
    Item** items;             // 0x418
};

Item* MemoryManager_GetHeapForPhysicalPointer(Container* self, void* key)
{
    Item* result = 0;
    for (uint16_t i = 0; i < self->count; ++i)
    {
        if (result)
            break;
        if (self->items[i]->Matches(key))
            result = self->items[i];
    }
    return result;
}
}   // namespace ns_MemoryManager_GetHeapForPhysicalPointer

// @f4 0x141b0ec90
namespace ns_MemoryManager_AutoScrapBuffer_ctor_void {
extern uintptr_t pZeroAddress_2;

// A scrap buffer handle: the buffer it holds.  src: modding community (CommonLibF4 MemoryManager::AutoScrapBuffer)
class AutoScrapBuffer {
public:
    AutoScrapBuffer();

    void* ptr;
};

// Takes the current scrap buffer and flips the shared selector to the other one.  src: modding community (CommonLibF4 + Address Library, AutoScrapBuffer::Ctor)
AutoScrapBuffer::AutoScrapBuffer()
{
    void* current = reinterpret_cast<void*>(pZeroAddress_2);
    pZeroAddress_2 ^= 0x10;
    ptr = current;
}
}   // namespace ns_MemoryManager_AutoScrapBuffer_ctor_void

// @f4 0x141b0ecc0
namespace ns_MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64 {
extern uintptr_t pZeroAddress_2;
extern "C" void* MemoryManager_Instance(void);
extern "C" void* MemoryManager_GetThreadScrapHeap(void*);
extern "C" void* ScrapHeap_Allocate_u_int64_u_int64(void*, uint64_t, uint64_t);

struct AutoScrapBuffer
{
    void* pPtr;
};

AutoScrapBuffer* MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(AutoScrapBuffer* result, uint64_t auiSize, uint64_t auiAlignment)
{
    if (auiSize == 0)
    {
        uintptr_t newValue = pZeroAddress_2 ^ 0x10;
        uintptr_t oldValue = pZeroAddress_2;
        pZeroAddress_2 = newValue;
        result->pPtr = (void*)oldValue;
        return result;
    }

    void* memoryManager = MemoryManager_Instance();
    void* scrapHeap = MemoryManager_GetThreadScrapHeap(memoryManager);
    result->pPtr = ScrapHeap_Allocate_u_int64_u_int64(scrapHeap, auiSize, auiAlignment);
    return result;
}
}   // namespace ns_MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64

// @f4 0x141b0ed40
namespace ns_MemoryManager_AutoScrapBuffer_dtor {
extern uintptr_t pZeroAddress_2;
void* MemoryManager_Instance();
void* MemoryManager_GetThreadScrapHeap(void* owner);
void ScrapHeap_Deallocate(void* table, uintptr_t value);

// src: reasoned name (releases a non-sentinel entry through the global table)
void MemoryManager_AutoScrapBuffer_dtor(uintptr_t* entry)
{
    uintptr_t value = *entry;
    bool isEmpty = value == (pZeroAddress_2 ^ 0x10);
    bool isSentinel = value == pZeroAddress_2;
    if (!(isEmpty | isSentinel))
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance()), value);
}
}   // namespace ns_MemoryManager_AutoScrapBuffer_dtor

// @f4 0x141b0edb0
namespace ns_MemoryManager_CreatePoolStore {
struct Object;

struct Object
{
	char pad00[0x430];
	unsigned __int64 u430;
};

extern char cpoolStoreBuffer[];
unsigned __int64 BSSmallBlockAllocator_ctor(void*);

void MemoryManager_CreatePoolStore(Object* apThis)
{
	unsigned __int64 r0 = BSSmallBlockAllocator_ctor(cpoolStoreBuffer);
	unsigned __int64 v0 = r0;
	apThis->u430 = v0;
}
}   // namespace ns_MemoryManager_CreatePoolStore

// @f4 0x141b0ede0
namespace ns_MemoryManager_CreateCompactingStore {
extern char ccompactingStoreBuffer;

void* CompactingStore_Store_ctor(void* manager, unsigned long long a, unsigned long long b);

struct Owner {
    char unk000[0x438];
    void* session;  // 438
};

// src: reasoned; creates the session through the global manager (CompactingStore_Store_ctor with the two widened values). Name unknown.
void MemoryManager_CreateCompactingStore(Owner* owner, unsigned int a, unsigned int b)
{
    owner->session = CompactingStore_Store_ctor(&ccompactingStoreBuffer, a, b);
}
}   // namespace ns_MemoryManager_CreateCompactingStore

// @f4 0x141b0ef50
namespace ns_MemoryManager_Initialize {
struct MemoryManager;

struct MemoryManager
{
    int8_t m0; // +0x0
    __forceinline MemoryManager& operator=(const MemoryManager& rhs_) { m0 = (&rhs_.m0)[0]; return *this; }
    ~MemoryManager() throw() {}
    __forceinline MemoryManager(const MemoryManager& rhs_) { m0 = (&rhs_.m0)[0]; }
    MemoryManager() {}
};

extern __declspec(thread) volatile uint32_t etMemContextS_2;
void MemoryManager_SpecifyPools(void*);
void MemoryManager_SpecifyMemoryLayout(void*);

void MemoryManager_Initialize(MemoryManager* apThis)
{
    MemoryManager_SpecifyMemoryLayout(apThis);
    (&apThis->m0)[0] = 1;
    MemoryManager_SpecifyPools(apThis);
    etMemContextS_2 = etMemContextS_2;
}
}   // namespace ns_MemoryManager_Initialize

// @f4 0x142bfd390
namespace ns_atexit_BSTSingletonImplicit_instance_MemoryManager {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance;
void BSTEventSource_MemoryManagement_PMPEvent_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_MemoryManager() { BSTEventSource_MemoryManagement_PMPEvent_dtor(&BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_MemoryManager
