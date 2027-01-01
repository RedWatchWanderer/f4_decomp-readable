// Functions of bsgraphics/BSGraphicsRenderTargetManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <stdint.h>

// @f4 0x141d31b90  bsgraphics/BSGraphicsRenderTargetManager.cpp:450
namespace BSGraphics
{
// src: reasoned layout (the dynamic-resolution state of the render target manager, from 0xf88)
class RenderTargetManager
{
public:
    void UpdateDynamicResolution(const NiPoint3& arEye, const NiPoint3& arOldEye, const NiPoint3& arDirection,
                       const NiPoint3& arOldDirection);

    unsigned char ucRenderTargetData[0xf88];
    float fDynamicWidthRatio;          // 0xf88
    float fDynamicHeightRatio;         // 0xf8c
    float fLowestWidthRatio;           // 0xf90
    float fLowestHeightRatio;          // 0xf94
    float fRatioIncreasePerSeconds;      // 0xf98
    float fRatioDecreasePerSeconds;      // 0xf9c
    float fMovementDelta;            // 0xfa0
    bool bIncreaseResolution;                  // 0xfa4
    bool bFreezeResolution;                   // 0xfa5
    bool bUpdateResolutionOnlyWhenMoving;      // 0xfa6
    bool bUseDynamicResolutionViewportAsDefaultViewport;                     // 0xfa7
    bool bIsDynamicResolutionCurrentlyActivated;            // 0xfa8
    unsigned int iNbFramePause;   // 0xfac
    unsigned int iNbFramesSinceLastIncrease;         // 0xfb0
    unsigned int uiDynamicResolutionDisabled;     // 0xfb4
};
}

// src: reasoned (each component within the tolerance)
inline bool IsWithinTolerance(const NiPoint3& arA, const NiPoint3& arB, float afTolerance)
{
    return fabsf(arA.x - arB.x) < afTolerance && fabsf(arA.y - arB.y) < afTolerance &&
           fabsf(arA.z - arB.z) < afTolerance;
}

// src: reasoned (the game clears the low 14 mantissa bits of the ratio)
inline float QuantizeRatio(float afRatio)
{
    *reinterpret_cast<unsigned int*>(&afRatio) &= ~0x3fffu;
    return afRatio;
}

// src: PDB 1.10.155 (name) (no PDB name: steps the dynamic-resolution ratios by camera motion and a frame interval)
void BSGraphics::RenderTargetManager::UpdateDynamicResolution(const NiPoint3& aCurrentWorldPos, const NiPoint3& aPreviousWorldPos,
                                                    const NiPoint3& aCurrentWorldDir, const NiPoint3& aPreviousWorldDir)
{
    if (uiDynamicResolutionDisabled) {
        fDynamicHeightRatio = 1.0f;
        fDynamicWidthRatio = 1.0f;
        bIncreaseResolution = true;
    } else {
        bool isMoving = false;
        if (!IsWithinTolerance(aCurrentWorldPos, aPreviousWorldPos, fMovementDelta) ||
            !IsWithinTolerance(aCurrentWorldDir, aPreviousWorldDir, fMovementDelta * 0.05f))
            isMoving = true;
        if (!bFreezeResolution) {
            if (bIncreaseResolution) {
                if (iNbFramesSinceLastIncrease >= iNbFramePause && (!bUpdateResolutionOnlyWhenMoving || isMoving)) {
                    fDynamicHeightRatio = QuantizeRatio(fDynamicHeightRatio + fRatioIncreasePerSeconds);
                    fDynamicWidthRatio = QuantizeRatio(fDynamicWidthRatio + fRatioIncreasePerSeconds);
                    fDynamicHeightRatio = fDynamicHeightRatio > 1.0f ? 1.0f : fDynamicHeightRatio;
                    fDynamicWidthRatio = fDynamicWidthRatio > 1.0f ? 1.0f : fDynamicWidthRatio;
                    iNbFramesSinceLastIncrease = 0;
                } else {
                    ++iNbFramesSinceLastIncrease;
                }
            } else {
                fDynamicHeightRatio -= fRatioDecreasePerSeconds;
                fDynamicWidthRatio -= fRatioDecreasePerSeconds;
                fDynamicHeightRatio = QuantizeRatio(fDynamicHeightRatio < fLowestHeightRatio ? fLowestHeightRatio
                                                                                             : fDynamicHeightRatio);
                fDynamicWidthRatio = QuantizeRatio(fDynamicWidthRatio < fLowestWidthRatio ? fLowestWidthRatio
                                                                                          : fDynamicWidthRatio);
            }
        } else {
            fDynamicHeightRatio = QuantizeRatio(fLowestHeightRatio);
            fDynamicWidthRatio = QuantizeRatio(fLowestWidthRatio);
        }
    }
    bIsDynamicResolutionCurrentlyActivated = fDynamicHeightRatio != 1.0f || fDynamicWidthRatio != 1.0f;
}

// @f4 0x141d31df0
void BSGraphics_RenderTargetManager_UpdateDynamicResolution_part(uint64_t arg1, uint64_t arg2, float arg3)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0xf8c);
    if (!(arg3 != value1)) {
        const float value91 = *reinterpret_cast<const float*>(arg1 + 0xf88);
        if (!(arg3 != value91)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0xfa8) = 0;
        } else {
            *reinterpret_cast<uint8_t*>(arg1 + 0xfa8) = 1;
        }
    } else {
        *reinterpret_cast<uint8_t*>(arg1 + 0xfa8) = 1;
    }
}
