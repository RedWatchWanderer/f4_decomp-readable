// Functions of bnet/VCCS/Wallet/Balance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <intrin.h>

// @f4 0x142685150
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* m_currencyExternalId_m_dynamicBuffer__Myfirst;
    void* m_currencyExternalId_m_dynamicBuffer__Mylast;
    void* m_currencyExternalId_m_dynamicBuffer__Myend;
};

void bnet_VCCS_Wallet_Balance_dtor(Object* apArg1)
{
    void* ptr = apArg1->m_currencyExternalId_m_dynamicBuffer__Myfirst;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->m_currencyExternalId_m_dynamicBuffer__Myfirst = nullptr;
        apArg1->m_currencyExternalId_m_dynamicBuffer__Mylast = nullptr;
        apArg1->m_currencyExternalId_m_dynamicBuffer__Myend = nullptr;
    }
}
