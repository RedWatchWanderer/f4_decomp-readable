// Functions of Havok/cloth/cloth/buffer/usage/hclBufferUsageTracker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include <stddef.h>

// @f4 0x141fb0350
namespace ns_hclBufferUsageTracker_trackClothDataBufferUsage {
struct Element
{
    uint8_t unk00[0x128];
};

struct BuildContext
{
    uint64_t unk00;
    Element* elements;
    int32_t count;
    int32_t selection;
};

struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(BuildContext* context);
};

struct Record
{
    int32_t id;
    uint8_t unk04[0x0c];
};

struct Item
{
    uint8_t unk00[0x18];
    int32_t* indices;
    int32_t indexCount;
    uint8_t unk24[4];
    Record* records;
    int32_t recordCount;
};

struct Root
{
    uint8_t unk00[0x48];
    Object** objects;
    uint8_t unk50[8];
    Item** items;
    int32_t count;
};

struct Database
{
    void (**unk00)(Database*, Element*, int32_t);
};

extern Database hkContainerHeapAllocator_s_alloc;

void hclBufferUsageTracker_ctor(BuildContext* context, Root* root);
void hclBufferUsageTracker_getBufferUsageResult(BuildContext* context, int32_t id, void* data);
void hclBufferUsageTracker_BufferTracker_dtor(Element* element);

void hclBufferUsageTracker_trackClothDataBufferUsage(Root* root)
{
    for (int32_t index = 0; index < root->count; ++index)
    {
        Item* item = root->items[index];
        BuildContext context;
        hclBufferUsageTracker_ctor(&context, root);

        for (int32_t i = 0; i < item->indexCount; ++i)
        {
            int32_t objectIndex = item->indices[i];
            Object* object = root->objects[objectIndex];
            object->unk38(&context);
        }

        for (int32_t i = 0; i < item->recordCount; ++i)
        {
            Record* record = &item->records[i];
            hclBufferUsageTracker_getBufferUsageResult(&context, record->id, &record->unk04);
        }

        int32_t remaining = context.count - 1;
        if (remaining >= 0)
        {
            Element* element = &context.elements[remaining];
            do
            {
                hclBufferUsageTracker_BufferTracker_dtor(element);
                --element;
                --remaining;
            } while (remaining >= 0);
        }

        int32_t selection = context.selection;
        context.count = 0;
        if (selection >= 0)
            hkContainerHeapAllocator_s_alloc.unk00[4](&hkContainerHeapAllocator_s_alloc, context.elements, (selection & 0x3fffffff) * static_cast<int32_t>(sizeof(Element)));
    }
}
}   // namespace ns_hclBufferUsageTracker_trackClothDataBufferUsage

// @f4 0x141fb04b0
namespace ns_hclBufferUsageTracker_BufferTracker_setNumberOfVertices {
struct LayerState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void hkBitFieldBase_setSizeAndFill(LayerState* state, void* unused1, uint32_t mode, void* unused2);

struct LayerGrid {
    void hclBufferUsageTracker_BufferTracker_setNumberOfVertices(uint32_t mode);

    LayerState first[4];
    LayerState second[4];
    LayerState third[4];
    bool dirty;
};

// Resets every layer to mode and clears the dirty flag.
void LayerGrid::hclBufferUsageTracker_BufferTracker_setNumberOfVertices(uint32_t mode) {
    for (uint32_t i = 0; i < 4; ++i) {
        hkBitFieldBase_setSizeAndFill(&first[i], 0, mode, 0);
        hkBitFieldBase_setSizeAndFill(&second[i], 0, mode, 0);
        hkBitFieldBase_setSizeAndFill(&third[i], 0, mode, 0);
    }
    dirty = false;
}
}   // namespace ns_hclBufferUsageTracker_BufferTracker_setNumberOfVertices

// @f4 0x141fb0540
namespace ns_hclBufferUsageTracker_flagAllVerticesRead {
struct hkBitField
{
    uint32_t* m_words;
    int32_t m_wordCount;
    int32_t m_wordCapacity;
    int32_t m_numBits;
    int32_t m_padding;

    void set(int index) { m_words[index >> 5] |= (1 << (index & 0x1f)); }
    bool get(int index) const { return ((m_words[index >> 5] >> (index & 31)) & 1) != 0; }
};

struct hclClothData;

namespace hclBufferUsage
{
enum Component
{
    COMPONENT_POSITION,
    COMPONENT_NORMAL,
    COMPONENT_TANGENT,
    COMPONENT_BITANGENT
};
}

class hclBufferUsageTracker
{
public:
    struct BufferTracker
    {
        hkBitField m_verticesRead[4];
        hkBitField m_verticesReadBeforeWrite[4];
        hkBitField m_verticesWritten[4];
        uint8_t m_trailing[0x8];
    };

