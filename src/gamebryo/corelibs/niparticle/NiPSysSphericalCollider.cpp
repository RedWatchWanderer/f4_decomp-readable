// Functions of gamebryo/corelibs/niparticle/NiPSysSphericalCollider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141c79bc0
namespace ns_NiPSysSphericalCollider_CopyMembers {
struct CloneContext;

struct PhysicsObject {
    uint64_t objectState[9];
    uint32_t shapeFlags;

    void NiPSysCollider_CopyMembers(PhysicsObject* target, CloneContext* context) const;
    void NiPSysSphericalCollider_CopyMembers(PhysicsObject* target, CloneContext* context) const;
};

void PhysicsObject::NiPSysSphericalCollider_CopyMembers(PhysicsObject* target, CloneContext* context) const
{
    NiPSysCollider_CopyMembers(target, context);
    target->shapeFlags = shapeFlags;
}
}   // namespace ns_NiPSysSphericalCollider_CopyMembers

// @f4 0x141c79bf0
namespace ns_NiPSysSphericalCollider_LoadBinary {
// NiPSysSphericalCollider::LoadBinary (vtable slot 27): loads the base
// collider data and the collider object link, then the radius (10.0.1.19 and up).

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary_NiStream(NiPoint3* point, NiStream* stream);
struct NiPSysSphericalCollider
{
	char pad00[0x48];
	float radius;  // +0x48
};

void NiPSysCollider_LoadBinary(NiPSysSphericalCollider* self, NiStream* stream);

void NiPSysSphericalCollider_LoadBinary(NiPSysSphericalCollider* self, NiStream* stream)
{
	NiPSysCollider_LoadBinary(self, stream);
	NiStream_ReadLinkID(stream);
	if (stream->fileVersion >= 0x0A000113)
		StreamRead(stream, &self->radius, 4);
}
}   // namespace ns_NiPSysSphericalCollider_LoadBinary

// @f4 0x141c79c50
namespace ns_NiPSysSphericalCollider_LinkObject {
struct Stream{void* NiStream_GetObjectFromLinkID();};struct Controller{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* target;void NiPSysCollider_LinkObject(Stream*);void NiPSysSphericalCollider_LinkObject(Stream*);};void Controller::NiPSysSphericalCollider_LinkObject(Stream* stream){NiPSysCollider_LinkObject(stream);target=stream->NiStream_GetObjectFromLinkID();}
}   // namespace ns_NiPSysSphericalCollider_LinkObject

// @f4 0x141c79c90
namespace ns_NiPSysSphericalCollider_RegisterStreamables {
void NiPSysCollider_RegisterStreamables();

void NiPSysSphericalCollider_RegisterStreamables(void)
{
    NiPSysCollider_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysSphericalCollider_RegisterStreamables

// @f4 0x141c79ca0
namespace ns_NiPSysSphericalCollider_SaveBinary {
extern "C" void NiPSysCollider_SaveBinary(void* self);

struct Cls {
    uint8_t unk00[0x40];
    void* unk40;
    uint8_t unk48[0x358];
};

extern "C" void NiPSysSphericalCollider_SaveBinary(Cls* self, void* arg)
{
    NiPSysCollider_SaveBinary(self);
    void** vtbl = *reinterpret_cast<void***>(arg);
    typedef void (*Fn58)(void*, void*);
    reinterpret_cast<Fn58>(vtbl[0x58 / 8])(arg, self->unk40);
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 0x3a0);
    void** vtbl2 = *reinterpret_cast<void***>(rbx);
    typedef uint64_t (*Fn30)(void*, void*, uint32_t);
    uint64_t result = reinterpret_cast<Fn30>(vtbl2[0x30 / 8])(rbx, reinterpret_cast<uint8_t*>(self) + 0x48, 4);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 8) += result;
}
}   // namespace ns_NiPSysSphericalCollider_SaveBinary

// @f4 0x141c79d80
namespace ns_NiPSysSphericalCollider_CreateObject {
extern __declspec(thread) int32_t etMemContextS_2;
extern char     MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
	static MemoryManager& GetSingleton() throw()
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
	}
	void* Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned) throw();

protected:
	static void UpdateInitState(char* a_instance, uint32_t* a_state) throw();
};

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS_2) { etMemContextS_2 = a_context; }
	void Restore() { etMemContextS_2 = saved; }
	int32_t saved;
};

extern const float real_3f800000;  // 1.0f

class NiObject;
struct NiPSysSpawnModifier;
struct NiAVObject;
struct NiPSysSphericalCollider;

NiPSysSphericalCollider* InitializeSphericalCollider(NiPSysSphericalCollider* apCollider, float afBounce, bool abSpawnOnCollide, bool abDieOnCollide, NiPSysSpawnModifier* apSpawn, NiAVObject* apObj, float afRadius) throw();

struct NiPSysSphericalColliderFactory
{
	static NiObject* CreateObject();
};

// src: PC_PDB_2019 0x141c79d80 (NiPSysSphericalCollider::CreateObject)
NiObject* NiPSysSphericalColliderFactory::CreateObject()
{
	AllocContext context(62);
	void* mem = MemoryManager::GetSingleton().Allocate(0xE0, 0, false);
	NiObject* result = mem ? reinterpret_cast<NiObject*>(InitializeSphericalCollider(static_cast<NiPSysSphericalCollider*>(mem), real_3f800000, false, false, 0, 0, real_3f800000)) : 0;
	context.Restore();
	return result;
}
}   // namespace ns_NiPSysSphericalCollider_CreateObject

