// Functions of Havok/physics/physics/collide/modifier/welding/hknpWeldingModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>

// @f4 0x141781f80
namespace ns_hkDeallocateStack_hknpWeldingUtil_ManifoldData {
struct hkLifoAllocator;
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int numBytes);

struct hkLifoAllocator {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;


    void fastBlockFree(char* p, int numBytes) {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && p + rounded == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
            return;
        }
        hkLifoAllocator_slowBlockFree(this, p, rounded);
    }
};

struct hkLifoAllocator;
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int numBytes);  // src: reasoned

extern DWORD hkMemoryRouter_s_memoryRouter;  // src: reasoned

struct hkbGeneratorOutput { char d[80]; };

// src: PC_PDB_2019 0x141781f80
void hkDeallocateStack_hknpWeldingUtil_ManifoldData(hkbGeneratorOutput* ptr, int n) {
    int bytes = (n * 80 + 127) & ~127;
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    stack->fastBlockFree((char*)ptr, bytes);
}
}   // namespace ns_hkDeallocateStack_hknpWeldingUtil_ManifoldData
