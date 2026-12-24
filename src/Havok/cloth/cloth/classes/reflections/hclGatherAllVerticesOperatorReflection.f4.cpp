// Functions of Havok/cloth/cloth/classes/reflections/hclGatherAllVerticesOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <atomic>

// @f4 0x141dfb840
namespace ns_finishLoadedObjecthclGatherAllVerticesOperator {
// finishLoadedObjecthclGatherAllVerticesOperator: finishes a loaded hclGatherAllVerticesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString(uint32_t a_flag) { hkStringPtr_ctor_hkFinishLoadedObjectFlag(a_flag); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclGatherAllVerticesOperator : public hclOperator {
public:
    hclGatherAllVerticesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 2; }
    virtual ~hclGatherAllVerticesOperator();
};

void finishLoadedObjecthclGatherAllVerticesOperator(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclGatherAllVerticesOperator(a_flag);
}
}   // namespace ns_finishLoadedObjecthclGatherAllVerticesOperator

// @f4 0x141dfb900
namespace ns_hclGatherAllVerticesOperator_dtor {
extern const unsigned char hkBaseObject_vftable[];
extern const unsigned char hclOperator_vftable[];
extern const unsigned char hclGatherAllVerticesOperator_vftable[];
extern unsigned __int64 hkContainerHeapAllocator_s_alloc;
extern "C" void hkStringPtr_dtor(void* name);

// Havok memory allocator: bufFree is the fifth virtual, at offset 0x20.  // src: PDB 1.10.155
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkArray<short, hkContainerHeapAllocator>  // src: PDB 1.10.155
struct hkArrayShort
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline ~hkArrayShort()
    {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        int capacity = m_capacityAndFlags;
        m_size = 0;
        if (capacity >= 0)
        {
            hkMemoryAllocator& allocator = *(hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, 2 * (capacity & 0x3FFFFFFF));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

// hclOperator  // src: PDB 1.10.155
struct hclOperator
{
    const unsigned char* __vftable; // 0x00
    unsigned __int64 reserved;      // 0x08
    char* m_name;                   // 0x10
    unsigned __int64 reserved2;     // 0x18

    __forceinline ~hclOperator()
    {
        __vftable = hclOperator_vftable;
        hkStringPtr_dtor(&m_name);
        __vftable = hkBaseObject_vftable;
    }
};

// hclGatherAllVerticesOperator  // src: PDB 1.10.155
struct hclGatherAllVerticesOperator : hclOperator
{
    hkArrayShort m_vertexInputFromVertexOutput; // 0x20
    unsigned int m_inputBufferIdx;    // 0x30
    unsigned int m_outputBufferIdx;   // 0x34
    unsigned char m_gatherNormals;    // 0x38
    unsigned char m_partialGather;    // 0x39

    __forceinline ~hclGatherAllVerticesOperator()
    {
        __vftable = hclGatherAllVerticesOperator_vftable;
    }
};

// hclGatherAllVerticesOperator::~hclGatherAllVerticesOperator  // src: PDB 1.10.155
void hclGatherAllVerticesOperator_dtor(hclGatherAllVerticesOperator* self)
{
    self->~hclGatherAllVerticesOperator();
}
}   // namespace ns_hclGatherAllVerticesOperator_dtor
