// BSResource::Location: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace BSResource { struct Info; class LocationTraverser; }

namespace BSResource {
class Location
{
public:
    virtual ~Location();
    virtual int DoMount();
    virtual void DoUnmount();
    virtual int DoCreateStream(const char *, void *, BSResource::Location *&, bool, BSResource::LocationTraverser *);   // BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> &
    virtual int DoCreateAsyncStream(const char *, void *, BSResource::Location *&, bool, BSResource::LocationTraverser *);   // BSTSmartPointer<BSResource::AsyncStream,BSTSmartPointerIntrusiveRefCount> &
    virtual int DoTraversePrefix(const char *, BSResource::LocationTraverser &);
    virtual int DoGetInfo(const char *, BSResource::Info &, BSResource::LocationTraverser *);
    virtual int DoGetInfo(const char *, BSResource::Info &, BSResource::Location *&);
    virtual int DoDelete(const char *);
    virtual const char *DoGetName() const;
    virtual unsigned int DoQBufferHint() const;
    virtual unsigned int DoGetMinimumAsyncPacketSize() const;
};
}   // namespace BSResource
