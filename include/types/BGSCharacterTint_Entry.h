// BGSCharacterTint::Entry: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace BGSCharacterTint { namespace Template { class Entry; }}
namespace BSStreamer { class ScrapStreamer; }

namespace BGSCharacterTint {
class Entry
{
public:
    virtual ~Entry();
    virtual bool GetIsIdentical(const BGSCharacterTint::Entry &) const;
    virtual void CopyData(const BGSCharacterTint::Entry &);
    virtual void SetFromTemplateDefault(const BGSCharacterTint::Template::Entry &);
    virtual bool GetMatchesTemplateDefault(const BGSCharacterTint::Template::Entry &) const;
    virtual int GetType() const;
    virtual void LoadFromImpl(const BSStreamer::ScrapStreamer &);
};
}   // namespace BGSCharacterTint