    void flagAllVerticesRead(unsigned int buffer, hclBufferUsage::Component component);

    const hclClothData* m_clothData;
    BufferTracker* m_bufferUsage;
    int32_t m_bufferUsageSize;
    int32_t m_bufferUsageCapacity;
};

// src: PC_PDB_2019 0x141fb0540
void hclBufferUsageTracker::flagAllVerticesRead(unsigned int buffer, hclBufferUsage::Component component)
{
    BufferTracker& tracker = m_bufferUsage[(int)buffer];
    const int numVertices = tracker.m_verticesReadBeforeWrite[component].m_numBits;
    for (int vertex = 0; vertex < numVertices; ++vertex)
    {
        tracker.m_verticesRead[component].set(vertex);
        if (!tracker.m_verticesWritten[component].get(vertex))
        {
            tracker.m_verticesReadBeforeWrite[component].set(vertex);
        }
    }
}
}   // namespace ns_hclBufferUsageTracker_flagAllVerticesRead

// @f4 0x141fb0600
namespace ns_hclBufferUsageTracker_flagAllVerticesWritten {
template <class Array>
struct hkBitFieldStorage
{
    Array m_words;
    int m_numBits;
};

template <class Storage>
class hkBitFieldBase
{
public:
    void assignAll(int value)
    {
        hkString::memSet4(m_storage.m_words.begin(), -value, m_storage.m_words.getSize());
    }

private:
    Storage m_storage;
};

typedef hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32> > > hkBitField;

struct hclBufferUsage
{
    enum Component : int;
    enum { NUM_COMPONENTS = 4 };
};

class hclClothData;

class hclBufferUsageTracker
{
public:
    void flagAllVerticesWritten(unsigned int bufferIndex, hclBufferUsage::Component component);

private:
    struct BufferTracker
    {
        hkBitField m_verticesRead[hclBufferUsage::NUM_COMPONENTS];
        hkBitField m_verticesReadBeforeWrite[hclBufferUsage::NUM_COMPONENTS];
        hkBitField m_verticesWritten[hclBufferUsage::NUM_COMPONENTS];
        hkBool m_trianglesRead;
    };

    const hclClothData* m_clothData;
    hkArray<BufferTracker> m_bufferTrackers;
};

// src: PC_PDB_2019 0x141fb0600
void hclBufferUsageTracker::flagAllVerticesWritten(unsigned int bufferIndex, hclBufferUsage::Component component)
{
    m_bufferTrackers[bufferIndex].m_verticesWritten[component].assignAll(1);
}
}   // namespace ns_hclBufferUsageTracker_flagAllVerticesWritten

// @f4 0x141fb0650
namespace ns_hclBufferUsageTracker_flagVertexRead {
namespace hclBufferUsage
{
    enum Component
    {
        COMPONENT_0 = 0
    };
}

struct hclClothData;

struct BitField
{
    uint32_t* m_data;
    int m_size;
    int m_capacityAndFlags;
    int m_numBits;
    int m_pad14;
};

struct BufferTracker
{
    BitField m_flagsA[4];
    BitField m_flagsB[4];
    BitField m_flagsC[4];
    uint64_t m_unk120;
};

struct BufferTrackerArray
{
    BufferTracker* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hclBufferUsageTracker
{
public:
    void flagVertexRead(unsigned int buffer, unsigned int vertex, hclBufferUsage::Component component);

    const hclClothData* m_clothData;
    BufferTrackerArray m_bufferUsage;
};

// src: PC_PDB_2019 0x141fb0650
void hclBufferUsageTracker::flagVertexRead(unsigned int buffer, unsigned int vertex, hclBufferUsage::Component component)
{
    BufferTracker& tracker = m_bufferUsage.m_data[(int)buffer];
    int64_t wordIdx = (int64_t)(int)vertex >> 5;
    tracker.m_flagsA[component].m_data[wordIdx] |= 1u << (vertex & 0x1f);
    if (!((tracker.m_flagsC[component].m_data[wordIdx] >> (vertex & 0x1f)) & 1))
    {
        tracker.m_flagsB[component].m_data[wordIdx] |= 1u << (vertex & 0x1f);
    }
}
}   // namespace ns_hclBufferUsageTracker_flagVertexRead

// @f4 0x141fb06c0
namespace ns_hclBufferUsageTracker_flagVertexWritten {
namespace hclBufferUsage
{
enum Component : int
{
};
}

struct hclClothData;

struct hclBufferUsageTracker
{
    const hclClothData* m_clothData;
    void* m_bufferUsage;
    uint8_t pad10[8];

