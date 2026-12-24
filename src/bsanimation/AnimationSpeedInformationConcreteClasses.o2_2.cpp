// Functions of bsanimation/AnimationSpeedInformationConcreteClasses in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfc7d0
namespace ns_atexit_CollectionAnimationSpeedContourNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CollectionAnimationSpeedContourNameSC_AnimationSpeedInformationConcreteClasses;
void BSFixedString_dtor(void *object);

void atexit_CollectionAnimationSpeedContourNameSC() { BSFixedString_dtor(&CollectionAnimationSpeedContourNameSC_AnimationSpeedInformationConcreteClasses); }
}   // namespace ns_atexit_CollectionAnimationSpeedContourNameSC

// @f4 0x142bfc7e0
namespace ns_atexit_IndividualClipAnimationSpeedContourNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IndividualClipAnimationSpeedContourNameSC_AnimationSpeedInformationConcreteClasses;
void BSFixedString_dtor(void *object);

void atexit_IndividualClipAnimationSpeedContourNameSC() { BSFixedString_dtor(&IndividualClipAnimationSpeedContourNameSC_AnimationSpeedInformationConcreteClasses); }
}   // namespace ns_atexit_IndividualClipAnimationSpeedContourNameSC

// @f4 0x142bfc7f0
namespace ns_atexit_SpeedSampledAnimationSpeedContourNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SpeedSampledAnimationSpeedContourNameSC_AnimationSpeedInformationConcreteClasses;
void BSFixedString_dtor(void *object);

void atexit_SpeedSampledAnimationSpeedContourNameSC() { BSFixedString_dtor(&SpeedSampledAnimationSpeedContourNameSC_AnimationSpeedInformationConcreteClasses); }
}   // namespace ns_atexit_SpeedSampledAnimationSpeedContourNameSC

// @f4 0x142bfc800
namespace ns_atexit_fMaxSpeedAdjustmentPercentS {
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
extern void* fMaxSpeedAdjustmentPercentS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxSpeedAdjustmentPercent:Animation" (the key of the setting at fMaxSpeedAdjustmentPercentS)
void DestroyINISetting_fMaxSpeedAdjustmentPercent_Animation()
{
	fMaxSpeedAdjustmentPercentS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxSpeedAdjustmentPercentS));
	Setting_dtor(&fMaxSpeedAdjustmentPercentS);
}
}   // namespace ns_atexit_fMaxSpeedAdjustmentPercentS

// @f4 0x142bfc840
namespace ns_atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerCollectionAnimationSpeedContour {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_AnimationSpeedContour_vftable;
extern void* registerCollectionAnimationSpeedContour_AnimationSpeedInformationConcreteClasses;

void atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerCollectionAnimationSpeedContour()
{
    registerCollectionAnimationSpeedContour_AnimationSpeedInformationConcreteClasses = &IBSTCreator_AnimationSpeedContour_vftable;
}
}   // namespace ns_atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerCollectionAnimationSpeedContour

// @f4 0x142bfc850
namespace ns_atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerIndividualClipAnimationSpeedContour {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_AnimationSpeedContour_vftable;
extern void* registerIndividualClipAnimationSpeedContour_AnimationSpeedInformationConcreteClasses;

void atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerIndividualClipAnimationSpeedContour()
{
    registerIndividualClipAnimationSpeedContour_AnimationSpeedInformationConcreteClasses = &IBSTCreator_AnimationSpeedContour_vftable;
}
}   // namespace ns_atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerIndividualClipAnimationSpeedContour

// @f4 0x142bfc860
namespace ns_atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerSpeedSampledAnimationSpeedContour {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_AnimationSpeedContour_vftable;
extern void* registerSpeedSampledAnimationSpeedContour_AnimationSpeedInformationConcreteClasses;

void atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerSpeedSampledAnimationSpeedContour()
{
    registerSpeedSampledAnimationSpeedContour_AnimationSpeedInformationConcreteClasses = &IBSTCreator_AnimationSpeedContour_vftable;
}
}   // namespace ns_atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerSpeedSampledAnimationSpeedContour
