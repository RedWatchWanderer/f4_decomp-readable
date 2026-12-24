// Functions of facegen/binaryFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>
#include <stdio.h>

// @f4 0x14292de40
namespace ns_FutBinaryFileC_ctor {
// src: PC_PDB_2019 0x14292de40
// FutBinaryFileC::FutBinaryFileC(std::basic_string<char,...> const& a_fileId)
// FaceGen/binaryFile.cpp

namespace std {

template<class C> struct char_traits {};
template<class T> class allocator {};

template<class C, class Traits, class Alloc>
class basic_string
{
    union Bx { C buf[16]; C* ptr; } _Bx;
    size_t _Mysize;
    size_t _Myres;
public:
    basic_string()
    {
        _Myres = 15;
        _Mysize = 0;
        _Bx.buf[0] = 0;
    }
    ~basic_string();
    basic_string& assign(const basic_string& s, size_t pos, size_t n) throw(...);
    basic_string& operator=(const basic_string& s)
    {
        if (this != &s)
            assign(s, 0, (size_t)-1);
        return *this;
    }
    size_t size() const { return _Mysize; }
    C& operator[](size_t i)
    {
        C* p = _Bx.buf;
        if (_Myres >= 16)
            p = _Bx.ptr;
        return p[i];
    }
};

}

extern "C" void fr2Assert_char_int(char const* file, int line);

class FutBinaryFileC
{
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_fname;
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > fileId;
    void* fptr;
public:
    FutBinaryFileC(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const& a_fileId);
    virtual void vf();
};

FutBinaryFileC::FutBinaryFileC(
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > const& a_fileId)
{
    fileId = a_fileId;
    if (fileId.size() != 8)
        fr2Assert_char_int("binaryFile.cpp", 31);
    fptr = 0;
    fileId[5] = '0';
}
}   // namespace ns_FutBinaryFileC_ctor

// @f4 0x14292def0
namespace ns_FutBinaryFileC_changeFileId {
struct Str {
    union { void* p; char buf[0x10]; };
    uint64_t size;   // +0x10
    uint64_t cap;    // +0x18
};

struct Self {
    char pad[0x28];
    Str str;         // +0x28
    void* field48;   // +0x48
};

void fr2Assert_char_int(const char*, int);
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(Str*, const Str*, uint64_t, uint64_t);

void FutBinaryFileC_changeFileId(Self* self, Str* other)
{
    if (other->size != 8)
        fr2Assert_char_int("binaryFile.cpp", 0x2d);
    if (self->field48 != 0)
        fr2Assert_char_int("binaryFile.cpp", 0x2e);
    Str* s = &self->str;
    if (s != other)
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(s, other, 0, (uint64_t)-1);
    if (s->cap >= 0x10)
        ((char*)s->p)[5] = '0';
    else
        s->buf[5] = '0';
}
}   // namespace ns_FutBinaryFileC_changeFileId

// @f4 0x14292ea50
namespace ns_FutBinaryFileC_writeHeader {
// Stand-in for the VS2012 std::string layout; the copy constructor's assign is called by address.
struct GameString
{
	GameString(const GameString& a_rhs)
	{
		reserved = 15;
		size = 0;
		buffer[0] = 0;
		std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(a_rhs, 0, static_cast<uint64_t>(-1));
	}

	GameString& std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(const GameString& a_rhs, uint64_t a_pos, uint64_t a_count);  // assign

	char     buffer[16];  // 00
	uint64_t size;        // 10
	uint64_t reserved;    // 18
};

void futSetLastError_lastError(int32_t a_level, GameString a_fileName);  // report a file error

// src: RTTI owner (FutBinaryFileC, virtual function slot 5) - writes a_count items; on failure reports and closes.
class FutBinaryFileC
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual bool Write(const void* a_data, uint32_t a_size, uint32_t a_count);  // 28
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Close();  // 50

	GameString fileName;  // 08
	uint64_t   unk28;     // 28
	uint64_t   unk30;     // 30
	uint64_t   unk38;     // 38
	uint64_t   unk40;     // 40
	FILE*      file;      // 48
};

bool FutBinaryFileC::Write(const void* a_data, uint32_t a_size, uint32_t a_count)
{
	if (!file)
		return false;
	if (fwrite(a_data, a_size, a_count, file) != a_count) {
		futSetLastError_lastError(6, fileName);
		Close();
		return false;
	}
	return true;
}
}   // namespace ns_FutBinaryFileC_writeHeader

// @f4 0x14292eaf0
namespace ns_FutBinaryFileC_readHeader {
struct _iobuf;

extern void* imp_fread;


extern "C" void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(void* result, const void* source, size_t pos, size_t count);
extern "C" void futSetLastError_lastError(unsigned int code, const void* message);

class FutBinaryFileC
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual bool readHeader(void* data, unsigned int size, unsigned int num);
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();

