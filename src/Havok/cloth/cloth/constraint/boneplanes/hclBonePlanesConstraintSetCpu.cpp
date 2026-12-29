// Functions of Havok/cloth/cloth/constraint/boneplanes/hclBonePlanesConstraintSetCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f7e920
namespace ns_hclBonePlanesConstraintSet_ctor_hclBonePlanesConstraintSetCpu {
// src: PC_PDB_2019 0x141f7e920
extern "C" void hclConstraintSet_ctor_hclConstraintSetType(void* a1, int);
extern const unsigned long long hclBonePlanesConstraintSet_vftable;  // vtable address

struct hclBonePlanesConstraintSet {
    void* vtable;
    char  pad[0x18];
    void* m_bonePlanes_data;
    int   m_bonePlanes_size;
    int   m_bonePlanes_capacityAndFlags;
};

void* hclBonePlanesConstraintSet_ctor(void* self)
{
    hclBonePlanesConstraintSet* obj = static_cast<hclBonePlanesConstraintSet*>(self);
    int* tail = &obj->m_bonePlanes_capacityAndFlags;
    hclConstraintSet_ctor_hclConstraintSetType(obj, 0xA);
    obj->vtable = (void*)&hclBonePlanesConstraintSet_vftable;
    uint64_t zero = 0;
    *tail = 0x80000000;
    obj->m_bonePlanes_data = (void*)zero;
    obj->m_bonePlanes_size = (int)zero;
    return obj;
}
}   // namespace ns_hclBonePlanesConstraintSet_ctor_hclBonePlanesConstraintSetCpu

// @f4 0x141f7e960
namespace ns_hclBonePlanesConstraintSet_dtor {
// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct Plane
{
    char data[0x20];
};

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

class hclConstraintSet_dtor_
{
public:
    virtual ~hclConstraintSet_dtor_() throw();
    char pad08[0x20 - 8];
};

class hclBonePlanesConstraintSet : public hclConstraintSet_dtor_
{
public:
    virtual ~hclBonePlanesConstraintSet() throw();

    hkArray<Plane> planes;    // 0x20
};

hclBonePlanesConstraintSet::~hclBonePlanesConstraintSet() throw()
{
    planes.clearAndDeallocate();
}
}   // namespace ns_hclBonePlanesConstraintSet_dtor

// @f4 0x141f7e9d0
namespace ns_hclBonePlanesConstraintSet_spuSupported {
// A one-byte result returned through memory.
struct Result
{
    Result(uint8_t value) : value(value) {}

    uint8_t value;
};

struct Object
{
    Result hclBonePlanesConstraintSet_spuSupported();
};

// Always returns 1.
Result Object::hclBonePlanesConstraintSet_spuSupported()
{
    return Result(1);
}
}   // namespace ns_hclBonePlanesConstraintSet_spuSupported

// @f4 0x141f7e9e0
namespace ns_hclBonePlanesConstraintSet_spuElfsSupported {
class hclBonePlanesConstraintSet;

unsigned int hclBonePlanesConstraintSet_spuElfsSupported(const hclBonePlanesConstraintSet*)
{
    return 1u;
}
}   // namespace ns_hclBonePlanesConstraintSet_spuElfsSupported

// @f4 0x141f7e9f0
namespace ns_hclBonePlanesConstraintSet_getTransformSetUsage {
struct hclTransformSetUsage {
    enum Component {
        COMPONENT_TRANSLATION = 0,
        COMPONENT_ROTATION = 1,
    };
};

class hclTransformSetUsageTracker {
public:
    void flagTransformRead(unsigned int setIdx, unsigned int transformIdx, hclTransformSetUsage::Component comp);
};

struct Entry32_f7e9f0 {
    char pad[0x12];
    hkUint16 m_idx;
    char pad2[0x20 - 0x14];
};

struct Obj {
    char pad[0x20];
    hkArray<Entry32_f7e9f0> m_entries;
    unsigned int m_setIdx;

    void hclBonePlanesConstraintSet_getTransformSetUsage(hclTransformSetUsageTracker* tracker);
};

void Obj::hclBonePlanesConstraintSet_getTransformSetUsage(hclTransformSetUsageTracker* tracker) {
    const int n = m_entries.getSize();
    const Entry32_f7e9f0* entry = m_entries.begin();
    for (int i = 0; i < n; ++i, ++entry) {
        tracker->flagTransformRead(m_setIdx, entry->m_idx, hclTransformSetUsage::COMPONENT_ROTATION);
    }
}
}   // namespace ns_hclBonePlanesConstraintSet_getTransformSetUsage