// @f4 0x141c79e50
namespace ns_NiPSysSphericalCollider_ctor {
struct ColliderPoint {
  float x, y, z;
  ColliderPoint &operator=(const ColliderPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct ColliderRow {
  float x, y, z, w;
  void set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  ColliderRow &operator=(const ColliderRow &p) {
    set(p.x, p.y, p.z, p.w);
    return *this;
  }
};
struct ColliderRotation {
  ColliderRow rows[3];
};
struct ColliderTransform {
  ColliderRotation rotation;
  ColliderPoint translation;
  float scale;
};
struct NiAVObject;
struct NiPSysSpawnModifier;
struct ColliderRefObject {
  const void *methods;
  unsigned refCount;
};
struct NiPSysCollider : ColliderRefObject {
  float restitution;
  bool spawnOnCollide, dieOnCollide;
  NiPSysSpawnModifier *spawnModifier;
  ColliderPoint previousPosition;
  float collisionTime;
  void *manager;
  NiPSysCollider *next;
};
struct NiPSysSphericalCollider : NiPSysCollider {
  NiAVObject *colliderObject;
  float radius, radiusSquared, worldRadius;
  ColliderPoint center;
  ColliderTransform previous, current;
};
extern const ColliderPoint NiPoint3_ZERO_2;
extern const ColliderRotation NiMatrix3_ZERO;
extern const void *const NiPSysSphericalCollider_vftable[];
extern void NiPSysCollider_ctor(NiPSysCollider *, float, bool, bool,
                          NiPSysSpawnModifier *);
// src: RTTI identifies the spherical particle collider vtable.
NiPSysSphericalCollider *
InitializeSphericalCollider(NiPSysSphericalCollider *sphere, float bounce,
                            bool spawn, bool die, NiPSysSpawnModifier *modifier,
                            NiAVObject *object, float radius) {
  NiPSysCollider_ctor(sphere, bounce, spawn, die, modifier);
  sphere->methods = NiPSysSphericalCollider_vftable;
  sphere->colliderObject = object;
  sphere->radius = 1.0f;
  sphere->radiusSquared = 0.0f;
  sphere->worldRadius = 1.0f;
  sphere->center = NiPoint3_ZERO_2;
  sphere->previous.scale = 1.0f;
  sphere->current.scale = 1.0f;
  if (radius >= 0.0f)
    sphere->radius = radius;
  ColliderPoint invalid = {-FLT_MAX, -FLT_MAX, -FLT_MAX};
  sphere->previous.translation = sphere->current.translation = invalid;
  sphere->previous.rotation = sphere->current.rotation = NiMatrix3_ZERO;
  sphere->previous.scale = sphere->current.scale = -FLT_MAX;
  return sphere;
}
}   // namespace ns_NiPSysSphericalCollider_ctor

// @f4 0x141c7ab10
namespace ns_NiPSysSphericalCollider_ProcessClone {
// ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
void NiPSysCollider_ProcessClone(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct Owner {
    char pad00[0x40];
    NiObject* field;   // +0x40
};

void NiPSysSphericalCollider_ProcessClone(Owner* self, NiCloningProcess* cloning)
{
    NiPSysCollider_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    Owner* dest = (Owner*)clone;
    if (self->field) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->field, fieldClone);
        dest->field = cloned ? fieldClone : self->field;
    }
}
}   // namespace ns_NiPSysSphericalCollider_ProcessClone

// @f4 0x141c7ac20
namespace ns_CreateNS_NiPSysSphericalCollider_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysSphericalCollider_CreateObject();

void CreateNS_NiPSysSphericalCollider_Create(void)
{
    NiPSysSphericalCollider_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysSphericalCollider_Create

// @f4 0x141c7ac30
namespace ns_NiPSysSphericalCollider_dtor {
extern "C" void* NiRefObject_vftable;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct NiRefObject {
    void* vtable;
    uint32_t refCount;
    uint32_t pad0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

extern "C" void NiPSysSphericalCollider_dtor(NiRefObject* self)
{
    RefCounted* obj = static_cast<RefCounted*>(self->unk38);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(obj);
        }
    }
    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_NiPSysSphericalCollider_dtor

// @f4 0x141c7ac70
namespace ns_NiPSysSphericalCollider_scalar_deleting_dtor {
// Base of the reference-counted Gamebryo objects: slot 0 destructor, slot 1 DeleteThis.
struct NiRefCountedTarget
{
    virtual ~NiRefCountedTarget();
    virtual void DeleteThis();
    long refCount;
};

class HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

extern const void* NiRefObject_vftable[];
extern long NiRefObject_ms_uiObjects;

// NiPSysSphericalCollider  // src: RTTI
struct NiPSysSphericalCollider
{
    const void* const* vtable;
    long refCount;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiRefCountedTarget* unk38;

    NiPSysSphericalCollider* NiPSysSphericalCollider_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: drops the held object, falls back to the NiRefObject state, then frees the block when asked.
NiPSysSphericalCollider* NiPSysSphericalCollider::NiPSysSphericalCollider_scalar_deleting_dtor(uint32_t flags)
{
    NiRefCountedTarget* held = unk38;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        held->DeleteThis();
    vtable = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_NiPSysSphericalCollider_scalar_deleting_dtor

// @f4 0x141c7acf0
namespace ns_NiPSysSphericalCollider_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysSphericalCollider_ms_RTTI;

class NiPSysSphericalCollider {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysSphericalCollider::GetRTTI() const
{
    return &NiPSysSphericalCollider_ms_RTTI;
}
}   // namespace ns_NiPSysSphericalCollider_GetRTTI

// @f4 0x141c7ad00
namespace ns_NiPSysSphericalCollider_SetRadius {
struct Object {
    char unk00[0x48];
    float value;  // 48
};

// src: reasoned; stores the value unless it is negative. Name unknown.
void NiPSysSphericalCollider_SetRadius(Object* object, float value)
{
    if (value >= 0.0f) {
        object->value = value;
    }
}
}   // namespace ns_NiPSysSphericalCollider_SetRadius

// @f4 0x142af3da0
namespace ns_init_NiPSysSphericalCollider_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysSphericalCollider_ms_RTTI;
extern TypeInfo NiPSysCollider_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysSphericalCollider type by name.  src: STRING "NiPSysSphericalCollider"
void init_NiPSysSphericalCollider_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysSphericalCollider_ms_RTTI, "NiPSysSphericalCollider", &NiPSysCollider_ms_RTTI);
}
}   // namespace ns_init_NiPSysSphericalCollider_ms_RTTI
