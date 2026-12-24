// Functions of bnet/UniquePtr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <memory>
#include <bitset>
#include <vector>
#include <chrono>

// @f4 0x1425fb800
namespace ns_bnet_UniquePtr_reset_5 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_5(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_5

// @f4 0x1425fb840
namespace ns_bnet_UniquePtr_bnet_UserProcessor_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_UserProcessor_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_UserProcessor_reset

// @f4 0x1425fbb70
namespace ns_bnet_UniquePtr_StaticCast_7 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace bnet {

class BaseCallback;

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace bnet

bnet::UniquePtr<bnet::BaseCallback> bnet_UniquePtr_StaticCast_7(
    bnet::UniquePtr<bnet::BaseCallback>&& ptr,
    void (*newDeleter)(bnet::BaseCallback*))
{
    return bnet::UniquePtr<bnet::BaseCallback>(bnet::UniquePtr<bnet::BaseCallback>(ptr.Release(), newDeleter));
}
}   // namespace ns_bnet_UniquePtr_StaticCast_7

// @f4 0x14264a2b0
namespace ns_bnet_UniquePtr_dtor_39 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_39(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_39

// @f4 0x14264ac40
namespace ns_bnet_UniquePtr_reset_39 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_38(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_39
