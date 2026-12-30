#include "f4_common.h"

typedef int (*NvFunc)(uint64_t, uint32_t, uint32_t, uint64_t);

extern int g_module_numApiInUse[];
extern NvFunc nvapi_vtbl_226;
extern NvFunc (*g_nvapi_lpNvAPI_gpuQueryInterface)(int);
extern void (*g_nvapi_callStart)(int, uint64_t*);
extern void (*g_nvapi_callReturn)(int, uint64_t, int);

int ValidateModuleHandle(int);

int NvAPI_EnumUnderscanConfig(uint64_t hNvDisplay, unsigned long displayOutputId, unsigned long index, uint64_t config)
{
    int nvapiModuleId = 0;
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
    int retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return retCode;
    }
    if (nvapi_vtbl_226 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0) {
        nvapi_vtbl_226 = g_nvapi_lpNvAPI_gpuQueryInterface(0x4144111a);
    }
    if (nvapi_vtbl_226 == 0) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return -3;
    }
    NvFunc cast = nvapi_vtbl_226;
    uint64_t callStart = 0;
    if (g_nvapi_callStart != 0) {
        g_nvapi_callStart(0x4144111a, &callStart);
    }
    retCode = cast(hNvDisplay, displayOutputId, index, config);
    if (g_nvapi_callReturn != 0) {
        g_nvapi_callReturn(0x4144111a, callStart, retCode);
    }
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}
