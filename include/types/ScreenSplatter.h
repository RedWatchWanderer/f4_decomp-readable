// ScreenSplatter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiNode;

class ScreenSplatter
{
public:
    static void Update();
    static void Activate(unsigned int, float, int);
    static void Clear();
    static void Init();
    static void Shutdown();
    static NiNode *CreateGeometry(unsigned short);
    static NiNode *GetCurrentRoot();
};   // 0x1
