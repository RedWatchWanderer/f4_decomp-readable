// Functions of Havok/common/scenedata/material/hkxMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141ab5f80
namespace ns_hkxMaterial_addProperty {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton

struct hkResult {
    hkResult(int e = 0) : m_enum(e) {}
    int m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int numElem, int elemSize);
};

class hkBool
{
public:
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkResult reserve(int n)
    {
        if (getCapacity() < n) {
            int c = getCapacity() * 2;
            return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, n < c ? c : n, sizeof(T));
        }
        return hkResult(0);
    }
    T* expandBy(int n)
    {
        int s = m_size;
        reserve(n + s);
        m_size += n;
        return m_data + s;
    }
};

class hkxMaterial
{
public:
    struct Property { int m_key; int m_value; };

    hkBool hasProperty(int key) const;
    void addProperty(int key, int value);

    char pad00[200];
    hkArray<Property> m_properties;   // 0xc8
};

// src: PC_PDB_2019 0x141ab5f80
void hkxMaterial::addProperty(int key, int value)
{
    if (!hasProperty(key))
    {
        Property* p = m_properties.expandBy(1);
        p->m_key = key;
        p->m_value = value;
    }
}
}   // namespace ns_hkxMaterial_addProperty

// @f4 0x141ab6020
namespace ns_hkxMaterial_getProperty {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkxMaterialProperty
{
    int32_t unknown000;
    int32_t unknown004;
};

class hkxMaterial
{
public:
    unsigned int getProperty(int propertyName) const;

    uint8_t unknown000[0xc8];
    hkxMaterialProperty* properties;
    int32_t propertyCount;
};

unsigned int hkxMaterial::getProperty(int propertyName) const
{
    int32_t last = propertyCount - 1;
    int64_t index = last;
    if (last < 0)
        return -1;

    hkxMaterialProperty* property = properties + index;
    do
    {
        if (property->unknown000 == propertyName)
            return property->unknown004;
        --property;
        --index;
    } while (index >= 0);

    return -1;
}
}   // namespace ns_hkxMaterial_getProperty

// @f4 0x141ab6060
namespace ns_hkxMaterial_hasProperty {
// src: PC_PDB_2019 0x141ab6060

class hkBool
{
public:
    hkBool(bool value) : m_bool(value ? 1 : 0) {}

    char m_bool;
};

class hkxMaterial
{
public:
    struct Property
    {
        uint32_t m_key;
        uint32_t m_value;
    };

    char m_baseData[0xc8];
    Property* m_properties;
    int m_propertyCount;
    int m_propertyCapacityAndFlags;

    hkBool hasProperty(int key) const;
};

hkBool hkxMaterial::hasProperty(int key) const
{
    for (int i = m_propertyCount - 1; i >= 0; i--)
    {
        if (m_properties[i].m_key == (uint32_t)key)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_hkxMaterial_hasProperty

// @f4 0x141ab6630
namespace ns_hkxMaterial_TextureStage_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkxMaterial_TextureStage_operator_assign(Object2* apArg1, Object* apArg2)
{
    if ((void*)apArg1 != (void*)apArg2)
    {
        void* value2 = apArg2->m0;
        if (apArg2->m0 != 0)
        {
            void* value = apArg2->m0;
            HkAddReference(apArg2->m0);
            value2 = value;
        }
        if (apArg1->m0 != 0)
        {
            HkRemoveReference(apArg1->m0);
        }
        apArg1->m0 = value2;
    }
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    return apArg1;
}
}   // namespace ns_hkxMaterial_TextureStage_operator_assign

// @f4 0x141ab67c0
namespace ns_hkArrayBase_hkxMaterial_Property_expandBy {
struct Buffer {
    uint64_t* data;
    int32_t count;
    int32_t capacity;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* source, Buffer* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* hkArrayBase_hkxMaterial_Property_expandBy(Buffer* object, void* source, uint32_t count)
{
    int64_t index = object->count;
    int32_t capacity = object->capacity & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        hkArrayUtil_reserve(&newCount, source, object, required, 8);
    }
    uint64_t* data = object->data;
    object->count += (int32_t)count;
    return data + index;
}
}   // namespace ns_hkArrayBase_hkxMaterial_Property_expandBy

// @f4 0x141ab6830
namespace ns_hkArrayBase_hkxMaterial_Property_reserve {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkxMaterial_Property_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkxMaterial_Property_reserve

// @f4 0x141ab6890
namespace ns_hkArray_hkxMaterial_Property_hkContainerHeapAllocator_expandBy {
// src: placeholder name hkArray_hkxMaterial_Property_hkContainerHeapAllocator_expandBy (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkElemStub { char bytes[8]; };
struct hkArrayStub {
    hkElemStub *data; int size; int capacityAndFlags;
    hkElemStub *hkArray_hkxMaterial_Property_hkContainerHeapAllocator_expandBy(int n);
};
hkElemStub *hkArrayStub::hkArray_hkxMaterial_Property_hkContainerHeapAllocator_expandBy(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize < want ? want : newSize, 8);
    }
    hkElemStub *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace ns_hkArray_hkxMaterial_Property_hkContainerHeapAllocator_expandBy
