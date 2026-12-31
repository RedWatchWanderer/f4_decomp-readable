#define BSSIMPLELIST_SPECIAL_MEMBERS
#include "f4_common.h"
#include <windows.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"

// src: PC_PDB_2019 0x141b67cc0 (function name, parameter names and the local)
// src: PDB 1.10.155 (class, struct, member, method and parameter names and layouts of the stand-in types)

// src: PDB 1.10.155 (the game's global new over its memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (class and its member)
class FileFinder
{
public:
    static unsigned int PlatformBuildFileList(const char* apSearchName, const char* apBaseFilename, BSSimpleList<const char*>* apFileList);
};

// src: PC_PDB_2019 0x141b67cc0
unsigned int FileFinder::PlatformBuildFileList(const char* apSearchName, const char* apBaseFilename, BSSimpleList<const char*>* apFileList)
{
    unsigned int uinumfound = 0;
    WIN32_FIND_DATAA fileData;
    HANDLE hfile = FindFirstFileA(apSearchName, &fileData);
    if (hfile != INVALID_HANDLE_VALUE)
    {
        size_t uiPathSize = strlen(apBaseFilename);
        const char* pslash = strrchr(apBaseFilename, '\\');
        if (pslash)
            uiPathSize -= strlen(pslash + 1);

        do
        {
            size_t uisize = uiPathSize + 1 + strlen(fileData.cFileName);
            char* pfound = static_cast<char*>(MemoryManager::Instance().Allocate(uisize, 0, false));
            memcpy(pfound, apBaseFilename, uiPathSize);
            pfound[uiPathSize] = '\0';
            char* pslash2 = strrchr(pfound, '\\');
            if (pslash2)
            {
                ++pslash2;
                strcpy_s(pslash2, uisize + (pfound - pslash2), fileData.cFileName);
                apFileList->AddHead(pfound, 0, 0);
                ++uinumfound;
            }
        } while (FindNextFileA(hfile, &fileData));
        FindClose(hfile);
    }
    return uinumfound;
}
