// Functions of bshavok/bhkCollisionFilter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <stdlib.h>

// @f4 0x141d88e60
namespace ns_bhkCollisionFilter_IsCollisionEnabled_CFilter_CFilter {
class CFilter
{
public:
    __forceinline bool GetNoCollision() const { return ((uiFilter >> 14) & 1) != 0; }
    __forceinline bool GetLinked() const { return (uiFilter >> 15) & 1; }
    __forceinline unsigned int GetGroup() const { return uiFilter & 0xffff0000; }
    __forceinline unsigned int GetLayer() const { return uiFilter & 0x7f; }
    __forceinline unsigned int GetSystemPart() const { return (uiFilter >> 8) & 0x1f; }

    unsigned int uiFilter;
};

class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();

    char m_pad8[0x18 - 0x8];
};

class bhkCollisionFilter : public hknpCollisionFilter
{
public:
    bool IsCollisionEnabled(CFilter aInfoA, CFilter aInfoB) const;

    char m_pad18[0x1c - 0x18];
    unsigned int uiNextGroup;
    unsigned int uiPartFlagA[32];
    unsigned int uiLayerGroupA[64];
    unsigned __int64 iLayerFlagA[64];
    unsigned __int64 ulTriggerVolume;
    unsigned __int64 ulSensor;
};

// src: PC_PDB_2019 0x141d88e60
bool bhkCollisionFilter::IsCollisionEnabled(CFilter aInfoA, CFilter aInfoB) const
{
    unsigned int uiLayerA = aInfoA.GetLayer();
    if (aInfoA.GetNoCollision() || aInfoB.GetNoCollision())
        return false;
    if (!aInfoA.GetGroup() || !aInfoB.GetGroup())
        return true;
    unsigned int uiLayerB = aInfoB.GetLayer();
    if ((aInfoA.uiFilter ^ aInfoB.uiFilter) & 0xffff0000)
    {
        if ((uiLayerA == 30 ? aInfoA.GetLinked() : false) || (uiLayerB == 30 ? aInfoB.GetLinked() : false))
        {
            if (!(ulTriggerVolume & (1ui64 << uiLayerA)) && !(ulTriggerVolume & (1ui64 << uiLayerB)))
                return false;
            return (iLayerFlagA[uiLayerA] & (1ui64 << uiLayerB)) != 0;
        }
        return (iLayerFlagA[uiLayerA] & (1ui64 << uiLayerB)) != 0;
    }
    if (!(iLayerFlagA[uiLayerA] & (1ui64 << uiLayerB)))
        return false;
    if (uiLayerA == 30 ? aInfoA.GetLinked() : false)
        return false;
    if (uiLayerB == 30 ? aInfoB.GetLinked() : false)
        return false;
    if ((aInfoA.uiFilter & aInfoB.uiFilter) & 0x8000)
        return abs(int(aInfoA.GetSystemPart() - aInfoB.GetSystemPart())) != 1;
    if (uiLayerA != 8 && (uiLayerA - 32) > 1)
        return false;
    if (uiLayerB != 8 && (uiLayerB - 32) > 1)
        return false;
    uiLayerA = aInfoA.GetSystemPart();
    uiLayerB = aInfoB.GetSystemPart();
    return (uiPartFlagA[uiLayerA] & (1 << uiLayerB)) != 0;
}
}   // namespace ns_bhkCollisionFilter_IsCollisionEnabled_CFilter_CFilter

// @f4 0x141d88fd0
namespace ns_bhkCollisionFilter_GetDebugColor {
extern const float real_3b808081;

struct Palette
{
    char pad[0x5b0];
    uint32_t colors[128];   // 0x5b0

    void bhkCollisionFilter_GetDebugColor(uint32_t index, float* out);
};

void Palette::bhkCollisionFilter_GetDebugColor(uint32_t index, float* out)
{
    uint32_t c = colors[index & 0x7f];
    float scale = real_3b808081;
    out[0] = (float)(c & 0xff) * scale;
    out[1] = (float)((c >> 8) & 0xff) * scale;
    out[2] = (float)((c >> 16) & 0xff) * scale;
}
}   // namespace ns_bhkCollisionFilter_GetDebugColor
