#pragma once
#include "f4_common.h"

class GridArray
{
public:
    virtual ~GridArray();
    virtual void DetachAll();
    virtual void KillAll();
    virtual bool SetCenter(int, int);
    virtual void Shift(int, int);
    virtual void Detach(unsigned int, unsigned int);
    virtual void ClearItem(unsigned int, unsigned int);
    virtual void MoveItem(unsigned int, unsigned int, unsigned int, unsigned int);
    virtual void SwapItem(unsigned int, unsigned int, unsigned int, unsigned int);

    int iUnknown08;               // meaning unknown
    int iUnknown0C;               // meaning unknown
    unsigned int uiDimension;     // name guessed: cells per side (set from uGridsToLoad)

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetDimension(unsigned int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Init();
};
