// Functions of gamebryo/corelibs/nisystem/NiPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <windows.h>
#include "types/NiPath.h"

// @f4 0x141b3de10  gamebryo/corelibs/nisystem/NiPath.cpp:20
extern "C" bool NiPath_IsRelative(void* self);
extern "C" char* NiPath_StripAbsoluteBase_NiPath_Win32(void* self);

extern "C" bool NiPath_IsUniqueAbsolute(void* pcPath)
{
    if (NiPath_IsRelative(pcPath)) {
        return false;
    }
    char* s = NiPath_StripAbsoluteBase_NiPath_Win32(pcPath);
    if (strstr(s, "..") != nullptr) {
        return false;
    }
    char acTestStandardize[0x110];
    strcpy_s(acTestStandardize, 0x104, s);
    return true;
}

// @f4 0x141b3de80  gamebryo/corelibs/nisystem/NiPath.cpp:42
void NiPath_RemoveDotDots(char *path);
char *NiPath_StripAbsoluteBase_NiPath_Win32(char *path);

// src: Windows path normalization and relative directory construction.
size_t NiPath_ConvertToRelative(char *pcRelativePath, size_t stRelBytes, const char *pcAbsolutePath,
                     const char *pcRelativeToHere) {
  size_t length = strlen(pcAbsolutePath);
  if (stRelBytes <= length)
    return 0;
  if (length >= 260)
    return 0;

  char acAbsolutePath[260];
  char acRelativeToHere[260];
  strcpy_s(acAbsolutePath, sizeof(acAbsolutePath), pcAbsolutePath);
  strcpy_s(acRelativeToHere, sizeof(acRelativeToHere), pcRelativeToHere);
  if (acRelativeToHere[strlen(acRelativeToHere) - 1] != '\\')
    strcat_s(acRelativeToHere, sizeof(acRelativeToHere), "\\");
  NiPath_RemoveDotDots(acAbsolutePath);
  NiPath_RemoveDotDots(acRelativeToHere);
  char *pcAbsoluteNoRoot = NiPath_StripAbsoluteBase_NiPath_Win32(acAbsolutePath);
  char *pcRelativeNoRoot = NiPath_StripAbsoluteBase_NiPath_Win32(acRelativeToHere);
  __int64 dtRoot1Size = pcAbsoluteNoRoot - acAbsolutePath;
  if (dtRoot1Size != size_t(pcRelativeNoRoot - acRelativeToHere))
    return 0;
  if (_strnicmp(acAbsolutePath, acRelativeToHere, dtRoot1Size))
    return 0;

  strcpy_s(pcRelativePath, stRelBytes, ".\\");
  char acSubString[260];
  strcpy_s(acSubString, sizeof(acSubString), pcRelativeNoRoot);
  length = strlen(acSubString);
  if (length >= 1 && acSubString[length - 1] == '\\')
    acSubString[length - 1] = 0;

  char *pcEndOfNextSubDir;
  do {
    if (_strnicmp(pcAbsoluteNoRoot, acSubString, strlen(acSubString)) == 0)
      break;
    strcat_s(pcRelativePath, stRelBytes, "..\\");
    pcEndOfNextSubDir = strrchr(acSubString, '\\');
    if (pcEndOfNextSubDir)
      *pcEndOfNextSubDir = 0;
    else
      acSubString[0] = 0;
  } while (pcEndOfNextSubDir);
  size_t prefix = strlen(acSubString);
  if (pcAbsoluteNoRoot[prefix] == '\\')
    ++prefix;
  strcat_s(pcRelativePath, stRelBytes, pcAbsoluteNoRoot + prefix);
  return strlen(pcRelativePath);
}

// @f4 0x141b3e0e0  gamebryo/corelibs/nisystem/NiPath.cpp:154
void NiPath_RemoveDotDots(char *path);

// src: reasoned name - builds a normalized path from a directory and a name.
size_t NiPath_ConvertToAbsolute(char *pcPath, size_t stPathBytes, const char *pcRelativeToHere)
{
    size_t pathLen = strlen(pcRelativeToHere);
    bool addSep = pcRelativeToHere[pathLen - 1] != '\\';
    size_t nameLen = strlen(pcPath);
    size_t total = pathLen + nameLen + (addSep ? 1 : 0) + 1;

    char acAbsPath[0x20a];
    size_t uiAbsBytes;
    if (total > 0x20a) {
        acAbsPath[0] = 0;
        uiAbsBytes = 0;
    } else {
        strcpy_s(acAbsPath, 0x20a, pcRelativeToHere);
        if (addSep)
            strcat_s(acAbsPath, 0x20a, "\\");
        strcat_s(acAbsPath, 0x20a, pcPath);
        NiPath_RemoveDotDots(acAbsPath);
        uiAbsBytes = strlen(acAbsPath);
    }

    if (uiAbsBytes < stPathBytes) {
        strcpy_s(pcPath, stPathBytes, acAbsPath);
        return uiAbsBytes;
    }
    pcPath[0] = 0;
    return 0;
}

// @f4 0x141b3e1f0  gamebryo/corelibs/nisystem/NiPath.cpp:175
// Fills the buffer with the caller's request.  src: reasoned name
extern "C" bool NiPath_GetCurrentWorkingDirectory(char* aBuffer, unsigned int aSize);

// Feeds the buffer back through the parser.  src: reasoned name
extern "C" int NiPath_ConvertToAbsolute(void* aArg1, void* aArg2, const char* aBuffer);

// Parses the request through a stack buffer.  src: reasoned name
int NiPath_ConvertToAbsolute_2(void* pcPath, void* stPathBytes)
{
    char acCWD[0x104];
    if (!NiPath_GetCurrentWorkingDirectory(acCWD, 0x104))
        return 0;
    return NiPath_ConvertToAbsolute(pcPath, stPathBytes, acCWD);
}

