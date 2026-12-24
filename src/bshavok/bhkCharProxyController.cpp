// Functions of bshavok/bhkCharProxyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141dc61f0
namespace ns_bhkCharProxyController_RotateImpl {
void bhkCharacterController_SetTransform();

void bhkCharProxyController_RotateImpl(void)
{
    bhkCharacterController_SetTransform();
    return;
}
}   // namespace ns_bhkCharProxyController_RotateImpl

// @f4 0x141dc6200
namespace ns_bhkCharProxyController_SendEventOnNonSupportContactsImpl {
void BSTEventSource_bhkNonSupportContactEvent_RegisterSink(char* controller, void* argument);
void BSTEventSource_bhkNonSupportContactEvent_UnregisterSink(char* controller, void* argument);

// src: RTTI (slot 74 of bhkCharProxyController's vtable, a base at -0x88); the function's name is not known. Forwards
// to BSTEventSource_bhkNonSupportContactEvent_RegisterSink when the flag is set, otherwise to BSTEventSource_bhkNonSupportContactEvent_UnregisterSink, for the full controller.
void bhkCharProxyController_SendEventOnNonSupportContactsImpl(char* base, void* argument, bool flag)
{
    char* controller = base + 0x88;
    if (flag) {
        BSTEventSource_bhkNonSupportContactEvent_RegisterSink(controller, argument);
    } else {
        BSTEventSource_bhkNonSupportContactEvent_UnregisterSink(controller, argument);
    }
}
}   // namespace ns_bhkCharProxyController_SendEventOnNonSupportContactsImpl

// @f4 0x141dc6220
namespace ns_bhkCharProxyController_ClearPreviousStepCachedDataImpl {
class bhkCharProxyController;

extern const __m128 g_vectorfConstants_33_m128_f32_0;  // the default up vector

// src: RTTI (slot 54 of bhkCharProxyController's vtable); the function's name is not known. Resets the proxy (+0x470):
// clears its state (+0x18) and velocity (+0xB0), and restores the controller's up vector (+0x450).
void bhkCharProxyController_ClearPreviousStepCachedDataImpl(bhkCharProxyController* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(*reinterpret_cast<char**>(bytes + 0x470) + 0x18) = 0;
    *reinterpret_cast<__m128*>(*reinterpret_cast<char**>(bytes + 0x470) + 0xB0) = _mm_setzero_ps();
    *reinterpret_cast<__m128*>(bytes + 0x450) = g_vectorfConstants_33_m128_f32_0;
}
}   // namespace ns_bhkCharProxyController_ClearPreviousStepCachedDataImpl

// @f4 0x141dc6260
namespace ns_bhkCharProxyController_ApplyMoveImmediately {
void bhkCharProxyController_BeforeWholePhysicsUpdate(unsigned __int64, unsigned int);

void bhkCharProxyController_ApplyMoveImmediately(unsigned __int64 auiArg0)
{
	bhkCharProxyController_BeforeWholePhysicsUpdate(auiArg0 + 0xfffffffffffffff0, 0);
}
}   // namespace ns_bhkCharProxyController_ApplyMoveImmediately

// @f4 0x141dc6280
namespace ns_bhkCharProxyController_HasPhysicsStepSubscriptionsImpl {
class bhkCharProxyController;

// src: RTTI (slot 70 of bhkCharProxyController's vtable); the function's name is not known. Returns the flag byte at
// +0x138 of the controller's proxy (+0x470), or 0 without a proxy.
uint8_t bhkCharProxyController_HasPhysicsStepSubscriptionsImpl(bhkCharProxyController* object)
{
    const char* proxy = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(object) + 0x470);
    if (proxy) {
        return proxy[0x138];
    }
    return 0;
}
}   // namespace ns_bhkCharProxyController_HasPhysicsStepSubscriptionsImpl

// @f4 0x141dc62a0
namespace ns_bhkCharProxyController_AddPhysicsStepSubscriptionsImpl {
// src: PC_PDB_2019 0x141dc62a0

class bhkCharacterProxy
{
public:
    unsigned char m_pad_000[0x38];
    void* m_rigidBody;
    unsigned char m_pad_040[0x138 - 0x40];
    bool m_bSubscribed;
};

class bhkCharProxyController
{
public:
    unsigned char m_pad_000[0x468];
    bhkCharacterProxy* m_proxy;

private:
    virtual bool RemovePhysicsStepSubscriptionsImpl();
};

static bool StartSteps(bhkCharacterProxy* proxy)
{
    if (!proxy->m_bSubscribed)
    {
        proxy->m_bSubscribed = true;
        return true;
    }
    return false;
}

bool bhkCharProxyController::RemovePhysicsStepSubscriptionsImpl()
{
    if (!m_proxy->m_bSubscribed)
    {
        if (m_proxy->m_rigidBody)
            StartSteps(m_proxy);
        return true;
    }
    return false;
}
}   // namespace ns_bhkCharProxyController_AddPhysicsStepSubscriptionsImpl

