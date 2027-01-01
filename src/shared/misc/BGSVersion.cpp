// Functions of shared/misc/BGSVersion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include <emmintrin.h>

// @f4 0x1401bd4a0  shared/misc/BGSVersion.cpp:38
// src: PDB 1.10.155 name BGSVersion::GetCompName.
// src: the BuildMachine string literal returned by this getter.
const char* BGSVersion_GetCompName()
{
    return "\"RKVBGSBUILD08\"";
}

// @f4 0x1401bd4b0  shared/misc/BGSVersion.cpp:43
// src: PDB 1.10.155 name BGSVersion::GetConfigName.
// src: the BuildConfiguration string literal returned by this getter.
const char* BGSVersion_GetConfigName()
{
    return "\"Release Final\"";
}

// @f4 0x1401bd4c0  shared/misc/BGSVersion.cpp:47
// src: PDB 1.10.155 name BGSVersion::GetVersionNumber.
// src: the BuildVersion string literal returned by this getter.
const char* BGSVersion_GetVersionNumber()
{
    return "1.10.163.0";
}

// @f4 0x1401bd4d0  shared/misc/BGSVersion.cpp:52
const char* BGSVersion_GetTargetFileName()
{
    return "Target File Unknown";
}
