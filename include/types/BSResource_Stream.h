// BSResource::Stream: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/BSResource_StreamBase.h"

class BSEventFlag;
class BSFixedString;

namespace BSResource {
class Stream : public BSResource::StreamBase
{
public:
    virtual ~Stream();
    virtual void DoClone(void *) const;   // BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> &
    virtual int DoRead(void *, unsigned __int64, unsigned __int64 &) const;
    virtual int DoReadAt(void *, unsigned __int64, unsigned __int64, unsigned __int64 &) const;
    virtual int DoWrite(const void *, unsigned __int64, unsigned __int64 &) const;
    virtual int DoSeek(__int64, int, unsigned __int64 &) const;
    virtual int DoSetEndOfStream();
    virtual int DoPrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const;
    virtual int DoStartTaggedPrioritizedRead(void *, unsigned __int64, unsigned __int64, unsigned int, volatile unsigned int *, unsigned int &, BSEventFlag *) const;
    virtual int DoWaitTags(volatile unsigned int *, unsigned int, BSEventFlag *) const;
    virtual int DoPrefetchAll(unsigned int) const;
    virtual bool DoGetName(BSFixedString &) const;
    virtual int DoCreateAsync(void *) const;   // BSTSmartPointer<BSResource::AsyncStream,BSTSmartPointerIntrusiveRefCount> &
    virtual bool DoQTaggedPrioritizedReadSupported() const;
    virtual int DoCreateOp(void *, const char *) const;   // BSTSmartPointer<BSResource::ICacheDriveOp,BSTSmartPointerIntrusiveRefCount> &
    virtual bool DoGetIsFromArchive() const;
};
}   // namespace BSResource
