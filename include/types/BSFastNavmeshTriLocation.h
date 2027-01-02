// BSFastNavmeshTriLocation: struct, a place on a navmesh triangle
// src: PDB 1.10.155 type record; the inline bodies compile to the game's kept copies, whose addresses stand beside them
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/BSFastNavmeshTriHandle.h"

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
public:
    BSFastNavmeshTriLocation() {}   // 0x140772a30
    BSFastNavmeshTriLocation(BSNavmesh *apNavMesh, unsigned short ausTriangle, const NiPoint3 &arLocation) : BSFastNavmeshTriHandle(apNavMesh, ausTriangle), Location(arLocation) {}   // 0x140772a10
    BSFastNavmeshTriLocation(const BSFastNavmeshTriHandle &arTriangle, const NiPoint3 &arLocation) : BSFastNavmeshTriHandle(arTriangle), Location(arLocation) {}   // 0x140782f00
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation &arOther) : BSFastNavmeshTriHandle(arOther), Location(arOther.Location) {}   // 0x1407729e0
    BSFastNavmeshTriLocation &operator=(const BSFastNavmeshTriLocation &arOther)   // 0x140783800
    {
        BSFastNavmeshTriHandle::operator=(arOther);
        Location = arOther.Location;
        return *this;
    }
    bool operator==(const BSFastNavmeshTriLocation &) const;   // 0x1411eae40
    bool operator!=(const BSFastNavmeshTriLocation &) const;

    NiPoint3 Location;   // 0x10
};   // 0x20
