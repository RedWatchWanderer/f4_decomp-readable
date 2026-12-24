// Functions of bnet/bnet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <string>
#include <algorithm>
#include <wchar.h>
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <windows.h>
#include <intrin.h>
#include <utility>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stddef.h>
#include <memory>
#include <bitset>
#include <atomic>
#include <chrono>
#include <thr/xtimec.h>
#include <random>
#include <stdexcept>
#include <stdlib.h>

// @f4 0x14259b490
namespace ns_bnet_DefaultAssertHandler {
uint64_t bnet_Logger_Log_bnet_BdkAssertLogT(uint32_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t bnet_Logger_s_logFct;
extern uint32_t bnet_Logger_s_minSeverity;
extern uint32_t bnet_Logger_s_maxDetail;
extern unsigned char string_2750[];

uint8_t bnet_DefaultAssertHandler(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = bnet_Logger_s_logFct;
    if (value1 == 0) {
        return 0;
    }
    const uint32_t value2 = bnet_Logger_s_minSeverity;
    if (static_cast<int32_t>(value2) > static_cast<int32_t>(6)) {
        return 0;
    }
    const uint32_t value3 = bnet_Logger_s_maxDetail;
    if (static_cast<int32_t>(value3) < static_cast<int32_t>(0)) {
        return 0;
    }
    bnet_Logger_Log_bnet_BdkAssertLogT(6, reinterpret_cast<uintptr_t>(string_2750), arg3, arg4, arg1, arg2);
    return 0;
}
}   // namespace ns_bnet_DefaultAssertHandler

// @f4 0x14259b540
namespace ns_bnet_impl_OnAssertFail {
extern "C" {
    extern void* bnet_s_assertFct;
}

extern "C" void bnet_impl_OnAssertFail()
{
    void* func_ptr = bnet_s_assertFct;

    if (func_ptr != nullptr)
    {
        void (*target_func)() = (void (*)())func_ptr;
        target_func();
    }
}
}   // namespace ns_bnet_impl_OnAssertFail

// @f4 0x14259b5e0
namespace ns_bnet_impl_implCompare_char_char_char_u_int64 {
int bnet_impl_implCompare_char_char_char_u_int64(const void* first, const void* second, uint64_t length)
{
    if (length == 0)
        return 0;

    return memcmp(first, second, length);
}
}   // namespace ns_bnet_impl_implCompare_char_char_char_u_int64

// @f4 0x14259b5f0
namespace ns_bnet_impl_implCompare_wchar_t_wchar_t_wchar_t {
int bnet_impl_implCompare_wchar_t_wchar_t_wchar_t(const wchar_t* a, const wchar_t* b)
{
    typedef std::char_traits<wchar_t> Traits;
    size_t lenA = Traits::length(a) + 1;
    size_t lenB = Traits::length(b) + 1;
    return Traits::compare(a, b, (std::min)(lenA, lenB));
}
}   // namespace ns_bnet_impl_implCompare_wchar_t_wchar_t_wchar_t

// @f4 0x14259b690
namespace ns_bnet_impl_implCompare_wchar_t_wchar_t_wchar_t_u_int64 {
int bnet_impl_implCompare_wchar_t_wchar_t_wchar_t_u_int64(const wchar_t* a, const wchar_t* b, unsigned __int64 c)
{
    const wchar_t* p = a;
    if (c == 0)
    {
        return 0;
    }

    while (c > 0)
    {
        if (*p != *b)
        {
            int result = 1;
            unsigned int other = -1;
            if (*p < *b)
            {
                result = (int)other;
                other = 1;
            }
            return result;
        }
        p++;
        b++;
        c--;
    }
    return 0;
}
}   // namespace ns_bnet_impl_implCompare_wchar_t_wchar_t_wchar_t_u_int64

// @f4 0x1425ad1f0
namespace ns_bnet_NameToCode {
extern void* bnet_NAMES[8];
extern int bnet_impl_StringUtil_Compare_char_char(void*, void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint8_t bnet_NameToCode();
};

uint8_t Cls::bnet_NameToCode()
{
    for (uint8_t i = 0; i < 8; ++i) {
        if (bnet_impl_StringUtil_Compare_char_char(bnet_NAMES[i], this) != 0) {
            return i;
        }
    }
    return 8;
}
}   // namespace ns_bnet_NameToCode

// @f4 0x142643780
namespace ns_bnet_AcquirableFreeLessHeap_scalar_deleting_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

namespace bnet {
struct IHeap {
    virtual void slot0();
    virtual void slot1();
    virtual ~IHeap() {}
};

struct FreeLessHeap : IHeap {
    void* backing;
    virtual ~FreeLessHeap() { bnet_impl_detail_ToValue_ctor_helper(backing); }
};

// src: RTTI
struct __declspec(novtable) AcquirableFreeLessHeap : IHeap {
    FreeLessHeap heap;
    virtual ~AcquirableFreeLessHeap() {}
    AcquirableFreeLessHeap* bnet_AcquirableFreeLessHeap_scalar_deleting_dtor(uint32_t flags);
};
}

bnet::AcquirableFreeLessHeap* bnet::AcquirableFreeLessHeap::bnet_AcquirableFreeLessHeap_scalar_deleting_dtor(uint32_t flags)
{
    this->AcquirableFreeLessHeap::~AcquirableFreeLessHeap();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_bnet_AcquirableFreeLessHeap_scalar_deleting_dtor

// @f4 0x1426437f0
namespace ns_bnet_FreeLessHeap_scalar_deleting_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

namespace bnet {
struct IHeap {
    virtual void slot0();
    virtual void slot1();
    virtual ~IHeap() {}
};

struct FreeLessHeap : IHeap {
    void* backing;
    virtual ~FreeLessHeap() { bnet_impl_detail_ToValue_ctor_helper(backing); }
    FreeLessHeap* bnet_FreeLessHeap_scalar_deleting_dtor(uint32_t flags);
};
}

bnet::FreeLessHeap* bnet::FreeLessHeap::bnet_FreeLessHeap_scalar_deleting_dtor(uint32_t flags)
{
    this->FreeLessHeap::~FreeLessHeap();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_bnet_FreeLessHeap_scalar_deleting_dtor

// @f4 0x14264a5f0
namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_13 {
// src: placeholder name bnet_CallbackWrapper_scalar_deleting_dtor_12 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
extern void *bnet_BaseCallback_vftable;
void bnet_SessionAuthResult_dtor(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { bnet_SessionAuthResult_dtor(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &bnet_BaseCallback_vftable; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *bnet_CallbackWrapper_scalar_deleting_dtor_12(BoundCallback *self, unsigned int flags)
{
	self->vtable = &bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_13

// @f4 0x14264a650
namespace ns_bnet_UserProcessor_scalar_deleting_dtor {
void bnet_UserProcessor_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_UserProcessor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_UserProcessor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_bnet_UserProcessor_scalar_deleting_dtor

// @f4 0x14267f1e0
namespace ns_bnet_CheckRandom {
// bnet_CheckRandom  // src: reasoned

extern "C" double real_41efffffffe00000;
extern "C" double real_3ff0000000000000;
extern "C" double bnet_CheckRandom_data;
extern "C" double bnet_CheckRandom_data_2;

bool bnet_CheckRandom(double x)
{
    unsigned int r = std::_Random_device();
    double denom = real_41efffffffe00000 - 0.0 + real_3ff0000000000000;
    double value = (double)r / denom * (bnet_CheckRandom_data_2 - bnet_CheckRandom_data) + bnet_CheckRandom_data;
    return x >= value;
}
}   // namespace ns_bnet_CheckRandom

// @f4 0x14267f4e0
namespace ns_bnet_GetDelayDuration {
namespace std {
    __declspec(dllimport) unsigned int _Random_device();
}

extern double real_41efffffffe00000;
extern double real_3ff0000000000000;

struct RandomState {
    uint8_t unk00[0x1a810];
    double lowerBound;
    double upperBound;
};

extern RandomState* bnet_g_bnet;

uint64_t bnet_GetDelayDuration()
{
    RandomState* state = bnet_g_bnet;
    double low = state->lowerBound;
    double high = state->upperBound;
    unsigned int randomBits = std::_Random_device();
    double fraction = (double)randomBits;
    double divisor = real_41efffffffe00000 - 0.0 + real_3ff0000000000000;
    double value = fraction / divisor * (high - low) + low;
    return (uint64_t)value;
}
}   // namespace ns_bnet_GetDelayDuration
