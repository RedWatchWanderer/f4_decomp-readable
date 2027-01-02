// PathingStreamSaveGame: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSTSmartPointer.h"
#include "combat/BSPathingStreamWrite.h"

class BGSSaveGameBuffer;
class BSFixedString;
class BSPathingRequest;
class BSPathingSolution;
class IMovementPlayIdleResult;

class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(const PathingStreamSaveGame &);
    PathingStreamSaveGame(BGSSaveGameBuffer *);
    virtual ~PathingStreamSaveGame();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    BGSSaveGameBuffer *QBuffer() const;
private:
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
    virtual bool DoWritePathingRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &);
    virtual bool DoWritePathingSolution(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    virtual bool DoWritePlayIdleResult(const BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> &);
    PathingStreamSaveGame &operator=(const PathingStreamSaveGame &);

public:
    BGSSaveGameBuffer *apSaveGameBuffer;   // 0x8
};   // 0x10
