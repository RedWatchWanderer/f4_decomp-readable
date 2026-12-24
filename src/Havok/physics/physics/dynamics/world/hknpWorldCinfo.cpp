// Functions of Havok/physics/physics/dynamics/world/hknpWorldCinfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1416a4190
namespace ns_hknpWorldCinfo_operator_assign {
// src: PC_PDB_2019 0x1416a4190

class hknpMaterialLibrary : public hkReferencedObject {};
class hknpMotionPropertiesLibrary : public hkReferencedObject {};
class hknpBodyQualityLibrary : public hkReferencedObject {};
class hknpBroadPhaseConfig : public hkReferencedObject {};
class hknpCollisionFilter : public hkReferencedObject {};
class hknpShapeTagCodec : public hkReferencedObject {};

class hknpWorldCinfo {
public:
  void operator=(const hknpWorldCinfo& other);

  char pad00[0x38];
  hkRefPtr<hknpMaterialLibrary> m_materialLibrary;                  // 0x38
  hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;  // 0x40
  hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;                // 0x48
  char pad50[0xa0 - 0x50];
  hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;                // 0xA0
  hkRefPtr<hknpCollisionFilter> m_collisionFilter;                  // 0xA8
  hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;                      // 0xB0
  char padb8[0x100 - 0xb8];
};

void hknpWorldCinfo::operator=(const hknpWorldCinfo& other) {
  m_materialLibrary = other.m_materialLibrary;
  m_motionPropertiesLibrary = other.m_motionPropertiesLibrary;
  m_qualityLibrary = other.m_qualityLibrary;
  m_broadPhaseConfig = other.m_broadPhaseConfig;
  m_collisionFilter = other.m_collisionFilter;
  m_shapeTagCodec = other.m_shapeTagCodec;
  hkString::memCpy16(this, &other, sizeof(hknpWorldCinfo) >> 4);
}
}   // namespace ns_hknpWorldCinfo_operator_assign

// @f4 0x1416a44e0
namespace ns_hknpWorldCinfo_setBroadPhaseSize {
struct hknpWorldCinfo {
    __m128 kPad00[8];
    __m128 kBroadPhaseMin;
    __m128 kBroadPhaseMax;

    void setBroadPhaseSize(float afSide);
};

// src: PC_PDB_2019 0x1416a44e0
void hknpWorldCinfo::setBroadPhaseSize(float afSide)
{
    float fHalf = afSide * 0.5f;
    float fNegHalf = -fHalf;
    kBroadPhaseMin = _mm_setr_ps(fNegHalf, fNegHalf, fNegHalf, 0.0f);
    kBroadPhaseMax = _mm_setr_ps(fHalf, fHalf, fHalf, 0.0f);
}
}   // namespace ns_hknpWorldCinfo_setBroadPhaseSize

// @f4 0x1416a4540
namespace ns_hknpWorldCinfo_setSolverType {
struct QualitySettings
{
    uint8_t unk00[0xc4];
    float unkC4;
    float unkC8;
    int32_t unkCC;
};

void hknpWorldCinfo_setSolverType(QualitySettings* settings, int level)
{
    switch (level - 1)
    {
    case 0:
        settings->unkC4 = 0.3f;
        settings->unkC8 = 0.9f;
        settings->unkCC = 2;
        return;
    case 1:
        settings->unkC4 = 0.6f;
        settings->unkC8 = 1.0f;
        settings->unkCC = 2;
        return;
    case 2:
        settings->unkCC = 2;
        settings->unkC4 = 0.9f;
        settings->unkC8 = 1.1f;
        return;
    case 3:
        settings->unkC4 = 0.3f;
        settings->unkC8 = 0.9f;
        settings->unkCC = 4;
        return;
    case 4:
        settings->unkC4 = 0.6f;
        settings->unkC8 = 1.0f;
        settings->unkCC = 4;
        return;
    case 5:
        settings->unkCC = 4;
        settings->unkC4 = 0.9f;
        settings->unkC8 = 1.1f;
        return;
    case 6:
        settings->unkC4 = 0.3f;
        settings->unkC8 = 0.9f;
        settings->unkCC = 8;
        return;
    case 7:
        settings->unkC4 = 0.6f;
        settings->unkC8 = 1.0f;
        settings->unkCC = 8;
        return;
    case 8:
        settings->unkCC = 8;
        settings->unkC4 = 0.9f;
        settings->unkC8 = 1.1f;
        return;
    }
}
}   // namespace ns_hknpWorldCinfo_setSolverType

