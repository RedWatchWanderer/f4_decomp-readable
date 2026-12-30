#include "f4_common.h"

typedef int (*NvFunc)(uint64_t, uint32_t, uint32_t, uint64_t);

extern int g_module_numApiInUse[];
extern NvFunc nvapi_vtbl_287;
extern NvFunc (*g_nvapi_lpNvAPI_gpuQueryInterface)(int);
extern void (*g_nvapi_callStart)(int, uint64_t*);
extern void (*g_nvapi_callReturn)(int, uint64_t, int);

int ValidateModuleHandle(int);

int NvAPI_Mosaic_ChooseGpuTopologies(uint64_t pGridTopologies, unsigned long gridCount, unsigned long setTopoFlags, uint64_t pGpuTopologies)
{
    int s14 = 0;
    g_module_numApiInUse[s14] = g_module_numApiInUse[s14] + 1;
    int s18 = ValidateModuleHandle(s14);
    if (s18 != 0) {
        g_module_numApiInUse[s14] = g_module_numApiInUse[s14] - 1;
        return s18;
    }
    if (nvapi_vtbl_287 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0) {
        nvapi_vtbl_287 = g_nvapi_lpNvAPI_gpuQueryInterface(0xb033b140);
    }
    if (nvapi_vtbl_287 == 0) {
        g_module_numApiInUse[s14] = g_module_numApiInUse[s14] - 1;
        return -3;
    }
    NvFunc pc1 = nvapi_vtbl_287;
    uint64_t s20 = 0;
    if (g_nvapi_callStart != 0) {
        g_nvapi_callStart(0xb033b140, &s20);
    }
    s18 = pc1(pGridTopologies, gridCount, setTopoFlags, pGpuTopologies);
    if (g_nvapi_callReturn != 0) {
        g_nvapi_callReturn(0xb033b140, s20, s18);
    }
    g_module_numApiInUse[s14] = g_module_numApiInUse[s14] - 1;
    return s18;
}
