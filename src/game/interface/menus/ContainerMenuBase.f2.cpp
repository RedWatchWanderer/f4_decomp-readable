// Functions of game/interface/menus/ContainerMenuBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x140b0aa80  game/interface/menus/ContainerMenuBase.cpp:823
// src: PC_PDB_2019 0x140b0aa80
extern const float fContainerMenu_ThumbstickAxisMin_uValue_str; // thumbstick dead zone (0.35)
extern const float fContainerMenu_MaxZoomDistance_uValue_str; // maximum zoom (40.0)
extern const float fContainerMenu_ThumbstickToZoomSpeed_uValue_str; // zoom speed (35.0)
extern const float fContainerMenu_MinZoomDistance_uValue_str; // minimum zoom (-40.0)
extern float nsContainerMenuBase_CurrentZoom;       // current zoom
extern float nsContainerMenuBase_FrameTimeDelta;       // frame time

class IDEvent
{
public:
    char pad00[0x24];
    int iHandled;          // +0x24
    char pad28[0x8];
    unsigned int uiIDCode; // +0x30
    unsigned int pad34;
};

class ThumbstickEvent : public IDEvent
{
public:
    float fXValue;         // +0x38
    float fYValue;         // +0x3c
};

class Inventory3DManager
{
public:
    bool GetModelAvailable() const;
    void Zoom(float afDelta);
};

class ContainerMenuBase
{
public:
    virtual void HandleEvent(const ThumbstickEvent* apEvent);
    char pad008[0x290 - 0x8];
    Inventory3DManager kInventory3D; // +0x290
};

void ContainerMenuBase::HandleEvent(const ThumbstickEvent* apEvent)
{
    if (apEvent->uiIDCode == 0xc && kInventory3D.GetModelAvailable())
    {
        float dy = apEvent->fYValue;
        if (fabsf(dy) > fContainerMenu_ThumbstickAxisMin_uValue_str)
        {
            float newZoom = nsContainerMenuBase_CurrentZoom - nsContainerMenuBase_FrameTimeDelta * dy * fContainerMenu_ThumbstickToZoomSpeed_uValue_str;
            if (newZoom > fContainerMenu_MaxZoomDistance_uValue_str)
                newZoom = fContainerMenu_MaxZoomDistance_uValue_str;
            else if (newZoom < fContainerMenu_MinZoomDistance_uValue_str)
                newZoom = fContainerMenu_MinZoomDistance_uValue_str;
            float realDelta = newZoom - nsContainerMenuBase_CurrentZoom;
            if (fabsf(realDelta) > 0.0f)
            {
                nsContainerMenuBase_CurrentZoom = newZoom;
                kInventory3D.Zoom(realDelta);
            }
            const_cast<ThumbstickEvent*>(apEvent)->iHandled = 2;
        }
    }
}
