// Functions of Havok/physics/physics/dynamics/motion/hknpMotionPropertiesLibrary in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include <stdlib.h>

// @f4 0x1416e8040
namespace ns_hkSignal1_hknpMotionPropertiesId_fire {
struct Arg { uint16_t v; };

struct SignalSlot {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot() {}
    virtual void pad1() = 0;
    virtual void Call(Arg arg) = 0;
};

struct Signal {
    uintptr_t slots;

    void Fire(Arg arg);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x1416e8040
void Signal::Fire(Arg arg) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot* cur = reinterpret_cast<SignalSlot*>(slots & ~3ull);
    while (cur) {
        SignalSlot* next = reinterpret_cast<SignalSlot*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace ns_hkSignal1_hknpMotionPropertiesId_fire

// @f4 0x1416e8130
namespace ns_hkArrayBase_hkFreeListArrayElement_hknpMotionProperties_reserveExactly {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_hkFreeListArrayElement_hknpMotionProperties_reserveExactly(hkArray8* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, alloc, self, numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkFreeListArrayElement_hknpMotionProperties_reserveExactly

// @f4 0x1416e8180
namespace ns_hkFreeListArray_allocate_hknpMotionProperties {
// src: PC_PDB_2019 0x1416e8180 (types)
struct hknpMotionPropertiesIdBaseDiscriminant
{
};

template <class T, T INVALID, class Discriminant>
struct hkHandle
{
    hkHandle() {}
    explicit hkHandle(int value) { m_value = static_cast<T>(value); }
    T value() const { return m_value; }

    T m_value;
};

struct hknpMotionPropertiesId : hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
    hknpMotionPropertiesId() {}
    explicit hknpMotionPropertiesId(int index) : hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>(index) {}
};

class __declspec(align(16)) hknpMotionProperties
{
public:
    struct FreeListArrayOperations;

    unsigned int m_isExclusive;                         // 00
    unsigned int m_flags;                               // 04
    float m_gravityFactor;                              // 08
    float m_timeFactor;                                 // 0C
    float m_maxLinearSpeed;                             // 10
    float m_maxAngularSpeed;                            // 14
    float m_linearDamping;                              // 18
    float m_angularDamping;                             // 1C
    float m_solverStabilizationSpeedThreshold;          // 20
    float m_solverStabilizationSpeedReduction;          // 24
    float m_maxDistSqrd;                                // 28
    float m_maxRotSqrd;                                 // 2C
    float m_invBlockSize;                               // 30
    short m_pathingUpperThreshold;                      // 34
    short m_pathingLowerThreshold;                      // 36
    unsigned char m_numDeactivationFrequencyPasses;     // 38
    unsigned char m_deactivationVelocityScaleSquare;    // 39
    unsigned char m_minimumPathingVelocityScaleSquare;  // 3A
    unsigned char m_spikingVelocityScaleThresholdSquared;   // 3B
    unsigned char m_minimumSpikingVelocityScaleSquared; // 3C
};

struct hknpMotionProperties::FreeListArrayOperations
{
};

template <class T>
struct hkFreeListArrayElement
{
    T m_value;
};

struct hkContainerHeapAllocator
{
};

template <class T, class Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Id, int GROWTH, class Operations>
struct hkFreeListArray
{
    hkArray<hkFreeListArrayElement<T>, hkContainerHeapAllocator> m_elements;   // 00
    int m_firstFree;                                                            // 10

    void grow(int growth);
    Id allocate(const T& valueToCopy);
};

// src: PC_PDB_2019 0x1416e8180
template <>
hknpMotionPropertiesId hkFreeListArray<hknpMotionProperties, hknpMotionPropertiesId, 8, hknpMotionProperties::FreeListArrayOperations>::allocate(const hknpMotionProperties& valueToCopy)
{
    if (m_firstFree < 0)
        grow(8);
    int index = m_firstFree;
    hkFreeListArrayElement<hknpMotionProperties>* element = &m_elements.m_data[static_cast<unsigned short>(index)];
    m_firstFree = *reinterpret_cast<int*>(element);
    new (&element->m_value) hknpMotionProperties(valueToCopy);
    return hknpMotionPropertiesId(index);
}
}   // namespace ns_hkFreeListArray_allocate_hknpMotionProperties

// @f4 0x1416e8200
namespace ns_hkBitFieldBase_hkBitFieldStorage_hkLocalArray_unsigned_int_assignAll {
// src: reasoned layout: a counted array of 32-bit values
struct Array {
    unsigned int* data;  // 00
    int count;           // 08
};

// src: reasoned; fills every element with the negated value. Name unknown.
void hkBitFieldBase_hkBitFieldStorage_hkLocalArray_unsigned_int_assignAll(Array* array, unsigned int value)
{
    unsigned int* p = array->data;
    for (int i = array->count - 1; i >= 0; --i) {
        *p++ = 0u - value;
    }
}
}   // namespace ns_hkBitFieldBase_hkBitFieldStorage_hkLocalArray_unsigned_int_assignAll

// @f4 0x1416e8260
namespace ns_hkArray_clearAndDeallocate_hknpMotionPropertiesLibrary {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hknpMotionPropertiesLibrary(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpMotionPropertiesLibrary

// @f4 0x1416e8370
namespace ns_hknpWorld_getSolverInfo {
struct Object;

struct Member330_Object
{
	char data[0x360];
};

struct Member690_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x330];
	Member330_Object k330;
	Member690_Object k690;
};

void hknpThreadSafetyCheck_acquireReadAccess(void*);
void hknpThreadSafetyCheck_releaseReadAccess(void*);

void* hknpWorld_getSolverInfo(Object* apThis)
{
	hknpThreadSafetyCheck_acquireReadAccess(&apThis->k690);
	hknpThreadSafetyCheck_releaseReadAccess(&apThis->k690);
	return &apThis->k330;
}
}   // namespace ns_hknpWorld_getSolverInfo

// @f4 0x1416e84d0
namespace ns_hkArrayBase_hknpMotionProperties_indexOf {
struct Block
{
    uint32_t words[16];
};

struct BlockArray
{
    Block* data;
    int count;

    int hkArrayBase_hknpMotionProperties_indexOf(const Block* key, int start, int end) const;
};

int BlockArray::hkArrayBase_hknpMotionProperties_indexOf(const Block* key, int start, int end) const
{
    if (end < 0)
        end = count;
    for (int i = start; i < end; ++i)
    {
        bool equal = true;
        for (int w = 0; w < 16; ++w)
        {
            if (data[i].words[w] - key->words[w] != 0)
            {
                equal = false;
                break;
            }
        }
        if (equal)
            return i;
    }
    return -1;
}
}   // namespace ns_hkArrayBase_hknpMotionProperties_indexOf

// @f4 0x1416e8690
namespace ns_hkArray_reserveExactly_hknpMotionPropertiesLibrary {
// A Havok array header: data, element count, then capacity with flag bits.
// src: reasoned name (hkArray layout)
struct GrowArray {
    void* data;       // +0x00
    int32_t size;     // +0x08
    int32_t capacity; // +0x0c
};

// The heap allocator object the engine grows arrays with.  src: RTTI (hkMemoryAllocator)
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

// Grows an array to hold the requested number of 0x40-byte elements.
extern "C" void* hkArrayUtil_reserve(void* result, void* allocator, void* array, int32_t count, int32_t elementSize);

// Reports whether the array can hold count elements, growing it through the
// engine's array helper when it cannot.  src: reasoned name
void* EnsureCapacity(GrowArray* array, uint32_t* result, int32_t count)
{
    if ((array->capacity & 0x3fffffff) < count) {
        hkArrayUtil_reserve(result, hkContainerHeapAllocator_s_alloc, array, count, 0x40);
        return result;
    }

    *result = 0;
    return result;
}
}   // namespace ns_hkArray_reserveExactly_hknpMotionPropertiesLibrary

// @f4 0x1416e8700
namespace ns_hknpMotionProperties_FreeListArrayOperations_setEmpty {
struct Obj {
    uint32_t value;             // 0x00
    char pad04[0x34];
    uint8_t tag;                // 0x38

    void hknpMotionProperties_FreeListArrayOperations_setEmpty(uint32_t newValue);
};

extern float real_411cf5c3;
extern float real_3f800000;
void hknpMotionProperties_setPreset(Obj* obj, int mode, float a, float b) throw();

void Obj::hknpMotionProperties_FreeListArrayOperations_setEmpty(uint32_t newValue)
{
//@@BODY
    if (this) {
        float b = real_3f800000;
        float a = real_411cf5c3;
        value = 0;
        hknpMotionProperties_setPreset(this, 1, a, b);
    }
    tag = 0xff;
    value = newValue;
}
}   // namespace ns_hknpMotionProperties_FreeListArrayOperations_setEmpty
