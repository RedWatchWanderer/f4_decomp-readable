// Functions of bsshader/ImageSpaceEffectDepthOfFieldSplitScreen in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1428d1f80
namespace ns_ImageSpaceEffectDepthOfFieldSplitScreen_IsActive {
struct PassMask
{
    void* vtable;
    bool* entries;
    unsigned short capacity;
    unsigned short extent;
    unsigned short occupied;
    unsigned short growBy;

    void SetAt(unsigned short index, bool enabled)
    {
        if (index >= extent) {
            extent = index + 1;
            if (enabled)
                ++occupied;
        } else if (entries[index]) {
            if (!enabled)
                --occupied;
        } else if (enabled) {
            ++occupied;
        }
        entries[index] = enabled;
    }
};

struct RenderPasses
{
    unsigned char renderState[0xb0];
    PassMask passes;
};

struct SecondaryEffect
{
    unsigned char properties[0x40];
    float strength;
};

struct EffectState
{
    unsigned char properties[0x70];
    SecondaryEffect* secondary;
    unsigned char parameters[0x94];
    float strength;
};

extern unsigned int BSShaderManager_St_uiCameraInWaterState;
extern EffectState* ImageSpaceManager_pInstance;
extern bool bDoDepthOfField_uValue_str;

bool ImageSpaceEffectDepthOfFieldSplitScreen_IsActive(RenderPasses* renderer)
{
    bool active = BSShaderManager_St_uiCameraInWaterState == 1 || BSShaderManager_St_uiCameraInWaterState == 2;
    bool primary = ImageSpaceManager_pInstance->strength > 0.0f;
    bool secondary = ImageSpaceManager_pInstance->secondary ? ImageSpaceManager_pInstance->secondary->strength > 0.0f : false;
    if (active) {
        if (primary) {
            renderer->passes.SetAt(0, true);
            renderer->passes.SetAt(1, true);
            renderer->passes.SetAt(2, true);
            renderer->passes.SetAt(3, true);
            renderer->passes.SetAt(4, true);
            renderer->passes.SetAt(5, false);
            renderer->passes.SetAt(6, false);
        } else {
            renderer->passes.SetAt(0, true);
            renderer->passes.SetAt(1, false);
            renderer->passes.SetAt(2, true);
            renderer->passes.SetAt(3, false);
            renderer->passes.SetAt(4, true);
            renderer->passes.SetAt(5, true);
            renderer->passes.SetAt(6, false);
        }
    } else {
        renderer->passes.SetAt(0, false);
        renderer->passes.SetAt(1, false);
        renderer->passes.SetAt(2, false);
        renderer->passes.SetAt(3, false);
        renderer->passes.SetAt(4, false);
        renderer->passes.SetAt(5, true);
        renderer->passes.SetAt(6, true);
    }
    return (primary || secondary) && bDoDepthOfField_uValue_str && active;
}
}   // namespace ns_ImageSpaceEffectDepthOfFieldSplitScreen_IsActive
