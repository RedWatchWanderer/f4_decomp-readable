// Functions of game/interface/hud/HUDTargetHealthModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"

// @f4 0x140ada560
namespace ns_HUDTargetHealthModel_GetAngleDeltaToPlayer {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    float GetUnclampedZAngleFromVector() const;

    float x, y, z;
};

class NiPoint3A
{
public:
    union
    {
        __m128 m_v;
        struct { float x, y, z, w; };
    };
    NiPoint3A operator-(const NiPoint3A& arPt) const
    {
        NiPoint3A result;
        result.m_v = _mm_sub_ps(m_v, arPt.m_v);
        return result;
    }
    operator NiPoint3() const { return NiPoint3(x, y, z); }
};

class Actor
{
public:
    char pad[0xd0];
    NiPoint3A location;
};

template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class PlayerCamera
{
public:
    char pad[0x194];
    float fYaw;
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;
extern Actor* pPlayer_2;

float GetAngleDelta(float afAngle1, float afAngle2);

class HUDTargetHealthModel
{
public:
    float GetAngleDeltaToPlayer(const NiPointer<Actor>& arspActor) const;
};

// src: PC_PDB_2019 0x140ada560
float HUDTargetHealthModel::GetAngleDeltaToPlayer(const NiPointer<Actor>& arspActor) const
{
    float fResult = 0.0f;
    float fAngle = 0.0f;
    bool bHasDir = false;
    {
        NiPoint3 movedir = arspActor->location - pPlayer_2->location;
        if (movedir.x != 0.0f || movedir.y != 0.0f)
        {
            fAngle = movedir.GetUnclampedZAngleFromVector();
            bHasDir = true;
        }
    }
    if (bHasDir)
        fResult = GetAngleDelta(BSTSingletonSDMBase_pinstanceS_6->fYaw, fAngle);
    return fResult;
}
}   // namespace ns_HUDTargetHealthModel_GetAngleDeltaToPlayer

// @f4 0x140adb820
namespace ns_lambda_0369d940_operator_call {
// The game's point type: the HUD keeps the three components in a four-wide
// aligned vector so the difference of two positions is one vector subtract.
struct NiPoint3 {
    float x;
    float y;
    float z;

    float GetUnclampedZAngleFromVector() const;   // 0x141b8f7d0
};

struct __declspec(align(16)) NiPoint3A {
    float x;
    float y;
    float z;
    float w;
};

struct RefCountBase {
    void** vtable;                 // +0
    volatile long refCount;        // +8
};

struct Actor {
    uint8_t padding0[0x20];
    RefCountBase refBase;          // +0x20
    uint8_t padding30[0xd0 - 0x30];
    NiPoint3A position;            // +0xd0
};

struct PlayerCamera {
    uint8_t padding0[0x194];
    float yaw;                     // +0x194
};

struct Player {
    uint8_t padding0[0xd0];
    NiPoint3A position;            // +0xd0
};

inline __m128 positionDifference(const NiPoint3A* a, const NiPoint3A* b)
{
    return _mm_sub_ps(_mm_load_ps(reinterpret_cast<const float*>(a)),
                      _mm_load_ps(reinterpret_cast<const float*>(b)));
}

struct CachedTarget {
    Actor* actor;                  // +0
    bool resolved;                 // +8
    uint8_t padding9[7];
    void* source;                  // +0x10
};

// The target-health model's cached-target evaluator.  src: PC_PDB_2019
struct lambda_0369d9403e711b80996fe54eab096c63 {
    void* model;                   // +0
    CachedTarget* cached;          // +8

    int operator()() const;
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;
extern Player* volatile pPlayer_2;
extern const float RAD_TO_DEG_HUDTargetHealthModel;
extern const float real_3f800000;

extern Actor* GetAsActor_TESForm(void* reference);
extern void** BSTCachedCalculation_lambda_bf069a7c_operator_call(void* source);
float GetAngleDelta(float cameraYaw, float targetAngle);

// src: PC_PDB_2019 0x140adb820
int lambda_0369d9403e711b80996fe54eab096c63::operator()() const
{
    CachedTarget* cached = this->cached;
    if (!cached->resolved)
    {
        cached->actor = GetAsActor_TESForm(*BSTCachedCalculation_lambda_bf069a7c_operator_call(cached->source));
        if (!cached->resolved)
            cached->resolved = true;
    }

    Actor* actor = cached->actor;
    if (actor)
        _InterlockedIncrement(&actor->refBase.refCount);

    float angle = 0.0f;
    __m128 diff = positionDifference(&actor->position, &pPlayer_2->position);
    NiPoint3A delta;
    _mm_store_ps(reinterpret_cast<float*>(&delta), diff);
    NiPoint3 direction;
    direction.x = _mm_cvtss_f32(diff);
    direction.y = _mm_cvtss_f32(_mm_shuffle_ps(diff, diff, 0x55));
    direction.z = _mm_cvtss_f32(_mm_shuffle_ps(diff, diff, 0xaa));
    if (direction.x != 0.0f || direction.y != 0.0f)
    {
        angle = direction.GetUnclampedZAngleFromVector();
        angle = GetAngleDelta(BSTSingletonSDMBase_pinstanceS_6->yaw, angle);
    }

    float degrees = angle * RAD_TO_DEG_HUDTargetHealthModel;
    float rounded = static_cast<float>(static_cast<int>(degrees));
    if (rounded - degrees < 0.0f)
        rounded = rounded + real_3f800000;
    int heading = static_cast<int>(rounded);
    (void)delta;

    if (actor)
    {
        RefCountBase* refBase = &actor->refBase;
        const long count = _InterlockedDecrement(&refBase->refCount);
        if ((count & 0x3ff) == 0)
        {
            typedef void (__fastcall *DestroyFn)(RefCountBase*);
            reinterpret_cast<DestroyFn>(refBase->vtable[1])(refBase);
        }
    }
    return heading;
}
}   // namespace ns_lambda_0369d940_operator_call
