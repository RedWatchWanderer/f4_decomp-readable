// Functions of Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpProjectileGun in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <new>

// @f4 0x141f8c690
namespace ns_hknpGunProjectile_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char hkBaseObject_vftable[];
}

void hknpGunProjectile_dtor(void* self)
{
    *(void**)self = hkBaseObject_vftable;
}
}   // namespace ns_hknpGunProjectile_dtor

// @f4 0x141f8c6b0
namespace ns_hknpGunProjectile_destroy {
struct Operator {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Activate();
};

// Activates the operator once: calls its fifth virtual function unless bit 0 of +0x10 is set, then sets the bit.
void hknpGunProjectile_destroy(Operator* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (!(bytes[0x10] & 1)) {
        object->Activate();
        bytes[0x10] |= 1;
    }
}
}   // namespace ns_hknpGunProjectile_destroy

// @f4 0x141f8c6e0
namespace ns_hknpGunProjectile_setHitListening {
void hknpWorld_enableBodyFlags(void* context, uint32_t id, uint32_t mask, uint32_t extra);
void hknpWorld_disableBodyFlags(void* context, uint32_t id, uint32_t mask, uint32_t extra);

struct Object
{
    bool IsEnabled() const { return (flags >> 2) & 1; }

    void hknpGunProjectile_setHitListening(void* context, bool enable);

    char pad00[0x10];
    uint8_t flags;      // 0x10
    char pad11[3];
    uint32_t id;        // 0x14
};

void Object::hknpGunProjectile_setHitListening(void* context, bool enable)
{
    if (enable != IsEnabled())
    {
        if (enable)
        {
            hknpWorld_enableBodyFlags(context, id, 0x80, 0);
            flags |= 4;
        }
        else
        {
            hknpWorld_disableBodyFlags(context, id, 0x80, 0);
            flags &= ~4;
        }
    }
}
}   // namespace ns_hknpGunProjectile_setHitListening

// @f4 0x141f8c740
namespace ns_hknpGunProjectile_addToWorld {
void* hknpWorld_enableBodyFlags(void* block, uint32_t size, uint32_t alignment, uint32_t flags);

// When bit 2 of the flags at +0x10 is set, runs hknpWorld_enableBodyFlags on the block (the object's size at +0x14, alignment
// 0x80) and returns its result; otherwise returns the block.
void* hknpGunProjectile_addToWorld(const char* object, void* block)
{
    if (object[0x10] & 4) {
        return hknpWorld_enableBodyFlags(block, *reinterpret_cast<const uint32_t*>(object + 0x14), 0x80, 0);
    }
    return block;
}
}   // namespace ns_hknpGunProjectile_addToWorld

// @f4 0x141f8c770
namespace ns_hknpGunProjectile_removeFromWorld {
void hknpWorld_removeBodies(void* registry, uint32_t* handle, int first, int second);

// Releases the operator's handle (+0x14) in the registry with hknpWorld_removeBodies when it is set, and marks it unset.
void hknpGunProjectile_removeFromWorld(char* object, void* registry)
{
    uint32_t* handle = reinterpret_cast<uint32_t*>(object + 0x14);
    if (*handle != 0x7FFFFFFF) {
        hknpWorld_removeBodies(registry, handle, 1, 1);
        *handle = 0x7FFFFFFF;
    }
}
}   // namespace ns_hknpGunProjectile_removeFromWorld

// @f4 0x141f8c7b0
namespace ns_hknpGunProjectile_update {
struct Operator {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Step(void* first, float delta);
};

// Unless the operator is disabled (bit 0 of +0x10), advances its time (+0x18) by the step and runs its seventh
// virtual function with the same arguments.
void hknpGunProjectile_update(Operator* object, void* first, float delta)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (!(bytes[0x10] & 1)) {
        *reinterpret_cast<float*>(bytes + 0x18) = delta + *reinterpret_cast<float*>(bytes + 0x18);
        object->Step(first, delta);
    }
}
}   // namespace ns_hknpGunProjectile_update

