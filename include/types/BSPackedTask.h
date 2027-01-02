// BSPackedTask: struct, one queued task: sixteen values of eight bytes, the first is the task's type
// src: PDB 1.10.155 type record; the inline bodies compile to the game's kept copies, whose addresses stand beside them
#pragma once
#include "f4_common.h"
#include <string.h>

struct BSPackedTask
{
public:
    union PackedTaskVariantData
    {
        bool bData;
        char pcDataA[4];
        short psDataA[2];
        int iData;
        float fData;
        void *pData;
        unsigned int uiData;
    };   // 0x8

    BSPackedTask() { NullDataArray(); }
    void NullDataArray() { memset(pTaskDataA, 0, sizeof(pTaskDataA)); }

    PackedTaskVariantData pTaskDataA[16];   // 0x0
};   // 0x80