// @f4 0x141dc62e0
namespace ns_bhkCharProxyController_RemovePhysicsStepSubscriptionsImpl {
// src: PC_PDB_2019 0x141dc62e0
// bhkCharProxyController::RemovePhysicsStepSubscriptionsImpl
//   own field 0x470 is the bhkCharacterProxy*; its 0x138 byte is the enabled
//   flag and its 0x38 pointer is the listener list.

class bhkCharacterProxy
{
public:
    uint8_t pad00[0x38];
    void* list;          // 0x38
    uint8_t pad40[0xf8];
    bool enabled;        // 0x138

    bool IsEnabled() const { return enabled; }
    void Disable() { if (enabled) enabled = false; }
};

class bhkCharProxyController
{
public:
    virtual bool RemovePhysicsStepSubscriptionsImpl();
    uint8_t pad08[0x468];
    bhkCharacterProxy* proxy;   // 0x470
};

bool bhkCharProxyController::RemovePhysicsStepSubscriptionsImpl()
{
    bhkCharacterProxy* p = proxy;
    bool ok = false;
    if (p->enabled) {
        ok = true;
        if (p->list != 0) {
            bool* flag = (bool*)((uint8_t*)p + 0x138);
            if (*flag)
                *flag = false;
        }
    }
    return ok;
}
}   // namespace ns_bhkCharProxyController_RemovePhysicsStepSubscriptionsImpl

// @f4 0x141dc6320
namespace ns_bhkCharProxyController_ClearCollectorDataImpl {
struct Object;

struct Object
{
    uint8_t pad0[0x460];
    unsigned char m460; // +0x460
};

void bhkCharacterProxy_ClearCollectorCollisionData(void*);

void bhkCharProxyController_ClearCollectorDataImpl(Object* apArg1)
{
    bhkCharacterProxy_ClearCollectorCollisionData(&apArg1->m460);
}
}   // namespace ns_bhkCharProxyController_ClearCollectorDataImpl

// @f4 0x141dc6380
namespace ns_AllocateSufficient_hknpBody_BSScrapArrayAllocator {
struct HknpBody;  // hknpBody
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<hknpBody*, BSScrapArrayAllocator>
struct HknpBodyPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {

};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(HknpBodyPtrArrayScrap& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        BSTArrayBase_SetAllocSize(array, allocator, array.capacity, needed, sizeof(HknpBody*));
    }
}
}   // namespace ns_AllocateSufficient_hknpBody_BSScrapArrayAllocator

// @f4 0x141dc6430
namespace ns_BSTArray_ConstructItems_u_int_u_int_bhkCharProxyManager_AddDynamicBodyContactCmd {
// src: PC_PDB_2019 0x141dc6430
// BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<bhkCharProxyManager::AddDynamicBodyContactCmd const&>
// (BSHavok/bhkCharProxyController.cpp)

struct hkContactPoint {
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

struct hknpBodyId {
    unsigned int m_serialAndIndex;
};

class bhkCharRigidBodyController;

struct hknpCharacterRigidBody {
    enum ContactType { CONTACT_TYPE_NONE };

