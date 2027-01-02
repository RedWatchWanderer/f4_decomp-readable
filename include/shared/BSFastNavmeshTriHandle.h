#pragma once
#include "f4_common.h"

#if defined(BSFASTNAVMESH_SPECIAL_MEMBERS)
class BSNavmesh;
#endif

struct BSFastNavmeshTriHandle {
#if defined(BSFASTNAVMESH_SPECIAL_MEMBERS)
    // opt-in: members of the original type record
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle) : pNavmesh(apNavmesh), usTriangle(ausTriangle) {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arOther) : pNavmesh(arOther.pNavmesh), usTriangle(arOther.usTriangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& arOther)
    {
        pNavmesh = arOther.pNavmesh;
        usTriangle = arOther.usTriangle;
        return *this;
    }
#endif
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
