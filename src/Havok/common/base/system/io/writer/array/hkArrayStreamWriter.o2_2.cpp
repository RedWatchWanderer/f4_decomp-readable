// Functions of Havok/common/base/system/io/writer/array/hkArrayStreamWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142ae3010
namespace ns_init_hkArrayStreamWriterClass {
extern unsigned char hkArrayStreamWriterClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkArrayStreamWriterClass()
{
    hkClass_ctor(hkArrayStreamWriterClass, "hkArrayStreamWriter", 0, 40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkArrayStreamWriterClass
