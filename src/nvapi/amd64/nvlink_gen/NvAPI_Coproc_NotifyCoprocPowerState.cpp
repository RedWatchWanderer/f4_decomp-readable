#include "f4_common.h"

extern int32_t g_module_numApiInUse[];

typedef int (*ModuleInvoke_142943f30)(int moduleId, void* argument, void* userData);
typedef ModuleInvoke_142943f30 (*ModuleLookup_142943f30)(int key);
typedef void (*ContextBegin_142943f30)(int key, void** context);
typedef void (*ContextEnd_142943f30)(int key, void* context, int result);

extern ModuleLookup_142943f30 g_nvapi_lpNvAPI_gpuQueryInterface;
extern ContextBegin_142943f30 g_nvapi_callStart;
extern ContextEnd_142943f30 g_nvapi_callReturn;
extern ModuleInvoke_142943f30 nvapi_vtbl_242;

int ValidateModuleHandle_NVAPI_MODULE_ID(int moduleId);

int NvAPI_Coproc_NotifyCoprocPowerState(int moduleId, void* argument, void* userData)
{
    struct __declspec(align(16)) CallFrame
    {
        ModuleInvoke_142943f30 cast;
        void* callStart;
        int retCode;
        int nvapiModuleId;
    };

    CallFrame frame;
    frame.nvapiModuleId = 0;
    ++g_module_numApiInUse[frame.nvapiModuleId];
    frame.retCode = ValidateModuleHandle_NVAPI_MODULE_ID(frame.nvapiModuleId);
    if (frame.retCode != 0)
    {
        --g_module_numApiInUse[frame.nvapiModuleId];
        return frame.retCode;
    }

    if (nvapi_vtbl_242 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_242 = g_nvapi_lpNvAPI_gpuQueryInterface(0xcadcb956);

    if (nvapi_vtbl_242 == 0)
    {
        --g_module_numApiInUse[frame.nvapiModuleId];
        return -3;
    }

    frame.cast = nvapi_vtbl_242;
    frame.callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0xcadcb956, &frame.callStart);

    frame.retCode = frame.cast(moduleId, argument, userData);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0xcadcb956, frame.callStart, frame.retCode);

    --g_module_numApiInUse[frame.nvapiModuleId];
    return frame.retCode;
}
