// Functions of bshavok/bhkCharProxyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x141dc27e0
namespace ns_bhkCharProxyControllerCinfo_ctor {
// Havok character-proxy controller creation data, with a vtable from RTTI. (the vtable and
// class locator for bhkCharProxyControllerCinfo)

extern "C" void bhkCharacterControllerCinfo_ctor(void* self, bool a, int b);
extern "C" void hknpCharacterProxyCinfo_ctor_void(void* self);

// Shared zero vector used to clear the controller's cached transforms.
extern __declspec(align(16)) float g_vectorfConstants_2_m128_f32_0[4];

// The base initializer installs its own state; this class only adds the derived vtable.
struct __declspec(novtable) ProxyBase {
    virtual void base_vf();
    ProxyBase(bool a, int b) { bhkCharacterControllerCinfo_ctor(this, a, b); }
};

class bhkCharProxyControllerCinfo : public ProxyBase {
public:
    bhkCharProxyControllerCinfo();  // src: RTTI
    virtual void vf();

private:
    char pad0[0x98];
    char sub[0x10];
    __m128 v1;
    char pad_v[0x10];
    __m128 v2;
    uint64_t q;
    char pad1[0x18];
    uint32_t field100, field104;
    char pad2[0x1c];
    int i1;
    float f2;
};

bhkCharProxyControllerCinfo::bhkCharProxyControllerCinfo() : ProxyBase(true, 0) {
    hknpCharacterProxyCinfo_ctor_void(sub);
    i1 = 4;
    f2 = 10.0f;
    v1 = _mm_load_ps(g_vectorfConstants_2_m128_f32_0);
    v2 = _mm_load_ps(g_vectorfConstants_2_m128_f32_0);
    q = 0x3f800000ULL;
    field100 = 0;
    field104 = 0;
}
}   // namespace ns_bhkCharProxyControllerCinfo_ctor

// @f4 0x141dc2860
namespace ns_bhkCharProxyControllerCinfo_dtor {
struct Object
{
	void** pVtable;
	char pad08[0x98];
	void** pVtablea0;
};
extern void* bhkCharProxyControllerCinfo_vftable[];
extern void* hkBaseObject_vftable[];
void bhkCharacterControllerCinfo_dtor(Object* apThis);

void bhkCharProxyControllerCinfo_dtor(Object* apThis)
{
	apThis->pVtable = bhkCharProxyControllerCinfo_vftable;
	apThis->pVtablea0 = hkBaseObject_vftable;
	bhkCharacterControllerCinfo_dtor(apThis);
}
}   // namespace ns_bhkCharProxyControllerCinfo_dtor

// @f4 0x141dc2890
namespace ns_bhkCharProxyControllerCinfo_GetKeepDistanceImpl {
float bhkCharProxyControllerCinfo_GetKeepDistanceImpl(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x11c);
}
}   // namespace ns_bhkCharProxyControllerCinfo_GetKeepDistanceImpl

// @f4 0x141dc28a0
namespace ns_bhkCharProxyControllerCinfo_GetContactAngleSensitivityImpl {
float bhkCharProxyControllerCinfo_GetContactAngleSensitivityImpl(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x120);
}
}   // namespace ns_bhkCharProxyControllerCinfo_GetContactAngleSensitivityImpl

// @f4 0x141dc28b0
namespace ns_bhkCharProxyControllerCinfo_SetContactAngleSensitivityImpl {
void bhkCharProxyControllerCinfo_SetContactAngleSensitivityImpl(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x120) = value;
}
}   // namespace ns_bhkCharProxyControllerCinfo_SetContactAngleSensitivityImpl

// @f4 0x141dc28c0
namespace ns_bhkCharProxyControllerCinfo_SetPositionImpl {
class bhkCharProxyControllerCinfo;

// src: RTTI (slot 1 of bhkCharProxyControllerCinfo's vtable); the function's name is not known. Stores the 16-byte
// vector it is given at +0xB0.
void bhkCharProxyControllerCinfo_SetPositionImpl(bhkCharProxyControllerCinfo* object, const __m128* value)
{
    *reinterpret_cast<__m128*>(reinterpret_cast<char*>(object) + 0xB0) = *value;
}
}   // namespace ns_bhkCharProxyControllerCinfo_SetPositionImpl

