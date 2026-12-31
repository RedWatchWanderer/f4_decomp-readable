// BSResource::ICacheDriveOp: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace BSResource { class CacheDrive; }

namespace BSResource {
class ICacheDriveOp
{
public:
    virtual ~ICacheDriveOp();
    virtual void OnValid(BSResource::CacheDrive &);
    virtual void OnInit(BSResource::CacheDrive &);
    virtual void OnPacketWrite(BSResource::CacheDrive &, unsigned __int64);
    virtual void OnComplete(BSResource::CacheDrive &);
    virtual void OnError(BSResource::CacheDrive &);
};
}   // namespace BSResource
