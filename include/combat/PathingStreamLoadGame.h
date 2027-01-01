// PathingStreamLoadGame: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSTSmartPointer.h"
#include "combat/BSPathingStreamRead.h"

class BGSLoadGameBuffer;
class BSFixedString;
class BSPathingRequest;
class BSPathingSolution;
class IMovementPlayIdleResult;

class PathingStreamLoadGame : public BSPathingStreamRead
{
public:
    PathingStreamLoadGame(const PathingStreamLoadGame &);
    PathingStreamLoadGame(BGSLoadGameBuffer *);
    virtual ~PathingStreamLoadGame();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    BGSLoadGameBuffer *QBuffer() const;
    virtual unsigned int GetStaticDataVersionNumber() const;
    virtual unsigned int GetDynamicDataVersionNumber() const;
private:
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
    virtual bool DoReadPathingRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &);
    virtual bool DoReadPathingSolution(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    virtual bool DoReadPlayIdleResult(BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> &);
    PathingStreamLoadGame &operator=(const PathingStreamLoadGame &);

public:
    BGSLoadGameBuffer *apLoadGameBuffer;   // 0x8
};   // 0x10
