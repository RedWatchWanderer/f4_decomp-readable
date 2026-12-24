// Functions of shared/misc/BGSVersion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include <emmintrin.h>

// @f4 0x1401bd4a0
namespace ns_BGSVersion_GetCompName {
// src: the BuildMachine string literal returned by this getter.
const char* GetBuildMachine()
{
    return "\"RKVBGSBUILD08\"";
}
}   // namespace ns_BGSVersion_GetCompName

// @f4 0x1401bd4b0
namespace ns_BGSVersion_GetConfigName {
// src: the BuildConfiguration string literal returned by this getter.
const char* GetBuildConfiguration()
{
    return "\"Release Final\"";
}
}   // namespace ns_BGSVersion_GetConfigName

// @f4 0x1401bd4c0
namespace ns_BGSVersion_GetVersionNumber {
// src: the BuildVersion string literal returned by this getter.
const char* GetBuildVersion()
{
    return "1.10.163.0";
}
}   // namespace ns_BGSVersion_GetVersionNumber

// @f4 0x1401bd4d0
namespace ns_BGSVersion_GetTargetFileName {
const char* BGSVersion_GetTargetFileName()
{
    return "Target File Unknown";
}
}   // namespace ns_BGSVersion_GetTargetFileName
