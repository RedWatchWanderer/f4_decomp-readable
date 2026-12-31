// BSResource::StreamBase: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace BSResource { struct Info; }

namespace BSResource {
class StreamBase
{
public:
    virtual ~StreamBase();
    virtual int DoOpen();
    virtual void DoClose();
    virtual unsigned __int64 DoGetKey() const;
    virtual int DoGetInfo(BSResource::Info &);
};
}   // namespace BSResource
