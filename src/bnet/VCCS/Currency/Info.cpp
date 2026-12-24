// Functions of bnet/VCCS/Currency/Info in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <algorithm>
#include <cstring>
#include <memory>
#include <type_traits>
#include <vector>

// @f4 0x1426121d0
namespace ns_bnet_VCCS_Currency_Info_dtor {
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper_address)(uint64_t);

void bnet_VCCS_Currency_Info_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value131 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0x68) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x78) = static_cast<uint64_t>(0);
    }
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value421 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value421);
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x40) = static_cast<uint64_t>(0);
    }
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value691 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value691);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
}
}   // namespace ns_bnet_VCCS_Currency_Info_dtor

// @f4 0x1426908b0
namespace ns_bnet_VCCS_Currency_Info_operator_assign {
// src: shared symbol map (DynFixedString_1426123e0: a fixed 16-byte buffer that moves to a heap vector when it
// grows past it)
class DynFixedString_1426123e0
{
public:
    DynFixedString_1426123e0& operator=(const DynFixedString_1426123e0& rhs)
    {
        uiLength = 0;
        cBuffer[0] = 0;
        kHeap.clear();
        Append(rhs.GetString(), rhs.uiLength);
        return *this;
    }

    void Append(const char* str, size_t len);
    const char* GetString() const { return kHeap.capacity() != 0 ? &kHeap[0] : cBuffer; }

    std::vector<char> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;          // +18
    char cBuffer[16];         // +20
};

class DynFixedString_142612520;
void bnet_impl_detail_FixedString_Append_29(DynFixedString_142612520* str, const char* text, size_t len);   // Append

// src: reasoned name, after its Append (bnet_impl_detail_FixedString_Append_29): the same string with an 80-byte buffer
class DynFixedString_142612520
{
public:
    DynFixedString_142612520& operator=(const DynFixedString_142612520& rhs)
    {
        uiLength = 0;
        cBuffer[0] = 0;
        kHeap.clear();
        size_t len = rhs.uiLength;
        bnet_impl_detail_FixedString_Append_29(this, rhs.GetString(), len);
        return *this;
    }

    const char* GetString() const { return kHeap.capacity() != 0 ? &kHeap[0] : cBuffer; }

    std::vector<char> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;          // +18
    char cBuffer[80];         // +20
};

// src: reasoned name: a record of two short strings, a number and a longer string (its copy constructor is
// 0x142611f30)
struct StringRecord
{
    StringRecord& operator=(const StringRecord& rhs);

    DynFixedString_1426123e0 kFirst;    // +00
    DynFixedString_1426123e0 kSecond;   // +30
    int iValue;                         // +60
    DynFixedString_142612520 kThird;    // +68
};

// src: reasoned (member-wise copy assignment)
StringRecord& StringRecord::operator=(const StringRecord& rhs)
{
    kFirst = rhs.kFirst;
    kSecond = rhs.kSecond;
    iValue = rhs.iValue;
    kThird = rhs.kThird;
    return *this;
}
}   // namespace ns_bnet_VCCS_Currency_Info_operator_assign
