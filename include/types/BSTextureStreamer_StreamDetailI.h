// BSTextureStreamer::StreamDetailI: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace BSTextureStreamer {
class StreamDetailI
{
public:
    virtual ~StreamDetailI();
    virtual void SetAllocators(void *, void *);   // void *(*)(void *, unsigned int, unsigned int); void (*)(void *, void *)
    virtual void SetTotalOut(unsigned int);
    virtual void SetAvailableIn(unsigned int);
    virtual void SetAvailableOut(unsigned int);
    virtual bool InputAvailable() const;
    virtual void SetInputBuffer(void *);
    virtual bool InitStream();
    virtual void Uninitialize();
    virtual bool Reset();
    virtual unsigned __int64 GetTotalOut() const;
    virtual void SetOutputBuffer(void *);
    virtual bool Inflate();
};
}   // namespace BSTextureStreamer
