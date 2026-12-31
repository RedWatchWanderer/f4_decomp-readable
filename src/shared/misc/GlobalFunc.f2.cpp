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
    float x;
    float y;
    float z;
    float w;
};

struct SourceData
{
    void* vtable;
    void* owner;
    const void* type;
    void* context;
    void* payload;
    uint32_t flags;
    Vector4 value;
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
    const SourceData* data;
};

struct ValueRequest
{
    uint64_t requestState[39];
    SourceObject* source;
};

struct ValueOutput
{
    Vector4* value;
};

extern const void* BSGraphics_gState_pDefaultTextureWhite_m_pObject;

int32_t GlobalFunc_lambda_f103ab6d_operator_call(ValueOutput* output, const ValueRequest& request)
{
    SourceObject* pshaderprop = request.source;
    if (pshaderprop && pshaderprop->vtable->HasValue(pshaderprop))
    {
        const SourceData* data = pshaderprop->data;
        if (data && data->type == BSGraphics_gState_pDefaultTextureWhite_m_pObject)
        {
            Vector4* value = output->value;
            value->x = data->value.x;
            value->y = data->value.y;
            value->z = data->value.z;
            value->w = data->value.w;
        }
    }
    return output->value->w > 0.0f;
}

// @f4 0x1401d1f10  gamebryo/corelibs/nimain/NiBound.inl:73
class NiPlane {
public:
    NiPoint3 normal;
    float constant;
};

enum PlaneSide { Intersecting, Positive, Negative };

class NiBound {
public:
    PlaneSide WhichSide(const NiPlane& kPlane) const;
    NiPoint3 center;
    float radius;
};

// src: NiBound and NiPlane layouts, signed center distance and sphere radius.
PlaneSide NiBound::WhichSide(const NiPlane& kPlane) const
{
    float fDistance = kPlane.normal.x * center.x + kPlane.normal.y * center.y
                   + kPlane.normal.z * center.z - kPlane.constant;
    if (fDistance <= -radius)
        return Negative;
    return fDistance >= radius ? Positive : Intersecting;
}
