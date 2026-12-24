// Functions of Havok/behavior/physicsbridge/hkbnpPhysicsInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1418d8190
namespace ns_hkbnpPhysicsInterface_ctor_hkFinishLoadedObjectFlag {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
};

class hknpWorld;
class hkTaskQueue;
class hkThreadPool;
class hkBlockStreamAllocator;
class hkCriticalSection;

template <typename T>
struct hkRefPtr {
    T* m_pntr;
    hkRefPtr() : m_pntr(nullptr) {}
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
};

struct hkMultiThreadCheck {
    uint32_t m_threadId;
    int32_t m_stackTraceId;
    uint16_t m_markCount;
    uint16_t m_markBitStack;

    hkMultiThreadCheck() : m_threadId(0xFFFFFFF1u), m_markCount(0x8000u) {}
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;

    hkReferencedObject(hkFinishLoadedObjectFlag) {}
};

class hkbSpatialQueryInterface {
public:
    virtual ~hkbSpatialQueryInterface();
};

class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {
public:
    hkbPhysicsInterface(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
};

class hkbnpPhysicsInterface : public hkbPhysicsInterface {
public:
    hkRefPtr<hknpWorld> m_world;
    hkRefPtr<hkTaskQueue> m_taskQueue;
    hkRefPtr<hkThreadPool> m_threadPool;
    hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;
    hkMultiThreadCheck m_multiThreadCheck;
    hkCriticalSection* m_criticalSection;
    hkArray<void*> m_newRbHandles;
    hkArray<void*> m_newConstraintHandles;
    hkArray<void*> m_referencedRbHandles;
    hkArray<void*> m_referencedConstraintHandles;
    hkArray<hkRefPtr<const hkReferencedObject>> m_referencedBodiesLocalFrames;

