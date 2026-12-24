// Functions of Havok/behavior/behavior/modifier/handik/hkbHandIkControlsModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141edf850
namespace ns_hkbHandIkControlsModifier_deactivate {
// src: PC_PDB_2019 0x141edf850
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void getClass();
    virtual void getStatistics();
    virtual void deleteThis();
    union { volatile long references; struct { unsigned short count, allocatedSize; }; };
    void removeReference() {
        if (!allocatedSize) return;
        long before,after;
        do {
            before=references;
            union PackedCount { long word; struct { unsigned count : 16; unsigned allocation : 16; }; } next;
            next.word = before;
            --next.count;
            after = next.word;
        } while (_InterlockedCompareExchange(&references,after,before)!=before);
        if (!static_cast<unsigned short>(after)) deleteThis();
    }
};
class hkbContext;
class hkbHandIkControlsModifier {
    struct Hand { char controls[48]; hkReferencedObject* target; char handState[56]; };
    char modifierState[0x50];
    Hand* hands; int count;
public:
    virtual void deactivate(const hkbContext&);
};
void hkbHandIkControlsModifier::deactivate(const hkbContext&) {
    for (int i=0; i<count; ++i) {
        if (hands[i].target) {
            hands[i].target->removeReference();
            hands[i].target=0;
        }
    }
}
}   // namespace ns_hkbHandIkControlsModifier_deactivate

// @f4 0x141edfa40
namespace ns_hkbHandIkControlsModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbHandIkControlsModifier_ctor_hkbHandIkControlsModifier(uint64_t, uint64_t);

void hkbHandIkControlsModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x68));
  if (value1 == 0) {
    return;
  }
  hkbHandIkControlsModifier_ctor_hkbHandIkControlsModifier((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbHandIkControlsModifier_cloneNode

// @f4 0x141edfa90
namespace ns_hkbHandIkControlsModifier_modify {
void hkbHandIkControlsModifierUtils_modifyInternal(void*, void*, void*);

void hkbHandIkControlsModifier_modify(void* apArg1, void* apArg2, void* apArg3)
{
    hkbHandIkControlsModifierUtils_modifyInternal(apArg1, apArg3, apArg3);
}
}   // namespace ns_hkbHandIkControlsModifier_modify

// @f4 0x141edfaa0
namespace ns_hkbHandIkControlsModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 141edfaa0 hkbHandIkControlsModifier::hkbHandIkControlsModifier
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
class hkbHandIkControlsModifier : public hkbModifier {
public:
  virtual ~hkbHandIkControlsModifier();
  hkbHandIkControlsModifier(hkFinishLoadedObjectFlag f);
};
hkbHandIkControlsModifier::hkbHandIkControlsModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x4e;
}
}   // namespace ns_hkbHandIkControlsModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141edffc0
namespace ns_hkArray_hkbHandIkControlsModifier_Hand_hkContainerHeapAllocator_dtor {
// addr: 0x1400603a0
// src: reasoned name

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};


void hkArray_hkbHandIkControlsModifier_Hand_hkContainerHeapAllocator_dtor(Buffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkbHandIkControlsModifier_Hand_hkContainerHeapAllocator_dtor
