// Functions of bspathfinding/MovementSelectIdleUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b39ae0
namespace ns_init_DEG_15_MovementSelectIdleUtils {
extern float DEG_1_MovementSelectIdleUtils;
extern float real_41700000;
extern float DEG_15_MovementSelectIdleUtils;

void init_DEG_15_MovementSelectIdleUtils()
{
	DEG_15_MovementSelectIdleUtils = real_41700000 * DEG_1_MovementSelectIdleUtils;
}
}   // namespace ns_init_DEG_15_MovementSelectIdleUtils

// @f4 0x142b39b00
namespace ns_init_DEG_1_MovementSelectIdleUtils {
extern float DEG_TO_RAD_MovementSelectIdleUtils;
extern float DEG_1_MovementSelectIdleUtils;

void init_DEG_1_MovementSelectIdleUtils()
{
    DEG_1_MovementSelectIdleUtils = DEG_TO_RAD_MovementSelectIdleUtils;
}
}   // namespace ns_init_DEG_1_MovementSelectIdleUtils

// @f4 0x142b39b20
namespace ns_init_DEG_45_MovementSelectIdleUtils {
extern float DEG_1_MovementSelectIdleUtils;
extern float real_42340000;
extern float DEG_45_MovementSelectIdleUtils;

void init_DEG_45_MovementSelectIdleUtils()
{
	DEG_45_MovementSelectIdleUtils = real_42340000 * DEG_1_MovementSelectIdleUtils;
}
}   // namespace ns_init_DEG_45_MovementSelectIdleUtils

// @f4 0x142b39b40
namespace ns_init_DEG_5_MovementSelectIdleUtils {
extern float DEG_1_MovementSelectIdleUtils;
extern float real_40a00000;
extern float DEG_5_MovementSelectIdleUtils;

void init_DEG_5_MovementSelectIdleUtils()
{
	DEG_5_MovementSelectIdleUtils = real_40a00000 * DEG_1_MovementSelectIdleUtils;
}
}   // namespace ns_init_DEG_5_MovementSelectIdleUtils

// @f4 0x142b39b60
namespace ns_init_fIdleSelectMaxAngleDifferenceInPathSC {
extern float DEG_5_MovementSelectIdleUtils;
extern float fIdleSelectMaxAngleDifferenceInPathSC_MovementSelectIdleUtils;

void init_fIdleSelectMaxAngleDifferenceInPathSC()
{
    fIdleSelectMaxAngleDifferenceInPathSC_MovementSelectIdleUtils = DEG_5_MovementSelectIdleUtils;
}
}   // namespace ns_init_fIdleSelectMaxAngleDifferenceInPathSC

// @f4 0x142b39b80
namespace ns_init_fIdleSelectMovementAngleMaxDifferenceSC {
extern float DEG_45_MovementSelectIdleUtils;
extern float fIdleSelectMovementAngleMaxDifferenceSC_MovementSelectIdleUtils;

void init_fIdleSelectMovementAngleMaxDifferenceSC()
{
    fIdleSelectMovementAngleMaxDifferenceSC_MovementSelectIdleUtils = DEG_45_MovementSelectIdleUtils;
}
}   // namespace ns_init_fIdleSelectMovementAngleMaxDifferenceSC

// @f4 0x142b39c80
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementSelectIdleUtils {
extern float DEG_15_MovementSelectIdleUtils;
extern float fMaxAngleToConsiderForwardC_MovementSelectIdleUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementSelectIdleUtils()
{
    fMaxAngleToConsiderForwardC_MovementSelectIdleUtils = DEG_15_MovementSelectIdleUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementSelectIdleUtils

// @f4 0x142b39d80
namespace ns_init_fPathSelectRotationAngleEpsilonSC {
extern float DEG_15_MovementSelectIdleUtils;
extern float fPathSelectRotationAngleEpsilonSC;

void init_fPathSelectRotationAngleEpsilonSC()
{
    fPathSelectRotationAngleEpsilonSC = DEG_15_MovementSelectIdleUtils;
}
}   // namespace ns_init_fPathSelectRotationAngleEpsilonSC

// @f4 0x142b39e10
namespace ns_init_Movement_Constants_fSmallAngleS_MovementSelectIdleUtils {
extern float DEG_1_MovementSelectIdleUtils;
extern float fSmallAngleS_MovementSelectIdleUtils;

void init_Movement_Constants_fSmallAngleS_MovementSelectIdleUtils()
{
    fSmallAngleS_MovementSelectIdleUtils = DEG_1_MovementSelectIdleUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementSelectIdleUtils

// @f4 0x142b39e30
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementSelectIdleUtils {
extern float DEG_1_MovementSelectIdleUtils;
extern float fSmallAngleSpeedS_MovementSelectIdleUtils;

void init_Movement_Constants_fSmallAngleSpeedS_MovementSelectIdleUtils()
{
    fSmallAngleSpeedS_MovementSelectIdleUtils = DEG_1_MovementSelectIdleUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementSelectIdleUtils

// @f4 0x142c02360
namespace ns_atexit_fMaxAcceptablePercentDesiredSpeedS {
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
extern void* fMaxAcceptablePercentDesiredSpeedS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxAcceptablePercentDesiredSpeed:Pathfinding" (the key of the setting at fMaxAcceptablePercentDesiredSpeedS)
void DestroyINISetting_fMaxAcceptablePercentDesiredSpeed_Pathfinding()
{
	fMaxAcceptablePercentDesiredSpeedS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxAcceptablePercentDesiredSpeedS));
	Setting_dtor(&fMaxAcceptablePercentDesiredSpeedS);
}
}   // namespace ns_atexit_fMaxAcceptablePercentDesiredSpeedS

// @f4 0x142c023a0
namespace ns_atexit_fMaxAcceptablePercentStartSpeedS {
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
extern void* fMaxAcceptablePercentStartSpeedS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxAcceptablePercentStartSpeed:Pathfinding" (the key of the setting at fMaxAcceptablePercentStartSpeedS)
void DestroyINISetting_fMaxAcceptablePercentStartSpeed_Pathfinding()
{
	fMaxAcceptablePercentStartSpeedS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxAcceptablePercentStartSpeedS));
	Setting_dtor(&fMaxAcceptablePercentStartSpeedS);
}
}   // namespace ns_atexit_fMaxAcceptablePercentStartSpeedS

// @f4 0x142c023e0
namespace ns_atexit_fMaxOffsetFromPathToIgnoreSqrSC {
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
extern void* fMaxOffsetFromPathToIgnoreSqrSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxOffsetFromPathToIgnoreSqr:Pathfinding" (the key of the setting at fMaxOffsetFromPathToIgnoreSqrSC)
void DestroyINISetting_fMaxOffsetFromPathToIgnoreSqr_Pathfinding()
{
	fMaxOffsetFromPathToIgnoreSqrSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxOffsetFromPathToIgnoreSqrSC));
	Setting_dtor(&fMaxOffsetFromPathToIgnoreSqrSC);
}
}   // namespace ns_atexit_fMaxOffsetFromPathToIgnoreSqrSC

// @f4 0x142c02420
namespace ns_atexit_fMaxPercentDesiredOrientationAngleToTweenS {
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
extern void* fMaxPercentDesiredOrientationAngleToTweenS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxPercentDesiredOrientationAngleToTween:Pathfinding" (the key of the setting at fMaxPercentDesiredOrientationAngleToTweenS)
void DestroyINISetting_fMaxPercentDesiredOrientationAngleToTween_Pathfinding()
{
	fMaxPercentDesiredOrientationAngleToTweenS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxPercentDesiredOrientationAngleToTweenS));
	Setting_dtor(&fMaxPercentDesiredOrientationAngleToTweenS);
}
}   // namespace ns_atexit_fMaxPercentDesiredOrientationAngleToTweenS

// @f4 0x142c02460
namespace ns_atexit_fPathToAnimLengthMaxMultiplierSC {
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
extern void* fPathToAnimLengthMaxMultiplierSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPathToAnimLengthMaxMultiplier:Pathfinding" (the key of the setting at fPathToAnimLengthMaxMultiplierSC)
void DestroyINISetting_fPathToAnimLengthMaxMultiplier_Pathfinding()
{
	fPathToAnimLengthMaxMultiplierSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fPathToAnimLengthMaxMultiplierSC));
	Setting_dtor(&fPathToAnimLengthMaxMultiplierSC);
}
}   // namespace ns_atexit_fPathToAnimLengthMaxMultiplierSC

// @f4 0x142c024a0
namespace ns_atexit_fWeightOfMovementAnglePercentageToTiesS {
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
extern void* fWeightOfMovementAnglePercentageToTiesS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fWeightOfMovementAnglePercentageToTies:Pathfinding" (the key of the setting at fWeightOfMovementAnglePercentageToTiesS)
void DestroyINISetting_fWeightOfMovementAnglePercentageToTies_Pathfinding()
{
	fWeightOfMovementAnglePercentageToTiesS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fWeightOfMovementAnglePercentageToTiesS));
	Setting_dtor(&fWeightOfMovementAnglePercentageToTiesS);
}
}   // namespace ns_atexit_fWeightOfMovementAnglePercentageToTiesS

// @f4 0x142c024e0
namespace ns_atexit_fWeightOfOrientationPercentageToTiesS {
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
extern void* fWeightOfOrientationPercentageToTiesS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fWeightOfOrientationPercentageToTies:Pathfinding" (the key of the setting at fWeightOfOrientationPercentageToTiesS)
void DestroyINISetting_fWeightOfOrientationPercentageToTies_Pathfinding()
{
	fWeightOfOrientationPercentageToTiesS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fWeightOfOrientationPercentageToTiesS));
	Setting_dtor(&fWeightOfOrientationPercentageToTiesS);
}
}   // namespace ns_atexit_fWeightOfOrientationPercentageToTiesS

// @f4 0x142c02520
namespace ns_atexit_fWeightOfSpeedPercentageToTiesS {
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
extern void* fWeightOfSpeedPercentageToTiesS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fWeightOfSpeedPercentageToTies:Pathfinding" (the key of the setting at fWeightOfSpeedPercentageToTiesS)
void DestroyINISetting_fWeightOfSpeedPercentageToTies_Pathfinding()
{
	fWeightOfSpeedPercentageToTiesS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fWeightOfSpeedPercentageToTiesS));
	Setting_dtor(&fWeightOfSpeedPercentageToTiesS);
}
}   // namespace ns_atexit_fWeightOfSpeedPercentageToTiesS

// @f4 0x142c02560
namespace ns_atexit_fWrongRotationalDirectionAdditiveToTiesS {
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
extern void* fWrongRotationalDirectionAdditiveToTiesS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fWrongRotationalDirectionAdditiveToTies:Pathfinding" (the key of the setting at fWrongRotationalDirectionAdditiveToTiesS)
void DestroyINISetting_fWrongRotationalDirectionAdditiveToTies_Pathfinding()
{
	fWrongRotationalDirectionAdditiveToTiesS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fWrongRotationalDirectionAdditiveToTiesS));
	Setting_dtor(&fWrongRotationalDirectionAdditiveToTiesS);
}
}   // namespace ns_atexit_fWrongRotationalDirectionAdditiveToTiesS
