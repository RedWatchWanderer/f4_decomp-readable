// IErrorInfo: struct
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/IUnknown.h"

struct _GUID;

struct IErrorInfo : public IUnknown
{
    virtual int GetGUID(_GUID *);
    virtual int GetSource(wchar_t **);
    virtual int GetDescription(wchar_t **);
    virtual int GetHelpFile(wchar_t **);
    virtual int GetHelpContext(unsigned long *);
};
