// Functions of bnet/UgcMtxPurchaseFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <algorithm>
#include <cstring>
#include <stdint.h>
#include <vector>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <xutility>

// @f4 0x142689470
// src: PDB 1.10.155 name bnet::UgcMtxPurchaseFlow::Cancel; description (ours): sets the field to the observed constant.
void bnet_UgcMtxPurchaseFlow_Cancel(uint8_t* fields) {
    fields[440] = 0x1;
}

// @f4 0x1426896a0
struct Object {
    char pad00[0x2d8];
    bool loaded;  // 2D8
};
void bnet_Job_Abort(Object* object);
void bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump(Object* object);

// Runs bnet_Job_Abort when loaded, then bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump.
void bnet_UgcMtxPurchaseFlow_DoPump(Object* object)
{
    if (object->loaded) {
        bnet_Job_Abort(object);
    }
    bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump(object);
}

// @f4 0x1426896d0
class Base {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool IsFull();  // slot 5
};

// 1 when the owning object (0x120 before this part) reports full (slot 5), else the value at +0x1bc.
float bnet_UgcMtxPurchaseFlow_GetProgress(char* part)
{
    Base* owner = reinterpret_cast<Base*>(part - 0x120);
    if (owner->IsFull()) {
        return 1.0f;
    }
    return *reinterpret_cast<float*>(part + 0x1bc);
}

// @f4 0x142689850
namespace ns_bnet_UgcMtxPurchaseFlow_OnCompletion {
struct VObj {
    virtual void v0();
    virtual void v1();
};

struct CG {
    VObj* pObj;
    void (*pFn)(VObj*);
    ~CG()
    {
        if (pFn != 0)
            pFn(pObj);
    }
};

struct Owner {
    virtual void o0();
    virtual void o1();
    virtual void o2();
    virtual void o3(CG* arg);
};

extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern void* bnet_Logger_s_logFct;

void bnet_Logger_Log_bnet_BdkNetworkLogT_char(int32_t level, const char* text);
CG bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_VCCS_Wallet_PurchaseResult(void* extra);

// The callback goes to the owner, or is told off directly when there is none.
static __forceinline void Dispatch(__int64 a0, const CG& cb)
{
    Owner* owner = *(Owner**)(a0 + 0x148);
    if (owner != 0) {
        owner->o3(const_cast<CG*>(&cb));
    } else {
        cb.pObj->v1();
    }
}

void bnet_UgcMtxPurchaseFlow_OnCompletion(__int64 a0)
{
    void* cbptr = *(void**)(a0 + 0x150);
    if (cbptr == 0) {
        if (bnet_Logger_s_logFct != cbptr && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkNetworkLogT_char((int)((uintptr_t)cbptr + 5),
                "Call to OnCompletion with m_callback null, likely caused by concurrent callback from multiple threads\n");
        }
        return;
    }
    if (*(uint8_t*)(a0 + 0x2d8) != 0) {
        *(uint64_t*)((uint8_t*)cbptr + 0x28) = 0x3000000000008ULL;
    }
    Dispatch(a0, bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_VCCS_Wallet_PurchaseResult((void*)(a0 + 0x150)));
}
}   // namespace ns_bnet_UgcMtxPurchaseFlow_OnCompletion

// @f4 0x142689b80
struct FixedStr {
    void* vt; unsigned __int64 length; char buf[0x200];
    void bnet_impl_detail_FixedString_Append_char_512_0_uint64(const char* s, unsigned __int64 n);
    void Assign(const FixedStr& o) { length = 0; buf[0] = 0; bnet_impl_detail_FixedString_Append_char_512_0_uint64(o.buf, o.length); }
};
struct Params { unsigned int a, b; FixedStr name; FixedStr path; };
struct State { char pad[0x28]; void* user; unsigned int a, b; FixedStr name; FixedStr path; };
struct Loader {
    char pad[0x150]; State* state;
    void bnet_UgcMtxPurchaseFlow_OnCompletion();
    void bnet_UgcMtxPurchaseFlow_OnUgcRefreshCompleted(void* x, void* y, void* user, const Params& p);
};
void Loader::bnet_UgcMtxPurchaseFlow_OnUgcRefreshCompleted(void* x, void* y, void* user, const Params& p) {
    state->user = user;
    State* s = state;
    s->a = p.a;
    s->b = p.b;
    s->name.Assign(p.name);
    s->path.Assign(p.path);
    bnet_UgcMtxPurchaseFlow_OnCompletion();
}
