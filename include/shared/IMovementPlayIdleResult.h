#pragma once
#include "f4_common.h"

class IMovementPlayIdleResult {
public:
    virtual ~IMovementPlayIdleResult();
    virtual void OnPlayIdleResult(const unsigned int, bool);
    virtual void SelectIdleResultIncRef();
    virtual unsigned int SelectIdleResultDecRef();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void IncRef();
    unsigned int DecRef();
};
