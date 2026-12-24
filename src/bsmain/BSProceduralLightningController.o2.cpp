// Functions of bsmain/BSProceduralLightningController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"

// @f4 0x141cf7030
namespace ns_BSProceduralLightningController_GetRTTI {
class NiRTTI;
class BSProceduralLightningController;
extern const NiRTTI BSProceduralLightningController_ms_RTTI;

// src: RTTI identifies the receiver of BSProceduralLightningController_GetRTTI_void. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSProceduralLightningController_GetRTTI(const BSProceduralLightningController*)
{
    return &BSProceduralLightningController_ms_RTTI;
}
}   // namespace ns_BSProceduralLightningController_GetRTTI

// @f4 0x141cf7040
namespace ns_BSProceduralLightningTasklet_GetShape {
struct RefCounted
{
    virtual void Unk00();
    virtual void Release();
    long refCount;
};

struct Holder
{
    uint8_t unk00[0x90];
    RefCounted* object;
};

void BSProceduralLightningTasklet_GetShape(Holder* holder, RefCounted** slot)
{
    RefCounted* previous = *slot;
    RefCounted* incoming = holder->object;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        *slot = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release();
    }
}
}   // namespace ns_BSProceduralLightningTasklet_GetShape

// @f4 0x141cf7080
namespace ns_BSProceduralLightningTasklet_IncRef {
struct Object {
    char unk00[0xbc];
    volatile long refCount;  // bc
};

// src: reasoned; atomically increments the +0xbc count and returns the new value. Name unknown.
long BSProceduralLightningTasklet_IncRef(Object* object)
{
    return _InterlockedIncrement(&object->refCount);
}
}   // namespace ns_BSProceduralLightningTasklet_IncRef

// @f4 0x141cf7090
namespace ns_BSTSingletonSDM_Jobber_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct JobberDispatch;
struct JobberStorage {
    const JobberDispatch* dispatch;
};

extern JobberStorage* BSTSingletonSDMBase_pinstanceS_350;
extern JobberStorage BSTSingletonSDMOpStaticBuffer_Jobber_QBuffer_cBuffer;
extern const JobberDispatch Jobber_vftable;

void BSTaskJobber_ctor(JobberStorage* storage, void* context, uint32_t capacity);

void BSTSingletonSDM_Jobber_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_350) {
        JobberStorage* storage = &BSTSingletonSDMOpStaticBuffer_Jobber_QBuffer_cBuffer;
        BSTaskJobber_ctor(storage, 0, 0x20);
        BSTSingletonSDMBase_pinstanceS_350 = storage;
        storage->dispatch = &Jobber_vftable;
    }
}
}   // namespace ns_BSTSingletonSDM_Jobber_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x141cf70e0
namespace ns_BSTSingletonSDMBase_InitSDM_BSProceduralLightningController {
extern "C" void BSTaskJobber_ctor(void* self, uint32_t a, uint32_t b);
extern "C" void* Jobber_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_350;
extern "C" void* BSTSingletonSDMOpStaticBuffer_Jobber_QBuffer_cBuffer;

extern "C" void BSTSingletonSDMBase_InitSDM_BSProceduralLightningController()
{
    if (BSTSingletonSDMBase_pinstanceS_350 == nullptr) {
        void** obj = &BSTSingletonSDMOpStaticBuffer_Jobber_QBuffer_cBuffer;
        BSTaskJobber_ctor(obj, 0, 0x20);
        BSTSingletonSDMBase_pinstanceS_350 = obj;
        BSTSingletonSDMOpStaticBuffer_Jobber_QBuffer_cBuffer = &Jobber_vftable;
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSProceduralLightningController

// @f4 0x141cf7130
namespace ns_BSProceduralLightningController_InterpolatorIsCorrectType {
// src: modding community (Gamebryo NiRTTI: name, then the base class's RTTI)
struct LightningRTTI {
    const char* name;
    const LightningRTTI* base;
};

extern LightningRTTI NiBoolTimelineInterpolator_ms_RTTI;  // the exact interpolator class for the first two targets
extern LightningRTTI NiFloatInterpolator_ms_RTTI;  // NiFloatInterpolator::ms_RTTI

// src: modding community (Gamebryo NiObject: GetRTTI is vtable slot 2)
class LightningInterpolator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const LightningRTTI* GetRTTI();  // slot 2
};

// src: modding community (Gamebryo NiIsKindOf, inlined)
inline bool IsKindOf(const LightningRTTI* rtti, LightningInterpolator* object)
{
    if (!object) {
        return false;
    }
    for (const LightningRTTI* r = object->GetRTTI(); r; r = r->base) {
        if (r == rtti) {
            return true;
        }
    }
    return false;
}

// src: modding community (Gamebryo NiIsExactKindOf, inlined)
inline bool IsExactKindOf(const LightningRTTI* rtti, LightningInterpolator* object)
{
    if (!object) {
        return false;
    }
    return object->GetRTTI() == rtti;
}

class BSProceduralLightningController;

// src: modding community (NiInterpController::InterpolatorIsCorrectType(interpolator, index), slot 62, overridden by
// BSProceduralLightningController) and RTTI. Targets 0 and 1 take one exact interpolator class, 2 to 8 any float
// interpolator.
bool InterpolatorIsCorrectType(BSProceduralLightningController* controller, LightningInterpolator* interpolator, unsigned short index)
{
    switch (index) {
    case 0:
    case 1:
        return IsExactKindOf(&NiBoolTimelineInterpolator_ms_RTTI, interpolator);
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        return IsKindOf(&NiFloatInterpolator_ms_RTTI, interpolator);
    default:
        return false;
    }
}
}   // namespace ns_BSProceduralLightningController_InterpolatorIsCorrectType

// @f4 0x141cf71a0
namespace ns_BSTSingletonSDM_Jobber_BSTSingletonSDMOpStaticBuffer_KillSDM {
class SingletonObject
{
public:
    virtual ~SingletonObject();
};

extern SingletonObject* BSTSingletonSDMBase_pinstanceS_350;

// src: reasoned name (destroys the singleton in place and clears its pointer)
void BSTSingletonSDM_Jobber_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_350) {
        BSTSingletonSDMBase_pinstanceS_350->~SingletonObject();
        BSTSingletonSDMBase_pinstanceS_350 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_Jobber_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x141cf71d0
namespace ns_BSTSingletonSDMBase_KillSDM_BSProceduralLightningController {
// `anonymous_namespace'::Jobber: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_Jobber {
public:
    virtual ~Anonymous_namespace_Jobber();
};

extern Anonymous_namespace_Jobber* BSTSingletonSDMBase_pinstanceS_350_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::Jobber,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::Jobber>>>
struct Anonymous_namespace_JobberSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_JobberSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_350_global) {
        BSTSingletonSDMBase_pinstanceS_350_global->~Anonymous_namespace_Jobber();
        BSTSingletonSDMBase_pinstanceS_350_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSProceduralLightningController

// @f4 0x141cf7200
namespace ns_BSTEventSource_BSProceduralGeomEvent_Notify {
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

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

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

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSProceduralGeomEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSProceduralGeomEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSProceduralGeomEvent_Notify