    struct ContactPointInfo {
        hkContactPoint m_contactPoint;
        hknpBodyId m_otherBodyId;
        float m_stickyFactor;
        unsigned int m_characterShapeKey;
        unsigned int m_otherBodyShapeKey;
        hkEnum<ContactType, unsigned char> m_contactType;
        hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;
    };
};

class bhkCharProxyManager {
public:
    struct AddDynamicBodyContactCmd {
        hknpCharacterRigidBody::ContactPointInfo ContactPoint;
        bhkCharRigidBodyController* pOtherController;
    };
};

template <int N>
struct BSTAlignedHeapArrayAllocator {
    class Allocator;
};

template <int N>
class BSTAlignedHeapArrayAllocator<N>::Allocator {
public:
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<const bhkCharProxyManager::AddDynamicBodyContactCmd&>(unsigned int, unsigned int, const bhkCharProxyManager::AddDynamicBodyContactCmd&);
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_bhkCharProxyManager_AddDynamicBodyContactCmd

// @f4 0x141dc6630
namespace ns_BSTArray_ConstructItems_bhkCharProxyController {
void bhkCharProxyManager_DeferredHkObjectInteractionsCmd_ctor(void* element, void* context);

struct Element
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct ElementArray
{
    Element* data;
};

void BSTArray_ConstructItems_bhkCharProxyController(ElementArray* array, uint32_t start, uint32_t count, void* context)
{
    Element* element = &array->data[start];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (element != 0)
            bhkCharProxyManager_DeferredHkObjectInteractionsCmd_ctor(element, context);
        ++element;
    }
}
}   // namespace ns_BSTArray_ConstructItems_bhkCharProxyController

// @f4 0x141dc6720
namespace ns_Find_bhkCharProxyController {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_bhkCharProxyController(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_bhkCharProxyController

// @f4 0x141dc6770
namespace ns_Find_bhkCharProxyController_2 {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBhkNonSupportContactEventPtrArray& array, BSTEventSinkBhkNonSupportContactEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBhkNonSupportContactEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_bhkCharProxyController_2

// @f4 0x141dc67c0
namespace ns_Find_bhkCharProxyController_3 {
struct SearchValue
{
    void* value;
};

struct SearchArray
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    void* data;
    uint8_t unknown010[0x98];
    uint32_t count;
};

int Find_bhkCharProxyController_2(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        uint64_t index = startIndex;
        if (result != -1)
            break;
        void** entries;
        if (object->unknown000 & 0x80000000)
            entries = (void**)&object->data;
        else
            entries = (void**)object->data;
        if (entries[index] == target->value)
            result = startIndex;
    }
    return result;
}
}   // namespace ns_Find_bhkCharProxyController_3

// @f4 0x141dc6820
namespace ns_IsInArray_bhkCharProxyController {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<bhkNonSupportContactEvent>*, BSTEventSink<bhkNonSupportContactEvent>*>: tells whether two items are the same.
struct BSTEventSinkBhkNonSupportContactEventEqualFunctor {
    bool operator()(const BSTEventSinkBhkNonSupportContactEvent* a, const BSTEventSinkBhkNonSupportContactEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBhkNonSupportContactEventPtrArray& array, BSTEventSinkBhkNonSupportContactEvent*& key, BSTEventSinkBhkNonSupportContactEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBhkNonSupportContactEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_bhkCharProxyController

// @f4 0x141dc6880
namespace ns_IsInArray_bhkCharProxyController_2 {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBhkNonSupportContactEventPtrArray& array, BSTEventSinkBhkNonSupportContactEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBhkNonSupportContactEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_bhkCharProxyController_2

// @f4 0x141dc68e0
namespace ns_RemoveFirstEqualFast_bhkCharProxyController {
// An array of up to twenty pointers held inline, growing to a heap block as needed: the capacity sits in
// the first word with its top bit set while the entries are inline.
struct PointerArray
{
    uint32_t capacityAndStorage;  // 0x00
    union
    {
        void* inlineEntries[20];  // 0x08
        void** heapEntries;       // 0x08
    };
    BSTArrayBase base;            // 0xa8
};

__forceinline void** Entries(PointerArray* array)
{
    return array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
}

// Removes the first entry equal to the pointer, keeping the order of the rest.
bool RemoveFirstEqualFast_bhkCharProxyController(PointerArray* array, void** entry)
{
    uint32_t count = array->base.size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i)
    {
        if (Entries(array)[i] == *entry)
            index = i;
    }

    if (index != ~0u)
    {
        uint32_t moved = 1;
        uint32_t tail = array->base.size - index - 1;
        if (tail < moved)
            moved = tail;
        uint32_t source = array->base.size - moved;
        array->base.MoveItems(Entries(array), index, source, moved, sizeof(void*));
        --array->base.size;
    }
    return index != ~0u;
}
}   // namespace ns_RemoveFirstEqualFast_bhkCharProxyController

// @f4 0x141dc69c0
namespace ns_BSTArray_bhkCharProxyController_BSTSmallArrayHeapAllocator_160_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1[21];
};

TargetObject* BSTArray_bhkCharProxyController_BSTSmallArrayHeapAllocator_160_ctor(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0xA8);
    return self;
}
}   // namespace ns_BSTArray_bhkCharProxyController_BSTSmallArrayHeapAllocator_160_ctor

// @f4 0x141dc6aa0
namespace ns_BSTSmallArray_bhkCharProxyController_20_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1[21];
};

TargetObject* BSTSmallArray_bhkCharProxyController_20_ctor(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0xA8);
    return self;
}
}   // namespace ns_BSTSmallArray_bhkCharProxyController_20_ctor

// @f4 0x141dc6c30
namespace ns_bhkCharacterProxy_ctor {
extern uint8_t bhkCharacterProxy_vftable[];
extern uint32_t bhkCharacterProxy_iCount;
void NiObject_ctor();
void bhkCharacterPointCollector_ctor(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t * bhkCharacterProxy_ctor(uint64_t *argument1)

{
  NiObject_ctor();
  *argument1 = (uint64_t)bhkCharacterProxy_vftable;
  argument1[2] = 0;
  bhkCharacterPointCollector_ctor((uint64_t)(argument1 + 4),(uint64_t)(0x7fffffff),(uint64_t)(0),(uint64_t)(0));
  bhkCharacterProxy_iCount = bhkCharacterProxy_iCount + 1;
  return argument1;
}
}   // namespace ns_bhkCharacterProxy_ctor

// @f4 0x141dc6ce0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCharacterProxyCinfo_ctor_void {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141dc6ce0 (symbol map: hknpCharacterProxyCinfo::hknpCharacterProxyCinfo(), vtable
//      ??_7hknpCharacterProxyCinfo@@6B@; field names follow the Havok 2014 character proxy cinfo)

class hknpShape;
class hknpWorld;

// src: RTTI
struct hknpCharacterProxyCinfo : public hkReferencedObject
{
    hknpCharacterProxyCinfo();

