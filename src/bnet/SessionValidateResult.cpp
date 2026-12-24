// Functions of bnet/SessionValidateResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>

// @f4 0x14265f5d0
namespace ns_bnet_SessionValidateResult_ctor {
// src: reasoned
struct RangeBuf {
    volatile uint64_t pBegin, pCur; uint64_t pEnd, pCap;
    volatile uint8_t bFlag;
    void Init() { pBegin = 0; pCur = 0; pEnd = 0; pCap = 0; bFlag = 0; pCur = pBegin; }
};
// src: reasoned
struct Triple {
    uint64_t a, b, c;
    void Init() { a = 0; b = 0; c = 0; }
};
struct Holder {
    RangeBuf r0;
    char pad0[0x48 - sizeof(RangeBuf)];
    RangeBuf r1;
    char pad1[0x90 - 0x48 - sizeof(RangeBuf)];
    RangeBuf r2;
    char pad2[0xf0 - 0x90 - sizeof(RangeBuf)];
    RangeBuf r3;
    char pad3[0x150 - 0xf0 - sizeof(RangeBuf)];
    Triple t;
    char pad4[0x170 - 0x150 - sizeof(Triple)];
    RangeBuf r4;
    char pad5[0x1d0 - 0x170 - sizeof(RangeBuf)];
    RangeBuf r5;
    char pad6[0x210 - 0x1d0 - sizeof(RangeBuf)];
    RangeBuf r6;
    char pad7[0x258 - 0x210 - sizeof(RangeBuf)];
    RangeBuf r7;
};

Holder* bnet_SessionValidateResult_ctor(Holder* self) {
    self->r0.Init();
    self->r1.Init();
    self->r2.Init();
    self->r3.Init();
    self->t.Init();
    self->r4.Init();
    self->r5.Init();
    self->r6.Init();
    self->r7.Init();
    return self;
}
}   // namespace ns_bnet_SessionValidateResult_ctor

// @f4 0x14265f880
namespace ns_bnet_SessionValidateResult_dtor {
struct SessionExternalAccountInfo; // src: PDB 1.10.155

struct SessionValidateResult // src: PDB 1.10.155
{
    SessionExternalAccountInfo* field_0;
    char pad_8[0x40];
    SessionExternalAccountInfo* field_48;
    char pad_50[0x40];
    SessionExternalAccountInfo* field_90;
    char pad_98[0x58];
    SessionExternalAccountInfo* field_f0;
    char pad_f8[0x78];
};

void __fastcall bnet_SessionExternalAccountInfo_dtor(SessionExternalAccountInfo* self); // src: PDB 1.10.155
extern "C" unsigned __int64 bnet_impl_detail_ToValue_ctor_helper;

void __fastcall bnet_SessionValidateResult_dtor(SessionValidateResult* self) // src: PDB 1.10.155
{
    bnet_SessionExternalAccountInfo_dtor((SessionExternalAccountInfo*)((char*)self + 0x170));

    if (self->field_f0 != nullptr)
    {
        ((void(*)(void*))*&bnet_impl_detail_ToValue_ctor_helper)(self->field_f0);
        self->field_f0 = nullptr;
        *((unsigned __int64*)((char*)&self->field_f0 + 8)) = 0;
        *((unsigned __int64*)((char*)&self->field_f0 + 16)) = 0;
    }
    if (self->field_90 != nullptr)
    {
        ((void(*)(void*))*&bnet_impl_detail_ToValue_ctor_helper)(self->field_90);
        self->field_90 = nullptr;
        *((unsigned __int64*)((char*)&self->field_90 + 8)) = 0;
        *((unsigned __int64*)((char*)&self->field_90 + 16)) = 0;
    }
    if (self->field_48 != nullptr)
    {
        ((void(*)(void*))*&bnet_impl_detail_ToValue_ctor_helper)(self->field_48);
        self->field_48 = nullptr;
        *((unsigned __int64*)((char*)&self->field_48 + 8)) = 0;
        *((unsigned __int64*)((char*)&self->field_48 + 16)) = 0;
    }
    if (self->field_0 != nullptr)
    {
        ((void(*)(void*))*&bnet_impl_detail_ToValue_ctor_helper)(self->field_0);
        self->field_0 = nullptr;
        *((unsigned __int64*)((char*)&self->field_0 + 8)) = 0;
        *((unsigned __int64*)((char*)&self->field_0 + 16)) = 0;
    }
}
}   // namespace ns_bnet_SessionValidateResult_dtor
