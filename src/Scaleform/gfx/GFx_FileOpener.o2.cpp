// Functions of Scaleform/gfx/GFx_FileOpener in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1422f0310
namespace ns_Scaleform_GFx_FileOpener_OpenFileEx {
typedef uint64_t (*Callback1R)(uint64_t);
typedef uint64_t (*Callback4R)(uint64_t, uint64_t, uint64_t, uint64_t);
extern void Scaleform_Log_LogError(uint64_t, uint64_t, uint64_t);
extern void Scaleform_RefCountImpl_Release(uint64_t);

int64_t * Scaleform_GFx_FileOpener_OpenFileEx(int64_t *argument1,uint64_t argument2,int64_t argument3,uint32_t argument4, uint32_t argument5)
{
  int value1;
  int64_t *value2;

  value2 = (int64_t *)((Callback4R)(*(uint64_t *)(*argument1 + 8)))((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument4), (uint64_t)(argument5));
  if (value2 != (int64_t *)0x0) {
    value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value2 + 0x40)))((uint64_t)(value2)));
    if (value1 == 0) {
      return value2;
    }
  }
  if (argument3 != 0) {
    Scaleform_Log_LogError((uint64_t)(argument3), (uint64_t)("Loader failed to open \'%s\'"), (uint64_t)(argument2));
  }
  if (value2 != (int64_t *)0x0) {
    Scaleform_RefCountImpl_Release((uint64_t)(value2));
  }
  return (int64_t *)0x0;
}
}   // namespace ns_Scaleform_GFx_FileOpener_OpenFileEx
