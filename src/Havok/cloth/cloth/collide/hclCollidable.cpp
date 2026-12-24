// Functions of Havok/cloth/cloth/collide/hclCollidable in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141ec3320
namespace ns_hclCollidable_createCopy {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hclCollidable_ctor_hclCollidable(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x90);
    return mem ? hclCollidable_ctor_hclCollidable(mem, arg) : 0;
}
}   // namespace ns_hclCollidable_createCopy

// @f4 0x141ec3370
namespace ns_hclCollidable_implicitSet_hkTransformf_hkVector4f_hkVector4f_float {
class hclShape;

class hclCollidable : public hkReferencedObject
{
public:
    void implicitSet(const hkTransformf& goal, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity, float timeStep);

    hkStringPtr m_name;                         // 10
    hkTransformf m_transform;                   // 20
    hkVector4f m_linearVelocity;                // 60
    hkVector4f m_angularVelocity;               // 70
    hkBool m_pinchDetectionEnabled;             // 80
    char m_pinchDetectionPriority;              // 81
    float m_pinchDetectionRadius;               // 84
    const hclShape* m_shape;                    // 88
};

// src: PC_PDB_2019 0x141ec3370
void hclCollidable::implicitSet(const hkTransformf& goal, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity, float timeStep)
{
    // Step the goal back by one time step to get the current transform.
    m_transform.getTranslation().setAddMul(goal.getTranslation(), linearVelocity, -timeStep);

    const hkReal angularSpeed = angularVelocity.length<3>().getReal();
    if (angularSpeed > 0.0f)
    {
        hkVector4f axis;
        axis.setMul(angularVelocity, 1.0f / angularSpeed);

        hkQuaternionf currentRot;
        currentRot.set(goal.getRotation());

        hkQuaternionf backwardRot;
        backwardRot.setAxisAngle(axis, -(angularSpeed * timeStep));

        hkQuaternionf goalRot;
        goalRot.setMul(backwardRot, currentRot);
        m_transform.getRotation().set(goalRot);
    }
    else
    {
        m_transform.setRotation(goal.getRotation());
    }

    m_linearVelocity = linearVelocity;
    m_angularVelocity = angularVelocity;
}
}   // namespace ns_hclCollidable_implicitSet_hkTransformf_hkVector4f_hkVector4f_float

// @f4 0x141ec3520
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hclCollidable_implicitSet_hkTransformf_hkTransformf_float_bool {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hclCollidable : public hkReferencedObject {
    hkStringPtr m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
public:
    void implicitSet(const hkTransformf& goal, const hkTransformf& transform, float timeStep, bool normalize);
};

// src: PC_PDB_2019 0x141ec3520
void hclCollidable::implicitSet(const hkTransformf& goal, const hkTransformf& transform, float timeStep, bool normalize)
{
    m_transform = transform;
    m_linearVelocity.setSub(goal.getTranslation(), transform.getTranslation());
    hkQuaternionf goalRot(goal.getRotation());
    hkQuaternionf currentRot(m_transform.getRotation());
    goalRot.normalize();
    currentRot.normalize();
    hkQuaternionf diff;
    diff.setMulInverse(goalRot, currentRot);
    const float angle = diff.getAngle();
    if (angle > 0.0f && diff.m_vec.lengthSquared<3>().isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        diff.getAxis(m_angularVelocity);
        hkVector4f angularSpeed;
        angularSpeed.setAll(angle / timeStep);
        m_angularVelocity.mul(angularSpeed);
    } else {
        m_angularVelocity.setZero();
    }
    hkVector4f inverseTimeStep;
    inverseTimeStep.setAll(1.0f / timeStep);
    m_linearVelocity.mul(inverseTimeStep);
}
}   // namespace ns_hclCollidable_implicitSet_hkTransformf_hkTransformf_float_bool
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ec3770
namespace ns_hclCollidable_ctor_hclCollidable {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0xf];
    __m128 m20;
    __m128 m30;
    __m128 m40;
    __m128 m50;
    __m128 m60;
    __m128 m70;
    unsigned char m80;
    unsigned char m81;
    uint8_t pad82[0x2];
    int m84;
    void* m88;
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10;
    uint8_t pad11[0xf];
    __m128 m20;
    __m128 m30;
    __m128 m40;
    __m128 m50;
    __m128 m60;
    __m128 m70;
    unsigned char m80;
    unsigned char m81;
    uint8_t pad82[0x2];
    int m84;
    void* m88;
};

extern unsigned char hclCollidable_vftable[];
void hkStringPtr_ctor_void(void*);
void hkStringPtr_operator_assign_hkStringPtr(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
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

void* hclCollidable_ctor_hclCollidable(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hclCollidable_vftable;
    hkStringPtr_ctor_void(&apArg1->m10);
    void* handle = apArg2->m88;
    apArg1->m88 = handle;
    HkAddReference(handle);
    apArg1->m20 = apArg2->m20;
    apArg1->m30 = apArg2->m30;
    apArg1->m40 = apArg2->m40;
    apArg1->m50 = apArg2->m50;
    apArg1->m60 = apArg2->m60;
    apArg1->m70 = apArg2->m70;
    hkStringPtr_operator_assign_hkStringPtr(&apArg1->m10, &apArg2->m10);
    apArg1->m80 = apArg2->m80;
    apArg1->m81 = apArg2->m81;
    apArg1->m84 = apArg2->m84;
    return apArg1;
}
}   // namespace ns_hclCollidable_ctor_hclCollidable
