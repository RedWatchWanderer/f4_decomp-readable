// BSFastNavmeshEdgeHandle: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSFastNavmeshTriHandle.h"

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
public:
#if defined(BSFASTNAVMESH_SPECIAL_MEMBERS)
    // opt-in: members of the original type record
    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(BSNavmesh *apNavmesh, unsigned short ausTriangle, int aiEdge) : BSFastNavmeshTriHandle(apNavmesh, ausTriangle), iEdgeIndex(aiEdge) {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshTriHandle &arTriangle, int aiEdge) : BSFastNavmeshTriHandle(arTriangle), iEdgeIndex(aiEdge) {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &arOther) : BSFastNavmeshTriHandle(arOther), iEdgeIndex(arOther.iEdgeIndex) {}
    BSFastNavmeshEdgeHandle &operator=(const BSFastNavmeshEdgeHandle &arOther)
    {
        BSFastNavmeshTriHandle::operator=(arOther);
        iEdgeIndex = arOther.iEdgeIndex;
        return *this;
    }
    bool operator==(const BSFastNavmeshEdgeHandle &arOther) const { return BSFastNavmeshTriHandle::operator==(arOther) && iEdgeIndex == arOther.iEdgeIndex; }
#endif
    int iEdgeIndex;   // 0x10
};   // 0x18
