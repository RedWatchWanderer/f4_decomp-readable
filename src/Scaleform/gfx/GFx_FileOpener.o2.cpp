// Functions of Scaleform/gfx/GFx_FileOpener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/Scaleform_File.h"
#include "types/Scaleform_GFx_FileOpener.h"

// @f4 0x1422f0310  Scaleform/gfx/GFx_FileOpener.cpp:45
extern void Scaleform_Log_LogError(uint64_t, uint64_t, uint64_t);
extern void Scaleform_RefCountImpl_Release(uint64_t);

int64_t * Scaleform_GFx_FileOpener_OpenFileEx(int64_t *self,uint64_t pfilename,int64_t plog,uint32_t flags, uint32_t modes)
{
  int errorCode;
  int64_t *value2;

  value2 = (int64_t *)((Scaleform::GFx::FileOpener *)self)->OpenFile((const char *)pfilename, flags, modes);
  if (value2 != (int64_t *)0x0) {
    errorCode = (int32_t)(((Scaleform::File *)value2)->GetErrorCode());
    if (errorCode == 0) {
      return value2;
    }
  }
  if (plog != 0) {
    Scaleform_Log_LogError((uint64_t)(plog), (uint64_t)("Loader failed to open \'%s\'"), (uint64_t)(pfilename));
  }
  if (value2 != (int64_t *)0x0) {
    Scaleform_RefCountImpl_Release((uint64_t)(value2));
  }
  return (int64_t *)0x0;
}
