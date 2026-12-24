// Functions of bnet/VCCS/Currency/Info in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <utility>
#include <memory>
#include <vector>

// @f4 0x142611f30
namespace ns_bnet_VCCS_Currency_Info_ctor {
// src: shared symbol map (DynFixedString_1426123e0: a fixed 16-byte buffer that moves to a heap vector when it
// grows past it)
class DynFixedString_1426123e0
{
public:
    DynFixedString_1426123e0(const DynFixedString_1426123e0& rhs) :
        uiLength(0)
    {
        cBuffer[0] = 0;
        kHeap.clear();
        Append(rhs.GetString(), rhs.uiLength);
    }
    ~DynFixedString_1426123e0();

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
    DynFixedString_142612520(const DynFixedString_142612520& rhs) :
        uiLength(0)
    {
        cBuffer[0] = 0;
        kHeap.clear();
        size_t len = rhs.uiLength;
        bnet_impl_detail_FixedString_Append_29(this, rhs.GetString(), len);
    }
    ~DynFixedString_142612520();

    const char* GetString() const { return kHeap.capacity() != 0 ? &kHeap[0] : cBuffer; }

    std::vector<char> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;          // +18
    char cBuffer[80];         // +20
};

// src: reasoned name: a record of two short strings, a number and a longer string, held in an optional
// (callers copy it only when the flag after it is set)
struct StringRecord
{
    StringRecord(const StringRecord& rhs);

    DynFixedString_1426123e0 kFirst;    // +00
    DynFixedString_1426123e0 kSecond;   // +30
    int iValue;                         // +60
    DynFixedString_142612520 kThird;    // +68
};

StringRecord::StringRecord(const StringRecord& rhs) :
    kFirst(rhs.kFirst), kSecond(rhs.kSecond), iValue(rhs.iValue), kThird(rhs.kThird)
{
}
}   // namespace ns_bnet_VCCS_Currency_Info_ctor
