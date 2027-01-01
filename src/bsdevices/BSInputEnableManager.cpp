// Functions of bsdevices/BSInputEnableManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <cstdint>
#include "BSFixedString.h"
#include <stdint.h>
#include <stddef.h>
#include <emmintrin.h>
#include "shared/BSTArrayIterator.h"
#include "shared/StreamBuffer.h"
#include "shared/SmartPtr.h"
#include "shared/QueueEntry.h"
#include "fields/BSInputEnableManager.h"
#include "types/BSInputEnableLayer.h"
#include "enums/UserEvents.h"

template <class L, class R> struct ArrayEqualFunctor;
template <class T0> class BSTEventSink;
class InputEnableLayerDestroyedEvent;
class OtherEventEnabledEvent;
class UserEventEnabledEvent;

// @f4 0x141b20510  bsdevices/BSInputEnableManager.cpp:70
namespace ns_BSInputEnableManager_ctor {
struct BSInputEnableManager;
extern BSInputEnableManager *BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *,
                          BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> &,
                          unsigned, unsigned);
extern __declspec(thread) unsigned etMemContextS;
struct Heap;
extern Heap MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(Heap *, unsigned *);
extern void *MemoryManager_Allocate(Heap *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(Heap *, void *, bool);
extern void BSInputEnableManager_LayerFreed(BSInputEnableManager *, unsigned);
struct BSInputEnableLayer {
  unsigned id;
  long references;
  explicit BSInputEnableLayer(unsigned n) : id(n), references(0) {}
  void release() {
    long remaining = _InterlockedDecrement(&references);
    if (remaining == 1)
      BSInputEnableManager_LayerFreed(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, id);
    else if (!remaining) {
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
      MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
  }
};
struct LayerHandle {
  BSInputEnableLayer *layer;
  LayerHandle() : layer(0) {}
  void set(BSInputEnableLayer *p) {
    BSInputEnableLayer *old = layer;
    if (p != old) {
      if (p)
        _InterlockedIncrement(&p->references);
      layer = p;
      if (old)
        old->release();
    }
  }
};

struct InputLock {
  volatile BSSpinLock lock;
  InputLock() {
    lock.owningThread = 0;
    lock.lockCount = 0;
  }
};
template <class T> struct InputArray {
  BSTArrayHeapAllocator storage;
  BSTArrayBase elements;
  InputArray() {
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&elements);
  }
  explicit InputArray(unsigned count) {
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&elements);
    elements.size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&storage);
    if (BSTArrayBase_InitialReserve(&elements, allocator, count, sizeof(T))) {
      T *dst = static_cast<T *>(storage.data);
      for (unsigned i = 0; i < count; ++i)
        new (dst + i) T();
      elements.size = count;
    }
  }
};
template <class Event> struct InputEventSource {
  InputLock lock;
  InputArray<void *> sinks, pendingRegisters, pendingUnregisters;
  bool notifying;
  InputEventSource() : notifying(false) {}
};
struct LayerFlags {
  unsigned userEvents, otherEvents;
  LayerFlags() : userEvents(0), otherEvents(0) {}
  LayerFlags(unsigned u, unsigned o) : userEvents(u), otherEvents(o) {}
};
struct SingletonTraits {};
struct SingletonStorage {};
struct InputSingleton : SingletonTraits, SingletonStorage {
  InputSingleton();
};
struct InputNames;
extern void BSTArray_BSFixedString_BSTArrayHeapAllocator_InitialSetup(InputNames *, unsigned, unsigned);
struct InputNames : InputArray<const char *> {
  explicit InputNames(bool debug) {
    unsigned n = debug ? 100 : 0;
    BSTArray_BSFixedString_BSTArrayHeapAllocator_InitialSetup(this, n, n);
  }
};
struct BSInputEnableManager
    : InputSingleton,
      InputEventSource<struct UserEventEnabledEvent>,
      InputEventSource<struct OtherEventEnabledEvent>,
      InputEventSource<struct InputEnableLayerDestroyedEvent> {
  InputLock kCacheLock;
  LayerFlags cached, forced;
  InputLock kLayerLock;
  InputArray<LayerFlags> kLayers;
  InputArray<LayerHandle> kLayerWrappers;
  InputNames kDebugNames;
  bool IsCurrentlyInSaveLoad;
  BSInputEnableManager(bool debugNames);
};
inline InputSingleton::InputSingleton() {
  BSTSingletonSDMBase_pinstanceS_BSInputEnableManager = static_cast<BSInputEnableManager *>(this);
}
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned value) : previous(etMemContextS) {
    etMemContextS = value;
  }
  void restore() { etMemContextS = previous; }
};
// src: modding community, input enable manager layout
BSInputEnableManager::BSInputEnableManager(bool abEnableDebugNames)
    : cached(~0u, ~0u), forced(0, 0), kLayers(100), kLayerWrappers(100),
      kDebugNames(abEnableDebugNames), IsCurrentlyInSaveLoad(false) {
  MemoryContext context(86);
  for (unsigned uicurLayer = 0; uicurLayer < 100; ++uicurLayer) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void *memory =
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSInputEnableLayer), 0, false);
    BSInputEnableLayer *layer = new (memory) BSInputEnableLayer(uicurLayer);
    static_cast<LayerHandle *>(kLayerWrappers.storage.data)[uicurLayer].set(layer);
  }
  context.restore();
}
}   // namespace ns_BSInputEnableManager_ctor

// @f4 0x141b20980  bsdevices/BSInputEnableManager.cpp:108
namespace ns_BSInputEnableManager_UnregisterForOtherEventEnabled {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void BSTEventSource_OtherEventEnabledEvent_UnregisterSink(void* member, void* arg);

struct BSInputEnableManager {
	char pad[0x60];
	char member[1];

	void BSInputEnableManager_UnregisterForOtherEventEnabled(void* arg);
};

void BSInputEnableManager::BSInputEnableManager_UnregisterForOtherEventEnabled(void* apSink)
{
	uint32_t saved = etMemContextS;
	etMemContextS = 0x56;
	BSTEventSource_OtherEventEnabledEvent_UnregisterSink(member, apSink);
	etMemContextS = saved;
}
}   // namespace ns_BSInputEnableManager_UnregisterForOtherEventEnabled

// @f4 0x141b209d0  bsdevices/BSInputEnableManager.cpp:116
namespace ns_BSInputEnableManager_RegisterForLayerDestroyed {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSSpinLock
{
    void BSTEventSource_InputEnableLayerDestroyedEvent_RegisterSink(void* a) throw();
};

struct BSInputEnableManager
{
    char pad00[0xb8];
    BSSpinLock part;            // 0xb8

    void BSInputEnableManager_RegisterForLayerDestroyed(void* a);
};

void BSInputEnableManager::BSInputEnableManager_RegisterForLayerDestroyed(void* apSink)
{
    ScopedMemoryContext scope(0x56);
    part.BSTEventSource_InputEnableLayerDestroyedEvent_RegisterSink(apSink);
}
}   // namespace ns_BSInputEnableManager_RegisterForLayerDestroyed

// @f4 0x141b20a20  bsdevices/BSInputEnableManager.cpp:124
namespace ns_BSInputEnableManager_UnregisterForLayerDestroyed {
// Thread-local dword at slot 0x9c0; the container updated below hangs off this + 0xb8.
extern __declspec(thread) uint32_t etMemContextS;

void BSTEventSource_InputEnableLayerDestroyedEvent_UnregisterSink(void* array, void* item);

// Updates the container while the thread-local slot holds a fixed marker value.
void BSInputEnableManager_UnregisterForLayerDestroyed(char* self, void* apSink)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x56;
    BSTEventSource_InputEnableLayerDestroyedEvent_UnregisterSink(self + 0xb8, apSink);
    etMemContextS = saved;
}
}   // namespace ns_BSInputEnableManager_UnregisterForLayerDestroyed

// @f4 0x141b20a70  bsdevices/BSInputEnableManager.cpp:134
namespace ns_BSInputEnableManager_AllocateNewLayer {
class BSInputEnableManager;
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern __declspec(thread) int etMemContextS;
extern unsigned char BSInputEnableManager_DebugNameFunctor_lambda_51898d9d_vftable[];
void BSInputEnableManager_AllocateNewLayerImpl(void*, void*, void*);

void BSInputEnableManager_AllocateNewLayer(BSInputEnableManager* apArg1, void* arpNewLayer, void* asDebugName)
{
    StackObj20 tmp;
    void* tmp2;
    int value = etMemContextS;
    tmp2 = &asDebugName;
    (&tmp.m0)[0] = BSInputEnableManager_DebugNameFunctor_lambda_51898d9d_vftable;
    (&tmp.m8)[0] = &tmp2;
    etMemContextS = 0x56;
    BSInputEnableManager_AllocateNewLayerImpl(apArg1, arpNewLayer, &tmp);
    etMemContextS = value;
}
}   // namespace ns_BSInputEnableManager_AllocateNewLayer

// @f4 0x141b20ae0  bsdevices/BSInputEnableManager.cpp:187
namespace ns_BSInputEnableManager_IsLayerInUse {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint8_t flag);

struct BSInputEnableLayer
{
    uint32_t uiLayerID;
    uint32_t uiRefCount;
};

struct BSInputEnableManager
{
    uint8_t unk000[0x128];
    BSSpinLock kLayerLock;
    uint8_t unk130[0x18];
    BSInputEnableLayer** kLayerWrappers_pBuffer;
    uint8_t unk150[0x08];
    uint32_t kLayerWrappers_iSize;
    bool IsLayerInUse(uint32_t index);
};

bool BSInputEnableManager::IsLayerInUse(uint32_t auiLayerID)
{
    BSSpinLock* lock = &this->kLayerLock;
    bool result = false;

    BSSpinLock_Lock(lock, 0);

    if (auiLayerID < kLayerWrappers_iSize)
    {
        BSInputEnableLayer* entry = kLayerWrappers_pBuffer[auiLayerID];
        result = entry->uiRefCount > 1;
    }

    if (lock != 0)
    {
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0)
        {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return result;
}
}   // namespace ns_BSInputEnableManager_IsLayerInUse

