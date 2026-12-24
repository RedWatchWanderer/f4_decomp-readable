// Functions of gamebryo/corelibs/nimain/NiObjectGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x141bc9a10
namespace ns_NiObjectGroup_ctor {
extern "C" void* NiMalloc_uint64(uint32_t size);

struct NiObjectGroup_ctor_Struct {
    uint32_t unk00;
    uint32_t pad04;
    void* unk08;
    void* unk10;
    uint32_t unk18;
};

extern "C" NiObjectGroup_ctor_Struct* NiObjectGroup_ctor(NiObjectGroup_ctor_Struct* self, uint32_t size)
{
    self->unk00 = size;
    if (size != 0) {
        self->unk08 = NiMalloc_uint64(size);
    } else {
        self->unk08 = nullptr;
    }
    void* data = self->unk08;
    self->unk18 = 0;
    self->unk10 = data;
    return self;
}
}   // namespace ns_NiObjectGroup_ctor

// @f4 0x141bc9a60
namespace ns_NiObjectGroup_dtor {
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
}   // namespace ns_NiObjectGroup_dtor
