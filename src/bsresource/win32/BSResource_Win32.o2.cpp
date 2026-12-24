// Functions of bsresource/win32/BSResource_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>

// @f4 0x141b87fa0
namespace ns_BSResource_GetModulePath {
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void* module, char* fileName, unsigned long size);

// Per-thread cache of the executable's directory.
extern __declspec(thread) char pexePath[0x104];

struct PathPart
{
    char buffer[0x108];
    const char* data;
    uint16_t length;
    uint16_t unk112;

    PathPart() : data(0), length(0), unk112(0) {}

    uint32_t GetLength() const
    {
        if (length == 0xffff)
            return static_cast<uint32_t>(strlen(data));
        return length;
    }
};

void FilePathUtilities_SplitPath(const char* path, PathPart& directory, PathPart& fileName);

void BSResource_GetModulePath(char* buffer, uint32_t size)
{
    if (pexePath[0] == 0)
    {
        PathPart directory;
        PathPart fileName;
        GetModuleFileNameA(0, pexePath, 0x104);
        FilePathUtilities_SplitPath(pexePath, directory, fileName);
        pexePath[static_cast<size_t>(directory.GetLength()) + 1] = 0;
    }
    strcpy_s(buffer, size, pexePath);
}
}   // namespace ns_BSResource_GetModulePath