// @f4 0x141f8c7e0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpGunProjectile_flyTrue {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
struct hknpBodyId {
  unsigned m_value;
};
struct hknpActivationBehavior {
  enum Enum { ACTIVATE, DO_NOT_ACTIVATE };
};
struct hknpThreadSafetyCheck {
  void acquireReadAccess();
  void releaseReadAccess();
};
struct hknpBody {
  hkTransformf m_transform;
  char collisionAndMotion[80];
};
class hknpWorld {
  char managerHeader[32];
  hkArray<hknpBody> m_bodies;
  char managersAndSignals[1632];
  hknpThreadSafetyCheck m_threadSafetyCheck;

public:
  const hkTransformf &getBodyTransform(hknpBodyId id) {
    m_threadSafetyCheck.acquireReadAccess();
    m_threadSafetyCheck.acquireReadAccess();
    const hknpBody &body = m_bodies[id.m_value];
    m_threadSafetyCheck.releaseReadAccess();
    m_threadSafetyCheck.releaseReadAccess();
    return body.m_transform;
  }
  const hkVector4f &getBodyLinearVelocity(hknpBodyId) const;
  void setBodyTransform(hknpBodyId, const hkTransformf &,
                        hknpActivationBehavior::Enum);
};
extern void hkRotationf_setAxisAngle_float(hkRotationf *, const hkVector4f &, float);
class hknpGunProjectile {
public:
  static void flyTrue(hknpWorld *, hknpBodyId, float, float);
};
// src: PC_PDB_2019 0x141f8c7e0
void hknpGunProjectile::flyTrue(hknpWorld *npWorld, hknpBodyId bodyId,
                                float minVelocity, float timeStep) {
  hkTransformf trans;
  trans = npWorld->getBodyTransform(bodyId);
  const hkVector4f &velocity = npWorld->getBodyLinearVelocity(bodyId);
  if (velocity.lengthSquared<3>().isGreater(
          hkSimdFloat32::fromFloat(minVelocity * minVelocity))) {
    hkVector4f direction;
    direction.load<4, HK_IO_SIMD_ALIGNED>(&velocity(0));
    direction.normalize<3>();
    hkVector4f cross;
    cross.setCross(direction, trans.getColumn(0));
    hkSimdFloat32 length = cross.length<3>();
    if (length.isGreater(hkSimdFloat32::fromFloat(0.00001f))) {
      cross.normalize<3>();
      hkRotationf rot, finalRot;
      hkRotationf_setAxisAngle_float(&rot, cross, length.getReal() * timeStep * -5.0f);
      finalRot.setMul(rot, trans.getRotation());
      trans.setRotation(finalRot);
      npWorld->setBodyTransform(bodyId, trans,
                                hknpActivationBehavior::DO_NOT_ACTIVATE);
    }
  }
}
}   // namespace ns_hknpGunProjectile_flyTrue
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f8ca90
namespace ns_hknpGunProjectile_onDestroy {
class hknpWorld;

// src: PC_PDB_2019 0x141f8ca90
class hknpGunProjectile
{
public:
    virtual void onDestroy(hknpWorld* npWorld);

private:
    void _destroyBody(hknpWorld* npWorld);
};

// src: PC_PDB_2019 0x141f8ca90
void hknpGunProjectile::onDestroy(hknpWorld* npWorld)
{
    _destroyBody(npWorld);
}
}   // namespace ns_hknpGunProjectile_onDestroy

// @f4 0x141f8caa0
namespace ns_hknpGunProjectile_destroyBody {
struct Object;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

void hknpGunProjectile_removeFromWorld(Object*);

void hknpGunProjectile_destroyBody(Object* apArg1)
{
    if (apArg1->m14 != 0x7fffffff)
    {
        hknpGunProjectile_removeFromWorld(apArg1);
        apArg1->m14 = 0x7fffffff;
    }
}
}   // namespace ns_hknpGunProjectile_destroyBody

// @f4 0x141f8cad0
namespace ns_hknpProjectileGun_ctor_hknpWorld {
extern const void* const hknpProjectileGun_vftable[];
extern const char str_ProjectileGun[];

void hknpFirstPersonGun_ctor(void* object);
void* hknpWorld_getEventSignal(void* context, uint32_t index);
void hkSignal2_subscribe_hknpProjectileGun(void* signal, void* object, void* callback, const char* name);
void hknpProjectileGun_onContactImpulseEvent();

struct hknpFirstPersonGun
{
    const void* vtable;
    uint8_t pad08[0x38];
};

struct hknpWorld;

struct ProjectileArray
{
    void* data;
    uint32_t size;
    uint32_t capacity;
};

struct hknpProjectileGun : hknpFirstPersonGun
{
    int m_maxProjectiles;
    float m_reloadTime;
    float m_reload;
    uint8_t pad4c[4];
    ProjectileArray m_projectiles;
    hknpWorld* m_npWorld;

    hknpProjectileGun(hknpWorld* npWorld);
};

// src: PC_PDB_2019 0x141f8cad0
hknpProjectileGun::hknpProjectileGun(hknpWorld* npWorld)
{
    hknpFirstPersonGun_ctor(this);
    m_maxProjectiles = 5;
    m_reloadTime = 0.3f;
    vtable = hknpProjectileGun_vftable;
    m_reload = 0.0f;
    (&m_projectiles.capacity)[0] = 0x80000000u;
    m_projectiles.data = nullptr;
    (&m_projectiles.size)[0] = 0;
    m_npWorld = npWorld;
    void* signal = hknpWorld_getEventSignal(npWorld, 3);
    hkSignal2_subscribe_hknpProjectileGun(signal, this, hknpProjectileGun_onContactImpulseEvent, str_ProjectileGun);
}
}   // namespace ns_hknpProjectileGun_ctor_hknpWorld

// @f4 0x141f8cb50
namespace ns_hknpProjectileGun_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m50; // +0x50
    int m58; // +0x58
    unsigned int m5c; // +0x5c
};

extern unsigned char hknpProjectileGun_vftable[];
void hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag(void*);

void* hknpProjectileGun_ctor(Object* apArg1)
{
    hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag(apArg1);
    apArg1->m0 = hknpProjectileGun_vftable;
    apArg1->m5c = 0x80000000;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    return apArg1;
}
}   // namespace ns_hknpProjectileGun_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f8cb90
namespace ns_hknpProjectileGun_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern void* hknpProjectileGun_vftable;

void hknpProjectileGun_clearProjectiles(void* self);
void* hknpWorld_getEventSignal(void* handle, int type);
void hkSignal_unsubscribeAll(void* target, void* value);
void hknpFirstPersonGun_dtor(void* self);

struct ProjectileGun {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* data;
    uint32_t unk58;
    int32_t count;
    uint64_t unk60;
};

void hknpProjectileGun_dtor(ProjectileGun* self)
{
    self->vtable = &hknpProjectileGun_vftable;
    hknpProjectileGun_clearProjectiles(self);

    void* handle = reinterpret_cast<void*>(self->unk60);
    void* result = hknpWorld_getEventSignal(handle, 3);
    hkSignal_unsubscribeAll(result, self);

    int32_t count = self->count;
    self->unk58 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(self->data, bytes);
    }
    self->data = 0;
    self->count = static_cast<int32_t>(0x80000000u);

    hknpFirstPersonGun_dtor(self);
}
}   // namespace ns_hknpProjectileGun_dtor

// @f4 0x141f8cc20
namespace ns_hknpProjectileGun_stepGun {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hknpWorld;
class hkTransformf;

struct hknpBodyId
{
    uint32_t value;
};

class hknpProjectileGun
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058(float, hknpWorld*, hknpBodyId, const hkTransformf&, bool, bool);

    struct Data
    {
        uint8_t unknown008[0x40];
        float timeRemaining;
    };
    Data data;
};

void hknpProjectileGun_stepGun(hknpProjectileGun* object, float delta, hknpWorld* world, hknpBodyId body, const hkTransformf& transform, bool first, bool second)
{
    if (object->data.timeRemaining > 0.0f)
        object->data.timeRemaining -= delta;
    object->unknown058(delta, world, body, transform, first, second);
}
}   // namespace ns_hknpProjectileGun_stepGun

// @f4 0x141f8cc70
namespace ns_hknpProjectileGun_fireGun {
typedef void (*Callback0V)(void);

void hknpProjectileGun_fireGun(int64_t *argument1)
{
  if (*(float *)(argument1 + 9) <= 0.0) {
    *(uint32_t *)(argument1 + 9) = *(uint32_t *)((int64_t)argument1 + 0x44);
                     ((Callback0V)(*(uint64_t *)(*argument1 + 0x50)))();
    return;
  }
  return;
}
}   // namespace ns_hknpProjectileGun_fireGun

// @f4 0x141f8cc90
namespace ns_hknpProjectileGun_reset {
void hknpProjectileGun_clearProjectiles();

void hknpProjectileGun_reset(void)
{
    hknpProjectileGun_clearProjectiles();
    return;
}
}   // namespace ns_hknpProjectileGun_reset

// @f4 0x141f8cca0
namespace ns_hknpProjectileGun_onUpdate {
// src: PC_PDB_2019 0x141f8cca0
// hknpProjectileGun::onUpdate - Havok FirstPerson example gun update hook.
// The projectile gun is a subclass of hknpFirstPersonGun; only the three
// per-frame projectile passes are performed here.

class hknpWorld {
    unsigned __int64 m_unk00;
};

struct hknpBodyId {
    unsigned int m_index;
};

class hkTransformf {
    // hkRotationf m_rotation; hkVector4f m_translation;
};

class hknpProjectileGun {
protected:
    void updateProjectiles(float timeStep);
    void clearHitProjectiles();
    void removeDestroyedProjectiles();

public:
    virtual void onUpdate(float timeStep, hknpWorld* world, hknpBodyId characterBody,
                          const hkTransformf& viewTransform, bool fire, bool fireRmb);
};

void hknpProjectileGun::onUpdate(float timeStep, hknpWorld*, hknpBodyId,
                                 const hkTransformf&, bool, bool)
{
    updateProjectiles(timeStep);
    clearHitProjectiles();
    removeDestroyedProjectiles();
}
}   // namespace ns_hknpProjectileGun_onUpdate

// @f4 0x141f8ccd0
namespace ns_hknpProjectileGun_onContactImpulseEvent {
struct hknpEventHandlerInput;
struct hknpBodyId { unsigned int m_serialAndIndex; };

struct hknpEvent
{
	uint8_t unk00[8];
	hknpBodyId m_bodyIds[2];  // 08
};

class hknpWorld;

template <class T> struct hkArray { T* m_data; int m_size; int m_capacityAndFlags; };

class hknpProjectile
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void onHit(hknpWorld* world, const hknpEvent& event);  // 28
	uint8_t unk08[8];
	unsigned char m_flags;   // 10
	uint8_t pad11[3];
	hknpBodyId m_bodyId;     // 14
};

class hknpProjectileGun
{
public:
	void onContactImpulseEvent(const hknpEventHandlerInput& input, const hknpEvent& event);
	uint8_t unk00[0x50];
	hkArray<hknpProjectile*> m_projectiles;  // 50
	hknpWorld* m_world;                      // 60
};

// src: PC_PDB_2019 0x141f8ccd0
void hknpProjectileGun::onContactImpulseEvent(const hknpEventHandlerInput&, const hknpEvent& event)
{
	const hknpBodyId bodyIdA = event.m_bodyIds[0];
	const hknpBodyId bodyIdB = event.m_bodyIds[1];
	for (int i = m_projectiles.m_size - 1; i >= 0; i--) {
		hknpProjectile* projectile = m_projectiles.m_data[i];
		const unsigned int id = projectile->m_bodyId.m_serialAndIndex;
		if (!(projectile->m_flags & 1) && (id == bodyIdA.m_serialAndIndex || id == bodyIdB.m_serialAndIndex))
			projectile->onHit(m_world, event);
	}
}
}   // namespace ns_hknpProjectileGun_onContactImpulseEvent

// @f4 0x141f8cd60
namespace ns_hknpProjectileGun_clearProjectiles {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hknpWorld;

class hknpGunProjectile : public hkReferencedObject
{
public:
    void destroy(hknpWorld* world);
};

class hknpFirstPersonGun
{
public:
    virtual ~hknpFirstPersonGun();
    char pad[0x38];
};

class hknpProjectileGun : public hknpFirstPersonGun
{
public:
    void clearProjectiles();

    int m_maxProjectiles;
    float m_reloadTime;
    float m_reload;
    int pad4c;
    hknpGunProjectile** m_projectilesData;
    int m_projectilesSize;
    int m_projectilesCap;
    hknpWorld* m_npWorld;
};

// src: PC_PDB_2019 0x141f8cd60
void hknpProjectileGun::clearProjectiles()
{
    int n = m_projectilesSize;
    for (int i = 0; i < n; i++)
    {
        hknpGunProjectile* p = m_projectilesData[i];
        p->destroy(m_npWorld);
        p->removeReference();
    }
    m_projectilesSize = 0;
}
}   // namespace ns_hknpProjectileGun_clearProjectiles