    uint8_t pad08[0x40];
    _iobuf* fptr;
};

// src: PC_PDB_2019 0x14292eaf0
bool FutBinaryFileC::readHeader(void* data, unsigned int size, unsigned int num)
{
    _iobuf* stream = fptr;
    if (stream == 0)
        return false;

    size_t count = num;
    if (((size_t (__cdecl *)(void*, size_t, size_t, _iobuf*))imp_fread)(data, size, count, stream) != count)
    {
        char message[0x20];
        *(size_t*)(message + 0x18) = 0xF;
        *(size_t*)(message + 0x10) = 0;
        message[0] = 0;
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(message, (uint8_t*)this + 8, 0, (size_t)-1);
        futSetLastError_lastError(1, message);
        void** vtable = *(void***)this;
        ((void (__fastcall *)(FutBinaryFileC*))vtable[10])(this);
        return false;
    }
    return true;
}
}   // namespace ns_FutBinaryFileC_readHeader

// @f4 0x14292eb90
namespace ns_FutBinaryFileC_write {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void FutBinaryFileC_write(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace ns_FutBinaryFileC_write

// @f4 0x14292eba0
namespace ns_FutBinaryFileC_read {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
};


void FutBinaryFileC_read(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s6();
    return;
}
}   // namespace ns_FutBinaryFileC_read

// @f4 0x14292ebb0
namespace ns_FutBinaryFileC_seek {
// The runtime library's narrow string (16-byte inline buffer, size, capacity).
struct FileName {
	union {
		char buffer[16];
		char* pointer;
	} text;
	size_t size;
	size_t capacity;

	FileName(const FileName& other)
	{
		capacity = 15;
		size = 0;
		text.buffer[0] = 0;
		std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(other, 0, static_cast<size_t>(-1));
	}

	FileName& std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(const FileName& other, size_t position, size_t count);
};

void futSetLastError_lastError(int code, FileName message);

class FutBinaryFileC
{
public:
	virtual ~FutBinaryFileC();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual bool seek(long offset);
	virtual void Close();

	FileName name;  // 0x08
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	FILE* file;  // 0x48
};

// Moves to an absolute offset; on failure records error 7 with the file's name and closes the file.
bool FutBinaryFileC::seek(long offset)
{
	if (!file)
		return false;
	if (fseek(file, offset, SEEK_SET) != 0) {
		futSetLastError_lastError(7, name);
		Close();
		return false;
	}
	return true;
}
}   // namespace ns_FutBinaryFileC_seek

// @f4 0x14292ec30
namespace ns_FutBinaryFileC_close {
extern char string_2[];
struct Object {
    char pad00[8];
    char name[0x40];  // 08
    FILE* file;       // 48
};
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(void* name, const char* text, uint32_t length);

// Closes the file (when open) and clears the name.
void FutBinaryFileC_close(Object* object)
{
    if (object->file) {
        fclose(object->file);
    }
    std_basic_string_char_std_char_traits_char_std_allocator_char_assign_char_u_int64(object->name, string_2, 0);
    object->file = 0;
}
}   // namespace ns_FutBinaryFileC_close

// @f4 0x14292ec80
namespace ns_file_ptr_dtor {
// A file handle owner.
struct FileHolder
{
	FILE* m_file;  // 00

	void file_ptr_dtor();
};

// Closes the file when one is open.
void FileHolder::file_ptr_dtor()
{
	if (m_file)
		fclose(m_file);
}
}   // namespace ns_file_ptr_dtor

// @f4 0x14292eca0
namespace ns_file_ptr_operator_cast_iobuf {
struct UnkObject {
    void* unk00;
};

void* file_ptr_operator_cast_iobuf(UnkObject* self) {
    return self->unk00;
}
}   // namespace ns_file_ptr_operator_cast_iobuf

// @f4 0x14292ecb0
namespace ns_file_ptr_close {
// Closes the held file, if any, and clears the holder.
void file_ptr_close(FILE** holder)
{
    if (*holder) {
        fclose(*holder);
    }
    *holder = 0;
}
}   // namespace ns_file_ptr_close

// @f4 0x142c0be80
namespace ns_atexit_std_Error_objects_int_Generic_object_binaryFile {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_binaryFile()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_binaryFile

// @f4 0x142c0be90
namespace ns_atexit_std_Error_objects_int_Iostream_object_binaryFile {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_binaryFile()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_binaryFile

// @f4 0x142c0bea0
namespace ns_atexit_std_Error_objects_int_System_object_binaryFile {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_binaryFile()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_binaryFile
