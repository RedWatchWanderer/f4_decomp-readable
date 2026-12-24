// Functions of bnet/detail/FixedString in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <algorithm>
#include <stdarg.h>
#include <string.h>

// @f4 0x1425a70d0
namespace ns_bnet_impl_detail_FixedString_ctor {
struct bnet_impl_detail_FixedString_ctor_char_u_int64;
void bnet_impl_detail_FixedString_Append(bnet_impl_detail_FixedString_ctor_char_u_int64* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_ctor_char_u_int64
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_ctor_char_u_int64();
};

bnet_impl_detail_FixedString_ctor_char_u_int64::bnet_impl_detail_FixedString_ctor_char_u_int64() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor

// @f4 0x1425a71c0
#pragma push_macro("_VARIADIC_MAX")
namespace ns_bnet_impl_detail_FixedString_Append {
#define _VARIADIC_MAX 10

// src: REASONED 0x1425a71c0
//
// FixedString::Append appends a bounded C string to a 40-byte fixed string: the copy is
// clamped to the space left before the terminating NUL, and a null source is reported
// through the fixed-string warning channel instead (the diagnostics string in the image
// names the message this function logs).

extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char string_2710[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int aeSeverity, const char* apFormat, const char* apMessage);

class FixedString_1425a71c0
{
public:
	char pad_0000[8];
	size_t m_uiLength;       // 0x08
	char m_szBuffer[0x28];   // 0x10

