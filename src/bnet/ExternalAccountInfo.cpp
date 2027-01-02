// Functions of bnet/ExternalAccountInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <memory>
#include <new>

// @f4 0x1426c6b00
struct Object;

struct Object
{
    void* m_username_m_dynamicBuffer__Myfirst; // +0x0
    void* m_username_m_dynamicBuffer__Mylast; // +0x8
    void* m_username_m_dynamicBuffer__Myend; // +0x10
    void* m_username_m_length; // +0x18
    unsigned char m_username_m_buffer_0; // +0x20
    uint8_t pad21[0x1f];
    void* m_externalId_m_dynamicBuffer__Myfirst; // +0x40
    void* m_externalId_m_dynamicBuffer__Mylast; // +0x48
    void* m_externalId_m_dynamicBuffer__Myend; // +0x50
    void* m_externalId_m_length; // +0x58
    unsigned char m_externalId_m_buffer_0; // +0x60
    uint8_t pad61[0x1f];
    void* m_secondaryId_m_dynamicBuffer__Myfirst; // +0x80
    void* m_secondaryId_m_dynamicBuffer__Mylast; // +0x88
    void* m_secondaryId_m_dynamicBuffer__Myend; // +0x90
    void* m_secondaryId_m_length; // +0x98
    unsigned char m_secondaryId_m_buffer_0; // +0xa0
    uint8_t pada1[0x1f];
    void* m_email_m_dynamicBuffer__Myfirst; // +0xc0
    void* m_email_m_dynamicBuffer__Mylast; // +0xc8
    void* m_email_m_dynamicBuffer__Myend; // +0xd0
    void* m_email_m_length; // +0xd8
    unsigned char m_email_m_buffer_0; // +0xe0
    uint8_t pade1[0x23];
    unsigned char m_country_m_hasData; // +0x104
};


Object* bnet_ExternalAccountInfo_ctor(Object* apArg1)
{
    apArg1->m_username_m_dynamicBuffer__Myfirst = 0;
    (&apArg1->m_username_m_dynamicBuffer__Mylast)[0] = 0;
    apArg1->m_username_m_dynamicBuffer__Myend = 0;
    apArg1->m_username_m_length = 0;
    (&apArg1->m_username_m_buffer_0)[0] = 0;
    (&apArg1->m_username_m_dynamicBuffer__Mylast)[0] = apArg1->m_username_m_dynamicBuffer__Myfirst;
    apArg1->m_externalId_m_dynamicBuffer__Myfirst = 0;
    (&apArg1->m_externalId_m_dynamicBuffer__Mylast)[0] = 0;
    apArg1->m_externalId_m_dynamicBuffer__Myend = 0;
    apArg1->m_externalId_m_length = 0;
    (&apArg1->m_externalId_m_buffer_0)[0] = 0;
    (&apArg1->m_externalId_m_dynamicBuffer__Mylast)[0] = apArg1->m_externalId_m_dynamicBuffer__Myfirst;
    apArg1->m_secondaryId_m_dynamicBuffer__Myfirst = 0;
    (&apArg1->m_secondaryId_m_dynamicBuffer__Mylast)[0] = 0;
    apArg1->m_secondaryId_m_dynamicBuffer__Myend = 0;
    apArg1->m_secondaryId_m_length = 0;
    (&apArg1->m_secondaryId_m_buffer_0)[0] = 0;
    (&apArg1->m_secondaryId_m_dynamicBuffer__Mylast)[0] = apArg1->m_secondaryId_m_dynamicBuffer__Myfirst;
    apArg1->m_email_m_dynamicBuffer__Myfirst = 0;
    (&apArg1->m_email_m_dynamicBuffer__Mylast)[0] = 0;
    apArg1->m_email_m_dynamicBuffer__Myend = 0;
    apArg1->m_email_m_length = 0;
    (&apArg1->m_email_m_buffer_0)[0] = 0;
    (&apArg1->m_email_m_dynamicBuffer__Mylast)[0] = apArg1->m_email_m_dynamicBuffer__Myfirst;
    apArg1->m_country_m_hasData = 0;
    return apArg1;
}

// @f4 0x1426c6c90
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    void* m_username_m_dynamicBuffer__Myfirst;
    void* m_username_m_dynamicBuffer__Mylast;
    void* m_username_m_dynamicBuffer__Myend;
    uint8_t unk18[0x28];
    void* m_externalId_m_dynamicBuffer__Myfirst;
    void* m_externalId_m_dynamicBuffer__Mylast;
    void* m_externalId_m_dynamicBuffer__Myend;
    uint8_t unk58[0x28];
    void* m_secondaryId_m_dynamicBuffer__Myfirst;
    void* m_secondaryId_m_dynamicBuffer__Mylast;
    void* m_secondaryId_m_dynamicBuffer__Myend;
    uint8_t unk98[0x28];
    void* m_email_m_dynamicBuffer__Myfirst;
    void* m_email_m_dynamicBuffer__Mylast;
    void* m_email_m_dynamicBuffer__Myend;
    uint8_t unk_d8[0x2c];
    uint8_t m_country_m_hasData;
};

extern "C" void bnet_ExternalAccountInfo_dtor(Cls* self)
{
    if (self->m_country_m_hasData != 0) {
        self->m_country_m_hasData = 0;
    }
    if (self->m_email_m_dynamicBuffer__Myfirst != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->m_email_m_dynamicBuffer__Myfirst);
        self->m_email_m_dynamicBuffer__Myfirst = nullptr;
        self->m_email_m_dynamicBuffer__Mylast = nullptr;
        self->m_email_m_dynamicBuffer__Myend = nullptr;
    }
    if (self->m_secondaryId_m_dynamicBuffer__Myfirst != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->m_secondaryId_m_dynamicBuffer__Myfirst);
        self->m_secondaryId_m_dynamicBuffer__Myfirst = nullptr;
        self->m_secondaryId_m_dynamicBuffer__Mylast = nullptr;
        self->m_secondaryId_m_dynamicBuffer__Myend = nullptr;
    }
    if (self->m_externalId_m_dynamicBuffer__Myfirst != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->m_externalId_m_dynamicBuffer__Myfirst);
        self->m_externalId_m_dynamicBuffer__Myfirst = nullptr;
        self->m_externalId_m_dynamicBuffer__Mylast = nullptr;
        self->m_externalId_m_dynamicBuffer__Myend = nullptr;
    }
    if (self->m_username_m_dynamicBuffer__Myfirst != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->m_username_m_dynamicBuffer__Myfirst);
        self->m_username_m_dynamicBuffer__Myfirst = nullptr;
        self->m_username_m_dynamicBuffer__Mylast = nullptr;
        self->m_username_m_dynamicBuffer__Myend = nullptr;
    }
}
