// BSPathingStreamRead: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPathingStream.h"
#include "BSTSmartPointer.h"

class BSFixedString;
class BSPathingRequest;
class BSPathingSolution;
class IMovementPlayIdleResult;

class BSPathingStreamRead
{
public:
    virtual bool DoRead(bool &) = 0;
    virtual bool DoRead(char &) = 0;
    virtual bool DoRead(unsigned char &) = 0;
    virtual bool DoRead(short &) = 0;
    virtual bool DoRead(unsigned short &) = 0;
    virtual bool DoRead(int &) = 0;
    virtual bool DoRead(unsigned int &) = 0;
    virtual bool DoRead(__int64 &) = 0;
    virtual bool DoRead(unsigned __int64 &) = 0;
    virtual bool DoRead(float &) = 0;
    virtual bool DoRead(BSFixedString &) = 0;
    virtual bool DoReadNumericID(unsigned int &) = 0;
    virtual bool DoReadNumericID(unsigned int &, bool &) = 0;
private:
    virtual bool DoReadPathingRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &);
    virtual bool DoReadPathingSolution(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    virtual bool DoReadPlayIdleResult(BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> &);
public:
    BSPathingStreamRead();
    virtual ~BSPathingStreamRead();
    bool ReadNumericID(unsigned int &, bool &);
    bool ReadNumericID(unsigned int &);
    virtual unsigned int GetType() const = 0;
    virtual unsigned int GetStaticDataVersionNumber() const = 0;
    virtual unsigned int GetDynamicDataVersionNumber() const = 0;
public:
    template<class T> bool Read(T &arValue) { return BSPathingStream::Trait<T>::Read(*this, arValue); }
    template<class T> friend struct BSPathingStream::Trait;
};   // 0x8

inline bool BSPathingStream::Trait<BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>::Read(BSPathingStreamRead &arStream, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &arspValue)
{
    return arStream.DoReadPathingRequest(arspValue);
}
inline bool BSPathingStream::Trait<BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>>::Read(BSPathingStreamRead &arStream, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &arspValue)
{
    return arStream.DoReadPathingSolution(arspValue);
}