// @f4 0x141dc28e0
namespace ns_bhkCharProxyControllerCinfo_SetOrientationImpl {
class bhkCharProxyControllerCinfo;

// src: RTTI (slot 2 of bhkCharProxyControllerCinfo's vtable); the function's name is not known. Stores the 16-byte
// vector it is given at +0xC0.
void bhkCharProxyControllerCinfo_SetOrientationImpl(bhkCharProxyControllerCinfo* object, const __m128* value)
{
    *reinterpret_cast<__m128*>(reinterpret_cast<char*>(object) + 0xC0) = *value;
}
}   // namespace ns_bhkCharProxyControllerCinfo_SetOrientationImpl

// @f4 0x141dc2900
namespace ns_bhkCharProxyControllerCinfo_GetStepHeightMultiplier {
extern float real_3f800000;

float bhkCharProxyControllerCinfo_GetStepHeightMultiplier()
{
    return real_3f800000;
}
}   // namespace ns_bhkCharProxyControllerCinfo_GetStepHeightMultiplier

// @f4 0x141dc2910
namespace ns_bhkCharProxyController_ctor {
extern __m128 g_vectorfConstants_33_m128_f32_0;
extern int bhkCharacterProxy_iCount;
extern BSSpinLock ProxyControllerALock;

template <int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t flags;
    uint8_t unk04[0x3c];
};
extern BSTSmallArrayHeapAllocator<160> ProxyControllerA;
extern void* ProxyControllerA_ExtendedBuffer_Core_Buffer_InternalA_0;
extern BSTArrayBase ProxyControllerA_iSize;

class bhkWorld;
class bhkCharacterControllerCinfo {
};

struct hknpBodyId {
    uint32_t bodyId;
    hknpBodyId(uint32_t value) : bodyId(value) {}
};

struct CachedVector {
    __m128 value;
    CachedVector() {}
    CachedVector(__m128 v) : value(v) {}
};

class bhkCharacterPointCollector {
public:
    bhkCharacterPointCollector(hknpBodyId bodyId, bhkWorld* world, bhkCharacterPointCollector* next);
    uint8_t unk00[0x420];
};

class NiObject {
protected:
    NiObject();
public:
    virtual void DeleteThis();
    uint8_t unk08[8];
};

class hkReferencedObject;

class bhkCharacterProxy : public NiObject {
public:
    bhkCharacterProxy()
        : NiObject()
        , spProxyNP()
        , m_ignoredCollisionStartCollector(0x7fffffff, nullptr, nullptr)
    {
    }
    struct ProxyRefPtr {
        hkReferencedObject* ptr;
        ProxyRefPtr() : ptr(nullptr) {}
    } spProxyNP;
    uint8_t unk18[8];
    bhkCharacterPointCollector m_ignoredCollisionStartCollector;
};

class ReferencedObjectStandIn {
public:
    ReferencedObjectStandIn() : refCount(0xFFFF0001) {}
    virtual void DummyRef() {}
protected:
    uint32_t refCount;
};

class hknpCharacterProxyListener : public ReferencedObjectStandIn {
};

class bhkCharacterController {
public:
    bhkCharacterController(const bhkCharacterControllerCinfo& info);
    virtual void DummyController();
    uint8_t unk08[0x448];
};

class bhkCharProxyControllerCinfo : public bhkCharacterControllerCinfo {
public:
    uint8_t unk00[0x150];
};

class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
public:
    bhkCharProxyController(bhkCharProxyControllerCinfo& arInfo);
private:
    void Init(bhkCharProxyControllerCinfo& arInfo);
public:
    CachedVector CachedPredictedPosition;
    bhkCharacterProxy Proxy;
    uint32_t NoSupportShapeKey;
    bool bNoStairFixup;
    void* pDeferredCommands;
};

