// NiLight: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "shared/NiColor.h"
#include "NiBound.h"

class NiBound;
class NiCloningProcess;
class NiColor;
class NiObject;
class NiRTTI;
class NiStream;

class NiLight : public NiAVObject
{
public:
    // virtual functions of this class in vftable order
    virtual ~NiLight();
    virtual const NiRTTI * GetRTTI() const;
    virtual NiLight * IsLight();
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void UpdateWorldBound();
    void CopyMembers(NiLight *, NiCloningProcess &);
    NiLight();
    void SetDimmer(float);
    float GetDimmer() const;
    void SetAmbientColor(const NiColor &);
    const NiColor & GetAmbientColor() const;
    void SetDiffuseColor(const NiColor &);
    const NiColor & GetDiffuseColor() const;
    void SetSpecularColor(const NiColor &);
    const NiColor & GetSpecularColor() const;
    void SetModelBound(const NiBound &);
    void * GetRendererData() const;
    void SetRendererData(void *);
    static const NiRTTI ms_RTTI;
    NiColor m_kAmb;   // 0x120
    NiColor m_kDiff;   // 0x12c
    NiColor m_kSpec;   // 0x138
    float m_fDimmer;   // 0x144
    __declspec(align(16)) NiBound ModelBound;   // 0x150
    void * m_pvRendererData;   // 0x160
};   // size 0x170

static_assert(sizeof(NiLight) == 0x170, "sizeof(NiLight)");
static_assert(offsetof(NiLight, m_kAmb) == 0x120, "offsetof(NiLight, m_kAmb)");
static_assert(offsetof(NiLight, m_kDiff) == 0x12c, "offsetof(NiLight, m_kDiff)");
static_assert(offsetof(NiLight, m_kSpec) == 0x138, "offsetof(NiLight, m_kSpec)");
static_assert(offsetof(NiLight, m_fDimmer) == 0x144, "offsetof(NiLight, m_fDimmer)");
static_assert(offsetof(NiLight, ModelBound) == 0x150, "offsetof(NiLight, ModelBound)");
static_assert(offsetof(NiLight, m_pvRendererData) == 0x160, "offsetof(NiLight, m_pvRendererData)");
