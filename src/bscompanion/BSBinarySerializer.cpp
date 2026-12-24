// Functions of bscompanion/BSBinarySerializer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <memory>
#include <stdint.h>

// @f4 0x141b0cad0
namespace ns_BSBinarySerializer_ctor {
void* BSBinarySerializer_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_BSBinarySerializer_ctor

// @f4 0x141b0cae0
namespace ns_BSBinarySerializer_Serialize {
void BSByteBuffer_Write_void_u_int64(void* object, void* data, unsigned long long size);

struct Holder {
    void* object;  // 00
};

// src: reasoned; BSByteBuffer_Write_void_u_int64 with one more byte than the length (the terminator), returning that size. Name unknown.
unsigned long long BSBinarySerializer_Serialize(const Holder* holder, void* data, unsigned long long length)
{
    unsigned long long size = length + 1;
    BSByteBuffer_Write_void_u_int64(holder->object, data, size);
    return size;
}
}   // namespace ns_BSBinarySerializer_Serialize