    // src: PC_PDB_2019 0x141fb06c0
    void flagVertexWritten(int buffer, unsigned int vertex, hclBufferUsage::Component component);
};

void hclBufferUsageTracker::flagVertexWritten(int buffer, unsigned int vertex, hclBufferUsage::Component component)
{
    __int64 index = (__int64)component + 8;
    index = index * 3;
    __int64 offset = (__int64)buffer * 0x128 + index * 8;
    uint8_t* usage = (uint8_t*)m_bufferUsage + offset;
    __int64 wordIndex = (__int64)(int)vertex >> 5;
    unsigned int bitIndex = (unsigned int)vertex & 0x1f;
    unsigned int* flags = (unsigned int*)(*(uint8_t**)usage + wordIndex * 4);
    *flags |= 1u << bitIndex;
}
}   // namespace ns_hclBufferUsageTracker_flagVertexWritten

// @f4 0x141fb0710
namespace ns_hclBufferUsageTracker_flagTrianglesRead {
struct Item {
    char unused0[0x120];
    bool dirty;
    char unused121[7];
};

// Marks item `index` of the object's 0x128-byte item table (+0x8) as dirty.
void hclBufferUsageTracker_flagTrianglesRead(const char* object, int index)
{
    (*reinterpret_cast<Item* const*>(object + 8))[index].dirty = true;
}
}   // namespace ns_hclBufferUsageTracker_flagTrianglesRead

// @f4 0x141fb0730
namespace ns_hclBufferUsageTracker_getClothData {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t hclBufferUsageTracker_getClothData(const Object* object)
{
    return object->value;
}
}   // namespace ns_hclBufferUsageTracker_getClothData

// @f4 0x141fb0870
namespace ns_hclBufferUsageTracker_getBufferUsageResult {
struct DisplayModeTable;
extern "C" bool* hclBufferUsageTracker_isRead(DisplayModeTable*, bool*, int, int);
extern "C" bool* hclBufferUsageTracker_isReadBeforeWrite(DisplayModeTable*, bool*, int, int);
extern "C" bool* hclBufferUsageTracker_isWritten(DisplayModeTable*, bool*, int, int);
extern "C" bool* hclBufferUsageTracker_isFullyWritten(DisplayModeTable*, bool*, int, int);
extern "C" uint8_t* hclBufferUsageTracker_areTrianglesRead(DisplayModeTable*, bool*, int);

void hclBufferUsageTracker_getBufferUsageResult(DisplayModeTable* table, int mode, uint8_t* output)
{
    uint8_t* entry = output;
    bool first;
    for (int index = 0; index < 4; ++index, ++entry) {
        bool second, fourth, third;
        uint8_t flags = 0;
        if (*hclBufferUsageTracker_isRead(table, &first, mode, index))
            flags |= 1;
        if (*hclBufferUsageTracker_isWritten(table, &second, mode, index))
            flags |= 2;
        if (*hclBufferUsageTracker_isReadBeforeWrite(table, &fourth, mode, index))
            flags |= 8;
        if (*hclBufferUsageTracker_isFullyWritten(table, &third, mode, index))
            flags |= 4;
        *entry = flags;
    }

    output[4] = *hclBufferUsageTracker_areTrianglesRead(table, &first, mode);
}
}   // namespace ns_hclBufferUsageTracker_getBufferUsageResult

// @f4 0x141fb0950
namespace ns_hclBufferUsageTracker_isRead {
class hkBool
{
public:
    char m_bool;
};

namespace hclBufferUsage
{
enum Component
{
    COMPONENT_0 = 0
};
}

class hclClothData;

class hclBufferUsageTracker
{
public:
    hkBool isRead(unsigned int buffer, hclBufferUsage::Component component) const;

