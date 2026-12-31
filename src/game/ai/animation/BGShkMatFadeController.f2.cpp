// Functions of game/ai/animation/BGShkMatFadeController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiAVObject.h"
#include "hkbGeneratorOutput.h"
#include "types/BSShaderUtil.h"

// @f4 0x140f9a9d0  game/ai/animation/BGShkMatFadeController.cpp:53


class BShkFloatController
{
public:
    virtual ~BShkFloatController();
    virtual void UnidentifiedSlot01();
    float GetRawValue(const hkbGeneratorOutput& arOutput) const;  // src: PC_PDB_2019

protected:
    const void* binding;  // src: reasoned name for the controller state preceding its target
    NiAVObject* target;  // src: reasoned name from the scene object receiving the fade
};

class BGShkMatFadeController : public BShkFloatController
{
public:
    virtual void Sync(const hkbGeneratorOutput& arOutput);

private:
    float fLastFade;  // src: PC_PDB_2019
};

extern const float real_7f7fffee;
extern const float real_3f800000;

// src: PC_PDB_2019 0x140f9a9d0
void BGShkMatFadeController::Sync(const hkbGeneratorOutput& arOutput)
{
    NiAVObject* ptarget = target;
    if (!ptarget)
        return;

    const float foriginalValue = GetRawValue(arOutput);
    float fvalue = foriginalValue;
    if (foriginalValue == real_7f7fffee && real_7f7fffee == fLastFade)
        return;

    if (foriginalValue > real_3f800000)
        fvalue = real_3f800000;
    else if (foriginalValue < 0.0f)
        fvalue = 0.0f;

    if (fvalue == fLastFade)
        return;

    const bool bcull = fvalue == 0.0f;
    ptarget->SetAppCulled(bcull);
    fLastFade = foriginalValue;
    if (!bcull)
        BSShaderUtil::SetMaterialAlpha(ptarget, fvalue, false);
}
