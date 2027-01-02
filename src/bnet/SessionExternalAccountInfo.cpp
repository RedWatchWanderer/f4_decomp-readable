// Functions of bnet/SessionExternalAccountInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <vector>
#include <cstdint>
#include <atomic>

// @f4 0x1425df560
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper_address)(uint64_t);

struct ObservedLayout1 {
    uint64_t m_externalUserName_m_dynamicBuffer__Myfirst;
    uint64_t m_externalUserName_m_dynamicBuffer__Mylast;
    uint64_t m_externalUserName_m_dynamicBuffer__Myend;
    uint8_t unknown18[72];
    uint64_t m_externalPlatform_m_dynamicBuffer__Myfirst;
    uint64_t m_externalPlatform_m_dynamicBuffer__Mylast;
    uint64_t m_externalPlatform_m_dynamicBuffer__Myend;
    uint8_t unknown78[40];
    uint64_t m_externalAccountId_m_dynamicBuffer__Myfirst;
    uint64_t m_externalAccountId_m_dynamicBuffer__Mylast;
    uint64_t m_externalAccountId_m_dynamicBuffer__Myend;
    uint8_t unknownb8[48];
    uint64_t m_externalSecondaryAccountId_m_dynamicBuffer__Myfirst;
    uint64_t m_externalSecondaryAccountId_m_dynamicBuffer__Mylast;
    uint64_t m_externalSecondaryAccountId_m_dynamicBuffer__Myend;
};

void bnet_SessionExternalAccountInfo_dtor(ObservedLayout1* typed1)
{
    if (typed1->m_externalSecondaryAccountId_m_dynamicBuffer__Myfirst != 0) {
        bnet_impl_detail_ToValue_ctor_helper_address(typed1->m_externalSecondaryAccountId_m_dynamicBuffer__Myfirst);
        typed1->m_externalSecondaryAccountId_m_dynamicBuffer__Myfirst = static_cast<uint64_t>(0);
        typed1->m_externalSecondaryAccountId_m_dynamicBuffer__Mylast = static_cast<uint64_t>(0);
        typed1->m_externalSecondaryAccountId_m_dynamicBuffer__Myend = static_cast<uint64_t>(0);
    }
    if (typed1->m_externalAccountId_m_dynamicBuffer__Myfirst != 0) {
        bnet_impl_detail_ToValue_ctor_helper_address(typed1->m_externalAccountId_m_dynamicBuffer__Myfirst);
        typed1->m_externalAccountId_m_dynamicBuffer__Myfirst = static_cast<uint64_t>(0);
        typed1->m_externalAccountId_m_dynamicBuffer__Mylast = static_cast<uint64_t>(0);
        typed1->m_externalAccountId_m_dynamicBuffer__Myend = static_cast<uint64_t>(0);
    }
    if (typed1->m_externalPlatform_m_dynamicBuffer__Myfirst != 0) {
        bnet_impl_detail_ToValue_ctor_helper_address(typed1->m_externalPlatform_m_dynamicBuffer__Myfirst);
        typed1->m_externalPlatform_m_dynamicBuffer__Myfirst = static_cast<uint64_t>(0);
        typed1->m_externalPlatform_m_dynamicBuffer__Mylast = static_cast<uint64_t>(0);
        typed1->m_externalPlatform_m_dynamicBuffer__Myend = static_cast<uint64_t>(0);
    }
    if (typed1->m_externalUserName_m_dynamicBuffer__Myfirst != 0) {
        bnet_impl_detail_ToValue_ctor_helper_address(typed1->m_externalUserName_m_dynamicBuffer__Myfirst);
        typed1->m_externalUserName_m_dynamicBuffer__Myfirst = static_cast<uint64_t>(0);
        typed1->m_externalUserName_m_dynamicBuffer__Mylast = static_cast<uint64_t>(0);
        typed1->m_externalUserName_m_dynamicBuffer__Myend = static_cast<uint64_t>(0);
    }
}