    const hclClothData* m_clothData;
    char* m_bufferUsage;
};

// src: PC_PDB_2019 0x141fb0950
hkBool hclBufferUsageTracker::isRead(unsigned int buffer, hclBufferUsage::Component component) const
{
    hkBool result;
    int index = (int)component;
    char* tracker = m_bufferUsage + (long long)(int)buffer * 0x128;
    int count = *(int*)(tracker + index * 24 + 0x10);
    int i = 0;
    if (count > 0)
    {
        unsigned int* bits = *(unsigned int**)(tracker + index * 24);
        for (; i < count; i++)
        {
            unsigned int value = bits[i >> 5] >> (i & 0x1f);
            if ((value & 1) != 0)
            {
                result.m_bool = 1;
                return result;
            }
        }
    }
    result.m_bool = 0;
    return result;
}
}   // namespace ns_hclBufferUsageTracker_isRead

// @f4 0x141fb09c0
namespace ns_hclBufferUsageTracker_isReadBeforeWrite {
// hclBufferUsageTracker_isReadBeforeWrite: reports whether any bit is set in the bit field of sub-entry a_subIndex of entry
// a_index.

struct hkBool
{
    hkBool(bool a_value) : value(a_value) {}

    char value;
};

struct BitField
{
    uint32_t* words;
    unsigned char pad08[8];
    int numBits;
    int pad14;
};

struct SubEntry
{
    BitField bits;
};

struct Entry128
{
    unsigned char pad000[0x60];
    SubEntry subEntries[8];
    unsigned char pad120[0x8];
};

struct BitTable
{
    hkBool hclBufferUsageTracker_isReadBeforeWrite(int a_index, int a_subIndex) const;