// src: PC_PDB_2019 0x141dc2910
bhkCharProxyController::bhkCharProxyController(bhkCharProxyControllerCinfo& arInfo)
    : bhkCharacterController(arInfo)
    , CachedPredictedPosition(g_vectorfConstants_33_m128_f32_0)
    , Proxy()
{
    ++bhkCharacterProxy_iCount;
    NoSupportShapeKey = 0xffffffff;
    bNoStairFixup = false;
    pDeferredCommands = nullptr;
    Init(arInfo);

    ProxyControllerALock.Lock();

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<160> > functor(&ProxyControllerA);
    uint32_t capacity = ProxyControllerA.flags & ~(1u << 31);
    uint32_t index = ProxyControllerA_iSize.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff) {
        void* base = &ProxyControllerA_ExtendedBuffer_Core_Buffer_InternalA_0;
        if ((ProxyControllerA.flags & (1u << 31)) == 0)
            base = ProxyControllerA_ExtendedBuffer_Core_Buffer_InternalA_0;
        bhkCharProxyController** slot = (bhkCharProxyController**)base + index;
        if (slot != 0)
            *slot = this;
    }

    ProxyControllerALock.Unlock();
}
}   // namespace ns_bhkCharProxyController_ctor

// @f4 0x141dc2c50
namespace ns_bhkCharProxyController_CreateInstance {
// The engine keeps a per-thread "physics world already locked" flag in its
// thread-local block.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class bhkCharProxyController;
class bhkWorld;

// Stand-in for the world object a proxy update is applied to.  src: reasoned
// name (the object owns a bhkWorld* and is passed to the physics-world update)
class bhkWorldObject {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    bhkWorld* world;
};

void bhkNPCollisionObject_CreateInstance(bhkCharProxyController* controller, bhkWorldObject* object);
void bhkCharProxyController_SyncProxy(void* owner);
void hknpBSWorld_markForWrite(void* world);
void hknpBSWorld_unmarkForWrite(void* world);
void hknpBSWorld_unmarkForRead(void* world);

// bhkCharProxyController, virtual function slot 45.  src: RTTI (vtable slot)
void bhkCharProxyController_CreateInstance(bhkCharProxyController* self, bhkWorldObject* object)
{
    bhkNPCollisionObject_CreateInstance(self, object);

    // The world lock is only taken when the calling thread does not already
    // hold it; the unlock afterwards follows the same decision.
    int32_t unlockKind = 1;
    bhkWorld* world;
    if (!bhkAutoWorldMark_UseEmptyMarks) {
        if (object) {
            world = object->world;
            if (world) {
                hknpBSWorld_markForWrite(world);
            }
        } else {
            world = 0;
        }
    } else {
        unlockKind = 2;
        world = 0;
    }

    bhkCharProxyController_SyncProxy((char*)self - 0x10);

    if (world) {
        if (!unlockKind) {
            return hknpBSWorld_unmarkForRead(world);
        }
        hknpBSWorld_unmarkForWrite(world);
    }
}
}   // namespace ns_bhkCharProxyController_CreateInstance

// @f4 0x141dc2d00
namespace ns_bhkCharProxyController_SetCollisionFilterInfo {
struct bhkCharProxyController_SetCollisionFilterInfo_Proxy {
    uint8_t base[0x34];
    uint32_t value;
};

struct bhkCharProxyController_SetCollisionFilterInfo_Controller {
    uint8_t base[0x470];
    bhkCharProxyController_SetCollisionFilterInfo_Proxy* proxy;
};

struct bhkCharProxyController_SetCollisionFilterInfo_Value {
    uint32_t bits;
};

void bhkNPCollisionObject_SetCollisionFilterInfo(bhkCharProxyController_SetCollisionFilterInfo_Controller* controller, bhkCharProxyController_SetCollisionFilterInfo_Value value);

// Stores the value on the character proxy when one exists, then forwards it to the controller update.
void bhkCharProxyController_SetCollisionFilterInfo(bhkCharProxyController_SetCollisionFilterInfo_Controller* controller, bhkCharProxyController_SetCollisionFilterInfo_Value value)
{
    if (controller->proxy) {
        controller->proxy->value = value.bits;
    }
    bhkNPCollisionObject_SetCollisionFilterInfo(controller, value);
}
}   // namespace ns_bhkCharProxyController_SetCollisionFilterInfo

