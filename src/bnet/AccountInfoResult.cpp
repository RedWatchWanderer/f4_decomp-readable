// Functions of bnet/AccountInfoResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x142660710
namespace bnet
{
struct AccountInfoResult
{
    uint64_t m_buId_m_dynamicBuffer__Myfirst; // +0x0
    uint64_t m_buId_m_dynamicBuffer__Mylast; // +0x8
    uint64_t m_buId_m_dynamicBuffer__Myend; // +0x10
    char pad18[0x30];
    uint64_t m_userName_m_dynamicBuffer__Myfirst; // +0x48
    uint64_t m_userName_m_dynamicBuffer__Mylast; // +0x50
    uint64_t m_userName_m_dynamicBuffer__Myend; // +0x58
    char pad60[0x48];
    uint64_t m_email_m_dynamicBuffer__Myfirst; // +0xA8
    uint64_t m_email_m_dynamicBuffer__Mylast; // +0xB0
    uint64_t m_email_m_dynamicBuffer__Myend; // +0xB8
};
}

extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper)(uint64_t);

void bnet_AccountInfoResult_dtor(uint64_t arg1)
{
    bnet::AccountInfoResult* pAccountInfoResult = reinterpret_cast<bnet::AccountInfoResult*>(arg1);
    const uint64_t value131 = pAccountInfoResult->m_email_m_dynamicBuffer__Myfirst;
    if (value131 != 0) {
        bnet_impl_detail_ToValue_ctor_helper(value131);
        pAccountInfoResult->m_email_m_dynamicBuffer__Myfirst = static_cast<uint64_t>(0);
        pAccountInfoResult->m_email_m_dynamicBuffer__Mylast = static_cast<uint64_t>(0);
        pAccountInfoResult->m_email_m_dynamicBuffer__Myend = static_cast<uint64_t>(0);
    }
    const uint64_t value541 = pAccountInfoResult->m_userName_m_dynamicBuffer__Myfirst;
    if (value541 != 0) {
        bnet_impl_detail_ToValue_ctor_helper(value541);
        pAccountInfoResult->m_userName_m_dynamicBuffer__Myfirst = static_cast<uint64_t>(0);
        pAccountInfoResult->m_userName_m_dynamicBuffer__Mylast = static_cast<uint64_t>(0);
        pAccountInfoResult->m_userName_m_dynamicBuffer__Myend = static_cast<uint64_t>(0);
    }
    const uint64_t value811 = pAccountInfoResult->m_buId_m_dynamicBuffer__Myfirst;
    if (value811 != 0) {
        bnet_impl_detail_ToValue_ctor_helper(value811);
        pAccountInfoResult->m_buId_m_dynamicBuffer__Myfirst = static_cast<uint64_t>(0);
        pAccountInfoResult->m_buId_m_dynamicBuffer__Mylast = static_cast<uint64_t>(0);
        pAccountInfoResult->m_buId_m_dynamicBuffer__Myend = static_cast<uint64_t>(0);
    }
}
