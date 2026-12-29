// WorldCameraMode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESWorldSpace;

class WorldCameraMode
{
public:
    static void UndoCameraMoveTransition();
    static bool QCloudsVisible();
    static TESWorldSpace *DetermineMapWorld();
    static void SwitchWorldToLOD();
    static void ReturnWorldToNormal();
};   // 0x1