    hkVector4 m_position;                       // 10
    hkQuaternion m_orientation;                 // 20
    hkVector4 m_velocity;                       // 30
    hkReal m_dynamicFriction;                   // 40
    hkReal m_staticFriction;                    // 44
    hkReal m_keepContactTolerance;              // 48
    hkVector4 m_up;                             // 50
    const hknpShape* m_shape;                   // 60
    hknpWorld* m_world;                         // 68
    hkUlong m_userData;                         // 70
    hkUint32 m_collisionFilterInfo;             // 78
    hkReal m_keepDistance;                      // 7c
    hkReal m_contactAngleSensitivity;           // 80
    hkUint32 m_userPlanes;                      // 84
    hkReal m_maxCharacterSpeedForSolver;        // 88
    hkReal m_characterStrength;                 // 8c
    hkReal m_characterMass;                     // 90
    hkReal m_maxSlope;                          // 94
    hkReal m_penetrationRecoverySpeed;          // 98
    int m_maxCastIterations;                    // 9c
    hkBool m_refreshManifoldInCheckSupport;     // a0
    hkBool m_presenceInWorld;                   // a1
};

hknpCharacterProxyCinfo::hknpCharacterProxyCinfo()
{
    m_position.setZero();
    m_orientation.setIdentity();
    m_velocity.setZero();
    m_dynamicFriction = 1.0f;
    m_staticFriction = 0.0f;
    m_keepContactTolerance = 0.1f;
    m_up.set(0.0f, 1.0f, 0.0f, 0.0f);
    m_shape = 0;
    m_world = 0;
    m_userData = 0;
    m_collisionFilterInfo = 0;
    m_keepDistance = 0.05f;
    m_contactAngleSensitivity = 10.0f;
    m_userPlanes = 4;
    m_maxCharacterSpeedForSolver = 10.0f;
    m_characterStrength = 3.40282e+38f;   // HK_REAL_MAX
    m_characterMass = 0.0f;
    m_maxSlope = 3.14159265358979f * 0.5f;   // HK_REAL_PI * 0.5f
    m_penetrationRecoverySpeed = 1.0f;
    m_maxCastIterations = 10;
    m_refreshManifoldInCheckSupport = false;
    m_presenceInWorld = false;
}
}   // namespace ns_hknpCharacterProxyCinfo_ctor_void
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141dc6d90
namespace ns_hknpCharacterProxyListener_ctor {
struct Object
{
	void** pVtable;
	unsigned int u8;
};
extern void* hknpCharacterProxyListener_vftable[];

Object* hknpCharacterProxyListener_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = hknpCharacterProxyListener_vftable;
	return apThis;
}
}   // namespace ns_hknpCharacterProxyListener_ctor

// @f4 0x141dc6db0
namespace ns_BSTArray_bhkCharProxyController_BSTSmallArrayHeapAllocator_160_dtor {
// BSTArray_bhkCharProxyController_BSTSmallArrayHeapAllocator_160_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_bhkCharProxyController_BSTSmallArrayHeapAllocator_160_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // A8
};

void SmallArray::BSTArray_bhkCharProxyController_BSTSmallArrayHeapAllocator_160_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_bhkCharProxyController_BSTSmallArrayHeapAllocator_160_dtor

// @f4 0x141dc6e90
namespace ns_BSTSmallArray_bhkCharProxyController_20_dtor {
// BSTSmallArray_bhkCharProxyController_20_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_bhkCharProxyController_20_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // A8
};

void SmallArray::BSTSmallArray_bhkCharProxyController_20_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_bhkCharProxyController_20_dtor

// @f4 0x141dc6ee0
namespace ns_bhkCharProxyController_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkCharProxyController_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_bhkCharProxyController_operator_delete

// @f4 0x141dc6f20
namespace ns_hknpCharacterProxyListener_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpCharacterProxyListener_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpCharacterProxyListener_operator_delete

// @f4 0x141dc6f70
namespace ns_NiPointer_bhkCharProxyController_operator_assign {
struct Counter {
    virtual void Unused0();
    virtual void Destroy();
    volatile long refCount;
};

struct Counted {
    char unused0[0x10];
    Counter counter;
};

// Assigns a reference-counted object to the holder: a reference is taken on the new one (+0x18) and the old one's
// counter (+0x10) is released, destroying it at zero. Returns the holder.
Counted** NiPointer_bhkCharProxyController_operator_assign(Counted** holder, Counted* object)
{
    Counted* old = *holder;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->counter.refCount);
        }
        *holder = object;
        if (old) {
            Counter* counter = &old->counter;
            if (_InterlockedDecrement(&counter->refCount) == 0) {
                counter->Destroy();
            }
        }
    }
    return holder;
}
}   // namespace ns_NiPointer_bhkCharProxyController_operator_assign

// @f4 0x141dc9000
namespace ns_hknpCharacterProxyListener_objectInteractionCallback {
// Empty stub: returns immediately without touching any state.
void hknpCharacterProxyListener_objectInteractionCallback() {
}
}   // namespace ns_hknpCharacterProxyListener_objectInteractionCallback

// @f4 0x141dc9010
namespace ns_hknpCharacterProxyListener_processConstraintsCallback {
// Empty stub: returns immediately without touching any state.
void hknpCharacterProxyListener_processConstraintsCallback() {
}
}   // namespace ns_hknpCharacterProxyListener_processConstraintsCallback

// @f4 0x141dc9020
namespace ns_hknpBSCharacterProxy_removeWorldSubscriptions {
void hknpBSCharacterProxy_removeWorldSubscriptions(int64_t argument1)
{
  if ((*(int64_t *)(argument1 + 0x38) != 0) && (*(char *)(argument1 + 0x138) != '\0')) {
    *(uint8_t *)(argument1 + 0x138) = 0;
  }
  return;
}
}   // namespace ns_hknpBSCharacterProxy_removeWorldSubscriptions

