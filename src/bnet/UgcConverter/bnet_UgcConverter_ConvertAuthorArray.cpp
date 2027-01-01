#include "shared/bnet_ugc.h"

// Adds the names of the "users" array to the authors.
// src: PC_PDB_2019 0x1426acf80
void bnet::UgcConverter::ConvertAuthorArray(const ElementNode* apNode,
    _impl::FixedVector<UgcAuthor, 20, true, _impl::StdAllocator<UgcAuthor> >& arAuthors, BNetError& arError, ErrorText& arErrorText)
{
    arError = BNetError::DataNotFound;
    _impl::FixedVector<JsonSubString, 40, true, _impl::StdAllocator<JsonSubString> > names;
    if (apNode->GetSubStringArray("users", names) != ElementNode::Success)
    {
        arErrorText = "Author array converter: \"users\" not found in Json";
        return;
    }

    arError = BNetError::Success;
    arAuthors.reserve(arAuthors.size() + names.size());
    for (const JsonSubString* name = names.begin(), *end = names.end(); name != end; ++name)
    {
        arAuthors.push_back(UgcAuthor());
        name->CopyTo(arAuthors.back().GetRefId());
        if (arError != BNetError::Success)
            break;
    }
}
