// Functions of Umbra/StackAlloc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1429034c0
namespace ns_Umbra_StackAlloc_allocate {
namespace Umbra
{
class StackAlloc
{
 public:
    void* allocate(size_t size, const char* info);

 private:
    StackAlloc* m_parent;
    char* m_base;
    char* m_end;
    char* m_top;
    size_t m_size;
};

// src: PDB 1.10.155 0x1429034c0 (Umbra::StackAlloc::allocate)
void* StackAlloc::allocate(size_t size, const char* info)
{
    size = (size + 15) & ~(size_t)15;
    if (m_top + size > m_end)
        return 0;
    char* memory = m_top;
    m_top += size;
    return memory;
}
}
}   // namespace ns_Umbra_StackAlloc_allocate

// @f4 0x1429036e0
namespace ns_Umbra_StackAlloc_deallocate {
namespace Umbra {

// StackAlloc: a stack (last in, first out) allocator over one buffer.
class StackAlloc {
public:
    void deallocate(void* block);  // src: modding community (Buffout 4 PDB)

private:
    void* buffer;
    void* end;
    void* reserved10;
    void* top;  // 0x18: the next free byte
};

// Frees a block and everything allocated after it, by moving the top back to it.
void StackAlloc::deallocate(void* block)
{
    if (block) {
        top = block;
    }
}

}  // namespace Umbra
}   // namespace ns_Umbra_StackAlloc_deallocate
