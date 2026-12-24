// Functions of gamebryo/corelibs/nicollision/NiHalfSpaceBV in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x141bf0500
namespace ns_NiHalfSpaceBV_ctor_NiHalfSpaceBV {
struct Object;
struct Arg1;

struct Member8_Object
{
	char data[0x10];
};

struct Object
{
	void** pVtable;
	Member8_Object k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

struct Member8_Arg1
{
	char data[0x10];
};

struct Arg1
{
	char pad00[0x8];
	Member8_Arg1 k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

extern void* NiHalfSpaceBV_vftable[];
void NiPlane_ctor_void(void*);
void NiHalfSpaceBV_SetPlane(Object*, void*);

Object* NiHalfSpaceBV_ctor_NiHalfSpaceBV(Object* apThis, Arg1* apArg1)
{
	apThis->pVtable = NiHalfSpaceBV_vftable;
	NiPlane_ctor_void(&apThis->k8);
	NiHalfSpaceBV_SetPlane(apThis, &apArg1->k8);
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	return apThis;
}
}   // namespace ns_NiHalfSpaceBV_ctor_NiHalfSpaceBV

// @f4 0x141bf0550
namespace ns_NiHalfSpaceBV_ctor_NiPoint3_NiPoint3 {
extern const float real_358637bd;
extern const float real_3f800000;

// src: PC_PDB_2019 0x141bf0550
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        z = other.z;
        x = other.x;
        y = other.y;
        return *this;
    }
};

// src: PC_PDB_2019 0x141baac60
class NiPlane
{
public:
    NiPlane() throw();

    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: RTTI
class __declspec(novtable) NiBoundingVolume
{
public:
    virtual ~NiBoundingVolume();
};

// src: PC_PDB_2019 0x141bf0550
class NiHalfSpaceBV : public NiBoundingVolume
{
public:
    NiHalfSpaceBV(const NiPoint3& kPoint, const NiPoint3& kNormal);
    virtual ~NiHalfSpaceBV();

private:
    NiPlane m_kPlane;
    NiPoint3 m_kCenter;
};

// src: PC_PDB_2019 0x141bf0550
NiHalfSpaceBV::NiHalfSpaceBV(const NiPoint3& kPoint, const NiPoint3& kNormal)
    : m_kCenter(kPoint)
{
    NiPlane kPlane;
    __m128 vectorX = _mm_load_ss(&kNormal.x);
    __m128 vectorY = _mm_load_ss(&kNormal.y);
    __m128 vectorZ = _mm_load_ss(&kNormal.z);
    const float dot = _mm_cvtss_f32(vectorX) * kPoint.x + _mm_cvtss_f32(vectorY) * kPoint.y +
                      _mm_cvtss_f32(vectorZ) * kPoint.z;
    const __m128 squareXY = _mm_add_ss(_mm_mul_ss(vectorY, vectorY), _mm_mul_ss(vectorX, vectorX));
    const __m128 square = _mm_add_ss(squareXY, _mm_mul_ss(vectorZ, vectorZ));
    __m128 length = _mm_sqrt_ps(square);
    if (_mm_cvtss_f32(length) > real_358637bd) {
        const __m128 inverseLength = _mm_div_ss(_mm_load_ss(&real_3f800000), length);
        vectorX = _mm_mul_ss(vectorX, inverseLength);
        vectorY = _mm_mul_ss(vectorY, inverseLength);
        vectorZ = _mm_mul_ss(vectorZ, inverseLength);
    } else {
        length = _mm_setzero_ps();
        vectorX = length;
        vectorY = length;
        vectorZ = length;
    }
    kPlane.m_kNormal.x = _mm_cvtss_f32(vectorX);
    kPlane.m_kNormal.y = _mm_cvtss_f32(vectorY);
    kPlane.m_kNormal.z = _mm_cvtss_f32(vectorZ);
    kPlane.m_fConstant = dot / _mm_cvtss_f32(length);
    m_kPlane = kPlane;
}
}   // namespace ns_NiHalfSpaceBV_ctor_NiPoint3_NiPoint3

// @f4 0x141bf0680
namespace ns_NiHalfSpaceBV_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (NiBoundingVolume, vtable slot 0 is its scalar deleting destructor)
class NiBoundingVolume
{
public:
	virtual ~NiBoundingVolume() {}

	void* NiHalfSpaceBV_scalar_deleting_dtor(unsigned int flags);
};

void* NiBoundingVolume::NiHalfSpaceBV_scalar_deleting_dtor(unsigned int flags)
{
	this->NiBoundingVolume::~NiBoundingVolume();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_NiHalfSpaceBV_scalar_deleting_dtor

// @f4 0x141bf06d0
namespace ns_NiHalfSpaceBV_Create {
extern unsigned char NiPoint3_UNIT_Y[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern unsigned char NiPoint3_ZERO_2[];

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiHalfSpaceBV_ctor_NiPoint3_NiPoint3(void*, void*, void*);

void NiHalfSpaceBV_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 40, 0, 0);
    if (result != 0) {
        NiHalfSpaceBV_ctor_NiPoint3_NiPoint3(result, NiPoint3_ZERO_2, NiPoint3_UNIT_Y);
    }
}
}   // namespace ns_NiHalfSpaceBV_Create

// @f4 0x141bf0760
namespace ns_NiHalfSpaceBV_Type {
class NiHalfSpaceBV;

unsigned int NiHalfSpaceBV_Type(const NiHalfSpaceBV*)
{
    return 5u;
}
}   // namespace ns_NiHalfSpaceBV_Type
