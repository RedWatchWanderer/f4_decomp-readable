// Functions of game/interface/hud/HUDMeterBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140a4e680
namespace ns_HUDMeter_SetPercent {
// src: reasoned name unknown; kept as the placeholder.
// A HUD meter's percent update: recompute it and, when it changed (or when forced), push it to the movie clip
// and show the widget for its display time.

struct DisplayObject
{
    void BSGFxObject_SetMemberFloat(const char* member, float value);
};

class Meter
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual float CalculatePercent();

    void HUDComponentBase_EnableWidgetDisplayMS(uint32_t displayTime);
    void HUDMeter_SetPercent(bool force);

    uint8_t unk008[0x1b0 - 0x08];
    DisplayObject clip;
    uint8_t unk1b1[0x320 - 0x1b1];
    float oldPercent;
    uint32_t displayTime;
};

void Meter::HUDMeter_SetPercent(bool force)
{
    float percent = CalculatePercent();
    if (percent != oldPercent || force)
    {
        oldPercent = percent;
        clip.BSGFxObject_SetMemberFloat("Percent", percent / 100.0f);
        HUDComponentBase_EnableWidgetDisplayMS(displayTime);
    }
}
}   // namespace ns_HUDMeter_SetPercent
