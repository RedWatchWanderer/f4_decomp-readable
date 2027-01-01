#pragma once
// User-generated content: authors and their reading from JSON
// (src: PC_PDB_2019: types and names of the members, methods).
#include "shared/bnet_json.h"

namespace bnet {
class UgcAuthor
{
public:
    UgcAuthor() {}
    UgcAuthor(UgcAuthor&& aOther);
    UgcAuthor(const UgcAuthor& arOther);

    const char* GetId() const { return m_id.c_str(); }
    _impl::FixedString<40, true, true, _impl::StdAllocator<char> >& GetRefId() { return m_id; }

private:
    _impl::FixedString<40, true, true, _impl::StdAllocator<char> > m_id;    // 0x00
};

class UgcConverter
{
public:
    typedef _impl::FixedString<512, false, false, _impl::StdAllocator<char> > ErrorText;

    static void ConvertAuthorArray(const ElementNode* apNode, _impl::FixedVector<UgcAuthor, 20, true, _impl::StdAllocator<UgcAuthor> >& arAuthors,
        BNetError& arError, ErrorText& arErrorText);
};
}   // namespace bnet
