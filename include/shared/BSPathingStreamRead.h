#pragma once
#include "f4_common.h"

class BSFixedString;
// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
class BSPathingStreamRead {
public:
    virtual bool DoRead(bool &);
    virtual bool DoRead(char &);
    virtual bool DoRead(unsigned char &);
    virtual bool DoRead(short &);
    virtual bool DoRead(unsigned short &);
    virtual bool DoRead(int &);
    virtual bool DoRead(unsigned int &);
    virtual bool DoRead(__int64 &);
    virtual bool DoRead(unsigned __int64 &);
    virtual bool DoRead(float &);
    virtual bool DoRead(BSFixedString &);
    virtual bool DoReadNumericID(unsigned int &);
    virtual bool DoReadNumericID(unsigned int &, bool &);
    virtual bool DoReadPathingRequest(void *);   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> &
    virtual bool DoReadPathingSolution(void *);   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount> &
    virtual bool DoReadPlayIdleResult(void *);   // BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount> &
    virtual ~BSPathingStreamRead();
    virtual unsigned int GetType() const;
    virtual unsigned int GetStaticDataVersionNumber() const;
    virtual unsigned int GetDynamicDataVersionNumber() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool ReadNumericID(unsigned int &, bool &);
    bool ReadNumericID(unsigned int &);
};
