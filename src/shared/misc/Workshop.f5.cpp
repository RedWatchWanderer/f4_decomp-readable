// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429bbdb0
namespace ns_init_fWorkshopShaderSolidBurstAmount {
class Setting;

class INISettingCollectionView {
public:
    virtual ~INISettingCollectionView();
    virtual void InsertSetting(Setting* setting);  // slot 1
};

extern __declspec(thread) uint32_t etMemContextS_2;  // this thread's current allocation context
extern INISettingCollectionView* SettingT_INISettingCollection_pCollection;  // the INI setting collection
void SettingT_INISettingCollection_InitCollection();  // creates the INI setting collection once
int atexit_atonexit(void (*function)());  // the CRT's atexit

extern Setting fWorkshopShaderSolidBurstAmount_2;  // fWorkshopShaderSolidBurstAmount:Workshop
void atexit_fWorkshopShaderSolidBurstAmount();  // its destructor, run at exit

// src: STRING "fWorkshopShaderSolidBurstAmount:Workshop" (the setting's name) and a reasoned name: the dynamic initializer of that
// setting. It adds the setting to the INI setting collection under allocation context 99 and registers its destructor to run
// at exit.
void InitINISetting_fWorkshopShaderSolidBurstAmount_Workshop()
{
    const uint32_t savedContext = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->InsertSetting(&fWorkshopShaderSolidBurstAmount_2);
    etMemContextS_2 = savedContext;
    atexit_atonexit(atexit_fWorkshopShaderSolidBurstAmount);
}
}   // namespace ns_init_fWorkshopShaderSolidBurstAmount

// @f4 0x1429bc2f0
namespace ns_init_fWorkshopWireMaxLength {
// src: PC_PDB_2019 0x1429bc2f0: fWorkshopWireMaxLength. One definition, two functions: its dynamic initializer 0x1429bc2f0 and its atexit
// destructor 0x142b60130.
SettingT<GameSettingCollection> fWorkshopWireMaxLength("fWorkshopWireMaxLength", 1100.0f);
}   // namespace ns_init_fWorkshopWireMaxLength
