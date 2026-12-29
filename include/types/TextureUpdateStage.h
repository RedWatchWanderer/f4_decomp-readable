// TextureUpdateStage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TextureUpdateStage
{
public:
    virtual bool Update();
    static void Update(float);
    static void Reset();
    static void WaitBatch();
    static bool TestBatch();
    static bool CheckStop(unsigned int);
    static void StartOver();
};   // 0x8
