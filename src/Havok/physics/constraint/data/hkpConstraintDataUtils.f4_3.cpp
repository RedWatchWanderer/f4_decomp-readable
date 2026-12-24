// Functions of Havok/physics/constraint/data/hkpConstraintDataUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1417c16a0
namespace ns_hkpConstraintDataUtils_copyAtoms_hkpHingeLimitsData {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" void hkString_memCpy(void* dst, const void* src, int nbytes);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

struct hkMemoryRouter {
    unsigned char pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkpHingeLimitsData {
public:
    unsigned char pad[0x20];
    unsigned char m_atoms[0x90];

    void* operator new(size_t nbytes) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router->m_heap->blockAlloc(static_cast<int>(nbytes));
    }

    hkpHingeLimitsData();
};

template <typename T>
T* hkpConstraintDataUtils_copyAtoms(const T* data);

// src: PC_PDB_2019 0x1417c16a0
template <>
hkpHingeLimitsData* hkpConstraintDataUtils_copyAtoms<hkpHingeLimitsData>(const hkpHingeLimitsData* data) {
    hkpHingeLimitsData* newData = new hkpHingeLimitsData();
    hkString_memCpy(newData->m_atoms, data->m_atoms, sizeof(newData->m_atoms));
    return newData;
}
}   // namespace ns_hkpConstraintDataUtils_copyAtoms_hkpHingeLimitsData
