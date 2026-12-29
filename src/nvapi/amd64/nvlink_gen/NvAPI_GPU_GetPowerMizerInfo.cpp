#include "f4_common.h"

typedef int (*NvFunc)(uint64_t, uint32_t, uint32_t, uint64_t);

extern int g_module_numApiInUse[];
extern NvFunc nvapi_vtbl_164;
extern NvFunc (*g_nvapi_lpNvAPI_gpuQueryInterface)(int);
extern void (*g_nvapi_callStart)(int, uint64_t*);
extern void (*g_nvapi_callReturn)(int, uint64_t, int);

int ValidateModuleHandle(int);

int NvAPI_GPU_GetPowerMizerInfo(uint64_t hPhysicalGpu, uint32_t powerSourceInfo, uint32_t select, uint64_t pLevelInfo)
{
    int s14 = 0;
    g_module_numApiInUse[s14] = g_module_numApiInUse[s14] + 1;
    int s18 = ValidateModuleHandle(s14);
    if (s18 != 0) {
        g_module_numApiInUse[s14] = g_module_numApiInUse[s14] - 1;
        return s18;
    }
    if (nvapi_vtbl_164 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0) {
        nvapi_vtbl_164 = g_nvapi_lpNvAPI_gpuQueryInterface(0x76bfa16b);
    }
    if (nvapi_vtbl_164 == 0) {
        g_module_numApiInUse[s14] = g_module_numApiInUse[s14] - 1;
        return -3;
    }
    NvFunc pc1 = nvapi_vtbl_164;
    uint64_t s20 = 0;
    if (g_nvapi_callStart != 0) {
        g_nvapi_callStart(0x76bfa16b, &s20);
    }
    s18 = pc1(hPhysicalGpu, powerSourceInfo, select, pLevelInfo);
    if (g_nvapi_callReturn != 0) {
        g_nvapi_callReturn(0x76bfa16b, s20, s18);
    }
    g_module_numApiInUse[s14] = g_module_numApiInUse[s14] - 1;
    return s18;
}
