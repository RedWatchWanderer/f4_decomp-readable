// BSFastNavmeshTriLocation: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#if defined(BSFASTNAVMESH_SPECIAL_MEMBERS) && !defined(NIPOINT3COPY_SPECIAL_MEMBERS)
#define NIPOINT3COPY_SPECIAL_MEMBERS
#endif
#include "NiPoint3.h"
#include "shared/BSFastNavmeshTriHandle.h"

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
public:
#if defined(BSFASTNAVMESH_SPECIAL_MEMBERS)
    // opt-in: members of the original type record
    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriHandle &arTriangle, const NiPoint3 &arLocation) : BSFastNavmeshTriHandle(arTriangle), Location(arLocation) {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation &arOther) : BSFastNavmeshTriHandle(arOther), Location(arOther.Location) {}
    BSFastNavmeshTriLocation &operator=(const BSFastNavmeshTriLocation &arOther)
    {
        BSFastNavmeshTriHandle::operator=(arOther);
        Location = arOther.Location;
        return *this;
    }
#endif
    NiPoint3 Location;   // 0x10
};   // 0x20
