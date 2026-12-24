// Functions of bsresource/BSResourceReadBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x141b8f060
namespace ns_BSResource_ReadBuffer_Contains {
// src: reasoned; the global block at 0x145c08d50 (begin at +8, end at +0x18)
struct Block {
    void* unk00;      // 00
    const char* begin;  // 08
    void* unk10;      // 10
    const char* end;    // 18
};

extern Block* BSTSingletonSDMBase_pinstanceS_343;

// src: reasoned; true when the address lies inside the global block. Name unknown.
bool BSResource_ReadBuffer_Contains(const char* address)
{
    Block* block = BSTSingletonSDMBase_pinstanceS_343;
    return address >= block->begin && address < block->end;
}
}   // namespace ns_BSResource_ReadBuffer_Contains

// @f4 0x141b8f080
namespace ns_BSTSingletonSDM_BufferDesc_BSTSingletonSDMOpStaticBuffer_ctor {
// src: reasoned; the global block at 0x145c08d50 (begin at +8, end at +0x18)
struct Block {
    void* unk00;      // 00
    const char* begin;  // 08
    void* unk10;      // 10
    const char* end;    // 18
};

extern Block* BSTSingletonSDMBase_pinstanceS_343;

// src: reasoned; installs the global block and returns it. Name unknown.
Block* BSTSingletonSDM_BufferDesc_BSTSingletonSDMOpStaticBuffer_ctor(Block* block)
{
    BSTSingletonSDMBase_pinstanceS_343 = block;
    return block;
}
}   // namespace ns_BSTSingletonSDM_BufferDesc_BSTSingletonSDMOpStaticBuffer_ctor

// @f4 0x141b8f090
namespace ns_BSTSingletonSDMBase_ctor_BSResourceReadBuffer {
// src: reasoned; the global block at 0x145c08d50 (begin at +8, end at +0x18)
struct Block {
    void* unk00;      // 00
    const char* begin;  // 08
    void* unk10;      // 10
    const char* end;    // 18
};

extern Block* BSTSingletonSDMBase_pinstanceS_343;

// src: reasoned; installs the global block and returns it (a second setter). Name unknown.
Block* BSTSingletonSDMBase_ctor_BSResourceReadBuffer(Block* block)
{
    BSTSingletonSDMBase_pinstanceS_343 = block;
    return block;
}
}   // namespace ns_BSTSingletonSDMBase_ctor_BSResourceReadBuffer

// @f4 0x141b8f0a0
namespace ns_BSTSingletonSDMOpStaticBuffer_BufferDesc_ctor {
void* BSTSingletonSDMOpStaticBuffer_BufferDesc_ctor(void* value)
{
    return value;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BufferDesc_ctor

// @f4 0x141b8f0b0
namespace ns_BufferDesc_ctor {
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_343;
extern __declspec(thread) uint32_t etMemContextS_2;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
}

struct TlsGuard {
    uint32_t prev;
    TlsGuard(uint32_t v) : prev(etMemContextS_2) { etMemContextS_2 = v; }
    ~TlsGuard() { etMemContextS_2 = prev; }
};

struct Pool {
    uint64_t f00;
    uint8_t* f08;
    uint8_t* f10;
    uint8_t* f18;
    uint64_t f20;
    BSSpinLock lock;

    Pool* Init();
};

// Registers and allocates the global 24MB pool under TLS category 9.
// src: reasoned name
Pool* Pool::Init() {
    BSTSingletonSDMBase_pinstanceS_343 = this;
    f08 = 0;
    f10 = 0;
    f20 = 0;
    lock.owningThread = 0;
    lock.lockCount = 0;
    (void)lock;

    TlsGuard guard(9);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    uint8_t* mem = static_cast<uint8_t*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1800000, 0x80, true));
    f08 = mem;
    if (mem) {
        f10 = mem;
        f18 = mem + 0x1800000;
    }
    return this;
}
}   // namespace ns_BufferDesc_ctor

// @f4 0x141b8f1a0
namespace ns_BufferDesc_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_343;

extern "C" void BufferDesc_dtor(void* self)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    if (ptr != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
    }
    BSTSingletonSDMBase_pinstanceS_343 = nullptr;
}
}   // namespace ns_BufferDesc_dtor

// @f4 0x141b8f1f0
namespace ns_BufferDesc_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_343;
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

Object* BufferDesc_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    void* value3 = apArg1->m8;
    if (apArg1->m8 != 0)
    {
        void* value2 = apArg1->m8;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value = apArg1->m8;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value2 = value;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 1);
        value3 = value2;
    }
    BSTSingletonSDMBase_pinstanceS_343 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BufferDesc_scalar_deleting_dtor

// @f4 0x141b8f330
namespace ns_BSTSingletonSDMOpStaticBuffer_BufferDesc_Destroy {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_343;

extern "C" void BSTSingletonSDMOpStaticBuffer_BufferDesc_Destroy(void* self)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    if (ptr != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
    }
    BSTSingletonSDMBase_pinstanceS_343 = nullptr;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BufferDesc_Destroy

// @f4 0x141b8f380
namespace ns_BSTSingletonSDM_BufferDesc_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BufferDesc_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_343;
void* BufferDesc_ctor(void*);

void BSTSingletonSDM_BufferDesc_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_343 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_343 = BufferDesc_ctor(BSTSingletonSDMOpStaticBuffer_BufferDesc_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_BufferDesc_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x141b8f3b0
namespace ns_BSTSingletonSDMBase_InitSDM_BSResourceReadBuffer {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BufferDesc_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_343;
void* BufferDesc_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSResourceReadBuffer()
{
    if (BSTSingletonSDMBase_pinstanceS_343 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_343 = BufferDesc_ctor(BSTSingletonSDMOpStaticBuffer_BufferDesc_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSResourceReadBuffer

// @f4 0x141b8f3e0
namespace ns_BSTSingletonSDM_BufferDesc_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_343;

extern "C" void BSTSingletonSDM_BufferDesc_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    void* p = BSTSingletonSDMBase_pinstanceS_343;
    if (p != nullptr) {
        void* block = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8);
        if (block != nullptr) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
        }
        BSTSingletonSDMBase_pinstanceS_343 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_BufferDesc_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x141b8f450
namespace ns_BSTSingletonSDMBase_KillSDM_BSResourceReadBuffer {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_343;

extern "C" void BSTSingletonSDMBase_KillSDM_BSResourceReadBuffer()
{
    void* p = BSTSingletonSDMBase_pinstanceS_343;
    if (p != nullptr) {
        void* block = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8);
        if (block != nullptr) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
        }
        BSTSingletonSDMBase_pinstanceS_343 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSResourceReadBuffer
