// Functions of gamebryo/corelibs/nisystem/win32/NiSystemDesc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x141b40120  gamebryo/corelibs/nisystem/win32/NiSystemDesc.cpp:24
namespace ns_NiSystemDesc_InitSystemDesc {
extern void* NiSystemDesc_ms_pkSystemDesc;

struct TimingInfo
{
    uint32_t processorCount;
    float frequency;
};

void NiSystemDesc_InitSystemDesc()
{
    TimingInfo* info = (TimingInfo*)MemoryManager::Instance().Allocate(8, 0, false);
    if (info)
    {
        SYSTEM_INFO sysInfo;
        GetSystemInfo(&sysInfo);
        info->processorCount = sysInfo.dwNumberOfProcessors;

        LARGE_INTEGER frequency;
        QueryPerformanceFrequency(&frequency);
        info->frequency = (float)frequency.QuadPart;

        NiSystemDesc_ms_pkSystemDesc = info;
    }
    else
    {
        NiSystemDesc_ms_pkSystemDesc = 0;
    }
}
}   // namespace ns_NiSystemDesc_InitSystemDesc

// @f4 0x141b401b0  gamebryo/corelibs/nisystem/win32/NiSystemDesc.cpp:30
class NiSystemDesc;
extern NiSystemDesc* NiSystemDesc_ms_pkSystemDesc;

void NiSystemDesc_ShutdownSystemDesc()
{
    void* value = NiSystemDesc_ms_pkSystemDesc;
    MemoryManager::Instance().Deallocate(value, false);
}

// @f4 0x141b40200  gamebryo/corelibs/nisystem/win32/NiSystemDesc.cpp:35
namespace ns_NiSystemDesc_ctor {
extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(void* info);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long* frequency);

// src: reasoned; the SYSTEM_INFO block (processor count at +0x20)
struct _SYSTEM_INFO {
    char unk00[0x20];
    unsigned int dwNumberOfProcessors;  // 20
    char rest[0xc];
};

struct NiSystemDesc {
    unsigned int m_uiNumLogicalProcessors;  // 00
    float m_fPCCyclesPerSecond;          // 04
};

// src: Windows import (GetSystemInfo, QueryPerformanceFrequency); records the processor count and timer frequency. Name unknown.
NiSystemDesc* NiSystemDesc_ctor(NiSystemDesc* platform)
{
    _SYSTEM_INFO kInfo;
    GetSystemInfo(&kInfo);
    platform->m_uiNumLogicalProcessors = kInfo.dwNumberOfProcessors;
    long long ticksPerSec;
    QueryPerformanceFrequency(&ticksPerSec);
    platform->m_fPCCyclesPerSecond = (float)ticksPerSec;
    return platform;
}
}   // namespace ns_NiSystemDesc_ctor
