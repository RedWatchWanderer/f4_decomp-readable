// Functions of Havok/common/scenedata/material/hkxMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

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
