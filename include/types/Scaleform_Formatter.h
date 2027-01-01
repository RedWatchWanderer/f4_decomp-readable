// Scaleform::Formatter: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_FmtResource.h"

namespace Scaleform { class StringDataPtr; }

namespace Scaleform {
class Formatter : public Scaleform::FmtResource
{
public:
    // src: PC_PDB_2019
    enum ParentRef
    {
        prNone,
        prPrev,
        prNext,
        prPos,
    };

    virtual ~Formatter();
    virtual void Parse(const Scaleform::StringDataPtr &);
    virtual void Convert();
    virtual void *GetResult(void *) const;   // returns Scaleform::StringDataPtr
    virtual unsigned __int64 GetSize() const;
    virtual unsigned char GetRequirements() const;
    virtual void SetPrevStr(const Scaleform::StringDataPtr &);
    virtual void *GetPrevStr(void *) const;   // returns Scaleform::StringDataPtr
    virtual void SetNextStr(const Scaleform::StringDataPtr &);
    virtual void *GetNextStr(void *) const;   // returns Scaleform::StringDataPtr
    virtual int GetParentRef() const;
    virtual unsigned char GetParentPos() const;
    virtual void SetParent(const Scaleform::FmtResource &);
    virtual void SetParentRef(int);
    virtual void SetParentPos(unsigned char);
};
}   // namespace Scaleform
