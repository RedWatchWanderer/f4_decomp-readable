// Scaleform::RefCountBase<Scaleform::File,2>: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_2.h"
#include "types/Scaleform_RefCountImpl.h"

namespace Scaleform { class File; }

namespace Scaleform {
// An instance as the record shows it; the template itself has no header yet.
template<class T0, int V1> class RefCountBase;
template<>
class RefCountBase<Scaleform::File,2> : public Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,2>
{
public:
    // virtual functions of this class in vftable order
    virtual ~RefCountBase();
    RefCountBase();
};   // size 0x10
}

typedef Scaleform::RefCountBase<Scaleform::File,2> inst_Scaleform_RefCountBase_Scaleform_File_2;
static_assert(sizeof(inst_Scaleform_RefCountBase_Scaleform_File_2) == 0x10, "sizeof(inst_Scaleform_RefCountBase_Scaleform_File_2)");
