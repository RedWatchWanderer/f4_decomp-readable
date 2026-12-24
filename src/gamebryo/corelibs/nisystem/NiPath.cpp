// Functions of gamebryo/corelibs/nisystem/NiPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>
#include <windows.h>

// @f4 0x141b3e0e0
namespace ns_NiPath_ConvertToAbsolute_char_u_int64_char {
extern char string_5[];
void NiPath_RemoveDotDots(char *path);

// src: reasoned name - builds a normalized path from a directory and a name.
size_t NiPath_ConvertToAbsolute_char_u_int64_char(char *dst, size_t dstSize, const char *path)
{
    size_t pathLen = strlen(path);
    bool addSep = path[pathLen - 1] != '\\';
    size_t nameLen = strlen(dst);
    size_t total = pathLen + nameLen + (addSep ? 1 : 0) + 1;

    char buf[0x20a];
    size_t bufLen;
    if (total > 0x20a) {
        buf[0] = 0;
        bufLen = 0;
    } else {
        strcpy_s(buf, 0x20a, path);
        if (addSep)
            strcat_s(buf, 0x20a, string_5);
        strcat_s(buf, 0x20a, dst);
        NiPath_RemoveDotDots(buf);
        bufLen = strlen(buf);
    }

    if (bufLen < dstSize) {
        strcpy_s(dst, dstSize, buf);
        return bufLen;
    }
    dst[0] = 0;
    return 0;
}
}   // namespace ns_NiPath_ConvertToAbsolute_char_u_int64_char

// @f4 0x141b3e1f0
namespace ns_NiPath_ConvertToAbsolute_char_u_int64 {
// Fills the buffer with the caller's request.  src: reasoned name
extern "C" bool NiPath_GetCurrentWorkingDirectory(char* aBuffer, unsigned int aSize);

// Feeds the buffer back through the parser.  src: reasoned name
extern "C" int NiPath_ConvertToAbsolute_char_u_int64_char(void* aArg1, void* aArg2, const char* aBuffer);

// Parses the request through a stack buffer.  src: reasoned name
int NiPath_ConvertToAbsolute_char_u_int64(void* aArg1, void* aArg2)
{
    char buffer[0x104];
    if (!NiPath_GetCurrentWorkingDirectory(buffer, 0x104))
        return 0;
    return NiPath_ConvertToAbsolute_char_u_int64_char(aArg1, aArg2, buffer);
}
}   // namespace ns_NiPath_ConvertToAbsolute_char_u_int64

// @f4 0x141b3e250
namespace ns_NiPath_ConvertToAbsolute_char_u_int64_char_char {
// src: PC_PDB_2019 0x141b3e250
//
// NiPath::ConvertToAbsolute joins a relative path onto the directory it is relative to, folds
// away its dot-dot components and reports the length of the resulting absolute path, or zero
// when the caller's buffer cannot hold it.

class NiPath
{
public:
    static void RemoveDotDots(char* apcPath);
    static unsigned __int64 ConvertToAbsolute(char* pcAbsolutePath, unsigned __int64 stAbsBytes,
                                              char const* pcRelativePath, char const* pcRelativeToHere);
};

unsigned __int64 NiPath::ConvertToAbsolute(char* pcAbsolutePath, unsigned __int64 stAbsBytes,
                                           char const* pcRelativePath, char const* pcRelativeToHere)
{
    unsigned __int64 uiHereLength = strlen(pcRelativeToHere);
    bool bNeedSeparator = pcRelativeToHere[uiHereLength - 1] != '\\';
    unsigned __int64 uiRelativeLength = strlen(pcRelativePath);

    unsigned __int64 uiTotalLength = uiHereLength + uiRelativeLength + (bNeedSeparator ? 1 : 0) + 1;
    if (stAbsBytes < uiTotalLength)
    {
        if (stAbsBytes)
            pcAbsolutePath[0] = 0;
        return 0;
    }

    strcpy_s(pcAbsolutePath, stAbsBytes, pcRelativeToHere);
    if (bNeedSeparator)
        strcat_s(pcAbsolutePath, stAbsBytes, "\\");
    strcat_s(pcAbsolutePath, stAbsBytes, pcRelativePath);

    RemoveDotDots(pcAbsolutePath);

    return strlen(pcAbsolutePath);
}
}   // namespace ns_NiPath_ConvertToAbsolute_char_u_int64_char_char

// @f4 0x141b3e340
namespace ns_NiPath_RemoveSlashDotSlash {
class NiPath
{
public:
    static void RemoveSlashDotSlash(char* pcPath);
};

// src: PC_PDB_2019 0x141b3e340
void NiPath::RemoveSlashDotSlash(char* pcPath)
{
    char acSlashDotSlash[4] = "\\.\\";
    char* pcFound = strstr(pcPath, acSlashDotSlash);
    while (pcFound)
    {
        strcpy_s(pcFound, strlen(pcFound), pcFound + 2);
        pcFound = strstr(pcPath, acSlashDotSlash);
    }
}
}   // namespace ns_NiPath_RemoveSlashDotSlash

// @f4 0x141b3e3b0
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

// @f4 0x141b3e530
namespace ns_NiPath_Standardize {
// Always false (a trivial override).
bool NiPath_Standardize()
{
    return false;
}
}   // namespace ns_NiPath_Standardize

// @f4 0x141b3e540
namespace ns_NiPath_ReplaceInvalidFilenameCharacters {
// Replaces every character that is not allowed in a file name with replacement.
void NiPath_ReplaceInvalidFilenameCharacters(char* name, char replacement) {
    size_t length = strlen(name);
    char* p = name;
    for (size_t i = 0; i < length; ++i, ++p) {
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
}   // namespace ns_NiPath_ReplaceInvalidFilenameCharacters

// @f4 0x141b3e610
namespace ns_NiPath_StripAbsoluteBase_NiPath {
void NiPath_StripAbsoluteBase_NiPath_Win32();

void NiPath_StripAbsoluteBase_NiPath(void)
{
    NiPath_StripAbsoluteBase_NiPath_Win32();
    return;
}
}   // namespace ns_NiPath_StripAbsoluteBase_NiPath
