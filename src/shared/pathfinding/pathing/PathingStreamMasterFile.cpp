// Functions of shared/pathfinding/pathing/PathingStreamMasterFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>
#include "NiPoint3.h"

// @f4 0x14077bee0
namespace ns_PathingStreamMasterFileRead_GetType {
extern int PathingStreamMasterFileRead_GetClassType_icrc;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int PathingStreamMasterFileRead_GetType()
{
    if (PathingStreamMasterFileRead_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&PathingStreamMasterFileRead_GetClassType_icrc, "PathingStreamMasterFileRead", 0, 0);
    }
    return PathingStreamMasterFileRead_GetClassType_icrc;
}
}   // namespace ns_PathingStreamMasterFileRead_GetType

// @f4 0x14077bf20
namespace ns_PathingStreamMasterFileRead_DoRead_bool {
// src: RTTI
class PathingStreamMasterFileRead
{
public:
    bool DoRead(uint8_t* value);

    uint64_t       unk00;
    const uint8_t* cursor; // 0x08
};

// Virtual slot 10: reads one byte.
bool PathingStreamMasterFileRead::DoRead(uint8_t* value)
{
    memcpy_s(value, 1, cursor, 1);
    ++cursor;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_bool

// @f4 0x14077bf60
namespace ns_PathingStreamMasterFileRead_DoRead_char {
struct Buffer
{
    uint8_t unknown000[8];
    uint8_t* unknown008;
};

bool PathingStreamMasterFileRead_DoRead_char(Buffer* object, uint8_t* destination)
{
    memcpy_s(destination, 1, object->unknown008, 1);
    ++object->unknown008;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_char

// @f4 0x14077bfa0
namespace ns_PathingStreamMasterFileRead_DoRead_u_char {
struct Buffer
{
    uint8_t unknown000[8];
    uint8_t* unknown008;
};

bool PathingStreamMasterFileRead_DoRead_u_char(Buffer* object, uint8_t* destination)
{
    memcpy_s(destination, 1, object->unknown008, 1);
    ++object->unknown008;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_u_char

// @f4 0x14077bfe0
namespace ns_PathingStreamMasterFileRead_DoRead_short {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool PathingStreamMasterFileRead_DoRead_short(Stream* object, void* destination)
{
    memcpy_s(destination, 2, object->source, 2);
    object->source += 2;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_short

// @f4 0x14077c020
namespace ns_PathingStreamMasterFileRead_DoRead_u_short {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool PathingStreamMasterFileRead_DoRead_u_short(Stream* object, void* destination)
{
    memcpy_s(destination, 2, object->source, 2);
    object->source += 2;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_u_short

// @f4 0x14077c060
namespace ns_PathingStreamMasterFileRead_DoRead_int {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool PathingStreamMasterFileRead_DoRead_int(Stream* object, void* destination)
{
    memcpy_s(destination, 4, object->source, 4);
    object->source += 4;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_int

// @f4 0x14077c0a0
namespace ns_PathingStreamMasterFileRead_DoRead_u_int {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool PathingStreamMasterFileRead_DoRead_u_int(Stream* object, void* destination)
{
    memcpy_s(destination, 4, object->source, 4);
    object->source += 4;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_u_int

// @f4 0x14077c0e0
namespace ns_PathingStreamMasterFileRead_DoRead_int64 {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool PathingStreamMasterFileRead_DoRead_int64(Stream* object, void* destination)
{
    uint8_t* source = object->source;
    memcpy_s(destination, 8, source, 8);
    object->source += 8;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_int64

// @f4 0x14077c120
namespace ns_PathingStreamMasterFileRead_DoRead_u_int64 {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool PathingStreamMasterFileRead_DoRead_u_int64(Stream* object, void* destination)
{
    uint8_t* source = object->source;
    memcpy_s(destination, 8, source, 8);
    object->source += 8;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_u_int64

// @f4 0x14077c160
namespace ns_PathingStreamMasterFileRead_DoRead_float {
struct Stream
{
    uint8_t unknown000[0x8];
    uint8_t* source;
};

bool PathingStreamMasterFileRead_DoRead_float(Stream* object, void* destination)
{
    memcpy_s(destination, 4, object->source, 4);
    object->source += 4;
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoRead_float

// @f4 0x14077c1a0
namespace ns_PathingStreamMasterFileRead_DoReadNumericID_u_int {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);
extern "C" void TESForm_AddCompileIndex(uint32_t& index, void* file);

struct PathingStreamMasterFileRead_DoReadNumericID_u_int_Struct {
    uint64_t unk00;
    uint8_t* unk08;
    void* unk10;
};

extern "C" bool PathingStreamMasterFileRead_DoReadNumericID_u_int(PathingStreamMasterFileRead_DoReadNumericID_u_int_Struct* self, void* file)
{
    memcpy_s(file, 4, self->unk08, 4);
    void* unk10 = self->unk10;
    self->unk08 += 4;
    TESForm_AddCompileIndex(*reinterpret_cast<uint32_t*>(file), unk10);
    return true;
}
}   // namespace ns_PathingStreamMasterFileRead_DoReadNumericID_u_int

// @f4 0x14077c1f0
namespace ns_PathingStreamMasterFileRead_DoReadNumericID_u_int_bool {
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


void PathingStreamMasterFileRead_DoReadNumericID_u_int_bool(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s12();
    return;
}
}   // namespace ns_PathingStreamMasterFileRead_DoReadNumericID_u_int_bool

// @f4 0x14077c310
namespace ns_PathingStreamMasterFileRead_GetStaticDataVersionNumber {
struct Object;
struct Type1_10;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
};

struct Type1_10
{
	char pad00[0x2b0];
	unsigned short u2b0;
};

unsigned int PathingStreamMasterFileRead_GetStaticDataVersionNumber(Object* apThis)
{

	return apThis->p10->u2b0;
}
}   // namespace ns_PathingStreamMasterFileRead_GetStaticDataVersionNumber

// @f4 0x14077c330
namespace ns_PathingStreamMasterFileRead_GetDynamicDataVersionNumber {
class PathingStreamMasterFileRead;

int PathingStreamMasterFileRead_GetDynamicDataVersionNumber(const PathingStreamMasterFileRead*)
{
    return 0;
}
}   // namespace ns_PathingStreamMasterFileRead_GetDynamicDataVersionNumber

// @f4 0x14077c340
namespace ns_MasterFilePathingStreamWriteToBuffer_GetType {
extern int MasterFilePathingStreamWriteToBuffer_GetClassType_icrc;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int MasterFilePathingStreamWriteToBuffer_GetType()
{
    if (MasterFilePathingStreamWriteToBuffer_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&MasterFilePathingStreamWriteToBuffer_GetClassType_icrc, "MasterFilePathingStreamWriteToBuffer", 0, 0);
    }
    return MasterFilePathingStreamWriteToBuffer_GetClassType_icrc;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_GetType

// @f4 0x14077c380
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_bool {
struct Buffer
{
    uint8_t unknown000[8];
    uint8_t* unknown008;
};

bool MasterFilePathingStreamWriteToBuffer_DoWrite_bool(Buffer* object, uint8_t value)
{
    memcpy_s(object->unknown008, 1, &value, 1);
    ++object->unknown008;
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_bool

// @f4 0x14077c3c0
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_char {
struct Buffer
{
    uint8_t unknown000[8];
    uint8_t* unknown008;
};

bool MasterFilePathingStreamWriteToBuffer_DoWrite_char(Buffer* object, uint8_t value)
{
    memcpy_s(object->unknown008, 1, &value, 1);
    ++object->unknown008;
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_char

// @f4 0x14077c400
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_u_char {
struct Buffer
{
    uint8_t unknown000[8];
    uint8_t* unknown008;
};

bool MasterFilePathingStreamWriteToBuffer_DoWrite_u_char(Buffer* object, uint8_t value)
{
    memcpy_s(object->unknown008, 1, &value, 1);
    ++object->unknown008;
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_u_char

// @f4 0x14077c440
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_short {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct MasterFilePathingStreamWriteToBuffer_DoWrite_short_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_short(MasterFilePathingStreamWriteToBuffer_DoWrite_short_Struct* self, uint16_t value)
{
    memcpy_s(self->unk08, 2, &value, 2);
    self->unk08 += 2;
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_short

// @f4 0x14077c480
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_u_short {
class BufferWriter
{
public:
    bool MasterFilePathingStreamWriteToBuffer_DoWrite_u_short(uint16_t value);

    void* start;        // 0x00
    char* cursor;       // 0x08
};

// Appends a 16-bit value at the cursor.
bool BufferWriter::MasterFilePathingStreamWriteToBuffer_DoWrite_u_short(uint16_t value)
{
    memcpy_s(cursor, sizeof(value), &value, sizeof(value));
    cursor += sizeof(value);
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_u_short

// @f4 0x14077c4c0
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_int {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct MasterFilePathingStreamWriteToBuffer_DoWrite_int_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_int(MasterFilePathingStreamWriteToBuffer_DoWrite_int_Struct* self, uint32_t value)
{
    memcpy_s(self->unk08, 4, &value, 4);
    self->unk08 += 4;
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_int

// @f4 0x14077c500
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_u_int {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct MasterFilePathingStreamWriteToBuffer_DoWrite_int_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_u_int(MasterFilePathingStreamWriteToBuffer_DoWrite_int_Struct* self, uint32_t value)
{
    memcpy_s(self->unk08, 4, &value, 4);
    self->unk08 += 4;
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_u_int

// @f4 0x14077c540
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_int64 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct Cls {
    uint8_t unk00[8];
    uint8_t* ptr08;
};

extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_int64(Cls* self, const void* value)
{
    memcpy_s(self->ptr08, 8, &value, 8);
    self->ptr08 += 8;
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_int64

// @f4 0x14077c580
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_u_int64 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct Cls {
    uint8_t unk00[8];
    uint8_t* ptr08;
};

extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_u_int64(Cls* self, const void* value)
{
    memcpy_s(self->ptr08, 8, &value, 8);
    self->ptr08 += 8;
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_u_int64

// @f4 0x14077c5c0
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_float {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct MasterFilePathingStreamWriteToBuffer_DoWrite_float_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_float(MasterFilePathingStreamWriteToBuffer_DoWrite_float_Struct* self, float value)
{
    memcpy_s(self->unk08, 4, &value, 4);
    self->unk08 += 4;
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_float

// @f4 0x14077c600
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWriteNumericID {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct MasterFilePathingStreamWriteToBuffer_DoWrite_int_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWriteNumericID(MasterFilePathingStreamWriteToBuffer_DoWrite_int_Struct* self, uint32_t value)
{
    memcpy_s(self->unk08, 4, &value, 4);
    self->unk08 += 4;
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWriteNumericID

// @f4 0x14077c640
namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_BSFixedString {
extern "C" uint32_t BSFixedString_QLength(void* self);
extern "C" void* BSFixedString_QString(void* self);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct Cls {
    void** vtable;
    uint8_t* unk08;
};

extern "C" bool MasterFilePathingStreamWriteToBuffer_DoWrite_BSFixedString(Cls* self, void* src)
{
    uint32_t size = BSFixedString_QLength(src);
    void** vtbl = self->vtable;
    uint32_t ebx = size;
    reinterpret_cast<void(*)(Cls*, uint32_t)>(vtbl[4])(self, size);
    if (ebx != 0) {
        void* data = BSFixedString_QString(src);
        memcpy_s(self->unk08, ebx, data, ebx);
        self->unk08 += ebx;
    }
    return true;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_DoWrite_BSFixedString

// @f4 0x14077c6b0
namespace ns_MasterFilePathingStreamGetSize_GetType {
extern int MasterFilePathingStreamGetSize_GetClassType_icrc;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int MasterFilePathingStreamGetSize_GetType()
{
    if (MasterFilePathingStreamGetSize_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&MasterFilePathingStreamGetSize_GetClassType_icrc, "MasterFilePathingStreamGetSize", 0, 0);
    }
    return MasterFilePathingStreamGetSize_GetClassType_icrc;
}
}   // namespace ns_MasterFilePathingStreamGetSize_GetType

// @f4 0x14077c7a0
namespace ns_MasterFilePathingStreamGetSize_DoWrite {
uint64_t BSFixedString_QLength(uint64_t);

uint8_t MasterFilePathingStreamGetSize_DoWrite(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) + 4);
    const uint64_t callResult1 = BSFixedString_QLength(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) + static_cast<uint32_t>(callResult1));
    return 1;
}
}   // namespace ns_MasterFilePathingStreamGetSize_DoWrite

// @f4 0x14077c7c0
namespace ns_MasterFilePathingStreamGetSize_GetClassType {
extern int MasterFilePathingStreamGetSize_GetClassType_icrc;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int MasterFilePathingStreamGetSize_GetClassType()
{
    if (MasterFilePathingStreamGetSize_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&MasterFilePathingStreamGetSize_GetClassType_icrc, "MasterFilePathingStreamGetSize", 0, 0);
    }
    return MasterFilePathingStreamGetSize_GetClassType_icrc;
}
}   // namespace ns_MasterFilePathingStreamGetSize_GetClassType

// @f4 0x14077c800
namespace ns_MasterFilePathingStreamWriteToBuffer_GetClassType {
extern int MasterFilePathingStreamWriteToBuffer_GetClassType_icrc;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int MasterFilePathingStreamWriteToBuffer_GetClassType()
{
    if (MasterFilePathingStreamWriteToBuffer_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&MasterFilePathingStreamWriteToBuffer_GetClassType_icrc, "MasterFilePathingStreamWriteToBuffer", 0, 0);
    }
    return MasterFilePathingStreamWriteToBuffer_GetClassType_icrc;
}
}   // namespace ns_MasterFilePathingStreamWriteToBuffer_GetClassType
