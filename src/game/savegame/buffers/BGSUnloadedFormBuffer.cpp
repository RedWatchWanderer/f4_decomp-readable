// Functions of game/savegame/buffers/BGSUnloadedFormBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <cstdint>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "havok_base.h"
#include <intrin.h>
#include "types/BGSSaveLoadFile.h"
#include "layout/BGSSaveLoadScrapBuffer.h"

// @f4 0x140d0a930  game/savegame/buffers/BGSUnloadedFormBuffer.cpp:23
enum SIZE_TYPE {
    SIZE_TYPE_0 = 0
};

class BGSNumericIDIndex {
public:
    uint8_t data[3];
    BGSNumericIDIndex() {
        data[0] = 0;
        data[1] = 0;
        data[2] = 0;
    }
    void SetNumericID(uint32_t id);
};

#pragma pack(push, 1)
struct ChangeFormHeader {
    BGSNumericIDIndex id;
    uint32_t changeFlags;
    uint8_t type;
    uint8_t version;
    ChangeFormHeader() : changeFlags(0), type(0), version(0) {}
};
#pragma pack(pop)


uint32_t LoadGameSizeFromBuffer(char* buf, uint32_t& outSize, SIZE_TYPE sizeType);
void SaveGameSizeToFile(BGSSaveLoadFile* file, uint32_t size, SIZE_TYPE sizeType);

struct FormBuffer {
    char* Buffer;
};

struct ChangeFlags {
    uint32_t iFlags;
};

void BGSUnloadedFormBuffer_Save(FormBuffer* self, BGSSaveLoadFile* apFile, uint32_t aiFormID, ChangeFlags aiChangeFlags) {
    char* pbuffer = self->Buffer;
    char* ptempBuffer = pbuffer + 2;
    ChangeFormHeader hdr;
    hdr.id.SetNumericID(aiFormID);
    hdr.changeFlags = aiChangeFlags.iFlags;
    hdr.type = static_cast<uint8_t>(pbuffer[0]);
    hdr.version = static_cast<uint8_t>(pbuffer[1]);
    apFile->Write(&hdr, sizeof(hdr));
    SIZE_TYPE esizeType = static_cast<SIZE_TYPE>(hdr.type >> 6);
    uint32_t uidataSize = 0;
    ptempBuffer += LoadGameSizeFromBuffer(ptempBuffer, uidataSize, esizeType);
    SaveGameSizeToFile(apFile, uidataSize, esizeType);
    uint32_t uiuncompressedSize = 0;
    ptempBuffer += LoadGameSizeFromBuffer(ptempBuffer, uiuncompressedSize, esizeType);
    SaveGameSizeToFile(apFile, uiuncompressedSize, esizeType);
    if (uidataSize != 0) {
        apFile->Write(ptempBuffer, uidataSize);
    }
}

// @f4 0x140d0aa30  game/savegame/buffers/BGSUnloadedFormBuffer.cpp:52
namespace ns_BGSUnloadedFormBuffer_Load {
struct Object;

struct BGSSaveLoadBuffer {
    uint8_t* pBuffer;
};

struct BGSUnloadedFormBuffer {
    BGSSaveLoadBuffer Buffer;
    void Load(Object* file);
};

struct Header {
    uint8_t FormIDIndex_cData1;
    uint8_t FormIDIndex_cData2;
    uint8_t FormIDIndex_cData3;
    uint8_t unk03[4];
    uint8_t unk07[2];
};

uint64_t BGSSaveLoadFile_Read(Object* file, void* dest, uint64_t size);
uint32_t LoadGameSizeFromFile(Object* file, uint32_t& size, uint32_t sizeType);
void BGSSaveLoadBuffer_AllocateBuffer(BGSSaveLoadBuffer* buffer, uint32_t size);
void SaveGameSizeToBuffer(uint8_t* dest, uint32_t size, uint32_t sizeType);

// src: PC_PDB_2019 0x140d0aa30
void BGSUnloadedFormBuffer::Load(Object* apFile)
{
    Header header;
    header.FormIDIndex_cData1 = 0;
    header.FormIDIndex_cData2 = 0;
    header.FormIDIndex_cData3 = 0;
    *(uint32_t*)&header.unk03 = 0;
    *(uint16_t*)&header.unk07 = 0;

    BGSSaveLoadFile_Read(apFile, &header, 9);
    uint32_t esizeType = header.unk07[0] >> 6;

    uint32_t uidataSize = 0;
    uint32_t uiuncompressedSize = 0;
    uint32_t uisizeTypeSize = LoadGameSizeFromFile(apFile, uidataSize, esizeType);
    LoadGameSizeFromFile(apFile, uiuncompressedSize, esizeType);

    BGSSaveLoadBuffer_AllocateBuffer(&Buffer, uidataSize + 2 + uisizeTypeSize * 2);

    uint8_t* cursor = Buffer.pBuffer;
    cursor[1] = header.unk07[1];
    cursor[0] = header.unk07[0];
    cursor += 2;
    SaveGameSizeToBuffer(cursor, uidataSize, esizeType);
    cursor += uisizeTypeSize;
    SaveGameSizeToBuffer(cursor, uiuncompressedSize, esizeType);

    if (uidataSize)
        BGSSaveLoadFile_Read(apFile, cursor + uisizeTypeSize, uidataSize);
}
}   // namespace ns_BGSUnloadedFormBuffer_Load

// @f4 0x140d0ab10  game/savegame/buffers/BGSUnloadedFormBuffer.cpp:112
uint32_t LoadGameSizeFromBuffer_char_uint(const uint8_t* data, uint32_t* out, uint32_t width);
void BGSSaveLoadUtilities_DecompressBuffer(const uint8_t* src, uint32_t rawSize, void* dest, uint32_t size, bool flag);

