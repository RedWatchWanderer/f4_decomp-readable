// Functions of bnet/Memory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <string.h>
#include <windows.h>
#include <Windows.h>
#include <memory>
#include <new>
#include <intrin.h>

// @f4 0x142649ba0
namespace ns_bnet_impl_Memory_AllocateInstance {
// bnet_impl_Memory_AllocateInstance: calls the function the global bnet_impl_Memory_s_allocator_address points to with 0xe88.
// src: reasoned (name unknown)
extern void (*bnet_impl_Memory_s_allocator_address)(uint32_t a_value);

void bnet_impl_Memory_AllocateInstance()
{
    bnet_impl_Memory_s_allocator_address(0xe88);
}
}   // namespace ns_bnet_impl_Memory_AllocateInstance

// @f4 0x142649d00
namespace ns_bnet_impl_Memory_Delete_29 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_29(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_29

// @f4 0x142649d30
namespace ns_bnet_impl_Memory_Deleter_29 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_29(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_29

// @f4 0x142649d80
namespace ns_bnet_impl_Memory_New_188 {
extern "C" __declspec(dllimport) void* __stdcall bnet_impl_Memory_s_allocator(int);

void bnet_CallbackWrapper_ctor_3(void*, void*);

void bnet_impl_Memory_New_169(void* apArg1)
{
    void* result = bnet_impl_Memory_s_allocator(0xe88);
    if (result != 0)
    {
        bnet_CallbackWrapper_ctor_3(result, apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_New_188

// @f4 0x142649db0
namespace ns_bnet_impl_Memory_New_189 {
// src: PC_PDB_2019 0x142649db0
// bnet CallbackWrapper<Callback<SessionAuthResult,HttpResponseInfo>,lambda_588386b9>::Clone

extern "C" {
    extern void* (*const bnet_impl_Memory_s_allocator_address)(size_t);
    void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(void* self, void const* src) throw(...);
    char bnet_CallbackWrapper_vftable_14[]; // CallbackWrapper vftable, from RTTI
}

namespace bnet {

struct CW {
    char m_pad[0xe70];
    void* f_e70;
    void* f_e78;
    void* f_e80;
    CW(const CW& src) throw(...)
    {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &src);
        *(void**)this = bnet_CallbackWrapper_vftable_14;
        f_e70 = src.f_e70;
        f_e78 = src.f_e78;
        f_e80 = src.f_e80;
    }
};

namespace _impl {

class Memory {
public:
    template <class T, class Arg>
    static T* New(const Arg& arg1) {
        void* ptr = bnet_impl_Memory_s_allocator_address(sizeof(T));
        return new (ptr) T(arg1);
    }
};

} // namespace _impl
} // namespace bnet

template bnet::CW* bnet::_impl::Memory::New<bnet::CW, bnet::CW const&>(bnet::CW const& arg1);
}   // namespace ns_bnet_impl_Memory_New_189
