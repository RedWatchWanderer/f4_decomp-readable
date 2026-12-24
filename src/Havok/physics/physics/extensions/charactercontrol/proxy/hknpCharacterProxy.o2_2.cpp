// Functions of Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>

// @f4 0x141a6dfc0
namespace ns_hknpCharacterProxy_applyDeferredUpdates {
extern uint32_t hkMonitorStream_m_instance;
extern const char string_1872[];
extern const char string_92[];
extern void* imp_TlsGetValue;

struct hknpBodyId
{
    uint32_t m_value;
};

struct hknpWorld
{
    uint8_t pad0[0x38];
    void* m_solver;
};

struct hknpCharacterProxyInternals
{
    uint8_t pad0[1];
};

struct ProfileScope
{
    const char* m_name;
    uint32_t m_ticks;
    uint8_t pad0c[4];
};

struct ProfileContext
{
    uint8_t pad0[8];
    ProfileScope* m_current;
    uint8_t pad10[8];
    ProfileScope* m_end;
};

struct ObjectInteraction
{
    hknpBodyId m_bodyId;
    uint8_t pad04[0xc];
    hkVector4f m_impulse;
    hkVector4f m_position;
};

struct hkArrayBaseObjectInteraction
{
    ObjectInteraction* m_data;
    int32_t m_count;
    int32_t m_capacity;
};

struct hkArrayObjectInteraction
{
    hkArrayBaseObjectInteraction m_base;
};

void hknpWorld_applyBodyImpulseAt(hknpWorld* world, hknpBodyId bodyId, const hkVector4f& impulse, const hkVector4f& position);
hknpCharacterProxyInternals* hknpCharacterProxy_getInternals(hknpCharacterProxyInternals* proxy);
void hknpCharacterProxyInternals_updatePhantom(hknpCharacterProxyInternals* internals);

class hknpCharacterProxy
{
public:
    void applyDeferredUpdates(const hkArrayObjectInteraction& objectInteractions);

    uint8_t pad0[0x38];
    hknpWorld* m_world;
};

static inline void* TlsGetValue(uint32_t index)
{
    return ((void* (__stdcall *)(uint32_t))imp_TlsGetValue)(index);
}

static inline void PushScope(ProfileContext* context, const char* name)
{
    ProfileScope* scope = context->m_current;
    if (scope < context->m_end)
    {
        scope->m_name = name;
        uint64_t ticks = __rdtsc();
        scope->m_ticks = (uint32_t)ticks;
        context->m_current = scope + 1;
    }
}

// src: PC_PDB_2019 0x141a6dfc0
void hknpCharacterProxy::applyDeferredUpdates(const hkArrayObjectInteraction& objectInteractions)
{
    ProfileContext* context = (ProfileContext*)TlsGetValue(hkMonitorStream_m_instance);
    PushScope(context, string_1872);

    for (int32_t index = 0; index < objectInteractions.m_base.m_count; ++index)
    {
        ObjectInteraction* interaction = &objectInteractions.m_base.m_data[index];
        hknpWorld_applyBodyImpulseAt(m_world, interaction->m_bodyId, interaction->m_impulse, interaction->m_position);
    }

    hknpCharacterProxyInternals* internals = hknpCharacterProxy_getInternals((hknpCharacterProxyInternals*)this);
    hknpCharacterProxyInternals_updatePhantom(internals);

    context = (ProfileContext*)TlsGetValue(hkMonitorStream_m_instance);
    PushScope(context, string_92);
}
}   // namespace ns_hknpCharacterProxy_applyDeferredUpdates

// @f4 0x141a6e0d0
namespace ns_hknpCharacterProxy_setShape {
extern const hkTransformf g_vectorfConstants_29_m128_f32_0;

struct hknpBodyId
{
    unsigned int m_serialAndIndex;
    __forceinline bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;                                       // 20
    virtual int calcSize() const;                                      // 28
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const; // 30

    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    void* m_properties;
};

class hknpWorld
{
public:
    void setBodyShape(hknpBodyId bodyId, const hknpShape* shape);
};

class hknpCharacterProxyInternals;

class hknpCharacterProxy : public hkReferencedObject
{
public:
    struct Contact
    {
        char m_pad[0x40];
    };

