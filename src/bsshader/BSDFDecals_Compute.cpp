// Functions of bsshader/BSDFDecals_Compute in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x142860300
namespace ns_BSDFDecals_Compute_InitSDM {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned __int64 BSDFDecals_Compute_pDFDecalCS;
extern char str_DFDecalsCS[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BSComputeShader_ctor(unsigned __int64, void*);
void BSComputeShader_LoadTechniquesFromStream(unsigned __int64, unsigned __int64);

void BSDFDecals_Compute_InitSDM(unsigned __int64 auiArg0)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false);
	unsigned __int64 v0;
	v0 = r1;
	if (r1)
	{
	unsigned __int64 r2 = BSComputeShader_ctor(r1, str_DFDecalsCS);
	v0 = r2;
	}
	BSDFDecals_Compute_pDFDecalCS = v0;
	BSComputeShader_LoadTechniquesFromStream(v0, auiArg0);
}
}   // namespace ns_BSDFDecals_Compute_InitSDM

// @f4 0x142860370
namespace ns_BSDFDecals_Compute_ReloadShaders {
extern void* BSDFDecals_Compute_pDFDecalCS;
void BSComputeShader_FreeComputeShaders(void*);

void BSDFDecals_Compute_ReloadShaders()
{
    BSComputeShader_FreeComputeShaders(BSDFDecals_Compute_pDFDecalCS);
}
}   // namespace ns_BSDFDecals_Compute_ReloadShaders

// @f4 0x142860390
namespace ns_BSDFDecals_Compute_KillSDM {
extern void* BSDFDecals_Compute_pDFDecalCS;
void BSComputeShader_FreeComputeShaders(void*);

void BSDFDecals_Compute_KillSDM()
{
    BSComputeShader_FreeComputeShaders(BSDFDecals_Compute_pDFDecalCS);
}
}   // namespace ns_BSDFDecals_Compute_KillSDM

// @f4 0x1428603b0
namespace ns_BSDFDecals_Compute_CompileShaders {
// Does nothing (an empty override or callback).
void BSDFDecals_Compute_CompileShaders()
{
}
}   // namespace ns_BSDFDecals_Compute_CompileShaders

// @f4 0x1428603c0
namespace ns_BSDFDecals_Compute_lambda_83ea7b8e_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSDFDecals_Compute_lambda_83ea7b8e_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BSDFDecals_Compute_lambda_83ea7b8e_ctor

// @f4 0x1428603d0
namespace ns_BSDFDecals_Compute_lambda_83ea7b8e_operator_call {
struct DeferredObject;
struct DeferredWorkTable;

struct WorkPool
{
    DeferredWorkTable* GetDeferredWork()
    {
        return reinterpret_cast<DeferredWorkTable*>(reinterpret_cast<uint8_t*>(this) + 0x200);
    }
};

struct WorkSubmission
{
    uint32_t key;
};

extern WorkPool* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(DeferredWorkTable* table, DeferredObject* object, uint32_t key);

bool BSDFDecals_Compute_lambda_83ea7b8e_operator_call(const WorkSubmission* submission, DeferredObject* const* objectReference)
{
    DeferredObject* object = *objectReference;
    if (object)
        BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB->GetDeferredWork(), object, submission->key);

    return false;
}
}   // namespace ns_BSDFDecals_Compute_lambda_83ea7b8e_operator_call

// @f4 0x142860460
namespace ns_BSDFDecals_Compute_lambda_1d13599e_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSDFDecals_Compute_lambda_1d13599e_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_BSDFDecals_Compute_lambda_1d13599e_operator_call

// @f4 0x142860480
namespace ns_BSDFDecals_Compute_lambda_1d13599e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSDFDecals_Compute_lambda_1d13599e_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}
}   // namespace ns_BSDFDecals_Compute_lambda_1d13599e_helper_func_cdecl
