// Functions of gamebryo/corelibs/nimain/NiObjectGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x141bc9a10
extern "C" void* NiMalloc_uint64(uint32_t size);

struct NiObjectGroup {
    uint32_t m_uiSize;
    uint32_t pad04;
    void* m_pvBuffer;
    void* m_pvFree;
    uint32_t m_uiRefCount;
};

extern "C" NiObjectGroup* NiObjectGroup_ctor(NiObjectGroup* self, uint32_t size)
{
    self->m_uiSize = size;
    if (size != 0) {
        self->m_pvBuffer = NiMalloc_uint64(size);
    } else {
        self->m_pvBuffer = nullptr;
    }
    void* data = self->m_pvBuffer;
    self->m_uiRefCount = 0;
    self->m_pvFree = data;
    return self;
}

// @f4 0x141bc9a60
class PinnedArrayAllocator;
void NiFree_NiMemoryDefines(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void NiObjectGroup_dtor();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::NiObjectGroup_dtor()
{
    NiFree_NiMemoryDefines(allocator);
}
