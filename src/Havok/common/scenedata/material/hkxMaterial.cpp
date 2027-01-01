// Functions of Havok/common/scenedata/material/hkxMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "shared/HashSlot.h"
#include "shared/HkReferencedObject.h"

// @f4 0x141ab5f80  Havok/common/scenedata/material/hkxMaterial.cpp:38
namespace ns_hkxMaterial_addProperty {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton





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

// @f4 0x141ab6020  Havok/common/scenedata/material/hkxMaterial.cpp:50
namespace ns_hkxMaterial_getProperty {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Property
{
    int32_t m_key;
    int32_t m_value;
};

class hkxMaterial
{
public:
    unsigned int getProperty(int propertyName) const;

    uint8_t unknown000[0xc8];
    Property* m_properties_m_data;
    int32_t m_properties_m_size;
};

unsigned int hkxMaterial::getProperty(int key) const
{
    int32_t last = m_properties_m_size - 1;
    int64_t index = last;
    if (last < 0)
        return -1;

    Property* property = m_properties_m_data + index;
    do
    {
        if (property->m_key == key)
            return property->m_value;
        --property;
        --index;
    } while (index >= 0);

    return -1;
}
}   // namespace ns_hkxMaterial_getProperty

// @f4 0x141ab6060  Havok/common/scenedata/material/hkxMaterial.cpp:67
// src: PC_PDB_2019 0x141ab6060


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
    int m_properties_m_size;
    int m_properties_m_capacityAndFlags;

    hkBool hasProperty(int key) const;
};

hkBool hkxMaterial::hasProperty(int key) const
{
    for (int i = m_properties_m_size - 1; i >= 0; i--)
    {
        if (m_properties[i].m_key == (uint32_t)key)
        {
            return true;
        }
    }
    return false;
}

// @f4 0x141ab6630
struct Object;
struct hkxMaterial_TextureStage;

struct Object
{
    void* m_texture; // +0x0
    int m_usageHint; // +0x8
    int m_tcoordChannel; // +0xc
};

struct hkxMaterial_TextureStage
{
    void* m_texture; // +0x0
    int m_usageHint; // +0x8
    int m_tcoordChannel; // +0xc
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
            o->deleteThisReferencedObject();
        }
    }
}

void* hkxMaterial_TextureStage_operator_assign(hkxMaterial_TextureStage* apArg1, Object* apArg2)
{
    if (apArg1 != (void*)apArg2)
    {
        void* value2 = apArg2->m_texture;
        if (apArg2->m_texture != 0)
        {
            void* value = apArg2->m_texture;
            HkAddReference(apArg2->m_texture);
            value2 = value;
        }
        if (apArg1->m_texture != 0)
        {
            HkRemoveReference(apArg1->m_texture);
        }
        apArg1->m_texture = value2;
    }
    apArg1->m_usageHint = apArg2->m_usageHint;
    apArg1->m_tcoordChannel = apArg2->m_tcoordChannel;
    return apArg1;
}

// @f4 0x141ab67c0  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkxMaterial_Property_expandBy {
struct hkArrayBase_hkxMaterial_Property {
    uint64_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* source, hkArrayBase_hkxMaterial_Property* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* hkArrayBase_hkxMaterial_Property_expandBy(hkArrayBase_hkxMaterial_Property* object, void* alloc, uint32_t count)
{
    int64_t index = object->m_size;
    int32_t capacity = object->m_capacityAndFlags & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        hkArrayUtil_reserve(&newCount, alloc, object, required, 8);
    }
    uint64_t* data = object->m_data;
    object->m_size += (int32_t)count;
    return data + index;
}
}   // namespace ns_hkArrayBase_hkxMaterial_Property_expandBy

// @f4 0x141ab6830  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkxMaterial_Property_reserve {
struct hkArrayBase_hkxMaterial_Property
{
    int unk00;
    int unk04;
    int m_size;
    uint32_t m_capacityAndFlags;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, hkArrayBase_hkxMaterial_Property* table, int capacity, int mode);

HashSlot* hkArrayBase_hkxMaterial_Property_reserve(hkArrayBase_hkxMaterial_Property* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->m_capacityAndFlags & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkxMaterial_Property_reserve

// @f4 0x141ab6890  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkxMaterial_Property_hkContainerHeapAllocator_expandBy {
// src: placeholder name hkArray_hkxMaterial_Property_hkContainerHeapAllocator_expandBy (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct Property { char bytes[8]; };
struct hkArray_hkxMaterial_Property {
    Property *m_data; int m_size; int m_capacityAndFlags;
    Property *hkArray_hkxMaterial_Property_hkContainerHeapAllocator_expandBy(int n);
};
Property *hkArray_hkxMaterial_Property::hkArray_hkxMaterial_Property_hkContainerHeapAllocator_expandBy(int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize < want ? want : newSize, 8);
    }
    Property *p = m_data + oldSize;
    m_size += n;
    return p;
}
}   // namespace ns_hkArray_hkxMaterial_Property_hkContainerHeapAllocator_expandBy