    void setShape(const hknpShape* shape);

    hkArray<Contact> m_manifold;          // +0x10
    const hknpShape* m_shape;             // +0x20
    unsigned __int64 m_userData;          // +0x28
    hknpBodyId m_bodyId;                  // +0x30
    unsigned int m_collisionFilterInfo;   // +0x34
    hknpWorld* m_world;                   // +0x38
    hkTransformf m_transform;             // +0x40
    hkAabb m_aabb;                        // +0x80

protected:
    static hknpCharacterProxyInternals* __cdecl getInternals(hknpCharacterProxy* proxy);
};

class hknpCharacterProxyInternals
{
public:
    void fireContactRemoved(const hknpCharacterProxy::Contact& contact) const;
    void fireShapeChanged(const hknpShape* shape) const;
};

// src: PC_PDB_2019 0x141a6e0d0
void hknpCharacterProxy::setShape(const hknpShape* shape)
{
    shape->addReference();
    if (m_bodyId.isValid())
    {
        m_world->setBodyShape(m_bodyId, shape);
    }
    if (m_shape)
    {
        m_shape->removeReference();
    }
    m_shape = shape;
    shape->calcAabb(g_vectorfConstants_29_m128_f32_0, m_aabb);

    hknpCharacterProxyInternals* internals = getInternals(this);
    for (int i = 0; i < m_manifold.getSize(); ++i)
    {
        internals->fireContactRemoved(m_manifold[i]);
    }
    m_manifold.clear();
    internals->fireShapeChanged(shape);
}
}   // namespace ns_hknpCharacterProxy_setShape

// @f4 0x141a6e260
namespace ns_hknpCharacterProxy_getInternals {
// src: PC_PDB_2019 0x141a6e260  static hknpCharacterProxyInternals* hknpCharacterProxy::getInternals(hknpCharacterProxy* proxy)
struct hknpCharacterProxy_getInternals
{
    hknpCharacterProxy_getInternals();
};

hknpCharacterProxy_getInternals::hknpCharacterProxy_getInternals()
{
}
}   // namespace ns_hknpCharacterProxy_getInternals

// @f4 0x141a6e270
namespace ns_hknpCharacterProxyInternals_QueryCollector_ctor {
extern void* const hknpCollisionQueryCollector_vftable[];
extern void* const hknpCharacterProxyInternals_QueryCollector_vftable[];
extern __m128 g_vectorfConstants_34_m128_f32_0;

struct QueryInput
{
    uint64_t unk00;
    uint32_t value;
};

struct QueryCollector
{
    void* vfptr;
    uint32_t unk08;
    __m128 unk10;
    void* items;
    uint32_t unk28;
    uint32_t unk2c;
    uint64_t storage[8];
    const QueryInput* source;
    void* context;
    uint8_t flags;
};

QueryCollector* hknpCharacterProxyInternals_QueryCollector_ctor(QueryCollector* self,
                                         const QueryInput* input,
                                         void* context,
                                         uint8_t flags)
{
    self->vfptr = (void*)hknpCollisionQueryCollector_vftable;
    self->unk08 = 0;
    (&self->unk10)[0] = g_vectorfConstants_34_m128_f32_0;
    self->vfptr = (void*)hknpCharacterProxyInternals_QueryCollector_vftable;
    self->unk28 = 0;
    self->unk2c = 0x80000004;
    (&self->items)[0] = self->storage;
    self->source = input;
    (&self->context)[0] = context;
    (&self->flags)[0] = flags;
    self->unk08 = self->source->value;
    return self;
}
}   // namespace ns_hknpCharacterProxyInternals_QueryCollector_ctor

