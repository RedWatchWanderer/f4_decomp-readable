// Functions of gamebryo/corelibs/nisystem/win32/NiPath_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>
#include <windows.h>

// @f4 0x141b3e620
namespace ns_NiPath_IsRelative {
// src: reasoned classification of paths without a root or drive prefix.
bool IsRelativeFilePath(const char *path) {
  if (strlen(path) < 2)
    return true;
  char first = path[0];
  if (first == '\\' || first == '/')
    return false;
  int upper = toupper(first);
  if (path[1] == ':' && static_cast<uint8_t>(upper - 'A') <= 'Z' - 'A')
    return false;
  return true;
}
}   // namespace ns_NiPath_IsRelative

// @f4 0x141b3e680
namespace ns_NiPath_GetCurrentWorkingDirectory {
extern "C" __declspec(dllimport) char* __cdecl _getcwd(char* buffer, int size);

// src: CRT import (_getcwd); true when the working directory fits the buffer. Name unknown.
bool NiPath_GetCurrentWorkingDirectory(char* buffer, int size)
{
    return _getcwd(buffer, size) != 0;
}
}   // namespace ns_NiPath_GetCurrentWorkingDirectory

// @f4 0x141b3e6a0
namespace ns_NiPath_GetExecutableDirectory {
// Resolves the running executable's directory into the caller's buffer.
// src: reasoned name from the routine's behaviour (module file name, strip the last path component).
extern "C" __declspec(dllimport) void* GetModuleHandleA(const char*);
extern "C" __declspec(dllimport) unsigned long GetModuleFileNameA(void*, char*, unsigned long);

void NiPath_Standardize(char* path);

bool GetExecutableDirectory(char* path, size_t capacity)
{
    void* module = GetModuleHandleA(NULL);
    size_t length = GetModuleFileNameA(module, path, (unsigned long)capacity);
    if (length == 0 || length == capacity)
        return false;

    char* separator = strrchr(path, '\\');
    if (separator == NULL)
        separator = strrchr(path, '/');
    if (separator == NULL)
        return false;

    separator[1] = '\0';
    NiPath_Standardize(path);
    return true;
}
}   // namespace ns_NiPath_GetExecutableDirectory

// @f4 0x141b3e730
namespace ns_NiPath_StripAbsoluteBase_NiPath_Win32 {
class NiPath {
protected:
    static const char* StripAbsoluteBase(const char* pcAbsolutePath);
};

// src: PC_PDB_2019 0x141b3e730
const char* NiPath::StripAbsoluteBase(const char* pcAbsolutePath) {
    if (_strnicmp(pcAbsolutePath, "\\\\", 2) == 0)
        return strchr(pcAbsolutePath + 2, '\\') + 1;
    if (_strnicmp(pcAbsolutePath, "\\", 1) == 0)
        return pcAbsolutePath + 1;

    const char drive = static_cast<char>(toupper(pcAbsolutePath[0]));
    if (pcAbsolutePath[1] == ':' && drive >= 'A' && drive <= 'Z') {
        // Q14: Advance past the drive prefix before checking the optional root separator.
        pcAbsolutePath += 2;
        if (*pcAbsolutePath == '\\')
            return pcAbsolutePath + 1;
        return pcAbsolutePath;
    }
    return pcAbsolutePath;
}
}   // namespace ns_NiPath_StripAbsoluteBase_NiPath_Win32