// @f4 0x141f7ea60
namespace ns_hclBonePlanesConstraintSet_apply {
// When a_amount is positive, forwards to hclBonePlanesConstraintSet_applyBonePlanes (a_alternate set) or hclBonePlanesConstraintSet_applyBonePlanes_hclConstraintSet_EmptyFunctor with the same arguments.

void hclBonePlanesConstraintSet_applyBonePlanes(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, float a_amount);
void hclBonePlanesConstraintSet_applyBonePlanes_hclConstraintSet_EmptyFunctor(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, float a_amount);

void hclBonePlanesConstraintSet_apply(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, float a_amount, bool a_alternate)
{
	if (a_amount > 0.0f) {
		if (a_alternate)
			hclBonePlanesConstraintSet_applyBonePlanes(a_arg1, a_arg2, a_arg3, a_arg4, a_amount);
		else
			hclBonePlanesConstraintSet_applyBonePlanes_hclConstraintSet_EmptyFunctor(a_arg1, a_arg2, a_arg3, a_arg4, a_amount);
	}
}
}   // namespace ns_hclBonePlanesConstraintSet_apply

// @f4 0x141f7eab0
namespace ns_hclBonePlanesConstraintSet_applyBonePlanes_hclConstraintSet_EmptyFunctor {
extern __m128 g_vectorfConstants_2_m128_f32_0;
extern const __m128 hkVector4fComparison_maskToComparison_32_hclBonePlanesConstraintSetCpu;

struct Transform4 {
    __m128 column0;  // +0x00
    __m128 column1;  // +0x10
    __m128 column2;  // +0x20
    __m128 column3;  // +0x30
};

struct TransformSet {
    void* unk00;
    void* unk08;
    Transform4* transforms;  // +0x10
};

struct SimulationInput {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    TransformSet** transformSets;  // +0x40
};

struct ParticleState {
    void* unk00;
    void* unk08;
    void* unk10;
    __m128* positions;  // +0x18
};

struct PlaneConstraint {
    __m128 plane;              // +0x00: normal in xyz, offset in w
    uint16_t particleIndex;    // +0x10
    uint16_t transformIndex;   // +0x12
    float stiffness;           // +0x14
    uint64_t unk18;
};

inline __m128 RotateDirection(const Transform4& transform, const __m128& direction)
{
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(direction, direction, 0x00), transform.column0),
                                 _mm_mul_ps(_mm_shuffle_ps(direction, direction, 0x55), transform.column1)),
                      _mm_mul_ps(_mm_shuffle_ps(direction, direction, 0xaa), transform.column2));
}

inline __m128 TransformPosition(const Transform4& transform, const __m128& point)
{
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(point, point, 0x00), transform.column0), transform.column3),
                                 _mm_mul_ps(_mm_shuffle_ps(point, point, 0x55), transform.column1)),
                      _mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), transform.column2));
}

inline __m128 Dot3(const __m128& a, const __m128& b)
{
    __m128 product = _mm_mul_ps(a, b);
    return _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(product, product, 0x00), _mm_shuffle_ps(product, product, 0x55)),
                      _mm_shuffle_ps(product, product, 0xaa));
}

inline __m128 BroadcastW(const __m128& value)
{
    __m128 w = _mm_and_ps(_mm_load_ps(reinterpret_cast<const float*>(&hkVector4fComparison_maskToComparison_32_hclBonePlanesConstraintSetCpu)), value);
    w = _mm_or_ps(_mm_shuffle_ps(w, w, 0x4e), w);
    return _mm_or_ps(_mm_shuffle_ps(w, w, 0xb1), w);
}

inline __m128 Select(const __m128& mask, const __m128& whenSet, const __m128& whenClear)
{
    return _mm_or_ps(_mm_and_ps(whenSet, mask), _mm_andnot_ps(mask, whenClear));
}

struct PlaneConstraintSet {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    PlaneConstraint* constraints;  // +0x20
    int32_t constraintCount;       // +0x28
    int32_t unk2C;
    int32_t transformSetIndex;     // +0x30

    void hclBonePlanesConstraintSet_applyBonePlanes_hclConstraintSet_EmptyFunctor(ParticleState* state, SimulationInput* input, void* context, float strength);
};

void PlaneConstraintSet::hclBonePlanesConstraintSet_applyBonePlanes_hclConstraintSet_EmptyFunctor(ParticleState* state, SimulationInput* input, void* context, float strength)
{
    int32_t count = constraintCount;
    const TransformSet* transformSet = input->transformSets[transformSetIndex];
    __m128* positions = state->positions;
    const PlaneConstraint* constraint = constraints;
    for (int32_t i = 0; i < count; ++i, ++constraint) {
        const __m128 zero = g_vectorfConstants_2_m128_f32_0;
        __m128& position = positions[constraint->particleIndex];
        const __m128 normal = RotateDirection(transformSet->transforms[constraint->transformIndex], constraint->plane);
        const __m128 origin = TransformPosition(transformSet->transforms[constraint->transformIndex], zero);
        const __m128 distance = _mm_add_ps(Dot3(_mm_sub_ps(position, origin), normal), BroadcastW(constraint->plane));
        const __m128 scale = _mm_set1_ps(strength * constraint->stiffness);
        const __m128 inside = _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(distance), 31));
        position = Select(inside, _mm_add_ps(_mm_mul_ps(_mm_mul_ps(scale, _mm_sub_ps(_mm_setzero_ps(), distance)), normal), position), position);
    }
}
}   // namespace ns_hclBonePlanesConstraintSet_applyBonePlanes_hclConstraintSet_EmptyFunctor