// @f4 0x141a6e2e0
namespace ns_hknpCharacterProxyInternals_QueryCollector_addHit {
// src: PC_PDB_2019 0x141a6e2e0
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

template <class T> class hkArray
{
public:
    T& expandOne()
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        return m_data[m_size++];
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpBodyId { unsigned int m_serialAndIndex; };

struct hknpMaterial
{
    char pad00[0x10];
    unsigned char m_triggerType; // +0x10
    char pad11[0x3f];
};

class hknpMaterialLibrary
{
public:
    char pad00[0x28];
    hknpMaterial* m_entries; // +0x28
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;          // +0x00
        unsigned short m_shapeMaterialId; // +0x04
        unsigned short pad06;
        unsigned int m_shapeKey;      // +0x08
        char pad0c[0x0c];
    };
    float m_position[4];
    float m_normal[4];
    float m_fraction;       // +0x20
    char pad24[4];
    BodyInfo m_queryBodyInfo; // +0x28
    BodyInfo m_hitBodyInfo;   // +0x40
    int m_queryType;
    unsigned int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void reset();
    virtual void Fn02();
    virtual void addHit(const hknpCollisionResult& hit); // slot 3
    char pad08[0x18];
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {};

class hkBool
{
public:
    hkBool(bool b) : m_bool((char)b) {}
    char m_bool;
};

namespace hknpCharacterProxyInternals {

struct TriggerHit
{
    TriggerHit(hknpBodyId bodyId, unsigned int shapeKey, bool type, float fraction)
        : m_bodyId(bodyId), m_shapeKey(shapeKey), m_type(type), m_fraction(fraction) {}
    hknpBodyId m_bodyId;
    unsigned int m_shapeKey;
    hkBool m_type;
    float m_fraction;
};

class QueryCollector : public hknpCollisionQueryCollector
{
public:
    virtual void addHit(const hknpCollisionResult& hit);
    hkArray<TriggerHit> m_triggerHits;    // +0x20 (inplace 4)
    TriggerHit m_storage[4];
    hknpAllHitsCollector* m_collector;    // +0x70
    const hknpMaterialLibrary* m_materialLibrary; // +0x78
    bool m_collectTriggerHits;            // +0x80
};

void QueryCollector::addHit(const hknpCollisionResult& hit)
{
    const hknpMaterial& material = m_materialLibrary->m_entries[hit.m_hitBodyInfo.m_shapeMaterialId];
    if (material.m_triggerType == 0)
    {
        m_collector->addHit(hit);
        return;
    }
    if (m_collectTriggerHits)
        new (&m_triggerHits.expandOne()) TriggerHit(hit.m_hitBodyInfo.m_bodyId, hit.m_hitBodyInfo.m_shapeKey, true, hit.m_fraction);
}

}
}   // namespace ns_hknpCharacterProxyInternals_QueryCollector_addHit

// @f4 0x141a6e390
namespace ns_hknpCharacterProxyInternals_QueryCollector_hasHit {
struct Object {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Object* object;
};

void hknpCharacterProxyInternals_QueryCollector_hasHit(Holder* holder)
{
    holder->object->unk20();
}
}   // namespace ns_hknpCharacterProxyInternals_QueryCollector_hasHit

// @f4 0x141a6e3b0
namespace ns_hknpCharacterProxyInternals_QueryCollector_getNumHits {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x70];
    Object2* m70; // +0x70
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void hknpCharacterProxyInternals_QueryCollector_getNumHits(Object* apArg1)
{
    apArg1->m70->vf5();
}
}   // namespace ns_hknpCharacterProxyInternals_QueryCollector_getNumHits

// @f4 0x141a6e3d0
namespace ns_hknpCharacterProxyInternals_QueryCollector_getHits {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x70];
    Object2* m70; // +0x70
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void hknpCharacterProxyInternals_QueryCollector_getHits(Object* apArg1)
{
    apArg1->m70->vf6();
}
}   // namespace ns_hknpCharacterProxyInternals_QueryCollector_getHits

