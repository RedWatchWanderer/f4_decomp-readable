// Functions of Umbra/ArrayMapper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include <stdint.h>

// @f4 0x1428a6d40
namespace ns_Umbra_ArrayMapper_ctor_Umbra_QueryContext_Umbra_DataArray_u_int64 {
namespace Umbra
{
class StackAlloc
{
 private:
    unsigned char m_data[0x28];
};

class TagManager
{
 public:
    int push()
    {
        return m_current++;
    }

    int m_first;
    int m_current;
};

class QueryContext
{
 public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

    TagManager* getTagManager()
    {
        return &m_tagManager;
    }

 private:
    void* m_state;
    StackAlloc m_allocator;
    unsigned char m_pad30[0x20];
    TagManager m_tagManager;
};

class TagScope
{
 public:
    TagScope(TagManager* manager) : m_manager(manager), m_tag(manager->push())
    {
    }

    ~TagScope()
    {
        if (m_manager)
            m_manager->m_current = m_tag;
    }

 private:
    TagManager* m_manager;
    int m_tag;
};

class DataArray
{
 public:
    const void* getPtr() const
    {
        return !m_offset ? 0 : (const char*)m_base + m_offset;
    }

    const void* m_base;
    unsigned int m_offset;
    int m_elemSize;
    int m_count;
};

class ArrayMapper;
void Umbra_ArrayMapper_init(ArrayMapper* mapper, size_t elemSize, size_t count);

class ArrayMapper
{
 public:
    ArrayMapper(QueryContext* context, const DataArray& array, size_t count);

 private:
    StackAlloc* m_allocator;
    void* m_data;
    void* m_mapped;
    TagScope m_scope;
    int m_elemSize;
    int m_pad2c;
    int m_pad30;
    int m_count;
};

// src: PDB 1.10.155 0x1428a6d40 (Umbra::ArrayMapper::ArrayMapper(QueryContext*, const DataArray&, size_t))
ArrayMapper::ArrayMapper(QueryContext* context, const DataArray& array, size_t count)
    : m_allocator(context->getAllocator()), m_scope(context->getTagManager())
{
    Umbra_ArrayMapper_init(this, array.m_elemSize, count);
    void* data = (void*)array.getPtr();
    m_count = array.m_count;
    m_data = data;
}
}
}   // namespace ns_Umbra_ArrayMapper_ctor_Umbra_QueryContext_Umbra_DataArray_u_int64

// @f4 0x1428a6db0
namespace ns_Umbra_ArrayMapper_ctor_Umbra_QueryContext_u_int64_u_int64 {
namespace Umbra
{
class StackAlloc
{
 private:
    unsigned char m_data[0x28];
};

class TagManager
{
 public:
    int push()
    {
        return m_current++;
    }

    int m_first;
    int m_current;
};

class QueryContext
{
 public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

    TagManager* getTagManager()
    {
        return &m_tagManager;
    }

 private:
    void* m_state;
    StackAlloc m_allocator;
    unsigned char m_pad30[0x20];
    TagManager m_tagManager;
};

class TagScope
{
 public:
    TagScope(TagManager* manager) : m_manager(manager), m_tag(manager->push())
    {
    }

    ~TagScope()
    {
        if (m_manager)
            m_manager->m_current = m_tag;
    }

 private:
    TagManager* m_manager;
    int m_tag;
};

class ArrayMapper;
void Umbra_ArrayMapper_init(ArrayMapper* mapper, size_t elemSize, size_t count);

class ArrayMapper
{
 public:
    ArrayMapper(QueryContext* context, size_t elemSize, size_t count);

 private:
    StackAlloc* m_allocator;
    void* m_data;
    void* m_mapped;
    TagScope m_scope;
    int m_elemSize;
    int m_pad2c;
    int m_pad30;
    int m_count;
};

// src: PDB 1.10.155 0x1428a6db0 (Umbra::ArrayMapper::ArrayMapper(QueryContext*, size_t, size_t))
ArrayMapper::ArrayMapper(QueryContext* context, size_t elemSize, size_t count)
    : m_allocator(context->getAllocator()), m_scope(context->getTagManager())
{
    Umbra_ArrayMapper_init(this, elemSize, count);
}
}
}   // namespace ns_Umbra_ArrayMapper_ctor_Umbra_QueryContext_u_int64_u_int64

// @f4 0x142902bd0
namespace ns_Umbra_ArrayMapper_dtor {
namespace Umbra {

// The array an ArrayMapper fills (only the field it writes).
struct MappedArray {
    uint32_t capacity;
    uint32_t count;
};

// ArrayMapper: maps the elements of an array while they are built.
class ArrayMapper {
public:
    ~ArrayMapper();  // src: modding community (Buffout 4 PDB)

private:
    void* base;
    void* elements;
    size_t elementSize;
    MappedArray* target;  // 0x18
    uint32_t count;       // 0x20
};

// Writes the final element count back to the target array.
ArrayMapper::~ArrayMapper()
{
    if (target) {
        target->count = count;
    }
}

}  // namespace Umbra
}   // namespace ns_Umbra_ArrayMapper_dtor

// @f4 0x142904c20
namespace ns_Umbra_ArrayMapper_init {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    int unk28;
};

void Umbra_ArrayMapper_init(UnkObject* self, int value) {
    self->unk28 = value;
}
}   // namespace ns_Umbra_ArrayMapper_init
