// Functions of bsshader/BSDismemberCompute in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xutility>
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x14283afd0
namespace ns_BSDismemberCompute_InitSDM {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned __int64 BSDismemberCompute_pDismemberCS;
extern char string_3499[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BSComputeShader_ctor(unsigned __int64, void*);
void BSComputeShader_LoadTechniquesFromStream(unsigned __int64, unsigned __int64);

void BSDismemberCompute_InitSDM(unsigned __int64 auiArg0)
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
	unsigned __int64 r2 = BSComputeShader_ctor(r1, string_3499);
	v0 = r2;
	}
	BSDismemberCompute_pDismemberCS = v0;
	BSComputeShader_LoadTechniquesFromStream(v0, auiArg0);
}
}   // namespace ns_BSDismemberCompute_InitSDM
