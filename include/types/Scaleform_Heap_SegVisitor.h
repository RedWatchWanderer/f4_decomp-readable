// Scaleform::Heap::SegVisitor: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { class MemoryHeap; }

namespace Scaleform { namespace Heap {
class SegVisitor
{
public:
    virtual ~SegVisitor();
    virtual void Visit(unsigned int, const Scaleform::MemoryHeap *, unsigned __int64, unsigned __int64);
};
}}   // namespace Scaleform::Heap
