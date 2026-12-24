// Functions of Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a76380
namespace ns_hkAllocateStack_hknpRagdollKeyFrameHierarchyUtility_MatrixCache {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[12]; };

Elem* hkAllocateStack_hknpRagdollKeyFrameHierarchyUtility_MatrixCache(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hknpRagdollKeyFrameHierarchyUtility_MatrixCache

// @f4 0x141a763d0
namespace ns_hkDeallocateStack_hknpRagdollKeyFrameHierarchyUtility_MatrixCache {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct LifoAllocator_141a763d0
{
    void* vtable;
    uint64_t unk08;
    int slabSize;
    uint32_t unk14;
    char* cur;
    char* end;
    char* firstNonLifoEnd;
};

void hkLifoAllocator_slowBlockFree(LifoAllocator_141a763d0* allocator, void* p, int numBytes);

void hkDeallocateStack_hknpRagdollKeyFrameHierarchyUtility_MatrixCache(void* p, int count)
{
    int numBytes = (count * 96 + 127) & ~127;
    LifoAllocator_141a763d0* allocator = static_cast<LifoAllocator_141a763d0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedSize = (numBytes + 15) & ~15;
    if (numBytes <= allocator->slabSize && static_cast<char*>(p) + alignedSize == allocator->cur &&
        allocator->firstNonLifoEnd != p)
    {
        allocator->cur = static_cast<char*>(p);
    }
    else
    {
        hkLifoAllocator_slowBlockFree(allocator, p, alignedSize);
    }
}
}   // namespace ns_hkDeallocateStack_hknpRagdollKeyFrameHierarchyUtility_MatrixCache

// @f4 0x141a76450
namespace ns_hkLocalBuffer_hknpRagdollKeyFrameHierarchyUtility_MatrixCache_ctor {
// src: PC_PDB_2019 0x141a76450
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkLifoAllocator {
public:
  char pad[0x10];
  int m_slabSize;
  char* m_cur;
  char* m_end;
  void* callSlab(int size) { return allocateFromNewSlab(size); }
protected:
  void* allocateFromNewSlab(int size);
};
struct hkLocalBuffer { void* m_data; int m_size; };
hkLocalBuffer* hkLocalBuffer_hknpRagdollKeyFrameHierarchyUtility_MatrixCache_ctor(hkLocalBuffer* self, int capacity, const char* what)
{
  hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  int sz = (capacity * 96 + 0x7f) & 0xffffff80;
  char* cur = a->m_cur;
  char* next = cur + sz;
  void* p;
  if (sz > a->m_slabSize || next > a->m_end)
    p = a->callSlab(sz);
  else {
    a->m_cur = next;
    p = cur;
  }
  self->m_data = p;
  self->m_size = capacity;
  return self;
}
}   // namespace ns_hkLocalBuffer_hknpRagdollKeyFrameHierarchyUtility_MatrixCache_ctor

// @f4 0x141a764d0
namespace ns_hkLocalBuffer_hknpRagdollKeyFrameHierarchyUtility_MatrixCache_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// The thread's scrap heap: a stack of blocks; the newest block can be handed back by moving the top down.
struct ScrapHeapa764d0
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest block served from the stack
	int    unk14;    // 14
	char*  m_top;    // 18: end of the newest block
	void*  unk20;    // 20
	void*  m_floor;  // 28
};

// The TLS slot that holds the thread's scrap heap.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The scrap heap's general free (block and its 16-byte aligned size).
void hkLifoAllocator_slowBlockFree(ScrapHeapa764d0* a_heap, void* a_block, int a_size);

// A block of 96-byte elements taken from the scrap heap: data at +0, element count at +8.
struct ScrapBlocka764d0
{
	void*  m_data;   // 00
	int    m_count;  // 08

	void hkLocalBuffer_hknpRagdollKeyFrameHierarchyUtility_MatrixCache_dtor();
};

// Gives the block back: when it is the newest block on the thread's scrap stack, the top just moves back down to it;
// otherwise the heap's general free takes it.
void ScrapBlocka764d0::hkLocalBuffer_hknpRagdollKeyFrameHierarchyUtility_MatrixCache_dtor()
{
	void* block = m_data;
	int size = (m_count * 96 + 0x7f) & ~0x7f;
	ScrapHeapa764d0* heap = static_cast<ScrapHeapa764d0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	int aligned = (size + 0xf) & ~0xf;
	if (size <= heap->m_limit && static_cast<char*>(block) + aligned == heap->m_top && heap->m_floor != block) {
		heap->m_top = static_cast<char*>(block);
		return;
	}
	hkLifoAllocator_slowBlockFree(heap, block, aligned);
}
}   // namespace ns_hkLocalBuffer_hknpRagdollKeyFrameHierarchyUtility_MatrixCache_dtor
