// Functions of bnet/HttpTransport in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <vector>
#include <windows.h>
#include <winhttp.h>

// @f4 0x1426b7200
namespace ns_bnet_HttpTransport_CheckAcquireDataMapHeap {
// Tries to take the shared lock (state from bnet_HttpTransport_GetDataMapHeap, flag at +0x28) once: on success the state records the
// current holder (+0x20 = +0x10). Returns whether this object holds it (remembered at +0x60). Real names unknown.

struct SharedState
{
    bool TryLock() { return _InterlockedExchange(&locked, 1) == 0; }

    char unk00[0x10];
    void* current;        // 10
    char unk18[0x20 - 0x18];
    void* holder;         // 20
    long locked;          // 28
};

SharedState* bnet_HttpTransport_GetDataMapHeap();

struct Locker
{
    bool TryAcquire();

    char unk00[0x60];
    bool acquired;   // 60
};

bool Locker::TryAcquire()
{
    if (!acquired) {
        acquired = bnet_HttpTransport_GetDataMapHeap()->TryLock();
        if (acquired) {
            SharedState* state = bnet_HttpTransport_GetDataMapHeap();
            state->holder = state->current;
        }
    }
    return acquired;
}
}   // namespace ns_bnet_HttpTransport_CheckAcquireDataMapHeap

// @f4 0x1426b7cf0
namespace ns_bnet_HttpTransport_GetTimeout {
struct Source
{
    uint8_t pad0[0x68];
    uint64_t value; // +0x68
    uint8_t hasValue; // +0x70
};

struct Dest
{
    uint64_t value; // +0x0
    uint8_t hasValue; // +0x8
};

struct ZeroCell
{
    volatile int value;
    int a;
    int b;
};

Dest* bnet_HttpTransport_GetTimeout(Source* src, Dest* dst)
{
    ZeroCell cell;
    cell.value = 0;
    dst->hasValue = src->hasValue;
    if (src->hasValue)
    {
        dst->value = src->value;
    }
    return dst;
}
}   // namespace ns_bnet_HttpTransport_GetTimeout

// @f4 0x1426b7dc0
namespace ns_bnet_HttpTransport_OnCompleted {
struct Cls {
    void* vtable;
    uint8_t unk08[0x30];
    void* unk38;
    uint8_t unk40[0x18];
    void* unk58;
};

struct Cls_arg {
    void* vtable;
};

extern "C" void* bnet_HttpTransport_OnCompleted(Cls* self, Cls_arg** arg)
{
    void* obj = *reinterpret_cast<void**>(arg);
    void** vtbl = *reinterpret_cast<void***>(obj);
    void* result = reinterpret_cast<void*(*)(void*)>(vtbl[3])(obj);
    self->unk38 = result;
    void* obj2 = *reinterpret_cast<void**>(arg);
    void** vtbl2 = *reinterpret_cast<void***>(obj2);
    void* result2 = reinterpret_cast<void*(*)(void*)>(vtbl2[3])(obj2);
    if (result2 != nullptr) {
        void* obj3 = *reinterpret_cast<void**>(arg);
        void** vtbl3 = *reinterpret_cast<void***>(obj3);
        void* result3 = reinterpret_cast<void*(*)(void*)>(vtbl3[3])(obj3);
        void** selfVtbl = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(void*, void*)>(selfVtbl[4])(self, result3);
    }
    void* p = self->unk58;
    if (p != nullptr) {
        void** vtbl4 = *reinterpret_cast<void***>(p);
        return reinterpret_cast<void*(*)(void*, void*)>(vtbl4[3])(p, arg);
    }
    void* obj4 = *reinterpret_cast<void**>(arg);
    void** vtbl5 = *reinterpret_cast<void***>(obj4);
    return reinterpret_cast<void*(*)(void*)>(vtbl5[1])(obj4);
}
}   // namespace ns_bnet_HttpTransport_OnCompleted