// @f4 0x141b20b70  bsdevices/BSInputEnableManager.cpp:200
namespace ns_BSInputEnableManager_GetLayer {
// src: PC_PDB_2019 0x141b20b70

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct BSInputEnableLayer {
    uint32_t uiLayerID;
    uint32_t uiRefCount;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_BSInputEnableLayer_Release(BSInputEnableLayer* a_layer);

struct BSTSmartPointer_BSInputEnableLayer {
    BSInputEnableLayer* pPtr;
    void Reset() {
        if (pPtr) {
            BSInputEnableLayer* old = pPtr;
            pPtr = nullptr;
            BSTSmartPointerIntrusiveRefCount_BSInputEnableLayer_Release(old);
        }
    }
    BSTSmartPointer_BSInputEnableLayer& operator=(const BSTSmartPointer_BSInputEnableLayer& a_rhs) {
        if (a_rhs.pPtr != pPtr) {
            BSInputEnableLayer* old = pPtr;
            BSInputEnableLayer* rhs = a_rhs.pPtr;
            if (rhs) {
                _InterlockedIncrement(reinterpret_cast<long*>(&rhs->uiRefCount));
            }
            pPtr = rhs;
            BSTSmartPointerIntrusiveRefCount_BSInputEnableLayer_Release(old);
        }
        return *this;
    }
};

struct BSTArray {
    BSTSmartPointer_BSInputEnableLayer* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk0C;
    uint32_t iSize;
};

struct BSInputEnableManager {
    uint64_t uiLayerID[0x128 / 8];
    BSSpinLock kLayerLock;
    uint64_t kLayers[(0x148 - 0x130) / 8];
    BSTArray kLayerWrappers;

    bool GetLayer(uint32_t a_idx, BSTSmartPointer_BSInputEnableLayer& a_out);
};

bool BSInputEnableManager::GetLayer(uint32_t auiLayerID, BSTSmartPointer_BSInputEnableLayer& arpLayer) {
    arpLayer.Reset();
    LockGuard guard(&kLayerLock);
    if (auiLayerID < kLayerWrappers.iSize && kLayerWrappers.pBuffer[auiLayerID].pPtr->uiRefCount > 1) {
        arpLayer = kLayerWrappers.pBuffer[auiLayerID];
    }
    return arpLayer.pPtr != nullptr;
}
}   // namespace ns_BSInputEnableManager_GetLayer

// @f4 0x141b20c40  bsdevices/BSInputEnableManager.cpp:244
namespace ns_BSInputEnableManager_GetLayerFromIDAlways {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Object;
void BSTSmartPointerIntrusiveRefCount_BSInputEnableLayer_Release(Object* object) throw();      // release

struct BSTSmartPointer_BSInputEnableLayer
{
    Object* pPtr;
};

struct BSInputEnableManager;

// Search state handed to the lookup.
struct Request
{
    const uint32_t* auiLayerID;
    BSInputEnableManager* __this;
    BSTSmartPointer_BSInputEnableLayer* arpNewLayer;
};

void BSInputEnableManager_NotifyLayerChanged_lambda_614d467d(BSInputEnableManager* manager, Request* request, void* arg) throw();

struct BSInputEnableManager
{
    bool BSInputEnableManager_GetLayerFromIDAlways(uint32_t key, BSTSmartPointer_BSInputEnableLayer* result);
};

bool BSInputEnableManager::BSInputEnableManager_GetLayerFromIDAlways(uint32_t auiLayerID, BSTSmartPointer_BSInputEnableLayer* arpNewLayer)
{
    ScopedMemoryContext scope(0x56);
    if (Object* old = arpNewLayer->pPtr)
    {
        arpNewLayer->pPtr = 0;
        BSTSmartPointerIntrusiveRefCount_BSInputEnableLayer_Release(old);
    }
    Request request = { &auiLayerID, this, arpNewLayer };
    BSInputEnableManager_NotifyLayerChanged_lambda_614d467d(this, &request, 0);
    return arpNewLayer->pPtr != 0;
}
}   // namespace ns_BSInputEnableManager_GetLayerFromIDAlways

// @f4 0x141b20ce0  bsdevices/BSInputEnableManager.cpp:266
namespace ns_BSInputEnableManager_UserEventEnabled {
void BSSpinLock_Lock(BSSpinLock* lock, int unk);

struct BSInputEnableManager
{
    uint8_t unk000[0x110];
    BSSpinLock kCacheLock;
    uint8_t unk118[0x120 - 0x118 - 0x8 + 0x8];
    bool UserEventEnabled(uint32_t flags);
};

bool BSInputEnableManager::UserEventEnabled(uint32_t auiUserEventFlags)
{
    BSSpinLock* lock = &this->kCacheLock;
    BSSpinLock_Lock(lock, 0);

    bool bretVal = (((fields::BSInputEnableManager *)this)->uiForceEnableInputUserEventsFlags & auiUserEventFlags) != 0;
    if (!bretVal)
    {
        uint32_t mask = ((fields::BSInputEnableManager *)this)->uiCachedInputUserEventsFlags;
        bretVal = (mask & auiUserEventFlags) == auiUserEventFlags;
    }

    if (lock != nullptr)
    {
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0)
        {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return bretVal;
}
}   // namespace ns_BSInputEnableManager_UserEventEnabled

// @f4 0x141b20d70  bsdevices/BSInputEnableManager.cpp:278
namespace ns_BSInputEnableManager_OtherEventEnabled {
struct BSInputEnableManager {
    char unknown0[0x110];
    BSSpinLock kCacheLock;
    uint32_t uiCachedInputUserEventsFlags;
    uint32_t uiCachedOtherInputEventsFlags;
    uint32_t uiForceEnableInputUserEventsFlags;
    uint32_t uiForceOtherInputEventsFlags;
    bool OtherEventEnabled(uint32_t flags);
};

void BSSpinLock_Lock(BSSpinLock* lock, int spins);

// Tests the flags against the object's masks while holding its lock: true when any is set in the any-mask or all are set in the all-mask.
bool BSInputEnableManager::OtherEventEnabled(uint32_t auiOtherEventFlags)
{
    BSSpinLock* lock = &this->kCacheLock;
    BSSpinLock_Lock(lock, 0);
    bool bretVal = (uiForceOtherInputEventsFlags & auiOtherEventFlags) != 0;
    if (!bretVal) {
        bretVal = (uiCachedOtherInputEventsFlags & auiOtherEventFlags) == auiOtherEventFlags;
    }
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return bretVal;
}
}   // namespace ns_BSInputEnableManager_OtherEventEnabled

// @f4 0x141b20e00  bsdevices/BSInputEnableManager.cpp:291
namespace ns_BSInputEnableManager_ForceUserEventEnabled {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct BSInputEnableManager
{
    void BSInputEnableManager_ForceUserEventEnabled(uint32_t mask, bool set) throw();

    char pad00[0x110];
    BSSpinLock kCacheLock;            // 0x110
    char pad118[8];
    uint32_t uiForceEnableInputUserEventsFlags;             // 0x120
};

void BSInputEnableManager::BSInputEnableManager_ForceUserEventEnabled(uint32_t auiUserEventFlags, bool abEnable) throw()
{
    BSAutoLock guard(&kCacheLock);
    if (abEnable)
        uiForceEnableInputUserEventsFlags |= auiUserEventFlags;
    else
        uiForceEnableInputUserEventsFlags &= ~auiUserEventFlags;
}
}   // namespace ns_BSInputEnableManager_ForceUserEventEnabled

// @f4 0x141b20e80  bsdevices/BSInputEnableManager.cpp:304
namespace ns_BSInputEnableManager_ForceOtherEventEnabled {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct BSInputEnableManager {
    uint8_t unk00[0x110];
    BSSpinLock kCacheLock;
    uint8_t unk118[0xc];
    uint32_t uiForceOtherInputEventsFlags;
    void ForceOtherEventEnabled(uint32_t mask, bool set);
};

void BSInputEnableManager::ForceOtherEventEnabled(uint32_t auiOtherEventFlags, bool abEnable) {
    LockGuard guard(&kCacheLock);
    if (abEnable) {
        uiForceOtherInputEventsFlags |= auiOtherEventFlags;
    } else {
        uiForceOtherInputEventsFlags &= ~auiOtherEventFlags;
    }
}
}   // namespace ns_BSInputEnableManager_ForceOtherEventEnabled

// @f4 0x141b20f00  bsdevices/BSInputEnableManager.cpp:314
namespace ns_BSInputEnableManager_ClearForcedState {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct BSInputEnableManager {
    uint8_t unk00[0x110];
    BSSpinLock kCacheLock;
    uint8_t unk118[0x8];
    uint64_t val120;
    void ClearForcedState();
};

void BSInputEnableManager::ClearForcedState() {
    LockGuard guard(&kCacheLock);
    val120 = 0;
}
}   // namespace ns_BSInputEnableManager_ClearForcedState

// @f4 0x141b20f60  bsdevices/BSInputEnableManager.cpp:322
namespace ns_BSInputEnableManager_StartSaveLoad {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class BSInputEnableManager
{
public:
    void BSInputEnableManager_StartSaveLoad() throw();

    char pad00[0x128];
    BSSpinLock kLayerLock;                // 0x128
    char pad130[0x178 - 0x130];
    bool IsCurrentlyInSaveLoad;                      // 0x178
};

void BSInputEnableManager::BSInputEnableManager_StartSaveLoad() throw()
{
    BSAutoLock guard(&kLayerLock);
    IsCurrentlyInSaveLoad = true;
}
}   // namespace ns_BSInputEnableManager_StartSaveLoad

// @f4 0x141b20fc0  bsdevices/BSInputEnableManager.cpp:330
namespace ns_BSInputEnableManager_EndSaveLoad {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct BSInputEnableManager {
    uint8_t unk00[0x128];
    BSSpinLock kLayerLock;
    uint8_t unk130[0x48];
    uint8_t IsCurrentlyInSaveLoad;
    void EndSaveLoad();
};

void BSInputEnableManager::EndSaveLoad() {
    LockGuard guard(&kLayerLock);
    IsCurrentlyInSaveLoad = 0;
}
}   // namespace ns_BSInputEnableManager_EndSaveLoad

// @f4 0x141b21cd0  bsdevices/BSInputEnableManager.cpp:513
namespace ns_BSInputEnableManager_UserEventFlagsToStrings {
struct Local20;

struct Local20
{
	char pad00[0x8];
};

extern __declspec(thread) unsigned int etMemContextS;
void ConvertFlagsToStrings_lambda_20b52263(unsigned __int64, unsigned __int64, void*, unsigned __int64);

void BSInputEnableManager_UserEventFlagsToStrings(unsigned __int64 auiUserEventFlags, unsigned __int64 abFlagsAreForceEnable, unsigned __int64 arsFlagsAsStrings)
{
	Local20 kLocal20;
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x56;
	ConvertFlagsToStrings_lambda_20b52263(auiUserEventFlags, abFlagsAreForceEnable, &kLocal20, arsFlagsAsStrings);
	etMemContextS = v0;
}
}   // namespace ns_BSInputEnableManager_UserEventFlagsToStrings

// @f4 0x141b21d20  bsdevices/BSInputEnableManager.cpp:527
namespace ns_BSInputEnableManager_OtherEventFlagsToStrings {
struct Local20;

struct Local20
{
	char pad00[0x8];
};

extern __declspec(thread) unsigned int etMemContextS;
void ConvertFlagsToStrings_lambda_3abba1c1(unsigned __int64, unsigned __int64, void*, unsigned __int64);

void BSInputEnableManager_OtherEventFlagsToStrings(unsigned __int64 auiUserEventFlags, unsigned __int64 abFlagsAreForceEnable, unsigned __int64 arsFlagsAsStrings)
{
	Local20 kLocal20;
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x56;
	ConvertFlagsToStrings_lambda_3abba1c1(auiUserEventFlags, abFlagsAreForceEnable, &kLocal20, arsFlagsAsStrings);
	etMemContextS = v0;
}
}   // namespace ns_BSInputEnableManager_OtherEventFlagsToStrings

// @f4 0x141b21e00  bsdevices/BSInputEnableManager.cpp:593
namespace ns_BSInputEnableManager_UserEventEnabled_2 {
struct BSSpinLock
{
    long OwningThread;
    long uiLockCount;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

struct QueueGuard
{
    BSSpinLock* lock;

    void Enter(BSSpinLock* queueLock)
    {
        lock = queueLock;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            long current = lock->uiLockCount;
            long remaining = current - 1;
            if (!remaining)
            {
                lock->OwningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->uiLockCount, remaining, current);
            }
            else
            {
                _InterlockedDecrement(&lock->uiLockCount);
            }
        }
    }
};

struct FlagEntry
{
    uint32_t flags;
    uint32_t value;
};

struct FlagTable
{
    BSSpinLock lock;
    FlagEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

struct BSInputEnableManager
{
    FlagTable& GetFlags()
    {
        const size_t flagsOffset = 0x128;
        return *reinterpret_cast<FlagTable*>(reinterpret_cast<char*>(this) + flagsOffset);
    }
    bool UserEventEnabled(uint32_t index, uint32_t mask);
};

bool BSInputEnableManager::UserEventEnabled(uint32_t auiLayer, uint32_t auiUserEventFlags)
{
    bool hasFlags = false;
    QueueGuard guard;
    guard.Enter(&GetFlags().lock);
    if (auiLayer < GetFlags().count)
        hasFlags = (GetFlags().entries[auiLayer].flags & auiUserEventFlags) == auiUserEventFlags;
    guard.Leave();
    return hasFlags;
}
}   // namespace ns_BSInputEnableManager_UserEventEnabled_2

// @f4 0x141b21ea0  bsdevices/BSInputEnableManager.cpp:607
namespace ns_BSInputEnableManager_EnableUserEvent {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

namespace UserEvents
{
    enum SENDER_ID
    {
    };
}

class BSInputEnableManager;

// The original passes a lambda capturing these by reference; the same captures as a named functor.
struct EnableUserEventFunctor
{
    unsigned int* auiLayer;
    BSInputEnableManager* __this;
    unsigned int* auiUserEventFlags;
    bool* abEnable;
};

class BSInputEnableManager
{
public:
    void EnableUserEvent(unsigned int auiLayer, unsigned int auiUserEventFlags, bool abEnable, UserEvents::SENDER_ID aeSenderID);