uint32_t BGSUnloadedFormBuffer_CopyData(const uint8_t** cursor, void* apBuffer, uint32_t auiSize)
{
    const uint8_t* p = *cursor;
    uint32_t esizeType = *p >> 6;
    p += 2;
    uint32_t uidataSize = 0;
    p += LoadGameSizeFromBuffer_char_uint(p, &uidataSize, esizeType);
    uint32_t uiuncompressedSize = 0;
    p += LoadGameSizeFromBuffer_char_uint(p, &uiuncompressedSize, esizeType);
    uint32_t uicopySize = uiuncompressedSize ? uiuncompressedSize : uidataSize;
    if (auiSize < uicopySize)
        uicopySize = auiSize;
    if (uiuncompressedSize == 0)
    {
        memcpy(apBuffer, p, uicopySize);
        return uicopySize;
    }
    BGSSaveLoadUtilities_DecompressBuffer(p, uidataSize, apBuffer, uicopySize, true);
    return uicopySize;
}

// @f4 0x140d0afb0  game/savegame/buffers/BGSUnloadedFormBuffer.cpp:137
void LoadGameSizeFromBuffer_char_uint(char*, uint32_t*, uint32_t);

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
uint32_t BGSUnloadedFormBuffer_GetDataSize(char* self)
{
    char* buffer = *reinterpret_cast<char**>(self);
    if (buffer == 0) {
        return 0;
    }
    uint8_t value2 = *buffer;
    uint32_t esizeType = value2 >> 6;
    uint32_t uidataSize = 0x0;
    LoadGameSizeFromBuffer_char_uint((buffer + 0x2), &uidataSize, esizeType);
    uint32_t value5 = uidataSize;
    return value5;
}

// @f4 0x140d0aff0  game/savegame/buffers/BGSUnloadedFormBuffer.cpp:151
// The reader: the packed-data pointer at +0x00.  src: PDB 1.10.155 (name)
struct BGSUnloadedFormBuffer {
    uint8_t* Buffer;   // +0x00
    int32_t GetUncompressedSize();
};

// Reads one typed value at the pointer, returning the number of bytes used and
// writing the value through pOut.  src: reasoned name
extern "C" int32_t LoadGameSizeFromBuffer_char_uint(const uint8_t* pData, int32_t* pOut, uint32_t uiType);

// Reads the pair of typed values and returns the second when set, else the
// first.  src: PDB 1.10.155 (name)
int32_t BGSUnloadedFormBuffer::GetUncompressedSize()
{
    uint8_t* pData = Buffer;
    if (pData == NULL)
        return 0;

    uint32_t esizeType = *pData >> 6;
    uint8_t* pBase = pData + 2;

    int32_t uidataSize = 0;
    uint32_t uiSize = (uint32_t)LoadGameSizeFromBuffer_char_uint(pBase, &uidataSize, esizeType);

    int32_t uiuncompressedSize = 0;
    LoadGameSizeFromBuffer_char_uint(pBase + uiSize, &uiuncompressedSize, esizeType);

    return uiuncompressedSize != 0 ? uiuncompressedSize : uidataSize;
}

// @f4 0x140d0b070  game/savegame/buffers/BGSUnloadedFormBuffer.cpp:168
uint64_t GetSizeTypeSize(uint32_t, uint64_t, uint64_t, uint64_t);

uint64_t BGSUnloadedFormBuffer_GetOverhead(uint64_t self, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(*reinterpret_cast<const uint64_t*>(self));
    const uint64_t sizeTypeSize = GetSizeTypeSize((static_cast<uint32_t>(value2) >> 6), arg2, arg3, arg4);
    return (static_cast<uint64_t>((static_cast<uint32_t>(sizeTypeSize) + static_cast<uint32_t>(sizeTypeSize))) + 9);
}

// @f4 0x140d0b0b0  game/savegame/buffers/BGSUnloadedFormBuffer.cpp:312
int BGSUnloadedFormBuffer_QBufferOffset()
{
    return -1;
}

// @f4 0x140d0b0c0  game/savegame/buffers/BGSSaveFormBuffer.h:43
struct BGSSaveFormBuffer;

struct BGSSaveFormBuffer
{
    uint8_t pad0[0x1f];
    unsigned char Header_FormInfo; // +0x8
    void GetFormType();
};

void BGSSaveLoadFormInfo_GetFormType(void*);

void BGSSaveFormBuffer::GetFormType()
{
    BGSSaveLoadFormInfo_GetFormType(&Header_FormInfo);
}

// @f4 0x140d0b0d0  game/savegame/buffers/BGSUnloadedFormBuffer.h:69
// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
uint32_t BGSUnloadedFormBuffer_GetSizeType(char* self)
{
    char* buffer = *reinterpret_cast<char**>(self);
    uint8_t value2 = *buffer;
    uint32_t value3 = value2 >> 6;
    return value3;
}

// @f4 0x140d0b0e0  game/savegame/buffers/BGSLoadGameBuffer.h:68
struct BGSLoadGameBuffer {
    uint64_t unk00;
    void* Buffer_pBuffer;
};

void* BGSLoadGameBuffer_QBufferPtr(BGSLoadGameBuffer* self) {
    return self->Buffer_pBuffer;
}

// @f4 0x140d0b0f0  game/savegame/buffers/BGSSaveLoadBuffer.h:83
__int64 BGSSaveLoadScrapBuffer_QBufferPtr(const layout::BGSSaveLoadScrapBuffer* value)
{
    return reinterpret_cast<__int64>(value->pBuffer);
}
