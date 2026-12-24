// Functions of Havok/physics/physics/collide/modifier/welding/hknpWeldingModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <Windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141782000
namespace ns_hkLocalBuffer_hknpWeldingUtil_ManifoldData_ctor {
// src: PC_PDB_2019 0x141782000

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern int hkMemoryRouter_s_memoryRouter;

class ManifoldData {
public:
    char m_pad[80];
};

class LocalBuffer;

class hkLifoAllocator {
public:
    char m_pad[0x10];
    int m_maxSize;
    char* m_current;
    char* m_end;

protected:
    void* allocateFromNewSlab(int nbytes);

    friend void* hkLocalBuffer_hknpWeldingUtil_ManifoldData_ctor(LocalBuffer* self, int capacity, char const* what);
};

class LocalBuffer {
public:
    ManifoldData* m_data;
    int m_size;
};

void* hkLocalBuffer_hknpWeldingUtil_ManifoldData_ctor(LocalBuffer* self, int capacity, char const* what) {
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = capacity * static_cast<int>(sizeof(ManifoldData));
    int aligned = (bytes + 0x7f) & ~0x7f;
    char* pointer = allocator->m_current;
    char* newPointer = pointer + aligned;
    ManifoldData* data;
    if (aligned > allocator->m_maxSize || newPointer > allocator->m_end) {
        data = static_cast<ManifoldData*>(allocator->allocateFromNewSlab(aligned));
    } else {
        allocator->m_current = newPointer;
        data = reinterpret_cast<ManifoldData*>(pointer);
    }
    self->m_data = data;
    self->m_size = capacity;
    return self;
}
}   // namespace ns_hkLocalBuffer_hknpWeldingUtil_ManifoldData_ctor

// @f4 0x141782090
namespace ns_hkLocalBuffer_hknpWeldingUtil_ManifoldData_dtor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};

namespace hknpWeldingUtil
{
    class ManifoldData
    {
        char data[80];
    };
}

// src: PC_PDB_2019 0x141782090
template <>
hkLocalBuffer<hknpWeldingUtil::ManifoldData>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hknpWeldingUtil::ManifoldData)) + 127) & ~127;
    hknpWeldingUtil::ManifoldData* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->blockFree(p, numBytes);
}
}   // namespace ns_hkLocalBuffer_hknpWeldingUtil_ManifoldData_dtor
