// Functions of Scaleform/render/Render_Tessellator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include <windows.h>
#include <atomic>

// @f4 0x14236eef0
namespace ns_Scaleform_Render_TessBaseLineIterator_ctor_Render_Tessellator {
int64_t * Scaleform_Render_TessBaseLineIterator_ctor_Render_Tessellator(int64_t *argument1,int64_t argument2,int64_t argument3,int64_t argument4)

{

  uint32_t value1;

  *argument1 = argument2;

  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument3 + 0x10);

  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)(argument3 + 0x14);

  value1 = *(uint32_t *)(argument3 + 0xc);

  argument1[3] = argument4;

  *(uint32_t *)(argument1 + 2) = value1;

  *(uint32_t *)(argument1 + 4) = *(uint32_t *)(argument3 + 8);

  *(uint32_t *)((int64_t)argument1 + 0x24) =

       *(uint32_t *)

        (*(int64_t *)

          (*(int64_t *)(argument2 + 0x20) + (uint64_t)(*(uint32_t *)(argument3 + 0x10) >> 4) * 8) +

        (uint64_t)(*(uint32_t *)(argument3 + 0x10) & 0xf) * 0x10);

  value1 = *(uint32_t *)(argument3 + 4);

  *(uint8_t *)((int64_t)argument1 + 0x2c) = 1;

  *(uint32_t *)(argument1 + 5) = value1;

  return argument1;

}
}   // namespace ns_Scaleform_Render_TessBaseLineIterator_ctor_Render_Tessellator

// @f4 0x14236ef60
namespace ns_Scaleform_Render_TessBaseLineIterator_ctor_Render_Tessellator_2 {
int64_t * Scaleform_Render_TessBaseLineIterator_ctor_Render_Tessellator_2(int64_t *argument1,int64_t argument2,int64_t argument3,int64_t argument4)

{

  uint32_t value1;

  *argument1 = argument2;

  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument3 + 0x10);

  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)(argument3 + 0x14);

  value1 = *(uint32_t *)(argument3 + 0xc);

  argument1[3] = argument4;

  *(uint32_t *)(argument1 + 2) = value1;

  *(uint32_t *)(argument1 + 4) = *(uint32_t *)(argument3 + 8);

  *(uint32_t *)((int64_t)argument1 + 0x24) =

       *(uint32_t *)

        (*(int64_t *)

          (*(int64_t *)(argument2 + 0x20) + (uint64_t)(*(uint32_t *)(argument3 + 0x10) >> 4) * 8) + 0x10 +

        (uint64_t)(*(uint32_t *)(argument3 + 0x10) & 0xf) * 0x18);

  value1 = *(uint32_t *)(argument3 + 4);

  *(uint8_t *)((int64_t)argument1 + 0x2c) = 1;

  *(uint32_t *)(argument1 + 5) = value1;

  return argument1;

}
}   // namespace ns_Scaleform_Render_TessBaseLineIterator_ctor_Render_Tessellator_2
