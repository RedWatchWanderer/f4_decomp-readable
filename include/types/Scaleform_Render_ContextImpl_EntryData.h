// Scaleform::Render::ContextImpl::EntryData: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace Render { class LinearHeap; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class Entry; }}}

namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData
{
public:
    // src: PC_PDB_2019
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text,
    };

    virtual ~EntryData();
    virtual Scaleform::Render::ContextImpl::EntryData *ConstructCopy(Scaleform::Render::LinearHeap &) const;
    virtual void CopyTo(void *) const;
    virtual void ReleaseNodes() const;
    virtual void Destroy();
    virtual bool PropagateUp(Scaleform::Render::ContextImpl::Entry *) const;
};
}}}   // namespace Scaleform::Render::ContextImpl