// @f4 0x141f8ce10
namespace ns_hknpProjectileGun_destroyAgedProjectiles {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hknpWorld;
class hknpGunProjectile {
public:
    void destroy(hknpWorld* world);
    uint8_t m_pad[0x18];
    float m_destroyTime;   // 18
};
class hknpProjectileGun {
public:
    virtual ~hknpProjectileGun();
protected:
    virtual void destroyAgedProjectiles(float time);
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    hkArray<hknpGunProjectile*, hkContainerHeapAllocator> m_projectiles;   // 50
    hknpWorld* m_world;                                                     // 60
};

// src: PC_PDB_2019 0x141f8ce10
void hknpProjectileGun::destroyAgedProjectiles(float time) {
    int n = m_projectiles.getSize();
    for (int i = 0; i < n; i++) {
        hknpGunProjectile* p = m_projectiles[i];
        if (!(time >= p->m_destroyTime))
            p->destroy(m_world);
    }
}
}   // namespace ns_hknpProjectileGun_destroyAgedProjectiles

// @f4 0x141f8ce80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpProjectileGun_removeDestroyedProjectiles {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?removeDestroyedProjectiles@hknpProjectileGun@@IEAAXXZ
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/CharacterControl/Examples/FirstPerson/Guns/hknpProjectileGun.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBitFieldBase;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBlockStream;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> struct hkSignal1;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactImpulseEvent;
struct hknpContactSolverType;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
class hknpFirstPersonGun;
class hknpFirstPersonGunBulletListener;
class hknpGunProjectile;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpProjectileGun;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
struct hknpStepInput;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hknpFirstPersonGun : public hkReferencedObject
{
public:
	enum KeyboardKey {};
	enum Type {};
	hkEnum<hknpFirstPersonGun::Type,unsigned char> m_type;
	hkStringPtr m_name;
	hkEnum<hknpFirstPersonGun::KeyboardKey,unsigned char> m_keyboardKey;
	hkArray<hknpFirstPersonGunBulletListener *,hkContainerHeapAllocator> m_listeners;
	unsigned int m_collisionFilterInfo;
};
class hknpProjectileGun : public hknpFirstPersonGun
{
public:
protected:
	void removeDestroyedProjectiles();
public:
	int m_maxProjectiles;
	float m_reloadTime;
	float m_reload;
	hkArray<hknpGunProjectile *,hkContainerHeapAllocator> m_projectiles;
	hknpWorld* m_npWorld;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpGunProjectile : public hkReferencedObject
{
public:
	enum Flags {};
	hkFlags<hknpGunProjectile::Flags,unsigned char> m_flags;
	hknpBodyId m_bodyId;
	float m_existenceTime;
	hknpProjectileGun* m_gun;
};
struct hknpBodyIdBaseDiscriminant
{
};
// src: PC_PDB_2019 0x141f8ce80
void hknpProjectileGun::removeDestroyedProjectiles()
{
    int numProjectiles = m_projectiles.getSize();
    for (int i = 0; i < numProjectiles; i++)
    {
        hknpGunProjectile* projectile = m_projectiles[i];
        if (projectile->m_flags.get() & 1)
        {
            projectile->removeReference();
            m_projectiles.removeAt(i);
            numProjectiles--;
            i--;
        }
    }
}
}   // namespace ns_hknpProjectileGun_removeDestroyedProjectiles
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f8cf30
namespace ns_hknpProjectileGun_updateProjectiles {
struct StepItem;
struct StepContext;

void hknpGunProjectile_update(StepItem* item, StepContext* context, float deltaTime);

// Owner of a list of items stepped together with a shared context.
struct StepGroup
{
    uint8_t header[0x50];
    StepItem** items;      // 0x50
    int itemCount;         // 0x58
    int itemCapacity;      // 0x5c
    StepContext* context;  // 0x60

    void hknpProjectileGun_updateProjectiles(float deltaTime);
};

// Steps every item by the elapsed time.
void StepGroup::hknpProjectileGun_updateProjectiles(float deltaTime)
{
    int count = itemCount;
    for (int i = 0; i < count; ++i)
        hknpGunProjectile_update(items[i], context, deltaTime);
}
}   // namespace ns_hknpProjectileGun_updateProjectiles