// @f4 0x141dc9040
namespace ns_hknpBSCharacterProxy_resetLastDisplacement {
struct Object
{
    uint8_t unk00[0xb0];
    __m128 field_b0;
};

void hknpBSCharacterProxy_resetLastDisplacement(Object* obj)
{
    obj->field_b0 = _mm_setzero_ps();
}
}   // namespace ns_hknpBSCharacterProxy_resetLastDisplacement

// @f4 0x141dc9050
namespace ns_hknpBSCharacterProxy_setBodyId {
// src: PC_PDB_2019 0x141dc9050
struct hknpBSCharacterProxy_setBodyId
{
    uint8_t pad0[0x30];   // 0x00
    int value;                // 0x30
    void set(int v);
};

void hknpBSCharacterProxy_setBodyId::set(int v)
{
    value = v;
}
}   // namespace ns_hknpBSCharacterProxy_setBodyId

// @f4 0x141dc9060
namespace ns_hknpBSCharacterProxy_setCollisionFilterInfo {
// src: PC_PDB_2019 0x141dc9060  void hknpBSCharacterProxy::setCollisionFilterInfo(CFilter aiFilter)
struct hknpBSCharacterProxy_setCollisionFilterInfo
{
    uint8_t pad0[0x34];   // 0x00
    int value;                // 0x34
    void set(int v);
};

void hknpBSCharacterProxy_setCollisionFilterInfo::set(int v)
{
    value = v;
}
}   // namespace ns_hknpBSCharacterProxy_setCollisionFilterInfo

// @f4 0x141dc9070
namespace ns_hkContactPoint_setFlipped {
struct Quat
{
    __m128 xyz;
    __m128 w;
};

void hkContactPoint_setFlipped(Quat* out, const Quat* in)
{
    __m128 w = in->w;
    __m128 ww = _mm_shuffle_ps(w, w, 0xff);
    ww = _mm_mul_ps(ww, w);
    __m128i sign = _mm_setzero_si128();
    sign = _mm_insert_epi16(sign, 0x8000, 1);
    __m128 xyz = _mm_add_ps(ww, in->xyz);
    out->xyz = xyz;
    sign = _mm_shuffle_epi32(sign, 0x40);
    out->w = _mm_xor_ps(_mm_castsi128_ps(sign), in->w);
}
}   // namespace ns_hkContactPoint_setFlipped

// @f4 0x141dc90a0
namespace ns_hknpBSCharacterProxy_setMaxCastIterations {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0;
    int unkd4;
    int unkd8;
    int unkdc;
    int unke0;
    int unke4;
    int unke8;
    int unkec;
    int unkf0;
    int unkf4;
    int unkf8;
    int unkfc;
    int unk100;
    int unk104;
    int unk108;
    int unk10c;
    int unk110;
    int unk114;
    int unk118;
    int unk11c;
    int unk120;
    int unk124;
    int unk128;
};
void hknpBSCharacterProxy_setMaxCastIterations(Record* record, int value)
{
    record->unk128 = value;
}
}   // namespace ns_hknpBSCharacterProxy_setMaxCastIterations

// @f4 0x141dc90b0
namespace ns_hknpBSCharacterProxy_setTransform {
struct hkVector4f
{
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};

struct hkRotationf
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf
{
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpCharacterProxyInternals
{
public:
    void updatePhantom();
};

class hknpCharacterProxy
{
public:
    char pad00[0x38];
    void* m_world;
    hkTransformf m_transform;
protected:
    static hknpCharacterProxyInternals* getInternals(hknpCharacterProxy* proxy);
};

class hknpBSCharacterProxy : public hknpCharacterProxy
{
public:
    void setTransform(const hkTransformf& transform);
};

// src: PC_PDB_2019 0x141dc90b0
void hknpBSCharacterProxy::setTransform(const hkTransformf& transform)
{
    m_transform = transform;
    if (m_world)
        getInternals(this)->updatePhantom();
}
}   // namespace ns_hknpBSCharacterProxy_setTransform

// @f4 0x141dc9100
namespace ns_hknpBSCharacterProxy_setWorld {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
    uint8_t pad40[0xf8];
    unsigned char m138; // +0x138
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hknpBSCharacterProxy_setWorld(Object* apArg1, void* apArg2)
{
    if ((void*)apArg1->m38 != (void*)apArg2)
    {
        if (apArg1->m38 != 0)
        {
            void* value2 = apArg1->m38;
            if (apArg1->m138 != 0)
            {
                void* value = apArg1->m38;
                apArg1->m138 = 0;
                value2 = value;
            }
            HkRemoveReference(value2);
        }
        apArg1->m38 = apArg2;
        if (apArg2 != 0)
        {
            HkAddReference(apArg2);
        }
    }
}
}   // namespace ns_hknpBSCharacterProxy_setWorld

// @f4 0x141dc91a0
namespace ns_hknpCharacterProxyListener_shapeChangedCallback {
// Empty stub: returns immediately without touching any state.
void hknpCharacterProxyListener_shapeChangedCallback() {
}
}   // namespace ns_hknpCharacterProxyListener_shapeChangedCallback

// @f4 0x141dc91b0
namespace ns_hknpBSCharacterProxy_syncBody {
struct hkAabb16
{
    unsigned __int64 m_min;
    unsigned __int64 m_max;
};

// The handle of a rigid body of the physics world.
class hknpBodyId
{
public:
    operator int() const { return m_storage; }

