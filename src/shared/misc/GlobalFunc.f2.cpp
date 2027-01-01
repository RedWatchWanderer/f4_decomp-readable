// Functions of shared/misc/GlobalFunc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1401cfac0  shared/misc/GlobalFunc.cpp:1329
namespace ns_ConfigureFadeNodeRange {
extern float CELL_WIDTH_FLOAT;
extern float fLODBoundRadiusMult_uValue_str;
extern float fLODFadeOutPercent_uValue_str;
extern float fSkyCellRefFadeDistance_uValue_str;

class NiPoint3 {
public:
    NiPoint3() {}
    float x;
    float y;
    float z;
};

class NiAVObject {
public:
    char cPad00[0xBC];
    float fWorldBoundRadius;
    char cPadC0[0x5C];
    unsigned char cFadeType;
};

class BSFadeNode : public NiAVObject {
public:
    void SetRange(float afNearDist, float afFarDist);
};

class TESObjectREFR {
public:
    static NiPoint3 GetBoundMax(NiAVObject* apObject);
};

// src: PC_PDB_2019 0x1401cfac0
void ConfigureFadeNodeRange(BSFadeNode& arFadeNode, float afCellWidthMultiplier, bool abMaxRange) {
    if (arFadeNode.cFadeType == 10) {
        arFadeNode.SetRange(fSkyCellRefFadeDistance_uValue_str * fLODFadeOutPercent_uValue_str, fSkyCellRefFadeDistance_uValue_str);
        return;
    }
    float fboundSize = arFadeNode.fWorldBoundRadius;
    if (fboundSize < 0.001f) {
        fboundSize = TESObjectREFR::GetBoundMax(&arFadeNode).z * 0.5f;
    }
    float fCellWidth = CELL_WIDTH_FLOAT;
    float fmaxDist = (fCellWidth * afCellWidthMultiplier) * 0.5f - (fCellWidth * 0.5f + fboundSize);
    if (!abMaxRange) {
        float fboundRad = fboundSize * fLODBoundRadiusMult_uValue_str;
        if (fboundSize != 0.0f && fboundRad < fmaxDist) {
            fmaxDist = fboundRad;
        }
    }
    arFadeNode.SetRange(fmaxDist * fLODFadeOutPercent_uValue_str, fmaxDist);
}
}   // namespace ns_ConfigureFadeNodeRange

// @f4 0x1401cfdf0  shared/misc/GlobalFunc.cpp:578
struct Vector4
{
    float r;
    float g;
    float b;
    float a;
};

struct SourceData
{
    void* vtable;
    void* pNodeFilterFunction;
    const void* spBaseTexture;
    void* spPaletteTexture;
    void* spBlockOutTexture;
    uint32_t eTextureClampMode;
    Vector4 FillColor;
};

struct SourceObject;
struct SourceObjectVTable
{
    void* inheritedMethods[59];
    bool (*HasValue)(SourceObject* object);
};

struct SourceObject
{
    const SourceObjectVTable* vtable;
    uint64_t objectState[9];
    const SourceData* pEffectData;
};

struct ValueRequest
{
    uint64_t requestState[39];
    SourceObject* source;
};

struct ValueOutput
{
    Vector4* arColor;
};

extern const void* BSGraphics_gState_pDefaultTextureWhite_m_pObject;

int32_t GlobalFunc_lambda_f103ab6d_operator_call(ValueOutput* output, const ValueRequest& request)
{
    SourceObject* pshaderprop = request.source;
    if (pshaderprop && pshaderprop->vtable->HasValue(pshaderprop))
    {
        const SourceData* data = pshaderprop->pEffectData;
        if (data && data->spBaseTexture == BSGraphics_gState_pDefaultTextureWhite_m_pObject)
        {
            Vector4* value = output->arColor;
            value->r = data->FillColor.r;
            value->g = data->FillColor.g;
            value->b = data->FillColor.b;
            value->a = data->FillColor.a;
        }
    }
    return output->arColor->a > 0.0f;
}

// @f4 0x1401d1f10  gamebryo/corelibs/nimain/NiBound.inl:73
class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

enum PlaneSide { Intersecting, Positive, Negative };

class NiBound {
public:
    PlaneSide WhichSide(const NiPlane& kPlane) const;
    NiPoint3 m_kCenter;
    float radius;
};

// src: NiBound and NiPlane layouts, signed center distance and sphere radius.
PlaneSide NiBound::WhichSide(const NiPlane& kPlane) const
{
    float fDistance = kPlane.m_kNormal.x * m_kCenter.x + kPlane.m_kNormal.y * m_kCenter.y
                   + kPlane.m_kNormal.z * m_kCenter.z - kPlane.m_fConstant;
    if (fDistance <= -radius)
        return Negative;
    return fDistance >= radius ? Positive : Intersecting;
}
