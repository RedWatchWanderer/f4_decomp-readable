// Functions of bsshader/BSShaderSDM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14289c380
namespace ns_BSShaderSDM_KillSDM {
extern uint8_t bShaderInitialized;

void BSMaterialDB_KillSDM();
void BSPrecomputedVisibility_KillSDM();
void BSFadeNode_KillSDM();
void BSShaderUtil_KillSDM();
void BSLightingShaderMaterial_DestroyDefault();
void BSShaderMaterial_DestroyDefault();
void BSDFPrePassShader_KillSDM();
void BSRenderPass_KillSDM();
void BSEffectShaderMaterial_DestroyDefault();
void BSDFCompositeShaderEnvmapAccumulator_Kill();

void BSShaderSDM_KillSDM()
{
    if (bShaderInitialized != 0) {
        BSMaterialDB_KillSDM();
        BSPrecomputedVisibility_KillSDM();
        BSDFCompositeShaderEnvmapAccumulator_Kill();
        BSFadeNode_KillSDM();
        BSShaderUtil_KillSDM();
        BSRenderPass_KillSDM();
        bShaderInitialized = 0;
        BSShaderMaterial_DestroyDefault();
        BSEffectShaderMaterial_DestroyDefault();
        BSLightingShaderMaterial_DestroyDefault();
        BSDFPrePassShader_KillSDM();
    }
}
}   // namespace ns_BSShaderSDM_KillSDM

// @f4 0x14289c3f0
namespace ns_lambda_90573464_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_90573464_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_90573464_operator_call

// @f4 0x14289c470
namespace ns_lambda_08f350f0_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_Streamer_RescheduleEntry_TES(void* apList, void* apObject, unsigned int auiValue);

bool lambda_08f350f0_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES(BSTSingletonSDMBase_pinstanceS_16 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_08f350f0_operator_call

// @f4 0x14289c500
namespace ns_lambda_d7568ef4_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_d7568ef4_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_d7568ef4_operator_call

// @f4 0x14289c520
namespace ns_lambda_d7568ef4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_d7568ef4_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_d7568ef4_helper_func_cdecl

// @f4 0x14289c570
namespace ns_lambda_27d05ea5_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool lambda_27d05ea5_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, handle);
    return true;
}
}   // namespace ns_lambda_27d05ea5_operator_call

// @f4 0x14289c590
namespace ns_lambda_27d05ea5_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_16;

void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_27d05ea5_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, item);
    return true;
}
}   // namespace ns_lambda_27d05ea5_helper_func_cdecl

// @f4 0x14289c5d0
namespace ns_BSTSingletonSDM_BSMaterialManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSMaterialManager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_74;
void* BSMaterialManager_ctor(void*);

void BSTSingletonSDM_BSMaterialManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_74 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_74 = BSMaterialManager_ctor(BSTSingletonSDMOpStaticBuffer_BSMaterialManager_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_BSMaterialManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x14289c600
namespace ns_BSTSingletonSDMBase_InitSDM_BSShaderSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSMaterialManager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_74;
void* BSMaterialManager_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSShaderSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_74 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_74 = BSMaterialManager_ctor(BSTSingletonSDMOpStaticBuffer_BSMaterialManager_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSShaderSDM
