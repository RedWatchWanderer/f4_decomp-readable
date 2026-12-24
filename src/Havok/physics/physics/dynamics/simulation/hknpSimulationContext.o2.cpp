// Functions of Havok/physics/physics/dynamics/simulation/hknpSimulationContext in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x141774f30
namespace ns_hknpSimulationContext_getCurrentThreadNumber {
extern "C" __declspec(dllimport) unsigned long __stdcall TlsGetValue(unsigned long dwTlsIndex);

// The TLS slot the simulation context keeps its per-thread number in.
extern unsigned long hkThreadNumber_2;

class hknpSimulationContext {
public:
    static int getCurrentThreadNumber();
};

// src: PC_PDB_2019 0x141774f30
int hknpSimulationContext::getCurrentThreadNumber()
{
    return (int)TlsGetValue(hkThreadNumber_2);
}
}   // namespace ns_hknpSimulationContext_getCurrentThreadNumber

// @f4 0x141774f50
namespace ns_hknpSimulationContext_init {
struct Entry
{
    uint64_t m0;
    uint32_t m8;
    uint32_t mc;
    uint64_t m10;
    uint64_t m18;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, void*, int, int);

struct CommandGrid
{
    Entry* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int newSize)
    {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < newSize)
        {
            int cap2 = cap * 2;
            uint64_t res;
            hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, this, newSize < cap2 ? cap2 : newSize, 0x20);
        }

        int oldSize = m_size;
        int diff = newSize - oldSize;
        Entry* p = m_data + oldSize;
        for (int i = 0; i < diff; ++i)
        {
            Entry* elem = p + i;
            if (elem != 0)
            {
                elem->mc = 0;
                elem->m10 = 0;
            }
        }
        m_size = newSize;
    }

    __forceinline void clearCells()
    {
        for (int i = 0; i < m_size; ++i)
        {
            Entry* e = &m_data[i];
            e->m0 = 0;
            e->mc = 0;
            e->m10 = 0;
        }
    }
};

struct SpaceSplitter
{
    uint8_t pad0[0x20];
    int m20;
};

struct World
{
    uint8_t pad0[0x170];
    SpaceSplitter* m_spaceSplitter;
    uint8_t pad178[0x90];
    uint8_t m_contactCachingEnabled;
};

struct StepInput
{
    uint8_t pad0[0x10];
    int m_numCpuThreads;
    int m_numSpuThreads;
};

struct ThreadContext
{
    uint8_t pad0[0x3e0];
};

struct SimulationContext
{
    void* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
    ThreadContext m_threadContexts[12];
    CommandGrid m_commandGrid;
    uint8_t pad2ea0[0x100];
    void* m_deferredCommandStreamAllocator;

    void hknpSimulationContext_init(World* world, const StepInput& stepInfo, void* tempAllocator);
};

void hknpSimulationThreadContext_init(ThreadContext*, World*, CommandGrid*, void*, int, bool, bool);

void SimulationContext::hknpSimulationContext_init(World* world, const StepInput& stepInfo, void* tempAllocator)
{
    int numSpu = stepInfo.m_numSpuThreads;
    int numCpu = stepInfo.m_numCpuThreads;
    m_numCpuThreads = numCpu;
    m_numSpuThreads = stepInfo.m_numSpuThreads;
    m_taskGraph = 0;

    int numCells = world->m_spaceSplitter->m20;
    int totalThreads = numSpu + numCpu;
    m_commandGrid.setSize(numCells);
    m_commandGrid.clearCells();

    for (int i = 0; i < totalThreads; ++i)
    {
        hknpSimulationThreadContext_init(&m_threadContexts[i], world, &m_commandGrid, tempAllocator, i, i < stepInfo.m_numCpuThreads, world->m_contactCachingEnabled != 0);
    }
    m_deferredCommandStreamAllocator = 0;
}
}   // namespace ns_hknpSimulationContext_init
