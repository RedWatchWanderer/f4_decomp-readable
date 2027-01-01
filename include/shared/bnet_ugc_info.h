#pragma once
// What the library is told about content that is to be created or searched for
// (src: PC_PDB_2019: bases, members, methods; of the methods, those that the source uses).
#include "shared/bnet_types.h"

namespace bnet {
enum class Platform;

const char* PlatformEnumToString(Platform aPlatform);

class UgcType
{
public:
    enum class Sort;
    enum class Order;
};

class UgcCreationInfo
{
    typedef _impl::StdAllocator<char> Alloc;    // name guessed

public:
    UgcCreationInfo(const char* apTitle, const char* apDescription, Platform aPlatform);

    void AddCategory(const char* apCategory);
    void SetProductName(const char* apProductName)
    {
        m_productNameSet = true;
        m_productName = apProductName;
    }
    void SetCreationClubContent(bool abIsCreationClubContent) { m_cc_isCreationClubContent = abIsCreationClubContent; }
    void SetCreationClubAuthorEmail(const char* apAuthorEmail) { m_cc_authorEmail = apAuthorEmail; }
    void SetIsBundle(bool abIsBundle) { m_isBundle = abIsBundle; }

private:
    _impl::FixedString<128, true, true, Alloc> m_title;                   // 0x0000
    _impl::FixedString<512, true, false, Alloc> m_description;            // 0x00a0
    bool m_notesSet;                                                      // 0x02c0
    _impl::FixedString<256, true, true, Alloc> m_notes;                   // 0x02c8
    _impl::FixedVector<_impl::FixedString<64, true, true, Alloc>, 40, true, _impl::StdAllocator<_impl::FixedString<64, true, true, Alloc> > >
        m_categories;                                                     // 0x03e8
    bool m_langSet;                                                       // 0x1308
    _impl::FixedString<50, true, true, Alloc> m_lang;                     // 0x1310
    bool m_productNameSet;                                                // 0x1368
    _impl::FixedString<128, true, true, Alloc> m_productName;             // 0x1370
    _impl::FixedVector<Platform, 10, true, _impl::StdAllocator<Platform> > m_platforms;    // 0x1410
    _impl::FixedVector<_impl::FixedString<10, true, true, Alloc>, 16, true, _impl::StdAllocator<_impl::FixedString<10, true, true, Alloc> > >
        m_requiredMods;                                                   // 0x1458
    _impl::FixedVector<_impl::FixedString<32, true, true, Alloc>, 16, true, _impl::StdAllocator<_impl::FixedString<32, true, true, Alloc> > >
        m_requiredDlcs;                                                   // 0x1778
    Optional<bool, true> m_wip;                                           // 0x1b98
    Optional<bool, true> m_cc_isCreationClubContent;                      // 0x1b9a
    Optional<bool, true> m_isBundle;                                      // 0x1b9c
    _impl::FixedString<96, true, true, Alloc> m_cc_authorEmail;           // 0x1ba0
};

namespace _detail {
class UgcFilterInfo
{
    typedef _impl::StdAllocator<char> Alloc;    // name guessed

public:
    UgcFilterInfo();

    void SetPlatform(Platform aPlatform) { m_platform = PlatformEnumToString(aPlatform); }
    void SetProduct(const char* apProduct) { m_product = apProduct; }
    void SetCreationClubContent(bool abCreationClubContent) { m_creationClubContent = abCreationClubContent; }

protected:
    ~UgcFilterInfo();

private:
    static const size_t SEARCH_TEXT_SIZE = 256;    // value from the type of the member

    _impl::FixedString<SEARCH_TEXT_SIZE, true, true, Alloc> m_searchText;    // 0x0000
    _impl::FixedVector<_impl::FixedString<64, true, true, Alloc>, 40, true, _impl::StdAllocator<_impl::FixedString<64, true, true, Alloc> > >
        m_categories;                                                     // 0x0120
    _impl::FixedString<128, true, true, Alloc> m_contentName;             // 0x1040
    _impl::FixedString<128, true, true, Alloc> m_franchise;               // 0x10e0
    _impl::FixedString<10, true, true, Alloc> m_platform;                 // 0x1180
    _impl::FixedString<128, true, true, Alloc> m_product;                 // 0x11b0
    Optional<bool, true> m_creationClubContent;                           // 0x1250
    Optional<bool, true> m_creationClubStudioMods;                        // 0x1252
};

class UgcAuthorFilterInfo
{
public:
    UgcAuthorFilterInfo() {}

protected:
    ~UgcAuthorFilterInfo() {}

private:
    _impl::FixedString<64, true, true, _impl::StdAllocator<char> > m_authorName;    // 0x00
};

class UgcPageFilterInfo
{
public:
    UgcPageFilterInfo(UgcType::Sort aSort, UgcType::Order aOrder, int aPage, int aResultCount)
        : m_sort(aSort), m_order(aOrder), m_page(aPage), m_resultCount(aResultCount)
    {
    }

protected:
    ~UgcPageFilterInfo() {}

private:
    UgcType::Sort m_sort;      // 0x0
    UgcType::Order m_order;    // 0x4
    int m_page;                // 0x8
    int m_resultCount;         // 0xc
};
}

class UgcBrowseInfo : public _detail::UgcFilterInfo, public _detail::UgcAuthorFilterInfo, public _detail::UgcPageFilterInfo
{
public:
    UgcBrowseInfo(UgcType::Sort aSort, UgcType::Order aOrder, int aPage, int aResultCount)
        : UgcPageFilterInfo(aSort, aOrder, aPage, aResultCount)
    {
    }
};
}   // namespace bnet
