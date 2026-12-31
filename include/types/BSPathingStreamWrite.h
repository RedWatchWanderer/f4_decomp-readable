// BSPathingStreamWrite: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSFixedString;

class BSPathingStreamWrite
{
public:
    virtual bool DoWrite(bool);
    virtual bool DoWrite(char);
    virtual bool DoWrite(unsigned char);
    virtual bool DoWrite(short);
    virtual bool DoWrite(unsigned short);
    virtual bool DoWrite(int);
    virtual bool DoWrite(unsigned int);
    virtual bool DoWrite(__int64);
    virtual bool DoWrite(unsigned __int64);
    virtual bool DoWrite(float);
    virtual bool DoWrite(const BSFixedString &);
    virtual bool DoWriteNumericID(unsigned int);
    virtual bool DoWritePathingRequest(void *);   // const BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> &
    virtual bool DoWritePathingSolution(void *);   // const BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount> &
    virtual bool DoWritePlayIdleResult(void *);   // const BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount> &
    virtual ~BSPathingStreamWrite();
    virtual unsigned int GetType() const;
    bool WriteNumericID(unsigned int);
};   // 0x8
