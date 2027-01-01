// Functions of Umbra/ImpTomeCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "NiExtraData.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <intrin.h>

// @f4 0x1428a2ee0
namespace ns_Umbra_ImpTomeCollection_ctor_Allocator {
// The Umbra runtime tome generator's result object; the shared headers do not carry it yet.
namespace Umbra
{
class RuntimeTomeGenerator
{
public:
    class Result
    {
    public:
        Result();
    };
};
}

// A base whose leading member is its table pointer.

// The global tables the two parts of the object point at.
extern "C" char Umbra_UserCallbackAllocator_vftable;
extern "C" char Umbra_SingleBlockAllocator_vftable;

// Forwards to the allocator it was given.
class ForwardingAllocator
{
public:
    ForwardingAllocator(void* parent) : m_table(&Umbra_UserCallbackAllocator_vftable), m_parent(parent) {}
    ~ForwardingAllocator();

    void* m_table;    // +0x00
    void* m_parent;   // +0x08
};

// Hands out memory from one buffer.
class FixedBufferAllocator
{
public:
    FixedBufferAllocator() : m_table(&Umbra_SingleBlockAllocator_vftable), m_buffer(0), m_size(0), m_used(0) {}
    ~FixedBufferAllocator();

    void* m_table;    // +0x00
    void* m_buffer;   // +0x08
    void* m_size;     // +0x10
    uint8_t m_used;   // +0x18
};

class UmbraObject
{
public:
    UmbraObject(void* arg);

    ForwardingAllocator m_first;     // +0x00
    FixedBufferAllocator m_second;   // +0x10
    uint8_t m_30;         // 0x30
    uint8_t m_unused31[7];
    Umbra::RuntimeTomeGenerator::Result m_result;   // 0x38
};

// src: PC_PDB_2019 0x1428a2ee0
UmbraObject::UmbraObject(void* arg)
    : m_first(arg),
      m_second(),
      m_30(0),
      m_result()
{
}
}   // namespace ns_Umbra_ImpTomeCollection_ctor_Allocator

// @f4 0x1428a2f40
namespace ns_Umbra_ImpTomeCollection_ctor_uint64 {
extern const void* const Umbra_Allocator_vftable[];
extern const void* const Umbra_UserCallbackAllocator_vftable[];
extern const void* const Umbra_SingleBlockAllocator_vftable[];

namespace Umbra
{
class Allocator;

class AllocatorBase
{
public:
    AllocatorBase(const void* const* vtable) : m_vtable(vtable)
    {
    }

    ~AllocatorBase()
    {
        m_vtable = Umbra_Allocator_vftable;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
public:
    ForwardingAllocator(Allocator* parent) : AllocatorBase(Umbra_UserCallbackAllocator_vftable), m_parent(parent)
    {
    }

    Allocator* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
public:
    FixedBufferAllocator(void* buffer, size_t size) : AllocatorBase(Umbra_SingleBlockAllocator_vftable), m_buffer(buffer), m_size(size), m_initialized(false)
    {
    }

    void* m_buffer;
    size_t m_size;
    bool m_initialized;
};

class RuntimeTomeGenerator
{
public:
    class Result
    {
    public:
        Result();
        ~Result()
        {
            clear(this, false);
        }

        static void clear(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
public:
    ImpTomeCollection(void* buffer, size_t size);

private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

// src: PDB 1.10.155 0x1428a2f40 (Umbra::ImpTomeCollection::ImpTomeCollection(void*, size_t))
ImpTomeCollection::ImpTomeCollection(void* buffer, size_t size)
    : m_allocator(0), m_bufferAllocator(buffer, size), m_ownsResult(false)
{
}
}
}   // namespace ns_Umbra_ImpTomeCollection_ctor_uint64

// @f4 0x1428a3120
namespace ns_Umbra_ImpTomeCollection_dtor {
extern const void* const Umbra_Allocator_vftable[];

namespace Umbra
{

class AllocatorBase
{
public:
    ~AllocatorBase()
    {
        m_vtable = Umbra_Allocator_vftable;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
public:
    void* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
public:
    void* m_buffer;
    size_t m_size;
};

class RuntimeTomeGenerator
{
public:
    class Result
    {
    public:
        ~Result()
        {
            Umbra_RuntimeTomeGenerator_Result_clear(this, false);
        }

        static void Umbra_RuntimeTomeGenerator_Result_clear(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
public:
    ~ImpTomeCollection();

private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_initialized;
    unsigned char m_pad29[7];
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

// src: PDB 1.10.155 0x1428a3120 (Umbra::ImpTomeCollection::~ImpTomeCollection)
ImpTomeCollection::~ImpTomeCollection()
{
    RuntimeTomeGenerator::Result::Umbra_RuntimeTomeGenerator_Result_clear(&m_result, m_ownsResult);
    m_ownsResult = false;
}
}
}   // namespace ns_Umbra_ImpTomeCollection_dtor

// @f4 0x1428a3780
namespace ns_Umbra_ImpTomeCollection_clear {
struct Umbra_ImpTomeCollection_clear_List
{
    uint8_t data[8];
};

void Umbra_RuntimeTomeGenerator_Result_clear(Umbra_ImpTomeCollection_clear_List* list, uint8_t value);

// Reasoned: flushes the pending value (0x30) into the list (0x38) and clears it.
struct Umbra_ImpTomeCollection_clear_Object
{
    void Umbra_ImpTomeCollection_clear();

    uint8_t            unk00[0x30];
    uint8_t            pending; // 0x30
    uint8_t            unk31[7];
    Umbra_ImpTomeCollection_clear_List list;    // 0x38
};

void Umbra_ImpTomeCollection_clear_Object::Umbra_ImpTomeCollection_clear()
{
    Umbra_RuntimeTomeGenerator_Result_clear(&list, pending);
    pending = 0;
}
}   // namespace ns_Umbra_ImpTomeCollection_clear

// @f4 0x1428a4d80
struct Object {
    char pad00[0x40];
    char* base;       // 40
    char pad48[4];
    uint32_t offset;  // 4C
};

// Address of 32-byte row index past the object's offset.
char* Umbra_ImpTomeCollection_getTomeContext(Object* object, uint32_t index)
{
    return object->base + (object->offset + (index << 5));
}
