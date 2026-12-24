// Functions of bsresource/win32/BSResourceCacheDrive_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x141b8f5f0
namespace ns_BSResource_CacheDrive_FlushCache {
// Does nothing (an empty override or callback).
void BSResource_CacheDrive_FlushCache()
{
}
}   // namespace ns_BSResource_CacheDrive_FlushCache

// @f4 0x141b8f600
namespace ns_BSResource_CacheDrive_Task_InfoEqual {
namespace BSResource
{
struct Info
{
    uint8_t ModifyTime[8];
    uint8_t CreateTime[8];
    uint64_t uiFileSize;
};

namespace CacheDrive
{
class Task
{
public:
    static bool InfoEqual(const Info& arLhs, const Info& arRhs);
};
}
}

extern "C" __declspec(dllimport) int __stdcall FileTimeToLocalFileTime(const void* lpFileTime, void* lpLocalFileTime);
extern "C" __declspec(dllimport) int __stdcall FileTimeToSystemTime(const void* lpFileTime, void* lpSystemTime);

struct CacheDriveLocalSystemTime
{
    uint16_t wYear;
    uint16_t wMonth;
    uint16_t wDayOfWeek;
    uint16_t wDay;
    uint16_t wHour;
    uint16_t wMinute;
    uint16_t wSecond;
    uint16_t wMilliseconds;
};

// src: PC_PDB_2019 0x141b8f600
bool BSResource::CacheDrive::Task::InfoEqual(const BSResource::Info& arLhs, const BSResource::Info& arRhs)
{
    const BSResource::Info* rhs = &arRhs;
    uint8_t localTime[8];
    CacheDriveLocalSystemTime lhsTime;
    CacheDriveLocalSystemTime rhsTime;

    FileTimeToLocalFileTime(&arLhs.ModifyTime, localTime);
    FileTimeToSystemTime(localTime, &lhsTime);
    FileTimeToLocalFileTime(&rhs->ModifyTime, localTime);
    FileTimeToSystemTime(localTime, &rhsTime);

    if (lhsTime.wYear == rhsTime.wYear &&
        lhsTime.wMonth == rhsTime.wMonth &&
        lhsTime.wDay == rhsTime.wDay &&
        lhsTime.wHour == rhsTime.wHour &&
        lhsTime.wMinute == rhsTime.wMinute)
    {
        return true;
    }
    return false;
}
}   // namespace ns_BSResource_CacheDrive_Task_InfoEqual

// @f4 0x141b8f6a0
namespace ns_BSResource_CacheDrive_SetupDrive {
// Always false (a trivial override).
bool BSResource_CacheDrive_SetupDrive()
{
    return false;
}
}   // namespace ns_BSResource_CacheDrive_SetupDrive

// @f4 0x141b8f6b0
namespace ns_BSResource_CacheDrive_GetShouldValidate {
// Always false (a trivial override).
bool BSResource_CacheDrive_GetShouldValidate()
{
    return false;
}
}   // namespace ns_BSResource_CacheDrive_GetShouldValidate

// @f4 0x141b8f6c0
namespace ns_BSResource_CacheDrive_PostValidate {
// Does nothing (an empty override or callback).
void BSResource_CacheDrive_PostValidate()
{
}
}   // namespace ns_BSResource_CacheDrive_PostValidate