    void* unk00;
    Entry128* entries;
};

hkBool BitTable::hclBufferUsageTracker_isReadBeforeWrite(int a_index, int a_subIndex) const
{
    const Entry128* entry = &entries[a_index];
    int numBits = entry->subEntries[a_subIndex].bits.numBits;
    for (int i = 0; i < numBits; ++i) {
        if ((entry->subEntries[a_subIndex].bits.words[i >> 5] >> (i & 0x1f)) & 1) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_hclBufferUsageTracker_isReadBeforeWrite

// @f4 0x141fb0a30
namespace ns_hclBufferUsageTracker_isWritten {
struct BitArray
{
    const uint32_t* words;
    uint64_t storageInfo;
    int32_t bitCount;
};

struct BitArrayGroup
{
    uint8_t groupData[0xc0];
    BitArray masks[3];
    uint8_t groupState[0x20];
};

struct BitArrayCollection
{
    uint64_t groupStorageInfo;
    const BitArrayGroup* groups;
};

bool* hclBufferUsageTracker_isWritten(const BitArrayCollection* collection, bool* result,
                   int32_t groupIndex, int32_t maskIndex)
{
    const BitArrayGroup& group = collection->groups[groupIndex];
    int32_t count = group.masks[maskIndex].bitCount;
    int32_t index = 0;
    if (count > 0)
    {
        const uint32_t* words = group.masks[maskIndex].words;
        do
        {
            bool isSet = (words[static_cast<int64_t>(index) >> 5] >> (index & 31)) & 1;
            if (isSet)
            {
                *result = true;
                return result;
            }
        } while (++index < count);
    }
    *result = false;
    return result;
}
}   // namespace ns_hclBufferUsageTracker_isWritten

// @f4 0x141fb0ab0
namespace ns_hclBufferUsageTracker_isFullyWritten {
struct Cls {
    uint8_t unk00[8];
    uint8_t* base;
};

extern "C" uint8_t* hclBufferUsageTracker_isFullyWritten(Cls* self, uint8_t* out, int32_t a3, int32_t a4)
{
    int64_t r11 = static_cast<int64_t>(a3) * 0x128;
    r11 += reinterpret_cast<int64_t>(self->base);
    int64_t rcx = static_cast<int64_t>(a4);
    int64_t rax = rcx + rcx * 2;
    int32_t r9d = *reinterpret_cast<int32_t*>(r11 + rax * 8 + 0xd0);
    int32_t eax = 0;
    if (r9d > 0) {
        int64_t rcx2 = rcx + rcx * 2;
        uint32_t* r11b = *reinterpret_cast<uint32_t**>(r11 + rcx2 * 8 + 0xc0);
        do {
            int64_t rdx = static_cast<int64_t>(eax);
            uint32_t ecx = static_cast<uint32_t>(eax);
            rdx >>= 5;
            ecx &= 0x1f;
            uint32_t r8d = r11b[rdx];
            r8d >>= ecx;
            if ((r8d & 1) == 0) {
                out[0] = 0;
                return out;
            }
            ++eax;
        } while (eax < r9d);
    }
    out[0] = 1;
    return out;
}
}   // namespace ns_hclBufferUsageTracker_isFullyWritten

// @f4 0x141fb0b30
namespace ns_hclBufferUsageTracker_areTrianglesRead {
struct Bool {
    char value;
    Bool(char b) : value(b) {}
};

struct Item {
    char unused0[0x120];
    char dirty;
    char unused121[7];
};

struct Table {
    void* unused0;
    Item* items;
    Bool hclBufferUsageTracker_areTrianglesRead(int index) const;
};

// Returns, as a one-byte boolean by value, the dirty flag of item `index` of the 0x128-byte item table.
Bool Table::hclBufferUsageTracker_areTrianglesRead(int index) const
{
    return Bool(items[index].dirty);
}
}   // namespace ns_hclBufferUsageTracker_areTrianglesRead

// @f4 0x141fb0bf0
namespace ns_hkArrayUtil_destruct_hclBufferUsageTracker_BufferTracker {
// hkArrayUtil::destruct<hclBufferUsageTracker::BufferTracker>: destroys n trackers, last first.
// src: claim signature (the specialisation for non-POD types)

class hclBufferUsageTracker
{
public:
    struct BufferTracker
    {
        ~BufferTracker();

        uint8_t unk000[0x128];
    };
};

namespace hkTrait
{
    template <int VALUE>
    struct TraitBool
    {
    };
}

class hkArrayUtil
{
public:
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);
};

template <>
void hkArrayUtil::destruct<hclBufferUsageTracker::BufferTracker>(hclBufferUsageTracker::BufferTracker* t, int n,
                                                                  hkTrait::TraitBool<0>)
{
    for (int i = n - 1; i >= 0; i--)
        t[i].~BufferTracker();
}
}   // namespace ns_hkArrayUtil_destruct_hclBufferUsageTracker_BufferTracker

// @f4 0x141fb0c70
namespace ns_hclBufferUsageTracker_BufferTracker_ctor {
struct Range
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct Group
{
    Range ranges[4];
};

Group* hclBufferUsageTracker_BufferTracker_ctor(Group* groups)
{
    int count = 3;
    int index1;
    Range* range = groups[0].ranges;
    index1 = count;
    do
    {
        --index1;
        range->unk00 = 0;
        range->unk08 = 0;
        range->unk0c = 0x80000000;
        range->unk10 = 0;
        ++range;
    } while (index1 >= 0);

    int index2 = count;
    uint8_t* p = (uint8_t*)&groups[1].ranges[0].unk0c;
    do
    {
        --index2;
        *(uint64_t*)(p - 0xc) = 0;
        *(uint32_t*)(p - 4) = 0;
        *(uint32_t*)p = 0x80000000;
        *(uint32_t*)(p + 4) = 0;
        p += 0x18;
    } while (index2 >= 0);

    p = (uint8_t*)&groups[2].ranges[0].unk0c;
    do
    {
        --count;
        *(uint64_t*)(p - 0xc) = 0;
        *(uint32_t*)(p - 4) = 0;
        *(uint32_t*)p = 0x80000000;
        *(uint32_t*)(p + 4) = 0;
        p += 0x18;
    } while (count >= 0);

    return groups;
}
}   // namespace ns_hclBufferUsageTracker_BufferTracker_ctor

// @f4 0x141fb0d00
namespace ns_hkArray_dtor_hclBufferUsageTracker {
// src: PC_PDB_2019 0x141fb0d00
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hclBufferUsageTracker
{
	class BufferTracker
	{
	public:
		~BufferTracker();

		char m_pad[296];
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x141fb0d00
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hclBufferUsageTracker::BufferTracker, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_dtor_hclBufferUsageTracker

// @f4 0x141fb0ed0
namespace ns_hclBufferUsageTracker_dtor {
class hclClothData;

// src: PC_PDB_2019 0x141fb0ed0
class hclBufferUsageTracker
{
    // src: Reasoned from the component read and write tracking methods.
    struct VertexMask
    {
        hkArray<hkUint32> m_words;
        int m_numBits;
    };

    struct ComponentTracker
    {
        VertexMask m_read;
        VertexMask m_written;
        VertexMask m_readBeforeWrite;
    };

    // src: PC_PDB_2019 0x141fb0da0
    struct BufferTracker
    {
        ~BufferTracker();

        // src: Reasoned from per-component vertex usage and the element stride.
        ComponentTracker m_components[4];
        unsigned int m_numVertices;
        unsigned int m_componentMask;
    };

public:
    ~hclBufferUsageTracker();

private:
    const hclClothData* m_clothData;
    hkArray<BufferTracker, hkContainerHeapAllocator> m_bufferUsage;
};

// src: PC_PDB_2019 0x141fb0ed0
hclBufferUsageTracker::~hclBufferUsageTracker()
{
}
}   // namespace ns_hclBufferUsageTracker_dtor

// @f4 0x141fb0f60
namespace ns_hclBufferUsageTracker_BufferTracker_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hclBufferUsageTracker_BufferTracker_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x128);
    }
}
}   // namespace ns_hclBufferUsageTracker_BufferTracker_operator_delete

// @f4 0x141fb0fd0
namespace ns_hclBufferUsageTracker_BufferTracker_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hclBufferUsageTracker_BufferTracker_dtor(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* hclBufferUsageTracker_BufferTracker_scalar_deleting_dtor(void* p, uint32_t flags) {
    hclBufferUsageTracker_BufferTracker_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x128);
    }
    return p;
}
}   // namespace ns_hclBufferUsageTracker_BufferTracker_scalar_deleting_dtor