    // BSInputEnableManager::NotifyLayerChanged<lambda>
    void NotifyLayerChanged(const EnableUserEventFunctor& arFunctor, UserEvents::SENDER_ID aeSenderID) throw();
};

// src: PC_PDB_2019 0x141b21ea0
void BSInputEnableManager::EnableUserEvent(unsigned int auiLayer, unsigned int auiUserEventFlags, bool abEnable, UserEvents::SENDER_ID aeSenderID)
{
    MemoryContextScope scope(0x56);
    EnableUserEventFunctor functor = { &auiLayer, this, &auiUserEventFlags, &abEnable };
    NotifyLayerChanged(functor, aeSenderID);
}
}   // namespace ns_BSInputEnableManager_EnableUserEvent

// @f4 0x141b21f20  bsdevices/BSInputEnableManager.cpp:624
namespace ns_BSInputEnableManager_OtherEventEnabled_2 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct BSInputEnableManager_EnableLayer
{
    uint32_t uiInputUserEvents;
    uint32_t uiOtherInputEvents;
};

struct BSInputEnableManager
{
    char pad00[0x128];
    BSSpinLock kLayerLock;            // 0x128
    BSInputEnableManager_EnableLayer* kLayers_pBuffer;   // 0x130
    uint32_t kLayers_iAllocSize;          // 0x138
    uint32_t pad13c;
    uint32_t kLayers_iSize;             // 0x140

    bool BSInputEnableManager_OtherEventEnabled_2(uint32_t index, uint32_t mask);
};

bool BSInputEnableManager::BSInputEnableManager_OtherEventEnabled_2(uint32_t auiLayer, uint32_t auiOtherEventFlags)
{
    bool result = false;
    BSAutoLock guard(&kLayerLock);
    if (auiLayer < kLayers_iSize)
        result = (kLayers_pBuffer[auiLayer].uiOtherInputEvents & auiOtherEventFlags) == auiOtherEventFlags;
    return result;
}
}   // namespace ns_BSInputEnableManager_OtherEventEnabled_2

// @f4 0x141b21fc0  bsdevices/BSInputEnableManager.cpp:638
// Thread-local scratch value used while reporting an error through the message helper.
extern "C" __declspec(thread) int etMemContextS;

extern "C" void BSInputEnableManager_NotifyLayerChanged_lambda_b89fe127(void* a1, void** args, int argCount);

void BSInputEnableManager_EnableOtherEvent(void* self, int auiLayer, int auiOtherEventFlags, bool abEnable, int aeSenderID)
{
    int saved = etMemContextS;
    etMemContextS = 0x56;
    void* args[4] = { &auiLayer, self, &auiOtherEventFlags, &abEnable };
    BSInputEnableManager_NotifyLayerChanged_lambda_b89fe127(self, args, aeSenderID);
    etMemContextS = saved;
}

// @f4 0x141b22040  bsdevices/BSInputEnableManager.cpp:653
namespace ns_BSInputEnableManager_ResetLayer {
// With the thread's context value temporarily set to 86, runs the walk with a functor that carries the value and the
// target object.

extern __declspec(thread) int32_t etMemContextS;

struct BSInputEnableManager;

struct WalkFunctor
{
	uint32_t* auiLayer;               // 00
	BSInputEnableManager* __this;  // 08
};

struct BSInputEnableManager
{
	void BSInputEnableManager_NotifyLayerChanged_lambda_43246aca(WalkFunctor* a_functor, uint32_t a_flags);
	void BSInputEnableManager_ResetLayer(uint32_t a_value);

	uint64_t unk00;  // 00
};

void BSInputEnableManager::BSInputEnableManager_ResetLayer(uint32_t auiLayer)
{
	int32_t saved = etMemContextS;
	etMemContextS = 86;
	WalkFunctor functor;
	functor.auiLayer = &auiLayer;
	functor.__this = this;
	BSInputEnableManager_NotifyLayerChanged_lambda_43246aca(&functor, UserEvents::SENDER_NONE);
	etMemContextS = saved;
}
}   // namespace ns_BSInputEnableManager_ResetLayer

// @f4 0x141b220b0  bsdevices/BSInputEnableManager.cpp:669
namespace ns_BSInputEnableManager_GetLayerDebugName {
extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" uint8_t atexit_BSFixedString_QEmptyString_empty;


extern "C" BSFixedString BSFixedString_QEmptyString_empty;

extern "C" void BSFixedString_ctor_char(BSFixedString* self, const char* text);
extern "C" void atexit_atonexit(void* arg);
extern "C" void BSFixedString_operator_assign(BSFixedString* dest, BSFixedString* src);

struct BSInputEnableManager {
    uint8_t unk000[0x128];
    BSSpinLock kLayerLock;
    uint8_t unk130[0x30];
    BSFixedString* kDebugNames_pBuffer;
    uint8_t unk168[0x08];
    uint32_t kDebugNames_iSize;
    void GetLayerDebugName(uint32_t index, BSFixedString& str);
};

void BSInputEnableManager::GetLayerDebugName(uint32_t auiLayerID, BSFixedString& arsDebugName)
{
    uint32_t guard = BSFixedString_QEmptyString_local_static_guard;
    if ((guard & 1) == 0) {
        uint32_t newGuard = guard | 1;
        const char* text = "";
        BSFixedString* staticStr = &BSFixedString_QEmptyString_empty;
        BSFixedString_QEmptyString_local_static_guard = newGuard;
        BSFixedString_ctor_char(staticStr, text);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }

    BSFixedString_operator_assign(&arsDebugName, &BSFixedString_QEmptyString_empty);

    BSSpinLock* lock = &this->kLayerLock;
    lock->Lock();

    if (auiLayerID < kDebugNames_iSize)
        BSFixedString_operator_assign(&arsDebugName, &kDebugNames_pBuffer[auiLayerID]);

    if (lock != 0)
        lock->Unlock();
}
}   // namespace ns_BSInputEnableManager_GetLayerDebugName

// @f4 0x141b22180  bsdevices/BSInputEnableManager.cpp:150
namespace ns_BSInputEnableManager_AllocateNewLayerImpl {

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019
template <class T, class RefPolicy>
class BSTSmartPointer {
public:
    T* pPtr;   // 0x0
};

// The heap block of a BSTArray<T,BSTArrayHeapAllocator>: the allocator's buffer, then the element count.  src: PC_PDB_2019
template <class T>
struct BSTArrayHeap {
    T* pBuffer;                   // 0x0
    unsigned __int64 uiReserved;  // 0x8 capacity and its padding
    unsigned int iSize;           // 0x10
};

// The thread's work marker.  src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

// BSTSmartPointerIntrusiveRefCount<BSInputEnableLayer>::Release  // src: PC_PDB_2019
void BSTSmartPointerIntrusiveRefCount_BSInputEnableLayer_Release(BSInputEnableLayer* apLayer);

// Drops the wrappers that hold the last reference to a layer.  src: PC_PDB_2019
class LayerSearch {
public:
    explicit LayerSearch(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>* apNewLayer)
        : pNewLayer(apNewLayer) {}

    void operator()(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arLayer) const;

    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>* pNewLayer;   // 0x0
};

// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach
// src: PC_PDB_2019
void BSTArray_ForEach_BSInputEnableLayer(BSTArrayHeap<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> >* apWrappers,
                   LayerSearch const* apSearch);

// src: PC_PDB_2019 (384 bytes; the three BSTEventSource bases and the cached flags lead up to the layer lock)
class BSInputEnableManager {
public:
    // src: PC_PDB_2019
    class IDebugNameFunctor {
    public:
        virtual void operator()(BSFixedString* apDebugName) const = 0;
    };

    // src: PC_PDB_2019
    struct EnableLayer {
        unsigned int uiInputUserEvents;
        unsigned int uiOtherInputEvents;
    };

private:
    bool AllocateNewLayerImpl(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arpNewLayer,
                              IDebugNameFunctor const& arDebugNameFunctor);

    char cEventSources[0x128];       // 0x000 event sources and cached input flags
    BSSpinLock kLayerLock;           // 0x128
    BSTArrayHeap<EnableLayer> kLayers;                      // 0x130
    BSTArrayHeap<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> > kLayerWrappers;  // 0x148
    BSTArrayHeap<BSFixedString> kDebugNames;                // 0x160
    bool IsCurrentlyInSaveLoad;      // 0x178
};

// Saves the thread's work marker on construction; the function restores it when done.  src: reasoned
struct Marker {
    int iSavedValue;
    Marker()
        : iSavedValue(etMemContextS)
    {
        etMemContextS = 0x56;
    }
};

// Holds the layer lock for the length of the call.  src: reasoned
struct LockHolder {
    BSSpinLock* pLock;
    explicit LockHolder(BSSpinLock* apLock)
        : pLock(apLock) {}
};

// src: PC_PDB_2019 0x141b22180
bool BSInputEnableManager::AllocateNewLayerImpl(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arpNewLayer,
                                                IDebugNameFunctor const& arDebugNameFunctor)
{
    Marker marker;

    BSInputEnableLayer* pOldLayer = arpNewLayer.pPtr;
    if (pOldLayer != nullptr)
    {
        arpNewLayer.pPtr = nullptr;
        BSTSmartPointerIntrusiveRefCount_BSInputEnableLayer_Release(pOldLayer);
    }

    LockHolder holder(&kLayerLock);
    holder.pLock->Lock();

    if (!IsCurrentlyInSaveLoad)
    {
        LayerSearch search(&arpNewLayer);
        BSTArray_ForEach_BSInputEnableLayer(&kLayerWrappers, &search);
    }

    const bool bAllocated = arpNewLayer.pPtr != nullptr;
    if (bAllocated)
    {
        memset(&kLayers.pBuffer[arpNewLayer.pPtr->uiLayerID], 0xFF, sizeof(EnableLayer));

        if (arpNewLayer.pPtr->uiLayerID < kDebugNames.iSize)
            arDebugNameFunctor.operator()(&kDebugNames.pBuffer[arpNewLayer.pPtr->uiLayerID]);
    }

    if (holder.pLock != nullptr)
        holder.pLock->Unlock();
    etMemContextS = marker.iSavedValue;
    return bAllocated;
}
}   // namespace ns_BSInputEnableManager_AllocateNewLayerImpl

// @f4 0x141b222a0  bsdevices/BSInputEnableManager.cpp:679
namespace ns_BSInputEnableManager_UpdateCachedResults {
// Recomputes the combined mask pair: starts from all bits set and ANDs in the mask pair of every entry whose object
// has a count above one.

struct MaskPair
{
	uint32_t low;   // 00
	uint32_t high;  // 04