// @f4 0x141dc2d30
namespace ns_bhkCharProxyController_AddToWorld {
extern __declspec(thread) char bhkAutoWorldMark_UseEmptyMarks;      // thread already holds the world lock

void hknpBSWorld_markForWrite(void* target) throw();   // lock for read
void hknpBSWorld_unmarkForWrite(void* target) throw();   // unlock read
void hknpBSWorld_unmarkForRead(void* target) throw();   // unlock write
void bhkCharProxyController_SyncProxy(void* controller) throw();   // bhkCharProxyController::SyncProxy

struct bhkWorld
{
    char pad00[0x60];
    void* lockTarget;   // 0x60
};

struct WorldLock
{
    void* target;
    int mode;

    explicit WorldLock(bhkWorld* world) throw()
    {
        mode = 1;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (world)
            {
                target = world->lockTarget;
                if (target)
                    hknpBSWorld_markForWrite(target);
            }
            else
                target = 0;
        }
        else
        {
            mode = 2;
            target = 0;
        }
    }

    ~WorldLock() throw()
    {
        if (target)
        {
            if (mode == 0)
                hknpBSWorld_unmarkForRead(target);
            else
                hknpBSWorld_unmarkForWrite(target);
        }
    }
};

class bhkNPCollisionObject
{
public:
    void AddToWorld(bhkWorld* apWorld) throw();
};

struct CharProxy
{
    char pad00[0x38];
    void* pCharacter;           // 0x38
    char pad40[0x138 - 0x40];
    bool bAdded;                // 0x138
};

class bhkCharacterControllerSub : public bhkNPCollisionObject
{
public:
    void bhkCharProxyController_AddToWorld(bhkWorld& arWorld);

    char pad00[0x470];
    CharProxy* pProxy;    // 0x470
};

void bhkCharacterControllerSub::bhkCharProxyController_AddToWorld(bhkWorld& arWorld)
{
    bhkNPCollisionObject::AddToWorld(&arWorld);
    WorldLock lock(&arWorld);
    bhkCharProxyController_SyncProxy(reinterpret_cast<char*>(this) - 0x10);
    CharProxy* proxy = pProxy;
    if (proxy->pCharacter && !proxy->bAdded)
        proxy->bAdded = true;
}
}   // namespace ns_bhkCharProxyController_AddToWorld

// @f4 0x141dc2df0
namespace ns_bhkCharProxyController_RemoveFromWorld {
// The per-thread save/load guard flag.  src: reasoned name
extern "C" __declspec(thread) uint8_t bhkAutoWorldMark_UseEmptyMarks;

// The object behind the controller.  src: reasoned name
struct ControllerTarget {
    char pad00[0x60];
    void* wrapper;   // +0x60
};

// The controller itself.  src: RTTI (bhkCharProxyController)
struct CharProxyController {
    char pad00[0x470];
    void* owner;     // +0x470
};

// The state block reached through the owner.  src: reasoned name
struct OwnerState {
    char pad00[0x38];
    void* object;     // +0x38
    char pad40[0xf8];
    uint8_t flag138;  // +0x138
};

typedef void* (*SlotFn)(void* self);

void hknpBSWorld_markForWrite(void* wrapper);
void hknpBSWorld_unmarkForWrite(void* wrapper);
void hknpBSWorld_unmarkForRead(void* wrapper);
void bhkNPCollisionObject_RemoveFromWorld(void* self);

// Runs the proxy controller's per-frame update.  src: reasoned name
void bhkCharProxyController_RemoveFromWorld(CharProxyController* self)
{
    void** vtable = *(void***)self;
    void* target = ((SlotFn)vtable[0x40])(self);

    int mode = 1;
    void* wrapper;

    if (bhkAutoWorldMark_UseEmptyMarks == 0) {
        if (target != NULL) {
            wrapper = ((ControllerTarget*)target)->wrapper;
            if (wrapper != NULL)
                hknpBSWorld_markForWrite(wrapper);
        } else {
            wrapper = NULL;
        }
    } else {
        mode = 2;
        wrapper = NULL;
    }

    bhkNPCollisionObject_RemoveFromWorld(self);

    OwnerState* state = (OwnerState*)self->owner;
    if (state->object != NULL && state->flag138 != 0)
        state->flag138 = 0;

    if (wrapper != NULL) {
        if (mode == 0)
            hknpBSWorld_unmarkForRead(wrapper);
        else
            hknpBSWorld_unmarkForWrite(wrapper);
    }
}
}   // namespace ns_bhkCharProxyController_RemoveFromWorld

