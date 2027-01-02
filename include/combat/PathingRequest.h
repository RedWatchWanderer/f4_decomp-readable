// PathingRequest: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/BSPathingRequest.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest(const PathingRequest &);
    PathingRequest();
    virtual ~PathingRequest();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
    const PathingRequest &operator=(const PathingRequest &);
};   // 0x140
