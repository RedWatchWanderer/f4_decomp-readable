#include "f4_common.h"

typedef int (*fn_api)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
typedef fn_api (*fn_getproc)(int);
typedef void (*fn_before)(int, void*);
typedef void (*fn_after)(int, void*, int);

extern fn_getproc g_nvapi_lpNvAPI_gpuQueryInterface;
extern fn_before g_nvapi_callStart;
extern fn_after g_nvapi_callReturn;
extern int g_module_numApiInUse[];
extern fn_api nvapi_vtbl_419;

extern "C" int ValidateModuleHandle_NVAPI_MODULE_ID(int);

int NvAPI_D3D11_CreateFastGeometryShader(uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5)
{
  fn_api cast;
  void* callStart;
  int retCode;
  int nvapiModuleId;

  nvapiModuleId = 0;
  g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
  retCode = ValidateModuleHandle_NVAPI_MODULE_ID(nvapiModuleId);
  if (retCode != 0) {
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
  }
  if ((nvapi_vtbl_419 == 0) && (g_nvapi_lpNvAPI_gpuQueryInterface != 0)) {
    nvapi_vtbl_419 = g_nvapi_lpNvAPI_gpuQueryInterface(0x525d43be);
  }
  if (nvapi_vtbl_419 == 0) {
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return -3;
  }
  cast = nvapi_vtbl_419;
  callStart = 0;
  if (g_nvapi_callStart != 0) {
    g_nvapi_callStart(0x525d43be, &callStart);
  }
  retCode = cast(a1, a2, a3, a4, a5);
  if (g_nvapi_callReturn != 0) {
    g_nvapi_callReturn(0x525d43be, callStart, retCode);
  }
  g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
  return retCode;
}
