// BSPathingCell: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"

class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class bhkWorld;

class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType() const;
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
    virtual void FixupNumericID(BSPathingNumericIDVisitor &);
    virtual bool IsEqual(void *) const;   // const BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount> &
    virtual void GetSpace(void *) const;   // BSTSmartPointer<BSPathingSpace,BSTSmartPointerIntrusiveRefCount> &
    virtual bhkWorld *GetBhkWorld() const;
    virtual bool QValid() const;
    virtual bool QAttached() const;
    virtual bool QLoaded() const;
    virtual bool IsInSameSpace(void *) const;   // const BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount> &
};   // 0x10