// @f4 0x141dc8070
namespace ns_BSTEventSource_bhkNonSupportContactEvent_Notify {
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

    void BSTEventSource_bhkNonSupportContactEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_bhkNonSupportContactEvent_Notify(const UnknownEvent* event)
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
}   // namespace ns_BSTEventSource_bhkNonSupportContactEvent_Notify

// @f4 0x141dc8480
namespace ns_BSTEventSource_bhkNonSupportContactEvent_RegisterSink {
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

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_bhkNonSupportContactEvent_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_bhkNonSupportContactEvent_RegisterSink

// @f4 0x141dc8640
namespace ns_BSTArray_RemoveFast_bhkCharProxyController {
void BSTArray_RemoveFast_bhkCharProxyController(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_RemoveFast_bhkCharProxyController

// @f4 0x141dc86a0
namespace ns_BSTArray_RemoveFast_bhkCharProxyController_2 {
class SmallArray
{
public:
    void BSTArray_RemoveFast_bhkCharProxyController_2(uint32_t index, uint32_t removeCount);

    uint32_t flags;             // 0x00
    uint32_t pad04;
    union
    {
        void* heapData;         // 0x08
        char inlineData[0xa0];
    };
    BSTArrayBase base;          // 0xa8
};

void SmallArray::BSTArray_RemoveFast_bhkCharProxyController_2(uint32_t index, uint32_t removeCount)
{
    uint32_t count = removeCount;
    uint32_t tail = base.size - index - removeCount;
    if (tail < count) count = tail;
    uint32_t newEnd = base.size - count;
    void* data = (flags & 0x80000000) ? (void*)inlineData : heapData;
    base.MoveItems(data, index, newEnd, count, 8);
    base.size -= removeCount;
}
}   // namespace ns_BSTArray_RemoveFast_bhkCharProxyController_2

// @f4 0x141dc8710
namespace ns_BSTArray_hknpBody_BSScrapArrayAllocator_SetAllocSize {
struct HknpBody;  // hknpBody
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<hknpBody*, BSScrapArrayAllocator>
struct HknpBodyPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void HknpBodyPtrArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, sizeof(HknpBody*));
}
}   // namespace ns_BSTArray_hknpBody_BSScrapArrayAllocator_SetAllocSize

// @f4 0x141dc8770
namespace ns_bhkCharacterProxy_SetPosition {
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks[];

struct Node {
    char pad0[24];
    int state;                  // +0x18
    char pad1c[28];
    void* lock;                 // +0x38
    char pad40[48];
    __m128 position;            // +0x70
    char pad80[48];
    __m128 velocity;            // +0xb0
};
struct Holder { char pad[16]; Node* node; };   // +0x10

__int64 hknpCharacterProxy_getInternals(Node*);
void hknpCharacterProxyInternals_updatePhantom(__int64);
void hknpBSWorld_markForWrite(void*);
void hknpBSWorld_unmarkForWrite(void*);
void hknpBSWorld_unmarkForRead(void*);

void bhkCharacterProxy_SetPosition(Holder* self, const __m128* pos)
{
    Node* n = self->node;
    if (n) {
        void* lock = n->lock;
        unsigned int mode = 1;
        if (bhkAutoWorldMark_UseEmptyMarks[0] == 0) {
            if (lock)
                hknpBSWorld_markForWrite(lock);
        } else {
            lock = 0;
            mode = 2;
        }
        n->position = *pos;
        if (n->lock)
            hknpCharacterProxyInternals_updatePhantom(hknpCharacterProxy_getInternals(n));
        self->node->velocity = _mm_setzero_ps();
        n->state = 0;
        if (lock) {
            if (mode == 0)
                hknpBSWorld_unmarkForRead(lock);
            else
                hknpBSWorld_unmarkForWrite(lock);
        }
    }
}
}   // namespace ns_bhkCharacterProxy_SetPosition

// @f4 0x141dc8860
namespace ns_BSTArray_NiPointer_bhkCharProxyController_BSScrapArrayAllocator_SetSize {
// src: PC_PDB_2019 0x141dc8860 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (members, QAllocSize, QBuffer, Allocate, Reallocate, Deallocate and their parameters); the scrap
// heap pointer at 0 is not used here; a private stand-in until include/ has it
class BSScrapArrayAllocator
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer() { return pBuffer; }
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize);
    bool Reallocate(unsigned int aMinNewSizeInItems, unsigned int aFrontCopyCount, unsigned int aShiftCount,
                    unsigned int aBackCopyCount, unsigned int aElemSize);
    void Deallocate();

protected:
    uint8_t unknown000[0x8];
    void* pBuffer;
    unsigned int uiAllocSize;
};

