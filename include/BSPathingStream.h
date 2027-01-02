// BSPathingStream.h: BSPathingStream::Trait<T>, which says how a value of type T is written to and read from a pathing stream.
// Only the types that the sources use through BSPathingStreamWrite::Write and BSPathingStreamRead::Read stand here.
// src: PC_PDB_2019 (the type records: the static functions and their parameters)
#pragma once
#include "f4_common.h"
#include "BSTSmartPointer.h"

class BSPathingRequest;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;

namespace BSPathingStream
{
template<class T> struct Trait;

template<> struct Trait<BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>>
{
    static bool Write(BSPathingStreamWrite& arStream, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspValue);
    static bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspValue);
};

template<> struct Trait<BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>>
{
    static bool Write(BSPathingStreamWrite& arStream, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspValue);
    static bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspValue);
};
}