// @f4 0x141f8cfa0
namespace ns_hknpProjectileGun_clearHitProjectiles {
// Clears bit 1 of the flags (+0x10) of every operator in the object's list (+0x50, count at +0x58).
void hknpProjectileGun_clearHitProjectiles(const char* object)
{
    int64_t count = *reinterpret_cast<const int*>(object + 0x58);
    for (int64_t i = 0; i < count; ++i) {
        char* item = (*reinterpret_cast<char* const* const*>(object + 0x50))[i];
        item[0x10] &= ~2;
    }
}
}   // namespace ns_hknpProjectileGun_clearHitProjectiles

// @f4 0x141f8cfd0
namespace ns_hknpProjectileGun_getFirstActiveProjectile {
// Returns the first operator in the object's list (+0x50, count at +0x58) that is not disabled (bit 0 of +0x10), or null.
char* hknpProjectileGun_getFirstActiveProjectile(const char* object)
{
    int64_t count = *reinterpret_cast<const int*>(object + 0x58);
    for (int64_t i = 0; i < count; ++i) {
        char* item = (*reinterpret_cast<char* const* const*>(object + 0x50))[i];
        if (!(item[0x10] & 1)) {
            return item;
        }
    }
    return 0;
}
}   // namespace ns_hknpProjectileGun_getFirstActiveProjectile

