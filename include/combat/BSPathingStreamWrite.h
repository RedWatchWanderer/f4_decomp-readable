// BSPathingStreamWrite: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPathingStream.h"
#include "BSTSmartPointer.h"

class BSFixedString;
class BSPathingRequest;
class BSPathingSolution;
class IMovementPlayIdleResult;

class BSPathingStreamWrite
{
public:
    virtual bool DoWrite(bool) = 0;
    virtual bool DoWrite(char) = 0;
    virtual bool DoWrite(unsigned char) = 0;
    virtual bool DoWrite(short) = 0;
    virtual bool DoWrite(unsigned short) = 0;
    virtual bool DoWrite(int) = 0;
    virtual bool DoWrite(unsigned int) = 0;
    virtual bool DoWrite(__int64) = 0;
    virtual bool DoWrite(unsigned __int64) = 0;
    virtual bool DoWrite(float) = 0;
    virtual bool DoWrite(const BSFixedString &) = 0;
    virtual bool DoWriteNumericID(unsigned int) = 0;
private:
    virtual bool DoWritePathingRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &);
    virtual bool DoWritePathingSolution(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    virtual bool DoWritePlayIdleResult(const BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> &);
public:
    BSPathingStreamWrite();
    virtual ~BSPathingStreamWrite();
    bool WriteNumericID(unsigned int);
    virtual unsigned int GetType() const = 0;
public:
    template<class T> bool Write(const T &arValue) { return BSPathingStream::Trait<T>::Write(*this, arValue); }
    template<class T> friend struct BSPathingStream::Trait;
};   // 0x8

inline bool BSPathingStream::Trait<BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>::Write(BSPathingStreamWrite &arStream, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &arspValue)
{
    return arStream.DoWritePathingRequest(arspValue);
}
inline bool BSPathingStream::Trait<BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>>::Write(BSPathingStreamWrite &arStream, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &arspValue)
{
    return arStream.DoWritePathingSolution(arspValue);
}
