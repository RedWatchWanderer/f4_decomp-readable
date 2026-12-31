#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <ctype.h>
#include "types/ScrapHeap.h"

// src: PC_PDB_2019 (BSFixedString: the interned string handle; assignment from text bound in the map)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);

    void* pData;
};


extern const uint64_t uiSubFolderNamespaceLenC;   // the length of "scripts:" (a file static of the unit, no map name)

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x141358790
void ConvertObjPathToName(const char* asObjPath, BSFixedString& arsObjName)
{
    const unsigned int uiLength = (unsigned int)strlen(asObjPath);
    char* seditableBuffer = (char*)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiLength + 1, 8);
    char* slowerBuffer = (char*)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiLength + 1, 8);
    for (unsigned int i = 0; i < uiLength + 1; ++i)
    {
        char ccurChar = asObjPath[i];
        if (ccurChar == '\\' || ccurChar == '/')
            ccurChar = ':';
        seditableBuffer[i] = ccurChar;
        slowerBuffer[i] = (char)tolower(ccurChar);
    }

    // Q14: the first search comes before the two cursors are set (the game sets them after the strstr call)
    char* snextLocation = strstr(slowerBuffer, "scripts:");
    char* snextSearchStart = slowerBuffer;
    char* sobjNameStartLocation = slowerBuffer;
    while (snextLocation)
    {
        if (snextLocation == snextSearchStart || snextLocation[-1] == ':')
            sobjNameStartLocation = snextLocation + uiSubFolderNamespaceLenC;
        snextSearchStart = snextLocation + uiSubFolderNamespaceLenC;
        snextLocation = strstr(snextSearchStart, "scripts:");
    }

    sobjNameStartLocation += seditableBuffer - slowerBuffer;
    char* pExtension = strchr(sobjNameStartLocation, '.');
    if (pExtension)
        *pExtension = '\0';
    arsObjName = sobjNameStartLocation;

    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(slowerBuffer);
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(seditableBuffer);
}
}
}