// @f4 0x141fb1020
namespace ns_hkArrayBase_hclBufferUsageTracker_BufferTracker_clearAndDeallocate {
// A Havok memory allocator.  src: modding community (hkMemoryAllocator)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t numBytes);
    virtual void blockFree(void* p, int32_t numBytes);
    virtual void* bufAlloc(int32_t& reqNumBytes);
    virtual void bufFree(void* p, int32_t numBytes);
};

// A 0x128-byte Havok element with an out-of-line destructor.
struct BigElement;
void hclBufferUsageTracker_BufferTracker_dtor(BigElement* element);

struct BigElement {
    ~BigElement() { hclBufferUsageTracker_BufferTracker_dtor(this); }

    uint8_t unk00[0x128];
};

// A Havok array of big elements.  src: modding community (hkArray)
struct BigElementArray {
    void hkArrayBase_hclBufferUsageTracker_BufferTracker_clearAndDeallocate(hkMemoryAllocator& allocator);

    BigElement* data;
    int32_t size;
    int32_t capacityAndFlags;
};

// Destroys every element (last first), frees the storage and resets the array.
void BigElementArray::hkArrayBase_hclBufferUsageTracker_BufferTracker_clearAndDeallocate(hkMemoryAllocator& allocator) {
    BigElement* elements = data;
    for (int32_t i = size - 1; i >= 0; --i) {
        elements[i].~BigElement();
    }
    size = 0;
    if (capacityAndFlags >= 0) {
        allocator.bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(BigElement)));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclBufferUsageTracker_BufferTracker_clearAndDeallocate

// @f4 0x141fb10b0
namespace ns_hkArrayBase_hclBufferUsageTracker_BufferTracker_reserve {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// class key unknown (no RTTI)
class hclBufferUsageTracker {
public:
    // class key unknown (no RTTI)
    struct BufferTracker {
        uint8_t data[0x128];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArrayBase<hclBufferUsageTracker::BufferTracker>::_reserve(hkMemoryAllocator& allocator, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        return hkArrayUtil::_reserve(allocator, this, newCapacity, sizeof(hclBufferUsageTracker::BufferTracker));
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkArrayBase_hclBufferUsageTracker_BufferTracker_reserve

// @f4 0x141fb11e0
namespace ns_hkArrayBase_hclBufferUsageTracker_BufferTracker_clear {
class hclBufferUsageTracker
{
public:
    struct BufferTracker
    {
        ~BufferTracker();
        char data[0x128];
    };
};

template <class T> class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141fb11e0
template <class T> void hkArrayBase<T>::clear()
{
    T* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~T();
    m_size = 0;
}

template void hkArrayBase<hclBufferUsageTracker::BufferTracker>::clear();
}   // namespace ns_hkArrayBase_hclBufferUsageTracker_BufferTracker_clear

// @f4 0x141fb1240
namespace ns_hkArray_clearAndDeallocate_hclBufferUsageTracker {
// src: PC_PDB_2019 0x141fb1240
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hclBufferUsageTracker
{
	class BufferTracker
	{
	public:
		~BufferTracker();

		char m_pad[296];
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x141fb1240
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hclBufferUsageTracker::BufferTracker, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_clearAndDeallocate_hclBufferUsageTracker