// @f4 0x1416a4680
namespace ns_hkRefPtr_hknpBodyQualityLibrary_ctor {
void* hkRefPtr_hknpBodyQualityLibrary_ctor(void* value)
{
    return value;
}
}   // namespace ns_hkRefPtr_hknpBodyQualityLibrary_ctor

// @f4 0x1416a4690
namespace ns_hkRefPtr_hknpBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag {
void* hkRefPtr_hknpBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(void* value)
{
    return value;
}
}   // namespace ns_hkRefPtr_hknpBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag

// @f4 0x1416a46a0
namespace ns_hkRefPtr_hknpBroadPhaseConfig_ctor_void {
struct Pointer {
    void* ptr;
};

Pointer* hkRefPtr_hknpBroadPhaseConfig_ctor_void(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_hkRefPtr_hknpBroadPhaseConfig_ctor_void

// @f4 0x1416a46b0
namespace ns_hkRefPtr_hknpCollisionFilter_ctor_hkFinishLoadedObjectFlag {
void* hkRefPtr_hknpCollisionFilter_ctor_hkFinishLoadedObjectFlag(void* value)
{
    return value;
}
}   // namespace ns_hkRefPtr_hknpCollisionFilter_ctor_hkFinishLoadedObjectFlag

// @f4 0x1416a46c0
namespace ns_hkRefPtr_hknpCollisionFilter_ctor_void {
struct Pointer {
    void* ptr;
};

Pointer* hkRefPtr_hknpCollisionFilter_ctor_void(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_hkRefPtr_hknpCollisionFilter_ctor_void

// @f4 0x1416a46d0
namespace ns_hkRefPtr_hknpMaterialLibrary_ctor {
void* hkRefPtr_hknpMaterialLibrary_ctor(void* value)
{
    return value;
}
}   // namespace ns_hkRefPtr_hknpMaterialLibrary_ctor

// @f4 0x1416a46e0
namespace ns_hkRefPtr_hknpMotionPropertiesLibrary_ctor {
void* hkRefPtr_hknpMotionPropertiesLibrary_ctor(void* value)
{
    return value;
}
}   // namespace ns_hkRefPtr_hknpMotionPropertiesLibrary_ctor

// @f4 0x1416a46f0
namespace ns_hkRefPtr_hknpShapeTagCodec_ctor {
void* hkRefPtr_hknpShapeTagCodec_ctor(void* value)
{
    return value;
}
}   // namespace ns_hkRefPtr_hknpShapeTagCodec_ctor

// @f4 0x1416a4700
namespace ns_hkRefPtr_hknpBroadPhaseConfig_dtor_hknpWorldCinfo {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpBroadPhaseConfig_dtor_hknpWorldCinfo

// @f4 0x1416a4760
namespace ns_hkRefPtr_hknpCollisionFilter_dtor_hknpWorldCinfo {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpCollisionFilter_dtor_hknpWorldCinfo

// @f4 0x1416a47e0
namespace ns_hkRefPtr_hknpBodyQualityLibrary_operator_assign_hknpBodyQualityLibrary {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hknpBodyQualityLibrary_operator_assign_hknpBodyQualityLibrary(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpBodyQualityLibrary_operator_assign_hknpBodyQualityLibrary

// @f4 0x1416a4870
namespace ns_hkRefPtr_hknpBroadPhaseConfig_operator_assign_hkRefPtr_hknpBroadPhaseConfig {
struct RefCountedObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t flags;
};

static inline void IncRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
}

static inline uint16_t DecRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    return (uint16_t)newValue;
}

struct RefPtr {
    RefCountedObject* object;
};

void hkRefPtr_hknpBroadPhaseConfig_operator_assign_hkRefPtr_hknpBroadPhaseConfig(RefPtr* self, RefPtr* other)
{
    RefCountedObject* incoming = other->object;
    if (incoming && incoming->flags) {
        IncRef(incoming);
    }
    RefCountedObject* old = self->object;
    if (old && old->flags) {
        if (DecRef(old) == 0) {
            old->DeleteThis();
        }
    }
    self->object = other->object;
}
}   // namespace ns_hkRefPtr_hknpBroadPhaseConfig_operator_assign_hkRefPtr_hknpBroadPhaseConfig

// @f4 0x1416a4910
namespace ns_hkRefPtr_hknpBroadPhaseConfig_operator_assign_hknpWorldCinfo {
// Assigns a_object to this counted pointer: adds a reference to the new object and drops one from the old object
// (the count is the low 16 bits of the dword at +0x08, changed atomically; only objects whose upper half is set are
// counted), destroying the old one through virtual 0x18 when its count reaches zero.

class CountedObject
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Destroy();  // 18

	union
	{
		long countAndFlags;  // 08
		struct
		{
			uint16_t count;  // 08
			uint16_t flags;  // 0A
		};
	};
};

struct CountedPointer
{
	void hkRefPtr_hknpBroadPhaseConfig_operator_assign_hknpBroadPhaseConfig(CountedObject* a_object);

	CountedObject* ptr;  // 00
};

void CountedPointer::hkRefPtr_hknpBroadPhaseConfig_operator_assign_hknpBroadPhaseConfig(CountedObject* a_object)
{
	if (a_object && a_object->flags) {
		long expected;
		long desired;
		do {
			expected = a_object->countAndFlags;
			desired = (((expected + 1) ^ expected) & 0xFFFF) ^ expected;
		} while (_InterlockedCompareExchange(&a_object->countAndFlags, desired, expected) != expected);
	}
	CountedObject* old = ptr;
	if (old && old->flags) {
		long expected;
		long desired;
		do {
			expected = old->countAndFlags;
			desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
		} while (_InterlockedCompareExchange(&old->countAndFlags, desired, expected) != expected);
		if ((desired & 0xFFFF) == 0)
			old->Destroy();
	}
	ptr = a_object;
}
}   // namespace ns_hkRefPtr_hknpBroadPhaseConfig_operator_assign_hknpWorldCinfo

// @f4 0x1416a49a0
namespace ns_hkRefPtr_hknpCollisionFilter_operator_assign_hkRefPtr_hknpCollisionFilter {
// Object with a 16-bit reference count packed next to a 16-bit owner count in one 32-bit word.
class PackedRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;    // 0x08
    uint16_t ownerCount;  // 0x0a

    void AddRef()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    }

    void Release()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            DeleteThis();
    }
};

// Smart pointer to a packed-count object.
struct PackedRefPointer
{
    PackedRefObject* object;

    void hkRefPtr_hknpCollisionFilter_operator_assign_hkRefPtr_hknpCollisionFilter(const PackedRefPointer& other);
};

// Copies the other pointer, taking a reference on the new object before dropping the old one.
void PackedRefPointer::hkRefPtr_hknpCollisionFilter_operator_assign_hkRefPtr_hknpCollisionFilter(const PackedRefPointer& other)
{
    PackedRefObject* newObject = other.object;
    if (newObject && newObject->ownerCount)
        newObject->AddRef();
    PackedRefObject* oldObject = object;
    if (oldObject && oldObject->ownerCount)
        oldObject->Release();
    object = other.object;
}
}   // namespace ns_hkRefPtr_hknpCollisionFilter_operator_assign_hkRefPtr_hknpCollisionFilter

// @f4 0x1416a4a40
namespace ns_hkRefPtr_hknpMaterialLibrary_operator_assign_hknpMaterialLibrary {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hknpMaterialLibrary_operator_assign_hknpMaterialLibrary(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpMaterialLibrary_operator_assign_hknpMaterialLibrary

// @f4 0x1416a4ad0
namespace ns_hkRefPtr_hknpMotionPropertiesLibrary_operator_assign_hknpMotionPropertiesLibrary {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hknpMotionPropertiesLibrary_operator_assign_hknpMotionPropertiesLibrary(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpMotionPropertiesLibrary_operator_assign_hknpMotionPropertiesLibrary
