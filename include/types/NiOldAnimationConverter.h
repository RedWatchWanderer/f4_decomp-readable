// NiOldAnimationConverter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiLookAtController;
class NiPathController;
class NiRollController;
class NiTimeController;

class NiOldAnimationConverter
{
public:
    static void ConvertLookAtController(NiLookAtController *);
    static void ConvertRollController(NiRollController *);
    static void ConvertPathController(NiPathController *);
    static void SynchronizeTimeControllers(const NiTimeController *, NiTimeController *);
};   // 0x1
