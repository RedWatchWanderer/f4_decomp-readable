// Scaleform::Render::ImageUpdateSync: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace Render { class Image; class ImageUpdate; }}

namespace Scaleform { namespace Render {
class ImageUpdateSync
{
public:
    virtual ~ImageUpdateSync();
    virtual void UpdateImage(Scaleform::Render::Image *);
    virtual void UpdateImage(Scaleform::Render::ImageUpdate *);
};
}}   // namespace Scaleform::Render
