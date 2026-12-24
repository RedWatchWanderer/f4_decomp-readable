// Functions of nvapi/amd64/nvlink_gen in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>

// @f4 0x142938060
namespace ns_InitCriticalSection {
extern unsigned char criticalSectionInitialized;
extern unsigned char g_Lock;

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* section);

void InitCriticalSection()
{
    int guard = criticalSectionInitialized;
    if (guard == 0) {
        InitializeCriticalSection(&g_Lock);
        criticalSectionInitialized = static_cast<unsigned char>(guard | 1);
    }
}
}   // namespace ns_InitCriticalSection

// @f4 0x142938090
namespace ns_DeInitCriticalSection {
struct Tag {};

extern unsigned char criticalSectionInitialized[];
extern unsigned char g_Lock[];

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);

void DeInitCriticalSection(Tag)
{
    criticalSectionInitialized[0] = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    DeleteCriticalSection(g_Lock);
}
}   // namespace ns_DeInitCriticalSection
