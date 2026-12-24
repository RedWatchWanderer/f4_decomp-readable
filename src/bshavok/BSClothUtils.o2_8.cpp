// Functions of bshavok/BSClothUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142af7f70
namespace ns_init_CachedNameExtraDataNameSC {
class BSFixedString;

extern BSFixedString CachedNameExtraDataNameSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_CachedNameExtraDataNameSC();

// src: The initializer's string literal supplies the name.
void InitializeCachedGeomNameFixedString()
{
    BSFixedString_ctor_char(&CachedNameExtraDataNameSC, "CachedGeomName");
    atexit_atonexit(atexit_CachedNameExtraDataNameSC);
}
}   // namespace ns_init_CachedNameExtraDataNameSC

// @f4 0x142af7fa0
namespace ns_init_BSClothUtils_bAnimClothLOD {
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
extern Setting BSClothUtils_bAnimClothLOD;   // INISetting "bAnimClothLOD:Cloth"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSClothUtils_bAnimClothLOD();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAnimClothLOD:Cloth": registers it with the INISettingCollection.
// src: STRING "bAnimClothLOD:Cloth" (the key of the setting at BSClothUtils_bAnimClothLOD)
void InitINISetting_bAnimClothLOD_Cloth()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSClothUtils_bAnimClothLOD);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BSClothUtils_bAnimClothLOD);
}
}   // namespace ns_init_BSClothUtils_bAnimClothLOD
