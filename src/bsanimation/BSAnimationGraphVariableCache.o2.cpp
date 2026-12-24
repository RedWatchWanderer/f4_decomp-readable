// Functions of bsanimation/BSAnimationGraphVariableCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1320
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSAnimationGraphVariableCache {
extern unsigned char EmptyIdentifierSC_BSAnimationGraphVariableCache[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSAnimationGraphVariableCache()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSAnimationGraphVariableCache, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSAnimationGraphVariableCache

// @f4 0x142ae1330
namespace ns_init_bUseVariableCacheS {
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
extern Setting bUseVariableCacheS;   // INISetting "bUseVariableCache:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUseVariableCacheS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseVariableCache:Animation": registers it with the INISettingCollection.
// src: STRING "bUseVariableCache:Animation" (the key of the setting at bUseVariableCacheS)
void InitINISetting_bUseVariableCache_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUseVariableCacheS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bUseVariableCacheS);
}
}   // namespace ns_init_bUseVariableCacheS
