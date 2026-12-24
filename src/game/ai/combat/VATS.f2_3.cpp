// Functions of game/ai/combat/VATS in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <functional>
#include <math.h>
#include <xmmintrin.h>
#include "Actor.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include "NiPointer.h"

// @f4 0x140fe4ed0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_VATS_UpdateVATSLight {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct ReferenceDispatch
{
    void* baseMethods[0x460 / 8];
    NiAVObject* (*get3D)(TESObjectREFR*);
};

// The reference returns its scene object through the virtual slot at 0x460.
static inline NiAVObject* get3D(TESObjectREFR* ref)
{
    return (*reinterpret_cast<ReferenceDispatch**>(ref))->get3D(ref);
}

static inline Actor* asActor(TESObjectREFR* ref)
{
    return ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
}

static inline AIProcess* getProcess(const Actor* actor)
{
    return actor->pCurrentProcess;
}

struct NiPointLight;
struct LightDispatch
{
    void* sceneMethods[0x168 / 8];
    void (*update)(NiPointLight*, unsigned);
};

struct NiPointLight
{
    LightDispatch* dispatch;
    unsigned char transforms[0x98];
    NiPoint3 position;
    unsigned char lightState[0x80];
    NiPoint3 diffuse, radius;
};

struct BSLight
{
    unsigned char handleState[0xb8];
    NiPointLight* light;
};

// The light writes reload the stored pointer between updates.
struct LightPointer : NiPointer<BSLight>
{
    using NiPointer<BSLight>::m_pObject;
};

class VATS
{
  public:
    unsigned char state[0x78];
    LightPointer spVATSLight;
    NiPointLight* pointLight() const { return spVATSLight.m_pObject->light; }
    void UpdateVATSLight(const NiPoint3& arAttackerPos, const NiPointer<TESObjectREFR>& aspVictim);
};

// Minimum and maximum scene light, yaw, distance and elevation settings.
extern float fVATSLightLevelMin_uValue_str, fVATSLightLevelMax_uValue_str, fVATSLightAngle_uValue_str, fVATSLightDistance_uValue_str, fVATSLightElevation_uValue_str;
// Red, green and blue light settings.
extern float fVatsLightColorR_uValue_str, fVatsLightColorG_uValue_str, fVatsLightColorB_uValue_str;
extern const __m128 DirectX_g_XMNegateX;
extern const __m128 DirectX_g_XMIdentityR2;
extern const float real_42c80000;
extern void DirectX_XMScalarSinCos(float* sine, float* cosine, float angle);

// Both light queries take only the actor process as their receiver.
extern float AIProcess_GetActorLightLevel(const AIProcess* process);
extern float AIProcess_CalculateDynamicLightValue(const AIProcess* process);

static inline NiPoint3 rotateAboutZ(const NiMatrix3& m, const NiPoint3& v)
{
    NiPoint3 result;
    result.y = m.m_pEntry[1].v.x * v.x + m.m_pEntry[1].v.y * v.y + m.m_pEntry[1].v.z * v.z;
    result.z = m.m_pEntry[2].v.x * v.x + m.m_pEntry[2].v.y * v.y + m.m_pEntry[2].v.z * v.z;
    result.x = m.m_pEntry[0].v.x * v.x + m.m_pEntry[0].v.y * v.y + m.m_pEntry[0].v.z * v.z;
    return result;
}

static inline float interpolate(float t, float from, float to)
{
    float slope = to - from;
    float term = t * slope;
    return from + term;
}

// src: PC_PDB_2019 0x140fe4ed0
void VATS::UpdateVATSLight(const NiPoint3& arAttackerPos, const NiPointer<TESObjectREFR>& aspVictim)
{
    if (!aspVictim || !get3D(aspVictim) || !spVATSLight.m_pObject)
        return;
    Actor* actor = asActor(aspVictim);
    AIProcess* process = actor ? getProcess(actor) : 0;
    if (!actor || !process)
        return;

    const auto root = std::cref(*get3D(aspVictim));
    NiPoint3 vec;
    vec = arAttackerPos - aspVictim->data.Location;
    NiMatrix3 basis;
    float sinAngle, cosAngle;
    DirectX_XMScalarSinCos(&sinAngle, &cosAngle, -fVATSLightAngle_uValue_str);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    __m128 row = _mm_unpacklo_ps(c, s);
    _mm_store_ps(basis.m_pEntry[0].m_pt, row);
    _mm_store_ps(basis.m_pEntry[1].m_pt, _mm_mul_ps(_mm_shuffle_ps(row, row, 0xe1), DirectX_g_XMNegateX));
    _mm_store_ps(basis.m_pEntry[2].m_pt, DirectX_g_XMIdentityR2);
    vec.Unitize();
    NiPoint3 position = root.get().m_kWorldBound.m_kCenter
                      + rotateAboutZ(basis, vec) * fVATSLightDistance_uValue_str;
    position.z += fVATSLightElevation_uValue_str;

    float ambient = AIProcess_GetActorLightLevel(process);
    ambient -= real_42c80000 * AIProcess_CalculateDynamicLightValue(process);
    NiPoint3 color(fVatsLightColorR_uValue_str, fVatsLightColorG_uValue_str, fVatsLightColorB_uValue_str);
    float t = (ambient - fVATSLightLevelMin_uValue_str) / (fVATSLightLevelMax_uValue_str - fVATSLightLevelMin_uValue_str);
    float intensity = interpolate(t, 1.0f, 0.0f);

    float weight = 1.0f;
    if (!(intensity > weight))
    {
        weight = 0.0f;
        if (intensity >= weight)
            weight = intensity;
    }
    color = color * weight;
    NiPoint3 offset = position - get3D(aspVictim)->m_kWorldBound.m_kCenter;
    float diameter = sqrtf(offset.Dot(offset)) * 2.0f;

    NiPointLight* light = pointLight();
    light->position = position;
    light->radius = NiPoint3(diameter, diameter, diameter);
    pointLight()->diffuse = color;
    light = pointLight();
    light->dispatch->update(light, 0);
}
}   // namespace ns_VATS_UpdateVATSLight
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
