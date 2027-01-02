// IPathBuilder: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"

class IPathBuilder
{
public:
    IPathBuilder();
    virtual ~IPathBuilder();
    virtual bool BuildPath() = 0;
    virtual bool CheckSearchFinished() const = 0;
};   // 0x8
