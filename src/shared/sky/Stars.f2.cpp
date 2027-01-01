// Functions of shared/sky/Stars in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <math.h>
#include "NiMatrix3.h"
#include "types/NiRTTI.h"
#include "types/Calendar.h"
#include "types/TESWeather.h"

// @f4 0x140658fd0  shared/sky/Stars.cpp:116
namespace ns_Stars_Update {

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    virtual const NiRTTI *GetRTTI() const;
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }
    volatile long refCount;
};

template <class T> class NiPointer {
public:
    NiPointer &operator=(const NiPointer &other) {
        T *previous = m_pObject;
        T *object = other.m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    T *m_pObject;
};


class BSGeometry : public NiRefObject {
public:
    uint8_t pad[0x138 - 0x10];
    NiRefObject *spShaderProperty;
};

class NiAVObject : public NiRefObject {
public:
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry *GetAsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool abHidden);
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(NiAVObject *apChild, bool abFirstAvail);
    uint8_t pad[0x30 - 0x10];
    NiMatrix3 m_kLocal_m_Rotate;
    uint8_t pad2[0x108 - 0x30 - sizeof(NiMatrix3)];
    uint64_t m_uFlags;
    uint8_t pad3[0x128 - 0x110];
    NiAVObject **m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
    bool IsHidden() const { return (m_uFlags >> 5) & 1; }
};

typedef NiAVObject NiNode;

namespace BSResource {
struct Entry {
    unsigned NameID_uiFile, NameID_uiExt, NameID_uiDir;
    volatile unsigned Ctrl;
    void *pStream;
    void *pNext;
    NiPointer<NiNode> Data;
};
}
struct BSResource_RHandleType {
    BSResource::Entry *pEntry;
};
extern BSResource_RHandleType hStars;
extern void *BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(void *self, void *apRhs);

extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;

struct NiPoint3 {
    float x, y, z;
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float Length() const { return sqrtf(x * x + y * y + z * z); }
    float Unitize() {
        float fLength = Length();
        if (fLength > 1e-6f) {
            float fRecip = 1.0f / fLength;
            x *= fRecip;
            y *= fRecip;
            z *= fRecip;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
            fLength = 0.0f;
        }
        return fLength;
    }
};

struct NiColor {
    float r, g, b;
};
extern NiColor NiColor_BLACK;
extern const NiRTTI BSSkyShaderProperty_ms_RTTI;

class BSSkyShaderProperty : public NiRefObject {
public:
    uint8_t pad[0x70 - 0x10];
    float r, g, b, a;
};

class Sky {
public:
    float GetSunsetBegin();
    float GetEndSunsetColors();
    float GetSunriseEnd();
    float GetBeginSunriseColors();
    uint8_t pad[0x48];
    TESWeather* pCurrentWeather;
    uint8_t pad2[0xf0 - 0x50];
    NiColor kColor;
    uint8_t pad3[0x358 - 0xfc];
    float fCurrentGameHour;
    uint8_t pad4[0x36c - 0x35c];
    unsigned eMode;
};

class SkyObject {
public:
    virtual void Update(Sky *apSky, float afSecondsPassed);
    NiNode *pRoot;
};

class Stars : public SkyObject {
public:
    virtual void Update(Sky *apSky, float afSecondsPassed);
    NiPointer<NiNode> spStars;
    float fAlpha;
};

extern SettingT<GameSettingCollection> fStarsRotateDays;
extern SettingT<GameSettingCollection> fStarsRotateXAxis;
extern SettingT<GameSettingCollection> fStarsRotateYAxis;
extern SettingT<GameSettingCollection> fStarsRotateZAxis;

