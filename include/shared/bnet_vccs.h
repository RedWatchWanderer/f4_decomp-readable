#pragma once
// The prices of the shop (src: PC_PDB_2019: types and names of the members).
#include "shared/bnet_types.h"
#include <chrono>

namespace bnet {
namespace VCCS {
class AssociatedMedia
{
public:
    enum class Id : unsigned int;

private:
    Id m_id;                                                                          // 0x000
    _impl::FixedString<200, true, true, _impl::StdAllocator<char> > m_tag;            // 0x008
    _impl::FixedString<1000, true, false, _impl::StdAllocator<char> > m_url;          // 0x0f0
};

class Currency
{
public:
    enum class Id : unsigned int;

    class Info
    {
    private:
        _impl::FixedString<16, true, false, _impl::StdAllocator<char> > m_currency;             // 0x00
        _impl::FixedString<16, true, false, _impl::StdAllocator<char> > m_currencyType;         // 0x30
        Id m_currencyId;                                                                        // 0x60
        _impl::FixedString<80, true, true, _impl::StdAllocator<char> > m_currencyExternalId;    // 0x68
    };
};

class Price
{
public:
    enum class Id : unsigned int;

    Price();
    Price(const Price& arOther);
    Price& operator=(const Price& arOther);

private:
    Id m_id;                                                                                                 // 0x000
    unsigned __int64 m_amount;                                                                               // 0x008
    unsigned __int64 m_originalAmount;                                                                       // 0x010
    bool m_isOnSale;                                                                                         // 0x018
    _impl::FixedString<200, true, true, _impl::StdAllocator<char> > m_tag;                                   // 0x020
    std::chrono::system_clock::time_point m_startTime;                                                       // 0x108
    std::chrono::system_clock::time_point m_endTime;                                                         // 0x110
    _impl::FixedVector<AssociatedMedia, 1, true, _impl::StdAllocator<AssociatedMedia> > m_media;             // 0x118
    Optional<Currency::Info, true> m_currencyInfo;                                                           // 0x630
};
}   // namespace VCCS
}   // namespace bnet
