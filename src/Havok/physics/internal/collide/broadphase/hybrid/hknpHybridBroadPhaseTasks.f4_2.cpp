// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseTasks in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14191c530
namespace ns_hknpHBPTreeVsTreeTask_scalar_deleting_dtor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkMemoryAllocator_14191c530
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);   // 0x10
};

struct hkMemoryRouter
{
    char pad00[0x58];
    hkMemoryAllocator_14191c530* heap;   // 0x58
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    static void operator delete(void* memory, size_t bytes)
    {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(memory);
        int size = object->memSizeAndFlags == 0xffff ? (int)bytes : object->memSizeAndFlags;
        static_cast<hkMemoryRouter*>(imp_TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->BlockFree(memory, size);
    }

    uint16_t referenceCount;    // 0x08
    uint16_t memSizeAndFlags;   // 0x0A
};

class hkTask : public hkReferencedObject
{
public:
};

struct hknpBodyIdPair
{
    uint32_t a;
    uint32_t b;
};

template <typename T>
class hkArray
{
public:
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
class hkBlockStream
{
public:
    char pad00[0x20];
    hkArray<T> m_blocks;                // 0x20 in the stream
    char pad30[0x100 - 0x30 - 0x0];
};

class hknpHBPTreeVsTreeTask : public hkTask
{
public:
    void* hknpHBPTreeVsTreeTask_scalar_deleting_dtor(uint32_t flags);

    const void* m_context;              // 0x10
    const int m_treePairIndex;          // 0x18
    int pad1c;
    hkBlockStream<hknpBodyIdPair> m_bodyPairsStream;    // 0x20
};

void* hknpHBPTreeVsTreeTask::hknpHBPTreeVsTreeTask_scalar_deleting_dtor(uint32_t flags)
{
    this->hknpHBPTreeVsTreeTask::~hknpHBPTreeVsTreeTask();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hknpHBPTreeVsTreeTask_scalar_deleting_dtor