// src: PC_PDB_2019 0x140658fd0
void Stars::Update(Sky *apSky, float afSecondsPassed) {
    if (!apSky->pCurrentWeather)
        return;
    if (hStars.pEntry) {
        unsigned state = hStars.pEntry->Ctrl & 0x70000000;
        if (state == 0x30000000 || state == 0x40000000) {
            spStars = hStars.pEntry->Data;
            if (spStars.m_pObject) {
                spStars.m_pObject->m_uFlags |= 2;
                pRoot->AttachChild(spStars.m_pObject, true);
            } else if (pRoot) {
                pRoot->m_uFlags &= ~0x20ULL;
            }
            BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(&hStars, 0);
        }
        if (hStars.pEntry)
            return;
    }
    float fhour = apSky->fCurrentGameHour;
    fAlpha = 0.0f;
    SkyObject::Update(apSky, afSecondsPassed);
    if (apSky->eMode - 2 > 1)
        return;
    if (!pRoot->IsHidden()) {
        pRoot->SetAppCulled(true);
        return;
    }
    float fSunsetBegin = apSky->GetSunsetBegin();
    float fSunsetEnd = apSky->GetEndSunsetColors();
    float fSunriseEnd = apSky->GetSunriseEnd();
    float fBeginSunriseColors = apSky->GetBeginSunriseColors();
    float fBeginFadeIn = fSunsetEnd - (fSunsetEnd - fSunsetBegin) * 0.5f;
    float fEndFadeOut = fSunriseEnd - (fSunriseEnd - fBeginSunriseColors) * 0.5f;
    if (fBeginSunriseColors < fhour && fhour < fEndFadeOut)
        fAlpha = (fEndFadeOut - fhour) / (fEndFadeOut - fBeginSunriseColors);
    else if (fEndFadeOut <= fhour && fhour <= fBeginFadeIn)
        fAlpha = 0.0f;
    else if (fBeginFadeIn < fhour && fhour < fSunsetEnd)
        fAlpha = (fhour - fBeginFadeIn) / (fSunsetEnd - fBeginFadeIn);
    else
        fAlpha = 1.0f;
    if (fAlpha > 0.0f && !(NiColor_BLACK.r == apSky->kColor.r && NiColor_BLACK.g == apSky->kColor.g && NiColor_BLACK.b == apSky->kColor.b)) {
        pRoot->SetAppCulled(false);
        unsigned uicount = spStars.m_pObject ? spStars.m_pObject->m_kChildren_m_usSize : 0;
        for (unsigned i = 0; i < uicount; i++) {
            NiAVObject *pchild = spStars.m_pObject->m_kChildren_m_pBase[i];
            if (pchild) {
                BSGeometry *pGeom = pchild->GetAsGeometry();
                if (pGeom && pGeom->spShaderProperty && pGeom->spShaderProperty->GetRTTI() == &BSSkyShaderProperty_ms_RTTI && pGeom->spShaderProperty) {
                    BSSkyShaderProperty *pStarsProp = (BSSkyShaderProperty *)pGeom->spShaderProperty;
                    pStarsProp->r = apSky->kColor.r;
                    pStarsProp->g = apSky->kColor.g;
                    pStarsProp->b = apSky->kColor.b;
                    pStarsProp->a = fAlpha;
                }
            }
        }
        float fCurrentHour = apSky->fCurrentGameHour;
        float felapsed = fCurrentHour * 0.0416666679f + (float)BSTSingletonSDMBase_pinstanceS_Calendar->GetDaysPassed();
        float fRotateDays = fStarsRotateDays.uValue.f;
        float fAngle = fmodf(felapsed, fRotateDays) * 6.2831855f / fRotateDays;
        NiPoint3 kAxis(fStarsRotateXAxis.uValue.f, fStarsRotateYAxis.uValue.f, fStarsRotateZAxis.uValue.f);
        kAxis.Unitize();
        if (spStars.m_pObject)
            spStars.m_pObject->m_kLocal_m_Rotate.MakeRotation(fAngle, kAxis.x, kAxis.y, kAxis.z);
    } else {
        pRoot->SetAppCulled(true);
    }
}
}   // namespace ns_Stars_Update
