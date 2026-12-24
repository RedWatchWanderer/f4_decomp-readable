// Functions of bnet/Observable in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <algorithm>
#include <atomic>
#include "BSSpinLock.h"

// @f4 0x1425fc630
namespace ns_bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

void bnet_impl_Mutex_lock(void* lock);
void bnet_impl_Mutex_unlock(void* lock);

struct Shared
{
    virtual void Destroy(int flags);
    int refCount;               // 0x08
    uint8_t pad0c[4];
    uint8_t lock[8];            // 0x10
};

struct Node
{
    void* next;                 // 0x00
    void* value;                // 0x08
    Shared* guard;    // 0x10
};

struct Obj
{
    uint8_t pad00[0x10];
    Node* node;       // 0x10
    Shared* shared;   // 0x18
    void* value;                // 0x20

    void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy();
};

struct Lock
{
    Shared* s;
    explicit Lock(Shared* p) : s(p) { bnet_impl_Mutex_lock(s->lock); }
    ~Lock() { bnet_impl_Mutex_unlock(s->lock); }
};

void Obj::bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy()
{
    if (shared)
    {
        {
            Lock outer(shared);
            Node* n = node;
            if (n)
            {
                Shared* g = n->guard;
                if (g)
                    bnet_impl_Mutex_lock(g->lock);
                n->value = value;
                n->next = 0;
                if (g)
                    bnet_impl_Mutex_unlock(g->lock);
            }
        }
        Shared* r = shared;
        if (_InterlockedDecrement((long*)&r->refCount) <= 0 && r)
        {
            r->Destroy(0);
            bnet_impl_detail_ToValue_ctor_helper(r);
        }
        shared = 0;
    }
}
}   // namespace ns_bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy

// @f4 0x1425fcf20
namespace ns_bnet_impl_Observable_StartDestruction {
void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy();

void bnet_impl_Observable_StartDestruction(void)
{
    bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy();
    return;
}
}   // namespace ns_bnet_impl_Observable_StartDestruction
