// Functions of Havok/physics/physics/classes/reflections/hknpVehicleDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141e079a0
namespace ns_hknpVehicleData_dtor {
// hknpVehicleData's destructor: destroys its embedded object and its two arrays.
// src: symbol map (??1hknpVehicleData@@UEAA@XZ)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint32_t m_memSizeAndRefCount;
};

struct hknpVehicleWheel
{
    uint8_t unk00[0x28];
};

class __declspec(novtable) hknpVehicleData : public hkReferencedObject
{
public:
    virtual ~hknpVehicleData();

    uint8_t unk10[0x90 - 0x10];
    hkArray<hknpVehicleWheel> m_wheelParams;
    hkArray<int8_t> m_numWheelsPerAxle;
    hkBaseObject m_frictionDescription;
};

hknpVehicleData::~hknpVehicleData()
{
}
}   // namespace ns_hknpVehicleData_dtor