	void operator&=(const MaskPair& a_other)
	{
		low &= a_other.low;
		high &= a_other.high;
	}
};

struct BSInputEnableLayer
{
	uint32_t uiLayerID;  // 00
	uint32_t uiRefCount;  // 04
};

struct BSInputEnableManager
{
	void BSInputEnableManager_UpdateCachedResults();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t mLock;  // 0B8
	uint64_t pSinksA_pBuffer;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t pPendingRegistersA_pBuffer;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t pPendingUnregistersA_pBuffer;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t kCacheLock;  // 110
	MaskPair combined;      // 118
	uint64_t unk120;        // 120
	uint64_t kLayerLock;        // 128
	MaskPair* kLayers_pBuffer;        // 130
	uint64_t unk138;        // 138
	uint32_t kLayers_iSize;    // 140
	uint32_t unk144;        // 144
	BSInputEnableLayer** kLayerWrappers_pBuffer;    // 148
};

void BSInputEnableManager::BSInputEnableManager_UpdateCachedResults()
{
	combined.low = 0xFFFFFFFF;
	combined.high = 0xFFFFFFFF;
	for (uint32_t i = 0; i < kLayers_iSize; ++i) {
		if (kLayerWrappers_pBuffer[i]->uiRefCount > 1) {
			combined &= kLayers_pBuffer[i];
		}
	}
}
}   // namespace ns_BSInputEnableManager_UpdateCachedResults

// @f4 0x141b22310  bsdevices/BSInputEnableManager.cpp:697
struct BinaryOutput;
extern int BSStorage_PrepareStreamBuffer(BinaryOutput*, unsigned);

struct OutputMethods {
    void (*operations[5])();
    int (*write)(BinaryOutput*, unsigned, const void*);
};

struct BinaryOutput {
    OutputMethods* methods;
    void* source;
    StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

    template <class T>
    int put(T& value) {
        int error;
        if (UseStreamBuffer && upStreamBuffer) {
            error = BSStorage_PrepareStreamBuffer(this, sizeof(T));
            if (!error) {
                StreamBuffer* active = upStreamBuffer;
                *reinterpret_cast<T*>(active->cursor) = value;
                active->cursor += sizeof(T);
            }
        } else {
            error = methods->write(this, sizeof(T), &value);
        }
        return error;
    }
};

struct Pair {
    unsigned uiInputUserEvents;
    unsigned uiOtherInputEvents;
};

bool BSInputEnableManager_EnableLayer_Save(const Pair* pair, BinaryOutput* arkSaveBuffer) {
    {
        unsigned first = pair->uiInputUserEvents;
        if (arkSaveBuffer->put(first)) goto failed;
    }
    {
        unsigned second = pair->uiOtherInputEvents;
        if (arkSaveBuffer->put(second)) goto failed;
    }
    return true;
failed:
    return false;
}

// @f4 0x141b223f0  bsdevices/BSInputEnableManager.cpp:706
class DispatchInterface_20 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};
class DispatchInterface_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};

uint8_t BSInputEnableManager_EnableLayer_Load(uint64_t self, uint64_t akLoadBuffer)
{
    uint32_t outputValue1;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_20*>(akLoadBuffer)->Invoke(4, reinterpret_cast<uintptr_t>(&outputValue1));
    if (!(static_cast<uint32_t>(callResult1) != 0)) {
        const uint32_t value3 = outputValue1;
        *reinterpret_cast<uint32_t*>(self) = value3;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(akLoadBuffer);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface_3d*>(akLoadBuffer)->Invoke(4, reinterpret_cast<uintptr_t>(&outputValue1));
        if (!(static_cast<uint32_t>(callResult2) != 0)) {
            const uint32_t value7 = outputValue1;
            *reinterpret_cast<uint32_t*>(self + 0x4) = value7;
            return 1;
        }
        return 0;
    }
    return 0;
}

// @f4 0x141b22460  bsdevices/BSInputEnableManager.cpp:50
namespace ns_BSInputEnableLayer_DecRef {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

void BSInputEnableManager_LayerFreed(void* table, unsigned int id);

struct BSInputEnableLayer {
    unsigned int uiLayerID;          // 00
    volatile long uiRefCount;   // 04
    long DecRef();
};

// src: reasoned; drops a reference and tells the global table (BSInputEnableManager_LayerFreed) when only its own reference remains. Name unknown.
long BSInputEnableLayer::DecRef()
{
    unsigned int uinewValue = _InterlockedDecrement(&uiRefCount);
    if (uinewValue == 1) {
        BSInputEnableManager_LayerFreed(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, uiLayerID);
    }
    return uinewValue;
}
}   // namespace ns_BSInputEnableLayer_DecRef

