// Functions of Havok/physics/physics/dynamics/material/hknpMaterialLibrary in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x1414b2020
namespace ns_hkSignal1_hknpMaterialId_fire_hknpMaterialLibrary_2 {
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
// src: PC_PDB_2019 0x1414b2020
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
}   // namespace ns_hkSignal1_hknpMaterialId_fire_hknpMaterialLibrary_2

// @f4 0x1414b2250
namespace ns_hkArrayBase_hknpMaterial_indexOf {
// Havok/Physics/Physics/Dynamics/Material/hknpMaterialLibrary.cpp

class hknpSurfaceVelocity;

int hkString_memCmp(const void* buf1, const void* buf2, int n); // hkString::memCmp

class hknpMaterial
{
public:
	hkStringPtr m_name;                                                     // 0x00
	unsigned int m_isExclusive;                                             // 0x08
	unsigned int m_flags;                                                   // 0x0c
	unsigned char m_triggerType;                                            // 0x10
	unsigned char m_triggerManifoldTolerance;                                // 0x11
	unsigned short m_dynamicFriction;                                        // 0x12
	unsigned short m_staticFriction;                                         // 0x14
	unsigned short m_restitution;                                            // 0x16
	unsigned char m_frictionCombinePolicy;                                   // 0x18
	unsigned char m_restitutionCombinePolicy;                                // 0x19
	unsigned short m_weldingTolerance;                                       // 0x1a
	float m_maxContactImpulse;                                               // 0x1c
	float m_fractionOfClippedImpulseToApply;                                 // 0x20
	unsigned char m_massChangerCategory;                                     // 0x24
	unsigned short m_massChangerHeavyObjectFactor;                           // 0x26
	unsigned short m_softContactForceFactor;                                 // 0x28
	unsigned short m_softContactDampFactor;                                  // 0x2a
	unsigned char m_softContactSeperationVelocity;                           // 0x2c
	hknpSurfaceVelocity* m_surfaceVelocity;                                  // 0x30
	unsigned short m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance; // 0x38
	unsigned __int64 m_userData;                                             // 0x40
	bool m_isShared;                                                        // 0x48

	hkBool operator==(const hknpMaterial& other) const
	{
		return m_name == other.m_name
			&& hkString_memCmp(&m_isExclusive, &other.m_isExclusive, sizeof(hknpMaterial) - 16) == 0;
	}
};

// hkArrayBase<hknpMaterial>::indexOf  // src: PC_PDB_2019 0x1414b2250
// The counter is reached through a reference, so the loop is not rebuilt
// around a strength-reduced element pointer.
int hkArrayBase_hknpMaterial_indexOf(const hkArrayBase<hknpMaterial>& arr, const hknpMaterial& t, int startIdx, int endIdx)
{
	if (endIdx < 0)
	{
		endIdx = arr.getSize();
	}
	int& i = startIdx;
	for (; i < endIdx; ++i)
	{
		if (arr[i] == t)
		{
			return i;
		}
	}
	return -1;
}
}   // namespace ns_hkArrayBase_hknpMaterial_indexOf

// @f4 0x1414b2340
namespace ns_hkFreeListArray_release_hknpMaterialId {
struct hknpMaterialId
{
    uint16_t m_value;
};

struct hkStringPtr
{
    void* m_ptr;
};

struct hknpMaterial
{
    hkStringPtr m0;
    uint32_t m_nextFree;
    uint8_t pad0c[0x10];
    float m1c;
    uint8_t pad20[0x2c];
};

struct hkFreeListArrayElement_hknpMaterial
{
    hknpMaterial m_value;
};

struct hknpMaterial_FreeListArrayOperations;

template <typename T, typename Id, int N, typename Ops>
struct hkFreeListArray;

template <>
struct hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial_FreeListArrayOperations>
{
    hkFreeListArrayElement_hknpMaterial* m_elements;
    uint64_t pad08;
    int m_firstFree;

    void release(hknpMaterialId index);
};

extern "C" void hkStringPtr_dtor(hkStringPtr* ptr);
extern "C" void hknpMaterial_ctor_void(hknpMaterial* material);

// src: PC_PDB_2019 0x1414b2340
void hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial_FreeListArrayOperations>::release(hknpMaterialId index)
{
    hknpMaterial* element = &this->m_elements[index.m_value].m_value;
    hkStringPtr_dtor(&element->m0);
    int previous = this->m_firstFree;
    if (element != 0)
        hknpMaterial_ctor_void(element);
    element->m_nextFree = previous;
    element->m1c = -1.0f;
    this->m_firstFree = index.m_value;
}
}   // namespace ns_hkFreeListArray_release_hknpMaterialId

// @f4 0x1414b23a0
namespace ns_hkArray_reserveExactly_hknpMaterialLibrary {
struct HashSlot;
struct HashTable;

struct FormatContext
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t flags;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

void* hkArray_reserveExactly_hknpMaterialLibrary(FormatContext* context, int* result, uint32_t limit)
{
    int value = (int)(context->flags & 0x3fffffff);
    if (value < (int)limit)
    {
        hkArrayUtil_reserve((HashSlot*)result, (void*)&hkContainerHeapAllocator_s_alloc, (HashTable*)context, limit, 0x50);
    }
    else
    {
        *result = 0;
    }
    return result;
}
}   // namespace ns_hkArray_reserveExactly_hknpMaterialLibrary

// @f4 0x1414b23f0
namespace ns_hknpMaterial_FreeListArrayOperations_setEmpty {
struct FloatFieldObject
{
    uint64_t unk00;
    uint32_t value;
    uint32_t unk0c;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t floatBits;
};

void hknpMaterial_ctor_void(FloatFieldObject* object);

void hknpMaterial_FreeListArrayOperations_setEmpty(FloatFieldObject* object, uint32_t value)
{
    if (object != NULL)
        hknpMaterial_ctor_void(object);
    object->floatBits = 0xbf800000;
    object->value = value;
}
}   // namespace ns_hknpMaterial_FreeListArrayOperations_setEmpty
