// Functions of bnet/UserProcessor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <string.h>
#include <windows.h>
#include <Windows.h>
#include <memory>
#include <new>
#include <intrin.h>

// @f4 0x142649e40
namespace ns_bnet_UserProcessor_SetUserSessionToken_bnet_Session_Token {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + 2000-char inline buffer. Neutral stand-in name: this
// instantiation's Append (bnet_impl_detail_FixedString_Append_15) is not in the symbol map.
class FixedString_142649e40
{
public:
    FixedString_142649e40& operator=(const FixedString_142649e40& that)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_data.clear();
        bnet_impl_detail_FixedString_Append_15(that.c_str(), that.length());
        return *this;
    }

private:
    void bnet_impl_detail_FixedString_Append_15(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[0x7d0];           // 0x20
};

struct Entry
{
    FixedString_142649e40 name;     // 0x000
    uint64_t value0;                // 0x7f0
    uint64_t value1;                // 0x7f8
};

struct Owner
{
    void bnet_UserProcessor_SetUserSessionToken_bnet_Session_Token(const Entry& entry);

    char pad[0x578];
    Entry m_entry;        // 0x578
};

void Owner::bnet_UserProcessor_SetUserSessionToken_bnet_Session_Token(const Entry& entry)
{
    m_entry = entry;
}
}   // namespace ns_bnet_UserProcessor_SetUserSessionToken_bnet_Session_Token