// @f4 0x141a6e3f0
namespace ns_hknpCharacterProxyInternals_QueryCollector_reset {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    uint8_t pad2c[0x44];
    Object2* m70; // +0x70
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void hknpCharacterProxyInternals_QueryCollector_reset(Object* apArg1)
{
    apArg1->m70->vf2();
    apArg1->m28 = 0;
}
}   // namespace ns_hknpCharacterProxyInternals_QueryCollector_reset

// @f4 0x141a6eba0
namespace ns_hknpCharacterProxyInternals_removePhantom {
extern "C" void hknpWorld_destroyBodies(void* self, void* lock, uint32_t count, uint32_t flag);

struct hknpCharacterProxyInternals_removePhantom_Struct {
    uint8_t unk00[0x30];
    uint32_t unk30;
    uint32_t unk34;
    void* unk38;
};

extern "C" void hknpCharacterProxyInternals_removePhantom(hknpCharacterProxyInternals_removePhantom_Struct* self)
{
    if (self->unk30 != 0x7FFFFFFF) {
        void* p = self->unk38;
        if (p != nullptr) {
            hknpWorld_destroyBodies(p, &self->unk30, 1, 1);
        }
        self->unk30 = 0x7FFFFFFF;
    }
}
}   // namespace ns_hknpCharacterProxyInternals_removePhantom

// @f4 0x141a6ebe0
namespace ns_hknpCharacterProxyInternals_updatePhantom {
// The handle of a body in a Havok world.
struct hknpBodyId {
    bool isValid() const { return serialAndIndex != 0x7fffffff; }

    uint32_t serialAndIndex;
};

class hkTransformf {
public:
    float data[16];
};

struct hknpActivationBehavior {
    enum Enum { ZERO, ACTIVATE, ALL };
};

class hknpWorld {
public:
    void setBodyTransform(hknpBodyId bodyId, const hkTransformf& transform, hknpActivationBehavior::Enum activation);
};

class hknpCharacterProxy {
public:
    uint8_t unk00[0x30];
    hknpBodyId bodyId;          // 0x30
    uint32_t unk34;
    hknpWorld* world;           // 0x38
    hkTransformf transform;     // 0x40
    uint8_t unk80[304 - 0x80];
};

class hknpCharacterProxyInternals : public hknpCharacterProxy {
public:
    void updatePhantom();
};

// Moves the phantom body to the proxy's transform when the proxy has one.
// src: PC_PDB_2019 0x141a6ebe0
void hknpCharacterProxyInternals::updatePhantom()
{
    if (bodyId.isValid())
        world->setBodyTransform(bodyId, transform, hknpActivationBehavior::ACTIVATE);
}
}   // namespace ns_hknpCharacterProxyInternals_updatePhantom