    int m_storage;
};

// The handle of a motion of the physics world.
class hknpMotionId
{
public:
    int m_storage;
};

// The handle of a material of the physics world.
class hknpMaterialId
{
public:
    short m_storage;
};

// The handle of a body quality.
class hknpBodyQualityId
{
public:
    char m_storage;
};

// A rigid body of the physics world.
class hknpBody
{
public:
    enum SpuFlagsEnum
    {
    };

    hkTransformf m_transform;           // 0x00
    unsigned int m_flags;               // 0x40 (hknpCollisionFlags)
    unsigned int m_collisionFilterInfo; // 0x44
    const void* m_shape;                // 0x48 (const hknpShape*)
    hkAabb16 m_aabb;                    // 0x50
    hknpBodyId m_id;                    // 0x60
    hknpBodyId m_nextAttachedBodyId;    // 0x64
    hknpMotionId m_motionId;            // 0x68
    unsigned int m_broadPhaseId;        // 0x6C
    hknpMaterialId m_materialId;        // 0x70
    hknpBodyQualityId m_qualityId;      // 0x72
    unsigned char m_timAngle;           // 0x73
    unsigned short m_maxTimDistance;    // 0x74
    unsigned short m_maxContactDistance;// 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;                // 0x7C
    hkFlags<SpuFlagsEnum, unsigned char> m_spuFlags;           // 0x7E
    unsigned char m_shapeSizeDiv16;     // 0x7F
    hkPackedUnitVector<4> m_motionToBodyRotation;              // 0x80
    unsigned __int64 m_userData;        // 0x88
};

// Guards the world's data against concurrent access.
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();           // src: PC_PDB_2019 0x1414b2500
    void releaseReadAccess();           // src: PC_PDB_2019 0x1414b2640

    unsigned __int64 unk00;             // 0x00
};

// Holds the read access of a thread safety check for a scope.
class hknpReadLock
{
public:
    hknpReadLock(hknpThreadSafetyCheck* a_pCheck) : m_pCheck(a_pCheck) { m_pCheck->acquireReadAccess(); }
    ~hknpReadLock() { m_pCheck->releaseReadAccess(); }

