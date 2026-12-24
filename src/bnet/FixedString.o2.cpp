// Functions of bnet/FixedString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <atomic>
#include <vector>
#include <stdint.h>
#include <utility>
#include <winhttp.h>
#include <memory>
#include <assert.h>
#include <string.h>
#include <stddef.h>

// @f4 0x1425f09e0
namespace ns_bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char {
struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
};

void bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(Object* object, uint8_t* data, uint64_t value);

Object* bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char(Object* object, Object* source)
{
    object->unknown008 = 0;
    object->unknown010 = 0;
    bnet_impl_detail_FixedString_Append_BSBethesdaPlatform_3(object, &source->unknown010, source->unknown008);
    return object;
}
}   // namespace ns_bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char

// @f4 0x1425f0a10
namespace ns_bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_char {
struct bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_char;
void bnet_impl_detail_FixedString_Append_6(bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_char* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_char
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_char();
};

bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_char::bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_char() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_6(this);
}
}   // namespace ns_bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_char

// @f4 0x1425f0a40
namespace ns_bnet_impl_FixedString_257_0_1_bnet_impl_StdAllocator_char_ctor {
struct bnet_impl_FixedString_257_0_1_bnet_impl_StdAllocator_char_ctor;
void bnet_impl_detail_FixedString_Append_7(bnet_impl_FixedString_257_0_1_bnet_impl_StdAllocator_char_ctor* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_FixedString_257_0_1_bnet_impl_StdAllocator_char_ctor
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_FixedString_257_0_1_bnet_impl_StdAllocator_char_ctor();
};

bnet_impl_FixedString_257_0_1_bnet_impl_StdAllocator_char_ctor::bnet_impl_FixedString_257_0_1_bnet_impl_StdAllocator_char_ctor() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_7(this);
}
}   // namespace ns_bnet_impl_FixedString_257_0_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x1425f1d30
namespace ns_bnet_impl_FixedString_2048_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_2048_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_2048_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1426206e0
namespace ns_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_Set_wchar_t {
struct Buffer;

size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const char* string);
void bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_Set_wchar_t_u_int64(Buffer* buffer, const char* data, size_t size);

void bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_Set_wchar_t(Buffer* buffer, const char* string)
{
    bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_Set_wchar_t_u_int64(buffer, string, bnet_impl_StringUtil_CodePointLength_wchar_t(string) + 1);
}
}   // namespace ns_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_Set_wchar_t

// @f4 0x142643970
namespace ns_bnet_impl_FixedString_2048_1_1_bnet_impl_StdAllocator_char_ctor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class FixedString {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[2048];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void Append(const char*, size_t);
};

class InlineStringValue2048 : public FixedString {
public:
    InlineStringValue2048(const InlineStringValue2048& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue2048::InlineStringValue2048(const InlineStringValue2048& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    Append(other.data(), other.size());
}
}   // namespace ns_bnet_impl_FixedString_2048_1_1_bnet_impl_StdAllocator_char_ctor