    hkbnpPhysicsInterface(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x1418d8190
hkbnpPhysicsInterface::hkbnpPhysicsInterface(hkFinishLoadedObjectFlag flag)
    : hkbPhysicsInterface(flag) {}
}   // namespace ns_hkbnpPhysicsInterface_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418d8230
namespace ns_hkSignal2_Slot_ctor_hkbnpPhysicsInterface {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char hkSlot_vftable[];
extern unsigned char hkSignal2_Slot_vftable_2[];

Object* hkSignal2_Slot_ctor_hkbnpPhysicsInterface(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = hkSlot_vftable;
    uintptr_t value = *(uintptr_t*)apArg2;
    (&apArg1->m8)[0] = (void*)(value & 0xfffffffffffffffc);
    apArg1->m10 = apArg3;
    uintptr_t low = *(uint32_t*)apArg2 & 3;
    *(uintptr_t*)apArg2 = low | (uintptr_t)apArg1;
    apArg1->m0 = hkSignal2_Slot_vftable_2;
    return apArg1;
}
}   // namespace ns_hkSignal2_Slot_ctor_hkbnpPhysicsInterface

// @f4 0x1418d8270
namespace ns_hkSignal2_Slot_ctor_hkbnpPhysicsInterface_2 {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char hkSlot_vftable[];
extern unsigned char hkSignal2_Slot_vftable[];

Object* hkSignal2_Slot_ctor_hkbnpPhysicsInterface_2(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = hkSlot_vftable;
    uintptr_t value = *(uintptr_t*)apArg2;
    (&apArg1->m8)[0] = (void*)(value & 0xfffffffffffffffc);
    apArg1->m10 = apArg3;
    uintptr_t low = *(uint32_t*)apArg2 & 3;
    *(uintptr_t*)apArg2 = low | (uintptr_t)apArg1;
    apArg1->m0 = hkSignal2_Slot_vftable;
    return apArg1;
}
}   // namespace ns_hkSignal2_Slot_ctor_hkbnpPhysicsInterface_2

// @f4 0x1418d82b0
namespace ns_hkSignal3_Slot_ctor {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char hkSlot_vftable[];
extern unsigned char hkSignal3_Slot_vftable[];

Object* hkSignal3_Slot_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = hkSlot_vftable;
    uintptr_t value = *(uintptr_t*)apArg2;
    (&apArg1->m8)[0] = (void*)(value & 0xfffffffffffffffc);
    apArg1->m10 = apArg3;
    uintptr_t low = *(uint32_t*)apArg2 & 3;
    *(uintptr_t*)apArg2 = low | (uintptr_t)apArg1;
    apArg1->m0 = hkSignal3_Slot_vftable;
    return apArg1;
}
}   // namespace ns_hkSignal3_Slot_ctor

// @f4 0x1418d82f0
namespace ns_cleanUpHandlesInternal {
struct hknpBodyId { unsigned int m_serialAndIndex; };

template <class T>
class hkbnpRefCountedId : public hkReferencedObject {
public:
    T m_id;
};

typedef hkbnpRefCountedId<hknpBodyId> Handle;

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct HeapAllocator
{
    static hkMemoryAllocator& get(void*) { return hkContainerHeapAllocator_s_alloc; }
};

void cleanUpHandlesInternal_hkbnpPhysicsInterface(hkArray<Handle*, HeapAllocator>& referencedHandles, hkArray<Handle*, HeapAllocator>& newHandles)
{
    for (int i = 0; i < newHandles.getSize(); ++i) {
        Handle* handle = newHandles[i];
        if (handle->getReferenceCount() > 1) {
            handle->addReference();
            referencedHandles.pushBack(newHandles[i]);
        }
    }
    hkReferencedObject::removeReferences(newHandles.begin(), newHandles.getSize());
    newHandles.clear();
    for (int i = referencedHandles.getSize() - 1; i >= 0; --i) {
        Handle* handle = referencedHandles[i];
        if (handle->getReferenceCount() <= 1) {
            handle->removeReference();
            referencedHandles.removeAt(i);
        }
    }
}
}   // namespace ns_cleanUpHandlesInternal

// @f4 0x1418d8440
namespace ns_cleanUpHandlesInternal_hkbnpRefCountedId_hknpBodyId {
struct hknpBodyId { unsigned int m_serialAndIndex; };

template <class T>
class hkbnpRefCountedId : public hkReferencedObject {
public:
    T m_id;
};

typedef hkbnpRefCountedId<hknpBodyId> Handle;

// src: PC_PDB_2019 0x1418d8440
void cleanUpHandlesInternal_hkbnpRefCountedId_hknpBodyId(hkArray<Handle*, hkContainerHeapAllocator>& referencedHandles, hkArray<Handle*, hkContainerHeapAllocator>& newHandles)
{
    for (int i = 0; i < newHandles.getSize(); ++i) {
        Handle* handle = newHandles[i];
        if (handle->getReferenceCount() > 1) {
            handle->addReference();
            referencedHandles.pushBack(newHandles[i]);
        }
    }
    hkReferencedObject::removeReferences(newHandles.begin(), newHandles.getSize());
    newHandles.clear();
    for (int i = referencedHandles.getSize() - 1; i >= 0; --i) {
        Handle* handle = referencedHandles[i];
        if (handle->getReferenceCount() <= 1) {
            handle->removeReference();
            referencedHandles.removeAt(i);
        }
    }
}
}   // namespace ns_cleanUpHandlesInternal_hkbnpRefCountedId_hknpBodyId

// @f4 0x1418d87f0
namespace ns_hknpBodyManager_getProperty_hkLocalFrame {
// src: PC_PDB_2019 0x1418d87f0
class hkLocalFrame;
struct hknpBodyId { unsigned int m_serial; };

struct PropBufferView {
    char pad0[8];
    unsigned int* m_bits;
    char pad1[8];
    unsigned int m_numBits;
    char pad2[4];
    char* m_data;
};

PropBufferView* hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer(void* map, unsigned short key, PropBufferView* def);

class hknpBodyManager {
public:
    char m_pad[0x48];
    char m_propertyMap[16];
};

hkLocalFrame** hknpBodyManager_getProperty_hkLocalFrame(const hknpBodyManager* self, hknpBodyId bodyId, unsigned short key)
{
    PropBufferView* buf = hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer((void*)self->m_propertyMap, key, 0);
    unsigned id = bodyId.m_serial;
    if (buf && buf->m_numBits > id) {
        int i = (int)id;
        if ((buf->m_bits[i >> 5] >> (i & 0x1f)) & 1) {
            return (hkLocalFrame**)(buf->m_data + (unsigned long long)id * 8);
        }
    }
    return 0;
}
}   // namespace ns_hknpBodyManager_getProperty_hkLocalFrame

// @f4 0x1418d8850
namespace ns_hknpBodyManager_getProperty_hkSimplePropertyValue {
// src: PC_PDB_2019 0x1418d8850
class hkSimplePropertyValue;
struct hknpBodyId { unsigned int m_serial; };

struct PropBufferView {
    char pad0[8];
    unsigned int* m_bits;
    char pad1[8];
    unsigned int m_numBits;
    char pad2[4];
    char* m_data;
};

PropBufferView* hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer(void* map, unsigned short key, PropBufferView* def);

class hknpBodyManager {
public:
    char m_pad[0x48];
    char m_propertyMap[16];
};

hkSimplePropertyValue** hknpBodyManager_getProperty_hkSimplePropertyValue(const hknpBodyManager* self, hknpBodyId bodyId, unsigned short key)
{
    PropBufferView* buf = hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer((void*)self->m_propertyMap, key, 0);
    unsigned id = bodyId.m_serial;
    if (buf && buf->m_numBits > id) {
        int i = (int)id;
        if ((buf->m_bits[i >> 5] >> (i & 0x1f)) & 1) {
            return (hkSimplePropertyValue**)(buf->m_data + (unsigned long long)id * 8);
        }
    }
    return 0;
}
}   // namespace ns_hknpBodyManager_getProperty_hkSimplePropertyValue

// @f4 0x1418d88b0
namespace ns_hknpBodyManager_getProperty_hkbnpStoredMotionInfo {
struct hknpBodyId
{
    uint32_t value;
};

struct hkbnpStoredMotionInfo
{
    uint8_t data[12];
};

struct PropertyBuffer
{
    uint8_t pad00[8];
    uint32_t* bits;
    uint8_t pad10[8];
    uint32_t count;
    uint8_t pad1c[4];
    hkbnpStoredMotionInfo* elements;
};

struct hkMapBase;

extern "C" PropertyBuffer* hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer(const hkMapBase* map, uint16_t key, PropertyBuffer* defaultValue);

class hknpBodyManager
{
public:
    template <typename T>
    T* getProperty(hknpBodyId bodyId, unsigned short key) const;
};

// src: PC_PDB_2019 0x1418d88b0
template <typename T>
T* hknpBodyManager::getProperty(hknpBodyId bodyId, unsigned short key) const
{
    PropertyBuffer* buffer = hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer((const hkMapBase*)((uint8_t*)this + 0x48), key, 0);
    if (buffer != 0)
    {
        uint32_t index = bodyId.value;
        if (buffer->count > index)
        {
            uint32_t word = buffer->bits[(int64_t)(int32_t)index >> 5];
            if ((word >> (index & 31)) & 1)
                return &buffer->elements[index];
        }
    }
    return 0;
}

template hkbnpStoredMotionInfo* hknpBodyManager::getProperty<hkbnpStoredMotionInfo>(hknpBodyId bodyId, unsigned short key) const;
}   // namespace ns_hknpBodyManager_getProperty_hkbnpStoredMotionInfo

// @f4 0x1418d8910
namespace ns_hknpWorldSignals_BodyCreatedSignal_implicitSubscribe {
struct Functor
{
    void (*unk00)();
    uint32_t unk08;
};

void hkbnpPhysicsInterface_onBodyCreatedSignal();
void hkSignal3_subscribe_hkbnpPhysicsInterface(void* arg1, void* arg2, Functor functor, void* arg3);

void hknpWorldSignals_BodyCreatedSignal_implicitSubscribe(void* arg1, void* arg2, void* arg3)
{
    Functor functor;
    functor.unk08 = 0;
    functor.unk00 = hkbnpPhysicsInterface_onBodyCreatedSignal;
    hkSignal3_subscribe_hkbnpPhysicsInterface(arg1, arg2, functor, arg3);
}
}   // namespace ns_hknpWorldSignals_BodyCreatedSignal_implicitSubscribe

// @f4 0x1418d8950
namespace ns_hknpWorldSignals_BodyDestroyedSignal_implicitSubscribe {
extern uint8_t hkbnpPhysicsInterface_onBodyDestroyedSignal;

struct Context {
    void* data;
    uint32_t count;
};

void hkSignal2_subscribe_hkbnpPhysicsInterface_2(void* arg1, void* arg2, Context context, void* arg3);

void hknpWorldSignals_BodyDestroyedSignal_implicitSubscribe(void* arg1, void* arg2, void* arg3)
{
    Context context;
    context.count = 0;
    context.data = &hkbnpPhysicsInterface_onBodyDestroyedSignal;
    hkSignal2_subscribe_hkbnpPhysicsInterface_2(arg1, arg2, context, arg3);
}
}   // namespace ns_hknpWorldSignals_BodyDestroyedSignal_implicitSubscribe

// @f4 0x1418d8990
namespace ns_hknpWorldSignals_ConstraintDestroyedSignal_implicitSubscribe {
struct ArgStruct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern uint8_t hkbnpPhysicsInterface_onConstraintDestroyedSignal;

extern void hkSignal2_subscribe_hkbnpPhysicsInterface(void* first, void* second, ArgStruct third, void* fourth);

void hknpWorldSignals_ConstraintDestroyedSignal_implicitSubscribe(void* first, void* second, void* third)
{
    ArgStruct arg;
    arg.unk08 = 0;
    arg.unk00 = &hkbnpPhysicsInterface_onConstraintDestroyedSignal;
    hkSignal2_subscribe_hkbnpPhysicsInterface(first, second, arg, third);
}
}   // namespace ns_hknpWorldSignals_ConstraintDestroyedSignal_implicitSubscribe

// @f4 0x1418d89d0
namespace ns_hkSerializeUtil_loadObject_hkLocalFrame {
struct StreamReader;
struct ErrorDetails;
struct Class;
struct LocalFrame;

struct LoadOptions {
    uint32_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ObjectResource;

struct ResourceVTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void (*unk18)(ObjectResource* resource);
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    LocalFrame* (*unk48)(ObjectResource* resource, const char* name, void* context);
};

struct RefCount {
    uint16_t count;
    uint16_t flags;
};

struct ObjectResource {
    ResourceVTable* vtable;
    RefCount refCount;
};

struct GlobalObject;

struct GlobalVTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* (*unk20)(GlobalObject* global);
};

struct GlobalObject {
    GlobalVTable* vtable;
};

extern GlobalObject* hkSingleton_hkBuiltinTypeRegistry_s_instance;

ObjectResource* hkSerializeUtil_loadOnHeap_hkSerializeUtil(StreamReader* reader, ErrorDetails* errorOut, LoadOptions options);
Class const& hkLocalFrame_staticClass();
char const* hkClass_getName(Class const* cls);

// src: PC_PDB_2019 0x1418d89d0
LocalFrame* hkSerializeUtil_loadObject_hkLocalFrame(StreamReader* reader, ErrorDetails* errorOut)
{
    LocalFrame* object = 0;
    LoadOptions options;
    options.unk00 = 0;
    options.unk08 = 0;
    options.unk10 = 0;

    ObjectResource* resource = hkSerializeUtil_loadOnHeap_hkSerializeUtil(reader, errorOut, options);
    if (resource != 0) {
        GlobalObject* global = hkSingleton_hkBuiltinTypeRegistry_s_instance;
        void* context = global->vtable->unk20(global);
        ResourceVTable* vtable = resource->vtable;
        char const* name = hkClass_getName(&hkLocalFrame_staticClass());
        object = vtable->unk48(resource, name, context);

        if (resource->refCount.flags != 0) {
            uint32_t oldCount;
            uint32_t newCount;
            do {
                oldCount = *(uint32_t*)&resource->refCount;
                newCount = (oldCount & 0xffff0000u) | ((oldCount - 1u) & 0xffffu);
            } while (_InterlockedCompareExchange((long*)&resource->refCount, (long)newCount, (long)oldCount) != (long)oldCount);

            if ((uint16_t)newCount == 0)
                resource->vtable->unk18(resource);
        }
    }
    return object;
}
}   // namespace ns_hkSerializeUtil_loadObject_hkLocalFrame

