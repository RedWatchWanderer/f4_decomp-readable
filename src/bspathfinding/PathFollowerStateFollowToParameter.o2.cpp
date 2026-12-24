// Functions of bspathfinding/PathFollowerStateFollowToParameter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b40750
namespace ns_init_DEG_15_PathFollowerStateFollowToParameter {
extern float DEG_1_PathFollowerStateFollowToParameter;
extern float DEG_15_PathFollowerStateFollowToParameter;

// Derives one global setting from another at startup.
void init_DEG_15_PathFollowerStateFollowToParameter()
{
    DEG_15_PathFollowerStateFollowToParameter = DEG_1_PathFollowerStateFollowToParameter * 15.0f;
}
}   // namespace ns_init_DEG_15_PathFollowerStateFollowToParameter

// @f4 0x142b40770
namespace ns_init_DEG_1_PathFollowerStateFollowToParameter {
extern float DEG_TO_RAD_PathFollowerStateFollowToParameter;
extern float DEG_1_PathFollowerStateFollowToParameter;

void init_DEG_1_PathFollowerStateFollowToParameter()
{
    DEG_1_PathFollowerStateFollowToParameter = DEG_TO_RAD_PathFollowerStateFollowToParameter;
}
}   // namespace ns_init_DEG_1_PathFollowerStateFollowToParameter

// @f4 0x142b40790
namespace ns_init_MaxAngleDifferenceBetweenMomentumAndPathTangentToTweenOutSC {
extern float DEG_15_PathFollowerStateFollowToParameter;
extern float MaxAngleDifferenceBetweenMomentumAndPathTangentToTweenOutSC;

void init_MaxAngleDifferenceBetweenMomentumAndPathTangentToTweenOutSC()
{
    MaxAngleDifferenceBetweenMomentumAndPathTangentToTweenOutSC = DEG_15_PathFollowerStateFollowToParameter;
}
}   // namespace ns_init_MaxAngleDifferenceBetweenMomentumAndPathTangentToTweenOutSC

// @f4 0x142b407b0
namespace ns_init_bPathFollowerTweenBackToPathCenter {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bPathFollowerTweenBackToPathCenter_2;   // INISetting "bPathFollowerTweenBackToPathCenter:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bPathFollowerTweenBackToPathCenter();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPathFollowerTweenBackToPathCenter:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bPathFollowerTweenBackToPathCenter:Pathfinding" (the key of the setting at bPathFollowerTweenBackToPathCenter_2)
void InitINISetting_bPathFollowerTweenBackToPathCenter_Pathfinding()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bPathFollowerTweenBackToPathCenter_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bPathFollowerTweenBackToPathCenter);
}
}   // namespace ns_init_bPathFollowerTweenBackToPathCenter

// @f4 0x142b40880
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateFollowToParameter {
extern float DEG_15_PathFollowerStateFollowToParameter;
extern float fMaxAngleToConsiderForwardC_PathFollowerStateFollowToParameter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateFollowToParameter()
{
    fMaxAngleToConsiderForwardC_PathFollowerStateFollowToParameter = DEG_15_PathFollowerStateFollowToParameter;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateFollowToParameter

// @f4 0x142b408a0
namespace ns_init_Movement_Constants_fSmallAngleS_PathFollowerStateFollowToParameter {
extern float DEG_1_PathFollowerStateFollowToParameter;
extern float fSmallAngleS_PathFollowerStateFollowToParameter;

void init_Movement_Constants_fSmallAngleS_PathFollowerStateFollowToParameter()
{
    fSmallAngleS_PathFollowerStateFollowToParameter = DEG_1_PathFollowerStateFollowToParameter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PathFollowerStateFollowToParameter

// @f4 0x142b408c0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateFollowToParameter {
extern float DEG_1_PathFollowerStateFollowToParameter;
extern float fSmallAngleSpeedS_PathFollowerStateFollowToParameter;

void init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateFollowToParameter()
{
    fSmallAngleSpeedS_PathFollowerStateFollowToParameter = DEG_1_PathFollowerStateFollowToParameter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateFollowToParameter

// @f4 0x142c040c0
namespace ns_atexit_bPathFollowerTweenBackToPathCenter {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bPathFollowerTweenBackToPathCenter_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bPathFollowerTweenBackToPathCenter:Pathfinding" (the key of the setting at bPathFollowerTweenBackToPathCenter_2)
void DestroyINISetting_bPathFollowerTweenBackToPathCenter_Pathfinding()
{
	bPathFollowerTweenBackToPathCenter_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bPathFollowerTweenBackToPathCenter_2));
	Setting_dtor(&bPathFollowerTweenBackToPathCenter_2);
}
}   // namespace ns_atexit_bPathFollowerTweenBackToPathCenter

// @f4 0x142c04100
namespace ns_atexit_fDistFromPathForFollowingRadiusMultSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fDistFromPathForFollowingRadiusMultSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDistFromPathForFollowingRadiusMult:Pathfinding" (the key of the setting at fDistFromPathForFollowingRadiusMultSC)
void DestroyINISetting_fDistFromPathForFollowingRadiusMult_Pathfinding()
{
	fDistFromPathForFollowingRadiusMultSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fDistFromPathForFollowingRadiusMultSC));
	Setting_dtor(&fDistFromPathForFollowingRadiusMultSC);
}
}   // namespace ns_atexit_fDistFromPathForFollowingRadiusMultSC
