// Scaleform::GFx::FileOpenerBase: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_State.h"

namespace Scaleform { class File; class Log; }

namespace Scaleform { namespace GFx {
class FileOpenerBase : public Scaleform::GFx::State
{
public:
    virtual ~FileOpenerBase();
    virtual Scaleform::File *OpenFile(const char *, int, int);
    virtual __int64 GetFileModifyTime(const char *);
    virtual Scaleform::File *OpenFileEx(const char *, Scaleform::Log *, int, int);
};
}}   // namespace Scaleform::GFx
