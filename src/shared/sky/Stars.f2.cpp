// Functions of shared/sky/Stars in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140658fd0
namespace ns_Stars_Update {
class NiRTTI;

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
        T *previous = p;
        T *object = other.p;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            p = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    T *p;
};

class NiMatrix3 {
public:
    void MakeRotation(float fAngle, float x, float y, float z);
    float m[9];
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
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeometry *GetAsGeometry();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void SetHidden(bool abHidden);
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void AttachChild(NiAVObject *apChild, bool abFirstAvail);
    uint8_t pad[0x30 - 0x10];
    NiMatrix3 kRotate;
    uint8_t pad2[0x108 - 0x30 - sizeof(NiMatrix3)];
    uint64_t uiFlags;
    uint8_t pad3[0x128 - 0x110];
    NiAVObject **ppChildren;
    uint16_t usCapacity;
    uint16_t usEndIndex;
    bool IsHidden() const { return (uiFlags >> 5) & 1; }
};

typedef NiAVObject NiNode;

namespace BSResource {
struct Entry {
    unsigned a, b, c;
    volatile unsigned Ctrl;
    void *pStream;
    void *pNext;
    NiPointer<NiNode> Data;
};
}
struct ModelHandle {
    BSResource::Entry *pEntry;
};
extern ModelHandle hStars;
extern void *BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(void *self, void *apRhs);

class Calendar {
public:
    unsigned GetDaysPassed() const;
};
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

struct StarColor {
    float r, g, b;
};
extern StarColor NiColor_BLACK;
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
    void *pCurrentWeather;
    uint8_t pad2[0xf0 - 0x50];
    StarColor kColor;
    uint8_t pad3[0x358 - 0xfc];
    float fHour;
    uint8_t pad4[0x36c - 0x35c];
    unsigned uiMode;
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
            if (spStars.p) {
                spStars.p->uiFlags |= 2;
                pRoot->AttachChild(spStars.p, true);
            } else if (pRoot) {
                pRoot->uiFlags &= ~0x20ULL;
            }
            BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(&hStars, 0);
        }
        if (hStars.pEntry)
            return;
    }
    float fHour = apSky->fHour;
    fAlpha = 0.0f;
    SkyObject::Update(apSky, afSecondsPassed);
    if (apSky->uiMode - 2 > 1)
        return;
    if (!pRoot->IsHidden()) {
        pRoot->SetHidden(true);
        return;
    }
    float fSunsetBegin = apSky->GetSunsetBegin();
    float fEndSunsetColors = apSky->GetEndSunsetColors();
    float fSunriseEnd = apSky->GetSunriseEnd();
    float fBeginSunriseColors = apSky->GetBeginSunriseColors();
    float fSunsetStart = fEndSunsetColors - (fEndSunsetColors - fSunsetBegin) * 0.5f;
    float fSunriseStop = fSunriseEnd - (fSunriseEnd - fBeginSunriseColors) * 0.5f;
    if (fBeginSunriseColors < fHour && fHour < fSunriseStop)
        fAlpha = (fSunriseStop - fHour) / (fSunriseStop - fBeginSunriseColors);
    else if (fSunriseStop <= fHour && fHour <= fSunsetStart)
        fAlpha = 0.0f;
    else if (fSunsetStart < fHour && fHour < fEndSunsetColors)
        fAlpha = (fHour - fSunsetStart) / (fEndSunsetColors - fSunsetStart);
    else
        fAlpha = 1.0f;
    if (fAlpha > 0.0f && !(NiColor_BLACK.r == apSky->kColor.r && NiColor_BLACK.g == apSky->kColor.g && NiColor_BLACK.b == apSky->kColor.b)) {
        pRoot->SetHidden(false);
        unsigned count = spStars.p ? spStars.p->usEndIndex : 0;
        for (unsigned i = 0; i < count; i++) {
            NiAVObject *pChild = spStars.p->ppChildren[i];
            if (pChild) {
                BSGeometry *pGeom = pChild->GetAsGeometry();
                if (pGeom && pGeom->spShaderProperty && pGeom->spShaderProperty->GetRTTI() == &BSSkyShaderProperty_ms_RTTI && pGeom->spShaderProperty) {
                    BSSkyShaderProperty *pProp = (BSSkyShaderProperty *)pGeom->spShaderProperty;
                    pProp->r = apSky->kColor.r;
                    pProp->g = apSky->kColor.g;
                    pProp->b = apSky->kColor.b;
                    pProp->a = fAlpha;
                }
            }
        }
        float fCurrentHour = apSky->fHour;
        float fTime = fCurrentHour * 0.0416666679f + (float)BSTSingletonSDMBase_pinstanceS_Calendar->GetDaysPassed();
        float fRotateDays = fStarsRotateDays.uValue.f;
        float fAngle = fmodf(fTime, fRotateDays) * 6.2831855f / fRotateDays;
        NiPoint3 kAxis(fStarsRotateXAxis.uValue.f, fStarsRotateYAxis.uValue.f, fStarsRotateZAxis.uValue.f);
        kAxis.Unitize();
        if (spStars.p)
            spStars.p->kRotate.MakeRotation(fAngle, kAxis.x, kAxis.y, kAxis.z);
    } else {
        pRoot->SetHidden(true);
    }
}
}   // namespace ns_Stars_Update