// @f4 0x1425febf0
namespace ns_bnet_SessionExternalAccountInfo_ctor {
void bnet_impl_detail_FixedString_Append_64_uint64(void* self, const char* data, unsigned __int64 length);
void bnet_impl_detail_FixedString_Append_32_uint64(void* self, const char* data, unsigned __int64 length);
void bnet_impl_detail_FixedString_Append_40_uint64(void* self, const char* data, unsigned __int64 length);

template <int K>
struct Callee;

template <>
struct Callee<0>
{
	static void call(void* self, const char* data, unsigned __int64 length) { bnet_impl_detail_FixedString_Append_64_uint64(self, data, length); }
};

template <>
struct Callee<1>
{
	static void call(void* self, const char* data, unsigned __int64 length) { bnet_impl_detail_FixedString_Append_32_uint64(self, data, length); }
};

template <>
struct Callee<2>
{
	static void call(void* self, const char* data, unsigned __int64 length) { bnet_impl_detail_FixedString_Append_40_uint64(self, data, length); }
};

// The heap block of a string, freed when copying the text fails.
struct HeapBlock
{
	char* volatile data;
	char* volatile end;
	char* cap;

	HeapBlock() { data = 0; end = 0; cap = 0; }
	~HeapBlock();
};

template <int N, int K>
struct FS
{
	HeapBlock heap;
	unsigned __int64 len;
	char bytes[N];

	~FS();
	FS(const FS& other) : len(0)
	{
		bytes[0] = 0;
		heap.end = heap.data;
		char* source = other.heap.data;
		const char* p = (other.heap.cap == source) ? other.bytes : source;
		Callee<K>::call(this, p, other.len);
	}
	FS(const FS& other, bool) : len(0)
	{
		bytes[0] = 0;
		heap.end = heap.data;
		unsigned __int64 n = other.len;
		char* source = other.heap.data;
		const char* p = (other.heap.cap == source) ? other.bytes : source;
		Callee<K>::call(this, p, n);
	}
};

namespace bnet {

class SessionExternalAccountInfo
{
public:
	FS<64, 0> a;
	FS<32, 1> b;
	FS<40, 2> c;
	FS<40, 2> d;

	SessionExternalAccountInfo(const SessionExternalAccountInfo& other, int unused = 0);
};

// src: PC_PDB_2019 0x1425febf0
SessionExternalAccountInfo::SessionExternalAccountInfo(const SessionExternalAccountInfo& other, int)
	: a(other.a), b(other.b), c(other.c), d(other.d, false)
{
}

} // namespace bnet
}   // namespace ns_bnet_SessionExternalAccountInfo_ctor

// @f4 0x1425ff630
namespace ns_bnet_SessionExternalAccountInfo_operator_assign {
struct Object;
struct Object2;
struct bnet__impl__detail_FixedString;
struct Object4;
struct Object5;

struct Object
{
    void* m_externalUserName_m_dynamicBuffer__Myfirst;
    void* m_externalUserName_m_dynamicBuffer__Mylast;
    uint8_t pad10[0x8];
    void* m_externalUserName_m_length;
    unsigned char m_externalUserName_m_buffer_0;
    uint8_t pad21[0x3f];
    unsigned char m_externalPlatform;
    uint8_t pad61[0x17];
    void* m_externalPlatform_m_length;
    uint8_t pad80[0x20];
    unsigned char m_externalAccountId;
    uint8_t pada1[0x47];
    unsigned char m_externalSecondaryAccountId;
};

struct Object2
{
    void* m_externalUserName_m_dynamicBuffer__Myfirst;
    uint8_t pad8[0x8];
    void* m_externalUserName_m_dynamicBuffer__Myend;
    void* m_externalUserName_m_length;
    unsigned char m20;
    uint8_t pad21[0x3f];
    void* m_externalPlatform_m_dynamicBuffer__Myfirst;
    uint8_t pad68[0x8];
    void* m_externalPlatform_m_dynamicBuffer__Myend;
    void* m_externalPlatform_m_length;
    unsigned char m80;
    uint8_t pad81[0x1f];
    void* m_externalAccountId_m_dynamicBuffer__Myfirst;
    uint8_t pada8[0x8];
    void* m_externalAccountId_m_dynamicBuffer__Myend;
    void* m_externalAccountId_m_length;
    unsigned char mc0;
    uint8_t padc1[0x27];
    void* m_externalSecondaryAccountId_m_dynamicBuffer__Myfirst;
    uint8_t padf0[0x8];
    void* mf8;
    void* m_externalSecondaryAccountId_m_length;
    unsigned char m108;
};

struct bnet__impl__detail_FixedString
{
    void* m0;
    void* m_dynamicBuffer__Mylast;
    uint8_t pad10[0x10];
    unsigned char m20;
};

struct Object4
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
};

struct Object5
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
};

void bnet_impl_detail_FixedString_Append_64_uint64(Object*, void*, void*);
void bnet_impl_detail_FixedString_Append_40_uint64(void*, void*, void*);
void bnet_impl_detail_FixedString_Append_32_uint64(bnet__impl__detail_FixedString*, void*, void*);

void* bnet_SessionExternalAccountInfo_operator_assign(Object* apArg1, Object2* apArg2)
{
    apArg1->m_externalUserName_m_length = 0;
    apArg1->m_externalUserName_m_buffer_0 = 0;
    apArg1->m_externalUserName_m_dynamicBuffer__Mylast = (&apArg1->m_externalUserName_m_dynamicBuffer__Myfirst)[0];
    void* value = (&apArg2->m_externalUserName_m_dynamicBuffer__Myfirst)[0];
    if (apArg2->m_externalUserName_m_dynamicBuffer__Myend == apArg2->m_externalUserName_m_dynamicBuffer__Myfirst)
    {
        value = &apArg2->m20;
    }
    bnet_impl_detail_FixedString_Append_64_uint64(apArg1, value, apArg2->m_externalUserName_m_length);
    apArg1->m_externalPlatform_m_length = 0;
    bnet__impl__detail_FixedString* sub = (bnet__impl__detail_FixedString*)&apArg1->m_externalPlatform;
    sub->m20 = 0;
    sub->m_dynamicBuffer__Mylast = (&sub->m0)[0];
    void* value3 = apArg2->m_externalPlatform_m_dynamicBuffer__Myfirst;
    if (apArg2->m_externalPlatform_m_dynamicBuffer__Myend == apArg2->m_externalPlatform_m_dynamicBuffer__Myfirst)
    {
        value3 = &apArg2->m80;
    }
    bnet_impl_detail_FixedString_Append_32_uint64(sub, value3, apArg2->m_externalPlatform_m_length);
    Object4* sub2 = (Object4*)&apArg1->m_externalAccountId;
    sub2->m18 = 0;
    sub2->m20 = 0;
    sub2->m8 = (&sub2->m0)[0];
    void* value5 = apArg2->m_externalAccountId_m_dynamicBuffer__Myfirst;
    if (apArg2->m_externalAccountId_m_dynamicBuffer__Myend == apArg2->m_externalAccountId_m_dynamicBuffer__Myfirst)
    {
        value5 = &apArg2->mc0;
    }
    bnet_impl_detail_FixedString_Append_40_uint64(sub2, value5, apArg2->m_externalAccountId_m_length);
    Object5* sub3 = (Object5*)&apArg1->m_externalSecondaryAccountId;
    sub3->m18 = 0;
    sub3->m20 = 0;
    sub3->m8 = (&sub3->m0)[0];
    void* value7 = apArg2->m_externalSecondaryAccountId_m_dynamicBuffer__Myfirst;
    void* arg7;
    if (apArg2->mf8 == apArg2->m_externalSecondaryAccountId_m_dynamicBuffer__Myfirst)
    {
        arg7 = apArg2->m_externalSecondaryAccountId_m_length;
        value7 = &apArg2->m108;
    }
    else
    {
        arg7 = apArg2->m_externalSecondaryAccountId_m_length;
    }
    bnet_impl_detail_FixedString_Append_40_uint64(sub3, value7, arg7);
    return apArg1;
}
}   // namespace ns_bnet_SessionExternalAccountInfo_operator_assign