    hknpThreadSafetyCheck* m_pCheck;    // 0x00
};

// The physics world.
class hknpWorld
{
public:
    void* unk000;                       // 0x000
    void* unk008;                       // 0x008
    void* unk010;                       // 0x010
    void* unk018;                       // 0x018
    hknpBody* m_bodies;                 // 0x020
    void* unk028;                       // 0x028
    void* unk030;                       // 0x030
    void* unk038;                       // 0x038
    void* unk040;                       // 0x040
    void* unk048;                       // 0x048
    void* unk050;                       // 0x050
    void* unk058;                       // 0x058
    void* unk060;                       // 0x060
    void* unk068;                       // 0x068
    void* unk070;                       // 0x070
    void* unk078;                       // 0x078
    void* unk080;                       // 0x080
    void* unk088;                       // 0x088
    void* unk090;                       // 0x090
    void* unk098;                       // 0x098
    void* unk0A0;                       // 0x0A0
    void* unk0A8;                       // 0x0A8
    void* unk0B0;                       // 0x0B0
    void* unk0B8;                       // 0x0B8
    void* unk0C0;                       // 0x0C0
    void* unk0C8;                       // 0x0C8
    void* unk0D0;                       // 0x0D0
    void* unk0D8;                       // 0x0D8
    void* unk0E0;                       // 0x0E0
    void* unk0E8;                       // 0x0E8
    void* unk0F0;                       // 0x0F0
    void* unk0F8;                       // 0x0F8
    void* unk100;                       // 0x100
    void* unk108;                       // 0x108
    void* unk110;                       // 0x110
    void* unk118;                       // 0x118
    void* unk120;                       // 0x120
    void* unk128;                       // 0x128
    void* unk130;                       // 0x130
    void* unk138;                       // 0x138
    void* unk140;                       // 0x140
    void* unk148;                       // 0x148
    void* unk150;                       // 0x150
    void* unk158;                       // 0x158
    void* unk160;                       // 0x160
    void* unk168;                       // 0x168
    void* unk170;                       // 0x170
    void* unk178;                       // 0x178
    void* unk180;                       // 0x180
    void* unk188;                       // 0x188
    void* unk190;                       // 0x190
    void* unk198;                       // 0x198
    void* unk1A0;                       // 0x1A0
    void* unk1A8;                       // 0x1A8
    void* unk1B0;                       // 0x1B0
    void* unk1B8;                       // 0x1B8
    void* unk1C0;                       // 0x1C0
    void* unk1C8;                       // 0x1C8
    void* unk1D0;                       // 0x1D0
    void* unk1D8;                       // 0x1D8
    void* unk1E0;                       // 0x1E0
    void* unk1E8;                       // 0x1E8
    void* unk1F0;                       // 0x1F0
    void* unk1F8;                       // 0x1F8
    void* unk200;                       // 0x200
    void* unk208;                       // 0x208
    void* unk210;                       // 0x210
    void* unk218;                       // 0x218
    void* unk220;                       // 0x220
    void* unk228;                       // 0x228
    void* unk230;                       // 0x230
    void* unk238;                       // 0x238
    void* unk240;                       // 0x240
    void* unk248;                       // 0x248
    void* unk250;                       // 0x250
    void* unk258;                       // 0x258
    void* unk260;                       // 0x260
    void* unk268;                       // 0x268
    void* unk270;                       // 0x270
    void* unk278;                       // 0x278
    void* unk280;                       // 0x280
    void* unk288;                       // 0x288
    void* unk290;                       // 0x290
    void* unk298;                       // 0x298
    void* unk2A0;                       // 0x2A0
    void* unk2A8;                       // 0x2A8
    void* unk2B0;                       // 0x2B0
    void* unk2B8;                       // 0x2B8
    void* unk2C0;                       // 0x2C0
    void* unk2C8;                       // 0x2C8
    void* unk2D0;                       // 0x2D0
    void* unk2D8;                       // 0x2D8
    void* unk2E0;                       // 0x2E0
    void* unk2E8;                       // 0x2E8
    void* unk2F0;                       // 0x2F0
    void* unk2F8;                       // 0x2F8
    void* unk300;                       // 0x300
    void* unk308;                       // 0x308
    void* unk310;                       // 0x310
    void* unk318;                       // 0x318
    void* unk320;                       // 0x320
    void* unk328;                       // 0x328
    void* unk330;                       // 0x330
    void* unk338;                       // 0x338
    void* unk340;                       // 0x340
    void* unk348;                       // 0x348
    void* unk350;                       // 0x350
    void* unk358;                       // 0x358
    void* unk360;                       // 0x360
    void* unk368;                       // 0x368
    void* unk370;                       // 0x370
    void* unk378;                       // 0x378
    void* unk380;                       // 0x380
    void* unk388;                       // 0x388
    void* unk390;                       // 0x390
    void* unk398;                       // 0x398
    void* unk3A0;                       // 0x3A0
    void* unk3A8;                       // 0x3A8
    void* unk3B0;                       // 0x3B0
    void* unk3B8;                       // 0x3B8
    void* unk3C0;                       // 0x3C0
    void* unk3C8;                       // 0x3C8
    void* unk3D0;                       // 0x3D0
    void* unk3D8;                       // 0x3D8
    void* unk3E0;                       // 0x3E0
    void* unk3E8;                       // 0x3E8
    void* unk3F0;                       // 0x3F0
    void* unk3F8;                       // 0x3F8
    void* unk400;                       // 0x400
    void* unk408;                       // 0x408
    void* unk410;                       // 0x410
    void* unk418;                       // 0x418
    void* unk420;                       // 0x420
    void* unk428;                       // 0x428
    void* unk430;                       // 0x430
    void* unk438;                       // 0x438
    void* unk440;                       // 0x440
    void* unk448;                       // 0x448
    void* unk450;                       // 0x450
    void* unk458;                       // 0x458
    void* unk460;                       // 0x460
    void* unk468;                       // 0x468
    void* unk470;                       // 0x470
    void* unk478;                       // 0x478
    void* unk480;                       // 0x480
    void* unk488;                       // 0x488
    void* unk490;                       // 0x490
    void* unk498;                       // 0x498
    void* unk4A0;                       // 0x4A0
    void* unk4A8;                       // 0x4A8
    void* unk4B0;                       // 0x4B0
    void* unk4B8;                       // 0x4B8
    void* unk4C0;                       // 0x4C0
    void* unk4C8;                       // 0x4C8
    void* unk4D0;                       // 0x4D0
    void* unk4D8;                       // 0x4D8
    void* unk4E0;                       // 0x4E0
    void* unk4E8;                       // 0x4E8
    void* unk4F0;                       // 0x4F0
    void* unk4F8;                       // 0x4F8
    void* unk500;                       // 0x500
    void* unk508;                       // 0x508
    void* unk510;                       // 0x510
    void* unk518;                       // 0x518
    void* unk520;                       // 0x520
    void* unk528;                       // 0x528
    void* unk530;                       // 0x530
    void* unk538;                       // 0x538
    void* unk540;                       // 0x540
    void* unk548;                       // 0x548
    void* unk550;                       // 0x550
    void* unk558;                       // 0x558
    void* unk560;                       // 0x560
    void* unk568;                       // 0x568
    void* unk570;                       // 0x570
    void* unk578;                       // 0x578
    void* unk580;                       // 0x580
    void* unk588;                       // 0x588
    void* unk590;                       // 0x590
    void* unk598;                       // 0x598
    void* unk5A0;                       // 0x5A0
    void* unk5A8;                       // 0x5A8
    void* unk5B0;                       // 0x5B0
    void* unk5B8;                       // 0x5B8
    void* unk5C0;                       // 0x5C0
    void* unk5C8;                       // 0x5C8
    void* unk5D0;                       // 0x5D0
    void* unk5D8;                       // 0x5D8
    void* unk5E0;                       // 0x5E0
    void* unk5E8;                       // 0x5E8
    void* unk5F0;                       // 0x5F0
    void* unk5F8;                       // 0x5F8
    void* unk600;                       // 0x600
    void* unk608;                       // 0x608
    void* unk610;                       // 0x610
    void* unk618;                       // 0x618
    void* unk620;                       // 0x620
    void* unk628;                       // 0x628
    void* unk630;                       // 0x630
    void* unk638;                       // 0x638
    void* unk640;                       // 0x640
    void* unk648;                       // 0x648
    void* unk650;                       // 0x650
    void* unk658;                       // 0x658
    void* unk660;                       // 0x660
    void* unk668;                       // 0x668
    void* unk670;                       // 0x670
    void* unk678;                       // 0x678
    void* unk680;                       // 0x680
    void* unk688;                       // 0x688
    mutable hknpThreadSafetyCheck m_threadSafety;   // 0x690

