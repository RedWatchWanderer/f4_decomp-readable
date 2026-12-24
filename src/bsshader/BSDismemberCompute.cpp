// Functions of bsshader/BSDismemberCompute in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14283b040
namespace ns_BSDismemberCompute_ReloadShaders {
extern void* BSDismemberCompute_pDismemberCS;
void BSComputeShader_FreeComputeShaders(void*);

void BSDismemberCompute_ReloadShaders()
{
    BSComputeShader_FreeComputeShaders(BSDismemberCompute_pDismemberCS);
}
}   // namespace ns_BSDismemberCompute_ReloadShaders

// @f4 0x14283b060
namespace ns_BSDismemberCompute_KillSDM {
extern void* BSDismemberCompute_pDismemberCS;
void BSComputeShader_FreeComputeShaders(void*);

void BSDismemberCompute_KillSDM()
{
    BSComputeShader_FreeComputeShaders(BSDismemberCompute_pDismemberCS);
}
}   // namespace ns_BSDismemberCompute_KillSDM

// @f4 0x14283b080
namespace ns_BSDismemberCompute_CompileShaders {
// Does nothing (an empty override or callback).
void BSDismemberCompute_CompileShaders()
{
}
}   // namespace ns_BSDismemberCompute_CompileShaders
