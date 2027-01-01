// Scaleform::Render::Text::DocView: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace Render { namespace Text { class Paragraph; }}}

namespace Scaleform { namespace Render { namespace Text {
class DocView
{
public:
    // src: PC_PDB_2019
    enum UseType
    {
        UseInternally,
        UseExternally,
    };

    virtual ~DocView();
    virtual void OnDocumentChanged(unsigned int);
    virtual void OnDocumentParagraphRemoving(const Scaleform::Render::Text::Paragraph &);
};
}}}   // namespace Scaleform::Render::Text