    const hknpBody& getBody(hknpBodyId a_bodyId) const;   // src: PC_PDB_2019 0x140067ee0
};

const hknpBody& hknpWorld::getBody(hknpBodyId a_bodyId) const
{
    hknpReadLock lock(&m_threadSafety);
    return m_bodies[a_bodyId];
}

// The character of the physics world that a rigid body simulates.
class hknpCharacterProxy
{
public:
    void* unk000;                      // 0x000
    void* unk008;                      // 0x008
    void* unk010;                      // 0x010
    void* unk018;                      // 0x018
    void* unk020;                      // 0x020
    void* unk028;                      // 0x028
    hknpBodyId m_bodyId;                // 0x30
    unsigned int m_collisionFilterInfo; // 0x34
    hknpWorld* m_pWorld;                // 0x38
    void* unk040;                      // 0x040
    void* unk048;                      // 0x048
    void* unk050;                      // 0x050
    void* unk058;                      // 0x058
    void* unk060;                      // 0x060
    void* unk068;                      // 0x068
    void* unk070;                      // 0x070
    void* unk078;                      // 0x078
    void* unk080;                      // 0x080
    void* unk088;                      // 0x088
    void* unk090;                      // 0x090
    void* unk098;                      // 0x098
    void* unk0A0;                      // 0x0A0
    void* unk0A8;                      // 0x0A8
    void* unk0B0;                      // 0x0B0
    void* unk0B8;                      // 0x0B8
    void* unk0C0;                      // 0x0C0
    void* unk0C8;                      // 0x0C8
    void* unk0D0;                      // 0x0D0
    void* unk0D8;                      // 0x0D8
    void* unk0E0;                      // 0x0E0
    void* unk0E8;                      // 0x0E8
    void* unk0F0;                      // 0x0F0
    void* unk0F8;                      // 0x0F8
    void* unk100;                      // 0x100
    void* unk108;                      // 0x108
    void* unk110;                      // 0x110
    void* unk118;                      // 0x118
    void* unk120;                      // 0x120
    void* unk128;                      // 0x128

protected:
    void addCharacterProperty();        // src: PC_PDB_2019 0x141a6e200
};

// A character of the game.
class hknpBSCharacterProxy : public hknpCharacterProxy
{
public:
    void* m_userData;                   // 0x130 (304)
    bool m_subscribedToWorld;           // 0x138 (312)

    void syncBody();                    // src: PC_PDB_2019 0x141dc91b0
};

void hknpBSCharacterProxy::syncBody()
{
    hknpWorld* pWorld = m_pWorld;
    if (pWorld && m_bodyId != 0x7fffffff)
    {
        m_collisionFilterInfo = pWorld->getBody(m_bodyId).m_collisionFilterInfo;
        addCharacterProperty();
    }
    else
    {
        m_collisionFilterInfo = 0;
    }
}
}   // namespace ns_hknpBSCharacterProxy_syncBody

// @f4 0x141dc9240
namespace ns_hknpBSCharacterProxy_syncBodyTransform {
extern uint64_t hknpCharacterProxy_getInternals(void);
extern void hknpCharacterProxyInternals_updatePhantom(uint64_t);

void hknpBSCharacterProxy_syncBodyTransform(int64_t argument1)
{
  uint64_t value1;

  if (*(int64_t *)(argument1 + 0x38) == 0) {
    return;
  }
  value1 = hknpCharacterProxy_getInternals();
  hknpCharacterProxyInternals_updatePhantom((uint64_t)(value1));
  return;
}
}   // namespace ns_hknpBSCharacterProxy_syncBodyTransform

// @f4 0x141dc9270
namespace ns_hknpCharacterProxyListener_triggerVolumeInteractionCallback {
// Empty stub: returns immediately without touching any state.
void hknpCharacterProxyListener_triggerVolumeInteractionCallback() {
}
}   // namespace ns_hknpCharacterProxyListener_triggerVolumeInteractionCallback

// @f4 0x141dc9280
namespace ns_hknpBSCharacterProxy_validateManifold {
// hknpBSCharacterProxy_validateManifold: passes its argument to hknpCharacterProxy_getInternals and that result on to hknpCharacterProxyInternals_validateManifold.
// src: reasoned (name unknown)
void* hknpCharacterProxy_getInternals(void* a_value);
void hknpCharacterProxyInternals_validateManifold(void* a_value);

void hknpBSCharacterProxy_validateManifold(void* a_value)
{
    hknpCharacterProxyInternals_validateManifold(hknpCharacterProxy_getInternals(a_value));
}
}   // namespace ns_hknpBSCharacterProxy_validateManifold
