// Functions of bshavok/BSClothUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x142af8000
namespace ns_init_BSClothUtils_bDrawClothDeformedBones {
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
extern Setting BSClothUtils_bDrawClothDeformedBones;   // INISetting "bDrawClothDeformedBones:Cloth"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSClothUtils_bDrawClothDeformedBones();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawClothDeformedBones:Cloth": registers it with the INISettingCollection.
// src: STRING "bDrawClothDeformedBones:Cloth" (the key of the setting at BSClothUtils_bDrawClothDeformedBones)
void InitINISetting_bDrawClothDeformedBones_Cloth()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSClothUtils_bDrawClothDeformedBones);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BSClothUtils_bDrawClothDeformedBones);
}
}   // namespace ns_init_BSClothUtils_bDrawClothDeformedBones

// @f4 0x142af8060
namespace ns_init_BSClothUtils_bDrawParticleStepPositions {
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
extern Setting BSClothUtils_bDrawParticleStepPositions;   // INISetting "bDrawParticleStepPositions:Cloth"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSClothUtils_bDrawParticleStepPositions();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawParticleStepPositions:Cloth": registers it with the INISettingCollection.
// src: STRING "bDrawParticleStepPositions:Cloth" (the key of the setting at BSClothUtils_bDrawParticleStepPositions)
void InitINISetting_bDrawParticleStepPositions_Cloth()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSClothUtils_bDrawParticleStepPositions);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BSClothUtils_bDrawParticleStepPositions);
}
}   // namespace ns_init_BSClothUtils_bDrawParticleStepPositions

// @f4 0x142af80c0
namespace ns_init_BSClothUtils_bEnablePrediction {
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
extern Setting BSClothUtils_bEnablePrediction;   // INISetting "bEnablePrediction:Cloth"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSClothUtils_bEnablePrediction();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnablePrediction:Cloth": registers it with the INISettingCollection.
// src: STRING "bEnablePrediction:Cloth" (the key of the setting at BSClothUtils_bEnablePrediction)
void InitINISetting_bEnablePrediction_Cloth()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSClothUtils_bEnablePrediction);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BSClothUtils_bEnablePrediction);
}
}   // namespace ns_init_BSClothUtils_bEnablePrediction

// @f4 0x142af8120
namespace ns_init_BSClothUtils_bEnableScaling {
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
extern Setting BSClothUtils_bEnableScaling;   // INISetting "bEnableScaling:Cloth"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSClothUtils_bEnableScaling();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableScaling:Cloth": registers it with the INISettingCollection.
// src: STRING "bEnableScaling:Cloth" (the key of the setting at BSClothUtils_bEnableScaling)
void InitINISetting_bEnableScaling_Cloth()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSClothUtils_bEnableScaling);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BSClothUtils_bEnableScaling);
}
}   // namespace ns_init_BSClothUtils_bEnableScaling

// @f4 0x142af8180
namespace ns_init_BSClothUtils_bLoadLocalSetupData {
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
extern Setting BSClothUtils_bLoadLocalSetupData;   // INISetting "bLoadLocalSetupData:Cloth"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSClothUtils_bLoadLocalSetupData();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bLoadLocalSetupData:Cloth": registers it with the INISettingCollection.
// src: STRING "bLoadLocalSetupData:Cloth" (the key of the setting at BSClothUtils_bLoadLocalSetupData)
void InitINISetting_bLoadLocalSetupData_Cloth()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSClothUtils_bLoadLocalSetupData);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BSClothUtils_bLoadLocalSetupData);
}
}   // namespace ns_init_BSClothUtils_bLoadLocalSetupData

// @f4 0x142af81e0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSClothUtils {
extern float fHk2BSScaleSC_BSClothUtils;
extern float fBS2HkScaleSC_BSClothUtils;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSClothUtils()
{
    fBS2HkScaleSC_BSClothUtils = 1.0f / fHk2BSScaleSC_BSClothUtils;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSClothUtils

// @f4 0x142af8350
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSClothUtils {
extern float fBS2HkScaleSC_BSClothUtils;
extern float vBS2HkScaleSC_BSClothUtils;
extern float vBS2HkScaleSC_m128_f32_1_BSClothUtils;
extern float vBS2HkScaleSC_m128_f32_2_BSClothUtils;

void init_bhkConvert_vBS2HkScaleSC_BSClothUtils()
{
	vBS2HkScaleSC_BSClothUtils = fBS2HkScaleSC_BSClothUtils;
	vBS2HkScaleSC_m128_f32_1_BSClothUtils = fBS2HkScaleSC_BSClothUtils;
	vBS2HkScaleSC_m128_f32_2_BSClothUtils = fBS2HkScaleSC_BSClothUtils;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSClothUtils
