// Functions of bnet/FixedWString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <atomic>
#include <vector>
#include <intrin.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>
#include <stddef.h>

// @f4 0x1425f1eb0
namespace ns_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_dtor

// @f4 0x142643b90
namespace ns_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_ctor {
void bnet_impl_detail_FixedString_ctor_14(void* apThis);

void* bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_14(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_ctor

// @f4 0x142643bb0
namespace ns_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_ctor_2 {
class FixedWString_142643bb0;
void bnet_impl_detail_FixedString_Append_42(FixedWString_142643bb0* str, const wchar_t* text, size_t len);   // Append

// src: reasoned name, after FixedWString_142643b00 in the shared symbol map and its Append (bnet_impl_detail_FixedString_Append_42, which
// keeps up to 127 characters in the buffer): a wide string with a 128-character buffer that moves to a heap vector
// when it grows past it
class FixedWString_142643bb0
{
public:
    FixedWString_142643bb0(const FixedWString_142643bb0& rhs);
    ~FixedWString_142643bb0();

    const wchar_t* GetString() const { return kHeap.capacity() > 0 ? &kHeap[0] : cBuffer; }

    std::vector<wchar_t> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;             // +18
    wchar_t cBuffer[128];        // +20
};


// src: reasoned (copy constructor)
FixedWString_142643bb0::FixedWString_142643bb0(const FixedWString_142643bb0& rhs) :
    uiLength(0)
{
    cBuffer[0] = 0;
    kHeap.clear();
    size_t len = rhs.uiLength;
    bnet_impl_detail_FixedString_Append_42(this, rhs.GetString(), len);
}
}   // namespace ns_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_ctor_2