// src: PDB 1.10.155 (members, virtual slots 0 and 1, DecRefCount); the decremented count in a named local
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

protected:
    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (the first base's size, 0x10; its members are not used here)
class hknpCharacterProxyListener
{
public:
    virtual ~hknpCharacterProxyListener();

private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases: the controller's reference count sits in its second base, at 0x10)
class bhkCharacterController : public NiRefObject
{
};

class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController
{
};

// src: PDB 1.10.155 (member, the default constructor and the destructor)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: SetSize, Clear, ConstructDefaultItems,
// DestructItems and their parameters); Clear and ConstructDefaultItems with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

private:
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element and allocator. Size 0 empties the array; a
// larger size than the block holds grows the block first (a first allocation or a reallocation that keeps the items)
// and fails without changing the size when it cannot; new items are default-constructed, removed ones destroyed.
template <>
bool BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::SetSize(unsigned int aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        Clear(false);
    }
    else if (aiNewSize == size)
    {
        result = true;
    }
    else if (aiNewSize > QAllocSize())
    {
        if (QAllocSize() == 0)
            result = Allocate(aiNewSize, sizeof(NiPointer<bhkCharProxyController>));
        else
            result = Reallocate(aiNewSize, size, 0, 0, sizeof(NiPointer<bhkCharProxyController>));
        if (result)
            ConstructDefaultItems(size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        DestructItems(aiNewSize, size - aiNewSize);
    }
    else
    {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result)
        size = aiNewSize;
    return result;
}
}   // namespace ns_BSTArray_NiPointer_bhkCharProxyController_BSScrapArrayAllocator_SetSize

// @f4 0x141dc89a0
namespace ns_BSTEventSource_bhkNonSupportContactEvent_UnregisterSink {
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
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_bhkCharProxyController(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_bhkNonSupportContactEvent_UnregisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_bhkCharProxyController(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_bhkNonSupportContactEvent_UnregisterSink

// @f4 0x141dc8c60
namespace ns_hknpCharacterProxyListener_characterCallback {
// Empty stub: returns immediately without touching any state.
void hknpCharacterProxyListener_characterCallback() {
}
}   // namespace ns_hknpCharacterProxyListener_characterCallback

// @f4 0x141dc8c70
namespace ns_hknpCharacterProxyListener_characterInteractionCallback {
// Empty stub: returns immediately without touching any state.
void hknpCharacterProxyListener_characterInteractionCallback() {
}
}   // namespace ns_hknpCharacterProxyListener_characterInteractionCallback

// @f4 0x141dc8c80
namespace ns_hknpBSCharacterProxy_clearManifold {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};


void hknpBSCharacterProxy_clearManifold(Object* apArg1)
{
    apArg1->m18 = 0;
}
}   // namespace ns_hknpBSCharacterProxy_clearManifold

// @f4 0x141dc8c90
namespace ns_hknpBSCharacterProxy_clearOverlappingTriggers {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// src: Havok (hkMemoryRouter::s_memoryRouter, the TLS slot of the thread's router)
extern unsigned long hkMemoryRouter_s_memoryRouter;

// src: Havok (hkLifoAllocator)
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

protected:
    void slowBlockFree(void* p, int numBytes) throw();

public:
    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;   // 00
};

// src: Havok (hkDeallocateStack)
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes) throw();
};

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    __forceinline ~hkArray() { _clearAndDeallocate(Allocator::get()); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkLocalArray<T>)
template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    hkLocalArray() : m_initialCapacity(0)
    {
        this->m_data = 0;
        this->m_capacityAndFlags = hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;          // 10
    int m_initialCapacity;     // 18
};

class hknpCharacterProxyInternals;

// src: Havok (hknpCharacterProxy)
class hknpCharacterProxy
{
public:
    // src: Havok (hknpCharacterProxy::TriggerShape)
    struct TriggerShape
    {
        unsigned int m_bodyId;      // 00
        unsigned int m_shapeKey;    // 04
        unsigned int m_flags;       // 08
    };

protected:
    static hknpCharacterProxyInternals* getInternals(hknpCharacterProxy* proxy) throw();
};

// src: Havok (hknpCharacterProxyInternals)
class hknpCharacterProxyInternals
{
public:
    void updateOverlappingTriggers(const hkLocalArray<hknpCharacterProxy::TriggerShape>& triggers) throw();
};

// src: PC_PDB_2019 (hknpBSCharacterProxy)
class hknpBSCharacterProxy : public hknpCharacterProxy
{
public:
    void clearOverlappingTriggers();
};

// src: PC_PDB_2019 0x141dc8c90
void hknpBSCharacterProxy::clearOverlappingTriggers()
{
    hknpCharacterProxyInternals* internals = getInternals(this);
    hkLocalArray<TriggerShape> emptyTriggerA;
    internals->updateOverlappingTriggers(emptyTriggerA);
}
}   // namespace ns_hknpBSCharacterProxy_clearOverlappingTriggers

// @f4 0x141dc8d70
namespace ns_hknpCharacterProxyListener_contactAddedCallback {
// Empty stub: returns immediately without touching any state.
void hknpCharacterProxyListener_contactAddedCallback() {
}
}   // namespace ns_hknpCharacterProxyListener_contactAddedCallback

// @f4 0x141dc8d80
namespace ns_hknpCharacterProxyListener_contactRemovedCallback {
// Empty stub: returns immediately without touching any state.
void hknpCharacterProxyListener_contactRemovedCallback() {
}
}   // namespace ns_hknpCharacterProxyListener_contactRemovedCallback

// @f4 0x141dc8d90
namespace ns_hknpBSCharacterProxy_createConstraintsFromManifold {
void* hknpCharacterProxy_getInternals(void* self);
void hknpCharacterProxyInternals_createConstraintsFromManifold(void* obj, float value, void* arg);

void hknpBSCharacterProxy_createConstraintsFromManifold(void* self, float value, void* arg)
{
    void* obj = hknpCharacterProxy_getInternals(self);
    hknpCharacterProxyInternals_createConstraintsFromManifold(obj, value, arg);
}
}   // namespace ns_hknpBSCharacterProxy_createConstraintsFromManifold
