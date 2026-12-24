// Functions of bnet/AlgorithmUtil/MemberComparer in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <algorithm>
#include <stdarg.h>
#include <string.h>

// @f4 0x1425a7f90
namespace ns_bnet_impl_AlgorithmUtil_MemberComparer_operator_call_char_bnet_StringCountryPair {
struct bnet_impl_AlgorithmUtil_MemberComparer_operator_call_char_bnet_StringCountryPair_Key;
int32_t bnet_impl_StringUtil_Compare_char_char(bnet_impl_AlgorithmUtil_MemberComparer_operator_call_char_bnet_StringCountryPair_Key* a, bnet_impl_AlgorithmUtil_MemberComparer_operator_call_char_bnet_StringCountryPair_Key* b);

// Reasoned: compares a key with the key field (at the stored offset) of an item.
struct bnet_impl_AlgorithmUtil_MemberComparer_operator_call_char_bnet_StringCountryPair_Compare
{
    bool bnet_impl_AlgorithmUtil_MemberComparer_operator_call_char_bnet_StringCountryPair(bnet_impl_AlgorithmUtil_MemberComparer_operator_call_char_bnet_StringCountryPair_Key* const* key, const uint8_t* item) const;

    int32_t offset; // 0x00
};

bool bnet_impl_AlgorithmUtil_MemberComparer_operator_call_char_bnet_StringCountryPair_Compare::bnet_impl_AlgorithmUtil_MemberComparer_operator_call_char_bnet_StringCountryPair(bnet_impl_AlgorithmUtil_MemberComparer_operator_call_char_bnet_StringCountryPair_Key* const* key, const uint8_t* item) const
{
    return bnet_impl_StringUtil_Compare_char_char(*key, *(bnet_impl_AlgorithmUtil_MemberComparer_operator_call_char_bnet_StringCountryPair_Key* const*)(item + offset)) < 0;
}
}   // namespace ns_bnet_impl_AlgorithmUtil_MemberComparer_operator_call_char_bnet_StringCountryPair

// @f4 0x1425a7fb0
namespace ns_bnet_impl_AlgorithmUtil_MemberComparer_operator_call_bnet_StringCountryPair_char {
struct bnet_impl_AlgorithmUtil_MemberComparer_operator_call_bnet_StringCountryPair_char_Key;
int32_t bnet_impl_StringUtil_Compare_char_char(bnet_impl_AlgorithmUtil_MemberComparer_operator_call_bnet_StringCountryPair_char_Key* a, bnet_impl_AlgorithmUtil_MemberComparer_operator_call_bnet_StringCountryPair_char_Key* b);

// Reasoned: compares the key field (at the stored offset) of an item with a key.
struct bnet_impl_AlgorithmUtil_MemberComparer_operator_call_bnet_StringCountryPair_char_Compare
{
    bool bnet_impl_AlgorithmUtil_MemberComparer_operator_call_bnet_StringCountryPair_char(const uint8_t* item, bnet_impl_AlgorithmUtil_MemberComparer_operator_call_bnet_StringCountryPair_char_Key* const* key) const;

    int32_t offset; // 0x00
};

bool bnet_impl_AlgorithmUtil_MemberComparer_operator_call_bnet_StringCountryPair_char_Compare::bnet_impl_AlgorithmUtil_MemberComparer_operator_call_bnet_StringCountryPair_char(const uint8_t* item, bnet_impl_AlgorithmUtil_MemberComparer_operator_call_bnet_StringCountryPair_char_Key* const* key) const
{
    return bnet_impl_StringUtil_Compare_char_char(*(bnet_impl_AlgorithmUtil_MemberComparer_operator_call_bnet_StringCountryPair_char_Key* const*)(item + offset), *key) < 0;
}
}   // namespace ns_bnet_impl_AlgorithmUtil_MemberComparer_operator_call_bnet_StringCountryPair_char
