// Functions of bsanimation/BSAnimationSystemUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x142adfb20
namespace ns_init_AnimationArchiveNameS {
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
extern Setting AnimationArchiveNameS;   // INISetting "sAnimationArchiveName:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_AnimationArchiveNameS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sAnimationArchiveName:Archive": registers it with the INISettingCollection.
// src: STRING "sAnimationArchiveName:Archive" (the key of the setting at AnimationArchiveNameS)
void InitINISetting_sAnimationArchiveName_Archive()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&AnimationArchiveNameS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_AnimationArchiveNameS);
}
}   // namespace ns_init_AnimationArchiveNameS

// @f4 0x142adfb80
namespace ns_init_DLCArchiveNameSuffixS {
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
extern Setting DLCArchiveNameSuffixS;   // INISetting "sDLCArchiveNameSuffix:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_DLCArchiveNameSuffixS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sDLCArchiveNameSuffix:Archive": registers it with the INISettingCollection.
// src: STRING "sDLCArchiveNameSuffix:Archive" (the key of the setting at DLCArchiveNameSuffixS)
void InitINISetting_sDLCArchiveNameSuffix_Archive()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&DLCArchiveNameSuffixS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_DLCArchiveNameSuffixS);
}
}   // namespace ns_init_DLCArchiveNameSuffixS

// @f4 0x142adfbe0
namespace ns_init_DirectoryFileSC {
extern unsigned char DirectoryFileSC[];
void BSResource_ID_ctor_char(void*, const char*);

void init_DirectoryFileSC()
{
    BSResource_ID_ctor_char(DirectoryFileSC, "DirList.txt");
}
}   // namespace ns_init_DirectoryFileSC

// @f4 0x142adfc00
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSAnimationSystemUtils {
extern unsigned char EmptyIdentifierSC_BSAnimationSystemUtils[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSAnimationSystemUtils()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSAnimationSystemUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSAnimationSystemUtils
