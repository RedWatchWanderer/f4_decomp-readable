// Functions of bsanimation/BShkbUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1030
namespace ns_init_BSAnimationConstants_IgnorePrefixSC {
class BSFixedString;

extern BSFixedString BSAnimationConstants_IgnorePrefixSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSAnimationConstants_IgnorePrefixSC();

// src: The initializer's string literal supplies the name.
void InitializeX_FixedString()
{
    BSFixedString_ctor_char(&BSAnimationConstants_IgnorePrefixSC, "x_");
    atexit_atonexit(atexit_BSAnimationConstants_IgnorePrefixSC);
}
}   // namespace ns_init_BSAnimationConstants_IgnorePrefixSC

// @f4 0x142ae1070
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BShkbUtils {
extern unsigned char EmptyIdentifierSC_BShkbUtils[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BShkbUtils()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BShkbUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BShkbUtils

// @f4 0x142ae1080
namespace ns_init_StateNamePrefixSC {
class BSFixedString;

extern BSFixedString StateNamePrefixSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_StateNamePrefixSC();

// src: The initializer's string literal supplies the name.
void InitializeIState_FixedString()
{
    BSFixedString_ctor_char(&StateNamePrefixSC, "iState_");
    atexit_atonexit(atexit_StateNamePrefixSC);
}
}   // namespace ns_init_StateNamePrefixSC

// @f4 0x142ae10b0
namespace ns_init_bIgnoreNIFFlagsS {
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
extern Setting bIgnoreNIFFlagsS;   // INISetting "bIgnoreNIFFlags:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bIgnoreNIFFlagsS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bIgnoreNIFFlags:Animation": registers it with the INISettingCollection.
// src: STRING "bIgnoreNIFFlags:Animation" (the key of the setting at bIgnoreNIFFlagsS)
void InitINISetting_bIgnoreNIFFlags_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bIgnoreNIFFlagsS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bIgnoreNIFFlagsS);
}
}   // namespace ns_init_bIgnoreNIFFlagsS

// @f4 0x142ae1110
namespace ns_init_bRandomizeGraphSeedS {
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
extern Setting bRandomizeGraphSeedS;   // INISetting "bRandomizeGraphSeed:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bRandomizeGraphSeedS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bRandomizeGraphSeed:Animation": registers it with the INISettingCollection.
// src: STRING "bRandomizeGraphSeed:Animation" (the key of the setting at bRandomizeGraphSeedS)
void InitINISetting_bRandomizeGraphSeed_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bRandomizeGraphSeedS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bRandomizeGraphSeedS);
}
}   // namespace ns_init_bRandomizeGraphSeedS

// @f4 0x142ae1170
namespace ns_init_bShowPoseTransformWarningsS {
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
extern Setting bShowPoseTransformWarningsS;   // INISetting "bShowPoseTransformWarnings:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bShowPoseTransformWarningsS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bShowPoseTransformWarnings:Animation": registers it with the INISettingCollection.
// src: STRING "bShowPoseTransformWarnings:Animation" (the key of the setting at bShowPoseTransformWarningsS)
void InitINISetting_bShowPoseTransformWarnings_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bShowPoseTransformWarningsS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bShowPoseTransformWarningsS);
}
}   // namespace ns_init_bShowPoseTransformWarningsS
