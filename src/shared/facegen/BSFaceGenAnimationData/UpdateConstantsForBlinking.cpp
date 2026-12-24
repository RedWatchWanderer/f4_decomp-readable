#include "f4_common.h"
#include "Setting.h"

class GameSettingCollection;

extern SettingT<GameSettingCollection> fBlinkDownTime_2;   // fBlinkDownTime
extern SettingT<GameSettingCollection> fBlinkUpTime_2;   // fBlinkUpTime
extern SettingT<GameSettingCollection> fBlinkDelayMin_2;   // fBlinkDelayMin
extern SettingT<GameSettingCollection> fBlinkDelayMax_2;   // fBlinkDelayMax
extern bool bConstantsAllowForBlinking;   // blinking is possible with the present settings

// src: reasoned name (the handler BSFaceGenAnimationData::InitSDM installs for fBlinkDelayMin and fBlinkDelayMax)
void OnBlinkDelayChanged(const Setting& setting)
{
    bConstantsAllowForBlinking = fBlinkDownTime_2.Float() > 0.0f && fBlinkUpTime_2.Float() > 0.0f &&
        fBlinkDelayMin_2.Float() > 0.0f && fBlinkDelayMax_2.Float() >= fBlinkDelayMin_2.Float();
}
