// Functions of bnet/EmptyTerminationCB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <assert.h>
#include <intrin.h>
#include <type_traits>

// @f4 0x1425af9d0
namespace ns_bnet_EmptyTerminationCB_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_EmptyTerminationCB_dtor(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_EmptyTerminationCB_dtor

// @f4 0x1425aff30
namespace ns_bnet_EmptyTerminationCB_Call {
namespace bnet {
class EmptyTerminationCB;

void bnet_EmptyTerminationCB_Call(EmptyTerminationCB*)
{
}
}
}   // namespace ns_bnet_EmptyTerminationCB_Call

// @f4 0x1425afff0
namespace ns_bnet_EmptyTerminationCB_Clone {
class EmptyTerminationCB_1425afff0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class EmptyTerminationCB_Ptr
{
public:
    ~EmptyTerminationCB_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    EmptyTerminationCB_1425afff0* m_ptr;
    void (*m_deleter)(EmptyTerminationCB_1425afff0*);
};

EmptyTerminationCB_Ptr bnet_CallbackFactory_Create(const EmptyTerminationCB_1425afff0& source);
bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_EmptyTerminationCB(EmptyTerminationCB_Ptr&& source);

// bnet::EmptyTerminationCB, the instance whose Clone is at 0x1425afff0.
class EmptyTerminationCB_1425afff0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PDB 1.10.155 0x1425afff0
bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor EmptyTerminationCB_1425afff0::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_EmptyTerminationCB(bnet_CallbackFactory_Create(*this));
}
}   // namespace ns_bnet_EmptyTerminationCB_Clone

// @f4 0x1425b07d0
namespace ns_bnet_EmptyTerminationCB_MakePtr {
class EmptyTerminationCB_1425b07d0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class EmptyTerminationCB_Ptr
{
public:
    ~EmptyTerminationCB_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    EmptyTerminationCB_1425b07d0* m_ptr;
    void (*m_deleter)(EmptyTerminationCB_1425b07d0*);
};

EmptyTerminationCB_Ptr bnet_CallbackFactory_Create_2(EmptyTerminationCB_1425b07d0& source);
bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_EmptyTerminationCB(EmptyTerminationCB_Ptr&& source);

// bnet::EmptyTerminationCB, the instance whose MakePtr is at 0x1425b07d0.
class EmptyTerminationCB_1425b07d0
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PDB 1.10.155 0x1425b07d0
bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor EmptyTerminationCB_1425b07d0::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_EmptyTerminationCB(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace ns_bnet_EmptyTerminationCB_MakePtr
