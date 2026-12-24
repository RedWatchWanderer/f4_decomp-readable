// Functions of bnet/detail/FixedString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <string.h>
#include <windows.h>
#include <Windows.h>
#include <memory>
#include <new>
#include <intrin.h>

// @f4 0x142649610
namespace ns_bnet_impl_detail_FixedString_resize_8 {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + 48-char inline buffer.
// Neutral stand-in name: this instantiation is not in the symbol map.
class FixedWString
{
public:
    void bnet_impl_detail_FixedString_resize_8(size_t newLength);       // Resize

private:
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(size_t count);           // grows/reserves the heap storage

    std::vector<wchar_t> m_data;    // 0x00
    size_t m_length;                // 0x18
    wchar_t m_buffer[0x30];         // 0x20
};

void FixedWString::bnet_impl_detail_FixedString_resize_8(size_t newLength)
{
    if (m_data.capacity() > 0)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(newLength + 1);
    }
    else if (newLength > 0x30)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(newLength + 1);
        memcpy(&m_data[0], m_buffer, m_length + 1);
    }
    else if (newLength > m_length)
    {
        memset(&m_buffer[m_length], 0, newLength - m_length + 1);
    }
    else
    {
        m_buffer[newLength] = 0;
    }
    m_length = newLength;
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_8