// @f4 0x141b3e250  gamebryo/corelibs/nisystem/NiPath.cpp:184
// src: PC_PDB_2019 0x141b3e250
//
// NiPath::ConvertToAbsolute joins a relative path onto the directory it is relative to, folds
// away its dot-dot components and reports the length of the resulting absolute path, or zero
// when the caller's buffer cannot hold it.


unsigned __int64 NiPath::ConvertToAbsolute(char* pcAbsolutePath, unsigned __int64 stAbsBytes,
                                           char const* pcRelativePath, char const* pcRelativeToHere)
{
    unsigned __int64 stLenRelativeToHere = strlen(pcRelativeToHere);
    bool bInsertDelimiter = pcRelativeToHere[stLenRelativeToHere - 1] != '\\';
    unsigned __int64 uiRelativeLength = strlen(pcRelativePath);

    unsigned __int64 stRequiredSize = stLenRelativeToHere + uiRelativeLength + (bInsertDelimiter ? 1 : 0) + 1;
    if (stAbsBytes < stRequiredSize)
    {
        if (stAbsBytes)
            pcAbsolutePath[0] = 0;
        return 0;
    }

    strcpy_s(pcAbsolutePath, stAbsBytes, pcRelativeToHere);
    if (bInsertDelimiter)
        strcat_s(pcAbsolutePath, stAbsBytes, "\\");
    strcat_s(pcAbsolutePath, stAbsBytes, pcRelativePath);

    RemoveDotDots(pcAbsolutePath);

    return strlen(pcAbsolutePath);
}

// @f4 0x141b3e340  gamebryo/corelibs/nisystem/NiPath.cpp:229

// src: PC_PDB_2019 0x141b3e340
void NiPath::RemoveSlashDotSlash(char* pcPath)
{
    char acSlashDotSlash[4] = "\\.\\";
    char* pcNext = strstr(pcPath, acSlashDotSlash);
    while (pcNext)
    {
        strcpy_s(pcNext, strlen(pcNext), pcNext + 2);
        pcNext = strstr(pcPath, acSlashDotSlash);
    }
}

// @f4 0x141b3e3b0  gamebryo/corelibs/nisystem/NiPath.cpp:245
namespace ns_NiPath_RemoveDotDots {
extern "C" bool NiPath_IsRelative(char* path);   // NiPath::IsRelative
extern "C" char* NiPath_StripAbsoluteBase_NiPath_Win32(char* path);  // NiPath::StripAbsoluteBase

namespace NiPath {

// NiPath::RemoveDotDots  // src: PDB 1.10.155
void RemoveDotDots(char* pcPath)
{
    // Remove any "\.\" that remain in the path.
    const char acSlashDotSlash[] = "\\.\\";
    char* pcNext = strstr(pcPath, acSlashDotSlash);
    while (pcNext)
    {
        size_t uiLen = strlen(pcNext);
        const char* pcAfterDotSlash = pcNext + 2;
        strcpy_s(pcNext, uiLen, pcAfterDotSlash);
        pcNext = strstr(pcPath, acSlashDotSlash);
    }

    char* pcPtr;
    if (NiPath_IsRelative(pcPath))
    {
        pcPtr = pcPath;
        while (pcPtr && (*pcPtr == '.' || *pcPtr == '\\'))
        {
            pcPtr++;
        }
    }
    else
    {
        pcPtr = NiPath_StripAbsoluteBase_NiPath_Win32(pcPath);
    }

    if (!pcPtr)
        return;

    size_t stLen = strlen(pcPtr);
    char* pcEndPlusOne = pcPtr + (stLen + 1);
    const char acSlashDotDot[] = "\\..";

    char* pcNextDir = strstr(pcPtr, acSlashDotDot);
    while (pcNextDir)
    {
        *pcNextDir = 0;
        char* pcLastDir = strrchr(pcPtr, '\\');
        if (pcLastDir)
        {
            pcNextDir += 3;
        }
        else
        {
            if (pcNextDir + 3)
            {
                pcNextDir += 4;
            }
            else
            {
                pcNextDir += 3;
            }
            pcLastDir = pcPtr;
        }
        for (int i = 0; i < pcEndPlusOne - pcNextDir; i++)
        {
            pcLastDir[i] = pcNextDir[i];
        }
        pcNextDir = strstr(pcPtr, acSlashDotDot);
    }
}

} // namespace NiPath
}   // namespace ns_NiPath_RemoveDotDots

// @f4 0x141b3e530  gamebryo/corelibs/nisystem/NiPath.cpp:332
// Always false (a trivial override).
bool NiPath_Standardize()
{
    return false;
}

// @f4 0x141b3e540  gamebryo/corelibs/nisystem/NiPath.cpp:356
// Replaces every character that is not allowed in a file name with replacement.
void NiPath_ReplaceInvalidFilenameCharacters(char* name, char replacement) {
    size_t uiLen = strlen(name);
    char* p = name;
    for (size_t i = 0; i < uiLen; ++i, ++p) {
        switch (*p) {
        case '"':
        case '*':
        case '/':
        case ':':
        case '<':
        case '>':
        case '?':
        case '\\':
        case '|':
            *p = replacement;
            break;
        }
    }
}

// @f4 0x141b3e610  gamebryo/corelibs/nisystem/NiPath.h:75
void NiPath_StripAbsoluteBase_NiPath_Win32();

void NiPath_StripAbsoluteBase(void)
{
    NiPath_StripAbsoluteBase_NiPath_Win32();
    return;
}
