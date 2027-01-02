// BSFastNavmeshTriHandle: struct, one triangle of a navmesh
// src: PDB 1.10.155 type record; the inline bodies compile to the game's kept copies, whose addresses stand beside them
#pragma once
#include "f4_common.h"

class BSNavmesh;

struct BSFastNavmeshTriHandle
{
public:
    BSFastNavmeshTriHandle() {}   // 0x14001f310
    BSFastNavmeshTriHandle(BSNavmesh *apNavMesh, unsigned short ausTriangle) : pNavMesh(apNavMesh), usTriangle(ausTriangle) {}   // 0x14001f300
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &arOther) : pNavMesh(arOther.pNavMesh), usTriangle(arOther.usTriangle) {}   // 0x14001f2e0
    BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &arOther)   // 0x1407837e0
    {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        return *this;
    }
    bool operator==(const BSFastNavmeshTriHandle &arOther) const { return pNavMesh == arOther.pNavMesh && usTriangle == arOther.usTriangle; }   // 0x1408643e0
    bool operator!=(const BSFastNavmeshTriHandle &arOther) const { return pNavMesh != arOther.pNavMesh || usTriangle != arOther.usTriangle; }   // 0x140783880
    operator unsigned __int64() const;
    void Print(char *, unsigned int) const;

    BSNavmesh *pNavMesh;   // 0x0
    unsigned short usTriangle;   // 0x8
};   // 0x10
