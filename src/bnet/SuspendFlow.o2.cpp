// Functions of bnet/SuspendFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>

// @f4 0x1425fbde0
namespace ns_bnet_SuspendFlow_ctor {
// src: RTTI — bnet::SuspendFlow constructor (vtable symbols in binary).
extern "C" void bnet_SuspendFlow_PushSuspendSteps(void* self, void* arg1) throw(...);
extern "C" long _InterlockedExchange(volatile long* target, long value);

struct ResultSlot {
    void* pad00;
    void* field_08;
};

struct Result148 {
    ResultSlot* ptr;
    void (*del)(void*);
    ~Result148() throw(...);
};

struct Arg3 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual Result148 f4();
};

namespace bnet {
namespace ta {
    struct NonThreadSafe {};
    struct ErrorPropagation {};
}
struct Job {
    char pad08[0x10];
    virtual void j0() = 0;
};
struct IJobCollection {
    virtual void c0() = 0;
};
namespace _impl {
    class AsyncOperation {
        virtual ~AsyncOperation() throw(...) {}
    };
    template<class T, class E>
    struct Observable {
        Observable() throw(...);
        virtual ~Observable() throw(...);
        void* field_08;
        char pad10[0x18];
    };
}
enum BNetError {};
}

namespace bnet_Composite_bnet_ta_NonThreadSafe_ctor {
struct Composite : bnet::Job, bnet::IJobCollection {
    char pad_rest[0x100];
    Composite();
    virtual ~Composite() throw(...);
};
}

namespace bnet {
template<class T, class E>
struct Sequence : bnet_Composite_bnet_ta_NonThreadSafe_ctor::Composite {
    virtual ~Sequence() throw(...);
};

struct SuspendFlow
    : Sequence<ta::NonThreadSafe, ta::ErrorPropagation>
    , _impl::Observable<_impl::AsyncOperation, BNetError>
{
    Result148 result_148;
    void* src_158;
    unsigned long long scale_160;
    long flags_168;
    SuspendFlow(void* arg1, void** arg2, Arg3* arg3);
};

SuspendFlow::SuspendFlow(void* arg1, void** arg2, Arg3* arg3)
    : Sequence<ta::NonThreadSafe, ta::ErrorPropagation>()
    , _impl::Observable<_impl::AsyncOperation, BNetError>()
    , result_148(arg3->f4())
{
    src_158 = *arg2;
    scale_160 = 0;
    _InterlockedExchange(&flags_168, 0);
    void* srcField = field_08;
    ResultSlot* dst = result_148.ptr;
    dst->field_08 = srcField;
    bnet_SuspendFlow_PushSuspendSteps(this, arg1);
}
}
}   // namespace ns_bnet_SuspendFlow_ctor