// @f4 0x1418d8b20
namespace ns_hknpWorld_setBodyProperty_hkSimplePropertyValue {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId {
    unsigned int value;
    BodyId() {}
};

struct ThreadSafetyCheck {
    uint8_t unk00[8];
};

struct BodyManager {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck* check) throw();
void hknpBodyManager_setProperty_hkSimplePropertyValue(BodyManager* manager, BodyId id, unsigned short key, const float& value) throw();

struct World {
    uint8_t unk00[0x10];
    BodyManager bodyManager;
    ThreadSafetyCheck threadSafety;
    void hknpWorld_setBodyProperty_hkSimplePropertyValue(BodyId bodyId, unsigned short key, const float& value);
};

struct WriteGuard {
    ThreadSafetyCheck& check;
    WriteGuard(ThreadSafetyCheck& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void World::hknpWorld_setBodyProperty_hkSimplePropertyValue(BodyId bodyId, unsigned short key, const float& value)
{
    WriteGuard guard(threadSafety);
    hknpBodyManager_setProperty_hkSimplePropertyValue(&bodyManager, bodyId, key, value);
}
}   // namespace ns_hknpWorld_setBodyProperty_hkSimplePropertyValue

// @f4 0x1418d8b90
namespace ns_hknpWorld_setBodyProperty_hkbnpStoredMotionInfo {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId {
    unsigned int value;
    BodyId() {}
};

struct ThreadSafetyCheck {
    uint8_t unk00[8];
};

struct BodyManager {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck* check) throw();
void hknpBodyManager_setProperty_hkbnpStoredMotionInfo(BodyManager* manager, BodyId id, unsigned short key, const float& value) throw();

struct World {
    uint8_t unk00[0x10];
    BodyManager bodyManager;
    ThreadSafetyCheck threadSafety;
    void hknpWorld_setBodyProperty_hkbnpStoredMotionInfo(BodyId bodyId, unsigned short key, const float& value);
};

struct WriteGuard {
    ThreadSafetyCheck& check;
    WriteGuard(ThreadSafetyCheck& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void World::hknpWorld_setBodyProperty_hkbnpStoredMotionInfo(BodyId bodyId, unsigned short key, const float& value)
{
    WriteGuard guard(threadSafety);
    hknpBodyManager_setProperty_hkbnpStoredMotionInfo(&bodyManager, bodyId, key, value);
}
}   // namespace ns_hknpWorld_setBodyProperty_hkbnpStoredMotionInfo

// @f4 0x1418d8c00
namespace ns_hknpBodyManager_setProperty_hkLocalFrame {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkLocalFrame : public hkReferencedObject
{
};

struct hkSimplePropertyValue
{
    hkUint64 m_data;
};

class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
    // src: PC_PDB_2019 0x1418d8c00
    template<typename T>
    void setProperty(hknpBodyId id, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (id.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(id.value());
        static_cast<T*>(buffer->m_properties)[id.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template void hknpBodyManager::setProperty<hkLocalFrame*>(hknpBodyId id, hkUint16 key, hkLocalFrame* const& value);
}   // namespace ns_hknpBodyManager_setProperty_hkLocalFrame

// @f4 0x1418d8ce0
namespace ns_hknpBodyManager_setProperty_hkSimplePropertyValue {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef unsigned int hkBool32;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkBitField
{
public:
    void set(int index) { m_words.m_data[index >> 5] |= 1 << (index & 31); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkUint32 m_memSizeAndRefCount;
};

class hkLocalFrame : public hkReferencedObject
{
};

struct hkSimplePropertyValue
{
    hkUint64 m_data;
};

class hknpBody;
class hknpWorld;
class hknpMotionManager;

class hknpBodyManager
{
public:
    // Per-body property storage of one property key: occupancy bits + one value slot per body.
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* oldBuffer);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    // Sets property `key` of body `id`, growing (or creating) the key's buffer as needed.
    // src: PC_PDB_2019 0x1418d8ce0
    template<typename T>
    void setProperty(hknpBodyId id, hkUint16 key, const T& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
        {
            buffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        }
        else if (id.value() >= static_cast<unsigned int>(buffer->m_occupancy.m_numBits))
        {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(T), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(id.value());
        static_cast<T*>(buffer->m_properties)[id.value()] = value;
    }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    char m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<int, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<void*, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*> m_propertyMap;
};

template void hknpBodyManager::setProperty<hkSimplePropertyValue>(hknpBodyId id, hkUint16 key, const hkSimplePropertyValue& value);
}   // namespace ns_hknpBodyManager_setProperty_hkSimplePropertyValue

// @f4 0x1418d8dc0
namespace ns_hknpBodyManager_setProperty_hkbnpStoredMotionInfo {
// src: PC_PDB_2019 0x1418d8dc0
class hkMemoryAllocator { public: virtual void v0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hknpBodyManager;
#pragma pack(push, 2)
struct hkbnpStoredMotionInfo {
    unsigned char a;
    unsigned char pad;
    unsigned short b, c, d, e, f;
};
#pragma pack(pop)
template<class K> struct hkMapOperations {};
template<class K, class V, class Ops> class hkMapBase {
public:
    V getWithDefault(K key, V def) const;
    unsigned int insert(hkMemoryAllocator& a, K key, V v);
};

struct hknpBodyId { unsigned int m_value; };
class hknpBodyManager {
public:
    struct PropertyBuffer {
        static PropertyBuffer* construct(int elemSize, int capacity, const PropertyBuffer* old);
        static void destruct(PropertyBuffer* p);
        char pad0[8];
        unsigned int* bitmap;
        char pad1[8];
        unsigned int count;
        char pad2[4];
        hkbnpStoredMotionInfo* data;
    };
    char pad0[0x1c];
    unsigned int bodiesCap;
    char pad1[0x48 - 0x20];
    hkMapBase<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short> > propertyMap;
};
typedef hknpBodyManager::PropertyBuffer PropertyBuffer;

void hknpBodyManager_setProperty_hkbnpStoredMotionInfo(hknpBodyManager* self, hknpBodyId bodyId, unsigned short key, const hkbnpStoredMotionInfo* value)
{
    PropertyBuffer* pb = self->propertyMap.getWithDefault(key, 0);
    if (!pb) {
        pb = PropertyBuffer::construct(12, self->bodiesCap & 0x3fffffff, 0);
        self->propertyMap.insert(hkContainerHeapAllocator_s_alloc, key, pb);
    } else if (bodyId.m_value >= pb->count) {
        PropertyBuffer* n = PropertyBuffer::construct(12, self->bodiesCap & 0x3fffffff, pb);
        PropertyBuffer::destruct(pb);
        pb = n;
        self->propertyMap.insert(hkContainerHeapAllocator_s_alloc, key, pb);
    }
    int id = (int)bodyId.m_value;
    pb->bitmap[id >> 5] |= 1u << (id & 31);
    hkbnpStoredMotionInfo* dst = &pb->data[bodyId.m_value];
    dst->a = value->a;
    dst->b = value->b;
    dst->c = value->c;
    dst->d = value->d;
    dst->e = value->e;
    dst->f = value->f;
}
}   // namespace ns_hknpBodyManager_setProperty_hkbnpStoredMotionInfo

// @f4 0x1418d8ed0
namespace ns_hkObjectResource_stealContents_hkLocalFrame {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

extern Object* hkSingleton_hkBuiltinTypeRegistry_s_instance;
void* hkClass_getName(void*);
void* hkLocalFrame_staticClass();

void hkObjectResource_stealContents_hkLocalFrame(Object2* apArg1)
{
    void* result = hkSingleton_hkBuiltinTypeRegistry_s_instance->vf4();
    Object3* value2 = apArg1->m0;
    void* result2 = hkLocalFrame_staticClass();
    void* result3 = hkClass_getName(result2);
    ((void (*)(void*, void*, void*))value2->m48)(apArg1, result3, result);
}
}   // namespace ns_hkObjectResource_stealContents_hkLocalFrame

// @f4 0x1418d8f30
namespace ns_hkSignal3_subscribe_hkbnpPhysicsInterface {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkSlot_vftable[];
extern unsigned char hkSignal3_MemberSlot_vftable[];

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);
    virtual void blockFree(void* objectMemory, unsigned int nbytes);
};

struct hkUptr2 { hkUptr x; hkUptr y; };

struct hkMemberSlotStub {
    void** m_vft;
    hkUptr m_objRef;
    hkUptr volatile m_member;
    float m_event[4];
};

void* hkSignal3_subscribe_hkbnpPhysicsInterface(void* owner, hkUptr member, hkUptr2 const& event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x28));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        __m128 ev = _mm_loadu_ps(reinterpret_cast<float const*>(&event));
        p->m_vft = reinterpret_cast<void**>(hkSlot_vftable);
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_vft = reinterpret_cast<void**>(hkSignal3_MemberSlot_vftable);
        _mm_storeu_ps(p->m_event, ev);
        return p;
    }
    return 0;
}
}   // namespace ns_hkSignal3_subscribe_hkbnpPhysicsInterface

// @f4 0x1418d8fc0
namespace ns_hkSignal2_subscribe_hkbnpPhysicsInterface {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkSlot_vftable[];
extern unsigned char hkSignal2_MemberSlot_vftable_9[];

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);
    virtual void blockFree(void* objectMemory, unsigned int nbytes);
};

struct hkUptr2 { hkUptr x; hkUptr y; };

struct hkMemberSlotStub {
    void** m_vft;
    hkUptr m_objRef;
    hkUptr volatile m_member;
    float m_event[4];
};

void* hkSignal2_subscribe_hkbnpPhysicsInterface(void* owner, hkUptr member, hkUptr2 const& event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x28));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        __m128 ev = _mm_loadu_ps(reinterpret_cast<float const*>(&event));
        p->m_vft = reinterpret_cast<void**>(hkSlot_vftable);
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_vft = reinterpret_cast<void**>(hkSignal2_MemberSlot_vftable_9);
        _mm_storeu_ps(p->m_event, ev);
        return p;
    }
    return 0;
}
}   // namespace ns_hkSignal2_subscribe_hkbnpPhysicsInterface
