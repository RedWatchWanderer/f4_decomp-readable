// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa8380
namespace ns_init_fDeathForceCleared {
// src: PC_PDB_2019 0x142aa8380: fDeathForceCleared. One definition, two functions: its dynamic initializer 0x142aa8380 and its atexit
// destructor 0x142bdf6b0.
SettingT<INISettingCollection> fDeathForceCleared("fDeathForceCleared:Combat", 1.0f);
}   // namespace ns_init_fDeathForceCleared

// @f4 0x142aa8470
namespace ns_init_fINIDetectDoorsForPathingTime {
// src: PC_PDB_2019 0x142aa8470: fINIDetectDoorsForPathingTime. One definition, two functions: its dynamic initializer 0x142aa8470 and its atexit
// destructor 0x142bdf730.
SettingT<INISettingCollection> fINIDetectDoorsForPathingTime("fINIDetectDoorsForPathingTime:Pathing", 0.5f);
}   // namespace ns_init_fINIDetectDoorsForPathingTime

// @f4 0x142aa8520
namespace ns_init_fMotionFeedbackMinAngleDelta {
// src: PC_PDB_2019 0x142aa8520: fMotionFeedbackMinAngleDelta. One definition, two functions: its dynamic initializer 0x142aa8520 and its atexit
// destructor 0x142bdf770.
SettingT<INISettingCollection> fMotionFeedbackMinAngleDelta("fMotionFeedbackMinAngleDelta:Animation", 20.0f);
}   // namespace ns_init_fMotionFeedbackMinAngleDelta

// @f4 0x142aa8590
namespace ns_init_fMotionFeedbackMinSpeed {
// src: PC_PDB_2019 0x142aa8590: fMotionFeedbackMinSpeed. One definition, two functions: its dynamic initializer 0x142aa8590 and its atexit
// destructor 0x142bdf7b0.
SettingT<INISettingCollection> fMotionFeedbackMinSpeed("fMotionFeedbackMinSpeed:Animation", 5.0f);
}   // namespace ns_init_fMotionFeedbackMinSpeed

// @f4 0x142aa8600
namespace ns_init_fMotionFeedbackMinSpeedDelta {
// src: PC_PDB_2019 0x142aa8600: fMotionFeedbackMinSpeedDelta. One definition, two functions: its dynamic initializer 0x142aa8600 and its atexit
// destructor 0x142bdf7f0.
SettingT<INISettingCollection> fMotionFeedbackMinSpeedDelta("fMotionFeedbackMinSpeedDelta:Animation", 25.0f);
}   // namespace ns_init_fMotionFeedbackMinSpeedDelta

// @f4 0x142aa8670
namespace ns_init_fMotionFeedbackMinTime {
// src: PC_PDB_2019 0x142aa8670: fMotionFeedbackMinTime. One definition, two functions: its dynamic initializer 0x142aa8670 and its atexit
// destructor 0x142bdf830.
SettingT<INISettingCollection> fMotionFeedbackMinTime("fMotionFeedbackMinTime:Animation", 0.5f);
}   // namespace ns_init_fMotionFeedbackMinTime

// @f4 0x142aa8720
namespace ns_init_fSpecialIdlePickTime {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fSpecialIdlePickTime_2;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fSpecialIdlePickTime_Animation();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fSpecialIdlePickTime()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fSpecialIdlePickTime_2);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyINISetting_fSpecialIdlePickTime_Animation);
}
}   // namespace ns_init_fSpecialIdlePickTime
