// Functions of bsplatform/BSEntitlement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <string.h>
#include <windows.h>
#include <Windows.h>
#include <memory>
#include <new>
#include <intrin.h>

// @f4 0x142649b70
namespace ns_std_chrono_operator_eq {
class NiObject {
public:
    bool std_chrono_operator_eq(const NiObject* other);

    void* vtable;
};

bool NiObject::std_chrono_operator_eq(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace ns_std_chrono_operator_eq

// @f4 0x142649b80
namespace ns_std_chrono_operator_eq_2 {
class NiObject {
public:
    bool IsSameAs(const NiObject* other);

    void* vtable;
};

bool NiObject::IsSameAs(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace ns_std_chrono_operator_eq_2

// @f4 0x142649b90
namespace ns_std_chrono_operator_ge {
// A signed 64-bit value at +0x0.
struct Int64Value
{
	__int64 m_value;  // 00

	bool std_chrono_operator_ge(const Int64Value& a_other) const;
};

// True when this value is not below the other one.
bool Int64Value::std_chrono_operator_ge(const Int64Value& a_other) const
{
	return m_value >= a_other.m_value;
}
}   // namespace ns_std_chrono_operator_ge

// @f4 0x142649f10
namespace ns_std_Ptr_base_bnet_InternalUser_Resetw_bnet_InternalUser_bnet_InternalUser_Ref_count_base {
struct RefCounted {
    virtual void FUN_00000000();
    virtual void FUN_00000008();
    uint32_t unk08;
    volatile long refCount;
};

struct Holder {
    void* ptr;
    RefCounted* ref;
};

extern "C" void std_Ptr_base_bnet_InternalUser_Resetw_bnet_InternalUser(Holder* self, void* ptr, RefCounted* ref)
{
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    RefCounted* old = self->ref;
    if (old != nullptr) {
        if (_InterlockedDecrement(&old->refCount) == 0) {
            old->FUN_00000008();
        }
    }
    self->ref = ref;
    self->ptr = ptr;
}
}   // namespace ns_std_Ptr_base_bnet_InternalUser_Resetw_bnet_InternalUser_bnet_InternalUser_Ref_count_base
