// Functions of game/savegame/buffers/BGSUnloadedFormBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <cstdint>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x140d0a930
namespace ns_BGSUnloadedFormBuffer_Save {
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

class BGSSaveLoadFile {
public:
    uint64_t Write(const void* data, uint64_t size);
};

uint32_t LoadGameSizeFromBuffer(char* buf, uint32_t& outSize, SIZE_TYPE sizeType);
void SaveGameSizeToFile(BGSSaveLoadFile* file, uint32_t size, SIZE_TYPE sizeType);

struct FormBuffer {
    char* data;
};

struct ChangeFlags {
    uint32_t v;
};

void BGSUnloadedFormBuffer_Save(FormBuffer* self, BGSSaveLoadFile* file, uint32_t formID, ChangeFlags changeFlags) {
    char* buf = self->data;
    char* cur = buf + 2;
    ChangeFormHeader hdr;
    hdr.id.SetNumericID(formID);
    hdr.changeFlags = changeFlags.v;
    hdr.type = static_cast<uint8_t>(buf[0]);
    hdr.version = static_cast<uint8_t>(buf[1]);
    file->Write(&hdr, sizeof(hdr));
    SIZE_TYPE szType = static_cast<SIZE_TYPE>(hdr.type >> 6);
    uint32_t sz1 = 0;
    cur += LoadGameSizeFromBuffer(cur, sz1, szType);
    SaveGameSizeToFile(file, sz1, szType);
    uint32_t sz2 = 0;
    cur += LoadGameSizeFromBuffer(cur, sz2, szType);
    SaveGameSizeToFile(file, sz2, szType);
    if (sz1 != 0) {
        file->Write(cur, sz1);
    }
}
}   // namespace ns_BGSUnloadedFormBuffer_Save

// @f4 0x140d0aa30
namespace ns_BGSUnloadedFormBuffer_Load {
struct Object;

struct Object2 {
    uint8_t* data;
};

struct Object3 {
    Object2 Buffer;
};

struct Header {
    uint8_t unk00;
    uint8_t unk00_hi;
    uint8_t unk02;
    uint8_t unk03[4];
    uint8_t unk07[2];
};

uint64_t BGSSaveLoadFile_Read(Object* file, void* dest, uint64_t size);
uint32_t LoadGameSizeFromFile(Object* file, uint32_t& size, uint32_t sizeType);
void BGSSaveLoadBuffer_AllocateBuffer(Object2* buffer, uint32_t size);
void SaveGameSizeToBuffer(uint8_t* dest, uint32_t size, uint32_t sizeType);

// src: PC_PDB_2019 0x140d0aa30
void BGSUnloadedFormBuffer_Load(Object3* buffer, Object* file)
{
    Header header;
    header.unk00 = 0;
    header.unk00_hi = 0;
    header.unk02 = 0;
    *(uint32_t*)&header.unk03 = 0;
    *(uint16_t*)&header.unk07 = 0;

    BGSSaveLoadFile_Read(file, &header, 9);
    uint32_t sizeType = header.unk07[0] >> 6;

    uint32_t uidataSize = 0;
    uint32_t uiuncompressedSize = 0;
    uint32_t width = LoadGameSizeFromFile(file, uidataSize, sizeType);
    LoadGameSizeFromFile(file, uiuncompressedSize, sizeType);

    BGSSaveLoadBuffer_AllocateBuffer(&buffer->Buffer, uidataSize + 2 + width * 2);

    uint8_t* cursor = buffer->Buffer.data;
    cursor[1] = header.unk07[1];
    cursor[0] = header.unk07[0];
    cursor += 2;
    SaveGameSizeToBuffer(cursor, uidataSize, sizeType);
    cursor += width;
    SaveGameSizeToBuffer(cursor, uiuncompressedSize, sizeType);

    if (uidataSize)
        BGSSaveLoadFile_Read(file, cursor + width, uidataSize);
}
}   // namespace ns_BGSUnloadedFormBuffer_Load

// @f4 0x140d0ab10
namespace ns_BGSUnloadedFormBuffer_CopyData {
uint32_t LoadGameSizeFromBuffer_char_uint(const uint8_t* data, uint32_t* out, uint32_t width);
void BGSSaveLoadUtilities_DecompressBuffer(const uint8_t* src, uint32_t rawSize, void* dest, uint32_t size, bool flag);

uint32_t BGSUnloadedFormBuffer_CopyData(const uint8_t** cursor, void* dest, uint32_t maxSize)
{
    const uint8_t* p = *cursor;
    uint32_t width = *p >> 6;
    p += 2;
    uint32_t rawSize = 0;
    p += LoadGameSizeFromBuffer_char_uint(p, &rawSize, width);
    uint32_t packedSize = 0;
    p += LoadGameSizeFromBuffer_char_uint(p, &packedSize, width);
    uint32_t size = packedSize ? packedSize : rawSize;
    if (maxSize < size)
        size = maxSize;
    if (packedSize == 0)
    {
        memcpy(dest, p, size);
        return size;
    }
    BGSSaveLoadUtilities_DecompressBuffer(p, rawSize, dest, size, true);
    return size;
}
}   // namespace ns_BGSUnloadedFormBuffer_CopyData

// @f4 0x140d0afb0
namespace ns_BGSUnloadedFormBuffer_GetDataSize {
void LoadGameSizeFromBuffer_char_uint(char*, uint32_t*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSUnloadedFormBuffer_GetDataSize(char* self)
{
    uint32_t out1;
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 == 0) {
        return 0;
    }
    uint8_t value2 = *reinterpret_cast<uint8_t*>(value1);
    uint32_t value3 = value2 >> 6;
    out1 = 0x0;
    LoadGameSizeFromBuffer_char_uint((value1 + 0x2), &out1, value3);
    uint32_t value5 = out1;
    return value5;
}
}   // namespace ns_BGSUnloadedFormBuffer_GetDataSize

// @f4 0x140d0aff0
namespace ns_BGSUnloadedFormBuffer_GetUncompressedSize {
// The reader: the packed-data pointer at +0x00.  src: reasoned name
struct Reader {
    uint8_t* m_pData;   // +0x00
};

// Reads one typed value at the pointer, returning the number of bytes used and
// writing the value through pOut.  src: reasoned name
extern "C" int32_t LoadGameSizeFromBuffer_char_uint(const uint8_t* pData, int32_t* pOut, uint32_t uiType);

// Reads the pair of typed values and returns the second when set, else the
// first.  src: reasoned name
int32_t BGSUnloadedFormBuffer_GetUncompressedSize(Reader* pReader)
{
    uint8_t* pData = pReader->m_pData;
    if (pData == NULL)
        return 0;

    uint32_t uiType = *pData >> 6;
    uint8_t* pBase = pData + 2;

    int32_t iFirst = 0;
    uint32_t uiSize = (uint32_t)LoadGameSizeFromBuffer_char_uint(pBase, &iFirst, uiType);

    int32_t iSecond = 0;
    LoadGameSizeFromBuffer_char_uint(pBase + uiSize, &iSecond, uiType);

    return iSecond != 0 ? iSecond : iFirst;
}
}   // namespace ns_BGSUnloadedFormBuffer_GetUncompressedSize

// @f4 0x140d0b070
namespace ns_BGSUnloadedFormBuffer_GetOverhead {
uint64_t GetSizeTypeSize(uint32_t, uint64_t, uint64_t, uint64_t);

uint64_t BGSUnloadedFormBuffer_GetOverhead(uint64_t self, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1);
    const uint64_t value3 = GetSizeTypeSize((static_cast<uint32_t>(value2) >> 6), arg2, arg3, arg4);
    return (static_cast<uint64_t>((static_cast<uint32_t>(value3) + static_cast<uint32_t>(value3))) + 9);
}
}   // namespace ns_BGSUnloadedFormBuffer_GetOverhead

// @f4 0x140d0b0b0
namespace ns_BGSUnloadedFormBuffer_QBufferOffset {
int BGSUnloadedFormBuffer_QBufferOffset()
{
    return -1;
}
}   // namespace ns_BGSUnloadedFormBuffer_QBufferOffset

// @f4 0x140d0b0c0
namespace ns_BGSSaveFormBuffer_GetFormType {
struct Object;

struct Object
{
    uint8_t pad0[0x1f];
    unsigned char m8; // +0x8
};

void BGSSaveLoadFormInfo_GetFormType(void*);

void BGSSaveFormBuffer_GetFormType(Object* apArg1)
{
    BGSSaveLoadFormInfo_GetFormType(&apArg1->m8);
}
}   // namespace ns_BGSSaveFormBuffer_GetFormType

// @f4 0x140d0b0d0
namespace ns_BGSUnloadedFormBuffer_GetSizeType {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSUnloadedFormBuffer_GetSizeType(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    uint8_t value2 = *reinterpret_cast<uint8_t*>(value1);
    uint32_t value3 = value2 >> 6;
    return value3;
}
}   // namespace ns_BGSUnloadedFormBuffer_GetSizeType

// @f4 0x140d0b0e0
namespace ns_BGSLoadGameBuffer_QBufferPtr {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BGSLoadGameBuffer_QBufferPtr(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BGSLoadGameBuffer_QBufferPtr

// @f4 0x140d0b0f0
namespace ns_BGSSaveLoadScrapBuffer_QBufferPtr {
__int64 BGSSaveLoadScrapBuffer_QBufferPtr(const __int64* value)
{
    return *value;
}
}   // namespace ns_BGSSaveLoadScrapBuffer_QBufferPtr
