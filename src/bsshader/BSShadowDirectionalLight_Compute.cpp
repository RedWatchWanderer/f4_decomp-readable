// Functions of bsshader/BSShadowDirectionalLight_Compute in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14286db50
namespace ns_BSShadowDirectionalLight_Compute_ReloadShaders {
extern void* BSShadowDirectionalLight_Compute_pSDSMCS;
void BSComputeShader_FreeComputeShaders(void*);

void BSShadowDirectionalLight_Compute_ReloadShaders()
{
    BSComputeShader_FreeComputeShaders(BSShadowDirectionalLight_Compute_pSDSMCS);
}
}   // namespace ns_BSShadowDirectionalLight_Compute_ReloadShaders

// @f4 0x14286db70
namespace ns_BSShadowDirectionalLight_Compute_Free {
extern unsigned char BSGraphics_gRenderer[];
extern void* BSShadowDirectionalLight_Compute_pSBPartition;
extern void* BSShadowDirectionalLight_Compute_pSBBound;
extern void* BSShadowDirectionalLight_Compute_pSDSMCS;
void BSGraphics_Renderer_DecRef_BSGraphics_StructuredBuffer(void*, void*);
void BSComputeShader_FreeComputeShaders(void*);

int BSShadowDirectionalLight_Compute_Free()
{
    BSComputeShader_FreeComputeShaders(BSShadowDirectionalLight_Compute_pSDSMCS);
    BSGraphics_Renderer_DecRef_BSGraphics_StructuredBuffer(BSGraphics_gRenderer, BSShadowDirectionalLight_Compute_pSBPartition);
    BSGraphics_Renderer_DecRef_BSGraphics_StructuredBuffer(BSGraphics_gRenderer, BSShadowDirectionalLight_Compute_pSBBound);
    BSShadowDirectionalLight_Compute_pSBPartition = 0;
    BSShadowDirectionalLight_Compute_pSBBound = 0;
    BSShadowDirectionalLight_Compute_pSDSMCS = 0;
    return 0;
}
}   // namespace ns_BSShadowDirectionalLight_Compute_Free

// @f4 0x142b4d1f0
namespace ns_init_BSShadowDirectionalLight_Compute_iDirShadowSplits {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting BSShadowDirectionalLight_Compute_iDirShadowSplits;   // INIPrefSetting "iDirShadowSplits:Display"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_BSShadowDirectionalLight_Compute_iDirShadowSplits();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iDirShadowSplits:Display": registers it with the INIPrefSettingCollection.
// src: STRING "iDirShadowSplits:Display" (the key of the setting at BSShadowDirectionalLight_Compute_iDirShadowSplits)
void InitINIPrefSetting_iDirShadowSplits_Display()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&BSShadowDirectionalLight_Compute_iDirShadowSplits);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BSShadowDirectionalLight_Compute_iDirShadowSplits);
}
}   // namespace ns_init_BSShadowDirectionalLight_Compute_iDirShadowSplits

// @f4 0x142c0a420
namespace ns_atexit_BSShadowDirectionalLight_Compute_iDirShadowSplits {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern void* BSShadowDirectionalLight_Compute_iDirShadowSplits;
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iDirShadowSplits:Display" (the key of the setting at BSShadowDirectionalLight_Compute_iDirShadowSplits)
void DestroyINIPrefSetting_iDirShadowSplits_Display()
{
	BSShadowDirectionalLight_Compute_iDirShadowSplits = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSShadowDirectionalLight_Compute_iDirShadowSplits));
	Setting_dtor(&BSShadowDirectionalLight_Compute_iDirShadowSplits);
}
}   // namespace ns_atexit_BSShadowDirectionalLight_Compute_iDirShadowSplits