// @f4 0x141b224b0  bsdevices/BSInputEnableManager.cpp:137
extern "C" {

// Lazily initialised global fixed string and its initialisation guard.
extern unsigned char BSFixedString_QEmptyString_empty[8];
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char atexit_BSFixedString_QEmptyString_empty;

void BSFixedString_ctor_char(void* str, const char* text);   // BSFixedString::BSFixedString(const char*)
void BSFixedString_operator_shl(void* str, const char* text);   // BSFixedString::operator=(const char*)
void BSFixedString_operator_assign(void* dst, const void* str);    // BSFixedString::operator=(const BSFixedString&)
void atexit_atonexit(void* cleanup);

struct Inner {
    const char* text;
};

struct Holder {
    Inner* asDebugName;
};

void BSInputEnableManager_lambda_51898d9d_operator_call(Holder* self, void* out) {
    const char* text = self->asDebugName->text;
    if (text) {
        BSFixedString_operator_shl(out, text);
        return;
    }
    unsigned int flags = BSFixedString_QEmptyString_local_static_guard;
    if (!(flags & 1)) {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign(out, &BSFixedString_QEmptyString_empty);
}

} // extern "C"

// @f4 0x141b22530  bsdevices/BSInputEnableManager.cpp:165
namespace ns_BSInputEnableManager_lambda_0f518b3e_operator_call {
struct Ref { char pad000[0x04]; long uiRefCount; };
struct BSTSmartPointer_BSInputEnableLayer { Ref* pPtr; };
struct Self { BSTSmartPointer_BSInputEnableLayer* arpNewLayer; };
extern "C" void BSTSmartPointerIntrusiveRefCount_BSInputEnableLayer_Release(Ref* aOld, BSTSmartPointer_BSInputEnableLayer* aHolder);

bool BSInputEnableManager_lambda_0f518b3e_operator_call(Self* self, Ref** akCurLayer)
{
    Ref* n = *akCurLayer;
    if ((unsigned long)n->uiRefCount <= 1)
    {
        BSTSmartPointer_BSInputEnableLayer* h = self->arpNewLayer;
        Ref* old = h->pPtr;
        if (n != old)
        {
            Ref* p = *akCurLayer;
            if (p != NULL)
                _InterlockedIncrement(&p->uiRefCount);
            h->pPtr = p;
            BSTSmartPointerIntrusiveRefCount_BSInputEnableLayer_Release(old, h);
        }
    }
    return self->arpNewLayer->pPtr == NULL;
}
}   // namespace ns_BSInputEnableManager_lambda_0f518b3e_operator_call

// @f4 0x141b225a0  bsdevices/BSInputEnableManager.cpp:248
namespace ns_BSInputEnableManager_lambda_614d467d_operator_call {
struct Object;
struct Object2;
struct BSInputEnableManager;
struct Object4;
struct BSTSmartPointer_BSInputEnableLayer;
struct Object6;

struct Object
{
    Object2* auiLayerID;
    BSInputEnableManager* __this;
    BSTSmartPointer_BSInputEnableLayer* arpNewLayer;
};

struct Object2
{
    unsigned int m0;
};

struct BSInputEnableManager
{
    uint8_t pad0[0x148];
    void* kLayerWrappers_pBuffer;
    uint8_t pad150[0x8];
    unsigned int kLayerWrappers_iSize;
};

struct Object4
{
    Object6* m0;
};

struct BSTSmartPointer_BSInputEnableLayer
{
    void* pPtr;
};

struct Object6
{
    uint8_t pad0[0x4];
    unsigned int m4;
};


void* BSTSmartPointerIntrusiveRefCount_BSInputEnableLayer_Release(void*, void*, Object4*);

bool BSInputEnableManager_lambda_614d467d_operator_call(Object* apArg1)
{
    if (apArg1->auiLayerID->m0 < apArg1->__this->kLayerWrappers_iSize)
    {
        Object4* sub = (Object4*)((uint8_t*)apArg1->__this->kLayerWrappers_pBuffer + ((unsigned __int64)(unsigned int)apArg1->auiLayerID->m0) * 8);
        bool value11 = (sub->m0->m4 <= 1);
        if (sub->m0 != apArg1->arpNewLayer->pPtr)
        {
            bool value6 = (sub->m0->m4 <= 1);
            void* value7 = sub->m0;
            BSTSmartPointer_BSInputEnableLayer* value8 = apArg1->arpNewLayer;
            void* value9 = apArg1->arpNewLayer->pPtr;
            if (sub->m0 != 0)
            {
                void* value2 = sub->m0;
                void* value3 = apArg1->arpNewLayer;
                void* value4 = apArg1->arpNewLayer->pPtr;
                bool value5 = (sub->m0->m4 <= 1);
                _InterlockedIncrement((long*)&sub->m0->m4);
                value6 = value5;
                value7 = value2;
                value8 = (BSTSmartPointer_BSInputEnableLayer*)value3;
                value9 = value4;
            }
            value8->pPtr = value7;
            BSTSmartPointerIntrusiveRefCount_BSInputEnableLayer_Release(value9, value8, sub);
            value11 = value6;
        }
        return value11;
    }
    return false;
}
}   // namespace ns_BSInputEnableManager_lambda_614d467d_operator_call

// @f4 0x141b227a0  bsdevices/BSInputEnableManager.cpp:573
namespace ns_BSInputEnableManager_lambda_6bafdd82_operator_call {
extern "C" void* BSFixedString_QEmptyString();
extern "C" void BSFixedString_operator_assign(void* a, void* b);

struct Cls {
    uint8_t* blayerFreed;
    uint32_t* auiLayer;
    uint8_t* __this;
};

extern "C" uint8_t BSInputEnableManager_lambda_6bafdd82_operator_call(Cls* self)
{
    uint8_t* p10 = self->__this;
    uint32_t* p08 = self->auiLayer;
    uint32_t eax = *reinterpret_cast<uint32_t*>(p10 + 0x140);
    *self->blayerFreed = (*p08 < eax) ? 1 : 0;
    if (*self->blayerFreed != 0) {
        uint32_t edx = *self->auiLayer;
        uint8_t* rax = self->__this;
        uint64_t* rcx = *reinterpret_cast<uint64_t**>(rax + 0x130);
        rcx[edx] = 0xffffffffffffffffULL;
        uint32_t* rax2 = self->auiLayer;
        uint8_t* rdx2 = self->__this;
        uint32_t ecx = *rax2;
        if (ecx < *reinterpret_cast<uint32_t*>(rdx2 + 0x170)) {
            uint8_t* rax3 = *reinterpret_cast<uint8_t**>(rdx2 + 0x160);
            uint64_t* rbx = reinterpret_cast<uint64_t*>(rax3 + static_cast<uint64_t>(ecx) * 8);
            void* r = BSFixedString_QEmptyString();
            BSFixedString_operator_assign(rbx, r);
        }
    }
    return *self->blayerFreed;
}
}   // namespace ns_BSInputEnableManager_lambda_6bafdd82_operator_call

// @f4 0x141b22960  bsdevices/BSInputEnableManager.h:157
namespace ns_BSInputEnableManager_AllocateNewLayer_lambda_51898d9d {
extern void* BSInputEnableManager_DebugNameFunctor_lambda_51898d9d_vftable[];

// Reasoned: BSInputEnableManager::DebugNameFunctor<lambda> object: vtable plus the captured name.
struct BSInputEnableManager_AllocateNewLayer_lambda_51898d9d_Functor
{
    void** vtable;  // 0x00
    void*  capture; // 0x08
};

void BSInputEnableManager_AllocateNewLayerImpl(void* a, void* b, BSInputEnableManager_AllocateNewLayer_lambda_51898d9d_Functor* functor);

// Reasoned: forwards with a debug-name functor that captures the third argument.
void BSInputEnableManager_AllocateNewLayer_lambda_51898d9d(void* a, void* arpNewLayer, void* arFunctor)
{
    BSInputEnableManager_AllocateNewLayer_lambda_51898d9d_Functor functor;
    functor.vtable = BSInputEnableManager_DebugNameFunctor_lambda_51898d9d_vftable;
    functor.capture = arFunctor;
    BSInputEnableManager_AllocateNewLayerImpl(a, arpNewLayer, &functor);
}
}   // namespace ns_BSInputEnableManager_AllocateNewLayer_lambda_51898d9d

// @f4 0x141b22a20  bsdevices/BSInputEnableManager.cpp:28
namespace ns_ConvertFlagsToStrings_lambda_20b52263 {
extern "C" void BSFixedString_ctor(void* self);
extern "C" bool UserEvents_FlagToString(uint32_t bit, void* str);
extern "C" void* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve(void* self);
extern "C" void BSFixedString_ctor_2(void* self, const void* other);
extern "C" void BSFixedString_dtor(void* self);

struct LocalBSFixedString {
    void* pData;
};

extern "C" void ConvertFlagsToStrings_lambda_20b52263(uint32_t auiFlags, uint8_t abFlagsAreForceEnable, void* akConversionFunction, void* arsFlagsAsStrings)
{
    for (uint8_t uccurBit = 0; uccurBit < 0x20; ++uccurBit) {
        uint32_t uicurFlag = 1U << uccurBit;
        bool bconvertFlag;
        if (abFlagsAreForceEnable != 0) {
            bconvertFlag = (auiFlags & uicurFlag) != 0;
        } else {
            bconvertFlag = (auiFlags & uicurFlag) == 0;
        }
        if (bconvertFlag) {
            LocalBSFixedString sflagName;
            BSFixedString_ctor(&sflagName);
            if (UserEvents_FlagToString(uicurFlag, &sflagName)) {
                void* obj = BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve(arsFlagsAsStrings);
                if (obj != nullptr) {
                    BSFixedString_ctor_2(obj, &sflagName);
                }
            }
            BSFixedString_dtor(&sflagName);
        }
    }
}
}   // namespace ns_ConvertFlagsToStrings_lambda_20b52263

// @f4 0x141b22c10  bscore/bstarrayalg.h:197
namespace ns_Find_InputEnableLayerDestroyedEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_InputEnableLayerDestroyedEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<InputEnableLayerDestroyedEvent>*,BSTEventSink<InputEnableLayerDestroyedEvent>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_InputEnableLayerDestroyedEvent_ArrayEqualFunctor

// @f4 0x141b22c60  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_InputEnableLayerDestroyedEvent {
struct BSTArray_BSTEventSink_InputEnableLayerDestroyedEvent__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_InputEnableLayerDestroyedEvent(BSTArray_BSTEventSink_InputEnableLayerDestroyedEvent__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_InputEnableLayerDestroyedEvent

// @f4 0x141b22cb0  bscore/bstarrayalg.h:197
namespace ns_Find_OtherEventEnabledEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_OtherEventEnabledEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<OtherEventEnabledEvent>*,BSTEventSink<OtherEventEnabledEvent>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_OtherEventEnabledEvent_ArrayEqualFunctor

// @f4 0x141b22d00  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_OtherEventEnabledEvent {
struct BSTArray_BSTEventSink_OtherEventEnabledEvent__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_OtherEventEnabledEvent(BSTArray_BSTEventSink_OtherEventEnabledEvent__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_OtherEventEnabledEvent

// @f4 0x141b22d50  bscore/bstarrayalg.h:197
namespace ns_Find_UserEventEnabledEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_UserEventEnabledEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<UserEventEnabledEvent>*,BSTEventSink<UserEventEnabledEvent>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_UserEventEnabledEvent_ArrayEqualFunctor

// @f4 0x141b22da0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_UserEventEnabledEvent {
struct BSTArray_BSTEventSink_UserEventEnabledEvent__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_UserEventEnabledEvent(BSTArray_BSTEventSink_UserEventEnabledEvent__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_UserEventEnabledEvent

// @f4 0x141b22f50  bscore/bstarrayalg.h:305
namespace ns_IsInArray_InputEnableLayerDestroyedEvent_ArrayEqualFunctor {
struct PointerArray
{
    void** entries;
    uint8_t unk08[8];
    uint32_t count;

    bool IsInArray_InputEnableLayerDestroyedEvent(void* const& value,
    const ArrayEqualFunctor<BSTEventSink<InputEnableLayerDestroyedEvent>*,BSTEventSink<InputEnableLayerDestroyedEvent>*>& arFunctor) const;
};

// Returns whether the array holds the given pointer.
bool PointerArray::IsInArray_InputEnableLayerDestroyedEvent(void* const& arValue,
    const ArrayEqualFunctor<BSTEventSink<InputEnableLayerDestroyedEvent>*,BSTEventSink<InputEnableLayerDestroyedEvent>*>& arFunctor) const
{
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            if (*reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(entries) + byteOffset) == arValue)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < count);
    }
    return foundIndex != -1;
}
}   // namespace ns_IsInArray_InputEnableLayerDestroyedEvent_ArrayEqualFunctor

// @f4 0x141b22fb0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_InputEnableLayerDestroyedEvent {
struct BSTEventSinkInputEnableLayerDestroyedEvent;  // BSTEventSink<InputEnableLayerDestroyedEvent>

// BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInputEnableLayerDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkInputEnableLayerDestroyedEventPtrArray& arArray, BSTEventSinkInputEnableLayerDestroyedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInputEnableLayerDestroyedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_InputEnableLayerDestroyedEvent

// @f4 0x141b23010  bscore/bstarrayalg.h:305
namespace ns_IsInArray_OtherEventEnabledEvent_ArrayEqualFunctor {
struct BSTEventSinkOtherEventEnabledEvent;  // BSTEventSink<OtherEventEnabledEvent>

// BSTArray<BSTEventSink<OtherEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkOtherEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<OtherEventEnabledEvent>*, BSTEventSink<OtherEventEnabledEvent>*>: tells whether two items are the same.
struct BSTEventSinkOtherEventEnabledEventEqualFunctor {
    bool operator()(const BSTEventSinkOtherEventEnabledEvent* a, const BSTEventSinkOtherEventEnabledEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkOtherEventEnabledEventPtrArray& arArray, BSTEventSinkOtherEventEnabledEvent*& arValue, BSTEventSinkOtherEventEnabledEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkOtherEventEnabledEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_OtherEventEnabledEvent_ArrayEqualFunctor

// @f4 0x141b23070  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_OtherEventEnabledEvent {
struct BSTEventSinkOtherEventEnabledEvent;  // BSTEventSink<OtherEventEnabledEvent>

// BSTArray<BSTEventSink<OtherEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkOtherEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkOtherEventEnabledEventPtrArray& arArray, BSTEventSinkOtherEventEnabledEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkOtherEventEnabledEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_OtherEventEnabledEvent

// @f4 0x141b230d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_UserEventEnabledEvent_ArrayEqualFunctor {
struct BSTEventSinkUserEventEnabledEvent;  // BSTEventSink<UserEventEnabledEvent>

// BSTArray<BSTEventSink<UserEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUserEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<UserEventEnabledEvent>*, BSTEventSink<UserEventEnabledEvent>*>: tells whether two items are the same.
struct BSTEventSinkUserEventEnabledEventEqualFunctor {
    bool operator()(const BSTEventSinkUserEventEnabledEvent* a, const BSTEventSinkUserEventEnabledEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkUserEventEnabledEventPtrArray& arArray, BSTEventSinkUserEventEnabledEvent*& arValue, BSTEventSinkUserEventEnabledEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkUserEventEnabledEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_UserEventEnabledEvent_ArrayEqualFunctor

// @f4 0x141b23130  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_UserEventEnabledEvent {
struct BSTEventSinkUserEventEnabledEvent;  // BSTEventSink<UserEventEnabledEvent>

// BSTArray<BSTEventSink<UserEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUserEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkUserEventEnabledEventPtrArray& arArray, BSTEventSinkUserEventEnabledEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkUserEventEnabledEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_UserEventEnabledEvent

// @f4 0x141b23190  bsdevices/BSInputEnableManager.cpp:213
namespace ns_BSInputEnableManager_NotifyLayerChanged_lambda_43246aca {
struct BSSpinLock {
    volatile uint32_t OwningThread;
    volatile long uiLockCount;
};

struct LayerEntry {
    uint32_t uiInputUserEvents;
    uint32_t uiOtherInputEvents;
};

struct EventData {
    uint32_t newFlags;
    uint32_t oldFlags;
    uint32_t sender;
    __forceinline EventData(uint32_t n, uint32_t o, uint32_t s) : newFlags(n), oldFlags(o), sender(s) {}
};

struct BSInputEnableManager {
    uint8_t pad00[0x08];
    uint8_t userSource[0x58];
    uint8_t otherSource[0xb0];
    BSSpinLock kCacheLock;
    uint32_t uiCachedInputUserEventsFlags;
    uint32_t uiCachedOtherInputEventsFlags;
    uint8_t pad120[0x08];
    BSSpinLock kLayerLock;
    LayerEntry* kLayers_pBuffer;
    uint8_t pad138[0x08];
    uint32_t kLayers_iSize;
};

struct LayerCtx {
    const uint32_t* auiLayer;
    BSInputEnableManager* __this;
};

extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSInputEnableManager_UpdateCachedResults(BSInputEnableManager* mgr);
void BSTEventSource_UserEventEnabledEvent_Notify(void* source, const EventData& ev);
void BSTEventSource_OtherEventEnabledEvent_Notify(void* source, const EventData& ev);
}

struct SpinLockGuard {
    BSSpinLock* lock;
    __forceinline SpinLockGuard(BSSpinLock& lk) : lock(&lk) {
        BSSpinLock_Lock(lock, nullptr);
    }
    __forceinline ~SpinLockGuard() {
        if (lock) {
            long cur = lock->uiLockCount;
            if (cur - 1 == 0) {
                lock->OwningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->uiLockCount, 0, cur);
            } else {
                _InterlockedDecrement(&lock->uiLockCount);
            }
        }
    }
};

static __forceinline bool ApplyLayerOp(const LayerCtx* ctx) {
    uint32_t idx = *ctx->auiLayer;
    BSInputEnableManager* mgr = ctx->__this;
    bool ok = (idx < mgr->kLayers_iSize);
    if (ok) {
        *reinterpret_cast<uint64_t*>(&mgr->kLayers_pBuffer[idx]) = 0xffffffffffffffffULL;
    }
    return ok;
}

// Resets input enable layer flags under lock, refreshes cached results, and notifies listeners.
// src: PC_PDB_2019 0x141b23190
void ResetInputLayerFlags(BSInputEnableManager* self, const LayerCtx* akFunctor, uint32_t aeSender) {
    uint32_t oldUser = 0;
    uint32_t newUser = 0;
    uint32_t oldOther = 0;
    uint32_t newOther = 0;
    {
        SpinLockGuard g1(self->kLayerLock);
        if (ApplyLayerOp(akFunctor)) {
            SpinLockGuard g2(self->kCacheLock);
            oldUser = self->uiCachedInputUserEventsFlags;
            oldOther = self->uiCachedOtherInputEventsFlags;
            BSInputEnableManager_UpdateCachedResults(self);
            newUser = self->uiCachedInputUserEventsFlags;
            newOther = self->uiCachedOtherInputEventsFlags;
        }
    }
    if (oldUser != newUser) {
        BSTEventSource_UserEventEnabledEvent_Notify(self->userSource, EventData(newUser, oldUser, aeSender));
    }
    if (oldOther != newOther) {
        BSTEventSource_OtherEventEnabledEvent_Notify(self->otherSource, EventData(newOther, oldOther, aeSender));
    }
}
}   // namespace ns_BSInputEnableManager_NotifyLayerChanged_lambda_43246aca

// @f4 0x141b232e0  bsdevices/BSInputEnableManager.cpp:213
namespace ns_BSInputEnableManager_NotifyLayerChanged_lambda_449cd4b7 {
struct BSSpinLock {
    volatile uint32_t OwningThread;
    volatile long uiLockCount;
};

struct BSInputEnableManager_EnableLayer {
    uint32_t uiInputUserEvents;
    uint32_t uiOtherInputEvents;
};

struct EventData {
    uint32_t newFlags;
    uint32_t oldFlags;
    uint32_t sender;
    __forceinline EventData(uint32_t n, uint32_t o, uint32_t s) : newFlags(n), oldFlags(o), sender(s) {}
};

struct BSInputEnableManager {
    uint8_t pad00[0x08];
    uint8_t userSource[0x58];
    uint8_t otherSource[0xb0];
    BSSpinLock kCacheLock;
    uint32_t uiCachedInputUserEventsFlags;
    uint32_t uiCachedOtherInputEventsFlags;
    uint8_t pad120[0x08];
    BSSpinLock kLayerLock;
    BSInputEnableManager_EnableLayer* kLayers_pBuffer;
    uint8_t pad138[0x08];
    uint32_t kLayers_iSize;
};

struct LayerCtx {
    const uint32_t* auiLayer;
    BSInputEnableManager* __this;
    const uint32_t* auiUserEventFlags;
    const bool* abEnable;
};

extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSInputEnableManager_UpdateCachedResults(BSInputEnableManager* mgr);
void BSTEventSource_UserEventEnabledEvent_Notify(void* source, const EventData& ev);
void BSTEventSource_OtherEventEnabledEvent_Notify(void* source, const EventData& ev);
}

struct SpinLockGuard {
    BSSpinLock* lock;
    __forceinline SpinLockGuard(BSSpinLock& lk) : lock(&lk) {
        BSSpinLock_Lock(lock, nullptr);
    }
    __forceinline ~SpinLockGuard() {
        if (lock) {
            long cur = lock->uiLockCount;
            if (cur - 1 == 0) {
                lock->OwningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->uiLockCount, 0, cur);
            } else {
                _InterlockedDecrement(&lock->uiLockCount);
            }
        }
    }
};

static __forceinline bool ApplyLayerOp(const LayerCtx* ctx) {
    uint32_t idx = *ctx->auiLayer;
    BSInputEnableManager* mgr = ctx->__this;
    bool ok = (idx < mgr->kLayers_iSize);
    if (ok) {
        uint32_t mask = *ctx->auiUserEventFlags;
        BSInputEnableManager_EnableLayer* entry = &mgr->kLayers_pBuffer[idx];
        if (*ctx->abEnable) {
            entry->uiInputUserEvents |= mask;
        } else {
            entry->uiInputUserEvents &= ~mask;
        }
    }
    return ok;
}

// Updates user input enable layer flags under lock, refreshes cached results, and notifies listeners.
// src: PC_PDB_2019 0x141b232e0
void UpdateInputLayerUserFlags(BSInputEnableManager* self, const LayerCtx* akFunctor, uint32_t aeSender) {
    uint32_t oldUser = 0;
    uint32_t newUser = 0;
    uint32_t oldOther = 0;
    uint32_t newOther = 0;
    {
        SpinLockGuard g1(self->kLayerLock);
        if (ApplyLayerOp(akFunctor)) {
            SpinLockGuard g2(self->kCacheLock);
            oldUser = self->uiCachedInputUserEventsFlags;
            oldOther = self->uiCachedOtherInputEventsFlags;
            BSInputEnableManager_UpdateCachedResults(self);
            newUser = self->uiCachedInputUserEventsFlags;
            newOther = self->uiCachedOtherInputEventsFlags;
        }
    }
    if (oldUser != newUser) {
        BSTEventSource_UserEventEnabledEvent_Notify(self->userSource, EventData(newUser, oldUser, aeSender));
    }
    if (oldOther != newOther) {
        BSTEventSource_OtherEventEnabledEvent_Notify(self->otherSource, EventData(newOther, oldOther, aeSender));
    }
}
}   // namespace ns_BSInputEnableManager_NotifyLayerChanged_lambda_449cd4b7

// @f4 0x141b236e0  bsdevices/BSInputEnableManager.cpp:213
namespace ns_BSInputEnableManager_NotifyLayerChanged_lambda_b89fe127 {
struct BSSpinLock {
    volatile uint32_t OwningThread;
    volatile long uiLockCount;
};

struct BSInputEnableManager_EnableLayer {
    uint32_t uiInputUserEvents;
    uint32_t uiOtherInputEvents;
};

struct EventData {
    uint32_t newFlags;
    uint32_t oldFlags;
    uint32_t sender;
    __forceinline EventData(uint32_t n, uint32_t o, uint32_t s) : newFlags(n), oldFlags(o), sender(s) {}
};

struct BSInputEnableManager {
    uint8_t pad00[0x08];
    uint8_t userSource[0x58];
    uint8_t otherSource[0xb0];
    BSSpinLock kCacheLock;
    uint32_t uiCachedInputUserEventsFlags;
    uint32_t uiCachedOtherInputEventsFlags;
    uint8_t pad120[0x08];
    BSSpinLock kLayerLock;
    BSInputEnableManager_EnableLayer* kLayers_pBuffer;
    uint8_t pad138[0x08];
    uint32_t kLayers_iSize;
};

struct LayerCtx {
    const uint32_t* auiLayer;
    BSInputEnableManager* __this;
    const uint32_t* auiOtherEventFlags;
    const bool* abEnable;
};

extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSInputEnableManager_UpdateCachedResults(BSInputEnableManager* mgr);
void BSTEventSource_UserEventEnabledEvent_Notify(void* source, const EventData& ev);
void BSTEventSource_OtherEventEnabledEvent_Notify(void* source, const EventData& ev);
}

struct SpinLockGuard {
    BSSpinLock* lock;
    __forceinline SpinLockGuard(BSSpinLock& lk) : lock(&lk) {
        BSSpinLock_Lock(lock, nullptr);
    }
    __forceinline ~SpinLockGuard() {
        if (lock) {
            long cur = lock->uiLockCount;
            if (cur - 1 == 0) {
                lock->OwningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->uiLockCount, 0, cur);
            } else {
                _InterlockedDecrement(&lock->uiLockCount);
            }
        }
    }
};

static __forceinline bool ApplyLayerOp(const LayerCtx* ctx) {
    uint32_t idx = *ctx->auiLayer;
    BSInputEnableManager* mgr = ctx->__this;
    bool ok = (idx < mgr->kLayers_iSize);
    if (ok) {
        uint32_t mask = *ctx->auiOtherEventFlags;
        BSInputEnableManager_EnableLayer* entry = &mgr->kLayers_pBuffer[idx];
        if (*ctx->abEnable) {
            entry->uiOtherInputEvents |= mask;
        } else {
            entry->uiOtherInputEvents &= ~mask;
        }
    }
    return ok;
}

// Updates other input enable layer flags under lock, refreshes cached results, and notifies listeners.
// src: PC_PDB_2019 0x141b236e0
void UpdateInputLayerOtherFlags(BSInputEnableManager* self, const LayerCtx* akFunctor, uint32_t aeSender) {
    uint32_t oldUser = 0;
    uint32_t newUser = 0;
    uint32_t oldOther = 0;
    uint32_t newOther = 0;
    {
        SpinLockGuard g1(self->kLayerLock);
        if (ApplyLayerOp(akFunctor)) {
            SpinLockGuard g2(self->kCacheLock);
            oldUser = self->uiCachedInputUserEventsFlags;
            oldOther = self->uiCachedOtherInputEventsFlags;
            BSInputEnableManager_UpdateCachedResults(self);
            newUser = self->uiCachedInputUserEventsFlags;
            newOther = self->uiCachedOtherInputEventsFlags;
        }
    }
    if (oldUser != newUser) {
        BSTEventSource_UserEventEnabledEvent_Notify(self->userSource, EventData(newUser, oldUser, aeSender));
    }
    if (oldOther != newOther) {
        BSTEventSource_OtherEventEnabledEvent_Notify(self->otherSource, EventData(newOther, oldOther, aeSender));
    }
}
}   // namespace ns_BSInputEnableManager_NotifyLayerChanged_lambda_b89fe127

