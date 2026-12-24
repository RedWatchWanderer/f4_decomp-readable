#include "f4_common.h"
#include "Setting.h"

class GameSettingCollection;

extern SettingT<GameSettingCollection> fBlinkDownTime_2;   // fBlinkDownTime
extern SettingT<GameSettingCollection> fBlinkUpTime_2;   // fBlinkUpTime
extern SettingT<GameSettingCollection> fBlinkDelayMin_2;   // fBlinkDelayMin
extern SettingT<GameSettingCollection> fBlinkDelayMax_2;   // fBlinkDelayMax
extern bool bConstantsAllowForBlinking;   // blinking is possible with the present settings
extern float fBlinkDownTimeRecip;   // the speed that goes with fBlinkDownTime

// src: reasoned name (the handler BSFaceGenAnimationData::InitSDM installs for fBlinkDownTime)
void OnBlinkDownTimeChanged(const Setting& setting)
{
    const float time = setting.Float();
    fBlinkDownTimeRecip = time > 0.001f ? 1.0f / time : 0.0f;
    bConstantsAllowForBlinking = fBlinkDownTime_2.Float() > 0.0f && fBlinkUpTime_2.Float() > 0.0f &&
        fBlinkDelayMin_2.Float() > 0.0f && fBlinkDelayMax_2.Float() >= fBlinkDelayMin_2.Float();
}
