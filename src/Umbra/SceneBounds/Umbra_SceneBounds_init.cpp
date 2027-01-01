#include "shared/umbra_types.h"
#include "shared/umbra_tag.h"
#include <stdint.h>

namespace Umbra {
template <class T> inline const T& min2(const T& a, const T& b) { return a <= b ? a : b; }
template <class T> inline const T& max2(const T& a, const T& b) { return a >= b ? a : b; }

// The smaller and the greater values of each axis.
inline Vector3 minimum(const Vector3& a, const Vector3& b)
{
    return Vector3(min2(a.x, b.x), min2(a.y, b.y), min2(a.z, b.z));
}
inline Vector3 maximum(const Vector3& a, const Vector3& b)
{
    return Vector3(max2(a.x, b.x), max2(a.y, b.y), max2(a.z, b.z));
}

// A list of numbers in memory of the game; the real object begins at the first address in it that is a multiple of 8.
class IndexList
{
public:
    int* getPtr() const;
    int getSize() const
    {
        const ImpIndexList* list = getImplementation();
        return min2(list->m_size, list->m_capacity);
    }

private:
    struct ImpIndexList
    {
        int* m_ptr;        // 0x0, names guessed
        int m_capacity;    // 0x8
        int m_size;        // 0xc
    };

    const ImpIndexList* getImplementation() const    // name guessed
    {
        return this ? reinterpret_cast<const ImpIndexList*>((reinterpret_cast<uintptr_t>(m_mem) + 7) & ~static_cast<uintptr_t>(7)) : NULL;
    }

    unsigned char m_mem[32];
};

int* IndexList::getPtr() const
{
    return getImplementation()->m_ptr;
}

class StackAlloc
{
    void* unk00[5];
};

// An array somewhere in the data of a tome.
class DataArray
{
public:
    DataArray(const void* base, unsigned int offset, int elemSize, int count) : m_base(base), m_offset(offset), m_elemSize(elemSize), m_count(count) {}

    const void* getPtr() const    // name guessed
    {
        if (!m_offset)
            return NULL;
        return static_cast<const char*>(m_base) + m_offset;
    }
    int getElemSize() const { return m_elemSize; }                                                         // name guessed
    int getCount() const { return m_count; }

private:
    const void* m_base;       // 0x00, names guessed
    unsigned int m_offset;    // 0x08
    int m_elemSize;           // 0x0c
    int m_count;              // 0x10
};

class QueryState;

class QueryContext
{
public:
    QueryState* getState() { return m_state; }
    StackAlloc* getAllocator() { return &m_allocator; }
    TagManager& getTagManager() { return m_tagManager; }    // name guessed

private:
    QueryState* m_state;        // 0x00
    StackAlloc m_allocator;     // 0x08
    void* unk30[4];
    TagManager m_tagManager;    // 0x50
};

// Reads the elements of an array, which could also be in memory that the processor does not see directly.
class ArrayMapper
{
public:
    ArrayMapper(QueryContext* context, const DataArray& array, size_t cacheSize)
        : m_allocator(context->getAllocator()), m_tag(context->getTagManager())
    {
        init(array.getElemSize(), cacheSize);
        setArray(array);
    }
    ~ArrayMapper();

    void setArray(const DataArray& array)
    {
        const void* ptr = array.getPtr();
        m_count = array.getCount();
        m_array = ptr;
    }
    template <class T> void get(T& destination, int index) const { destination = *reinterpret_cast<const T*>(static_cast<const char*>(m_array) + static_cast<ptrdiff_t>(index) * m_elemSize); }

private:
    void init(size_t elemSize, size_t cacheSize);

    StackAlloc* m_allocator;    // 0x00
    const void* m_array;        // 0x08
    void* unk10;
    Tag m_tag;                  // 0x18
    int m_elemSize;             // 0x28
    int unk2c[2];
    int m_count;                // 0x34
};

// The box around objects of the scene.
class SceneBounds
{
public:
    void init(QueryContext& context, const IndexList* objects, const Vector3* bounds, int numBounds);

private:
    AABB m_aabb;    // name guessed
};

class ImpTome
{
public:
    // The box of each object.
    DataArray getObjectBounds() const { return DataArray(this, m_objectBounds, sizeof(AABB), m_numObjects); }

    bool hasObjectBounds() const { return m_objectBounds != 0; }    // name guessed

private:
    unsigned char unk00[0x40];
    int m_numObjects;               // 0x40, names guessed
    unsigned int m_objectBounds;    // 0x44, 0: none
};

class QueryState
{
public:
    const ImpTome* getTome() const { return m_tome; }    // name guessed

private:
    const ImpTome* m_tome;    // 0x0
};

// objects: objects of the scene, can be NULL. bounds: numBounds pairs, each the smallest and the greatest corner of a box.
// src: PC_PDB_2019 0x1428b0330
void SceneBounds::init(QueryContext& context, const IndexList* objects, const Vector3* bounds, int numBounds)
{
    int numObjects = 0;
    if (objects)
        numObjects = objects->getSize();
    if (numObjects + numBounds == 0)
        return;

    Vector3 mn(FLT_MAX, FLT_MAX, FLT_MAX);
    Vector3 mx(-FLT_MAX, -FLT_MAX, -FLT_MAX);

    const ImpTome* tome = context.getState()->getTome();
    if (tome->hasObjectBounds())
    {
        ArrayMapper mapper(&context, tome->getObjectBounds(), 512);
        for (ptrdiff_t i = 0; i < numObjects; i++)
        {
            AABB box;
            mapper.get(box, objects->getPtr()[i]);
            mn = minimum(box.getMin(), mn);
            mx = maximum(box.getMax(), mx);
        }
    }
    for (int i = 0; i < numBounds; i++)
    {
        mn = minimum(bounds[2 * i], mn);
        mx = maximum(bounds[2 * i + 1], mx);
    }
    m_aabb = AABB(mn, mx);
}
}
