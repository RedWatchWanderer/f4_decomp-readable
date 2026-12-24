// Functions of gamebryo/corelibs/nisystem/NiPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x141b3de10
namespace ns_NiPath_IsUniqueAbsolute {
extern "C" bool NiPath_IsRelative(void* self);
extern "C" char* NiPath_StripAbsoluteBase_NiPath_Win32(void* self);
extern "C" char string_699;

extern "C" bool NiPath_IsUniqueAbsolute(void* self)
{
    if (NiPath_IsRelative(self)) {
        return false;
    }
    char* s = NiPath_StripAbsoluteBase_NiPath_Win32(self);
    if (strstr(s, &string_699) != nullptr) {
        return false;
    }
    char buffer[0x110];
    strcpy_s(buffer, 0x104, s);
    return true;
}
}   // namespace ns_NiPath_IsUniqueAbsolute

// @f4 0x141b3de80
namespace ns_NiPath_ConvertToRelative {
void NiPath_RemoveDotDots(char *path);
char *NiPath_StripAbsoluteBase_NiPath_Win32(char *path);

// src: Windows path normalization and relative directory construction.
size_t NiPath_ConvertToRelative(char *relative, size_t capacity, const char *path,
                     const char *baseDirectory) {
  size_t length = strlen(path);
  if (capacity <= length)
    return 0;
  if (length >= 260)
    return 0;

  char target[260];
  char base[260];
  strcpy_s(target, sizeof(target), path);
  strcpy_s(base, sizeof(base), baseDirectory);
  if (base[strlen(base) - 1] != '\\')
    strcat_s(base, sizeof(base), "\\");
  NiPath_RemoveDotDots(target);
  NiPath_RemoveDotDots(base);
  char *targetTail = NiPath_StripAbsoluteBase_NiPath_Win32(target);
  char *baseTail = NiPath_StripAbsoluteBase_NiPath_Win32(base);
  size_t rootLength = targetTail - target;
  if (rootLength != size_t(baseTail - base))
    return 0;
  if (_strnicmp(target, base, rootLength))
    return 0;

  strcpy_s(relative, capacity, ".\\");
  char common[260];
  strcpy_s(common, sizeof(common), baseTail);
  length = strlen(common);
  if (length >= 1 && common[length - 1] == '\\')
    common[length - 1] = 0;

  char *separator;
  do {
    if (_strnicmp(targetTail, common, strlen(common)) == 0)
      break;
    strcat_s(relative, capacity, "..\\");
    separator = strrchr(common, '\\');
    if (separator)
      *separator = 0;
    else
      common[0] = 0;
  } while (separator);
  size_t prefix = strlen(common);
  if (targetTail[prefix] == '\\')
    ++prefix;
  strcat_s(relative, capacity, targetTail + prefix);
  return strlen(relative);
}
}   // namespace ns_NiPath_ConvertToRelative
