// Functions of game/ai/Actor_Combat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x140e011c0
namespace ns_Actor_SetHitDirection {
// src: PC_PDB_2019 0x140e011c0
extern const float DEG_360_Actor_Combat; // DEG_360
extern const float TWOPI_Actor_Combat; // TWOPI

class NiPoint3
{
public:
    float GetZAngleFromVector() const;
    float x, y, z;
};

class __declspec(align(16)) NiPoint3A
{
public:
    NiPoint3A(__m128 v) : m_v(v) {}
    NiPoint3A operator-(const NiPoint3A& rhs) const { return NiPoint3A(_mm_sub_ps(m_v, rhs.m_v)); }
    operator NiPoint3() const
    {
        NiPoint3 p;
        p.x = _mm_cvtss_f32(m_v);
        p.y = _mm_cvtss_f32(_mm_shuffle_ps(m_v, m_v, 0x55));
        p.z = _mm_cvtss_f32(_mm_shuffle_ps(m_v, m_v, 0xaa));
        return p;
    }
    __m128 m_v;
};

extern BSFixedString FixedStrings_strStaggerDirection; // staggerDirection
extern BSFixedString FixedStrings_strHitReactionDir; // iStaggerDirection

class IAnimationGraphManagerHolder
{
public:
    bool SetGraphVariable(const BSFixedString& arName, float afValue);
    bool SetGraphVariable(const BSFixedString& arName, int aiValue); // SetGraphVariable(int)
};

class AIProcess
{
public:
    void SetStaggerDirection(float afMagnitude); // AIProcess::SetStaggerMagnitude
};

class TESObjectREFR
{
public:
    virtual void vf000();
    char pad08[0x40];
    IAnimationGraphManagerHolder kGraphHolder;  // +0x48
    char pad49[0x87];
    NiPoint3A kLocation;                        // +0xd0
};

class Actor : public TESObjectREFR
{
public:
    float GetHeading() const { return (*(float (**)(const Actor*))((*(char**)this) + 0x638))(this); } // slot 199
    void SetHitDirection(TESObjectREFR* apSource);
    char padE0[0x220];
    AIProcess* pCurrentProcess;                 // +0x300
};

void Actor::SetHitDirection(TESObjectREFR* apSource)
{
    AIProcess* pProcess = pCurrentProcess;
    if (pProcess)
    {
        float fDirection = 0.0f;
        if (apSource)
        {
            NiPoint3 vec = apSource->kLocation - kLocation;
            if (vec.x != 0.0f || vec.y != 0.0f)
            {
                float fAngle = vec.GetZAngleFromVector();
                fDirection = fmodf(GetHeading() - fAngle, DEG_360_Actor_Combat);
                if (fDirection < 0.0f)
                    fDirection += DEG_360_Actor_Combat;
                fDirection /= TWOPI_Actor_Combat;
            }
        }
        pProcess->SetStaggerDirection(fDirection);
        kGraphHolder.SetGraphVariable(FixedStrings_strStaggerDirection, fDirection);
        kGraphHolder.SetGraphVariable(FixedStrings_strHitReactionDir, (int)(fDirection * 4.0f + 0.5f) % 4);
    }
}
}   // namespace ns_Actor_SetHitDirection
