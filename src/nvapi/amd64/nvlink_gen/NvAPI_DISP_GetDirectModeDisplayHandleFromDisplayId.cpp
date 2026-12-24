#include "f4_common.h"

typedef void* (*FactoryFn_142941560)(int id);
typedef void (*InitFn_142941560)(int id, void** context);
typedef void (*CleanupFn_142941560)(int id, void* context, int status);
typedef int (*DispatchFn_142941560)(int arg1, void* arg2);

extern int32_t g_module_numApiInUse[];
extern FactoryFn_142941560 g_nvapi_lpNvAPI_gpuQueryInterface;
extern InitFn_142941560 g_nvapi_callStart;
extern CleanupFn_142941560 g_nvapi_callReturn;
extern DispatchFn_142941560 nvapi_vtbl_267;

int ValidateModuleHandle_NVAPI_MODULE_ID(int moduleId);

struct __declspec(align(16)) CallFrame
{
    DispatchFn_142941560 cast;
    void* callStart;
    int retCode;
    int nvapiModuleId;
};

int NvAPI_DISP_GetDirectModeDisplayHandleFromDisplayId(int arg1, void* arg2)
{
    CallFrame frame;
    frame.nvapiModuleId = 0;

    g_module_numApiInUse[frame.nvapiModuleId] =
        g_module_numApiInUse[frame.nvapiModuleId] + 1;

    frame.retCode = ValidateModuleHandle_NVAPI_MODULE_ID(frame.nvapiModuleId);
    if (frame.retCode != 0) {
        g_module_numApiInUse[frame.nvapiModuleId] =
            g_module_numApiInUse[frame.nvapiModuleId] - 1;
        return frame.retCode;
    }

    if (nvapi_vtbl_267 == 0) {
        if (g_nvapi_lpNvAPI_gpuQueryInterface != 0)
            nvapi_vtbl_267 = (DispatchFn_142941560)g_nvapi_lpNvAPI_gpuQueryInterface(0x33649f39);
    }

    if (nvapi_vtbl_267 == 0) {
        g_module_numApiInUse[frame.nvapiModuleId] =
            g_module_numApiInUse[frame.nvapiModuleId] - 1;
        return -3;
    }

    frame.cast = nvapi_vtbl_267;
    frame.callStart = 0;

    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x33649f39, &frame.callStart);

    frame.retCode = frame.cast(arg1, arg2);

    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x33649f39, frame.callStart, frame.retCode);

    g_module_numApiInUse[frame.nvapiModuleId] =
        g_module_numApiInUse[frame.nvapiModuleId] - 1;
    return frame.retCode;
}