// @f4 0x141a6ec10
namespace ns_hknpCharacterProxyInternals_updateOverlappingTriggers {

// src: PC_PDB_2019 0x141a6ec10 hknpCharacterProxyInternals::updateOverlappingTriggers

struct hknpBodyId { hkUint32 m_serialAndIndex; };  // src: reasoned

class hknpTriggerEvent {
public:
    enum Status { STATUS_ENTERED = 0, STATUS_EXITED = 1 };  // src: reasoned
};

class hknpCharacterProxy {
public:
    struct TriggerShape {
        hknpBodyId m_bodyId;
        hkUint32 m_shapeKey;
        hkBool m_seen;  // src: reasoned
        bool operator==(const TriggerShape& o) const
        {
            return m_bodyId.m_serialAndIndex == o.m_bodyId.m_serialAndIndex && m_shapeKey == o.m_shapeKey;
        }
    };
    char pad0[0x110];
    hkArray<TriggerShape, hkContainerHeapAllocator> m_overlappingTriggers;  // +0x110 src: reasoned
    char pad120[0x130 - 0x120];
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    T* m_localMemory;
    int m_initialCapacity;
};

class hknpCharacterProxyInternals : public hknpCharacterProxy {
public:
    void fireTriggerVolumeInteraction(hknpBodyId bodyId, hkUint32 shapeKey, hknpTriggerEvent::Status status) const;
    void updateOverlappingTriggers(const hkLocalArray<hknpCharacterProxy::TriggerShape>& triggersSeen);
};

void hknpCharacterProxyInternals::updateOverlappingTriggers(const hkLocalArray<hknpCharacterProxy::TriggerShape>& triggersSeen)
{
    for (int i = 0; i < m_overlappingTriggers.getSize(); i++)
        m_overlappingTriggers[i].m_seen = false;

    for (int i = 0; i < triggersSeen.getSize(); i++) {
        const TriggerShape& t = triggersSeen[i];
        int idx = m_overlappingTriggers.indexOf(t);
        if (idx == -1) {
            if (t.m_seen) {
                fireTriggerVolumeInteraction(t.m_bodyId, t.m_shapeKey, hknpTriggerEvent::STATUS_ENTERED);
                m_overlappingTriggers.pushBack(t);
                continue;
            }
            fireTriggerVolumeInteraction(t.m_bodyId, t.m_shapeKey, hknpTriggerEvent::STATUS_ENTERED);
        } else if (t.m_seen) {
            m_overlappingTriggers[idx].m_seen = true;
            continue;
        } else {
            m_overlappingTriggers.removeAt(idx);
        }
        fireTriggerVolumeInteraction(t.m_bodyId, t.m_shapeKey, hknpTriggerEvent::STATUS_EXITED);
    }

    for (int i = m_overlappingTriggers.getSize() - 1; i >= 0; i--) {
        const TriggerShape& ts = m_overlappingTriggers[i];
        if (!ts.m_seen) {
            fireTriggerVolumeInteraction(ts.m_bodyId, ts.m_shapeKey, hknpTriggerEvent::STATUS_EXITED);
            m_overlappingTriggers.removeAt(i);
        }
    }
}
}   // namespace ns_hknpCharacterProxyInternals_updateOverlappingTriggers

// @f4 0x141a6ee50
namespace ns_hknpCharacterProxyInternals_updateTriggersSeen {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct TriggerArrayAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hknpCharacterProxy
{
    struct TriggerShape
    {
        int m_bodyId;
        int m_shapeKey;
        hkBool m_seenThisStep;

        bool operator==(const TriggerShape& o) const { return m_bodyId == o.m_bodyId && m_shapeKey == o.m_shapeKey; }
    };
};

template <typename T>
class hkLocalArray : public hkArray<T, TriggerArrayAllocator>
{
public:
    T* m_localMemory;
    int m_initialCapacity;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    void* m_unk08;
    void* m_unk10;
    void* m_unk18;
};

struct hknpCharacterProxyInternals
{
    struct TriggerHit
    {
        hknpCharacterProxy::TriggerShape m_trigger;
        float m_fraction;
    };

    class QueryCollector : public hknpCollisionQueryCollector
    {
    public:
        hkArray<TriggerHit, TriggerArrayAllocator> m_triggerHits;
    };

    static void updateTriggersSeen(const QueryCollector* collector, float maxFraction, hkLocalArray<hknpCharacterProxy::TriggerShape>& triggersSeen);
};

// src: PC_PDB_2019 0x141a6ee50
void hknpCharacterProxyInternals::updateTriggersSeen(const QueryCollector* collector, float maxFraction, hkLocalArray<hknpCharacterProxy::TriggerShape>& triggersSeen)
{
    for (int i = 0; i < triggersSeen.getSize(); i++) {
        triggersSeen[i].m_seenThisStep = false;
    }

    for (int i = 0; i < collector->m_triggerHits.getSize(); i++) {
        const TriggerHit& hit = collector->m_triggerHits[i];
        if (hit.m_fraction <= maxFraction) {
            int index = triggersSeen.indexOf(hit.m_trigger);
            if (index != -1) {
                triggersSeen[index].m_seenThisStep = true;
            } else {
                triggersSeen.pushBack(hit.m_trigger);
            }
        }
    }
}
}   // namespace ns_hknpCharacterProxyInternals_updateTriggersSeen
