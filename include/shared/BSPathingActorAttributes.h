#pragma once
#include "f4_common.h"

class BSPathingStreamWrite;
class BSPathingActorAttributes {
public:
    float fRadius;
    float fHeight;
    float fFloatHeight;
    void* pLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Write(BSPathingStreamWrite &) const;
    float QRadius() const;
    void SetRadius(float);
    void SetHeight(float);
    void SetLockHandlingType(int);
    void SetFlag(int);
    void SetTraversalFlags(const unsigned char);
};
