// Functions of bspathfinding/BSPathingStreamSimpleBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "enums/BSCRC32.h"

// @f4 0x1424f9300
class BSPathingStreamRead;

bool BSPathingStreamRead_DoReadPathingRequest(const BSPathingStreamRead*)
{
    return false;
}

// @f4 0x1424f9310
class BSPathingStreamRead;

bool BSPathingStreamRead_DoReadPathingSolution(const BSPathingStreamRead*)
{
    return false;
}

// @f4 0x1424f9320
class BSPathingStreamRead;

bool BSPathingStreamRead_DoReadPlayIdleResult(const BSPathingStreamRead*)
{
    return false;
}

// @f4 0x1424f9330
class BSPathingStreamWrite;

bool BSPathingStreamWrite_DoWritePathingRequest(const BSPathingStreamWrite*)
{
    return false;
}

// @f4 0x1424f9340
class BSPathingStreamWrite;

bool BSPathingStreamWrite_DoWritePathingSolution(const BSPathingStreamWrite*)
{
    return false;
}

// @f4 0x1424f9350
class BSPathingStreamWrite;

bool BSPathingStreamWrite_DoWritePlayIdleResult(const BSPathingStreamWrite*)
{
    return false;
}

// @f4 0x1424f9360
extern int BSPathingStreamSimpleBufferRead_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BSPathingStreamSimpleBufferRead_GetType()
{
    if (BSPathingStreamSimpleBufferRead_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&BSPathingStreamSimpleBufferRead_GetClassType_icrc, "BSPathingStreamSimpleBufferRead", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return BSPathingStreamSimpleBufferRead_GetClassType_icrc;
}

// @f4 0x1424f93a0
namespace ns_BSPathingStreamSimpleBufferRead_DoRead_bool {
class BSPathingStreamSimpleBufferRead;

struct BSPathingStreamSimpleBufferRead {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 10 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a char
// (1 byte) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_bool(BSPathingStreamSimpleBufferRead* stream, char* arRetBool)
{
    bool available = stream->HasData(sizeof(char));
    if (available) {
        *arRetBool = *stream->cursor;
        stream->cursor += sizeof(char);
    }
    return available;
}
}   // namespace ns_BSPathingStreamSimpleBufferRead_DoRead_bool

// @f4 0x1424f93d0
namespace ns_BSPathingStreamSimpleBufferRead_DoRead_char {
class BSPathingStreamSimpleBufferRead;

struct BSPathingStreamSimpleBufferRead {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 9 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a unsigned char
// (1 byte) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_char(BSPathingStreamSimpleBufferRead* stream, unsigned char* arRetChar)
{
    bool available = stream->HasData(sizeof(unsigned char));
    if (available) {
        *arRetChar = *stream->cursor;
        stream->cursor += sizeof(unsigned char);
    }
    return available;
}
}   // namespace ns_BSPathingStreamSimpleBufferRead_DoRead_char

// @f4 0x1424f9400
namespace ns_BSPathingStreamSimpleBufferRead_DoRead_uchar {
class BSPathingStreamSimpleBufferRead;

struct BSPathingStreamSimpleBufferRead {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 8 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a bool
// (1 byte) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_uchar(BSPathingStreamSimpleBufferRead* stream, bool* arRetByte)
{
    bool available = stream->HasData(sizeof(bool));
    if (available) {
        *arRetByte = *reinterpret_cast<bool*>(stream->cursor);
        stream->cursor += sizeof(bool);
    }
    return available;
}
}   // namespace ns_BSPathingStreamSimpleBufferRead_DoRead_uchar

// @f4 0x1424f9430
namespace ns_BSPathingStreamSimpleBufferRead_DoRead_short {
class BSPathingStreamSimpleBufferRead;

struct BSPathingStreamSimpleBufferRead {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 7 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a uint16_t
// (2 bytes) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_short(BSPathingStreamSimpleBufferRead* stream, uint16_t* arRetShort)
{
    bool available = stream->HasData(sizeof(uint16_t));
    if (available) {
        *arRetShort = *reinterpret_cast<uint16_t*>(stream->cursor);
        stream->cursor += sizeof(uint16_t);
    }
    return available;
}
}   // namespace ns_BSPathingStreamSimpleBufferRead_DoRead_short

// @f4 0x1424f9470
namespace ns_BSPathingStreamSimpleBufferRead_DoRead_ushort {
class BSPathingStreamSimpleBufferRead;

struct BSPathingStreamSimpleBufferRead {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 6 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a int16_t
// (2 bytes) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_ushort(BSPathingStreamSimpleBufferRead* stream, int16_t* arRetShort)
{
    bool available = stream->HasData(sizeof(int16_t));
    if (available) {
        *arRetShort = *reinterpret_cast<int16_t*>(stream->cursor);
        stream->cursor += sizeof(int16_t);
    }
    return available;
}
}   // namespace ns_BSPathingStreamSimpleBufferRead_DoRead_ushort

// @f4 0x1424f94b0
namespace ns_BSPathingStreamSimpleBufferRead_DoRead_int {
class BSPathingStreamSimpleBufferRead;

struct BSPathingStreamSimpleBufferRead {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 5 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a uint32_t
// (4 bytes) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_int(BSPathingStreamSimpleBufferRead* stream, uint32_t* arRetInt)
{
    bool available = stream->HasData(sizeof(uint32_t));
    if (available) {
        *arRetInt = *reinterpret_cast<uint32_t*>(stream->cursor);
        stream->cursor += sizeof(uint32_t);
    }
    return available;
}
}   // namespace ns_BSPathingStreamSimpleBufferRead_DoRead_int

// @f4 0x1424f94e0
namespace ns_BSPathingStreamSimpleBufferRead_DoRead_uint {
class BSPathingStreamSimpleBufferRead;

struct BSPathingStreamSimpleBufferRead {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 4 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a int32_t
// (4 bytes) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_uint(BSPathingStreamSimpleBufferRead* stream, int32_t* arRetInt)
{
    bool available = stream->HasData(sizeof(int32_t));
    if (available) {
        *arRetInt = *reinterpret_cast<int32_t*>(stream->cursor);
        stream->cursor += sizeof(int32_t);
    }
    return available;
}
}   // namespace ns_BSPathingStreamSimpleBufferRead_DoRead_uint

// @f4 0x1424f9510
namespace ns_BSPathingStreamSimpleBufferRead_DoRead_int64 {
class BSPathingStreamSimpleBufferRead;

struct BSPathingStreamSimpleBufferRead {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 3 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a uint64_t
// (8 bytes) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_int64(BSPathingStreamSimpleBufferRead* stream, uint64_t* arRetInt)
{
    bool available = stream->HasData(sizeof(uint64_t));
    if (available) {
        *arRetInt = *reinterpret_cast<uint64_t*>(stream->cursor);
        stream->cursor += sizeof(uint64_t);
    }
    return available;
}
}   // namespace ns_BSPathingStreamSimpleBufferRead_DoRead_int64

// @f4 0x1424f9540
namespace ns_BSPathingStreamSimpleBufferRead_DoRead_uint64 {
class BSPathingStreamSimpleBufferRead;

struct BSPathingStreamSimpleBufferRead {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 2 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a int64_t
// (8 bytes) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_uint64(BSPathingStreamSimpleBufferRead* stream, int64_t* arRetUInt)
{
    bool available = stream->HasData(sizeof(int64_t));
    if (available) {
        *arRetUInt = *reinterpret_cast<int64_t*>(stream->cursor);
        stream->cursor += sizeof(int64_t);
    }
    return available;
}
}   // namespace ns_BSPathingStreamSimpleBufferRead_DoRead_uint64

// @f4 0x1424f9570
namespace ns_BSPathingStreamSimpleBufferRead_DoRead_float {
class BSPathingStreamSimpleBufferRead;

struct BSPathingStreamSimpleBufferRead {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 1 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a float
// (4 bytes) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_float(BSPathingStreamSimpleBufferRead* stream, float* arRetFloat)
{
    bool available = stream->HasData(sizeof(float));
    if (available) {
        *arRetFloat = *reinterpret_cast<float*>(stream->cursor);
        stream->cursor += sizeof(float);
    }
    return available;
}
}   // namespace ns_BSPathingStreamSimpleBufferRead_DoRead_float

// @f4 0x1424f95a0
namespace ns_BSPathingStreamSimpleBufferRead_DoReadNumericID {
class BSPathingStreamSimpleBufferRead;

struct BSPathingStreamSimpleBufferRead {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 12 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a uint32_t
// (4 bytes) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoReadNumericID(BSPathingStreamSimpleBufferRead* stream, uint32_t* arRetID)
{
    bool available = stream->HasData(sizeof(uint32_t));
    if (available) {
        *arRetID = *reinterpret_cast<uint32_t*>(stream->cursor);
        stream->cursor += sizeof(uint32_t);
    }
    return available;
}
}   // namespace ns_BSPathingStreamSimpleBufferRead_DoReadNumericID

// @f4 0x1424f95d0
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
};


void BSPathingStreamSimpleBufferRead_DoReadNumericID_bool(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s12();
    return;
}

// @f4 0x1424f95e0
// src: modding community (BSFixedString: one pooled string)
struct PathingStreamString {
    const char* data;
};

PathingStreamString* BSFixedString_ctor_char(PathingStreamString* string, const char* text);            // BSFixedString::BSFixedString(const char*)
void BSFixedString_operator_assign_2(PathingStreamString* string, const PathingStreamString* other);           // BSFixedString::operator=
void BSFixedString_dtor(PathingStreamString* string);                                             // BSFixedString::~BSFixedString

// src: RTTI (.?AVBSPathingStreamSimpleBufferRead@@); fields from this function
struct PathingStreamSimpleBufferReadView {
    void* vtable;
    char* buffer;       // 08
    char* cursor;       // 10
    uint32_t size;      // 18

    bool HasRoom(uint32_t bytes) const
    {
        return cursor < buffer + size - bytes;
    }
};

// src: RTTI (slot 0 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a
// length-prefixed string into the output when the buffer holds it, and reports whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_BSFixedString(PathingStreamSimpleBufferReadView* stream, PathingStreamString* result)
{
    bool ok = stream->HasRoom(4);
    if (ok) {
        uint32_t length = *reinterpret_cast<uint32_t*>(stream->cursor);
        stream->cursor += 4;
        ok = stream->HasRoom(length);
        if (ok) {
            PathingStreamString text;
            BSFixedString_operator_assign_2(result, BSFixedString_ctor_char(&text, stream->cursor));
            BSFixedString_dtor(&text);
            stream->cursor += length;
        }
    }
    return ok;
}

// @f4 0x1424f9670
class BSPathingStreamSimpleBufferRead;

int BSPathingStreamSimpleBufferRead_GetStaticDataVersionNumber(const BSPathingStreamSimpleBufferRead*)
{
    return 0;
}

// @f4 0x1424f9680
class BSPathingStreamSimpleBufferRead;

int BSPathingStreamSimpleBufferRead_GetDynamicDataVersionNumber(const BSPathingStreamSimpleBufferRead*)
{
    return 0;
}

// @f4 0x1424f9690
extern int BSPathingStreamSimpleBufferWrite_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BSPathingStreamSimpleBufferWrite_GetType()
{
    if (BSPathingStreamSimpleBufferWrite_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&BSPathingStreamSimpleBufferWrite_GetClassType_icrc, "BSPathingStreamSimpleBufferWrite", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return BSPathingStreamSimpleBufferWrite_GetClassType_icrc;
}

// @f4 0x1424f96d0
namespace ns_BSPathingStreamSimpleBufferWrite_DoWrite_bool {
class BSPathingStreamSimpleBufferWrite;

struct BSPathingStreamSimpleBufferWrite {
    void* vtable;
    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
    bool HasRoom() const
    {
        return pPointer <= pBuffer + uiBufferSize - 1;
    }
};

// src: RTTI (slot 10 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends one byte
// when the buffer has room for it; answers whether it did.
bool BSPathingStreamSimpleBufferWrite_DoWrite_bool(BSPathingStreamSimpleBufferWrite* stream, bool aBool)
{
    bool room = stream->HasRoom();
    if (room) {
        *stream->pPointer = aBool;
        ++stream->pPointer;
    }
    return room;
}
}   // namespace ns_BSPathingStreamSimpleBufferWrite_DoWrite_bool

// @f4 0x1424f9700
namespace ns_BSPathingStreamSimpleBufferWrite_DoWrite_char {
class BSPathingStreamSimpleBufferWrite;

struct BSPathingStreamSimpleBufferWrite {
    void* vtable;
    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
    bool HasRoom() const
    {
        return pPointer <= pBuffer + uiBufferSize - 1;
    }
};

// src: RTTI (slot 9 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends one
// unsigned byte when there is room left in the buffer; answers whether it was written.
bool BSPathingStreamSimpleBufferWrite_DoWrite_char(BSPathingStreamSimpleBufferWrite* stream, char aChar)
{
    bool room = stream->HasRoom();
    if (room) {
        *stream->pPointer = aChar;
        ++stream->pPointer;
    }
    return room;
}
}   // namespace ns_BSPathingStreamSimpleBufferWrite_DoWrite_char

// @f4 0x1424f9730
namespace ns_BSPathingStreamSimpleBufferWrite_DoWrite_uchar {
class BSPathingStreamSimpleBufferWrite;

struct BSPathingStreamSimpleBufferWrite {
    void* vtable;
    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
    bool HasRoom() const
    {
        return pPointer <= pBuffer + uiBufferSize - 1;
    }
};

// src: RTTI (slot 8 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a bool
// as one byte while the buffer has room; answers whether it fit.
bool BSPathingStreamSimpleBufferWrite_DoWrite_uchar(BSPathingStreamSimpleBufferWrite* stream, unsigned char aByte)
{
    bool room = stream->HasRoom();
    if (room) {
        *stream->pPointer = aByte;
        ++stream->pPointer;
    }
    return room;
}
}   // namespace ns_BSPathingStreamSimpleBufferWrite_DoWrite_uchar

// @f4 0x1424f9760
namespace ns_BSPathingStreamSimpleBufferWrite_DoWrite_short {
class BSPathingStreamSimpleBufferWrite;

struct BSPathingStreamSimpleBufferWrite {
    void* vtable;
    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
    bool HasRoom(uint32_t count) const
    {
        return pPointer <= pBuffer + uiBufferSize - count;
    }
};

// src: RTTI (slot 7 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a uint16_t
// (two bytes) when the buffer has room for it; answers whether it was written.
bool BSPathingStreamSimpleBufferWrite_DoWrite_short(BSPathingStreamSimpleBufferWrite* stream, short aShort)
{
    bool room = stream->HasRoom(sizeof(uint16_t));
    if (room) {
        *reinterpret_cast<uint16_t*>(stream->pPointer) = aShort;
        stream->pPointer += sizeof(uint16_t);
    }
    return room;
}
}   // namespace ns_BSPathingStreamSimpleBufferWrite_DoWrite_short

// @f4 0x1424f9790
namespace ns_BSPathingStreamSimpleBufferWrite_DoWrite_ushort {
class BSPathingStreamSimpleBufferWrite;

struct BSPathingStreamSimpleBufferWrite {
    void* vtable;
    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
    bool HasRoom(uint32_t count) const
    {
        return pPointer <= pBuffer + uiBufferSize - count;
    }
};

// src: RTTI (slot 6 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a int16_t
// (two bytes) when the buffer has room for it; answers whether it was written.
bool BSPathingStreamSimpleBufferWrite_DoWrite_ushort(BSPathingStreamSimpleBufferWrite* stream, unsigned short aShort)
{
    bool room = stream->HasRoom(sizeof(int16_t));
    if (room) {
        *reinterpret_cast<int16_t*>(stream->pPointer) = aShort;
        stream->pPointer += sizeof(int16_t);
    }
    return room;
}
}   // namespace ns_BSPathingStreamSimpleBufferWrite_DoWrite_ushort

// @f4 0x1424f97c0
namespace ns_BSPathingStreamSimpleBufferWrite_DoWrite_int {
class BSPathingStreamSimpleBufferWrite;

struct BSPathingStreamSimpleBufferWrite {
    void* vtable;
    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
    bool HasRoom(uint32_t count) const
    {
        return pPointer <= pBuffer + uiBufferSize - count;
    }
};

// src: RTTI (slot 5 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a uint32_t
// (four bytes) when the buffer has room for it; answers whether it was written.
bool BSPathingStreamSimpleBufferWrite_DoWrite_int(BSPathingStreamSimpleBufferWrite* stream, int aInt)
{
    bool room = stream->HasRoom(sizeof(uint32_t));
    if (room) {
        *reinterpret_cast<uint32_t*>(stream->pPointer) = aInt;
        stream->pPointer += sizeof(uint32_t);
    }
    return room;
}
}   // namespace ns_BSPathingStreamSimpleBufferWrite_DoWrite_int

// @f4 0x1424f97f0
namespace ns_BSPathingStreamSimpleBufferWrite_DoWrite_uint {
class BSPathingStreamSimpleBufferWrite;

struct BSPathingStreamSimpleBufferWrite {
    void* vtable;
    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
    bool HasRoom(uint32_t count) const
    {
        return pPointer <= pBuffer + uiBufferSize - count;
    }
};

// src: RTTI (slot 4 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a int32_t
// (four bytes) when the buffer has room for it; answers whether it was written.
bool BSPathingStreamSimpleBufferWrite_DoWrite_uint(BSPathingStreamSimpleBufferWrite* stream, unsigned int aInt)
{
    bool room = stream->HasRoom(sizeof(int32_t));
    if (room) {
        *reinterpret_cast<int32_t*>(stream->pPointer) = aInt;
        stream->pPointer += sizeof(int32_t);
    }
    return room;
}
}   // namespace ns_BSPathingStreamSimpleBufferWrite_DoWrite_uint

// @f4 0x1424f9820
namespace ns_BSPathingStreamSimpleBufferWrite_DoWrite_int64 {
class BSPathingStreamSimpleBufferWrite;

struct BSPathingStreamSimpleBufferWrite {
    void* vtable;
    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
    bool HasRoom(uint32_t count) const
    {
        return pPointer <= pBuffer + uiBufferSize - count;
    }
};

// src: RTTI (slot 3 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a uint64_t
// (eight bytes) when the buffer has room for it; answers whether it was written.
bool BSPathingStreamSimpleBufferWrite_DoWrite_int64(BSPathingStreamSimpleBufferWrite* stream, __int64 aInt)
{
    bool room = stream->HasRoom(sizeof(uint64_t));
    if (room) {
        *reinterpret_cast<uint64_t*>(stream->pPointer) = aInt;
        stream->pPointer += sizeof(uint64_t);
    }
    return room;
}
}   // namespace ns_BSPathingStreamSimpleBufferWrite_DoWrite_int64

// @f4 0x1424f9850
struct ByteWriter
{
    void* vtable;
    uint8_t* buffer;
    uint8_t* cursor;
    uint32_t capacity;

    bool BSPathingStreamSimpleBufferWrite_DoWrite_uint64(uint64_t value);
};

bool ByteWriter::BSPathingStreamSimpleBufferWrite_DoWrite_uint64(uint64_t value)
{
    bool fits = cursor <= buffer + (static_cast<size_t>(capacity) - sizeof(value));
    if (fits)
    {
        *reinterpret_cast<uint64_t*>(cursor) = value;
        cursor += sizeof(value);
    }
    return fits;
}

// @f4 0x1424f9880
namespace ns_BSPathingStreamSimpleBufferWrite_DoWrite_float {
class BSPathingStreamSimpleBufferWrite;

struct BSPathingStreamSimpleBufferWrite {
    void* vtable;
    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
    bool HasRoom(uint32_t count) const
    {
        return pPointer <= pBuffer + uiBufferSize - count;
    }
};

// src: RTTI (slot 1 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a float
// (four bytes) when the buffer has room for it; answers whether it was written.
bool BSPathingStreamSimpleBufferWrite_DoWrite_float(BSPathingStreamSimpleBufferWrite* stream, float aFloat)
{
    bool room = stream->HasRoom(sizeof(float));
    if (room) {
        *reinterpret_cast<float*>(stream->pPointer) = aFloat;
        stream->pPointer += sizeof(float);
    }
    return room;
}
}   // namespace ns_BSPathingStreamSimpleBufferWrite_DoWrite_float

// @f4 0x1424f98b0
namespace ns_BSPathingStreamSimpleBufferWrite_DoWriteNumericID {
class BSPathingStreamSimpleBufferWrite;

struct BSPathingStreamSimpleBufferWrite {
    void* vtable;
    char* pBuffer;
    char* pPointer;
    uint32_t uiBufferSize;
    bool HasRoom(uint32_t count) const
    {
        return pPointer <= pBuffer + uiBufferSize - count;
    }
};

// src: RTTI (slot 11 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a uint32_t
// (four bytes) when the buffer has room for it; answers whether it was written.
bool BSPathingStreamSimpleBufferWrite_DoWriteNumericID(BSPathingStreamSimpleBufferWrite* stream, uint32_t aID)
{
    bool room = stream->HasRoom(sizeof(uint32_t));
    if (room) {
        *reinterpret_cast<uint32_t*>(stream->pPointer) = aID;
        stream->pPointer += sizeof(uint32_t);
    }
    return room;
}
}   // namespace ns_BSPathingStreamSimpleBufferWrite_DoWriteNumericID

// @f4 0x1424f98e0
extern "C" int BSFixedString_QLength(const char* str);
extern "C" const char* BSFixedString_QString(const char* str);
extern "C" void* imp_strcpy_s;

struct Cls {
    uint8_t unk00[8];
    uint64_t unk08;
    char* __restrict unk10;
    uint32_t unk18;
};

extern "C" bool BSPathingStreamSimpleBufferWrite_DoWrite_BSFixedString(Cls* self, const char* str)
{
    int len = BSFixedString_QLength(str);
    uint32_t size = static_cast<uint32_t>(len + 1);
    uint64_t cap = self->unk18;
    uint64_t r8 = cap + self->unk08;
    char* cur = self->unk10;
    r8 -= size;
    r8 -= 4;
    bool ok = cur < reinterpret_cast<char*>(r8);
    if (ok) {
        *reinterpret_cast<uint32_t*>(cur) = size;
        self->unk10 += 4;
        const char* src = BSFixedString_QString(str);
        reinterpret_cast<int(__cdecl*)(char*, size_t, const char*)>(imp_strcpy_s)(self->unk10, size, src);
        self->unk10 += size;
    }
    return ok;
}

// @f4 0x1424f9cb0
extern int BSPathingStreamSimpleBufferRead_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BSPathingStreamSimpleBufferRead_GetClassType()
{
    if (BSPathingStreamSimpleBufferRead_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&BSPathingStreamSimpleBufferRead_GetClassType_icrc, "BSPathingStreamSimpleBufferRead", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return BSPathingStreamSimpleBufferRead_GetClassType_icrc;
}

// @f4 0x1424f9cf0
extern int BSPathingStreamSimpleBufferWrite_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BSPathingStreamSimpleBufferWrite_GetClassType()
{
    if (BSPathingStreamSimpleBufferWrite_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&BSPathingStreamSimpleBufferWrite_GetClassType_icrc, "BSPathingStreamSimpleBufferWrite", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return BSPathingStreamSimpleBufferWrite_GetClassType_icrc;
}