	void Append(const char* apData, size_t aSize);
};

void FixedString_1425a71c0::Append(const char* apData, size_t aSize)
{
	if (apData)
	{
		if (aSize == 0)
			return;

		size_t uiAvailable = 0x27 - m_uiLength;
		size_t uiCount = std::min(uiAvailable, aSize);
		memcpy(m_szBuffer + m_uiLength, apData, uiCount);
		m_uiLength += uiCount;
		m_szBuffer[m_uiLength] = 0;
		return;
	}

	if (aSize != 0 && bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
		return bnet_Logger_Log_bnet_BdkMemoryLogT(4, string_2710, "Appending FixedString with nullptr");
}
}   // namespace ns_bnet_impl_detail_FixedString_Append
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425a7780
namespace ns_bnet_impl_detail_FixedString_c_str {
// A block whose second pointer slot sits at offset 0x10.
struct OwnedBlockB {
    void* unk00;
    void* unk08;
    void* unk10;
};

// Returns the address of the block's pointer slot at 0x10.
void** bnet_impl_detail_FixedString_c_str(OwnedBlockB* self)
{
    return &self->unk10;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str

// @f4 0x1425a7790
namespace ns_bnet_impl_detail_FixedString_c_str_2 {
// src: reasoned name: accessor returning the address of the member at offset 0x10.

struct Accessor {
    void* m_vftable;  // 0x00
    void* m_field08;  // 0x08
    void* m_state;  // 0x10
};

void** bnet_impl_detail_FixedString_c_str_2(Accessor* self) {
    return &self->m_state;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_2

// @f4 0x1425a77a0
namespace ns_bnet_impl_detail_FixedString_c_str_3 {
// src: reasoned name: accessor returning the address of the member at offset 0x10.

struct Accessor {
    void* m_vftable;  // 0x00
    void* m_field08;  // 0x08
    void* m_state;  // 0x10
};

void** bnet_impl_detail_FixedString_c_str_3(Accessor* self) {
    return &self->m_state;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_3

// @f4 0x1425a77b0
namespace ns_bnet_impl_detail_FixedString_c_str_4 {
// bnet_impl_detail_FixedString_c_str_4: returns address of the sub-object at offset 0x10.
// src: reasoned name from the field-address-return shape.
struct Self {
    void* f00;
    void* f08;
    char  value10;
};

void* bnet_impl_detail_FixedString_c_str_4(Self* self) {
    return &self->value10;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_4

// @f4 0x1425a77c0
namespace ns_bnet_impl_detail_FixedString_capacity {
int bnet_impl_detail_FixedString_capacity(void* self) { return 39; }
}   // namespace ns_bnet_impl_detail_FixedString_capacity

// @f4 0x1425a77d0
namespace ns_bnet_impl_detail_FixedString_capacity_2 {
// Returns a fixed constant.
int bnet_impl_detail_FixedString_capacity_2()
{
    return 0x63;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_2

// @f4 0x1425a77e0
namespace ns_bnet_impl_detail_FixedString_capacity_3 {
int bnet_impl_detail_FixedString_capacity_3(void* self) { return 39; }
}   // namespace ns_bnet_impl_detail_FixedString_capacity_3

// @f4 0x1425a77f0
namespace ns_bnet_impl_detail_FixedString_capacity_4 {
int bnet_impl_detail_FixedString_capacity_4()
{
    return 99;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_4

// @f4 0x1425a7880
namespace ns_bnet_impl_detail_FixedString_data {
struct C {
    long long unk00;
    long long unk08;
    char unk10;
};

void* bnet_impl_detail_FixedString_data(C* self)
{
    return &self->unk10;
}
}   // namespace ns_bnet_impl_detail_FixedString_data

// @f4 0x1425a7890
namespace ns_bnet_impl_detail_FixedString_data_2 {
// A block whose third pointer slot sits at offset 0x10.
struct OwnedBlockD {
    void* unk00;
    void* unk08;
    void* unk10;
};

// Returns the address of the block's pointer slot at 0x10.
void** bnet_impl_detail_FixedString_data_2(OwnedBlockD* self)
{
    return &self->unk10;
}
}   // namespace ns_bnet_impl_detail_FixedString_data_2

// @f4 0x1425a78a0
namespace ns_bnet_impl_detail_FixedString_data_3 {
// A block whose third pointer slot sits at offset 0x10.
struct OwnedBlockE {
    void* unk00;
    void* unk08;
    void* unk10;
};

// Returns the address of the block's pointer slot at 0x10.
void** bnet_impl_detail_FixedString_data_3(OwnedBlockE* self)
{
    return &self->unk10;
}
}   // namespace ns_bnet_impl_detail_FixedString_data_3

// @f4 0x1425a7930
namespace ns_bnet_impl_detail_FixedString_format {
void bnet_impl_detail_FixedString_vFormat(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format

// @f4 0x1425a7960
namespace ns_bnet_impl_detail_FixedString_format_2 {
void bnet_impl_detail_FixedString_vFormat_2(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_2(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_2(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_2

// @f4 0x1425a7a00
namespace ns_bnet_impl_detail_FixedString_resize {
// A wide string with a fixed inline buffer of 39 characters plus the terminator.
struct FixedWideString {
    void* pHeap;
    size_t length;
    wchar_t buffer[40];
};

// Sets the length, clamped to the buffer: growing clears the new characters, shrinking terminates early.
void bnet_impl_detail_FixedString_resize(FixedWideString* self, size_t newLength)
{
    const size_t clamped = std::min(newLength, size_t(39));
    if (clamped > 39) {
        memcpy(0, self->buffer, self->length + 1);
    } else if (clamped > self->length) {
        memset(&self->buffer[self->length], 0, clamped - self->length + 1);
    } else {
        self->buffer[clamped] = 0;
    }
    self->length = clamped;
}
}   // namespace ns_bnet_impl_detail_FixedString_resize

// @f4 0x1425a7b50
namespace ns_bnet_impl_detail_FixedString_vFormat {
int bnet_impl_StringUtil_vsnprintf(void* object, int count, void* source, void* extra);

struct Result
{
    uint8_t unknown000[8];
    uint64_t value;
    uint8_t unknown010;
};

int bnet_impl_detail_FixedString_vFormat(Result* result, void* source, void* extra)
{
    int status = bnet_impl_StringUtil_vsnprintf(0, 0, source, extra);
    if (status < 0)
    {
        return status;
    }

    int index = bnet_impl_StringUtil_vsnprintf(&result->unknown010, 0x64, source, extra);
    if (index < 0 || (uint64_t)index > 0x63)
    {
        result->value = 0x63;
        return -1;
    }

    result->value = index;
    return index;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat

// @f4 0x1425a7bd0
namespace ns_bnet_impl_detail_FixedString_vFormat_2 {
int bnet_impl_StringUtil_vsnwprintf(void* object, int count, void* source, void* extra);

struct Result
{
    uint8_t unknown000[8];
    uint64_t value;
    uint8_t unknown010;
};

int bnet_impl_detail_FixedString_vFormat_2(Result* result, void* source, void* extra)
{
    int status = bnet_impl_StringUtil_vsnwprintf(0, 0, source, extra);
    if (status < 0)
    {
        return status;
    }

    int index = bnet_impl_StringUtil_vsnwprintf(&result->unknown010, 0x64, source, extra);
    if (index < 0 || (uint64_t)index > 0x63)
    {
        result->value = 0x63;
        return -1;
    }

    result->value = index;
    return index;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_2
