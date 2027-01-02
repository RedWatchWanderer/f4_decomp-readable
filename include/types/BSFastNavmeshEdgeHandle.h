// BSFastNavmeshEdgeHandle: struct, one edge of a navmesh triangle
// src: PDB 1.10.155 type record; the inline bodies compile to the game's kept copies, whose addresses stand beside them
#pragma once
#include "f4_common.h"
#include "shared/BSFastNavmeshTriHandle.h"

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
public:
    BSFastNavmeshEdgeHandle() {}   // 0x14001f260
    BSFastNavmeshEdgeHandle(BSNavmesh *apNavMesh, unsigned short ausTriangle, int aiEdgeIndex) : BSFastNavmeshTriHandle(apNavMesh, ausTriangle), iEdgeIndex(aiEdgeIndex) {}   // 0x14001f250
    BSFastNavmeshEdgeHandle(const BSFastNavmeshTriHandle &arTriangle, int aiEdgeIndex) : BSFastNavmeshTriHandle(arTriangle), iEdgeIndex(aiEdgeIndex) {}   // 0x140860770
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &arOther) : BSFastNavmeshTriHandle(arOther), iEdgeIndex(arOther.iEdgeIndex) {}   // 0x14001f230
    BSFastNavmeshEdgeHandle &operator=(const BSFastNavmeshEdgeHandle &arOther)   // 0x140020760
    {
        BSFastNavmeshTriHandle::operator=(arOther);
        iEdgeIndex = arOther.iEdgeIndex;
        return *this;
    }
    bool operator==(const BSFastNavmeshEdgeHandle &arOther) const { return BSFastNavmeshTriHandle::operator==(arOther) && iEdgeIndex == arOther.iEdgeIndex; }   // 0x1408643c0
    bool operator!=(const BSFastNavmeshEdgeHandle &) const;
    operator unsigned __int64() const;
    void Print(char *, unsigned int) const;

    int iEdgeIndex;   // 0x10
};   // 0x18
