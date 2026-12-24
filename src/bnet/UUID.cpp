// Functions of bnet/UUID in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <memory>
#include <windows.h>
#include <bitset>
#include <atomic>
#include <vector>
#include <chrono>

// @f4 0x14264ad20
namespace ns_bnet_impl_UUID_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_UUID_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_UUID_dtor
