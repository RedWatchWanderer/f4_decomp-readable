// Functions of shared/misc/BGSLocalizedString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x1401b46b0
namespace ns_LoadTextFromTESFile {
struct ScrapStringBuffer
{
    char* Buffer;
    uint64_t Offset;
};

struct ScrapAllocation
{
    char* pPtr;
    uint64_t Size;
};

struct TESFile
{
    uint8_t pad[0x2b8];
    uint32_t m_actualChunkSize;
};

extern "C" void MemoryManager_AutoScrapBuffer_ctor_void(char** buffer);
extern "C" void MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(ScrapAllocation* buffer, uint64_t count, uint64_t alignment);
extern "C" void MemoryManager_AutoScrapBuffer_dtor(ScrapAllocation* buffer);
extern "C" bool TESFile_GetChunkData_char(TESFile* file, char* data);
extern "C" const char string_2[];
extern "C" errno_t(__cdecl* imp_strcpy_s)(char*, size_t, const char*);

// src: PC_PDB_2019 0x1401b46b0
ScrapStringBuffer LoadTextFromTESFile(TESFile& arFile)
{
    ScrapStringBuffer result;
    unsigned int chunkSize = arFile.m_actualChunkSize;
    ScrapAllocation temp;

    MemoryManager_AutoScrapBuffer_ctor_void(&result.Buffer);
    size_t zero = 0;
    result.Offset = zero;

    if (chunkSize != 0)
    {
        MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(&temp, chunkSize, zero + 8);
        char* pPtr = temp.pPtr;
        temp.Size = zero;
        temp.pPtr = result.Buffer;
        result.Buffer = pPtr;
        result.Offset = zero;
        MemoryManager_AutoScrapBuffer_dtor(&temp);
        TESFile_GetChunkData_char(&arFile, result.Buffer);
    }
    else
    {
        MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(&temp, 1, zero + 8);
        temp.Size = zero;
        imp_strcpy_s(temp.pPtr, 1, string_2);
        char** bufferSlot = &result.Buffer;
        uint64_t* offsetSlot = &result.Offset;
        char* pPtr = temp.pPtr;
        temp.pPtr = *bufferSlot;
        *bufferSlot = pPtr;
        *offsetSlot = temp.Size;
        MemoryManager_AutoScrapBuffer_dtor(&temp);
    }
    return result;
}
}   // namespace ns_LoadTextFromTESFile