// @f4 0x141b23850  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_InputEnableLayerDestroyedEvent {
// BSTArray_ctor_InputEnableLayerDestroyedEvent: initialises an empty heap-allocated BSTArray (allocator block, then element
// count).

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_base);

struct EmptyHeapArray
{
    EmptyHeapArray* BSTArray_ctor_InputEnableLayerDestroyedEvent();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

EmptyHeapArray* EmptyHeapArray::BSTArray_ctor_InputEnableLayerDestroyedEvent()
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace ns_BSTArray_ctor_InputEnableLayerDestroyedEvent

// @f4 0x141b23870  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_OtherEventEnabledEvent_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_OtherEventEnabledEvent_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141b23890  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_UserEventEnabledEvent_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_UserEventEnabledEvent_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141b238b0  bscore/BSTArray.inl:72
namespace ns_BSTArray_ctor_BSTSmartPointer_BSInputEnableLayer_BSTSmartPointerIntrusiveRefCount_uint {
// Constructs an array and fills it through BSTArray_InitialSetup_BSInputEnableLayer with the two given values (count and initial value).

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // allocator constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // array base constructor

struct FilledArray
{
	FilledArray* BSTArray_ctor_BSTSmartPointer_BSInputEnableLayer_BSTSmartPointerIntrusiveRefCount_uint(uint32_t a_first, uint32_t a_second);
	void BSTArray_InitialSetup_BSInputEnableLayer(uint32_t a_first, uint32_t a_second);  // fill

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

FilledArray* FilledArray::BSTArray_ctor_BSTSmartPointer_BSInputEnableLayer_BSTSmartPointerIntrusiveRefCount_uint(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
	BSTArrayHeapAllocator_ctor(&allocator);
	BSTArrayBase_ctor(&base);
	BSTArray_InitialSetup_BSInputEnableLayer(aiReserveSize, aiInitialSize);
	return this;
}
}   // namespace ns_BSTArray_ctor_BSTSmartPointer_BSInputEnableLayer_BSTSmartPointerIntrusiveRefCount_uint

// @f4 0x141b23900  bscore/BSTArray.inl:72
void BSTArray_BSFixedString_BSTArrayHeapAllocator_InitialSetup(void*, int, int);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTArray_BSFixedString_BSTArrayHeapAllocator_ctor_BSInputEnableManager(void* apArg1, int apArg2, int apArg3)
{
    BSTArrayHeapAllocator_ctor(apArg1);
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    BSTArray_BSFixedString_BSTArrayHeapAllocator_InitialSetup(apArg1, apArg2, apArg3);
    return apArg1;
}

// @f4 0x141b23950  bscore/BSTArray.inl:72
namespace ns_BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_ctor {
void BSTArray_InitialSetup_BSInputEnableManager(void*, int, int);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_ctor(void* apArg1, int aiReserveSize, int aiInitialSize)
{
    BSTArrayHeapAllocator_ctor(apArg1);
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    BSTArray_InitialSetup_BSInputEnableManager(apArg1, aiReserveSize, aiInitialSize);
    return apArg1;
}
}   // namespace ns_BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_ctor

// @f4 0x141b23a20  bscore/bstevent.h:126
namespace ns_BSTEventSource_InputEnableLayerDestroyedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_InputEnableLayerDestroyedEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_InputEnableLayerDestroyedEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_InputEnableLayerDestroyedEvent::BSTEventSource_InputEnableLayerDestroyedEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_InputEnableLayerDestroyedEvent_ctor

// @f4 0x141b23a90  bscore/bstevent.h:126
namespace ns_BSTEventSource_OtherEventEnabledEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_OtherEventEnabledEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_OtherEventEnabledEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_OtherEventEnabledEvent::BSTEventSource_OtherEventEnabledEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_OtherEventEnabledEvent_ctor

// @f4 0x141b23b00  bscore/bstevent.h:126
namespace ns_BSTEventSource_UserEventEnabledEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_UserEventEnabledEvent {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_UserEventEnabledEvent();
};

// Starts unlocked with empty lists.
BSTEventSource_UserEventEnabledEvent::BSTEventSource_UserEventEnabledEvent() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_UserEventEnabledEvent_ctor

// @f4 0x141b23bc0
namespace ns_BSInputEnableManager_ActiveDisableLayerInfo_ctor {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSInputEnableManager_ActiveDisableLayerInfo {
    uint32_t uiLayerID;
    uint32_t pad04;
    void* sDebugName;
    uint32_t uiUserEventFlags;
    uint32_t uiOtherEventFlags;
};

extern "C" BSInputEnableManager_ActiveDisableLayerInfo* BSInputEnableManager_ActiveDisableLayerInfo_ctor(BSInputEnableManager_ActiveDisableLayerInfo* self, const BSInputEnableManager_ActiveDisableLayerInfo* other)
{
    self->uiLayerID = other->uiLayerID;
    BSFixedString_ctor_2(&self->sDebugName, &other->sDebugName);
    self->uiUserEventFlags = other->uiUserEventFlags;
    self->uiOtherEventFlags = other->uiOtherEventFlags;
    return self;
}
}   // namespace ns_BSInputEnableManager_ActiveDisableLayerInfo_ctor

// @f4 0x141b23c00  bsdevices/BSInputEnableManager.h:191
namespace ns_BSInputEnableManager_ActiveDisableLayerInfo_ctor_uint {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct ActiveDisableLayerInfo {
    uint32_t uiLayerID;
    uint32_t pad04;
    void* sDebugName;
    uint32_t uiUserEventFlags;
    uint32_t uiOtherEventFlags;
};

extern "C" ActiveDisableLayerInfo* BSInputEnableManager_ActiveDisableLayerInfo_ctor_uint(ActiveDisableLayerInfo* self, uint32_t auiLayerID, const void* asDebugName, uint32_t auiUserEventDisables, uint32_t auiOtherEventDisables)
{
    self->uiLayerID = auiLayerID;
    BSFixedString_ctor_2(&self->sDebugName, asDebugName);
    self->uiUserEventFlags = auiUserEventDisables;
    self->uiOtherEventFlags = auiOtherEventDisables;
    return self;
}
}   // namespace ns_BSInputEnableManager_ActiveDisableLayerInfo_ctor_uint

// @f4 0x141b23eb0  bsdevices/BSInputEnableManager.h:148
namespace ns_BSInputEnableManager_DebugNameFunctor_lambda_51898d9d_operator_call {
struct StringLeaf {
    char* text;
};

struct StringMid {
    StringLeaf* leaf;
};

struct RootObject {
    void* unk00;
    StringMid* mid;
};

struct FixedStringData {
    void* pData;
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern FixedStringData BSFixedString_QEmptyString_empty;
extern uint8_t atexit_BSFixedString_QEmptyString_empty;

extern void BSFixedString_ctor_char(FixedStringData* self, const char* str);
extern FixedStringData& BSFixedString_operator_shl(FixedStringData* self, const char* str);
extern FixedStringData& BSFixedString_operator_assign(FixedStringData* self, const FixedStringData& other);
extern void atexit_atonexit(void* target);

FixedStringData& BSInputEnableManager_DebugNameFunctor_lambda_51898d9d_operator_call(RootObject* root, FixedStringData& arArg)
{
    char* text = root->mid->leaf->text;
    if (text != 0)
        return BSFixedString_operator_shl(&arArg, text);

    int flags = BSFixedString_QEmptyString_local_static_guard;
    if ((flags & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_operator_assign(&arArg, BSFixedString_QEmptyString_empty);
}
}   // namespace ns_BSInputEnableManager_DebugNameFunctor_lambda_51898d9d_operator_call

// @f4 0x141b23f20
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSInputEnableManager_DebugNameFunctor_lambda_51898d9d_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSInputEnableManager_DebugNameFunctor_scalar_deleting_dtor_lambda_51898d9d(void** self, uint32_t flags) {
    *self = BSInputEnableManager_DebugNameFunctor_lambda_51898d9d_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x141b23f70  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_InputEnableLayerDestroyedEvent {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_InputEnableLayerDestroyedEvent(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add_InputEnableLayerDestroyedEvent(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[iindex]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_InputEnableLayerDestroyedEvent

// @f4 0x141b23fd0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_OtherEventEnabledEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkOtherEventEnabledEvent;  // BSTEventSink<OtherEventEnabledEvent>

// BSTArray<BSTEventSink<OtherEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkOtherEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkOtherEventEnabledEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkOtherEventEnabledEventPtrArray::Add(BSTEventSinkOtherEventEnabledEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkOtherEventEnabledEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkOtherEventEnabledEvent**>(data)[iindex]) BSTEventSinkOtherEventEnabledEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_OtherEventEnabledEvent_BSTArrayHeapAllocator_Add

// @f4 0x141b24030  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_UserEventEnabledEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkUserEventEnabledEvent;  // BSTEventSink<UserEventEnabledEvent>

// BSTArray<BSTEventSink<UserEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUserEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkUserEventEnabledEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkUserEventEnabledEventPtrArray::Add(BSTEventSinkUserEventEnabledEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkUserEventEnabledEvent*));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkUserEventEnabledEvent**>(data)[iindex]) BSTEventSinkUserEventEnabledEvent*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_UserEventEnabledEvent_BSTArrayHeapAllocator_Add

// @f4 0x141b24090  bscore/BSTObjectArena.h:185
namespace ns_BSTObjectArena_Add_BSInputEnableManager {
extern "C" void* BSTObjectArena_Reserve_BSInputEnableManager(void* self);
extern "C" void BSFixedString_ctor_2(void* dst, void* src);

struct BSTObjectArena {
    uint8_t unk00[0x38];
    uint32_t Size;
};

struct ActiveDisableLayerInfo {
    uint32_t uiLayerID;
    uint8_t unk04[0x4];
    uint64_t sDebugName;
    uint32_t uiUserEventFlags;
    uint32_t uiOtherEventFlags;
};

extern "C" uint32_t BSTObjectArena_Add_BSInputEnableManager(BSTObjectArena* self, ActiveDisableLayerInfo* amValue)
{
    ActiveDisableLayerInfo* node = static_cast<ActiveDisableLayerInfo*>(BSTObjectArena_Reserve_BSInputEnableManager(self));
    if (node != nullptr) {
        node->uiLayerID = amValue->uiLayerID;
        BSFixedString_ctor_2(&node->sDebugName, &amValue->sDebugName);
        node->uiUserEventFlags = amValue->uiUserEventFlags;
        node->uiOtherEventFlags = amValue->uiOtherEventFlags;
    }
    return self->Size - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSInputEnableManager

// @f4 0x141b240f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_InputEnableLayerDestroyedEvent {
struct BSTEventSinkInputEnableLayerDestroyedEvent;  // BSTEventSink<InputEnableLayerDestroyedEvent>

// BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInputEnableLayerDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkInputEnableLayerDestroyedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkInputEnableLayerDestroyedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_InputEnableLayerDestroyedEvent

// @f4 0x141b24130  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_OtherEventEnabledEvent {
struct BSTEventSinkOtherEventEnabledEvent;  // BSTEventSink<OtherEventEnabledEvent>

// BSTArray<BSTEventSink<OtherEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkOtherEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkOtherEventEnabledEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkOtherEventEnabledEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_OtherEventEnabledEvent

// @f4 0x141b24170  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_UserEventEnabledEvent {
struct BSTEventSinkUserEventEnabledEvent;  // BSTEventSink<UserEventEnabledEvent>

// BSTArray<BSTEventSink<UserEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUserEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkUserEventEnabledEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkUserEventEnabledEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_UserEventEnabledEvent

// @f4 0x141b24210  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSInputEnableLayer {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BSInputEnableLayer(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BSInputEnableLayer(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_BSInputEnableLayer

// @f4 0x141b24250  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSInputEnableManager {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BSInputEnableManager(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BSInputEnableManager(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_BSInputEnableManager

// @f4 0x141b24290  bscore/BSTArray.inl:1495
namespace ns_BSTArray_InitialSetup_BSInputEnableLayer {

bool BSTArrayBase_InitialReserve(void* arrayBase, const void* functor, uint32_t reserveSize, uint32_t elemSize);

struct BSTArray
{
    SmartPtr* pBuffer;
    uint32_t iAllocSize;
    uint32_t pad0C;
    uint32_t iSize;

    bool BSTArray_InitialSetup_BSInputEnableLayer(uint32_t aiReserveSize, uint32_t aiInitialSize);
};

bool BSTArray::BSTArray_InitialSetup_BSInputEnableLayer(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    uint32_t reserveSize = (aiReserveSize > aiInitialSize) ? aiReserveSize : aiInitialSize;
    iSize = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(this));
    bool bres = BSTArrayBase_InitialReserve(&iSize, &functor, reserveSize, sizeof(SmartPtr));
    if (bres && aiInitialSize != 0)
    {
        SmartPtr* p = pBuffer;
        for (uint32_t i = 0; i < aiInitialSize; ++i)
        {
            new (p + i) SmartPtr();
        }
        iSize = aiInitialSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_InitialSetup_BSInputEnableLayer

// @f4 0x141b243b0  bscore/BSTArray.inl:1495
namespace ns_BSTArray_InitialSetup_BSInputEnableManager {
// src: PDB 1.10.155

extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" bool BSTArrayBase_InitialReserve(void* arrBase, BSTArrayBase::IAllocatorFunctor& func, uint32_t cap, uint32_t itemSize);

struct LocalFunc {
    void* vftable;
    void* allocator;
};

struct Elem {
    uint64_t val;
    Elem() : val(0) {}
};

struct BSTArray_BSInputEnableManager_EnableLayer {
    Elem* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk0c;
    uint32_t iSize;

    bool InitialSetup(uint32_t initCap, uint32_t initSize);
};

bool BSTArray_BSInputEnableManager_EnableLayer::InitialSetup(uint32_t aiReserveSize, uint32_t aiInitialSize) {
    iSize = 0;
    uint32_t allocCap = (aiReserveSize > aiInitialSize) ? aiReserveSize : aiInitialSize;
    LocalFunc func;
    func.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    func.allocator = this;
    bool bres = BSTArrayBase_InitialReserve(&iSize, *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), allocCap, sizeof(Elem));
    if (bres && aiInitialSize) {
        Elem* p = pBuffer;
        for (uint32_t i = 0; i < aiInitialSize; ++i) {
            ::new (&p[i]) Elem();
        }
        iSize = aiInitialSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_InitialSetup_BSInputEnableManager

// @f4 0x141b24440  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_InputEnableLayerDestroyedEvent {
struct BSTEventSinkInputEnableLayerDestroyedEvent;  // BSTEventSink<InputEnableLayerDestroyedEvent>

// BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInputEnableLayerDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkInputEnableLayerDestroyedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkInputEnableLayerDestroyedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_InputEnableLayerDestroyedEvent

// @f4 0x141b24470  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_OtherEventEnabledEvent {
struct BSTEventSinkOtherEventEnabledEvent;  // BSTEventSink<OtherEventEnabledEvent>

// BSTArray<BSTEventSink<OtherEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkOtherEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkOtherEventEnabledEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkOtherEventEnabledEvent*));
}
}   // namespace ns_BSTArray_MoveItems_OtherEventEnabledEvent

// @f4 0x141b244a0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_UserEventEnabledEvent {
struct BSTEventSinkUserEventEnabledEvent;  // BSTEventSink<UserEventEnabledEvent>

// BSTArray<BSTEventSink<UserEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUserEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkUserEventEnabledEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkUserEventEnabledEvent*));
}
}   // namespace ns_BSTArray_MoveItems_UserEventEnabledEvent

// @f4 0x141b244d0  bscore/bstevent.h:207
namespace ns_BSTEventSource_InputEnableLayerDestroyedEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class InputEnableLayerDestroyedEvent;
class BSTEventSource_InputEnableLayerDestroyedEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const InputEnableLayerDestroyedEvent* event, BSTEventSource_InputEnableLayerDestroyedEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_InputEnableLayerDestroyedEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_InputEnableLayerDestroyedEvent_Notify(const InputEnableLayerDestroyedEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_InputEnableLayerDestroyedEvent::BSTEventSource_InputEnableLayerDestroyedEvent_Notify(const InputEnableLayerDestroyedEvent* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_InputEnableLayerDestroyedEvent_Notify

// @f4 0x141b247d0  bscore/bstevent.h:207
namespace ns_BSTEventSource_OtherEventEnabledEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class OtherEventEnabledEvent;
class BSTEventSource_OtherEventEnabledEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const OtherEventEnabledEvent* event, BSTEventSource_OtherEventEnabledEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_OtherEventEnabledEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_OtherEventEnabledEvent_Notify(const OtherEventEnabledEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_OtherEventEnabledEvent::BSTEventSource_OtherEventEnabledEvent_Notify(const OtherEventEnabledEvent* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_OtherEventEnabledEvent_Notify

// @f4 0x141b24ad0  bscore/bstevent.h:207
namespace ns_BSTEventSource_UserEventEnabledEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UserEventEnabledEvent;
class BSTEventSource_UserEventEnabledEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UserEventEnabledEvent* event, BSTEventSource_UserEventEnabledEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_UserEventEnabledEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_UserEventEnabledEvent_Notify(const UserEventEnabledEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_UserEventEnabledEvent::BSTEventSource_UserEventEnabledEvent_Notify(const UserEventEnabledEvent* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_UserEventEnabledEvent_Notify

// @f4 0x141b24e10  bscore/bstevent.h:131
namespace ns_BSTEventSource_InputEnableLayerDestroyedEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct BSTEventSource_InputEnableLayerDestroyedEvent
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_InputEnableLayerDestroyedEvent_RegisterSink(BSTEventSource_InputEnableLayerDestroyedEvent* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->mLock, 0);
	if (lists->cNotifying > 0)
		lists->pPendingRegistersA.AddUnique(pSink);
	else
		lists->pSinksA.AddUnique(pSink);
	uint32_t index = lists->pPendingUnregistersA.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pPendingUnregistersA.RemoveAt(index);
	lists->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_InputEnableLayerDestroyedEvent_RegisterSink

// @f4 0x141b24fc0  bscore/bstevent.h:131
namespace ns_BSTEventSource_OtherEventEnabledEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct BSTEventSource_OtherEventEnabledEvent
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_OtherEventEnabledEvent_RegisterSink(BSTEventSource_OtherEventEnabledEvent* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->mLock, 0);
	if (lists->cNotifying > 0)
		lists->pPendingRegistersA.AddUnique(pSink);
	else
		lists->pSinksA.AddUnique(pSink);
	uint32_t index = lists->pPendingUnregistersA.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pPendingUnregistersA.RemoveAt(index);
	lists->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_OtherEventEnabledEvent_RegisterSink

// @f4 0x141b25170  bscore/bstevent.h:131
namespace ns_BSTEventSource_UserEventEnabledEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingRegistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingRegistersA.Push(pSink);
        }
    } else {
        if (pSinksA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pSinksA.Push(pSink);
        }
    }

    uint32_t unregIdx = pPendingUnregistersA.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingUnregistersA.RemoveFast(unregIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_UserEventEnabledEvent_RegisterSink

// @f4 0x141b25320  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_InputEnableLayerDestroyedEvent {
void BSTArray_RemoveFast_InputEnableLayerDestroyedEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_InputEnableLayerDestroyedEvent

// @f4 0x141b25380  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_OtherEventEnabledEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x141b253e0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_UserEventEnabledEvent {
void BSTArray_RemoveFast_UserEventEnabledEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_UserEventEnabledEvent

// @f4 0x141b25440  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSInputEnableManager {
struct Arena;


struct BSTObjectArena_Page
{
    QueueEntry cBuffer[32];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena
{
    Arena* pScrapHeap;
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    QueueEntry* pCurrAddPos;
    QueueEntry* pCurrHeadPos;
    uint32_t Size;
};

BSTObjectArena_Page* BSTObjectArenaScrapAlloc_Allocate(BSTObjectArena* pool, uint32_t size);

QueueEntry* BSTObjectArena_Reserve_BSInputEnableManager(BSTObjectArena* pool)
{
    if (!pool->pCurr || pool->pCurrAddPos == pool->pCurr->cBuffer + 32)
    {
        BSTObjectArena_Page* block = pool->pAvail;
        if (block)
            pool->pAvail = block->pNext;
        else
            block = BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(BSTObjectArena_Page));

        if (block)
        {
            block->pNext = 0;
            *pool->ppTail = block;
            pool->ppTail = &block->pNext;
        }

        pool->pCurr = block;
        pool->pCurrAddPos = block ? block->cBuffer : 0;
        if (!pool->pCurrHeadPos)
            pool->pCurrHeadPos = pool->pCurrAddPos;
    }

    ++pool->Size;
    return pool->pCurrAddPos++;
}
}   // namespace ns_BSTObjectArena_Reserve_BSInputEnableManager

// @f4 0x141b254f0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BSInputEnableLayer {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void __fastcall MemoryManager_UpdateInitState(char*, uint32_t*);
void __fastcall MemoryManager_Deallocate(void*, void*, bool);
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void __fastcall BSInputEnableManager_LayerFreed(void*, uint32_t);
bool __fastcall BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems_BSInputEnableLayer(void*, uint32_t, uint32_t);
}

struct BSInputEnableLayer {
    uint32_t uiLayerID;
    volatile long uiRefCount;
};

struct BSTSmartPointer_BSInputEnableLayer {
    BSInputEnableLayer* pPtr;
    __forceinline BSTSmartPointer_BSInputEnableLayer() : pPtr(0) {}
    __forceinline ~BSTSmartPointer_BSInputEnableLayer() {
        BSInputEnableLayer* p = pPtr;
        if (p) {
            long rc = _InterlockedDecrement(&p->uiRefCount);
            if (rc == 1) {
                BSInputEnableManager_LayerFreed(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, p->uiLayerID);
            } else if (rc == 0) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
            }
        }
    }
};

struct SmartPtrHeapAlloc {
    BSTSmartPointer_BSInputEnableLayer* data;
    uint32_t capacity;
    uint32_t pad;
};

struct BSTArray : public SmartPtrHeapAlloc {
    uint32_t iSize;

    __forceinline void ConstructItems(uint32_t start, uint32_t count) {
        BSTSmartPointer_BSInputEnableLayer* p = &data[start];
        if (count != 0) {
            size_t i = count;
            do {
                new (p) BSTSmartPointer_BSInputEnableLayer();
                ++p;
            } while (--i);
        }
    }

    __forceinline void Clear() {
        if (data) {
            BSTSmartPointer_BSInputEnableLayer* p = data;
            uint32_t count = iSize;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~BSTSmartPointer_BSInputEnableLayer();
                    ++p;
                } while (--i);
            }
            iSize = 0;
        }
    }

    // src: PC_PDB_2019 0x141b254f0
    bool BSTArray_SetSize_BSInputEnableLayer(uint32_t newSize);
};

bool BSTArray::BSTArray_SetSize_BSInputEnableLayer(uint32_t aiNewSize) {
    bool bres = true;
    if (aiNewSize == 0) {
        Clear();
    } else if (aiNewSize == iSize) {
        bres = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSTSmartPointer_BSInputEnableLayer));
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, iSize, 0, 0, sizeof(BSTSmartPointer_BSInputEnableLayer));
        }
        if (bres) {
            ConstructItems(iSize, aiNewSize - iSize);
        }
    } else if (aiNewSize < iSize) {
        BSTArray_DestructItems_BSInputEnableLayer(this, aiNewSize, iSize - aiNewSize);
    } else {
        ConstructItems(iSize, aiNewSize - iSize);
    }
    if (bres) {
        iSize = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_SetSize_BSInputEnableLayer

// @f4 0x141b25670  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_SetSize {
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall BSTArrayHeapAllocator_Allocate(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall BSTArrayHeapAllocator_Reallocate(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange(uint64_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint64_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array::Resize(uint32_t aiNewSize) {
    bool bres = true;
    if (aiNewSize == 0) {
        clear();
    } else if (aiNewSize == size) {
        bres = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(uint64_t));
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(uint64_t));
        }
        if (bres) {
            ConstructRange(reinterpret_cast<uint64_t*>(data) + size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        ConstructRange(reinterpret_cast<uint64_t*>(data) + size, aiNewSize - size);
    }
    if (bres) {
        size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_SetSize

// @f4 0x141b25770  bscore/bstevent.h:166
namespace ns_BSTEventSource_InputEnableLayerDestroyedEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_InputEnableLayerDestroyedEvent
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSTArray_RemoveFast_InputEnableLayerDestroyedEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_InputEnableLayerDestroyedEvent_UnregisterSink(BSTEventSource_InputEnableLayerDestroyedEvent* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pPendingUnregistersA;
        if (source->pPendingUnregistersA.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_InputEnableLayerDestroyedEvent(list, found, 1);
    }
    uint32_t index = source->pPendingRegistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingRegistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_InputEnableLayerDestroyedEvent_UnregisterSink

// @f4 0x141b25910  bscore/bstevent.h:166
namespace ns_BSTEventSource_OtherEventEnabledEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_OtherEventEnabledEvent
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSTArray_RemoveFast_OtherEventEnabledEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_OtherEventEnabledEvent_UnregisterSink(BSTEventSource_OtherEventEnabledEvent* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pPendingUnregistersA;
        if (source->pPendingUnregistersA.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_OtherEventEnabledEvent(list, found, 1);
    }
    uint32_t index = source->pPendingRegistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingRegistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_OtherEventEnabledEvent_UnregisterSink

// @f4 0x141b25ab0  bscore/bstevent.h:166
namespace ns_BSTEventSource_UserEventEnabledEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_UserEventEnabledEvent
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSTArray_RemoveFast_UserEventEnabledEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UserEventEnabledEvent_UnregisterSink(BSTEventSource_UserEventEnabledEvent* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pPendingUnregistersA;
        if (source->pPendingUnregistersA.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_UserEventEnabledEvent(list, found, 1);
    }
    uint32_t index = source->pPendingRegistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingRegistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_UserEventEnabledEvent_UnregisterSink

// @f4 0x142bfd410
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUnknownFlagC_BSInputEnableManager;
void BSFixedString_dtor(void *object);

void atexit_lambda_3abba1c1_operator_sUnknownFlagC() { BSFixedString_dtor(&sUnknownFlagC_BSInputEnableManager); }