// @f4 0x141f8d010
namespace ns_hknpProjectileGun_addProjectile {
typedef volatile long hkAtomicCount;

class hkReferencedObject {
public:
    __forceinline void addReference() {
        if (memSize != 0) {
            long old;
            long next;
            do {
                old = memSizeAndRefCount;
                next = ((old + 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, next, old) != old);
        }
    }

    void* vtable;
    union {
        hkAtomicCount memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
struct hkArray {
    __forceinline void pushBack(const T& value);

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkContainerHeapAllocator* allocator, void* array, int32_t elementSize);

template <class T>
__forceinline void hkArray<T>::pushBack(const T& value) {
    if (size == (capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(T));
    }
    data[size] = value;
    ++size;
}

struct hkpWorld;
void hknpGunProjectile_addToWorld(hkReferencedObject* object, hkpWorld* world);

struct hkObjectList {
    void hknpProjectileGun_addProjectile(hkpWorld* world, hkReferencedObject* object);

    uint8_t unk00[0x50];
    hkArray<hkReferencedObject*> objects;
};

// Adds a reference to object, stores it and registers it with the world.
void hkObjectList::hknpProjectileGun_addProjectile(hkpWorld* world, hkReferencedObject* object) {
    object->addReference();
    objects.pushBack(object);
    hknpGunProjectile_addToWorld(object, world);
}
}   // namespace ns_hknpProjectileGun_addProjectile

// @f4 0x141f8d120
namespace ns_hkSignal2_subscribe_hknpProjectileGun {
// hkSignal2_subscribe_hknpProjectileGun: subscribes a member function of a hknpProjectileGun to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe_hknpProjectileGun(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

struct hknpEventHandlerInput;
struct hknpEvent;

// src: RTTI (class name)
class __single_inheritance hknpProjectileGun;

typedef hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> SignalType;
typedef void (hknpProjectileGun::*SlotMethod)(const hknpEventHandlerInput&, const hknpEvent&);

template SignalType::Slot* SignalType::hkSignal2_subscribe_hknpProjectileGun<hknpProjectileGun, SlotMethod>(hknpProjectileGun* object, SlotMethod method, const char* name);
}   // namespace ns_hkSignal2_subscribe_hknpProjectileGun

// @f4 0x141f8d250
namespace ns_hkArray_hknpGunProjectile_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hknpGunProjectile_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hknpGunProjectile_hkContainerHeapAllocator_dtor

// @f4 0x141f8d2c0
namespace ns_hkSignal2_MemberSlot_operator_new_hknpProjectileGun {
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_hknpProjectileGun()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hknpProjectileGun

// @f4 0x141f8d2f0
namespace ns_hkSignal2_MemberSlot_operator_delete_hknpProjectileGun {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_hknpProjectileGun(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hknpProjectileGun

// @f4 0x141f8d330
namespace ns_hknpGunProjectile_operator_delete {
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
void hknpGunProjectile_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpGunProjectile_operator_delete

// @f4 0x141f8d380
namespace ns_hknpProjectileGun_operator_delete {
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
void hknpProjectileGun_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpProjectileGun_operator_delete

// @f4 0x141f8d3f0
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpProjectileGun {
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t tlsIndex);

// Index of the thread-local slot that holds the per-thread memory state.
extern uint32_t hkMemoryRouter_s_memoryRouter;

// Vtable of the slot type.
extern uint8_t hkSlot_vftable;

// Allocator interface: slots 0 and 1 are not called here.
struct hkMemoryAllocator {
    virtual void Reserved0() = 0;
    virtual void* BlockAlloc(int numBytes) = 0;
    virtual void BlockFree(void* ptr, int numBytes) = 0;
};

// Per-thread memory state; the allocator sits at offset 0x58.
struct hkThreadMemoryState {
    uint8_t reserved[0x58];
    hkMemoryAllocator* allocator;
};

struct hkSlot {
    void* vtable;
};

hkSlot* hkSignal2_MemberSlot_scalar_deleting_dtor_hknpEventHandlerInput(hkSlot* self, uint8_t freeMemory)
{
    self->vtable = &hkSlot_vftable;
    if (freeMemory & 1) {
        hkThreadMemoryState* state = (hkThreadMemoryState*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        state->allocator->BlockFree(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpProjectileGun

// @f4 0x141f8d430
namespace ns_hknpGunProjectile_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpGunProjectile_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpGunProjectile_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpGunProjectile_scalar_deleting_dtor

// @f4 0x141f8d490
namespace ns_hknpProjectileGun_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpProjectileGun_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpProjectileGun_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x68 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpProjectileGun_scalar_deleting_dtor

// @f4 0x141f8d4f0
namespace ns_hkArrayBase_hknpGunProjectile_clearAndDeallocate {
typedef void* Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hknpGunProjectile_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hknpGunProjectile_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hknpGunProjectile_clearAndDeallocate

// @f4 0x141f8d550
namespace ns_hkArrayBase_hknpGunProjectile_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hknpGunProjectile_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hknpGunProjectile_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_hknpGunProjectile_pushBack

// @f4 0x141f8d5b0
namespace ns_hkSignal2_MemberSlot_call_hknpProjectileGun {
struct Object
{
    void hkSignal2_MemberSlot_call_hknpProjectileGun();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal2_MemberSlot_call_hknpProjectileGun()
{
    callback(context);
}
}   // namespace ns_hkSignal2_MemberSlot_call_hknpProjectileGun

// @f4 0x141f8d5c0
namespace ns_hkArrayBase_hknpGunProjectile_clear {
// src: REASONED sets the field to the observed constant.
void hkArrayBase_hknpGunProjectile_clear(uint32_t* fields) {
    fields[2] = 0x0;
}
}   // namespace ns_hkArrayBase_hknpGunProjectile_clear

// @f4 0x141f8d5d0
namespace ns_hkArray_hknpGunProjectile_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hknpGunProjectile_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hknpGunProjectile_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141f8d6b0
namespace ns_hkSignal2_MemberSlot_matchMethod_hknpProjectileGun {
int hkSignal2_MemberSlot_matchMethod_hknpProjectileGun(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_hknpProjectileGun

// @f4 0x141f8d6d0
namespace ns_hknpProjectileGun_onGunFired {
// Empty stub: returns immediately without touching any state.
void hknpProjectileGun_onGunFired() {
}
}   // namespace ns_hknpProjectileGun_onGunFired

// @f4 0x141f8d6e0
namespace ns_hknpGunProjectile_onHit {
struct Obj { char pad[16]; unsigned char f; void hknpGunProjectile_onHit(void*, const void*); };
void Obj::hknpGunProjectile_onHit(void*, const void*) { f |= 2; }
}   // namespace ns_hknpGunProjectile_onHit

// @f4 0x141f8d6f0
namespace ns_hknpGunProjectile_onUpdate {
// Empty stub: returns immediately without touching any state.
void hknpGunProjectile_onUpdate() {
}
}   // namespace ns_hknpGunProjectile_onUpdate

// @f4 0x141f8d700
namespace ns_hkFlags_hknpGunProjectile_Flags_unsigned_char_orWith {
// Sets the given bits in a flags byte.
void hkFlags_hknpGunProjectile_Flags_unsigned_char_orWith(unsigned char *flags, unsigned char bits)
{
    *flags |= bits;
}
}   // namespace ns_hkFlags_hknpGunProjectile_Flags_unsigned_char_orWith

// @f4 0x141f8d710
namespace ns_hkArray_hknpGunProjectile_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hknpGunProjectile_hkContainerHeapAllocator_pushBack
